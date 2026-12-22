// The save data's users (CSaveData through its pointer, world.h: saveDataPtr): the Mardan sword and the fishing
// records, the game flags the menus check, the dungeon status's items (check, get, add, lose), the NPCs' talk, the Atla
// tips and messages, the characters' names, the town editor's load and save, the menus' cursors on exit, the default
// weapon.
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

    // int GetMardanGareyanFlag(): the Mardan sword's flag (a word of the save data).
    DC_FUNCTION(0x1f1270, "GetMardanGareyanFlag__Fv", int, GetMardanGareyanFlag, ())
    {
        return Pointer<CSaveData>(world().saveDataPtr)->mardanCatches;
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
        GetFishMardanGarayanNum();
        at_104698(0x29d3e0);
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
        CTextureManager_DeleteTextureBlock(0x1c75870, w.fishMenu.textureBlock);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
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
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return n;
            loopTurned();
            if (!CSaveData_GetGameFlag(w.saveDataPtr, i + 230))
                n = 0;
            i++;
        }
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
        if (int(a0->chipNo) >= 40)
            return 1;
        int npcNo = a0->npcNo;
        if (npcNo < 0)
            return 1;
        Pointer<SaveGrdNpc> grdNPCData(CSaveData_GetGrdNPCData(w.saveDataPtr, int16_t(menuAtoraSel().village), npcNo));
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
        int n = (a0 << 2) + a0;
        int i = *Pointer<uint32_t>(editAtraData + 4) + (((n + (n << 2)) << 3) + 1000);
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
        int n, i;
        n = 3;
        i = 4;
        for (;;)
        {
            if (i < 0)
                goto L1;
            loopTurned();
            if (CSaveData_VisitMap(w.saveDataPtr, i, 0) || CSaveData_QuestDungeon(w.saveDataPtr, i, 0))
                break;
            i--;
        }
        n = i + 3;
    L1:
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
        int i = 0;
        for (;;)
        {
            if (!*Pointer<uint16_t>(charaName) || i >= 10)
                return i;
            loopTurned();
            charaName += 2;
            i++;
        }
    }

    // int ClsMes::GetNameLen(int): a character's name length for the messages (GetCharaName).
    DC_FUNCTION(0x14cbd0, "GetNameLen__6ClsMesFi", int, ClsMes_GetNameLen, (int self, int a1))
    {
        if (a1 < 0)
            return -1;
        if (a1 >= 6)
            return -1;
        int charaName = CSaveData_GetCharaName(world().saveDataPtr, a1);
        int i = 0;
        for (;;)
        {
            if (i >= 11)
                return -1;
            loopTurned();
            if (!*Pointer<uint16_t>(charaName + (i << 1)))
                return i;
            i++;
        }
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
        int i = 0;
        for (;;)
        {
            if (i >= n)
                return;
            loopTurned();
            if (a2 > 0)
                CDngStatusData_GetItem(dngStatus, convertItemNo, a2);
            else
                CDngStatusData_GetItem(dngStatus, convertItemNo, 0);
            i++;
        }
    }

    // void EdAddMaxItem(int): the dungeon status's item capacity raised.
    DC_FUNCTION(0x173180, "EdAddMaxItem__Fi", int, EdAddMaxItem, (int a0))
    {
        World &w = world();
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        int n = dngStatus.address + 17248;
        int packSize = int8_t(dngStatus->packSize);
        int n2 = packSize + a0;
        if (n2 < 0)
            n2 = 0;
        if (n2 >= 101)
            n2 = 100;
        for (;;)
        {
            if (packSize >= n2)
            {
                Member(CDngStatusData, packSize, uint32_t(n)) = n2;
                return n2;
            }
            loopTurned();
            Element(CDngStatusData, items, uint32_t((packSize << 1) + n + 14)) = 65535;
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
        Pointer<WeaponHave> weaponHave(dngStatus + a0 * 2728 + 17676);
        int defaultWeaponNo = GetDefaultWeaponNo(a0);
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return;
            loopTurned();
            int weaponId = int16_t(weaponHave[i].weaponId);
            if (defaultWeaponNo == weaponId || defaultWeaponNo + 1 == weaponId)
            {
                Pointer<CDngStatusData>(a0 + dngStatus)->weaponSlots[0] = i;
                return;
            }
            i++;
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
            at_104698(0x29ee50);
            return;
        }
        int chara = int8_t(dngStatus->chara);
        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dngStatus.address)->weaponSlots[0]);
        int n = dngStatus.address + chara * 2728 + 17676 + (((weaponSlots << 5) - weaponSlots) << 3);
        if (!n)
        {
            at_104698(0x29ee70);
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
            for (int i2 = 0; turn(i2 < 128); i2++)
            {
                *Pointer<uint16_t>(elemData) = 65535;
                elemData += 2;
            }
        }
        int parts = CSaveData_GetParts(w.saveDataPtr, 4, frame + 0x2c);
        int i3 = 0;
        for (;;)
        {
            if (i3 >= int(*Pointer<uint32_t>(frame + 0x2c)))
                return;
            loopTurned();
            *Pointer<uint16_t>(parts) = 65535;
            i3++;
            parts += 16;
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
            CEditPartsInfo_Load(0x1d19bf0, w.edNowMap, w.saveDataPtr, 0);
            CEditGround_Load2(w.editGround, w.edNowMap, w.saveDataPtr);
        }
        EditPartsObjectOnOff();
        CEditGround_MakePartsBox(w.editGround);
        int fptosi2 = fptosi(100.0f * CSaveData_GetNowTime(w.saveDataPtr));
        w.editNowTime = (asFloat(*Pointer<uint32_t>(0x2a18bc)) * Float(fptosi2 % 1200)).bits;
    }

    // void EditSave(): the town editor's ground and parts saved to the save data, the time to it.
    DC_FUNCTION(0x177bf0, "EditSave__Fv", void, EditSave, ())
    {
        World &w = world();
        int mapNo = w.mapNo;
        if (mapNo < 5 && mapNo >= 0)
        {
            CEditGround_Save2(w.editGround, w.edNowMap, w.saveDataPtr);
            CEditPartsInfo_Save(0x1d19bf0, w.edNowMap, w.saveDataPtr);
        }
        Pointer<EditMapInfo> editMapList(w.editMapList);
        if (!editMapList)
            return;
        if (editMapList->timeStop)
            return;
        CSaveData_SetNowTime(w.saveDataPtr, asFloat(w.editNowTime));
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
        menuCursor->screen[0] = itemMenuMode().mode;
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
                    part = int16_t(menuAtoraSel().part);
            }
            else
                part = menuAtoraSel().row;
            menuCursor->cursor[3] = part;
        }
        ClsMes_SetBuff(0x1da2350, menuAtoraSel().savedMesBuff);
        commonMenuMes3().anchorMode = -1;
        ClsMes_Preset(0x1da3b10, 1);
        atoraNameMes().shiftPunct = 0;
    }

    // void ExitItemShop2(): the second shop left: the goods back, a game flag by an item.
    DC_FUNCTION(0x1eb980, "ExitItemShop2__Fv", void, ExitItemShop2, ())
    {
        World &w = world();
        ShopCancelGoodReturn2();
        ShopMenuExit();
        int saveData = w.saveDataPtr;
        if (!saveData)
            return;
        if (int16_t(shopMenu().shopId) != 1)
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
        if (!CGamePad_Down(0x1cbc540, 64))
        {
            if (!CGamePad_Down(0x1cbc540, 32))
                return 1;
            w.saveMenu.step = 7;
            ComMenuSePlay(2);
            w.saveMenu.timer = 0;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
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
        Float f = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f.bits;
        Pointer<SaveCharaName> charaName(CSaveData_GetCharaName(w.saveDataPtr, a0));
        int i4 = 0;
        for (;;)
        {
            int n = i4 << 1;
            int n2 = int16_t(*Pointer<uint16_t>(n + ((((((a0 << 2) + a0) << 1) + a0) << 1) + ((((menuLangFlag << 5) + menuLangFlag) << 2) + (frame + 0))) + 48));
            if (!n2 || i4 >= 10)
                break;
            loopTurned();
            *Pointer<uint16_t>(charaName.address + n) = n2;
            i4++;
        }
        w.nameSelect.length = i4;
        for (;;)
        {
            if (i4 >= 32)
                return;
            loopTurned();
            charaName->text[i4] = 0;
            i4++;
        }
    }

    // int SetAndGetNameRegistTbl(int): a character's name in the name entry's table (NameRegistCodeJtoE).
    DC_FUNCTION(0x14e580, "SetAndGetNameRegistTbl__Fi", int, SetAndGetNameRegistTbl, (int a0))
    {
        if (a0 < 0)
            return 0;
        if (a0 >= 6)
            return 0;
        for (int i = 0; turn(i < 11); i++)
            *Pointer<uint16_t>((i << 1) + ((((((a0 << 2) + a0) << 1) + a0) << 1) + 0x1cf8f40)) = 65280;
        int charaName = CSaveData_GetCharaName(world().saveDataPtr, a0);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 11)
                return (((((a0 << 2) + a0) << 1) + a0) << 1) + 0x1cf8f40;
            loopTurned();
            int n = i2 << 1;
            int text = Pointer<SaveCharaName>(charaName + n)->text[0];
            if (!text)
                *Pointer<uint16_t>(n + ((((((a0 << 2) + a0) << 1) + a0) << 1) + 0x1cf8f40)) = 65280;
            else
                *Pointer<uint16_t>(n + ((((((a0 << 2) + a0) << 1) + a0) << 1) + 0x1cf8f40)) = NameRegistCodeJtoE(text - 1);
            i2++;
        }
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
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 11)
                return -1;
            loopTurned();
            int text = charaName->text[i2];
            if (!text)
                return int16_t(i);
            int nameRegistCodeJtoE = NameRegistCodeJtoE(text - 1);
            if (nameRegistCodeJtoE >= -768 && nameRegistCodeJtoE < -610)
                i = int16_t(i + ClsMes_GetGaijiW(self, nameRegistCodeJtoE));
            else
                i = int16_t(i + int16_t(uint16_t(self->cellW)));
            i2++;
        }
    }

    // void EdInitMesParam(): the town's message parameters (the config's speed).
    DC_FUNCTION(0x1781d0, "EdInitMesParam__Fv", void, EdInitMesParam, ())
    {
        World &w = world();
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        Float f;
        if (configData->messageSpeed)
            f = asFloat(*Pointer<uint32_t>(0x2a1890));
        else
            f = asFloat(*Pointer<uint32_t>(0x2a186c));
        editMes1().maxCols = 21;
        editMes1().maxRows = 4;
        editMes1().textSpeed = f.bits;
        editMes1().textSpeedNormal = f.bits;
        editMes1().fontTexture = 26;
        editMes1().frameStyle = 0;
        editMes1().endCursor = 0;
        editMes1().centerText = 1;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a1870));
        editMes1().fadeStep = f2.bits;
        editMes1().endCursor = 1;
        editEventMes1().maxCols = 21;
        editEventMes1().maxRows = 4;
        editEventMes1().textSpeed = f.bits;
        editEventMes1().textSpeedNormal = f.bits;
        editEventMes1().fontTexture = 26;
        editEventMes1().frameStyle = 0;
        editEventMes1().endCursor = 0;
        editEventMes1().centerText = 1;
        editEventMes1().fadeStep = f2.bits;
        editEventMes1().endCursor = 1;
        ClsMes_Preset(0x1d22c10, 1);
        editSystemMes().balloon = 0;
        editSystemMes().fitToText = 1;
        editSystemMes().textSpeed = 0;
        editSystemMes().textSpeedNormal = 0;
        editSystemMes().endCursor = 0;
        editSystemMes().fadeStep = Float(1.0f).bits;
        editSystemMes().maxCols = 26;
        editSystemMes().maxRows = 1;
        editSystemMes().centerText = 0;
        editSystemMes().frameStyle = 3;
        ClsMes_Preset(0x1d21450, 4);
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
        if (int8_t(commonItemInfo->kind) == 2)
        {
            Pointer<WeaponData> weaponData(GetWeaponData(a0));
            if (weaponData)
            {
                Pointer<WeaponHave> weaponHave(dngStatus + int8_t(weaponData->owner) * 2728 + 17676);
                for (int i2 = 0; turn(i2 < 10); i2++)
                {
                    if (a0 == int16_t(weaponHave[i2].weaponId))
                        i++;
                }
            }
        }
        return i;
    }

    // int GetNowModeMaxNum(int, int *): the bag's capacity in a mode.
    DC_FUNCTION(0x232290, "GetNowModeMaxNum__FiPi", int, GetNowModeMaxNum, (int a0, int a1))
    {
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int i = 0;
        if (a0 == 2)
        {
            Pointer<AttachList> attachList(dngStatus + 34044);
            for (int i2 = 0; turn(i2 < 43); i2++)
            {
                if (int16_t(attachList[i2].itemId) >= 81)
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
            int i3 = 0;
            for (;;)
            {
                if (i3 >= 6)
                    return i;
                loopTurned();
                Pointer<WeaponHave> weaponHave(dngStatus + i3 * 2728 + 17676);
                for (int i4 = 0; turn(i4 < 11); i4++)
                {
                    if (int16_t(weaponHave[i4].weaponId) >= 257)
                    {
                        i++;
                        if (i4 == 10 && a1)
                            *Pointer<uint32_t>(a1) = i3 + 1;
                    }
                }
                i3++;
            }
        }
        if (a0)
            return 0;
        int n = dngStatus + 17248;
        int i5 = 0;
        int packSize;
        for (;;)
        {
            packSize = int8_t(Member(CDngStatusData, packSize, uint32_t(n)));
            if (i5 >= packSize + 3)
                break;
            loopTurned();
            if (int16_t(Element(CDngStatusData, items, uint32_t((i5 << 1) + n + 14))) >= 132)
                i++;
            i5++;
        }
        for (int i6 = 0; turn(i6 < 3); i6++)
        {
            int n2 = (i6 << 1) + n;
            if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n2 + 2))) >= 132)
                i += int16_t(Element(CDngStatusData, slotCounts, uint32_t(n2 + 8)));
        }
        if (!a1)
            return i;
        if (packSize >= i)
            return i;
        *Pointer<uint32_t>(a1) = 1;
        return i;
    }

    // int SetAttachMentValue(int, int, short, ATTACH_LIST *): an attachment's values from its data.
    DC_FUNCTION(0x225f50, "SetAttachMentValue__FiisP11ATTACH_LIST", int, SetAttachMentValue, (int a0, int a1, int a2, int a3))
    {
        World &w = world();
        int n = a2;
        if (a0 < 81 || a0 >= 132)
            return -1;
        Pointer<AttachList> attachList((a1 << 5) + CSaveData_GetDngStatus(w.saveDataPtr) + 34044);
        int attachData = GetAttachData(a0);
        int itemId = int16_t(attachList->itemId);
        if (itemId < 81 || itemId >= 132)
            return -1;
        at_103568(attachList.address, 0, 32);
        attachList->itemId = itemId;
        at_1033b0(attachList.address, attachData, 32);
        if (int16_t(n) <= 0)
            n = 1;
        if (int16_t(n) >= 4)
            n = 3;
        if (itemId >= 91 && itemId < 95)
        {
            int n2 = (itemId << 1) + attachList.address;
            Element(AttachList, values, uint32_t(n2 - 174)) += n;
        }
        return 0;
    }

    // int GetAtraTipNowHave(int, int): the Atla tips had (the element data, the edit parts info).
    DC_FUNCTION(0x22aa40, "GetAtraTipNowHave__Fii", int, GetAtraTipNowHave, (int a0, int a1))
    {
        World &w = world();
        int n, elemData, i, i2, editAtraPartsData, i3, n2;
        Pointer<SavePartInfo> editPartsInfo2, editPartsInfo3;
        n = 0;
        if (a0 < 40)
        {
            editPartsInfo2 = Pointer<SavePartInfo>(CSaveData_GetEditPartsInfo(w.saveDataPtr, a1, a0));
            if (!editPartsInfo2)
                return 0;
            if (!editPartsInfo2->inUse)
                return 0;
            return 1;
        }
        elemData = CSaveData_GetElemData(w.saveDataPtr, a1);
        i = 0;
        for (;;)
        {
            if (i >= 128)
                goto L1;
            loopTurned();
            if (int16_t(*Pointer<uint16_t>(elemData)) == a0 - 40)
                break;
            i++;
            elemData += 2;
        }
        n = 1;
    L1:
        if (n)
            return n;
        i2 = 0;
        for (;;)
        {
            if (i2 >= 24)
                return n;
            loopTurned();
            editPartsInfo3 = Pointer<SavePartInfo>(CSaveData_GetEditPartsInfo(w.saveDataPtr, a1, i2));
            editAtraPartsData = GetEditAtraPartsData(a1, i2);
            for (i3 = 0; turn(i3 < 6); i3++)
            {
                n2 = *Pointer<uint32_t>(editAtraPartsData + (((i3 << 3) - i3) << 2) + 20);
                if (n2 >= 0 && n2 == a0 - 40 && editPartsInfo3->piecesGot[i3])
                    n = 1;
            }
            i2++;
        }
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
            int n = (((a2 << 3) - a2) << 2) + editAtraPartsData;
            int editAtraChipData = GetEditAtraChipData(a0, *Pointer<uint32_t>(n - 8));
            int editAtraPartsData2 = GetEditAtraPartsData(int16_t(menuAtoraSel().village), atoraInfo->partNo);
            int n2 = a2 - 1;
            int n3 = editAtraPartsData2 + (((n2 << 3) - n2) << 2) + 20;
            int n4 = (a0 << 2) + a0;
            i = *Pointer<uint32_t>(editAtraChipData + 4) + (((n4 + (n4 << 2)) << 3) + 40);
            if (int(*Pointer<uint32_t>(n - 8)) >= 40)
                i += 40;
            int n5 = a2 << 5;
            if (!Member(EditPartRecord, pieces[0].got, uint32_t(n5 + atoraInfo.address + 12)))
                i += 60;
            int word04 = Member(EditPartRecord, pieces[0].word04, uint32_t(n5 + atoraInfo.address + 8));
            if ((word04 >= 0 && !atoraInfo->pieces[word04].got) || !AtraTipCanDisplay(n3))
                i = -788;
        }
        else
        {
            int partNo = atoraInfo->partNo;
            if (partNo < 0)
                i = -1000;
            else
            {
                int n6 = (a0 << 2) + a0;
                i = *Pointer<uint32_t>(editAtraPartsData + 12) + ((n6 + (n6 << 2)) << 3);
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
    DC_FUNCTION(0x2381d0, "IconAutoMove__16CMenuIconAutoGetFv", int, CMenuIconAutoGet_IconAutoMove, (int self))
    {
        Frame<0x70> frame;
        int n = 0;
        int dngStatus = CSaveData_GetDngStatus(world().saveDataPtr);
        int n2 = dngStatus + 17248;
        int n3 = frame + 0x60;
        Float slot2X = asFloat(iconAutoGetSlotX().slot2X);
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2959a0);
        Member(IconAutoMoveFrame, slotXs[2], uint32_t(n3 + 8)) = slot2X.bits;
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return n;
            loopTurned();
            Pointer<MenuIconMove> menuIconMove((i << 4) + self);
            int n4 = menuIconMove.address + 8;
            if (int16_t(menuIconMove->item) > 0)
            {
                n = 1;
                Float x = asFloat(menuIconMove->x);
                menuIconMove->x = (x + (Float(int(Pointer<IconAutoMoveFrame>(frame + 0)->slotXs[int16_t(menuIconMove->target)])) - x) / 4.0f).bits;
                Float y = asFloat(menuIconMove->y);
                menuIconMove->y = (y + (105.0f - y) / 4.0f).bits;
                int target = int16_t(menuIconMove->target);
                int n5 = target << 2;
                if (asFloat(menuIconMove->x) - Float(int(*Pointer<uint32_t>(n5 + (frame + 0) + 96))) < 4.0f)
                {
                    int n6 = (target << 1) + n2;
                    int n7 = n6 + 2;
                    if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n6 + 2))) <= 0)
                    {
                        Element(CDngStatusData, slotItems, uint32_t(n7)) = Member(MenuIconMove, item, uint32_t(n4));
                        Element(CDngStatusData, slotCounts, uint32_t(n6 + 8)) = 1;
                        Pointer<CDngStatusData>(n5 + dngStatus)->activeItemUses[0] = int16_t(menuIconMove->uses);
                    }
                    else
                        Element(CDngStatusData, slotCounts, uint32_t(n6 + 8))++;
                    at_103568(menuIconMove.address, -1, 16);
                }
            }
            i++;
        }
    }

    // void CMenuItemStep::CheckItemVolume(): the items' volumes checked in the menu.
    DC_ROUTINE(0x235720, "CheckItemVolume__13CMenuItemStepFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x235764: goto L235764;
        case 0x235770: goto L235770;
        case 0x2358e0: goto L2358e0;
        case 0x235784: goto L235784;
        case 0x23597c: goto L23597c;
        case 0x235908: goto L235908;
        default: break;
        }
        call.open(0x210, saves);
        r[16] = r[4];
        r[19].ud[0] = sx(DC_FIELD(CMenuItemStep, pendingSteps, call.ram, r[4].uw[0]));
        if (sd(r[19].ud[0]) > 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5] = {};
            r[6].ud[0] = 0x190;
            if (call.callGuest(8, 0x103568, 0x235764)) // memset
                return;
        L235764:
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x235770)) // CSaveData::GetDngStatus
                return;
        L235770:
            r[18].ud[0] = sx(r[2].uw[0] + 0x4360);
            DC_FIELD(CMenuItemStep, half0E, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
            r[17] = {};
            goto L2358ec;
            for (;;)
            {
            L235784:
                r[3].ud[0] = sx(r[17].uw[0] << 1);
                r[7].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[6].ud[0] = sx(r[7].uw[0] + 0xe);
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[7].uw[0] + 0xe)));
                r[7].ud[0] = 0xf5;
                if (r[8].ud[0] != r[7].ud[0])
                {
                    r[7].ud[0] = 0xf6;
                    if (r[8].ud[0] != r[7].ud[0])
                    {
                        r[7].ud[0] = 0xf7;
                        if (r[8].ud[0] != r[7].ud[0])
                            goto L2358e8;
                    }
                }
                r[7].ud[0] = 0x290000;
                r[7].ud[0] = 0x295830;
                r[8].ud[0] = sx(call.sp() + 0x200);
                lq(call.ram, r[7].uw[0], &r[7]);
                sq(call.ram, r[8].uw[0], &r[7]);
                r[7].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[7].uw[0]);
                if (r[7].ud[0] == 0)
                {
                    call.ctx->pc = 0x2357dc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[9].ud[0] = call.ctx->lo;
                if (r[9].ud[0] != 0)
                {
                    r[8].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                    r[7].ud[0] = sx(DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x5c) + 0x64);
                    DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x5c) = r[7].uw[0];
                }
                r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(CDngStatusData, packSize, call.ram, r[18].uw[0])));
                r[7].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[7].uw[0]);
                if (r[7].ud[0] == 0)
                {
                    call.ctx->pc = 0x235814; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[7].ud[0] = call.ctx->lo;
                if (r[9].ud[0] != r[7].ud[0])
                {
                    r[8].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                    r[7].ud[0] = sx(DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x84) + 0x64);
                    DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x84) = r[7].uw[0];
                }
                r[7].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[7].uw[0]);
                r[9].ud[0] = call.ctx->hi;
                if (r[9].ud[0] != 0)
                {
                    r[8].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                    r[7].ud[0] = sx(DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x6c) + 0x64);
                    DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x6c) = r[7].uw[0];
                }
                r[7].ud[0] = 4;
                if (r[9].ud[0] != r[7].ud[0])
                {
                    r[8].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                    r[7].ud[0] = sx(DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x74) + 0x64);
                    DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[8].uw[0] + 0x74) = r[7].uw[0];
                }
                r[7].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[20].ud[0] = sx(r[7].uw[0] + 0xdc);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[7].uw[0] + 0xdc)));
                DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[7].uw[0] + 0xdc) = static_cast<uint16_t>(r[3].uw[0] - r[19].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[7].uw[0] + 0xdc)));
                if (sd(r[3].ud[0]) <= 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[6].uw[0])));
                    DC_ELEMENT(CDngStatusData, items, call.ram, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + 0x1);
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[6].uw[0])));
                    r[3].ud[0] = sd(r[7].ud[0]) < 248 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(0xffffffff);
                        DC_ELEMENT(CDngStatusData, items, call.ram, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                        goto L2358e8;
                    }
                    r[4] = r[7];
                    if (call.callGuest(8, 0x1d0e80, 0x2358e0)) // GetItemData
                        return;
                L2358e0:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, amounts[0], call.ram, r[2].uw[0])));
                    DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
            L2358e8:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L2358ec:
                r[3].ud[0] = sd(r[17].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(CDngStatusData, packSize, call.ram, r[18].uw[0])))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x235784))
                    return;
            }
            r[17] = {};
            goto L2359a8;
            for (;;)
            {
            L235908:
                r[20].ud[0] = sx(r[17].uw[0] << 1);
                r[3].ud[0] = sx(r[20].uw[0] + r[18].uw[0]);
                r[21].ud[0] = sx(r[3].uw[0] + 0xe);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[3].uw[0] + 0xe)));
                r[3].ud[0] = 0xe2;
                if (r[6].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(((r[17].uw[0] << 2) + call.sp()) + 0x70);
                    r[2].ud[0] = sx(DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[3].uw[0]));
                    r[1].ud[0] = sd(r[2].ud[0]) < 101 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x64;
                        DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[3].uw[0]) = r[2].uw[0];
                    }
                    r[2].ud[0] = 0x42c80000;
                    f[2] = r[2].uw[0];
                    f[1] = bozo::fsub(call.ctx, f[2], bozo::ps2f::fromInt(DC_ELEMENT(CheckItemVolumeFrame, guard, call.ram, r[3].uw[0])));
                    f[0] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[19].uw[0]), f[1]);
                    f[12] = bozo::fdiv(call.ctx, f[0], f[2]);
                    if (call.callGuest(8, 0x1110b0, 0x23597c)) // fptosi
                        return;
                L23597c:
                    r[6].ud[0] = sx(r[20].uw[0] + r[18].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[6].uw[0] + 0xdc)));
                    DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[6].uw[0] + 0xdc) = static_cast<uint16_t>(r[3].uw[0] - r[2].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[6].uw[0] + 0xdc)));
                    if (sd(r[3].ud[0]) <= 0)
                    {
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[21].uw[0])));
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        DC_ELEMENT(CDngStatusData, items, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    }
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L2359a8:
                r[3].ud[0] = sd(r[17].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(CDngStatusData, packSize, call.ram, r[18].uw[0])))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x235908))
                    return;
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuItemStep, half0E, call.ram, r[16].uw[0])));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, ((r[3].uw[0] << 1) + r[16].uw[0]) + 0x10)));
            r[3].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                DC_FIELD(CMenuItemStep, half0A, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            DC_FIELD(CMenuItemStep, pendingSteps, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CMenuItemStep, frames, call.ram, r[16].uw[0]) = 0;
        }
        call.close(0x210, saves);
    }
    DC_RESUMES(0x235720, 0x235764, 0x235770, 0x2358e0, 0x235784, 0x23597c, 0x235908);

    // void CHitValue::Draw(): the damage numbers drawn (if the config shows them).
    DC_FUNCTION(0x1b6560, "Draw__9CHitValueFv", void, CHitValue_Draw, (Pointer<CHitValue> self))
    {
        Frame<0xb0> frame;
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
            Pointer<CSaveData> configData2(CSaveData_GetConfigData(w.saveDataPtr));
            if (configData2->damageNumbersB == 1)
                return;
        }
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29bb18, -1);
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29bb28, -1);
        int frame2 = self->frame;
        if (frame2)
        {
            sceVu0CopyVector(frame + 0x60, frame2 + 544);
            Pointer<FVector>(frame + 0x60)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) + asFloat(self->posX)).bits;
            Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) + asFloat(self->posY)).bits;
            Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x68)) + asFloat(self->posZ)).bits;
            Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        }
        else
            sceVu0CopyVector(frame + 0x60, self.address);
        if (!MGRotTransPers2D(frame + 0x50, frame + 0x60, 0))
            return;
        if (self->digit0 == 0xfffffffe)
        {
            int fptosi2 = fptosi(48.0f * sinf(asFloat(self->digitRise0)));
            Pointer<IntRect>(frame + 0x80)->x = 0;
            Member(IntRect, y, frame + 0x84) = 128;
            Member(IntRect, w, frame + 0x88) = 72;
            Member(IntRect, h, frame + 0x8c) = 24;
            int n = *Pointer<uint32_t>(frame + 0x54) - fptosi2 - 48;
            Pointer<IntRect>(frame + 0x70)->x = *Pointer<uint32_t>(frame + 0x50);
            Member(IntRect, y, frame + 0x74) = n;
            Member(IntRect, w, frame + 0x78) = 72;
            Member(IntRect, h, frame + 0x7c) = 24;
            set2DSprite3(0, texture22, frame + 0x70, frame + 0x80, fptoui(asFloat(self->alpha)));
            return;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 5)
                return;
            loopTurned();
            int n2 = (i << 2) + self.address;
            int n3 = n2 + 40;
            if (*Pointer<uint32_t>(n2 + 40) != 0xffffffff)
            {
                int fptosi3 = fptosi(48.0f * sinf(asFloat(*Pointer<uint32_t>(n2 + 20))));
                int digitHeight = self->digitHeight;
                int digitWidth = self->digitWidth;
                int digitV = self->digitV;
                Pointer<IntRect>(frame + 0xa0)->x = self->digitU + *Pointer<uint32_t>(n3) * digitWidth;
                Member(IntRect, y, frame + 0xa4) = digitV;
                Member(IntRect, w, frame + 0xa8) = digitWidth;
                Member(IntRect, h, frame + 0xac) = digitHeight;
                int digitHeight2 = self->digitHeight;
                int digitWidth2 = self->digitWidth;
                int n4 = *Pointer<uint32_t>(frame + 0x54) - fptosi3 - 48;
                Pointer<IntRect>(frame + 0x90)->x = *Pointer<uint32_t>(frame + 0x50) - i * digitWidth2;
                Member(IntRect, y, frame + 0x94) = n4;
                Member(IntRect, w, frame + 0x98) = digitWidth2;
                Member(IntRect, h, frame + 0x9c) = digitHeight2;
                set2DSprite3(0, texture2, frame + 0x90, frame + 0xa0, fptoui(asFloat(self->alpha)));
            }
            i++;
        }
    }

    // int InitMenuOption(int, int, ...): the option menu set up: its config (menuOptionConfig), cursor, background.
    DC_ROUTINE(0x21e4d0, "InitMenuOption__FiiP1", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21e510: goto L21e510;
        case 0x21e51c: goto L21e51c;
        case 0x21e530: goto L21e530;
        case 0x21e588: goto L21e588;
        case 0x21e59c: goto L21e59c;
        case 0x21e664: goto L21e664;
        case 0x21e674: goto L21e674;
        case 0x21e684: goto L21e684;
        case 0x21e724: goto L21e724;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        if (r[6].ud[0] != 0)
        {
        }
        else
        {
            r[6].ud[0] = sx(world().readBuffer);
        }
        r[4] = r[6];
        if (call.callGuest(8, 0x22bc00, 0x21e510)) // MenuCalcBufAlignment
            return;
    L21e510:
        r[16] = r[2];
        if (call.callGuest(8, 0x13ecc0, 0x21e51c)) // StartReadBG
            return;
    L21e51c:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29ead0;
        r[5] = r[16];
        if (call.callGuest(8, 0x22bab0, 0x21e530)) // LoadFileBGMenuData
            return;
    L21e530:
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).helpOff = r[18].uw[0];
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).textureBlock = static_cast<uint16_t>(r[17].uw[0]);
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(optionMenu(call.ram).helpOff);
            if (r[2].ud[0] != 0)
            {
            }
            else
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0xf000;
                r[6].ud[0] = 0x1e;
                r[7].ud[0] = 5;
                if (call.callGuest(8, 0x12b560, 0x21e588)) // CGamePad::SetAutoRepeat
                    return;
            L21e588:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x78;
                if (call.callGuest(8, 0x12b920, 0x21e59c)) // CGamePad::MenuModeOn
                    return;
            }
        L21e59c:
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).loaded = static_cast<uint16_t>(0);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).mode = 1;
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).timer = 0;
            r[4].ud[0] = 0xa;
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).cursor = r[4].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(optionMenu(call.ram).cursor);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
            f[0] = bozo::ps2f::fromInt(((r[3].uw[0] + (r[3].uw[0] << 2)) << 1) + 0x13c);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).cursorX = f[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(optionMenu(call.ram).cursor - 0xa);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x21e620; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            f[0] = bozo::ps2f::fromInt((((r[3].uw[0] << 4) - r[3].uw[0]) << 1) + 0x5a);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).cursorY = f[0];
            r[2].ud[0] = 0x43080000;
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).tableX = r[2].uw[0];
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x21e664)) // CSaveData::GetConfigData
                return;
        L21e664:
            w.menuOptionConfig = r[2].uw[0];
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x21e674)) // CSaveData::GetDngStatus
                return;
        L21e674:
            r[16] = r[2];
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b40, 0x21e684)) // CSaveData::GetMenuCursor
                return;
        L21e684:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuCursor, reset, call.ram, r[2].uw[0])));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).menuCursorFlag = r[2].uw[0];
            r[3].ud[0] = sx(w.menuOptionConfig);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).vibration = DC_FIELD(CSaveData, vibration, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).messageSpeed = DC_FIELD(CSaveData, messageSpeed, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).soundMode = DC_FIELD(CSaveData, soundMode, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).clockOption = DC_FIELD(CSaveData, clockOption, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).daySpeed = DC_FIELD(CSaveData, daySpeed, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).minimapMode = DC_FIELD(CDngStatusData, minimapMode, call.ram, r[16].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).damageNumbersB = DC_FIELD(CSaveData, damageNumbersB, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).damageNumbersA = DC_FIELD(CSaveData, damageNumbersA, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).targetLife = DC_FIELD(CSaveData, targetLife, call.ram, r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).monsterNames = DC_FIELD(CSaveData, monsterNames, call.ram, r[3].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CSaveData, depthOfField, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).depthOfField = r[2].uw[0];
            r[4] = {};
            goto L21e74c;
            for (;;)
            {
            L21e724:
                r[5].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(0x1da8a64u + r[5].uw[0]);
                r[3].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(0x1da8a94u + r[5].uw[0]);
                DC_ELEMENT(OptionMenu, backup, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L21e74c:
                r[2].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x21e724))
                    return;
            }
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x21e4d0, 0x21e510, 0x21e51c, 0x21e530, 0x21e588, 0x21e59c, 0x21e664, 0x21e674, 0x21e684, 0x21e724);

    // void ExitMenuOption(): the option menu left: its config kept, the sound's mode, the pad back.
    DC_FUNCTION(0x21e780, "ExitMenuOption__Fv", void, ExitMenuOption, ())
    {
        World &w = world();
        if (!optionMenu().helpOff)
        {
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
            CGamePad_SetAutoRepeat(0x1cbc540, 20480, 30, 9);
            CGamePad_MenuModeOn(0x1cbc540, 120);
        }
        Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(w.saveDataPtr));
        Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
        menuCursor->reset = optionMenu().menuCursorFlag;
        if (menuCursor->reset)
            CMenuCursor_InitPos(menuCursor);
        Pointer<CSaveData>(w.menuOptionConfig)->vibration = optionMenu().vibration;
        Pointer<CSaveData>(w.menuOptionConfig)->messageSpeed = optionMenu().messageSpeed;
        Pointer<CSaveData>(w.menuOptionConfig)->soundMode = optionMenu().soundMode;
        int n = 0;
        if (!Pointer<CSaveData>(w.menuOptionConfig)->soundMode)
            n = 1;
        CSound_SetStereoMode(0x2a252c, n);
        Pointer<CSaveData>(w.menuOptionConfig)->clockOption = optionMenu().clockOption;
        Pointer<CSaveData>(w.menuOptionConfig)->daySpeed = optionMenu().daySpeed;
        dngStatus->minimapMode = optionMenu().minimapMode;
        Pointer<CSaveData>(w.menuOptionConfig)->damageNumbersB = optionMenu().damageNumbersB;
        Pointer<CSaveData>(w.menuOptionConfig)->damageNumbersA = optionMenu().damageNumbersA;
        Pointer<CSaveData>(w.menuOptionConfig)->targetLife = optionMenu().targetLife;
        Pointer<CSaveData>(w.menuOptionConfig)->monsterNames = optionMenu().monsterNames;
        Pointer<CSaveData>(w.menuOptionConfig)->depthOfField = optionMenu().depthOfField;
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
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
        }
        else if (mode != 1 && !mode)
        {
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
            CGamePad_SetAutoRepeat(0x1cbc540, 20480, 30, 9);
            CGamePad_MenuModeOn(0x1cbc540, 120);
            if (w.saveMenu.newFile)
            {
                Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
                if (configData)
                {
                    if (configData->soundMode)
                        CSound_SetStereoMode(0x2a252c, 0);
                    else
                        CSound_SetStereoMode(0x2a252c, 1);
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
        int n = (LoadFileBGMenuData(0x29d400, w.fishMenu.buffer) >> 4) << 4;
        w.fishMenu.buffer = w.fishMenu.buffer + n + 16;
        w.fishMenu.buffer = MenuCalcBufAlignment(w.fishMenu.buffer);
        w.fishMenu.loaded = 0;
        w.fishMenu.half12 = 1;
        w.fishMenu.half14 = 0;
        w.fishMenu.half18 = 0;
        w.fishMenu.half16 = 0;
        w.fishMenu.word20 = 0;
        Pointer<CSaveData> saveData(w.saveDataPtr);
        w.fishMenu.word08 = saveData->fishingPoints;
        if (w.fishMenu.word08 < 0)
        {
            CSaveData_SetFishingPoint(saveData, 0);
            w.fishMenu.word08 = Pointer<CSaveData>(w.saveDataPtr)->fishingPoints;
        }
        if (w.fishMenu.word08 >= 10000)
            w.fishMenu.word08 = 9999;
        w.stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d160, -1);
        CGamePad_SetAutoRepeat(0x1cbc540, 61440, 30, 5);
        CGamePad_MenuModeOn(0x1cbc540, 120);
    }

    // int SaveMenuKeyCheckMc(): the save menu's card check.
    DC_FUNCTION(0x221260, "SaveMenuKeyCheckMc__Fv", int, SaveMenuKeyCheckMc, ())
    {
        World &w = world();
        at_104698(0x29eb80);
        int slot = mcAccess().slot;
        Pointer<McAccess> mcAccess2((((slot << 3) + slot) << 2) + 0x1da8280);
        Pointer<MemoryCardInfo> memoryCardInfo(mcAccess2.address + 1236);
        w.saveMenu.message = 0;
        if (!mcAccess2->cards[0].present)
        {
            at_104698(0x29eb90);
            w.saveMenu.message = 14;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            return 0;
        }
        if (memoryCardInfo->cardType != 2)
        {
            at_104698(0x29eba0);
            w.saveMenu.message = 14;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            return 0;
        }
        int word1C = w.saveMenu.word1C;
        if ((word1C == 1 || w.saveMenu.mode == 2) && (!memoryCardInfo->gameDirFound || !memoryCardInfo->formatted))
        {
            w.saveMenu.message = 12;
            w.saveMenu.step = 14;
            return 1;
        }
        if (word1C == 2 && !memoryCardInfo->gameDirFound && int(memoryCardInfo->freeClusters) < 400 && memoryCardInfo->formatted)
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
            CMemoryCardAccess_SetFuncNo(0x1da8280, 13);
        }
        else
        {
            CMemoryCardAccess_SetFuncNo(0x1da8280, 4);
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
        at_1033b0(self->saveImage, world().saveDataPtr, 0x131c0);
        CSaveData_ConvertConfig(self->saveImage, 0x1da0880);
        int n = self->saveImage + 0x131c0;
        at_105568(n);
        self->checksums = n + 32;
        int saveImage = self->saveImage;
        int checksums = self->checksums;
        at_103568(checksums, 0, 1223);
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (uint32_t(i2) >= 0x131c0)
            {
                self->infoBuffer = ((checksums >> 6) + 1) << 6;
                self->readBuffer = self->infoBuffer;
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
        int port = self->port;
        int step = self->step;
        if (step == 3)
        {
            if (at_11e700(1, frame + 0x28, frame + 0x2c))
            {
                int command = Pointer<McSyncCommand>(frame + 0x28)->command;
                if (command != 3 || (command == 3 && int(Pointer<McSyncResult>(frame + 0x2c)->result) < 0))
                    return -1;
                if (CSaveData_InvertConfig(world().saveDataPtr, 0x1da0880))
                {
                    for (int i = 0; turn(i < 12); i++)
                    {
                    }
                }
                return 1;
            }
        }
        else if (step != 2)
        {
            if (step != 1)
            {
                if (!step)
                {
                    if (at_11e218(port, 1, self.address + 60, 1))
                        return -1;
                    self->step++;
                }
            }
            else if (at_11e700(1, frame + 0x28, frame + 0x2c))
            {
                int command2 = Pointer<McSyncCommand>(frame + 0x28)->command;
                if (command2 != 2 || (command2 == 2 && int(Pointer<McSyncResult>(frame + 0x2c)->result) < 0))
                    return -1;
                self->fd = Pointer<McSyncResult>(frame + 0x2c)->result;
                self->totalBytes = 64;
                at_103568(0x1da0880, 0, self->totalBytes + 64);
                sysConfig().lastSave0 = 1;
                self->doneBytes = 0;
                if (at_11e4e8(self->fd, 0x1da0880, self->totalBytes))
                    return -1;
                self->step++;
            }
        }
        else if (at_11e700(1, frame + 0x28, frame + 0x2c))
        {
            int command3 = Pointer<McSyncCommand>(frame + 0x28)->command;
            if (command3 != 5 || (command3 == 5 && int(Pointer<McSyncResult>(frame + 0x2c)->result) < 0))
                return -1;
            self->doneBytes += Pointer<McSyncResult>(frame + 0x2c)->result;
            if (int(self->doneBytes) >= int(self->totalBytes))
            {
                if (at_11e338(self->fd))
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
        int n, alreadyGetMardanWeapon, partySize, i, i2, half16, n2, n3, points, dngStatus2;
        int n4, message, half14, half18, half182, half183, n5, dngStatus3, n6, whatIsKindofItem;
        int i3, i4, n7, i5, i6, packSize, whoIsWeaponEquip, i7, i8, half12;
        int half184, i9, half142;
        Pointer<CDngStatusData> dngStatus;
        Pointer<FishExchangeItem> exchangeItemList, exchangeItemList2, exchangeItemList3, exchangeItemList4;
        Pointer<ItemInfo> commonItemInfo, commonItemInfo2, commonItemInfo3;
        Pointer<AttachList> attachList;
        Pointer<WeaponHave> weaponHave;
        n = 0;
        ReadBG();
        alreadyGetMardanWeapon = AlreadyGetMardanWeapon();
        dngStatus = Pointer<CDngStatusData>(CSaveData_GetDngStatus(w.saveDataPtr));
        partySize = int8_t(dngStatus->partySize);
        if (partySize <= 0)
            partySize = 1;
        i = partySize + 25;
        i2 = partySize + 22;
        if (alreadyGetMardanWeapon == 1)
        {
            i++;
            i2++;
        }
        half16 = w.fishMenu.half16;
        if (half16 == 5)
        {
            if (CGamePad_Down(0x1cbc540, 96))
            {
                w.fishMenu.half16 = 3;
                ComMenuSePlay(2);
            }
            n2 = w.fishMenu.half06 + 203;
            if (commonMenuMes1().mesId != n2)
                ClsMes_MakeMesWin(0x1da0b90, n2);
        }
        else if (half16 == 4)
        {
            if (CGamePad_Down(0x1cbc540, 20480))
            {
                if (w.fishMenu.half12)
                    w.fishMenu.half12 = 0;
                else
                    w.fishMenu.half12 = 1;
                ComMenuSePlay(0);
            }
            if (CGamePad_Down(0x1cbc540, 64))
            {
                n3 = 1;
                exchangeItemList = Pointer<FishExchangeItem>(GetExchangeItemList(w.fishMenu.half14));
                if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == i)
                    exchangeItemList = Pointer<FishExchangeItem>(GetExchangeItemList(32));
                if (!exchangeItemList)
                {
                    ComMenuSePlay(2);
                    goto L1;
                }
                points = exchangeItemList->points;
                if (w.fishMenu.word08 < points)
                    n3 = 0;
                if (w.fishMenu.half12)
                    ComMenuSePlay(2);
                else if (!n3)
                    ComMenuSePlay(2);
                else
                {
                    ComMenuSePlay(154);
                    dngStatus2 = CSaveData_GetDngStatus(w.saveDataPtr);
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
                n4 = w.fishMenu.half14 - w.fishMenu.half18;
                w.fishMenu.word0C = (((n4 << 4) + n4) << 1) + 126;
                w.fishMenu.half16 = 3;
            }
            else if (CGamePad_Down(0x1cbc540, 32))
            {
                ComMenuSePlay(2);
                w.fishMenu.half16 = 3;
            }
            exchangeItemList2 = Pointer<FishExchangeItem>(GetExchangeItemList(w.fishMenu.half14));
            if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == i)
                exchangeItemList2 = Pointer<FishExchangeItem>(GetExchangeItemList(32));
            if (exchangeItemList2)
            {
                commonItemInfo = Pointer<ItemInfo>(GetCommonItemInfo(exchangeItemList2->item));
                if (commonItemInfo)
                {
                    message = int16_t(commonItemInfo->message);
                    if (commonMenuMes1().mesId != 202 || commonMenuMes1().textVars[0] != message + 100 || commonMenuMes1().numbers[0] != exchangeItemList2->points)
                    {
                        commonMenuMes1().mesId = -1;
                        commonMenuMes1().textVars[0] = message + 100;
                        commonMenuMes1().numbers[0] = exchangeItemList2->points;
                        ClsMes_MakeMesWin(0x1da0b90, 202);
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
            half14 = w.fishMenu.half14;
            half18 = w.fishMenu.half18;
            if (CGamePad_Down(0x1cbc540, 8202))
            {
                w.fishMenu.half18 += 5;
                w.fishMenu.half14 += 5;
            }
            if (CGamePad_Down(0x1cbc540, 32773))
            {
                w.fishMenu.half18 -= 5;
                w.fishMenu.half14 -= 5;
                if (w.fishMenu.half14 < 0 || w.fishMenu.half18 < 0)
                {
                    w.fishMenu.half14 = 0;
                    w.fishMenu.half18 = 0;
                }
            }
            if (CGamePad_Down(0x1cbc540, 4096))
            {
                w.fishMenu.half14--;
                if (w.fishMenu.half14 < 0)
                    w.fishMenu.half14 = 0;
                half182 = w.fishMenu.half18;
                if (w.fishMenu.half14 < half182)
                    w.fishMenu.half18 = half182 - 1;
                if (w.fishMenu.half18 < 0)
                {
                    w.fishMenu.half18 = 0;
                    w.fishMenu.half14 = 0;
                }
            }
            if (CGamePad_Down(0x1cbc540, 16384))
            {
                w.fishMenu.half14++;
                if (i < w.fishMenu.half14)
                    w.fishMenu.half14 = i;
                half183 = w.fishMenu.half18;
                if (half183 < w.fishMenu.half14 - 4)
                {
                    w.fishMenu.half18 = half183 + 1;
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
            exchangeItemList3 = Pointer<FishExchangeItem>(GetExchangeItemList(w.fishMenu.half14));
            if (alreadyGetMardanWeapon == 1 && w.fishMenu.half14 == i)
                exchangeItemList3 = Pointer<FishExchangeItem>(GetExchangeItemList(32));
            if (exchangeItemList3)
            {
                commonItemInfo2 = Pointer<ItemInfo>(GetCommonItemInfo(exchangeItemList3->item));
                if (commonItemInfo2)
                {
                    n5 = int16_t(commonItemInfo2->message) + 500;
                    if (commonMenuMes2().mesId != n5)
                        ClsMes_MakeMesWin(0x1da2350, n5);
                }
            }
            if (CGamePad_Down(0x1cbc540, 64))
            {
                dngStatus3 = CSaveData_GetDngStatus(w.saveDataPtr);
                n6 = 0;
                whatIsKindofItem = WhatIsKindofItem(exchangeItemList3->item);
                i3 = 0;
                if (whatIsKindofItem == 2)
                {
                    attachList = Pointer<AttachList>(dngStatus3 + 34044);
                    i4 = 0;
                    while (turn(i3 < 40))
                    {
                        if (int16_t(attachList[i3].itemId) >= 81)
                            i4++;
                        i3++;
                    }
                    if (i4 >= 40)
                        n6 = 1;
                }
                else if (whatIsKindofItem != 1)
                {
                    if (!whatIsKindofItem)
                    {
                        n7 = dngStatus3 + 17248;
                        for (i5 = 0; turn(i5 < 3); i5++)
                            i3 += int16_t(Element(CDngStatusData, slotCounts, uint32_t((i5 << 1) + n7 + 8)));
                        i6 = 0;
                        for (;;)
                        {
                            packSize = int8_t(Member(CDngStatusData, packSize, uint32_t(n7)));
                            if (i6 >= packSize)
                                break;
                            loopTurned();
                            if (int16_t(Element(CDngStatusData, items, uint32_t((i6 << 1) + n7 + 14))) >= 132)
                                i3++;
                            i6++;
                        }
                        if (i3 >= packSize)
                            n6 = 1;
                    }
                }
                else
                {
                    whoIsWeaponEquip = WhoIsWeaponEquip(exchangeItemList3->item);
                    i7 = 0;
                    weaponHave = Pointer<WeaponHave>(dngStatus3 + whoIsWeaponEquip * 2728 + 17676);
                    for (i8 = 0; turn(i8 < 10); i8++)
                    {
                        if (int16_t(weaponHave[i8].weaponId) >= 257)
                            i7++;
                    }
                    if (i7 >= 10)
                        n6 = 1;
                }
                if (w.fishMenu.word08 < exchangeItemList3->points)
                {
                    w.fishMenu.half16 = 5;
                    w.fishMenu.half06 = 14;
                    ComMenuSePlay(2);
                }
                else if (n6)
                {
                    w.fishMenu.half06 = whatIsKindofItem;
                    w.fishMenu.half16 = 5;
                    ComMenuSePlay(2);
                }
                else
                {
                    w.fishMenu.half12 = 1;
                    half12 = w.fishMenu.half12;
                    w.fishMenu.word0C = (((half12 << 3) + half12) << 2) + 258;
                    w.fishMenu.half16 = 4;
                    ComMenuSePlay(1);
                }
            }
            else if (CGamePad_Down(0x1cbc540, 32))
            {
                w.fishMenu.half16 = 1;
                w.fishMenu.word20 = 0;
                ComMenuSePlay(2);
            }
            half184 = w.fishMenu.half18;
            if (half18 != half184)
            {
                exchangeItemList4 = Pointer<FishExchangeItem>(GetExchangeItemList(half184));
                for (i9 = 0; turn(i9 < 5); i9++)
                {
                    if (alreadyGetMardanWeapon == 1)
                    {
                        half142 = w.fishMenu.half14;
                        if (half142 == w.fishMenu.half18 + i9 && half142 == i)
                            exchangeItemList4 = Pointer<FishExchangeItem>(GetExchangeItemList(32));
                    }
                    if (!exchangeItemList4)
                        at_104698(0x29d450);
                    else
                    {
                        commonItemInfo3 = Pointer<ItemInfo>(GetCommonItemInfo(exchangeItemList4->item));
                        if (commonItemInfo3)
                        {
                            Element(ClsMes, textVars, uint32_t((i9 << 2) + 0x1da69b0)) = int16_t(commonItemInfo3->message) + 100;
                            exchangeItemList4 = Pointer<FishExchangeItem>(exchangeItemList4.address + 4);
                        }
                    }
                }
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(0x1da52d0, 200);
            }
        }
    L1:
        w.cursorVibeCnt++;
        if (int(w.cursorVibeCnt) < 0x66ff300)
            return n;
        w.cursorVibeCnt = 0;
        return n;
    }

    // int CMemoryCardAccess::LoadFromMc(int): a save read from the card into the save data (its version checked).
    DC_FUNCTION(0x216240, "LoadFromMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_LoadFromMc, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0x120> frame;
        World &w = world();
        int step, n, command, command2, command3, n2, n3, i, readBuffer, i2;
        int i3, i4;
        step = self->step;
        if (step != 3)
        {
            if (step != 2)
            {
                if (step != 1)
                {
                    if (!step)
                    {
                        at_105568(frame + 0x50);
                        strcat(frame + 0x50, 0x29e6a8);
                        n = frame + 0x50;
                        at_105058(n, n);
                        if (at_11e218(self->port, 1, frame + 0x50, 1))
                            return -1;
                        self->step++;
                    }
                }
                else if (at_11e700(1, frame + 0x11c, frame + 0x118))
                {
                    command = Pointer<McSyncCommand>(frame + 0x11c)->command;
                    if (command != 2 || (command == 2 && int(Pointer<McSyncResult>(frame + 0x118)->result) < 0))
                        return -1;
                    self->fd = Pointer<McSyncResult>(frame + 0x118)->result;
                    self->totalBytes = 0x136a7;
                    at_103568(self->readBuffer, 0, self->totalBytes + 64);
                    self->doneBytes = 0;
                    if (at_11e4e8(self->fd, self->readBuffer, self->totalBytes))
                        return -1;
                    self->step++;
                }
            }
            else if (at_11e700(1, frame + 0x11c, frame + 0x118))
            {
                command2 = Pointer<McSyncCommand>(frame + 0x11c)->command;
                if (command2 != 5 || (command2 == 5 && int(Pointer<McSyncResult>(frame + 0x118)->result) < 0))
                    return -1;
                self->doneBytes += Pointer<McSyncResult>(frame + 0x118)->result;
                if (int(self->doneBytes) >= int(self->totalBytes))
                {
                    if (at_11e338(self->fd))
                        return -1;
                    self->step++;
                }
            }
        }
        else if (at_11e700(1, frame + 0x11c, frame + 0x118))
        {
            command3 = Pointer<McSyncCommand>(frame + 0x11c)->command;
            if (command3 != 3 || (command3 == 3 && int(Pointer<McSyncResult>(frame + 0x118)->result) < 0))
                return -1;
            n2 = 1;
            n3 = self->readBuffer + 0x131c0;
            CMemoryCardAccess_GetVersion(self);
            at_105568(frame + 0xd0);
            at_1033b0(frame + 0xf0, n3, 32);
            if (int8_t(*Pointer<uint8_t>(frame + 0xf0)) != int8_t(*Pointer<uint8_t>(frame + 0xd0)))
            {
                n2 = 0;
                at_104698(0x29e848);
            }
            else if (!at_105420(frame + 0xd0, frame + 0xf0))
            {
                i = n3 + 32;
                readBuffer = self->readBuffer;
                i2 = 0;
                i3 = 0;
                for (;;)
                {
                    if (uint32_t(i3) >= 0x131c0)
                        goto L1;
                    loopTurned();
                    i2 = int8_t(i2 + int8_t(*Pointer<uint8_t>(readBuffer)));
                    readBuffer++;
                    i4 = i3 & 63;
                    if (i3 < 0 && i4)
                        i4 -= 64;
                    if (i4 == 63)
                    {
                        if (int8_t(i2) != int8_t(*Pointer<uint8_t>(i)))
                            break;
                        i++;
                        i2 = 0;
                    }
                    i3++;
                }
                at_104698(0x29e830);
                n2 = 0;
            }
        L1:
            if (!n2)
                return -1;
            at_1033b0(w.saveDataPtr, self->readBuffer, 0x131c0);
            Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr))->cardSlot = a1;
            return 1;
        }
        return 0;
    }

    // void InitSaveFileInfoTbl(): the save files' table cleared.
    DC_FUNCTION(0x2134c0, "InitSaveFileInfoTbl__Fv", void, InitSaveFileInfoTbl, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 99)
                return;
            loopTurned();
            int n = i << 6;
            at_103568(n + 0x1d9ef80, 0, 64);
            *Pointer<uint8_t>(n + 0x1d9efa0) = 0;
            i++;
        }
    }

    // int SaveEnableCheck(): whether a save can be made (a card, room on it).
    DC_FUNCTION(0x223ac0, "SaveEnableCheck__Fv", int, SaveEnableCheck, ())
    {
        if (CMemoryCardAccess_InitForMC(0x1da8280))
            return 0;
        int n = 0;
        int n2 = 0;
        for (int i = 0; turn(i < 2); i++)
        {
            mcAccess().slot = i;
            CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
            int step;
            do
            {
                step = CMemoryCardAccess_Step(0x1da8280);
            } while (turn(!step));
            if (step >= 0)
            {
                int slot = mcAccess().slot;
                Pointer<MemoryCardInfo> memoryCardInfo((((slot << 3) + slot) << 2) + 0x1da8754);
                if (McCheckMCPs2(memoryCardInfo))
                {
                    n = 1;
                    if (!memoryCardInfo->formatted)
                        return 1;
                    CMemoryCardAccess_SetFuncNo(0x1da8280, 2);
                    int step2;
                    do
                    {
                        step2 = CMemoryCardAccess_Step(0x1da8280);
                    } while (turn(!step2));
                    if (step2 >= 0)
                    {
                        if (memoryCardInfo->gameDirFound)
                            return 1;
                        int freeClusters = memoryCardInfo->freeClusters;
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
        return (a0 << 2) + 0x2929d0;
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
            int word202 = w.fishMenu.word20;
            n = (word202 << 1) + 64;
            n2 = 128 - (word202 << 2);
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
            return int8_t(*Pointer<uint8_t>(a0 + 0x292aa0)) + 30;
        return 0;
    }

    // InitFishRecordView(P *, int, int): it calls MenuCalcBufAlignment, StartReadBG, LoadFileBGMenuData,
    // CTextureManager::GetTexture, CGamePad::SetAutoRepeat, CGamePad::MenuModeOn.
    DC_FUNCTION(0x1f2e80, "InitFishRecordView__FP1Pii", int, InitFishRecordView, (int a0, int a1, int a2))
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
        LoadFileBGMenuData(0x29d468, menuCalcBufAlignment);
        w.fishRecord.texturesEntered = 0;
        w.fishRecord.column = 0;
        w.fishRecord.row = 0;
        w.fishRecord.frames = 0;
        w.fishRecord.state = 0;
        w.stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d160, -1);
        CGamePad_SetAutoRepeat(0x1cbc540, 61440, 30, 5);
        CGamePad_MenuModeOn(0x1cbc540, 120);
        return 0x1cc0000;
    }

    // DrawMenuNothing(int, int, int, int, char *, int, int): it calls CTextureManager::GetTexture, DrawMenu2DSprite.
    DC_FUNCTION(0x20c070, "DrawMenuNothing__FiiiiPcii", void, DrawMenuNothing, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0x1e0> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, a4, -1);
        int n = a2 - 36;
        int n2 = a3 - 36;
        int n3 = 0;
        int n4 = 0;
        if (!a5)
        {
            n3 = 212;
            n4 = 345;
        }
        Pointer<IntRect>(frame + 0xd0)->x = n3;
        Member(IntRect, y, frame + 0xd4) = n4;
        Member(IntRect, w, frame + 0xd8) = 18;
        Member(IntRect, h, frame + 0xdc) = 18;
        Pointer<IntRect>(frame + 0xc0)->x = a0;
        Member(IntRect, y, frame + 0xc4) = a1;
        Member(IntRect, w, frame + 0xc8) = 18;
        Member(IntRect, h, frame + 0xcc) = 18;
        DrawMenu2DSprite(texture2, frame + 0xc0, frame + 0xd0, a6);
        Pointer<IntRect>(frame + 0xf0)->x = n3 + 16;
        Member(IntRect, y, frame + 0xf4) = n4;
        Member(IntRect, w, frame + 0xf8) = 4;
        Member(IntRect, h, frame + 0xfc) = 18;
        Pointer<IntRect>(frame + 0xe0)->x = a0 + 18;
        Member(IntRect, y, frame + 0xe4) = a1;
        Member(IntRect, w, frame + 0xe8) = n;
        Member(IntRect, h, frame + 0xec) = 18;
        DrawMenu2DSprite(texture2, frame + 0xe0, frame + 0xf0, a6);
        Pointer<IntRect>(frame + 0x110)->x = n3 + 18;
        Member(IntRect, y, frame + 0x114) = n4;
        Member(IntRect, w, frame + 0x118) = 18;
        Member(IntRect, h, frame + 0x11c) = 18;
        uint32_t n5 = a0 + 18 + n;
        Pointer<IntRect>(frame + 0x100)->x = n5;
        Member(IntRect, y, frame + 0x104) = a1;
        Member(IntRect, w, frame + 0x108) = 18;
        Member(IntRect, h, frame + 0x10c) = 18;
        DrawMenu2DSprite(texture2, frame + 0x100, frame + 0x110, a6);
        Pointer<IntRect>(frame + 0x130)->x = n3;
        Member(IntRect, y, frame + 0x134) = n4 + 14;
        Member(IntRect, w, frame + 0x138) = 18;
        Member(IntRect, h, frame + 0x13c) = 4;
        Pointer<IntRect>(frame + 0x120)->x = a0;
        Member(IntRect, y, frame + 0x124) = a1 + 18;
        Member(IntRect, w, frame + 0x128) = 18;
        Member(IntRect, h, frame + 0x12c) = n2;
        DrawMenu2DSprite(texture2, frame + 0x120, frame + 0x130, a6);
        Pointer<IntRect>(frame + 0x150)->x = n3 + 18;
        Member(IntRect, y, frame + 0x154) = n4 + 14;
        Member(IntRect, w, frame + 0x158) = 18;
        Member(IntRect, h, frame + 0x15c) = 4;
        Pointer<IntRect>(frame + 0x140)->x = n5;
        Member(IntRect, y, frame + 0x144) = a1 + 18;
        Member(IntRect, w, frame + 0x148) = 18;
        Member(IntRect, h, frame + 0x14c) = n2;
        DrawMenu2DSprite(texture2, frame + 0x140, frame + 0x150, a6);
        Pointer<IntRect>(frame + 0x170)->x = n3;
        Member(IntRect, y, frame + 0x174) = n4 + 18;
        Member(IntRect, w, frame + 0x178) = 18;
        Member(IntRect, h, frame + 0x17c) = 18;
        Pointer<IntRect>(frame + 0x160)->x = a0;
        int n6 = a1 + 18 + n2;
        Member(IntRect, y, frame + 0x164) = n6;
        Member(IntRect, w, frame + 0x168) = 18;
        Member(IntRect, h, frame + 0x16c) = 18;
        DrawMenu2DSprite(texture2, frame + 0x160, frame + 0x170, a6);
        Pointer<IntRect>(frame + 0x190)->x = n3 + 16;
        Member(IntRect, y, frame + 0x194) = n4 + 18;
        Member(IntRect, w, frame + 0x198) = 4;
        Member(IntRect, h, frame + 0x19c) = 18;
        Pointer<IntRect>(frame + 0x180)->x = a0 + 18;
        Member(IntRect, y, frame + 0x184) = n6;
        Member(IntRect, w, frame + 0x188) = n;
        Member(IntRect, h, frame + 0x18c) = 18;
        DrawMenu2DSprite(texture2, frame + 0x180, frame + 0x190, a6);
        Pointer<IntRect>(frame + 0x1b0)->x = n3 + 18;
        Member(IntRect, y, frame + 0x1b4) = n4 + 18;
        Member(IntRect, w, frame + 0x1b8) = 18;
        Member(IntRect, h, frame + 0x1bc) = 18;
        Pointer<IntRect>(frame + 0x1a0)->x = n5;
        Member(IntRect, y, frame + 0x1a4) = n6;
        Member(IntRect, w, frame + 0x1a8) = 18;
        Member(IntRect, h, frame + 0x1ac) = 18;
        DrawMenu2DSprite(texture2, frame + 0x1a0, frame + 0x1b0, a6);
        Pointer<IntRect>(frame + 0x1d0)->x = 250;
        Member(IntRect, y, frame + 0x1d4) = 466;
        Member(IntRect, w, frame + 0x1d8) = 134;
        Member(IntRect, h, frame + 0x1dc) = 34;
        Pointer<IntRect>(frame + 0x1c0)->x = a0 - 51 + (n >> 1);
        Member(IntRect, y, frame + 0x1c4) = a1 - 1 + (n2 >> 1);
        Member(IntRect, w, frame + 0x1c8) = 134;
        Member(IntRect, h, frame + 0x1cc) = 34;
        DrawMenu2DSprite(texture2, frame + 0x1c0, frame + 0x1d0, a6);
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
        Pointer<MenuIconInfo> menuIconInfo(GetMenuIconInfo(int8_t(*Pointer<uint8_t>(a0 + 0x2a20f8))));
        int n = a0 << 3;
        int fptosi2 = fptosi(asFloat(Pointer<IconPlace>(n + 0x1d9ef20)->x) - 6.0f);
        int fptosi3 = fptosi(asFloat(Member(IconPlace, y, uint32_t(n + 0x1d9ef24))) - 4.0f);
        DrawMainMenuIcon(fptosi2, fptosi3, int16_t(menuIconInfo->selectedIcon), 1, 128, 128);
    }

    // GetOpenAttribute(char *): it calls strcmp, printf.
    DC_FUNCTION(0x213540, "GetOpenAttribute__FPc", int, GetOpenAttribute, (int a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 99)
                return 0;
            loopTurned();
            if (!at_105420(a0, (i << 6) + 0x1d9efa0))
            {
                at_104698(0x29e4b0);
                return 1;
            }
            i++;
        }
    }

    // CMemoryCardAccess::InitForMC(): it calls sceMcInit, CMemoryCardAccess::Initialize, InitSaveFileInfoTbl, printf.
    DC_ROUTINE(0x213750, "InitForMC__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213770: goto L213770;
        case 0x213780: goto L213780;
        case 0x213788: goto L213788;
        case 0x2137cc: goto L2137cc;
        case 0x2137ec: goto L2137ec;
        case 0x213808: goto L213808;
        case 0x213824: goto L213824;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        if (call.callGuest(8, 0x11df80, 0x213770)) // sceMcInit
            return;
    L213770:
        r[16] = r[2];
        r[4] = r[18];
        if (call.callGuest(8, 0x2135d0, 0x213780)) // CMemoryCardAccess::Initialize
            return;
    L213780:
        if (call.callGuest(8, 0x2134c0, 0x213788)) // InitSaveFileInfoTbl
            return;
    L213788:
        r[2].ud[0] = sx(0xffffff87);
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(0xffffff88);
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff9b);
                if (r[16].ud[0] != r[2].ud[0])
                {
                    if (r[16].ud[0] != 0)
                    {
                        goto L213824;
                    }
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e550;
                    if (call.callGuest(8, 0x104698, 0x2137cc)) // printf
                        return;
                L2137cc:
                    r[17] = {};
                    goto L213824;
                }
                r[17].ud[0] = 1;
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e580;
                if (call.callGuest(8, 0x104698, 0x2137ec)) // printf
                    return;
            L2137ec:
                goto L213824;
            }
            r[17].ud[0] = 1;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e5a0;
            if (call.callGuest(8, 0x104698, 0x213808)) // printf
                return;
        L213808:
        }
        else
        {
            r[17].ud[0] = 1;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e5c0;
            if (call.callGuest(8, 0x104698, 0x213824)) // printf
                return;
        }
    L213824:
        r[2] = r[17];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x213750, 0x213770, 0x213780, 0x213788, 0x2137cc, 0x2137ec, 0x213808, 0x213824);

    // CMemoryCardAccess::SetIconData(MC_ICON_DATA *): it calls memcpy.
    DC_FUNCTION(0x213990, "SetIconData__17CMemoryCardAccessFP12MC_ICON_DATA", int, CMemoryCardAccess_SetIconData, (int self, int a1))
    {
        at_1033b0(self + 1200, a1, 12);
        at_1033b0(self + 1212, a1 + 12, 12);
        return at_1033b0(self + 1224, a1 + 24, 12);
    }

    // CMemoryCardAccess::SaveSysConfig(): it calls sceMcOpen, sceMcSync, printf, sceMcWrite, sceMcFlush, sceMcClose.
    DC_FUNCTION(0x2145d0, "SaveSysConfig__17CMemoryCardAccessFv", int, CMemoryCardAccess_SaveSysConfig, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x40> frame;
        int port = self->port;
        int step = self->step;
        if (step == 4)
        {
            if (at_11e700(1, frame + 0x38, frame + 0x3c))
            {
                int command = Pointer<McSyncCommand>(frame + 0x38)->command;
                if (command == 3 && (command != 3 || int(Pointer<McSyncResult>(frame + 0x3c)->result) >= 0))
                    return 1;
                return -1;
            }
        }
        else if (step == 3)
        {
            if (at_11e700(1, frame + 0x38, frame + 0x3c))
            {
                int command2 = Pointer<McSyncCommand>(frame + 0x38)->command;
                if (command2 != 10 || (command2 == 10 && int(Pointer<McSyncResult>(frame + 0x3c)->result) < 0))
                    return -1;
                if (at_11e338(self->fd))
                    return -1;
                self->step++;
            }
        }
        else if (step != 2)
        {
            if (step != 1)
            {
                if (!step)
                {
                    if (at_11e218(port, 1, self.address + 60, 2))
                        return -1;
                    self->step++;
                }
            }
            else if (at_11e700(1, frame + 0x38, frame + 0x3c))
            {
                int command3 = Pointer<McSyncCommand>(frame + 0x38)->command;
                if (command3 != 2 || (command3 == 2 && int(Pointer<McSyncResult>(frame + 0x3c)->result) < 0))
                    return -1;
                self->fd = Pointer<McSyncResult>(frame + 0x3c)->result;
                self->fd = Pointer<McSyncResult>(frame + 0x3c)->result;
                self->doneBytes = 0;
                self->totalBytes = 64;
                for (int i = 0; turn(i < 18); i++)
                    at_104698(0x29e650);
                if (at_11e5c0(self->fd, 0x1da0880, self->totalBytes))
                    return -1;
                self->step++;
            }
        }
        else if (at_11e700(1, frame + 0x38, frame + 0x3c))
        {
            int command4 = Pointer<McSyncCommand>(frame + 0x38)->command;
            if (command4 != 6 || (command4 == 6 && int(Pointer<McSyncResult>(frame + 0x3c)->result) < 0))
                return -1;
            self->doneBytes += Pointer<McSyncResult>(frame + 0x3c)->result;
            if (int(self->doneBytes) >= int(self->totalBytes))
            {
                if (at_11ed38(self->fd))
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
        int n, saveFileInfoFromMc;
        if (!self->step)
        {
            if (!at_11e700(1, 0, frame + 0x3c))
                goto L1;
            self->step++;
            at_103568(self.address + 1308, 0, 672);
        }
        n = int(self->step - 1) >> 2;
        saveFileInfoFromMc = CMemoryCardAccess_GetSaveFileInfoFromMc(self, n);
        if (saveFileInfoFromMc == 1 && n + 1 >= 12)
            return 1;
        if (saveFileInfoFromMc < 0)
            return -1;
    L1:
        return 0;
    }

    // CMemoryCardAccess::CheckFileNo(int): it calls strcpy, strcat, sprintf, GetOpenAttribute.
    DC_FUNCTION(0x215b10, "CheckFileNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_CheckFileNo, (int self, int a1))
    {
        Frame<0x40> frame;
        if (a1 < 0)
            return 0;
        at_105568(frame + 0x20);
        strcat(frame + 0x20, 0x29e6a8);
        int n = frame + 0x20;
        at_105058(n, n);
        return GetOpenAttribute(frame + 0x20);
    }

    // CMemoryCardAccess::SaveToMc(int): it calls strcpy, strcat, sprintf, GetOpenAttribute, sceMcOpen, printf,
    // sceMcSync, sceMcWrite and others.
    DC_ROUTINE(0x215b90, "SaveToMc__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x215bbc: goto L215bbc;
        case 0x215bd0: goto L215bd0;
        case 0x215be4: goto L215be4;
        case 0x215c10: goto L215c10;
        case 0x215c94: goto L215c94;
        case 0x215d44: goto L215d44;
        case 0x215de8: goto L215de8;
        case 0x215e68: goto L215e68;
        case 0x215f24: goto L215f24;
        case 0x215fa0: goto L215fa0;
        case 0x215fe8: goto L215fe8;
        case 0x2160a4: goto L2160a4;
        case 0x216148: goto L216148;
        case 0x2161c8: goto L2161c8;
        case 0x215c34: goto L215c34;
        case 0x215c54: goto L215c54;
        case 0x215c88: goto L215c88;
        case 0x215ca8: goto L215ca8;
        case 0x215cd4: goto L215cd4;
        case 0x215d1c: goto L215d1c;
        case 0x215d58: goto L215d58;
        case 0x215dc0: goto L215dc0;
        case 0x215dfc: goto L215dfc;
        case 0x215e40: goto L215e40;
        case 0x215e7c: goto L215e7c;
        case 0x215ec4: goto L215ec4;
        case 0x215ed8: goto L215ed8;
        case 0x215efc: goto L215efc;
        case 0x215f38: goto L215f38;
        case 0x215fb8: goto L215fb8;
        case 0x215ffc: goto L215ffc;
        case 0x216054: goto L216054;
        case 0x21607c: goto L21607c;
        case 0x2160b8: goto L2160b8;
        case 0x216120: goto L216120;
        case 0x21615c: goto L21615c;
        case 0x2161a0: goto L2161a0;
        case 0x2161dc: goto L2161dc;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[18].uw[0] + 0x5c);
        if (call.callGuest(8, 0x105568, 0x215bbc)) // strcpy
            return;
    L215bbc:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e6a8;
        if (call.callGuest(8, 0x1052f0, 0x215bd0)) // strcat
            return;
    L215bd0:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x215be4)) // sprintf
            return;
    L215be4:
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
        r[1].ud[0] = r[4].ud[0] < 0xb ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29e800;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x215c10: goto L215c10;
                case 0x215c94: goto L215c94;
                case 0x215d44: goto L215d44;
                case 0x215de8: goto L215de8;
                case 0x215e68: goto L215e68;
                case 0x215f24: goto L215f24;
                case 0x215fa0: goto L215fa0;
                case 0x215fe8: goto L215fe8;
                case 0x2160a4: goto L2160a4;
                case 0x216148: goto L216148;
                case 0x2161c8: goto L2161c8;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L215c10:
            r[1].ud[0] = 0x1da0000;
            sysConfig(call.ram).lastSave0 = static_cast<uint8_t>(r[17].uw[0]);
            r[1].ud[0] = 0x1da0000;
            sysConfig(call.ram).lastSave1 = static_cast<uint8_t>(r[17].uw[0]);
            r[1].ud[0] = 0x1da0000;
            sysConfig(call.ram).lastSave2 = static_cast<uint8_t>(r[17].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x213540, 0x215c34)) // GetOpenAttribute
                return;
        L215c34:
            r[7].ud[0] = 2;
            r[3].ud[0] = 0x202;
            if (r[2].ud[0] == 0) r[7].ud[0] = r[3].ud[0];
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x11e218, 0x215c54)) // sceMcOpen
                return;
        L215c54:
            DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac) = r[2].uw[0];
            r[5].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
            if (r[5].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                goto L216220;
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e7d8;
            if (call.callGuest(8, 0x104698, 0x215c88)) // printf
                return;
        L215c88:
            r[2].ud[0] = sx(0xffffffff);
            goto L216224;
        L215c94:
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0xac);
            r[6].ud[0] = sx(call.sp() + 0xa8);
            if (call.callGuest(8, 0x11e700, 0x215ca8)) // sceMcSync
                return;
        L215ca8:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e7e8;
                    r[5].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                    if (call.callGuest(8, 0x104698, 0x215cd4)) // printf
                        return;
                L215cd4:
                    goto L216220;
                }
                r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216224;
                }
                DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]) = r[2].uw[0];
                DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = 0;
                r[2].ud[0] = 0x10000;
                r[2].ud[0] = r[2].ud[0] | 0x36a7;
                DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[18].uw[0]));
                r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]));
                if (call.callGuest(8, 0x11e5c0, 0x215d1c)) // sceMcWrite
                    return;
            L215d1c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                    goto L216220;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L216224;
            L215d44:
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(call.sp() + 0xac);
                r[6].ud[0] = sx(call.sp() + 0xa8);
                if (call.callGuest(8, 0x11e700, 0x215d58)) // sceMcSync
                    return;
            L215d58:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L215d84;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                        if (sd(r[2].ud[0]) < 0)
                        {
                        L215d84:
                            r[2].ud[0] = sx(0xffffffff);
                            goto L216224;
                        }
                    }
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) + DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                    DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]));
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]))) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                        if (call.callGuest(8, 0x11ed38, 0x215dc0)) // sceMcFlush
                            return;
                    L215dc0:
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                            DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                            goto L216220;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        goto L216224;
                    L215de8:
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(call.sp() + 0xac);
                        r[6].ud[0] = sx(call.sp() + 0xa8);
                        if (call.callGuest(8, 0x11e700, 0x215dfc)) // sceMcSync
                            return;
                    L215dfc:
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                            r[2].ud[0] = 0xa;
                            if (r[3].ud[0] != r[2].ud[0])
                                goto L215e28;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                if (sd(r[2].ud[0]) < 0)
                                {
                                L215e28:
                                    r[2].ud[0] = sx(0xffffffff);
                                    goto L216224;
                                }
                            }
                            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                            if (call.callGuest(8, 0x11e338, 0x215e40)) // sceMcClose
                                return;
                        L215e40:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                                DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                goto L216220;
                            }
                            r[2].ud[0] = sx(0xffffffff);
                            goto L216224;
                        L215e68:
                            r[4].ud[0] = 1;
                            r[5].ud[0] = sx(call.sp() + 0xac);
                            r[6].ud[0] = sx(call.sp() + 0xa8);
                            if (call.callGuest(8, 0x11e700, 0x215e7c)) // sceMcSync
                                return;
                        L215e7c:
                            if (r[2].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] != r[2].ud[0])
                                    goto L215ea8;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                    if (sd(r[2].ud[0]) < 0)
                                    {
                                    L215ea8:
                                        r[2].ud[0] = sx(0xffffffff);
                                        goto L216224;
                                    }
                                }
                                r[4].ud[0] = sx(call.sp() + 0x60);
                                r[5].ud[0] = sx(r[18].uw[0] + 0x5c);
                                if (call.callGuest(8, 0x105568, 0x215ec4)) // strcpy
                                    return;
                            L215ec4:
                                r[4].ud[0] = sx(call.sp() + 0x60);
                                r[2].ud[0] = 0x2a0000;
                                r[5].ud[0] = 0x29e648;
                                if (call.callGuest(8, 0x1052f0, 0x215ed8)) // strcat
                                    return;
                            L215ed8:
                                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
                                r[5].ud[0] = 1;
                                r[6].ud[0] = sx(call.sp() + 0x60);
                                r[7] = {};
                                r[8].ud[0] = 0xf;
                                r[2].ud[0] = 0x1da0000;
                                r[9].ud[0] = 0x1d9ef80;
                                if (call.callGuest(8, 0x11e978, 0x215efc)) // sceMcGetDir
                                    return;
                            L215efc:
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                    goto L216220;
                                }
                                r[2].ud[0] = sx(0xffffffff);
                                goto L216224;
                            L215f24:
                                r[4].ud[0] = 1;
                                r[5].ud[0] = sx(call.sp() + 0xac);
                                r[6].ud[0] = sx(call.sp() + 0xa8);
                                if (call.callGuest(8, 0x11e700, 0x215f38)) // sceMcSync
                                    return;
                            L215f38:
                                if (r[2].ud[0] != 0)
                                {
                                    r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                                    r[2].ud[0] = 0xd;
                                    if (r[3].ud[0] != r[2].ud[0])
                                        goto L215f64;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                        if (sd(r[2].ud[0]) < 0)
                                        {
                                        L215f64:
                                            r[2].ud[0] = sx(0xffffffff);
                                            goto L216224;
                                        }
                                    }
                                    r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
                                    r[3].ud[0] = sx(r[18].uw[0] + (((r[3].uw[0] << 3) + r[3].uw[0]) << 2));
                                    word(call, r[3].uw[0] + 0x4e4) = 1;
                                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                    goto L216220;
                                L215fa0:
                                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
                                    r[5].ud[0] = 1;
                                    r[6].ud[0] = sx(r[18].uw[0] + 0x3c);
                                    r[7].ud[0] = 2;
                                    if (call.callGuest(8, 0x11e218, 0x215fb8)) // sceMcOpen
                                        return;
                                L215fb8:
                                    DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac) = r[2].uw[0];
                                    r[2].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        goto L216220;
                                    }
                                    r[2].ud[0] = sx(0xffffffff);
                                    goto L216224;
                                L215fe8:
                                    r[4].ud[0] = 1;
                                    r[5].ud[0] = sx(call.sp() + 0xac);
                                    r[6].ud[0] = sx(call.sp() + 0xa8);
                                    if (call.callGuest(8, 0x11e700, 0x215ffc)) // sceMcSync
                                        return;
                                L215ffc:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                                        r[2].ud[0] = 2;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(0xffffffff);
                                            goto L216224;
                                        }
                                        r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                        if (sd(r[2].ud[0]) < 0)
                                        {
                                            r[2].ud[0] = sx(0xffffffff);
                                            goto L216224;
                                        }
                                        DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = 0;
                                        r[2].ud[0] = 0x40;
                                        DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        r[3] = {};
                                        goto L216058;
                                        for (;;)
                                        {
                                        L216054:
                                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                                        L216058:
                                            r[2].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
                                            if (r[2].ud[0] == 0)
                                                break;
                                            if (call.checkpoint(32, 0x216054))
                                                return;
                                        }
                                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                                        r[2].ud[0] = 0x1da0000;
                                        r[5].ud[0] = 0x1da0880;
                                        r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]));
                                        if (call.callGuest(8, 0x11e5c0, 0x21607c)) // sceMcWrite
                                            return;
                                    L21607c:
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                                            DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                            goto L216220;
                                        }
                                        r[2].ud[0] = sx(0xffffffff);
                                        goto L216224;
                                    L2160a4:
                                        r[4].ud[0] = 1;
                                        r[5].ud[0] = sx(call.sp() + 0xac);
                                        r[6].ud[0] = sx(call.sp() + 0xa8);
                                        if (call.callGuest(8, 0x11e700, 0x2160b8)) // sceMcSync
                                            return;
                                    L2160b8:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                                            r[2].ud[0] = 6;
                                            if (r[3].ud[0] != r[2].ud[0])
                                                goto L2160e4;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                                if (sd(r[2].ud[0]) < 0)
                                                {
                                                L2160e4:
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    goto L216224;
                                                }
                                            }
                                            r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) + r[2].uw[0]);
                                            DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                                            r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]));
                                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]));
                                            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                                                if (call.callGuest(8, 0x11ed38, 0x216120)) // sceMcFlush
                                                    return;
                                            L216120:
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                                                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                                    goto L216220;
                                                }
                                                r[2].ud[0] = sx(0xffffffff);
                                                goto L216224;
                                            L216148:
                                                r[4].ud[0] = 1;
                                                r[5].ud[0] = sx(call.sp() + 0xac);
                                                r[6].ud[0] = sx(call.sp() + 0xa8);
                                                if (call.callGuest(8, 0x11e700, 0x21615c)) // sceMcSync
                                                    return;
                                            L21615c:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                                                    r[2].ud[0] = 0xa;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                        goto L216188;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                                        if (sd(r[2].ud[0]) < 0)
                                                        {
                                                        L216188:
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            goto L216224;
                                                        }
                                                    }
                                                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                                                    if (call.callGuest(8, 0x11e338, 0x2161a0)) // sceMcClose
                                                        return;
                                                L2161a0:
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) + 0x1);
                                                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                                        goto L216220;
                                                    }
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    goto L216224;
                                                L2161c8:
                                                    r[4].ud[0] = 1;
                                                    r[5].ud[0] = sx(call.sp() + 0xac);
                                                    r[6].ud[0] = sx(call.sp() + 0xa8);
                                                    if (call.callGuest(8, 0x11e700, 0x2161dc)) // sceMcSync
                                                        return;
                                                L2161dc:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0xac));
                                                        r[2].ud[0] = 3;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                            goto L216208;
                                                        if (r[3].ud[0] == r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0xa8));
                                                            if (sd(r[2].ud[0]) < 0)
                                                            {
                                                            L216208:
                                                                r[2].ud[0] = sx(0xffffffff);
                                                                goto L216224;
                                                            }
                                                        }
                                                        r[2].ud[0] = 1;
                                                        goto L216224;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L216220:
        r[2] = r[16];
    L216224:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x215b90, 0x215bbc, 0x215bd0, 0x215be4, 0x215c10, 0x215c94, 0x215d44, 0x215de8, 0x215e68, 0x215f24,
               0x215fa0, 0x215fe8, 0x2160a4, 0x216148, 0x2161c8, 0x215c34, 0x215c54, 0x215c88, 0x215ca8, 0x215cd4,
               0x215d1c, 0x215d58, 0x215dc0, 0x215dfc, 0x215e40, 0x215e7c, 0x215ec4, 0x215ed8, 0x215efc, 0x215f38,
               0x215fb8, 0x215ffc, 0x216054, 0x21607c, 0x2160b8, 0x216120, 0x21615c, 0x2161a0, 0x2161dc);

    // CMemoryCardAccess::FormatForMc(): it calls sceMcFormat, sceMcSync, printf, sceMcGetInfo.
    DC_FUNCTION(0x216650, "FormatForMc__17CMemoryCardAccessFv", int, CMemoryCardAccess_FormatForMc, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x50> frame;
        int n = 0;
        int port = self->port;
        int n2 = self.address + (((port << 3) + port) << 2) + 1236;
        int step = self->step;
        if (step != 3)
        {
            if (step != 2)
            {
                if (step != 1)
                {
                    if (!step)
                    {
                        if (at_11ebd0(port, 1))
                            return -1;
                        self->step++;
                    }
                }
                else if (at_11e700(1, frame + 0x48, frame + 0x4c) && Pointer<McSyncCommand>(frame + 0x48)->command == 16)
                {
                    if (int(Pointer<McSyncResult>(frame + 0x4c)->result) < 0)
                    {
                        at_104698(0x29e858);
                        return -1;
                    }
                    at_104698(0x29e870);
                    self->step++;
                }
            }
            else
            {
                if (at_11e840(port, 1, n2 + 4, n2 + 24, n2 + 8))
                    return -1;
                self->step++;
            }
        }
        else if (at_11e700(1, frame + 0x48, frame + 0x4c))
        {
            if (Pointer<McSyncCommand>(frame + 0x48)->command != 1)
                return -1;
            *Pointer<uint32_t>(n2) = 1;
            if (int(Pointer<McSyncResult>(frame + 0x4c)->result) < -9)
                *Pointer<uint32_t>(n2) = 0;
            *Pointer<uint32_t>(n2 + 32) = Pointer<McSyncResult>(frame + 0x4c)->result;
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
        int i = 0;
        for (;;)
        {
            if (i >= 40 || int(*Pointer<uint32_t>(editAtraPartsData)) <= 0)
                return i;
            loopTurned();
            editAtraPartsData += 188;
            i++;
        }
    }

    // AtoraTipStatusSearch(EDITPARTS_INFO *, int): a leaf (no calls).
    DC_FUNCTION(0x218810, "AtoraTipStatusSearch__FP14EDITPARTS_INFOi", int, AtoraTipStatusSearch, (int a0, int a1))
    {
        if (!a0)
            return 0;
        int n = (a1 << 5) + a0;
        if (int(Pointer<EditPartPiece>(n + 36)->tipId) < 0)
            return -1;
        int word04 = Member(EditPartPiece, word04, uint32_t(n + 40));
        if (word04 < 0 || Member(EditPartPiece, got, uint32_t(n + 44)))
            return 0;
        int i;
        if (word04 < 3 && a1 >= 3)
            i = 2;
        else
            i = 1;
        int n2 = word04 << 5;
        if (!Member(EditPartPiece, got, uint32_t(n2 + a0 + 44)))
            i += 10;
        int word042 = Member(EditPartPiece, word04, uint32_t(n2 + a0 + 40));
        if (word042 < 0)
            return i;
        if (!Member(EditPartPiece, got, uint32_t((word042 << 5) + a0 + 44)))
            return i + 10;
        return i;
    }

    // AtoraBoardEnableMovePos(int, int *): it calls SearchAtoraInfo.
    DC_FUNCTION(0x218b60, "AtoraBoardEnableMovePos__FiPi", int, AtoraBoardEnableMovePos, (int a0, int a1))
    {
        int atoraInfo = SearchAtoraInfo(a0);
        if (!atoraInfo)
        {
            int i = 0;
            for (;;)
            {
                if (i >= 6)
                    return atoraInfo;
                loopTurned();
                *Pointer<uint32_t>(a1 + (i << 2)) = 0;
                i++;
            }
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return atoraInfo;
            loopTurned();
            int n = a1 + (i2 << 2);
            *Pointer<uint32_t>(n) = 1;
            int n2 = (i2 << 5) + atoraInfo;
            if (int(Pointer<EditPartPiece>(n2 + 36)->tipId) < 0)
                *Pointer<uint32_t>(n) = 0;
            else
            {
                int word04 = Member(EditPartPiece, word04, uint32_t(n2 + 40));
                if (word04 < 0)
                    *Pointer<uint32_t>(n) = 1;
                else
                {
                    int word042 = Member(EditPartPiece, word04, uint32_t((word04 << 5) + atoraInfo + 40));
                    if (word042 < 0)
                        *Pointer<uint32_t>(n) = 1;
                    else if (Member(EditPartPiece, got, uint32_t((word042 << 5) + atoraInfo + 44)))
                        *Pointer<uint32_t>(n) = 1;
                    else
                        *Pointer<uint32_t>(n) = 0;
                }
            }
            i2++;
        }
    }

    // AtoraBoardGoToPos(int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x218c70, "AtoraBoardGoToPos__FPiii", int, AtoraBoardGoToPos, (int a0, int a1, int a2))
    {
        for (;;)
        {
            if (a2 >= a1)
                return a1;
            loopTurned();
            if (*Pointer<uint32_t>(a0 + (a1 << 2)))
                return a1;
            a1--;
        }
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
        int funcNo, step, funcNo2, result, mode, result2, savedStep, saveMenuMsgNo, n, n2;
        if (!w.saveMenu.on)
            w.saveMenu.on = SaveMenuTextureEnter();
        funcNo = CMemoryCardAccess_GetFuncNo(0x1da8280);
        step = CMemoryCardAccess_Step(0x1da8280);
        funcNo2 = CMemoryCardAccess_GetFuncNo(0x1da8280);
        if (funcNo == funcNo2)
        {
            if (funcNo2 != 4)
            {
                if (funcNo2 != 2)
                {
                    if (funcNo2 == 6)
                    {
                        if (step >= 0)
                            goto L1;
                        w.saveMenu.step = 14;
                        w.saveMenu.message = 9;
                        CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
                        goto L1;
                    }
                    if (funcNo2 != 5 && funcNo2 != 3)
                    {
                        if (funcNo2 != 9 || step >= 0)
                            goto L1;
                        w.saveMenu.step = 14;
                        w.saveMenu.message = 7;
                        CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
                        goto L1;
                    }
                    if (step >= 0)
                        goto L1;
                    w.saveMenu.step = 14;
                    w.saveMenu.message = 8;
                    CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
                    goto L1;
                }
                Member(McAccess, result, 0x1da8288) = 0;
            }
            if (step < 0)
            {
                w.saveMenu.step = 14;
                w.saveMenu.message = 6;
                CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
            }
            else
            {
                result = Member(McAccess, result, 0x1da8288);
                if (result != 4)
                {
                    if (result != 3 && result != 2 && result == 1)
                    {
                        w.saveMenu.savedStep = w.saveMenu.step;
                        w.saveMenu.step = 19;
                        CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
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
                    mode = w.saveMenu.mode;
                    if (mode != 2)
                    {
                        if (mode != 1)
                        {
                            if (!mode)
                            {
                                w.saveMenu.step = 1;
                                w.saveMenu.newFile = 1;
                                CMemoryCardAccess_DmySync(0x1da8280);
                            }
                        }
                        else
                            EditLoad();
                    }
                }
            }
            else
            {
                result2 = Member(McAccess, result, 0x1da8288);
                if (result2)
                {
                    if (result2 == 1)
                    {
                        CMemoryCardAccess_SetFuncNo(0x1da8280, 4);
                        mcAccess().wordC4 = *Pointer<uint32_t>(0x1da8294);
                        savedStep = w.saveMenu.savedStep;
                        if (savedStep >= 0)
                            w.saveMenu.step = savedStep;
                        if (int(mcAccess().wordC4) >= 50)
                            mcAccess().wordC4 = 0;
                        Member(McAccess, result, 0x1da8288) = 0;
                        *Pointer<uint32_t>(0x1da8298) = 0;
                    }
                }
                else
                    CMemoryCardAccess_SetFuncNo(0x1da8280, 4);
            }
        }
        else
        {
            ComMenuSePlay(12);
            CMemoryCardAccess_SetFuncNo(0x1da8280, 4);
        }
    L1:
        if (CMemoryCardAccess_GetFuncNo(0x1da8280) == 1)
            callAt<void>(*Pointer<uint32_t>((w.saveMenu.step << 2) + 0x293f60), int(0x1da8280));
        saveMenuMsgNo = GetSaveMenuMsgNo();
        if (commonMenuMes2().mesId == saveMenuMsgNo)
            return w.saveMenu.result;
        n = w.saveMenu.slot + 1;
        n2 = saveMenuMsgNo - 250;
        if (n2 == 30 || n2 == 29 || n2 == 17 || n2 == 7 || n2 == 6 || n2 == 3)
            n = mcAccess().slot + 1;
        commonMenuMes2().number = n;
        if (saveMenuMsgNo == 299)
            commonMenuMes2().number = mcAccess().messageNumber;
        at_104698(0x29eb60);
        ClsMes_MakeMesWin(0x1da2350, saveMenuMsgNo);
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
        if (CGamePad_Down(0x1cbc540, 20480))
        {
            if (w.saveMenu.slot)
                w.saveMenu.slot = 0;
            else
                w.saveMenu.slot = 1;
        }
        if (!CGamePad_Down(0x1cbc540, 64))
        {
            if (!CGamePad_Down(0x1cbc540, 32))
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
        if (CGamePad_Down(0x1cbc540, 20480))
        {
            if (w.saveMenu.slot)
                w.saveMenu.slot = 0;
            else
                w.saveMenu.slot = 1;
        }
        if (slot != w.saveMenu.slot)
            ComMenuSePlay(0);
        if (!CGamePad_Down(0x1cbc540, 32))
        {
            if (CGamePad_Down(0x1cbc540, 64) && w.saveMenu.on)
            {
                w.saveMenu.step = 4;
                mcAccess().slot = w.saveMenu.slot;
                CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
                ComMenuSePlay(1);
                return 1;
            }
            if (CGamePad_Down2(0x1cbc540, 64) && CGamePad_Down2(0x1cbc540, 32))
            {
                w.saveMenu.step = 18;
                CMemoryCardAccess_SetFuncNo(0x1da8280, 10);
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
        Pointer<McAccess> mcAccess2((((slot << 3) + slot) << 2) + 0x1da8280);
        int n = mcAccess2.address + 1236;
        if (!mcAccess2->cards[0].present)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (Member(McAccess, cards[0].type, uint32_t(n + 4)) != 2)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(0x1da8280, 2);
        w.saveMenu.step = 5;
        return 1;
    }

    // SaveMenuKeySaveCheck(): it calls McCheckMCPs2, CMemoryCardAccess::SetFuncNo, CMemoryCardAccess::CheckFileNo.
    DC_FUNCTION(0x221730, "SaveMenuKeySaveCheck__Fv", int, SaveMenuKeySaveCheck, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        Pointer<MemoryCardInfo> memoryCardInfo((((slot << 3) + slot) << 2) + 0x1da8754);
        if (!McCheckMCPs2(memoryCardInfo))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (int(memoryCardInfo->result) < 0 || memoryCardInfo->formatChanged)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (!memoryCardInfo->formatted)
        {
            w.saveMenu.step = 17;
            CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
            return 1;
        }
        if (!memoryCardInfo->gameDirFound)
        {
            w.saveMenu.step = 16;
            return 1;
        }
        if (CMemoryCardAccess_CheckFileNo(0x1da8280, w.saveMenu.slot))
            w.saveMenu.step = 9;
        else
        {
            CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
            w.saveMenu.step = 10;
        }
        return 1;
    }

    // SaveMenuKeySave(): it calls McCheckMCPs2, CMemoryCardAccess::CheckFileNo, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221980, "SaveMenuKeySave__Fv", int, SaveMenuKeySave, ())
    {
        World &w = world();
        int slot = mcAccess().slot;
        Pointer<MemoryCardInfo> memoryCardInfo((((slot << 3) + slot) << 2) + 0x1da8754);
        if (!McCheckMCPs2(memoryCardInfo))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (int(memoryCardInfo->result) < 0)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (int(memoryCardInfo->freeClusters) < 80 && !CMemoryCardAccess_CheckFileNo(0x1da8280, w.saveMenu.slot))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 11;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(0x1da8280, 5);
        mcAccess().savedSlot = w.saveMenu.slot;
        w.saveMenu.step = 11;
        return 1;
    }

    // SaveMenuKeyEndSave(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_FUNCTION(0x221ab0, "SaveMenuKeyEndSave__Fv", int, SaveMenuKeyEndSave, ())
    {
        if (!CGamePad_Down(0x1cbc540, 64) && !CGamePad_Down(0x1cbc540, 32))
            return 1;
        CMemoryCardAccess_SetFuncNo(0x1da8280, 1);
        world().saveMenu.step = 7;
        return 1;
    }

    // SaveMenuKeyLoadDecide(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_FUNCTION(0x221b30, "SaveMenuKeyLoadDecide__Fv", int, SaveMenuKeyLoadDecide, ())
    {
        World &w = world();
        if (!CGamePad_Down(0x1cbc540, 64))
        {
            if (!CGamePad_Down(0x1cbc540, 32))
                return 1;
            w.saveMenu.step = 7;
            ComMenuSePlay(2);
            return 1;
        }
        int slot = w.saveMenu.slot;
        if (Member(McAccess, files[0].used, uint32_t((((slot << 3) - slot) << 3) + 0x1da879c)))
        {
            CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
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
        Pointer<MemoryCardInfo> memoryCardInfo((((slot << 3) + slot) << 2) + 0x1da8754);
        if (!McCheckMCPs2(memoryCardInfo))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (int(memoryCardInfo->result) < 0)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        CMemoryCardAccess_SetFuncNo(0x1da8280, 6);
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
            if (!CGamePad_Down(0x1cbc540, 96))
                return 1;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            ComMenuSePlay(2);
            return 1;
        }
        if (message == 1)
        {
            if (!CGamePad_Down(0x1cbc540, 96))
                return 1;
            w.saveMenu.step = 3;
            w.saveMenu.slot = mcAccess().slot;
            ComMenuSePlay(2);
            return 1;
        }
        if (!message)
            return 1;
        if (!CGamePad_Down(0x1cbc540, 96))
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
        if (CGamePad_Down(0x1cbc540, 64))
        {
            CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
            w.saveMenu.step = 15;
            ComMenuSePlay(1);
            return 1;
        }
        if (!CGamePad_Down(0x1cbc540, 32))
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
        Pointer<MemoryCardInfo> memoryCardInfo((((slot << 3) + slot) << 2) + 0x1da8754);
        if (!McCheckMCPs2(memoryCardInfo))
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 1;
            return 1;
        }
        if (int(memoryCardInfo->result) < 0 || !memoryCardInfo->formatted)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 6;
            return 1;
        }
        if (int(memoryCardInfo->freeClusters) < 400)
        {
            w.saveMenu.step = 14;
            w.saveMenu.message = 10;
            return 1;
        }
        int setFuncNo = CMemoryCardAccess_SetFuncNo(0x1da8280, 3);
        w.saveMenu.step = 10;
        return setFuncNo;
    }

    // InitExistData(): it calls CMemoryCardAccess::InitForMC, printf, CMemoryCardAccess::SetFuncNo,
    // CMemoryCardAccess::Step, McCheckMCPs2.
    DC_FUNCTION(0x223940, "InitExistData__Fv", int, InitExistData, ())
    {
        if (CMemoryCardAccess_InitForMC(0x1da8280))
        {
            at_104698(0x29ed00);
            return 0;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 2)
                return 0;
            loopTurned();
            mcAccess().slot = i;
            CMemoryCardAccess_SetFuncNo(0x1da8280, 0);
            int step;
            do
            {
                step = CMemoryCardAccess_Step(0x1da8280);
            } while (turn(!step));
            if (step >= 0)
            {
                int slot = mcAccess().slot;
                Pointer<MemoryCardInfo> memoryCardInfo((((slot << 3) + slot) << 2) + 0x1da8754);
                if (McCheckMCPs2(memoryCardInfo) && memoryCardInfo->formatted)
                {
                    CMemoryCardAccess_SetFuncNo(0x1da8280, 2);
                    do
                    {
                    } while (turn(!CMemoryCardAccess_Step(0x1da8280)));
                    CMemoryCardAccess_SetFuncNo(0x1da8280, 13);
                    int step2;
                    do
                    {
                        step2 = CMemoryCardAccess_Step(0x1da8280);
                    } while (turn(!step2));
                    if (step2 >= 0 && memoryCardInfo->gameDirFound)
                        return 1;
                }
            }
            i++;
        }
    }

    // DrawEventItemBoard(int, int, int, int, int, CTexture *): it calls MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x225420, "DrawEventItemBoard__FiiiiiP8CTexture", void, DrawEventItemBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x80> frame;
        if (a1 < a2 - 39)
            return;
        if (a1 >= a3)
            return;
        int i = a0;
        Pointer<MenuClipY>(frame + 0x74)->y = a1;
        Pointer<MenuClipV>(frame + 0x78)->v = 0;
        Pointer<MenuClipHeight>(frame + 0x7c)->height = 40;
        MenuTextureClip(frame + 0x74, frame + 0x78, frame + 0x7c, a2, a3);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 5)
                return;
            loopTurned();
            int height = Pointer<MenuClipHeight>(frame + 0x7c)->height;
            int v = Pointer<MenuClipV>(frame + 0x78)->v;
            Pointer<IntRect>(frame + 0x60)->x = 278;
            Member(IntRect, y, frame + 0x64) = v;
            Member(IntRect, w, frame + 0x68) = 40;
            Member(IntRect, h, frame + 0x6c) = height;
            int n = Pointer<MenuClipY>(frame + 0x74)->y + 1;
            Pointer<IntRect>(frame + 0x50)->x = i;
            Member(IntRect, y, frame + 0x54) = n;
            Member(IntRect, w, frame + 0x58) = 40;
            Member(IntRect, h, frame + 0x5c) = height;
            DrawMenu2DSprite(a5, frame + 0x50, frame + 0x60, a4);
            i += 42;
            i2++;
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
        if (!GetWeaponData(int16_t(a0->weaponId)) || int16_t(a0->weaponId) < 257)
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return i;
            loopTurned();
            int n = i2 << 5;
            if (int16_t(Pointer<AttachList>(n + a0.address + 40)->itemId) - 81 >= 0)
            {
                int n2 = 1;
                if (int8_t(Pointer<WeaponHave>(i2 + a0.address)->attachBytes[0]) == 3)
                    n2 = 2;
                Pointer<AttachList> attachList(a0.address + n + 40);
                if (a1 < 5)
                    i += int16_t(attachList->values[a1 - 1]) * n2;
                else if (a1 >= 8 && a1 < 13)
                    i += int8_t(Element(AttachList, elements, uint32_t(a1 + attachList.address + 8))) * n2;
                else
                    i += int8_t(*Pointer<uint8_t>(a1 + attachList.address + 7)) * n2;
            }
            i2++;
        }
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
            n = int16_t(*Pointer<uint16_t>((a0 << 1) + (frame + 0) + 10));
        else if (a0 >= 200)
            n = a0 - 200;
        if (GetAtoraMaxVillage() - 3 < n)
            return GetAtoraMaxVillage() - 3;
        return n;
    }

    // MenuWorldTrans(CCamera *): it calls MGSetProjection, CCamera::GetCameraMatrix, CCamera::GetPos, sceVu0UnitMatrix,
    // sceVu0MulMatrix, MGSetViewMatrix.
    DC_FUNCTION(0x22bdf0, "MenuWorldTrans__FP7CCamera", int, MenuWorldTrans, (Pointer<decomp::CCamera> a0))
    {
        Frame<0xf0> frame;
        MGSetProjection(800.0f);
        CCamera_GetCameraMatrix(a0, frame + 0x20);
        callAt<void>(Pointer<CCameraVtbl>(a0->vtable)->step, int(a0.address), 1);
        CCamera_GetPos(a0, frame + 0x60);
        sceVu0UnitMatrix(frame + 0xb0);
        sceVu0MulMatrix(frame + 0x70, frame + 0xb0, frame + 0x20);
        return MGSetViewMatrix2(frame + 0x70, frame + 0x60);
    }

    // MenuPolygonDraw(int, void (*)() *): it calls CCamera::SetRef, CCamera::SetPos, MGGetPLight, MGGetAmbient,
    // sceVu0Normalize, MGSetPLight, MGSetAmbient.
    DC_FUNCTION(0x22be90, "MenuPolygonDraw__FiPFv_v", void, MenuPolygonDraw, (int a0, int a1))
    {
        Frame<0x190> frame;
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2944e0);
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x2944f0);
        CCamera_SetRef(0x1da08d0, n);
        CCamera_SetPos(0x1da08d0, frame + 0x40);
        int i = 0x294500;
        int i2 = frame + 0x50;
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
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        MGGetPLight(frame + 0xf0, frame + 0x130);
        MGGetAmbient(frame + 0xd0);
        Member(FVector, z, frame + 0xe8) = Float(80.0f).bits;
        Member(FVector, y, frame + 0xe4) = Float(80.0f).bits;
        Pointer<FVector>(frame + 0xe0)->x = Float(80.0f).bits;
        Member(FVector, w, frame + 0xec) = Float(a0).bits;
        int n2 = frame + 0x170;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x294580);
        sceVu0Normalize(frame + 0x180, n2);
        Pointer<FMatrix>(frame + 0x50)->m00 = Pointer<FVector>(frame + 0x180)->x;
        Member(FMatrix, m10, frame + 0x60) = Member(FVector, y, frame + 0x184);
        Member(FMatrix, m20, frame + 0x70) = Member(FVector, z, frame + 0x188);
        MGSetPLight(frame + 0x50, frame + 0x90);
        MGSetAmbient(frame + 0xe0);
        callAt<void>(uint32_t(a1));
        MGSetPLight(frame + 0xf0, frame + 0x130);
        MGSetAmbient(frame + 0xd0);
    }

    // ClsMes::AutoSetSub(CCharacter *, CCharacter *, int *): it calls GetScrPosFromChar.
    DC_FUNCTION(0x14cfe0, "AutoSetSub__6ClsMesFP10CCharacterP10CCharacterPi", int, ClsMes_AutoSetSub, (int self, int a1, int a2, int a3))
    {
        GetScrPosFromChar(a1, a3);
        return GetScrPosFromChar(a2, a3 + 8);
    }

    // ClsMes::AutoSet(int *): it calls CheckPosInOutForRect, GetDisPosToRect, fptosi.
    DC_ROUTINE(0x14d030, "AutoSet__6ClsMesFPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14d0c0: goto L14d0c0;
        case 0x14d0b4: goto L14d0b4;
        case 0x14d23c: goto L14d23c;
        case 0x14d27c: goto L14d27c;
        case 0x14d20c: goto L14d20c;
        case 0x14d200: goto L14d200;
        case 0x14d318: goto L14d318;
        case 0x14d33c: goto L14d33c;
        case 0x14d2b8: goto L14d2b8;
        case 0x14d2ac: goto L14d2ac;
        case 0x14d390: goto L14d390;
        case 0x14d384: goto L14d384;
        case 0x14d4f4: goto L14d4f4;
        case 0x14d520: goto L14d520;
        default: break;
        }
        call.open(0x1c0, saves);
        r[16] = r[4];
        r[23].ud[0] = sx(word(call, r[5].uw[0]));
        r[17].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        DC_MEMBER(ClsMesAutoSetFrame, point2X, call.ram, call.sp() + 0xa0) = word(call, r[5].uw[0] + 0x8);
        DC_MEMBER(ClsMesAutoSetFrame, point2Y, call.ram, call.sp() + 0xb0) = word(call, r[5].uw[0] + 0xc);
        r[2].ud[0] = 0xca;
        r[3].ud[0] = 0x8a;
        r[6].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[6].ud[0]) < 203 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2] = r[6];
        }
        r[6].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[6].ud[0]) < 139 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3] = r[6];
        }
        r[19] = {};
        goto L14d1d4;
        for (;;)
        {
        L14d0b4:
            r[18] = {};
            goto L14d1c4;
            for (;;)
            {
            L14d0c0:
                r[7].ud[0] = sx(((r[19].uw[0] << 1) + r[19].uw[0]) << 4);
                r[6].ud[0] = sx(r[18].uw[0] << 4);
                r[10].ud[0] = sx(r[6].uw[0] + (r[7].uw[0] + call.sp()));
                r[8].ud[0] = sx(r[10].uw[0] + 0xdc);
                word(call, r[8].uw[0]) = r[3].uw[0];
                if (r[18].ud[0] == 0)
                {
                    word(call, r[10].uw[0] + 0xd0) = 0;
                }
                else
                {
                    r[9].ud[0] = sx(0x260u - r[2].uw[0]);
                    r[9].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[9].uw[0]);
                    r[10].ud[0] = sx(r[10].uw[0] + 0xd0);
                    word(call, r[10].uw[0]) = static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1);
                    r[9].ud[0] = sx(word(call, r[10].uw[0]) + 0x10);
                    word(call, r[10].uw[0]) = r[9].uw[0];
                }
                if (r[19].ud[0] == 0)
                {
                    r[9].ud[0] = sx(r[6].uw[0] + (r[7].uw[0] + call.sp()));
                    word(call, r[9].uw[0] + 0xd4) = 0;
                }
                else
                {
                    r[9].ud[0] = sx(0x1a0u - r[3].uw[0]);
                    r[9].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[9].uw[0]);
                    r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
                    r[11].ud[0] = sx((r[6].uw[0] + (r[7].uw[0] + call.sp())) + 0xd4);
                    word(call, r[11].uw[0]) = r[10].uw[0];
                    r[9].ud[0] = sx(word(call, r[11].uw[0]) + 0x10);
                    word(call, r[11].uw[0]) = r[9].uw[0];
                }
                if (r[18].ud[0] != 0)
                {
                    r[9].ud[0] = 2;
                    if (r[18].ud[0] != r[9].ud[0])
                        goto L14d18c;
                }
                r[9].ud[0] = sx(r[2].uw[0] + 0x10);
                r[7].ud[0] = sx(r[7].uw[0] + call.sp());
                r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
                word(call, r[6].uw[0] + 0xd8) = r[9].uw[0];
                goto L14d198;
            L14d18c:
                r[7].ud[0] = sx(r[7].uw[0] + call.sp());
                r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
                word(call, r[6].uw[0] + 0xd8) = r[2].uw[0];
            L14d198:
                if (r[19].ud[0] != 0)
                {
                    r[6].ud[0] = 2;
                    if (r[19].ud[0] != r[6].ud[0])
                        goto L14d1bc;
                }
                r[6].ud[0] = sx(r[3].uw[0] + 0x10);
                word(call, r[8].uw[0]) = r[6].uw[0];
                goto L14d1c0;
            L14d1bc:
                word(call, r[8].uw[0]) = r[3].uw[0];
            L14d1c0:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L14d1c4:
                r[6].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
                if (r[6].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x14d0c0))
                    return;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L14d1d4:
            r[6].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[6].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x14d0b4))
                return;
        }
        r[20] = {};
        r[21] = {};
        r[2].ud[0] = sx(DC_FIELD(ClsMes, anchorMode, call.ram, r[16].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[19] = {};
            goto L14d294;
            for (;;)
            {
            L14d200:
                r[18] = {};
                goto L14d284;
                for (;;)
                {
                L14d20c:
                    r[3].ud[0] = sx((((r[19].uw[0] << 1) + r[19].uw[0]) << 4) + call.sp());
                    r[2].ud[0] = sx((r[18].uw[0] << 4) + r[3].uw[0]);
                    r[30].ud[0] = sx(r[2].uw[0] + 0xd0);
                    r[4] = r[30];
                    r[5] = r[23];
                    r[6] = r[17];
                    if (call.callGuest(8, 0x14c880, 0x14d23c)) // CheckPosInOutForRect
                        return;
                L14d23c:
                    r[6].ud[0] = sx((((r[19].uw[0] << 1) + r[19].uw[0]) << 2) + call.sp());
                    r[3].ud[0] = sx((r[18].uw[0] << 2) + r[6].uw[0]);
                    r[22].ud[0] = sx(r[3].uw[0] + 0x160);
                    DC_ELEMENT(ClsMesAutoSetFrame, holdsPoint, call.ram, r[22].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_ELEMENT(ClsMesAutoSetFrame, holdsPoint, call.ram, r[22].uw[0]));
                    if (r[2].ud[0] == 0)
                    {
                        r[4] = r[30];
                        r[5].ud[0] = sx(DC_MEMBER(ClsMesAutoSetFrame, point2X, call.ram, call.sp() + 0xa0));
                        r[6].ud[0] = sx(DC_MEMBER(ClsMesAutoSetFrame, point2Y, call.ram, call.sp() + 0xb0));
                        if (call.callGuest(8, 0x14c880, 0x14d27c)) // CheckPosInOutForRect
                            return;
                    L14d27c:
                        DC_ELEMENT(ClsMesAutoSetFrame, holdsPoint, call.ram, r[22].uw[0]) = r[2].uw[0];
                    }
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L14d284:
                    r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x14d20c))
                        return;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L14d294:
                r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x14d200))
                    return;
            }
            r[19] = {};
            goto L14d368;
            for (;;)
            {
            L14d2ac:
                r[18] = {};
                goto L14d358;
                for (;;)
                {
                L14d2b8:
                    r[22].ud[0] = sx(((r[19].uw[0] << 1) + r[19].uw[0]) << 2);
                    r[30].ud[0] = sx(r[18].uw[0] << 2);
                    r[3].ud[0] = sx(r[30].uw[0] + (r[22].uw[0] + call.sp()));
                    r[2].ud[0] = sx(DC_ELEMENT(ClsMesAutoSetFrame, holdsPoint, call.ram, r[3].uw[0] + 0x160));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0xffffffffbf800000ull;
                        DC_ELEMENT(ClsMesAutoSetFrame, distance, call.ram, r[3].uw[0] + 0x190) = r[2].uw[0];
                    }
                    r[3].ud[0] = sx((((r[19].uw[0] << 1) + r[19].uw[0]) << 4) + call.sp());
                    r[2].ud[0] = sx(((r[18].uw[0] << 4) + r[3].uw[0]) + 0xd0);
                    DC_MEMBER(ClsMesAutoSetFrame, place, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                    r[4].ud[0] = sx(DC_MEMBER(ClsMesAutoSetFrame, place, call.ram, call.sp() + 0xc0));
                    r[5] = r[23];
                    r[6] = r[17];
                    if (call.callGuest(8, 0x14c900, 0x14d318)) // GetDisPosToRect
                        return;
                L14d318:
                    r[2].ud[0] = sx(r[30].uw[0] + (r[22].uw[0] + call.sp()));
                    r[22].ud[0] = sx(r[2].uw[0] + 0x190);
                    DC_ELEMENT(ClsMesAutoSetFrame, distance, call.ram, r[22].uw[0]) = f[0];
                    r[4].ud[0] = sx(DC_MEMBER(ClsMesAutoSetFrame, place, call.ram, call.sp() + 0xc0));
                    r[5].ud[0] = sx(DC_MEMBER(ClsMesAutoSetFrame, point2X, call.ram, call.sp() + 0xa0));
                    r[6].ud[0] = sx(DC_MEMBER(ClsMesAutoSetFrame, point2Y, call.ram, call.sp() + 0xb0));
                    if (call.callGuest(8, 0x14c900, 0x14d33c)) // GetDisPosToRect
                        return;
                L14d33c:
                    f[1] = DC_ELEMENT(ClsMesAutoSetFrame, distance, call.ram, r[22].uw[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L14d354;
                    }
                    DC_ELEMENT(ClsMesAutoSetFrame, distance, call.ram, r[22].uw[0]) = f[0];
                L14d354:
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L14d358:
                    r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x14d2b8))
                        return;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L14d368:
                r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x14d2ac))
                    return;
            }
            f[1] = 0;
            r[19] = {};
            goto L14d3f4;
            for (;;)
            {
            L14d384:
                r[18] = {};
                goto L14d3e4;
                for (;;)
                {
                L14d390:
                    r[3].ud[0] = sx((((r[19].uw[0] << 1) + r[19].uw[0]) << 2) + call.sp());
                    r[2].ud[0] = sx((r[18].uw[0] << 2) + r[3].uw[0]);
                    f[2] = DC_ELEMENT(ClsMesAutoSetFrame, distance, call.ram, r[2].uw[0] + 0x190);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[2], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L14d3e0;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[2]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L14d3e0;
                    }
                    r[20] = r[18];
                    r[21] = r[19];
                    f[1] = f[2];
                L14d3e0:
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L14d3e4:
                    r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x14d390))
                        return;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L14d3f4:
                r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x14d384))
                    return;
            }
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] - 0x1);
            r[2].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[20].ud[0] = call.ctx->hi;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x14d42c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[21].ud[0] = call.ctx->lo;
        }
        r[3].ud[0] = sx((r[20].uw[0] << 4) + ((((r[21].uw[0] << 1) + r[21].uw[0]) << 4) + call.sp()));
        DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = DC_MEMBER(ClsMesAutoSetFrame, places[0].x, call.ram, r[3].uw[0] + 0xd0);
        r[2].ud[0] = sx(DC_MEMBER(ClsMesAutoSetFrame, places[0].y, call.ram, r[3].uw[0] + 0xd4));
        DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 202 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xcau - r[3].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) + r[3].uw[0]);
            DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 138 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(0x8au - r[3].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) + r[3].uw[0]);
            DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        if (r[20].ud[0] == 0)
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) + 0x10);
            DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        if (r[21].ud[0] == 0)
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) + 0x10);
            DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        f[1] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]));
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x14d4f4)) // fptosi
            return;
    L14d4f4:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
        DC_FIELD(ClsMes, x, call.ram, r[16].uw[0]) = r[3].uw[0] + r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]));
        r[2].ud[0] = 0x3fc00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x14d520)) // fptosi
            return;
    L14d520:
        DC_FIELD(ClsMes, y, call.ram, r[16].uw[0]) = DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) + r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[16].uw[0]));
        if (r[3].ud[0] != 0)
        {
            DC_FIELD(ClsMes, tailTargetX, call.ram, r[16].uw[0]) = r[23].uw[0];
            DC_FIELD(ClsMes, tailTargetY, call.ram, r[16].uw[0]) = r[17].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ClsMes, frameWidth, call.ram, r[16].uw[0])) >> 1));
        DC_FIELD(ClsMes, centerX, call.ram, r[16].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0])) >> 1));
        DC_FIELD(ClsMes, centerY, call.ram, r[16].uw[0]) = DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) + r[4].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[16].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[6].ud[0] = sx(DC_FIELD(ClsMes, tailTargetX, call.ram, r[16].uw[0]));
            r[4].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[5].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 2));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
            else
            {
                r[3].ud[0] = sx(r[5].uw[0] + static_cast<uint32_t>(static_cast<int32_t>((r[4].uw[0] << 1) + r[4].uw[0]) >> 2));
                r[1].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]) = r[3].uw[0];
                    goto L14d5cc;
                }
                DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]) = r[6].uw[0];
            }
        L14d5cc:
            r[6].ud[0] = sx(DC_FIELD(ClsMes, tailTargetY, call.ram, r[16].uw[0]));
            r[4].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[5].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 2));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]) = r[3].uw[0];
                goto L14d624;
            }
            r[3].ud[0] = sx(r[5].uw[0] + static_cast<uint32_t>(static_cast<int32_t>((r[4].uw[0] << 1) + r[4].uw[0]) >> 2));
            r[1].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]) = r[3].uw[0];
                goto L14d624;
            }
            DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]) = r[6].uw[0];
        }
    L14d624:
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x14d030, 0x14d0c0, 0x14d0b4, 0x14d23c, 0x14d27c, 0x14d20c, 0x14d200, 0x14d318, 0x14d33c, 0x14d2b8,
               0x14d2ac, 0x14d390, 0x14d384, 0x14d4f4, 0x14d520);

    // EdGetItemFile(int, char *, char *): it calls BtGetItemNamePath.
    DC_FUNCTION(0x173350, "EdGetItemFile__FiPcPc", int, EdGetItemFile, (int a0, int a1, int a2))
    {
        return BtGetItemNamePath(a1, a2, a0);
    }

    // EditExit(): it calls EditSave, MGSetBGColor, StopAllSound, ReadBGSync, SndAmbientStop, SndBgmFadeOutStop,
    // SndBgmStop, SndBgmInit and others.
    DC_ROUTINE(0x177d40, "EditExit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x177d50: goto L177d50;
        case 0x177d70: goto L177d70;
        case 0x177d78: goto L177d78;
        case 0x177d80: goto L177d80;
        case 0x177d90: goto L177d90;
        case 0x177da8: goto L177da8;
        case 0x177db0: goto L177db0;
        case 0x177db8: goto L177db8;
        case 0x177dc0: goto L177dc0;
        case 0x177dc8: goto L177dc8;
        case 0x177dd0: goto L177dd0;
        case 0x177ddc: goto L177ddc;
        case 0x177df0: goto L177df0;
        case 0x177dfc: goto L177dfc;
        case 0x177e08: goto L177e08;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x177bf0, 0x177d50)) // EditSave
            return;
    L177d50:
        f[13] = 0;
        f[14] = f[13];
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        f[12] = f[13];
        if (call.callGuest(8, 0x12e090, 0x177d70)) // MGSetBGColor
            return;
    L177d70:
        if (call.callGuest(8, 0x177750, 0x177d78)) // StopAllSound
            return;
        for (;;)
        {
        L177d78:
            if (call.callGuest(8, 0x13ee30, 0x177d80)) // ReadBGSync
                return;
        L177d80:
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x177d78))
                return;
        }
        if (call.callGuest(8, 0x15b190, 0x177d90)) // SndAmbientStop
            return;
    L177d90:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).mapJumpBgmStop);
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x159c50, 0x177da8)) // SndBgmFadeOutStop
                return;
        L177da8:
            if (call.callGuest(8, 0x159ba0, 0x177db0)) // SndBgmStop
                return;
        L177db0:
            if (call.callGuest(8, 0x159930, 0x177db8)) // SndBgmInit
                return;
        }
    L177db8:
        if (call.callGuest(8, 0x171ad0, 0x177dc0)) // EdStopSoundSrc
            return;
    L177dc0:
        if (call.callGuest(8, 0x15a450, 0x177dc8)) // SndStopAllSe
            return;
    L177dc8:
        if (call.callGuest(8, 0x159350, 0x177dd0)) // SndStep
            return;
    L177dd0:
        r[4] = {};
        if (call.callGuest(8, 0x12e270, 0x177ddc)) // MGScisioringForce
            return;
    L177ddc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5] = {};
        if (call.callGuest(8, 0x12b5e0, 0x177df0)) // CGamePad::KeyLock
            return;
    L177df0:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x189820, 0x177dfc)) // EdGetFadeColor
            return;
    L177dfc:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x12e210, 0x177e08)) // MGSetBGColor
            return;
    L177e08:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x177d40, 0x177d50, 0x177d70, 0x177d78, 0x177d80, 0x177d90, 0x177da8, 0x177db0, 0x177db8, 0x177dc0,
               0x177dc8, 0x177dd0, 0x177ddc, 0x177df0, 0x177dfc, 0x177e08);
    // It calls SndBgmFadeOutStop, which waits for vblanks (DC_WAITS): so does it.
    DC_WAITS(0x177d40);

    // HitValueEntry(CHitValue *, float *, int, int, CFrame *): it calls CHitValue::EntryValue.
    DC_FUNCTION(0x1b6300, "HitValueEntry__FP9CHitValuePfiiP6CFrame", void, HitValueEntry, (int a0, int a1, int a2, int a3, int a4))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int n = ((i << 1) + i) << 5;
            if (!*Pointer<uint32_t>(n + a0 + 92))
            {
                CHitValue_EntryValue(a0 + n, a1, a2, a3, a4);
                return;
            }
            i++;
        }
    }

    // CHitValue::EntryValue(float *, int, int, CFrame *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1b6370, "EntryValue__9CHitValueFPfiiP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b63a4: goto L1b63a4;
        case 0x1b63f4: goto L1b63f4;
        case 0x1b6430: goto L1b6430;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[6];
        r[17] = r[7];
        r[16].ud[0] = 0x2710;
        r[4] = {};
        goto L1b63c0;
        for (;;)
        {
        L1b63a4:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[19].uw[0]);
            word(call, r[2].uw[0] + 0x28) = r[3].uw[0];
            f[0] = gpWord(call, -0x7ad8);
            word(call, r[2].uw[0] + 0x14) = f[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1b63c0:
            r[2].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b63a4))
                return;
        }
        DC_FIELD(CHitValue, kind, call.ram, r[19].uw[0]) = r[17].uw[0];
        DC_FIELD(CHitValue, alpha, call.ram, r[19].uw[0]) = 0;
        DC_FIELD(CHitValue, alphaStep, call.ram, r[19].uw[0]) = 0x40400000;
        r[2].ud[0] = 1;
        DC_FIELD(CHitValue, active, call.ram, r[19].uw[0]) = r[2].uw[0];
        DC_FIELD(CHitValue, frame, call.ram, r[19].uw[0]) = r[8].uw[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x121830, 0x1b63f4)) // sceVu0CopyVector
            return;
    L1b63f4:
        DC_FIELD(CHitValue, posW, call.ram, r[19].uw[0]) = 0x3f800000;
        r[3].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[3].ud[0])
        {
            DC_FIELD(CHitValue, digit0, call.ram, r[19].uw[0]) = 0xfffffffe;
            r[3].ud[0] = 1;
            DC_FIELD(CHitValue, fadeDigit, call.ram, r[19].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[5] = {};
            r[6].ud[0] = 4;
            goto L1b64a0;
            for (;;)
            {
            L1b6430:
                bozo::div(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[16].uw[0]);
                if (r[16].ud[0] == 0)
                {
                    call.ctx->pc = 0x1b643c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                if (sd(r[4].ud[0]) > 0)
                {
                    r[5].ud[0] = 1;
                }
                if (r[6].ud[0] != 0)
                {
                    if (r[5].ud[0] == 0)
                        goto L1b6484;
                }
                r[3].ud[0] = sx((r[6].uw[0] << 2) + r[19].uw[0]);
                word(call, r[3].uw[0] + 0x28) = r[4].uw[0];
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[16].uw[0]);
                r[18].ud[0] = sx(r[18].uw[0] - r[3].uw[0]);
                r[1].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    DC_FIELD(CHitValue, fadeDigit, call.ram, r[19].uw[0]) = r[6].uw[0];
                }
            L1b6484:
                r[3].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
                if (r[3].ud[0] == 0)
                {
                    call.ctx->pc = 0x1b6494; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[16].ud[0] = call.ctx->lo;
                r[6].ud[0] = sx(r[6].uw[0] - 0x1);
            L1b64a0:
                if (sd(r[6].ud[0]) < 0)
                    break;
                if (call.checkpoint(32, 0x1b6430))
                    return;
            }
            r[3].ud[0] = 2;
            if (r[17].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[17].ud[0] != r[3].ud[0])
                {
                    if (r[17].ud[0] != 0)
                    {
                        goto L1b6534;
                    }
                    DC_FIELD(CHitValue, digitU, call.ram, r[19].uw[0]) = 0;
                    DC_FIELD(CHitValue, digitV, call.ram, r[19].uw[0]) = 0x9e;
                    DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]) = 0xc;
                    r[3].ud[0] = 0x12;
                    DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]) = r[3].uw[0];
                    goto L1b6534;
                }
                DC_FIELD(CHitValue, digitU, call.ram, r[19].uw[0]) = 0;
                DC_FIELD(CHitValue, digitV, call.ram, r[19].uw[0]) = 0x8c;
                DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]) = 0xc;
                r[3].ud[0] = 0x12;
                DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]) = r[3].uw[0];
                goto L1b6534;
            }
            DC_FIELD(CHitValue, digitU, call.ram, r[19].uw[0]) = 0;
            DC_FIELD(CHitValue, digitV, call.ram, r[19].uw[0]) = 0x7c;
            DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]) = 0xc;
            r[3].ud[0] = 0x12;
            DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]) = r[3].uw[0];
        }
    L1b6534:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1b6370, 0x1b63a4, 0x1b63f4, 0x1b6430);

    // EastKingEventDraw(): it calls AllFadeForMenu, MenuTextureReload, CTextureManager::GetTexture,
    // DrawFullSizePicture, EastKingMsgDraw.
    DC_FUNCTION(0x233340, "EastKingEventDraw__Fv", int, EastKingEventDraw, ())
    {
        World &w = world();
        AllFadeForMenu(128);
        if (w.eastKing.ready)
        {
            MenuTextureReload(w.eastKing.argument);
            int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29f2a8, w.eastKing.argument);
            if (w.eastKing.which == 2 && w.eastKingMsg.message == 303)
                texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29f2b0, w.eastKing.argument);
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
                n = 128 - ((frames << 1) + frames);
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
            int frames2 = w.eastKing.frames;
            n = (frames2 << 1) + frames2;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        return AllFadeForMenu(n);
    }

    // GetNowManualPartTgaNum(): a leaf (no calls).
    DC_FUNCTION(0x233520, "GetNowManualPartTgaNum__Fv", int, GetNowManualPartTgaNum, ())
    {
        int part = manualMenu().part;
        return int8_t(*Pointer<uint8_t>(manualMenu().page + ((((part << 1) + part) << 1) + 0x2956d0)));
    }

    // ManualImgLoad(): it calls ReadBGSync, BreakReadBG, GetPathReadDifferntLang, strcat, sprintf,
    // MenuCalcBufAlignment, StartReadBG, LoadFileBG and others.
    DC_FUNCTION(0x2335d0, "ManualImgLoad__Fv", int, ManualImgLoad, ())
    {
        Frame<0x80> frame;
        if (ReadBGSync() || manualMenu().imagesEntered)
            BreakReadBG();
        GetPathReadDifferntLang(frame + 0x30);
        strcat(frame + 0x30, 0x29f2b8);
        int n = manualMenu().part + 1;
        int n2 = manualMenu().page + (((n << 2) + n) << 1);
        int n3 = frame + 0x30;
        at_105058(n3, n3);
        int menuCalcBufAlignment = MenuCalcBufAlignment(manualMenu().readBuffer);
        StartReadBG();
        LoadFileBG(frame + 0x30, menuCalcBufAlignment, frame + 0x7c);
        int menuCalcBufAlignment2 = MenuCalcBufAlignment(menuCalcBufAlignment + (((int(Pointer<FileSize>(frame + 0x7c)->size) >> 4) + 1) << 4));
        if (uint32_t(n2 - 11) < 2 || uint32_t(n2 - 21) < 2 || n2 == 31 || n2 == 42)
        {
            GetPathReadDifferntLang(frame + 0x30);
            strcat(frame + 0x30, 0x29f2d0);
            int n4 = frame + 0x30;
            at_105058(n4, n4);
            LoadFileBG(frame + 0x30, menuCalcBufAlignment2, frame + 0x7c);
        }
        ReadBG();
        manualMenu().imageX = 0;
        manualMenu().word20 = 0;
        manualMenu().imagesEntered = 0;
        return int16_t(manualMenu().imagesEntered);
    }

    // ManualImgEnter(): it calls ReadBGSync, GetReadBGFile, sprintf, GetPackFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::CleanUpTextureList, CTextureManager::LoadTextureBlockEX, GetNowManualPartTgaNum and others.
    DC_FUNCTION(0x233780, "ManualImgEnter__Fv", int, ManualImgEnter, ())
    {
        Frame<0x100> frame;
        if (manualMenu().imagesEntered)
            return int16_t(manualMenu().imagesEntered);
        if (ReadBGSync())
            return int16_t(manualMenu().imagesEntered);
        int i = 0x2956f0;
        int i2 = frame + 0x30;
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
        int textureBlock1 = int16_t(manualMenu().textureBlock1);
        Member(TextureFileEntry, slot, frame + 0x34) = textureBlock1;
        Member(TextureFileEntry, slot, frame + 0x40) = textureBlock1;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int n = frame + 0x60;
        Quad quad2 = *Pointer<Quad>(0x295730);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x295720);
        *Pointer<Quad>(n + 16) = quad2;
        at_105058(n, n);
        Pointer<TextureFileEntry>(frame + 0x3c)->name = GetPackFile2(readBGFile->data, frame + 0x60, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, int16_t(manualMenu().textureBlock1));
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x30);
        Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(1));
        if (readBGFile2)
        {
            int i4 = 0x295740;
            int i5 = frame + 0x80;
            int i6 = 2;
            do
            {
                Quad quad3 = *Pointer<Quad>(i4);
                i4 += 16;
                i6--;
                *Pointer<Quad>(i5) = quad3;
                i5 += 16;
            } while (turn(i6 > 0));
            *Pointer<uint32_t>(i5) = *Pointer<uint32_t>(i4);
            int textureBlock2 = int16_t(manualMenu().textureBlock2);
            Member(TextureFileEntry, slot, frame + 0x84) = textureBlock2;
            Member(TextureFileEntry, slot, frame + 0x90) = textureBlock2;
            int n2 = frame + 0xb0;
            Quad quad4 = *Pointer<Quad>(0x295780);
            *Pointer<Quad>(n2) = *Pointer<Quad>(0x295770);
            *Pointer<Quad>(n2 + 16) = quad4;
            at_105058(n2, n2);
            Pointer<TextureFileEntry>(frame + 0x8c)->name = GetPackFile2(readBGFile2->data, frame + 0xb0, 0);
            CTextureManager_DeleteTextureBlock(0x1c75870, int16_t(manualMenu().textureBlock2));
            CTextureManager_CleanUpTextureList(0x1c75870);
            CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x80);
        }
        int nowManualPartTgaNum = GetNowManualPartTgaNum();
        int i7 = 0;
        for (;;)
        {
            if (i7 >= nowManualPartTgaNum)
            {
                manualMenu().image = 0;
                manualMenu().pictureIndex = 0;
                manualMenu().imagesEntered = 1;
                return int16_t(manualMenu().imagesEntered);
            }
            loopTurned();
            *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x295790);
            at_105568(frame + 0xe0);
            strcat(frame + 0xe0, 0x29f318);
            int n3 = frame + 0xe0;
            at_105058(n3, n3);
            Element(ManualTextures, textures, uint32_t((i7 << 2) + 0x1daa8b0)) = CTextureManager_GetTexture2(0x1c75870, frame + 0xe0, -1);
            i7++;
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
        WeaponAllValueSet(a1, frame + 0x20, 1);
        *Pointer<uint32_t>(frame + 0x118) = *Pointer<uint32_t>(0x2a21c8);
        Member(CompareBuildUpModelData2Frame, needed[0], frame + 0x118) = Member(WeaponHave, attack, frame + 0x24);
        Member(CompareBuildUpModelData2Frame, needed[1], frame + 0x11a) = Member(WeaponHave, magic, frame + 0x2a);
        *Pointer<uint32_t>(frame + 0x11c) = *Pointer<uint32_t>(0x2a21cc);
        Member(CompareBuildUpModelData2Frame, have[0], frame + 0x11c) = a0->attack;
        Member(CompareBuildUpModelData2Frame, have[1], frame + 0x11e) = a0->magic;
        for (int i = 0; turn(i < 2); i++)
        {
            Pointer<CompareBuildUpModelData2Frame> compareBuildUpModelData2Frame((i << 1) + (frame + 0));
            if (!BuildMenuCompVolume2(int16_t(compareBuildUpModelData2Frame->have[0]), int16_t(compareBuildUpModelData2Frame->needed[0])))
                return 0;
        }
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            if (!BuildMenuCompVolume(int8_t(Pointer<WeaponHave>(i2 + a0.address)->elementValues[0]), int8_t(Pointer<CompareBuildUpModelData2Frame>(i2 + (frame + 0))->summed.elementValues[0])))
                return 0;
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
                return 1;
            loopTurned();
            if (!BuildMenuCompVolume(int8_t(Pointer<WeaponHave>(i3 + a0.address)->vsValues[0]), int8_t(Pointer<CompareBuildUpModelData2Frame>(i3 + (frame + 0))->summed.vsValues[0])))
                return 0;
            i3++;
        }
    }

    // IsLastWeapon(int): it calls TransWepNo.
    DC_FUNCTION(0x235210, "IsLastWeapon__Fi", int, IsLastWeapon, (int a0))
    {
        Frame<0x60> frame;
        int n = frame + 0x40;
        uint64_t weapons8To11 = lastWeaponTable().weapons8To11;
        Float weapons12To13 = asFloat(lastWeaponTable().weapons12To13);
        int weapon14 = int16_t(lastWeaponTable().weapon14);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x295810);
        *Pointer<uint64_t>(n + 16) = weapons8To11;
        *Pointer<uint32_t>(n + 24) = weapons12To13.bits;
        *Pointer<uint16_t>(n + 28) = weapon14;
        int i = 0;
        while (turn(true))
        {
            int transWepNo = TransWepNo(int16_t(*Pointer<uint16_t>((i << 1) + (frame + 0) + 64)));
            if (a0 == transWepNo)
                return 1;
            i++;
            if (transWepNo <= 0)
                return 0;
            if (i >= 15)
                return 0;
        }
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
    DC_FUNCTION(0x235320, "SetWeaponBuildValue__FP11WEAPON_HAVEi", int, SetWeaponBuildValue, (Pointer<WeaponHave> a0, int a1))
    {
        Pointer<WeaponData> weaponData(GetWeaponData(a1));
        int endurance = int16_t(weaponData->endurance);
        if (endurance >= int16_t(a0->endurance))
            a0->endurance = endurance;
        int speed = int16_t(weaponData->speed);
        if (speed >= int16_t(a0->speed))
            a0->speed = speed;
        int maxWhp = int16_t(weaponData->maxWhp);
        if (int16_t(a0->maxWhp) >= maxWhp)
            return weaponData.address;
        a0->maxWhp = maxWhp;
        return weaponData.address;
    }

    // EnableBuildUpModelSpecial(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls GetFishMardanGarayanNum.
    DC_FUNCTION(0x2353a0, "EnableBuildUpModelSpecial__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", int, EnableBuildUpModelSpecial, (Pointer<WeaponBuildUpList> a0, Pointer<WeaponHave> a1))
    {
        Frame<0x50> frame;
        int n = 0;
        if (!a1)
            return 0;
        a0->weaponNo = 65535;
        a0->buildable = 0;
        int weaponId = int16_t(a1->weaponId);
        if (weaponId == 279 || weaponId == 278)
        {
            a0->buildable = 0;
            a0->weaponNo = int16_t(a1->weaponId) + 1;
            int fishMardanGarayanNum = GetFishMardanGarayanNum();
            *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a21d0);
            if (fishMardanGarayanNum >= int(*Pointer<uint32_t>((int16_t(a1->weaponId) << 2) + (frame + 0) - 1040)))
            {
                n = 1;
                a0->buildable = 1;
            }
        }
        a0->nextWeaponNo = 65535;
        a0->nextBuildable = 0;
        return n;
    }

    // EnableBuildUpModel(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls EnableBuildUpModelSpecial, GetWeaponData, memcpy,
    // GetDefaultWeaponNo, WepDataListToHaveCopy, CompareBuildUpModelData2.
    DC_FUNCTION(0x235480, "EnableBuildUpModel__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", int, EnableBuildUpModel, (int a0, Pointer<WeaponHave> a1))
    {
        Frame<0x290> frame;
        if (!a1)
            return 0;
        int weaponId = int16_t(a1->weaponId);
        if (weaponId == 278 || weaponId == 279)
        {
            EnableBuildUpModelSpecial(a0, a1);
            return 1;
        }
        Pointer<WeaponData> weaponData(GetWeaponData(weaponId));
        at_1033b0(frame + 0x90, a1.address, 248);
        int owner = int8_t(weaponData->owner);
        int defaultWeaponNo = GetDefaultWeaponNo(owner);
        int n = int16_t(*Pointer<uint16_t>((owner << 1) + 0x292ba8));
        int i = 0;
        int i2 = 2;
        for (;;)
        {
            if (n < i2)
            {
                *Pointer<uint16_t>(a0 + (i << 2)) = 65535;
                return 1;
            }
            loopTurned();
            if ((i2 >= 21 || weaponData->buildUpBits[0] & (1 << (i2 & 31))) && (i2 < 21 || weaponData->buildUpBits[1] & (1 << ((i2 - 20) & 31))))
            {
                int n2 = i << 2;
                int n3 = a0 + n2;
                *Pointer<uint16_t>(n3) = defaultWeaponNo + i2;
                WepDataListToHaveCopy(int16_t(*Pointer<uint16_t>(n3)), frame + 0x190);
                if (CompareBuildUpModelData2(frame + 0x190, a1))
                    *Pointer<uint16_t>(n2 + a0 + 2) = 1;
                else
                    *Pointer<uint16_t>(n2 + a0 + 2) = 0;
                i++;
            }
            i2++;
        }
    }

    // CMenuItemStep::Initialize(): a leaf (no calls).
    DC_FUNCTION(0x235650, "Initialize__13CMenuItemStepFv", void, CMenuItemStep_Initialize, (Pointer<CMenuItemStep> self))
    {
        self->frames = 0;
        self->half08 = 65535;
        self->word04 = -1;
        self->stepOn = 1;
        self->pendingSteps = 0;
        for (int i = 0; turn(i < 4); i++)
            *Pointer<uint16_t>((i << 1) + self.address + 16) = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 4)
                return;
            loopTurned();
            int n = (i2 << 1) + self.address;
            *Pointer<uint16_t>(n + 24) = 65535;
            *Pointer<uint16_t>(n + 32) = 65535;
            i2++;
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
        if (int(self->frames) < a1)
            return;
        self->pendingSteps++;
        self->frames = 0;
    }

    // AttachMentValuePlus(ATTACH_LIST *, ATTACH_LIST *, float): it calls GetWeaponData, fptosi.
    DC_FUNCTION(0x235a10, "AttachMentValuePlus__FP11ATTACH_LISTP11ATTACH_LISTf", int, AttachMentValuePlus, (Pointer<AttachList> a0, int a1, Float a2))
    {
        Frame<0x80> frame;
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a0->weaponId)));
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x295840);
        if (weaponData)
        {
            Member(AttachMentValuePlusFrame, caps[0], frame + 0x70) = int16_t(weaponData->attackMax);
            Member(AttachMentValuePlusFrame, caps[3], frame + 0x7c) = int16_t(weaponData->magicMax);
        }
        for (int i = 0; turn(i < 4); i++)
        {
            int n = i << 1;
            weaponData = Pointer<WeaponData>(fptosi(Float(int16_t(Pointer<AttachList>(n + a1)->values[0])) * a2));
            Pointer<AttachList> attachList(n + a0.address);
            int n2 = attachList.address + 8;
            int n3 = int16_t(attachList->values[0]) + int16_t(weaponData.address);
            int n4 = (i << 2) + (frame + 0) + 112;
            if (n3 >= int(Element(AttachMentValuePlusFrame, caps, uint32_t(n4))))
                Element(AttachList, values, uint32_t(n2)) = *Pointer<uint16_t>(n4);
            else
                Element(AttachList, values, uint32_t(n2)) = n3;
        }
        for (int i2 = 0; turn(i2 < 5); i2++)
        {
            Pointer<AttachList> attachList2(i2 + a0.address);
            int n5 = attachList2.address + 16;
            int elements = int8_t(attachList2->elements[0]);
            weaponData = Pointer<WeaponData>(fptosi(Float(int8_t(*Pointer<uint8_t>(i2 + a1 + 16))) * a2));
            int n6 = elements + weaponData.address;
            if (n6 >= 99)
                Element(AttachList, elements, uint32_t(n5)) = 99;
            else
                Element(AttachList, elements, uint32_t(n5)) = n6;
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 10)
                return weaponData.address;
            loopTurned();
            Pointer<AttachList> attachList3(i3 + a0.address);
            int n7 = attachList3.address + 21;
            int vsValues = int8_t(attachList3->vsValues[0]);
            weaponData = Pointer<WeaponData>(fptosi(Float(int8_t(*Pointer<uint8_t>(i3 + a1 + 21))) * a2));
            int n8 = vsValues + weaponData.address;
            if (n8 >= 99)
                Element(AttachList, vsValues, uint32_t(n7)) = 99;
            else
                Element(AttachList, vsValues, uint32_t(n7)) = n8;
            i3++;
        }
    }

    // WeaponLevelUpValueCalc(WEAPON_HAVE *, WEAPON_HAVE *, int, int): it calls memset, GetWeaponData,
    // AttachMentValuePlus, memcpy, rand.
    DC_FUNCTION(0x235c00, "WeaponLevelUpValueCalc__FP11WEAPON_HAVEP11WEAPON_HAVEii", void, WeaponLevelUpValueCalc, (Pointer<WeaponHave> a0, Pointer<WeaponHave> a1, int a2, int a3))
    {
        Frame<0xc0> frame;
        if (!a0)
            return;
        at_103568(frame + 0xa0, 0, 32);
        at_103568(a1.address, 0, 248);
        int i = 0;
        int n = 1 | int16_t(a0->statusFlags);
        Pointer<WeaponData> weaponData(GetWeaponData(int16_t(a0->weaponId)));
        int n2 = 0;
        int n3;
        Pointer<AttachList> attachList;
        Float f;
        int statusFlags;
        Pointer<WeaponHave> weaponHave;
        int n4;
        int n5;
        Pointer<WeaponHave> weaponHave2;
        int n6;
        int n7;
        int slots;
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
                if (int8_t(Pointer<WeaponData>(i2 + weaponData.address)->slots[0]) > 0)
                {
                    n3 = a0.address + (i2 << 5);
                    attachList = Pointer<AttachList>(n3 + 40);
                    if (int16_t(Pointer<AttachList>(n3 + 40)->itemId) >= 81)
                    {
                        f = 1.0f;
                        if (int8_t(*Pointer<uint8_t>(i2 + a0.address + 232)) == 3)
                            f = 2.0f;
                        AttachMentValuePlus(frame + 0xa0, attachList, f);
                        if (int16_t(attachList->itemId) == 90)
                        {
                            i++;
                            statusFlags = int16_t(attachList->statusFlags);
                            if (statusFlags && statusFlags != 1)
                                n = n | statusFlags;
                        }
                    }
                }
            }
            at_103568(a1.address + 40, 0, 192);
            at_1033b0(a1.address, a0.address, 248);
            a1->attack += int16_t(Member(WeaponLevelUpValueCalcFrame, total.values[0], frame + 0xa8)) + 1;
            int attackMax = int16_t(weaponData->attackMax);
            if (attackMax < int16_t(a1->attack))
                a1->attack = attackMax;
            a1->endurance += int16_t(Member(WeaponLevelUpValueCalcFrame, total.values[1], frame + 0xaa)) + 1;
            if (int16_t(a1->endurance) >= 99)
                a1->endurance = 99;
            a1->speed += int16_t(Member(WeaponLevelUpValueCalcFrame, total.values[2], frame + 0xac)) + 1;
            if (int16_t(a1->speed) >= 99)
                a1->speed = 99;
            a1->magic += int16_t(Member(WeaponLevelUpValueCalcFrame, total.values[3], frame + 0xae)) + 1;
            int magicMax = int16_t(weaponData->magicMax);
            if (int16_t(a1->magic) >= magicMax)
                a1->magic = magicMax;
            for (int i3 = 0; turn(i3 < 5); i3++)
            {
                weaponHave = Pointer<WeaponHave>(i3 + a1.address);
                n4 = weaponHave.address + 23;
                n5 = int8_t(weaponHave->elementValues[0]) + int8_t(*Pointer<uint8_t>(i3 + (frame + 0) + 176));
                if (n5 >= 99)
                    Element(WeaponHave, elementValues, uint32_t(n4)) = 99;
                else
                    Element(WeaponHave, elementValues, uint32_t(n4)) = n5;
            }
            int i4;
            for (i4 = 0; turn(i4 < 10); i4++)
            {
                weaponHave2 = Pointer<WeaponHave>(i4 + a1.address);
                n6 = weaponHave2.address + 28;
                n7 = int8_t(weaponHave2->vsValues[0]) + int8_t(*Pointer<uint8_t>(i4 + (frame + 0) + 181));
                if (n7 >= 99)
                    Element(WeaponHave, vsValues, uint32_t(n6)) = 99;
                else
                    Element(WeaponHave, vsValues, uint32_t(n6)) = n7;
            }
            int at_1046f82 = at_1046f8();
            a1->maxWhp = int16_t(a0->maxWhp) + 1 + at_1046f82 % 3;
            if (int16_t(a1->maxWhp) >= 100)
                a1->maxWhp = 99;
            int n8 = 0;
            for (int i5 = 0; turn(i5 < 6); i5++)
            {
                slots = int8_t(Pointer<WeaponData>(i5 + weaponData.address)->slots[0]);
                if (slots > 0 && slots != 2)
                {
                    if (n8)
                        Pointer<WeaponHave>(i5 + a1.address)->attachBytes[0] = 0;
                    else if (at_1046f8() % 50 == 5)
                    {
                        Pointer<WeaponHave>(i5 + a1.address)->attachBytes[0] = 3;
                        n8 = 1;
                    }
                    else
                        Pointer<WeaponHave>(i5 + a1.address)->attachBytes[0] = 0;
                }
            }
            n2 = i4 + 1;
        }
    }

    // CMenuIconAutoGet::IsMoveIcon(): a leaf (no calls).
    DC_FUNCTION(0x2380b0, "IsMoveIcon__16CMenuIconAutoGetFv", int, CMenuIconAutoGet_IsMoveIcon, (int self))
    {
        int n = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return n;
            loopTurned();
            if (int16_t(Pointer<MenuIconMove>((i << 4) + self)->item) > 0)
                n = 1;
            i++;
        }
    }

    // CMenuIconAutoGet::IsSameItem(int): a leaf (no calls).
    DC_FUNCTION(0x2380f0, "IsSameItem__16CMenuIconAutoGetFi", int, CMenuIconAutoGet_IsSameItem, (int self, int a1))
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 3)
                return i;
            loopTurned();
            if (a1 == int16_t(Pointer<MenuIconMove>((i2 << 4) + self)->item))
                i++;
            i2++;
        }
    }

    // CMenuIconAutoGet::GetMoveIconGole(int, int): a leaf (no calls).
    DC_FUNCTION(0x238130, "GetMoveIconGole__16CMenuIconAutoGetFii", int, CMenuIconAutoGet_GetMoveIconGole, (int self, int a1, int a2))
    {
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 3)
                return i;
            loopTurned();
            Pointer<MenuIconMove> menuIconMove((i2 << 4) + self);
            if (a1 == int16_t(menuIconMove->target) && a2 == int16_t(menuIconMove->item))
                i++;
            i2++;
        }
    }

    // CMenuIconAutoGet::GetSpace(): a leaf (no calls).
    DC_FUNCTION(0x238180, "GetSpace__16CMenuIconAutoGetFv", int, CMenuIconAutoGet_GetSpace, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return -1;
            loopTurned();
            if (int16_t(Pointer<MenuIconMove>((i << 4) + self)->item) < 81)
                return i;
            i++;
        }
    }

    // GetFontLRTumeW(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x23c880, "GetFontLRTumeW__Fiii", int, GetFontLRTumeW, (int a0, int a1, int a2))
    {
        int n = 0;
        if (a2 >= 162 && a2 < 256)
            n = int8_t(*Pointer<uint8_t>((a2 << 1) + 0x295dac));
        if (a0 - 1 < 0)
            return n;
        if (a2 < 162)
            return n;
        if (a2 < 256)
            return n + int8_t(*Pointer<uint8_t>((a2 << 1) + 0x295dad));
        return n;
    }

    // CharaSelectNameDraw2(int, int, short *, CTexture **, int): it calls GetFontLRTumeW, GetNameTextureInfo,
    // DrawMenu2DSprite.
    DC_ROUTINE(0x23c900, "CharaSelectNameDraw2__FiiPsPP8CTexturei", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23c954: goto L23c954;
        case 0x23c9cc: goto L23c9cc;
        case 0x23c9b0: goto L23c9b0;
        case 0x23ca3c: goto L23ca3c;
        case 0x23caa0: goto L23caa0;
        case 0x23cad0: goto L23cad0;
        case 0x23cb00: goto L23cb00;
        case 0x23ca1c: goto L23ca1c;
        default: break;
        }
        call.open(0xf0, saves);
        r[9] = r[4];
        r[22] = r[5];
        r[21] = r[6];
        word(call, call.sp() + 0xac) = r[7].uw[0];
        r[20] = r[8];
        if (r[21].ud[0] != 0)
        {
            r[18].ud[0] = 9;
            goto L23c958;
        L23c954:
            r[18].ud[0] = sx(r[18].uw[0] - 0x1);
        L23c958:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[21].uw[0] + (r[18].uw[0] << 1))));
            if (r[3].ud[0] == 0)
            {
                if (sd(r[18].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x23c954))
                        return;
                    goto L23c954;
                }
            }
            r[16] = {};
            r[4].ud[0] = sx(r[18].uw[0] + 0x1);
            r[7].ud[0] = sx(((((r[4].uw[0] << 2) + r[4].uw[0]) << 1) + r[4].uw[0]) << 1);
            r[3].ud[0] = sd(r[7].ud[0]) < 176 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[16].ud[0] = 1;
            }
            r[8] = {};
            r[10] = r[18];
            goto L23c9d4;
            for (;;)
            {
            L23c9b0:
                r[2].ud[0] = sx((r[10].uw[0] << 1) + r[21].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                r[4] = r[10];
                if (call.callGuest(8, 0x23c880, 0x23c9cc)) // GetFontLRTumeW
                    return;
            L23c9cc:
                r[8].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
                r[10].ud[0] = sx(r[10].uw[0] - 0x1);
            L23c9d4:
                if (sd(r[10].ud[0]) < 0)
                    break;
                if (call.checkpoint(32, 0x23c9b0))
                    return;
            }
            if (r[16].ud[0] != 0)
            {
                r[7].ud[0] = sx(r[7].uw[0] - r[8].uw[0]);
            }
            r[4].ud[0] = sx((r[9].uw[0] + 0x44) + static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 1));
            r[3].ud[0] = sx(r[18].uw[0] + 0x1);
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x23ca04; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
            r[17].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
            goto L23cb14;
            for (;;)
            {
            L23ca1c:
                r[19].ud[0] = sx(r[18].uw[0] << 1);
                r[23].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[23].uw[0])));
                r[4].ud[0] = sx(word(call, call.sp() + 0xac));
                r[6].ud[0] = sx(call.sp() + 0xe8);
                r[7].ud[0] = sx(call.sp() + 0xec);
                if (call.callGuest(8, 0x2386a0, 0x23ca3c)) // GetNameTextureInfo
                    return;
            L23ca3c:
                r[30] = r[2];
                r[3].ud[0] = sx(word(call, call.sp() + 0xec));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = word(call, call.sp() + 0xe8);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[3].uw[0];
                r[3].ud[0] = 0x16;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = 0x17;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[17].uw[0] + 0x2;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[22].uw[0] + 0x2;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
                r[2].ud[0] = 0x15;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
                r[4] = r[30];
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xb0);
                r[7].ud[0] = 0xa;
                r[8] = r[7];
                r[9] = r[7];
                r[10] = r[20];
                if (call.callGuest(8, 0x22cf90, 0x23caa0)) // DrawMenu2DSprite
                    return;
            L23caa0:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[17].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[22].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 0x16;
                r[2].ud[0] = 0x15;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
                r[4] = r[30];
                r[5].ud[0] = sx(call.sp() + 0xd0);
                r[6].ud[0] = sx(call.sp() + 0xb0);
                r[7] = r[20];
                if (call.callGuest(8, 0x22cf20, 0x23cad0)) // DrawMenu2DSprite
                    return;
            L23cad0:
                r[4] = {};
                if (sd(r[18].ud[0]) >= 0)
                {
                    r[3].ud[0] = 1;
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[2] = r[23];
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[23].uw[0])));
                        r[4] = r[18];
                        if (call.callGuest(8, 0x23c880, 0x23cb00)) // GetFontLRTumeW
                            return;
                    L23cb00:
                        r[4] = r[2];
                    }
                }
                r[3].ud[0] = sx(0x14u - r[4].uw[0]);
                r[17].ud[0] = sx(r[17].uw[0] - r[3].uw[0]);
                r[18].ud[0] = sx(r[18].uw[0] - 0x1);
            L23cb14:
                if (sd(r[18].ud[0]) < 0)
                    break;
                if (call.checkpoint(32, 0x23ca1c))
                    return;
            }
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x23c900, 0x23c954, 0x23c9cc, 0x23c9b0, 0x23ca3c, 0x23caa0, 0x23cad0, 0x23cb00, 0x23ca1c);

    // DrawSaveBoardCharaName2(int, int, short *, CTexture **, spRGBA, spRGBA): it calls GetFontLRTumeW,
    // GetNameTextureInfo, DrawMenu2DSprite.
    DC_ROUTINE(0x23cb50, "DrawSaveBoardCharaName2__FiiPsPP8CTexture6spRGBA6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23cbc8: goto L23cbc8;
        case 0x23cc40: goto L23cc40;
        case 0x23cc24: goto L23cc24;
        case 0x23ccb4: goto L23ccb4;
        case 0x23cd18: goto L23cd18;
        case 0x23cd54: goto L23cd54;
        case 0x23cd84: goto L23cd84;
        case 0x23cc94: goto L23cc94;
        default: break;
        }
        call.open(0xf0, saves);
        r[10] = r[4];
        r[23] = r[5];
        r[16] = r[6];
        r[30] = r[7];
        word(call, call.sp() + 0xa8) = r[8].uw[0];
        word(call, call.sp() + 0xac) = r[9].uw[0];
        word(call, call.sp() + 0xe0) = gpWord(call, -0x75e8);
        r[3].ud[0] = DC_MEMBER(DrawSaveBoardCharaName2Frame, colour.alpha, call.ram, call.sp() + 0xab);
        DC_MEMBER(DrawSaveBoardCharaName2Frame, shadow.alpha, call.ram, call.sp() + 0xe3) = static_cast<uint8_t>(r[3].uw[0]);
        f[0] = gpWord(call, -0x75e4);
        word(call, call.sp() + 0xe4) = f[0];
        r[3].ud[0] = DC_MEMBER(DrawSaveBoardCharaName2Frame, colour2.alpha, call.ram, call.sp() + 0xaf);
        DC_MEMBER(DrawSaveBoardCharaName2Frame, shadow2.alpha, call.ram, call.sp() + 0xe7) = static_cast<uint8_t>(r[3].uw[0]);
        r[20].ud[0] = 9;
        goto L23cbcc;
    L23cbc8:
        r[20].ud[0] = sx(r[20].uw[0] - 0x1);
    L23cbcc:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + (r[20].uw[0] << 1))));
        if (r[3].ud[0] == 0)
        {
            if (sd(r[20].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x23cbc8))
                    return;
                goto L23cbc8;
            }
        }
        r[17] = {};
        r[4].ud[0] = sx(r[20].uw[0] + 0x1);
        r[7].ud[0] = sx(((((r[4].uw[0] << 2) + r[4].uw[0]) << 1) + r[4].uw[0]) << 1);
        r[3].ud[0] = sd(r[7].ud[0]) < 176 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[17].ud[0] = 1;
        }
        r[8] = {};
        r[9] = r[20];
        goto L23cc48;
        for (;;)
        {
        L23cc24:
            r[2].ud[0] = sx((r[9].uw[0] << 1) + r[16].uw[0]);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[4] = r[9];
            if (call.callGuest(8, 0x23c880, 0x23cc40)) // GetFontLRTumeW
                return;
        L23cc40:
            r[8].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
            r[9].ud[0] = sx(r[9].uw[0] - 0x1);
        L23cc48:
            if (sd(r[9].ud[0]) < 0)
                break;
            if (call.checkpoint(32, 0x23cc24))
                return;
        }
        r[3].ud[0] = 1;
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[7].ud[0] = sx(r[7].uw[0] - r[8].uw[0]);
        }
        r[4].ud[0] = sx((r[10].uw[0] + 0x36) + static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 1));
        r[3].ud[0] = sx(r[20].uw[0] + 0x1);
        bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x23cc7c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
        r[18].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        goto L23cd98;
        for (;;)
        {
        L23cc94:
            r[22].ud[0] = sx(r[20].uw[0] << 1);
            r[21].ud[0] = sx(r[16].uw[0] + r[22].uw[0]);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[21].uw[0])));
            r[4] = r[30];
            r[6].ud[0] = sx(call.sp() + 0xe8);
            r[7].ud[0] = sx(call.sp() + 0xec);
            if (call.callGuest(8, 0x2386a0, 0x23ccb4)) // GetNameTextureInfo
                return;
        L23ccb4:
            r[19] = r[2];
            r[3].ud[0] = sx(DC_MEMBER(DrawSaveBoardCharaName2Frame, texY, call.ram, call.sp() + 0xec));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = DC_MEMBER(DrawSaveBoardCharaName2Frame, texX, call.ram, call.sp() + 0xe8);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[3].uw[0];
            r[3].ud[0] = 0x16;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = 0x17;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[18].uw[0] + 0x2;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[23].uw[0] + 0x2;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
            r[2].ud[0] = 0x15;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7].ud[0] = sx(call.sp() + 0xe0);
            r[8] = r[7];
            r[9].ud[0] = sx(call.sp() + 0xe4);
            r[10] = r[9];
            if (call.callGuest(8, 0x22d030, 0x23cd18)) // DrawMenu2DSprite
                return;
        L23cd18:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[18].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[23].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 0x16;
            r[2].ud[0] = 0x15;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7].ud[0] = sx(call.sp() + 0xa8);
            r[8] = r[7];
            r[9].ud[0] = sx(call.sp() + 0xac);
            r[10] = r[9];
            if (call.callGuest(8, 0x22d030, 0x23cd54)) // DrawMenu2DSprite
                return;
        L23cd54:
            r[4] = {};
            if (sd(r[20].ud[0]) >= 0)
            {
                r[3].ud[0] = 1;
                if (r[17].ud[0] == r[3].ud[0])
                {
                    r[2] = r[21];
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[21].uw[0])));
                    r[4] = r[20];
                    if (call.callGuest(8, 0x23c880, 0x23cd84)) // GetFontLRTumeW
                        return;
                L23cd84:
                    r[4] = r[2];
                }
            }
            r[3].ud[0] = sx(0x14u - r[4].uw[0]);
            r[18].ud[0] = sx(r[18].uw[0] - r[3].uw[0]);
            r[20].ud[0] = sx(r[20].uw[0] - 0x1);
        L23cd98:
            if (sd(r[20].ud[0]) < 0)
                break;
            if (call.checkpoint(32, 0x23cc94))
                return;
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x23cb50, 0x23cbc8, 0x23cc40, 0x23cc24, 0x23ccb4, 0x23cd18, 0x23cd54, 0x23cd84, 0x23cc94);
}
