// The menus' item mode: its set-up (InitItemMode: the personal board, the cursor from the save data, the bag's
// throwable goods counted, the weapon's slot, the board's scroll, the weapon icons' read, the character's model, the
// messages, the equipped weapon's data for the messages) and the character change with L1 / R1 (ChangeMenuChara: the
// read broken, the next character's model read, the weapon's data). The menu's buffer (MenuCalcBufAlignment's, where
// the characters' models go) left guest RAM for the native world (world.h: itemMenuBuffer). An item used from the menu
// (ItemUseFunc: life, thirst, stock, caps, ailments, a weapon's whetstone and level); the amount it gave left guest RAM
// (world.h: menuItemUseVolume, GetMenuItemUseVolume).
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

    // void InitItemMode(int, int chara): sp + 0x40 CheckItemThrow's seven words, sp + 0x5C the icons' read size.
    DC_FUNCTION(0x2025e0, "InitItemMode__Fii", void, InitItemMode, (int a0, int chara2))
    {
        Frame<0x60> frame;
        Pointer<InitItemModeFrame> initItemModeFrame(frame + 0x0);
        Pointer<uint32_t> value(frame + 0x5c);
        World &w = world();
        InitPersonalBoardMode(w.menuUserStatus, AddressOf(g_ItemMenuMode, gap020[0]), 0, 0);
        itemMenuMode().mode = 4;
        itemMenuMode().chara = chara2;
        Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(w.saveDataPtr);
        int personalRetMax;
        if (menuCursor->reset)
        {
            itemMenuMode().mode = 4;
            itemMenuMode().boardCursor = 0;
            itemMenuMode().boardScroll = 0;
            personalRetMax = PersonalRetMax(0);
        }
        else
        {
            itemMenuMode().mode = uint16_t(menuCursor->screen[0]);
            int mode = itemMenuMode().mode;
            if (mode < 0 || mode >= 5)
                itemMenuMode().mode = 4;
            personalRetMax = PersonalRetMax(menuCursor->itemCategory);
            itemMenuMode().boardCursor = menuCursor->cursor[0];
            itemMenuMode().boardScroll = itemMenuMode().boardCursor / 5 - 3;
            if (itemMenuMode().boardScroll < 0)
                itemMenuMode().boardScroll = 0;
        }
        memset(AddressOf(initItemModeFrame, throwList[0]), 0, 28);
        for (int categoryCount = 0; turn(categoryCount < 3); categoryCount++)
            g_ItemMenuMode->categoryCounts[categoryCount] = 0;
        itemMenuMode().categoryBits = 0;
        itemMenuMode().weaponFlag = 0;
        if (CheckItemThrow(AddressOf(initItemModeFrame, throwList[0]), 0))
        {
            for (int i = 0; turn(i < 3); i++)
            {
                if (initItemModeFrame->throwList[i] >= 132)
                    g_ItemMenuMode->categoryCounts[0]++;
            }
            int throwList = initItemModeFrame->throwList[3];
            if (throwList >= 257)
                g_ItemMenuMode->categoryCounts[1]++;
            for (int i = 0; turn(i < 3); i++)
            {
                if (initItemModeFrame->throwList[i + 4] < 81)
                    break;
                g_ItemMenuMode->categoryCounts[2]++;
            }
            for (int categoryCount = 0; turn(categoryCount < 3); categoryCount++)
            {
                if (g_ItemMenuMode->categoryCounts[categoryCount] > 0)
                    itemMenuMode().categoryBits |= 1 << ((categoryCount + 1) & 31);
            }
            for (int itemCategory = 2; turn(itemCategory >= 0); itemCategory--)
            {
                if (itemMenuMode().categoryBits & (1 << ((itemCategory + 1) & 31)))
                    itemMenuMode().itemCategory = itemCategory;
            }
            if (itemMenuMode().itemCategory == 1)
            {
                int whoIsWeaponEquip = WhoIsWeaponEquip(throwList);
                itemMenuMode().boardCursor = whoIsWeaponEquip * 10;
                itemMenuMode().boardScroll = itemMenuMode().boardCursor / 5;
                if (itemMenuMode().boardScroll < 0)
                    itemMenuMode().boardScroll = 0;
                if (itemMenuMode().boardScroll >= 10)
                    itemMenuMode().boardScroll = 9;
            }
            itemMenuMode().weaponFlag = 1;
            w.menuUserStatus->stockFull = 1;
        }
        itemMenuMode().boardListY = Float(127 - itemMenuMode().boardScroll * 40);
        itemMenuMode().boardBarY = 140.0f + 114.0f * Float(itemMenuMode().boardScroll) / Float(personalRetMax / 5);
        itemMenuMode().boardPage = 1;
        itemMenuMode().step = 1;
        itemMenuMode().stepFrames = 0;
        int menuModelBuffer = w.menuModelBuffer;
        StartBGReadItemMenuWepIcon(menuModelBuffer, value);
        w.itemMenuBuffer = MenuCalcBufAlignment(menuModelBuffer + (((int(*value) >> 4) + 1) << 4));
        w.menuHaveData = AddressOf(g_ItemMenuMode, gap044[12]).as<HaveItem>();
        StartLoadCharaMDS(w.itemMenuBuffer, chara2, 1);
        w.menuWeaponModelRead = 0;
        memset(IconAutoGet, -1, 48);
        ClsMes_Preset(CommonMenuMes3, 4);
        commonMenuMes3().mesId = -1;
        commonMenuMes3().maxRows = 1;
        commonMenuMes3().cellW = 12;
        commonMenuMes1().mesId = -1;
        atoraNameMes().numberSigned = 0;
        ClsMes_Preset(AtoraNameMes, 1);
        atoraNameMes().mesId = -1;
        atoraNameMes().maxRows = 3;
        for (int line = 0; turn(line < 10); line++)
        {
            AtoraNameMes->textVars[line] = 0;
            AtoraNameMes->numbers[line] = 0;
            if (line >= 0 && line < 10)
            {
                AtoraNameMes->lines[line].x = -1;
                AtoraNameMes->lines[line].y = -1;
            }
        }
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        int chara3 = itemMenuMode().chara;
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        int weaponSlots = menuUserStatus->weaponSlots[chara3];
        if (!int(AddressOf(menuUserStatus, charaWeapons[chara3].weapons[weaponSlots]).address))
        {
            SetNowEquipWeaponDataForMsg(0, 0);
            return;
        }
        SetNowEquipWeaponDataForMsg(menuUserStatus->charaWeapons[chara3].weapons[weaponSlots].weaponId, menuUserStatus->charaWeapons[chara3].weapons[weaponSlots].level);
    }

    // void ChangeMenuChara(): outside the menu's modes 4..13 (0x1DABBE2), L1 / R1 (CGamePad::Down 5 / 10) turn the
    // character back / on, wrapping by the party's size (the status + 5). A new one past the party marks the model read
    // (menuWeaponModelRead = 1); else the read in flight broken, the character's model read into the menu's buffer and
    // the weapon's data for the messages.
    DC_FUNCTION(0x202d50, "ChangeMenuChara__Fv", void, ChangeMenuChara, ())
    {
        World &w = world();
        int mode = menuWepLevelUp().mode;
        if (mode >= 4 && mode < 14)
            return;
        int chara2 = itemMenuMode().chara;
        int partySize = w.menuUserStatus->partySize;
        if (CGamePad_Down(GamePad, 5))
        {
            itemMenuMode().chara--;
            if (itemMenuMode().chara < 0)
                itemMenuMode().chara = partySize - 1;
        }
        if (CGamePad_Down(GamePad, 10))
        {
            itemMenuMode().chara++;
            if (partySize - 1 < itemMenuMode().chara)
                itemMenuMode().chara = 0;
        }
        int chara3 = itemMenuMode().chara;
        if (chara2 == chara3)
            return;
        if (w.menuUserStatus->partySize < chara3)
        {
            w.menuWeaponModelRead = 1;
            return;
        }
        if (ReadBGSync())
            BreakReadBG();
        w.menuWeaponModelRead = StartLoadCharaMDS(w.itemMenuBuffer, itemMenuMode().chara, 0);
        int chara4 = itemMenuMode().chara;
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        int weaponSlots = menuUserStatus->weaponSlots[chara4];
        if (!int(AddressOf(menuUserStatus, charaWeapons[chara4].weapons[weaponSlots]).address))
        {
            SetNowEquipWeaponDataForMsg(0, 0);
            return;
        }
        SetNowEquipWeaponDataForMsg(menuUserStatus->charaWeapons[chara4].weapons[weaponSlots].weaponId, menuUserStatus->charaWeapons[chara4].weapons[weaponSlots].level);
    }

    // int GetMenuItemUseVolume(): the amount the last item used gave (world.h: menuItemUseVolume).
    DC_FUNCTION(0x20c3d0, "GetMenuItemUseVolume__Fv", int, GetMenuItemUseVolume, ())
    {
        return world().menuItemUseVolume;
    }

    // int ItemUseFunc(CUserStatus *status, int item, int chara, int mode, WEAPON_HAVE *weapon): an item's effects
    // (GetItemData's flags + 4 / + 8, its values from + 0xA) used (mode 1) on a character, or on a weapon (modes 2,
    // 4): life (its next life, raised by the item's value, SetNextLife; the 0xAA item a full heal and a drink), its
    // thirst (the floats at + 0x4304 / + 0x42EC), a character's own item (136..141) adding a random amount to its
    // stock (+ 0x4348, up to 99), the 0xB3 item raising the fish count (+ 0x4360, up to 100) with its new slots
    // cleared, the 0xB4 item raising the life cap (to the table at 0x293978), the 0xB6 item the thirst cap (to 90);
    // the status ailments (the word + 0x42C8: 4 poison, 0x10, 0x20, 0x40, 8, their cures and the 0x9A item), the
    // 0xB0 item reviving at half life; on a weapon, the 0xB1 item its whetstone (+ 0x10 up to + 0xC, the next
    // weapon's copy when it is the default), the 0xB2 item its level (WeaponLevelUpValueCalc, except the default
    // weapon or the Hebikiri flagged); with no ailment flagged, the ailments the item gives (+ 4's 0x100..0x800) and
    // their sound. The amount given (the random stock, the fish count) left guest RAM (world.h: menuItemUseVolume).
    // 0: nothing; 1 used; 2 the whetstone on the default weapon. s0 the result, s1 the item's data, s2 the
    // ailments' word, s3 the weapon, s4 the item, s5 the status, s6 the value's index, s7 the ailments, fp the life.
    DC_FUNCTION(0x20c3e0, "ItemUseFunc__FP11CUserStatusiiiP11WEAPON_HAVE", int, ItemUseFunc, (Pointer<CDngStatusData> status, int item, int chara2, int mode, Pointer<WeaponHave> weapon))
    {
        Frame<0x270> frame;
        Pointer<uint32_t> values(frame + 0xb0);
        Pointer<WeaponHave> weaponHave(frame + 0x160);
        Pointer<uint16_t> values2(frame + 0x260);
        World &w = world();
        static constexpr int kCuresAilment[] = {4, 16, 32, 64};
        static constexpr int kCuresFlag[] = {0x4000, 0x8000, 0x10000, 0x20000};
        values[43] = chara2;
        values[42] = mode;
        int n = 0;
        w.menuItemUseVolume = 0;
        values[12] = chara2 << 1;
        Pointer<CDngStatusData> dngStatusData(values[12] + status.address);
        values[36] = int(AddressOf(dngStatusData, hp[0]).address);
        int hp = dngStatusData->hp[0];
        values[32] = int(AddressOf(dngStatusData, hpMax[0]).address);
        values[0] = dngStatusData->hpMax[0];
        values[16] = chara2 << 2;
        int n2 = values[16];
        values[20] = n2 + status.address + 17156;
        values[7] = fptosi(Pointer<CDngStatusData>(n2 + status.address)->water[0]);
        int n3 = values[16];
        values[24] = n3 + status.address + 17132;
        Float waterMax = Pointer<CDngStatusData>(n3 + status.address)->waterMax[0];
        int statusErrors = Pointer<CDngStatusData>(n3 + status.address)->statusErrors[0];
        printf(0x29dd60 /* "trueNo = %d\n" */, item);
        int amount = 0;
        Pointer<UseItemData> itemData = GetItemData(item);
        if (!itemData)
            return 0;
        if (itemData->kind & 4 && values[42] == 1)
        {
            if (item != 170)
            {
                if (itemData->effects & 64 && hp > 0 && hp < int(values[0]))
                {
                    amount = 1;
                    CUserStatus_SetNextLife(status, values[43], int16_t(hp + itemData->amounts[0]), 5.0f);
                    n = 1;
                }
                if (itemData->effects & 128 && 2.0f + Float(int(values[7])) < waterMax)
                {
                    int amounts = itemData->amounts[amount];
                    amount++;
                    Float waterMax2 = Element(CDngStatusData, waterMax, values[24]);
                    Float water = Element(CDngStatusData, water, values[20]) + Float(amounts);
                    if (waterMax2 < water)
                        water = waterMax2;
                    Element(CDngStatusData, water, values[20]) = water;
                    n = 1;
                }
            }
            else if (hp > 0 && hp < int(values[0]))
            {
                amount = 1;
                CUserStatus_SetNextLife(status, values[43], int16_t(hp + 200), 5.0f);
                CUserStatus_AddDrink(status, values[43], -20, 1.0f);
                n = 1;
            }
        }
        if (itemData->kind & 32 && itemData->effects & 32 && item >= 136 && item < 142)
        {
            if (values[43] != item - 136)
                n = 0;
            else
            {
                int n4 = values[16];
                values[28] = n4 + status.address + 17224;
                int defense = Pointer<CDngStatusData>(n4 + status.address)->defense[0];
                values[8] = itemData->amounts[1];
                if (int(values[8]) <= 0)
                {
                    printf(0x29dd70 /* "value=0\n" */);
                    values[8] = 1;
                }
                int n5 = rand();
                int menuItemUseVolume = itemData->amounts[0] + n5 % int(values[8]);
                w.menuItemUseVolume = menuItemUseVolume;
                int defense2 = defense + menuItemUseVolume;
                if (defense2 >= 99)
                    defense2 = 99;
                Element(CDngStatusData, defense, values[28]) = defense2;
                n = 1;
            }
        }
        if (itemData->kind & 1)
        {
            if (values[42] == 1)
            {
                if (itemData->effects & 32)
                {
                    switch (item)
                    {
                    case 179:
                    {
                        // The fish count raised (up to 100), its new slots cleared (-1 below 132).
                        int item2 = status->packSize;
                        if (item2 < 96)
                        {
                            status->packSize += int8_t(uint16_t(itemData->amounts[amount]));
                            w.menuItemUseVolume = status->packSize;
                            if (status->packSize >= 101)
                                status->packSize = 100;
                            while (turn(item2 < status->packSize))
                            {
                                if (status->items[item2] < 132)
                                    status->items[item2] = -1;
                                item2++;
                            }
                            n = 1;
                        }
                        break;
                    }
                    case 180:
                        // The life cap raised by the item's value, up to the character's (0x293978's halves).
                        copyBytes(values2, 0x293978, 12);
                        if (!(statusErrors & 2) && hp > 0)
                        {
                            int hpMax = int16_t(*Pointer<uint16_t>(values[12] + (frame + 0) + 608));
                            if (int16_t(uint16_t(values[0])) >= hpMax)
                                n = 0;
                            else
                            {
                                int n4 = values[32];
                                Element(CDngStatusData, hpMax, uint32_t(n4)) = values[0] + itemData->amounts[amount];
                                int hpMax2 = Element(CDngStatusData, hpMax, uint32_t(n4));
                                if (hpMax2 >= hpMax)
                                {
                                    hpMax2 = int16_t(hpMax);
                                    Element(CDngStatusData, hpMax, values[32]) = hpMax;
                                }
                                CUserStatus_SetNextLife(status, values[43], hpMax2, 0.0f);
                                n = 1;
                            }
                        }
                        else
                            n = 0;
                        break;
                    case 182:
                        if (waterMax <= 90.0f)
                        {
                            Float water = waterMax + Float(itemData->amounts[amount]);
                            Element(CDngStatusData, waterMax, values[24]) = water;
                            Element(CDngStatusData, water, values[20]) = water;
                            n = 1;
                        }
                        break;
                    }
                }
                printf(0x29dd80 /* "prev status = %d\n" */, statusErrors);
                int effects = itemData->effects;
                if (!(statusErrors & 2) && hp > 0)
                {
                    int effects2;
                    for (int i = 0; i < 4; i++)
                    {
                        if (i >= 2)
                        {
                            effects = itemData->effects;
                            effects2 = effects & kCuresFlag[i];
                        }
                        else if (i == 1)
                            effects2 = itemData->effects & kCuresFlag[i];
                        else
                            effects2 = effects & kCuresFlag[i];
                        if (effects2 && statusErrors & kCuresAilment[i])
                        {
                            *Pointer<uint32_t>(n3 + status.address + 17096) = *Pointer<uint32_t>(n3 + status.address + 17096) ^ kCuresAilment[i];
                            n = 1;
                        }
                    }
                    if (item == 154 && statusErrors & 116)
                    {
                        int n4 = *Pointer<uint32_t>(n3 + status.address + 17096) & 8;
                        *Pointer<uint32_t>(n3 + status.address + 17096) = 0;
                        if (n4)
                            *Pointer<uint32_t>(n3 + status.address + 17096) |= 8;
                        n = 1;
                    }
                    if (!w.menuMode && itemData->effects & 4096)
                    {
                        int n4 = *Pointer<uint32_t>(n3 + status.address + 17096);
                        if (!(n4 & 4))
                        {
                            *Pointer<uint32_t>(n3 + status.address + 17096) = n4 | 8;
                            Pointer<CDngStatusData>(values[12] + status.address)->statusTimers[0] = 1800;
                            n = 1;
                        }
                    }
                }
                else if (item == 176)
                {
                    *Pointer<uint32_t>(n3 + status.address + 17096) = 0;
                    Element(CDngStatusData, hp, values[36]) = int(values[0]) >> 1;
                    n = 1;
                }
            }
            int n4 = values[42];
            if (n4 == 4 || n4 == 2)
            {
                if (!weapon)
                    return n;
                int defaultWeaponNo = GetDefaultWeaponNo(values[43]);
                if (item == 177)
                {
                    Float whp = Float(weapon->maxWhp);
                    if (weapon->whp < whp)
                    {
                        weapon->whp = whp;
                        int weaponId = weapon->weaponId;
                        if (weaponId == defaultWeaponNo)
                        {
                            weapon->weaponId = weaponId + 1;
                            WepDataListToHaveCopy(weapon->weaponId, weapon);
                        }
                        n = 2;
                    }
                }
                if (item == 178)
                {
                    if (weapon->weaponId == 268 && !GetMenuHebikiriFlag())
                        return 0;
                    if (weapon->level >= 99)
                        return 0;
                    if (weapon->weaponId != defaultWeaponNo && weapon->abs < GetWeaponMaxExp(weapon))
                    {
                        WeaponLevelUpValueCalc(weapon, weaponHave, 1, 0);
                        memcpy(weapon, weaponHave, 248);
                        weapon->level++;
                        memset(AddressOf(weapon, attach[0]), 0, 192);
                        n = 1;
                    }
                }
            }
        }
        // The ailments the item gives (outside the menu, on a living, unmarked character).
        if (!w.menuMode && !(statusErrors & 2) && hp > 0 && itemData->kind & 2 && values[42] == 1)
        {
            int n4 = *Pointer<uint32_t>(n3 + status.address + 17096);
            if (itemData->effects & 256)
            {
                if (statusErrors & 4)
                    *Pointer<uint32_t>(n3 + status.address + 17096) = n4 ^ 4;
                else
                {
                    *Pointer<uint32_t>(n3 + status.address + 17096) = n4 | 4;
                    *Pointer<uint32_t>(n3 + status.address + 17096) &= -89;
                    Pointer<CDngStatusData>(values[12] + status.address)->statusTimers[0] = 300;
                }
                ComMenuSePlay(107);
            }
            if (itemData->effects & 512)
            {
                int n5 = *Pointer<uint32_t>(n3 + status.address + 17096);
                if (!(n5 & 12))
                {
                    *Pointer<uint32_t>(n3 + status.address + 17096) = n5 | 16;
                    *Pointer<uint32_t>(n3 + status.address + 17096) &= -65;
                    ComMenuSePlay(107);
                }
            }
            if (itemData->effects & 1024)
            {
                *Pointer<uint32_t>(n3 + status.address + 17096) |= 32;
                ComMenuSePlay(107);
            }
            if (itemData->effects & 2048)
            {
                int n5 = *Pointer<uint32_t>(n3 + status.address + 17096);
                if (!(n5 & 28))
                {
                    *Pointer<uint32_t>(n3 + status.address + 17096) = n5 | 64;
                    ComMenuSePlay(107);
                }
            }
            if (n4 != *Pointer<uint32_t>(n3 + status.address + 17096))
                n = 1;
        }
        return n;
    }

    // void StartBGReadItemMenuWepIcon(R *, int): the weapon icons' file read in the background (itemMenuWepIconRead
    // cleared).
    DC_FUNCTION(0x2024b0, "StartBGReadItemMenuWepIcon__FP1Ri", void, StartBGReadItemMenuWepIcon, (int dest, Pointer<int> out))
    {
        StartReadBG();
        *out = LoadFileBGMenuData(0x29da70 /* "wepchara.img" */, dest);
        world().itemMenuWepIconRead = 0;
    }

    // void ReadSyncItemMenuWepIcon(): the weapon icons' read waited for and their textures loaded ("status":
    // statusTexture).
    DC_FUNCTION(0x202510, "ReadSyncItemMenuWepIcon__Fv", void, ReadSyncItemMenuWepIcon, ())
    {
        Frame<0x40> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x10);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x1c);
        World &w = world();
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        copyBlock(textureFileEntry, 0x293490, 36, 16);
        int menuTexture = w.menuTexture;
        textureFileEntry->slot = menuTexture;
        textureFileEntry2->name = readBGFile->data;
        textureFileEntry2->slot = menuTexture;
        w.statusTexture = CTextureManager_GetTexture2(TexManager, 0x29da80 /* "status" */, -1).address;
        CTextureManager_DeleteTextureBlock(TexManager, w.menuTexture);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
    }

    // void ItemMenuMainKey(): the item menu's keys: the modes, the items used, thrown or equipped, the held item's
    // model.
    DC_FUNCTION(0x202f10, "ItemMenuMainKey__Fv", void, ItemMenuMainKey, ())
    {
        Frame<0x220> frame;
        Pointer<ItemMenuMainKeyFrame> itemMenuMainKeyFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x1f4);
        World &w = world();
        Float boardScroll = 0;
        itemMenuMainKeyFrame.as<FloatSaves>()->f21 = boardScroll;
        Float f = 0;
        itemMenuMainKeyFrame.as<FloatSaves>()->f20 = f;
        int menuWeaponModelRead = w.menuWeaponModelRead;
        if (menuWeaponModelRead != 1)
        {
            if (!menuWeaponModelRead && !ReadBGSync())
            {
                if (!w.itemMenuWepIconRead)
                {
                    ReadSyncItemMenuWepIcon();
                    w.itemMenuWepIconRead = 1;
                    itemMenuMode().step = 2;
                }
                MenuCharaMDSBuild2(itemMenuMode().chara, w.menuWeaponModel);
                w.menuWeaponModelRead = 1;
                w.menuChara = 0;
            }
        }
        else
        {
            w.menuChara++;
            CCharacter_Step(MenuCharaFrame);
            if (!itemMenuMode().chara)
                CCharacter_ClothStep(MenuCharaFrame, 0);
            if (w.menuChara >= 4)
                w.menuWeaponModelRead = 2;
        }
        itemMenuMainKeyFrame->oldMode = itemMenuMode().mode;
        itemMenuMainKeyFrame->oldBoardCursor = itemMenuMode().boardCursor;
        itemMenuMainKeyFrame->oldChara = itemMenuMode().chara;
        itemMenuMainKeyFrame->oldItemCategory = itemMenuMode().itemCategory;
        for (int i = 0; turn(i < 18); i++)
        {
            itemMenuMainKeyFrame->throwA[i] = 0;
            itemMenuMainKeyFrame->throwB[i] = 0;
        }
        int itemThrow = CheckItemThrow(AddressOf(itemMenuMainKeyFrame, throwA[0]), AddressOf(itemMenuMainKeyFrame, throwB[0]));
        int flag = 0;
        for (int i = 0; turn(i < 3); i++)
        {
            itemMenuMainKeyFrame->modeMaxNum = 0;
            GetNowModeMaxNum(i, AddressOf(itemMenuMainKeyFrame, modeMaxNum));
            if (itemMenuMainKeyFrame->modeMaxNum)
                flag = 1;
        }
        if (!CMenuIconAutoGet_IsMoveIcon(IconAutoGet) && !itemThrow && !flag && w.menuHaveData->itemId < 81)
        {
            itemMenuMode().weaponFlag = 0;
            w.menuUserStatus->stockFull = 0;
            DeleteMenuTrushMark();
        }
        int step = itemMenuMode().step;
        if (uint32_t(step) < 7)
        {
            jumpTable();
            switch (step)
            {
            case 0:
            {
                int mode = itemMenuMode().mode;
                if (uint32_t(mode) < 6)
                {
                    jumpTable();
                    switch (mode)
                    {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        ChangeMenuChara();
                        ItemMenuModeKey();
                        break;
                    case 4:
                    {
                        int personalBoardKey = PersonalBoardKey();
                        int boardCursor = itemMenuMode().boardCursor / 5 - itemMenuMode().boardScroll;
                        if (!personalBoardKey)
                            break;
                        if (boardCursor < 2)
                        {
                            itemMenuMode().mode = 0;
                            itemMenuMode().boardCursor = 2;
                        }
                        else
                            itemMenuMode().mode = 1;
                        int itemCategory = itemMenuMode().itemCategory;
                        int categoryCounts = g_ItemMenuMode->categoryCounts[itemCategory];
                        if (!(itemMenuMode().categoryBits & (1 << ((itemCategory + 1) & 31))) || !itemMenuMode().weaponFlag)
                            break;
                        itemMenuMode().mode = 5;
                        itemMenuMode().boardCursor = boardCursor;
                        int boardCursor2 = categoryCounts - 1;
                        if (boardCursor2 < itemMenuMode().boardCursor)
                            itemMenuMode().boardCursor = boardCursor2;
                        if (itemMenuMode().boardCursor > 0)
                            break;
                        itemMenuMode().boardCursor = 0;
                        break;
                    }
                    default:
                        ItemMenuModeKey();
                        break;
                    }
                }
                if (w.menuWeaponModelRead >= 2 && menuWepLevelUp().mode == -1)
                {
                    if (CGamePad_Down(GamePad, 64))
                    {
                        int boardCursor = itemMenuMode().boardCursor;
                        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(w.menuHaveData->itemId);
                        int mode2 = itemMenuMode().mode;
                        if (uint32_t(mode2) < 6)
                        {
                            jumpTable();
                            switch (mode2)
                            {
                            case 0:
                            {
                                int itemId = w.menuHaveData->itemId;
                                if ((itemId < 81 || itemId >= 132) && itemId < 257)
                                {
                                    if (CMenuIconAutoGet_IsMoveIcon(IconAutoGet))
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        Pointer<ItemPack> menuItems = w.menuItems;
                                        Pointer<UseItemData> itemData(nullptr);
                                        int slotItems = menuItems->slotItems[boardCursor];
                                        if (slotItems >= 132)
                                            itemData = GetItemData(slotItems);
                                        int word10 = 0;
                                        Pointer<UseItemData> itemData2(nullptr);
                                        int itemId2 = w.menuHaveData->itemId;
                                        if (itemId2 >= 132)
                                        {
                                            itemData2 = GetItemData(itemId2);
                                            word10 = itemData2->word10;
                                        }
                                        int flag2 = 0;
                                        int flag3 = 0;
                                        int flag4 = 0;
                                        if (word10)
                                        {
                                            if (word10 == 1)
                                            {
                                                if (!itemData)
                                                    flag3 = 1;
                                                else
                                                {
                                                    int word102 = itemData->word10;
                                                    if (word102)
                                                    {
                                                        if (word102 == 1)
                                                            flag3 = 1;
                                                    }
                                                    else
                                                    {
                                                        flag3 = 1;
                                                        if (menuItems->slotCounts[boardCursor] >= 2)
                                                            flag3 = 0;
                                                    }
                                                }
                                            }
                                        }
                                        else if (!itemData)
                                            flag3 = 1;
                                        else
                                        {
                                            flag3 = 1;
                                            if (!itemData->word10)
                                            {
                                                if (menuItems->slotItems[boardCursor] == w.menuHaveData->itemId)
                                                {
                                                    if (menuItems->slotCounts[boardCursor] < 9)
                                                        flag2 = 1;
                                                    else
                                                        flag3 = 0;
                                                }
                                                else if (!itemData2)
                                                    flag4 = 1;
                                                else if (menuItems->slotCounts[boardCursor] >= 2)
                                                    flag3 = 0;
                                            }
                                        }
                                        if (!flag3)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            if (flag2)
                                            {
                                                int slotCounts = menuItems->slotCounts[boardCursor];
                                                if (!slotCounts)
                                                    menuItems->slotCounts[boardCursor] = 1;
                                                else
                                                    menuItems->slotCounts[boardCursor] = slotCounts + 1;
                                                InitHaveData(w.menuHaveData);
                                            }
                                            else if (flag4)
                                            {
                                                w.menuHaveData->itemId = uint16_t(menuItems->slotItems[boardCursor]);
                                                w.menuHaveData->source = 0;
                                                w.menuHaveData->fromSlot = boardCursor;
                                                menuItems->slotCounts[boardCursor]--;
                                                if (menuItems->slotCounts[boardCursor] <= 0)
                                                {
                                                    menuItems->slotItems[boardCursor] = -1;
                                                    menuItems->slotCounts[boardCursor] = 0;
                                                }
                                            }
                                            else if (flag3)
                                            {
                                                MenuDataSwap2(AddressOf(menuItems, slotItems[boardCursor]), AddressOf(w.menuHaveData, itemId));
                                                Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                                                int activeItemUses = menuUserStatus->activeItemUses[boardCursor];
                                                menuUserStatus->activeItemUses[boardCursor] = w.menuHaveData->count;
                                                w.menuHaveData->count = activeItemUses;
                                                if (menuItems->slotItems[boardCursor] >= 132)
                                                    menuItems->slotCounts[boardCursor] = 1;
                                                else
                                                    menuItems->slotCounts[boardCursor] = 0;
                                                Pointer<HaveItem> menuHaveData = w.menuHaveData;
                                                if (menuHaveData->itemId >= 132)
                                                {
                                                    menuHaveData->source = 0;
                                                    w.menuHaveData->fromSlot = boardCursor;
                                                }
                                            }
                                            ComMenuSePlay(1);
                                        }
                                    }
                                }
                                else
                                    ComMenuSePlay(2);
                                break;
                            }
                            case 1:
                                if (!commonItemInfo)
                                    ComMenuSePlay(2);
                                else if (commonItemInfo->kind != 1)
                                    ComMenuSePlay(2);
                                else
                                {
                                    int itemUseFunc = ItemUseFunc(w.menuUserStatus, w.menuHaveData->itemId, itemMenuMode().chara, 1, 0);
                                    copyBytes(AddressOf(itemMenuMainKeyFrame, useSounds[0]), 0x2934d0, 16);
                                    int useSounds;
                                    if (itemUseFunc < 4)
                                        useSounds = itemMenuMainKeyFrame->useSounds[itemUseFunc];
                                    else
                                        useSounds = 2;
                                    if (useSounds == 2)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        Pointer<UseItemData> itemData = GetItemData(w.menuHaveData->itemId);
                                        int kind = -1;
                                        if (useSounds > 0)
                                        {
                                            int effects = itemData->effects;
                                            if (effects & 128 && itemData->kind & 4)
                                            {
                                                kind = 5;
                                                f = -5.0f;
                                                boardScroll = -3.0f;
                                            }
                                            if (effects & 64 && itemData->kind & 4)
                                            {
                                                kind = 4;
                                                f = -5.5f;
                                                boardScroll = -6.0f;
                                                ComMenuSePlay(19);
                                            }
                                            if (itemData->effects & 32 && itemData->kind & 32)
                                            {
                                                kind = 8;
                                                f = -5.5f;
                                                boardScroll = -6.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (itemData->kind & 1)
                                            {
                                                int effects2 = itemData->effects;
                                                if (effects2 & 16384 || effects2 & 32768 || effects2 & 0x10000 || effects2 & 0x20000 || effects2 & 0x3c000)
                                                {
                                                    int useTarget;
                                                    switch (w.menuHaveData->itemId)
                                                    {
                                                    case 151:
                                                        useTarget = 418;
                                                        break;
                                                    case 152:
                                                        useTarget = 419;
                                                        break;
                                                    case 153:
                                                        useTarget = 420;
                                                        break;
                                                    case 154:
                                                        useTarget = 421;
                                                        break;
                                                    default:
                                                        useTarget = -1;
                                                        break;
                                                    }
                                                    menuWepLevelUp().useTarget = useTarget;
                                                    menuWepLevelUp().useVolume = 0;
                                                    kind = 9;
                                                    f = -6.0f;
                                                    boardScroll = -2.0f;
                                                    ComMenuSePlay(19);
                                                }
                                            }
                                            if (itemData->kind & 1 && itemData->effects & 4096)
                                            {
                                                kind = 9;
                                                if (!w.menuMode)
                                                    ComMenuSePlay(111);
                                                f = -6.0f;
                                                boardScroll = -2.0f;
                                            }
                                            if (w.menuHaveData->itemId == 179)
                                            {
                                                kind = 13;
                                                f = 19.03f;
                                                boardScroll = 9.1f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (w.menuHaveData->itemId == 180)
                                            {
                                                kind = 12;
                                                f = -5.5f;
                                                boardScroll = -6.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (w.menuHaveData->itemId == 182)
                                            {
                                                kind = 11;
                                                f = -5.5f;
                                                boardScroll = -6.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (w.menuHaveData->itemId == 176)
                                            {
                                                kind = 10;
                                                f = -5.5f;
                                                boardScroll = -2.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (kind > 0)
                                            {
                                                itemMenuMode().step = 4;
                                                int loadBuffer = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                                                int n = fptosi(f);
                                                int n2 = fptosi(boardScroll);
                                                CWeaponLevelUp_CureEffect(g_MenuWepLevelUp, n, n2, loadBuffer, w.itemMenuTexBlock, kind);
                                            }
                                            InitHaveData(w.menuHaveData);
                                        }
                                    }
                                }
                                break;
                            case 2:
                            {
                                int chara2 = itemMenuMode().chara;
                                Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                                int weaponSlots = menuUserStatus->weaponSlots[chara2];
                                itemMenuMode().equipWeapon = AddressOf(menuUserStatus, charaWeapons[chara2].weapons[weaponSlots]);
                                int flag2 = 0;
                                Pointer<WeaponHave> equipWeapon = itemMenuMode().equipWeapon;
                                int weaponId = equipWeapon->weaponId;
                                if (weaponId == GetDefaultWeaponNo(itemMenuMode().chara))
                                    flag2 = 1;
                                int itemId = w.menuHaveData->itemId;
                                if (itemId == 178 && !flag2)
                                {
                                    Pointer<WeaponHave> equipWeapon2 = itemMenuMode().equipWeapon;
                                    if (equipWeapon2->abs >= GetWeaponMaxExp(equipWeapon))
                                        ComMenuSePlay(2);
                                    else if (equipWeapon2->level >= 99)
                                        ComMenuSePlay(2);
                                    else if (equipWeapon2->weaponId == 268 && !GetMenuHebikiriFlag())
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        itemMenuMode().step = 6;
                                        itemMenuMode().dialogMessage = 2;
                                        itemMenuMode().dialogChoice = 1;
                                        ComMenuSePlay(1);
                                    }
                                }
                                else if (itemId != 178 && itemId != 177)
                                    ComMenuSePlay(2);
                                else
                                {
                                    int itemUseFunc = ItemUseFunc(w.menuUserStatus, itemId, itemMenuMode().chara, 4, equipWeapon);
                                    int weaponId2 = itemMenuMode().equipWeapon->weaponId;
                                    if (uint32_t(itemUseFunc - 1) < 2)
                                    {
                                        *Pointer<uint32_t>(frame + 0x214) = *Pointer<uint32_t>(0x2a2090);
                                        ComMenuSePlay(Element(ItemMenuMainKeyFrame, useSounds2, itemUseFunc * 2 + bytes.address + 530));
                                        CWeaponLevelUp_CureEffect(g_MenuWepLevelUp, -16, 1, menuExCashBuffer().base + (menuExCashBuffer().used << 4), w.itemMenuTexBlock, 6);
                                        if (!w.menuMode)
                                        {
                                            if (weaponId != weaponId2)
                                            {
                                                int chara3 = itemMenuMode().chara;
                                                if (chara3 == w.menuUserStatus->chara)
                                                {
                                                    EquipWeaponFrame(DefaultWeapon, chara3, w.dunWeaponFlag);
                                                    if (w.menuUserStatus->chara == 5)
                                                    {
                                                        w.dunShotEffect = CharaMainEffectCrash;
                                                        btActStatus().weaponEffectKind = 0;
                                                    }
                                                }
                                            }
                                            MenuWeaponSpSet(MainWeapon, itemMenuMode().equipWeapon);
                                        }
                                        Pointer<WeaponHave> equipWeapon2 = itemMenuMode().equipWeapon;
                                        SetNowEquipWeaponDataForMsg(equipWeapon2->weaponId, equipWeapon2->level);
                                        InitHaveData(w.menuHaveData);
                                    }
                                    else
                                        ComMenuSePlay(2);
                                }
                                break;
                            }
                            case 3:
                                ComMenuSePlay(2);
                                break;
                            case 4:
                            {
                                int itemId = w.menuHaveData->itemId;
                                if (itemMenuMode().boardPage == 2)
                                {
                                    int n = int16_t(itemId);
                                    if (n < 81)
                                        ComMenuSePlay(2);
                                    else if (IsEnableTrushThrow(n))
                                    {
                                        g_ItemMenuMode->half3C = 1;
                                        g_ItemMenuMode->word40 = 0;
                                        InitHaveData(w.menuHaveData);
                                        ComMenuSePlay(1);
                                    }
                                    else
                                        ComMenuSePlay(2);
                                }
                                else
                                {
                                    int weaponId = -1;
                                    int n = int16_t(itemId);
                                    if (itemMenuMode().itemCategory == 1)
                                    {
                                        int boardCursor2 = itemMenuMode().boardCursor;
                                        int n2 = boardCursor2 % 10;
                                        itemMenuMode().equipWeapon = AddressOf(w.menuUserStatus, charaWeapons[boardCursor2 / 10].weapons[n2]);
                                        weaponId = itemMenuMode().equipWeapon->weaponId;
                                    }
                                    int personalBoardItemGetorSwap = PersonalBoardItemGetorSwap(itemMenuMode().boardCursor);
                                    if (!personalBoardItemGetorSwap)
                                        ComMenuSePlay(2);
                                    else if (personalBoardItemGetorSwap == 1)
                                    {
                                        Pointer<HaveItem> menuHaveData = w.menuHaveData;
                                        if (menuHaveData->itemId >= 81)
                                            menuHaveData->source = 4;
                                        else
                                        {
                                            InitHaveData(menuHaveData);
                                            InitHaveWep(AddressOf(g_ItemMenuMode, haveWepNo));
                                            InitHaveAttach(AddressOf(g_ItemMenuMode, gap066[246]));
                                        }
                                        ComMenuSePlay(1);
                                    }
                                    else if (personalBoardItemGetorSwap == 2)
                                    {
                                        int boardCursor2 = itemMenuMode().boardCursor;
                                        Float f2 = 4.3f + 3.2f * Float(boardCursor2 % 5);
                                        Float boardScroll2 = 6.7f - 3.2f * Float(boardCursor2 / 5 - itemMenuMode().boardScroll);
                                        if (n == 177)
                                        {
                                            int loadBuffer = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                                            int n2 = fptosi(f2);
                                            int n3 = fptosi(boardScroll2);
                                            CWeaponLevelUp_CureEffect(g_MenuWepLevelUp, n2, n3, loadBuffer, w.itemMenuTexBlock, 6);
                                        }
                                        if (itemMenuMode().itemCategory == 1)
                                        {
                                            if (n == 177)
                                            {
                                                int weaponId2 = itemMenuMode().equipWeapon->weaponId;
                                                if (!w.menuMode)
                                                {
                                                    if (weaponId2 != weaponId)
                                                        EquipWeaponFrame(DefaultWeapon, itemMenuMode().chara, w.dunWeaponFlag);
                                                    MenuWeaponSpSet(MainWeapon, itemMenuMode().equipWeapon);
                                                }
                                                ComMenuSePlay(24);
                                            }
                                            if (n == 178 && weaponId != GetDefaultWeaponNo(itemMenuMode().boardCursor / 10))
                                            {
                                                itemMenuMode().step = 6;
                                                itemMenuMode().dialogMessage = 4;
                                                itemMenuMode().dialogChoice = 1;
                                                ComMenuSePlay(1);
                                            }
                                        }
                                    }
                                    else if (personalBoardItemGetorSwap == 1)
                                        ComMenuSePlay(1);
                                    else
                                        ComMenuSePlay(2);
                                }
                                break;
                            }
                            default:
                                if (ItemTrushKey(AddressOf(itemMenuMainKeyFrame, throwA[0]), AddressOf(itemMenuMainKeyFrame, throwB[0]), itemMenuMode().boardCursor))
                                {
                                    w.menuHaveData->source = 5;
                                    w.menuHaveData->fromSlot = itemMenuMode().boardCursor;
                                    ComMenuSePlay(1);
                                }
                                else
                                    ComMenuSePlay(2);
                                break;
                            }
                        }
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        ComMenuSePlay(2);
                        if (w.menuHaveData->itemId < 81 && !CMenuIconAutoGet_IsMoveIcon(IconAutoGet) && !itemMenuMode().weaponFlag)
                        {
                            w.battleMenuFlag = 17;
                            int menuModelBuffer = w.menuModelBuffer;
                            if (!w.menuMode)
                                w.itemMenuModelBuilt = DngActItemModelReadStart(menuModelBuffer);
                            ExitItemSelect();
                            itemMenuMode().step = 3;
                            itemMenuMode().stepFrames = 0;
                        }
                        else if (CMenuIconAutoGet_IsMoveIcon(IconAutoGet))
                            ComMenuSePlay(2);
                        else
                        {
                            Pointer<HaveItem> menuHaveData = w.menuHaveData;
                            int n = int(AddressOf(menuHaveData, itemId).address);
                            int itemId = menuHaveData->itemId;
                            switch (int(menuHaveData->source))
                            {
                            case 0:
                            {
                                int fromSlot = menuHaveData->fromSlot;
                                Pointer<ItemPack> menuItems = w.menuItems;
                                int activeItemUses = int16_t(uint16_t(w.menuUserStatus->activeItemUses[fromSlot]));
                                int slotCounts = menuItems->slotCounts[fromSlot];
                                if (slotCounts < 2 && menuItems->slotItems[fromSlot] != int16_t(itemId) && int16_t(itemId) >= 132)
                                {
                                    MenuDataSwap2(AddressOf(menuItems, slotItems[fromSlot]), n);
                                    int count2 = w.menuHaveData->count;
                                    if (count2 <= 0)
                                        count2 = 0;
                                    w.menuUserStatus->activeItemUses[fromSlot] = count2;
                                    w.menuHaveData->count = activeItemUses;
                                    menuItems->slotCounts[fromSlot] = 1;
                                }
                                else
                                {
                                    int item = int16_t(itemId);
                                    if (menuItems->slotItems[fromSlot] == item && item >= 132 && slotCounts < 9)
                                    {
                                        Pointer<UseItemData> itemData = GetItemData(item);
                                        int word10 = itemData->word10;
                                        if (word10)
                                        {
                                            if (word10 == 1)
                                            {
                                                MenuDataSwap2(AddressOf(menuItems, slotItems[fromSlot]), AddressOf(w.menuHaveData, itemId));
                                                int count2 = w.menuHaveData->count;
                                                if (count2 <= 0)
                                                    count2 = 0;
                                                w.menuUserStatus->activeItemUses[fromSlot] = count2;
                                                w.menuHaveData->count = activeItemUses;
                                                menuItems->slotCounts[fromSlot] = 1;
                                            }
                                        }
                                        else
                                        {
                                            menuItems->slotCounts[fromSlot]++;
                                            InitHaveData(w.menuHaveData);
                                        }
                                        Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
                                        if (menuHaveData2->itemId < 81)
                                            InitHaveData(menuHaveData2);
                                    }
                                }
                                break;
                            }
                            case 4:
                                PersonalBoardItemCancel();
                                break;
                            case 5:
                            {
                                int item = int16_t(itemId);
                                int whatIsKindofItem = WhatIsKindofItem(item);
                                switch (whatIsKindofItem)
                                {
                                case 0:
                                {
                                    Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
                                    Pointer<ItemPack> menuItems = w.menuItems;
                                    MenuDataSwap2(AddressOf(menuHaveData2, itemId), AddressOf(menuItems, items[menuItems->size + menuHaveData2->fromSlot]));
                                    Pointer<HaveItem> menuHaveData3 = w.menuHaveData;
                                    Pointer<ItemPack> menuItems2 = w.menuItems;
                                    MenuDataSwap2(AddressOf(menuHaveData3, count), AddressOf(menuItems2, counts[menuItems2->size + menuHaveData3->fromSlot]));
                                    break;
                                }
                                case 1:
                                {
                                    int whoIsWeaponEquip = WhoIsWeaponEquip(item) * 2728;
                                    Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                                    int weaponId = Member(CharaWeapons, weapons[10].weaponId, menuUserStatus.address + whoIsWeaponEquip + 20156);
                                    MenuDataSwap4(menuUserStatus.address + whoIsWeaponEquip + 20156, AddressOf(g_ItemMenuMode, haveWepNo));
                                    w.menuHaveData->itemId = weaponId;
                                    Pointer<WeaponHave>(menuUserStatus.address + whoIsWeaponEquip + 20156)->weaponId = itemId;
                                    Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
                                    if (menuHaveData2->itemId < 257)
                                    {
                                        InitHaveData(menuHaveData2);
                                        InitHaveWep(AddressOf(g_ItemMenuMode, haveWepNo));
                                    }
                                    break;
                                }
                                case 2:
                                {
                                    Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                                    int fromSlot = w.menuHaveData->fromSlot;
                                    int itemId2 = menuUserStatus->attachStock[fromSlot].itemId;
                                    MenuDataSwap5(AddressOf(menuUserStatus, attachStock[fromSlot]), AddressOf(g_ItemMenuMode, gap066[246]));
                                    w.menuHaveData->itemId = itemId2;
                                    menuUserStatus->attachStock[fromSlot].itemId = itemId;
                                    break;
                                }
                                }
                                break;
                            }
                            }
                        }
                    }
                    else if (CGamePad_Down(GamePad, 128))
                    {
                        int mode2 = itemMenuMode().mode;
                        if (mode2 != 1 && mode2 != 3 && mode2 != 4)
                        {
                            if (!mode2)
                            {
                                int boardCursor = itemMenuMode().boardCursor;
                                Pointer<ItemPack> menuItems = w.menuItems;
                                int activeItemUses = int16_t(uint16_t(w.menuUserStatus->activeItemUses[boardCursor]));
                                if (menuItems->slotItems[boardCursor] > 0)
                                {
                                    int item = 0;
                                    for (;;)
                                    {
                                        if (menuItems->slotCounts[boardCursor] <= 0)
                                        {
                                            if (item >= w.menuItems->size)
                                                break;
                                            loopTurned();
                                        }
                                        else
                                            loopTurned();
                                        if (menuItems->items[item] < 0)
                                        {
                                            menuItems->items[item] = uint16_t(menuItems->slotItems[boardCursor]);
                                            menuItems->counts[item] = activeItemUses;
                                            w.menuUserStatus->activeItemUses[boardCursor] = 0;
                                            menuItems->slotCounts[boardCursor]--;
                                            if (menuItems->slotCounts[boardCursor] <= 0)
                                            {
                                                menuItems->slotItems[boardCursor] = -1;
                                                break;
                                            }
                                        }
                                        item++;
                                    }
                                }
                                if (w.menuUserStatus->stockFull)
                                {
                                    DeleteMenuTrushMark();
                                    SetMenuTrushMark(AddressOf(w.menuUserStatus, packSize));
                                }
                                ComMenuSePlay(2);
                            }
                        }
                        else
                        {
                            int itemCategory = itemMenuMode().itemCategory;
                            if (itemCategory != 2)
                            {
                                if (!itemCategory)
                                {
                                    SeitonItemBoard(w.menuItems);
                                    Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                                    if (menuUserStatus->stockFull)
                                        SetMenuTrushMark(AddressOf(menuUserStatus, packSize));
                                    ComMenuSePlay(1);
                                }
                            }
                            else
                            {
                                SeitonAttachBoard(AddressOf(w.menuUserStatus, attachStock[0]));
                                ComMenuSePlay(1);
                            }
                        }
                    }
                    else if (CGamePad_Down(GamePad, 16))
                    {
                        itemMenuMainKeyFrame->boardCursor = itemMenuMode().boardCursor;
                        Pointer<ItemPack> menuItems = w.menuItems;
                        int mode2 = itemMenuMode().mode;
                        if (mode2 != 4)
                        {
                            if (!mode2)
                            {
                                int boardCursor = itemMenuMainKeyFrame->boardCursor;
                                int slotItems = menuItems->slotItems[boardCursor];
                                if (slotItems < 132)
                                    ComMenuSePlay(2);
                                else
                                {
                                    Pointer<UseItemData> itemData = GetItemData(slotItems);
                                    if (itemData->word10 == 2)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        int isSameItem = CMenuIconAutoGet_IsSameItem(IconAutoGet, menuItems->slotItems[boardCursor]);
                                        if (isSameItem > 0)
                                            ComMenuSePlay(1);
                                        else if (itemData->word10 == 1)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            int space = CMenuIconAutoGet_GetSpace(IconAutoGet);
                                            int slotCounts = menuItems->slotCounts[boardCursor];
                                            int n = slotCounts + isSameItem;
                                            if (n < 9 && space >= 0)
                                            {
                                                int itemId = w.menuHaveData->itemId;
                                                if (itemId >= 132 && itemId == menuItems->slotItems[boardCursor] && n == 8)
                                                {
                                                    menuItems->slotCounts[boardCursor] = slotCounts + 1;
                                                    w.menuHaveData->itemId = 0;
                                                    ComMenuSePlay(1);
                                                }
                                                else
                                                {
                                                    int flag2 = 0;
                                                    int item = 0;
                                                    for (;;)
                                                    {
                                                        Pointer<ItemPack> menuItems2 = w.menuItems;
                                                        if (item >= menuItems2->size)
                                                            break;
                                                        loopTurned();
                                                        int slotItems2 = menuItems->slotItems[boardCursor];
                                                        if ((slotItems2 < 132 || slotItems2 == menuItems->items[item]) && (slotItems2 >= 132 || itemId == menuItems->items[item]))
                                                        {
                                                            int n2 = item / 5;
                                                            int boardListY = fptosi(itemMenuMode().boardListY + Float(n2 * 40));
                                                            if (boardListY >= 120 && boardListY < 281)
                                                            {
                                                                int n3 = item % 5;
                                                                int n4 = n3 * 40 + 360;
                                                                int count2 = menuItems2->counts[boardCursor];
                                                                if (slotItems2 < 0)
                                                                    slotItems2 = itemId;
                                                                CMenuIconAutoGet_IconMoveTarSet(IconAutoGet, space, itemMenuMainKeyFrame->boardCursor, slotItems2, count2, Float(n4), Float(boardListY));
                                                            }
                                                            else
                                                            {
                                                                if (slotItems2 <= 0)
                                                                    menuItems->slotItems[boardCursor] = itemId;
                                                                menuItems->slotCounts[boardCursor]++;
                                                            }
                                                            menuItems->items[item] = -1;
                                                            flag2 = 1;
                                                            break;
                                                        }
                                                        item++;
                                                    }
                                                    if (!flag2)
                                                    {
                                                        int itemId2 = w.menuHaveData->itemId;
                                                        if (itemId2 > 0 && itemId2 == menuItems->slotItems[boardCursor])
                                                        {
                                                            menuItems->slotCounts[boardCursor]++;
                                                            w.menuHaveData->itemId = 0;
                                                            flag2 = 1;
                                                        }
                                                    }
                                                    if (flag2)
                                                        ComMenuSePlay(1);
                                                    else
                                                        ComMenuSePlay(2);
                                                }
                                            }
                                            else
                                                ComMenuSePlay(2);
                                        }
                                    }
                                }
                            }
                        }
                        else if (itemMenuMode().boardPage == 2)
                            ComMenuSePlay(2);
                        else
                        {
                            int itemCategory = itemMenuMode().itemCategory;
                            if (itemCategory != 1 && itemCategory != 2)
                            {
                                int space = CMenuIconAutoGet_GetSpace(IconAutoGet);
                                if (space >= 0)
                                {
                                    if (CMenuIconAutoGet_IsMoveIcon(IconAutoGet))
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        int boardCursor = itemMenuMode().boardCursor;
                                        int boardNowPosItemExist = SearchBoardNowPosItemExist(itemMenuMode().itemCategory, boardCursor);
                                        if (boardNowPosItemExist < 132)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            Pointer<UseItemData> itemData = GetItemData(boardNowPosItemExist);
                                            itemMenuMainKeyFrame->itemData = itemData;
                                            if (itemData->word10 == 2)
                                                ComMenuSePlay(2);
                                            else
                                            {
                                                itemMenuMainKeyFrame->boardSlotValue = w.menuItems->counts[itemMenuMode().boardCursor];
                                                int flag2 = 0;
                                                int n = -1;
                                                int slotCount;
                                                for (slotCount = 0; turn(slotCount < 3); slotCount++)
                                                {
                                                    int slotItems = w.menuItems->slotItems[slotCount];
                                                    int moveIconGole = CMenuIconAutoGet_GetMoveIconGole(IconAutoGet, slotCount, slotItems);
                                                    int word10 = itemMenuMainKeyFrame->itemData->word10;
                                                    if ((!word10 && slotItems == boardNowPosItemExist && w.menuItems->slotCounts[slotCount] + moveIconGole < 9) || (word10 == 1 && slotItems < 132))
                                                    {
                                                        flag2 = 1;
                                                        break;
                                                    }
                                                    if (slotItems < 132)
                                                    {
                                                        n = slotCount;
                                                        break;
                                                    }
                                                }
                                                if (!flag2 && n < 0)
                                                    ComMenuSePlay(2);
                                                else
                                                {
                                                    int slotCount2 = 0;
                                                    if (!flag2)
                                                    {
                                                        if (n >= 0)
                                                            slotCount2 = n;
                                                    }
                                                    else
                                                    {
                                                        slotCount2 = slotCount;
                                                        Pointer<UseItemData> itemData2 = GetItemData(boardNowPosItemExist);
                                                        if (itemData2->word10 == 1 && w.menuItems->slotCounts[slotCount] == 1)
                                                        {
                                                            ComMenuSePlay(2);
                                                            break;
                                                        }
                                                    }
                                                    int n2 = boardCursor / 5;
                                                    int boardListY = fptosi(itemMenuMode().boardListY + Float(n2 * 40));
                                                    if (boardListY >= 120 && boardListY < 281)
                                                    {
                                                        int n3 = boardCursor % 5;
                                                        CMenuIconAutoGet_IconMoveTarSet(IconAutoGet, space, slotCount2, boardNowPosItemExist, itemMenuMainKeyFrame->boardSlotValue, Float(n3 * 40 + 374), Float(boardListY));
                                                    }
                                                    else
                                                    {
                                                        Pointer<ItemPack> menuItems2 = w.menuItems;
                                                        menuItems2->slotCounts[slotCount2]++;
                                                    }
                                                    menuItems->items[boardCursor] = -1;
                                                    ComMenuSePlay(1);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            else
                                ComMenuSePlay(2);
                        }
                    }
                }
                break;
            }
            case 1:
                ToFromSelect(0);
                break;
            case 2:
            {
                int toFromSelect = ToFromSelect(0);
                itemMenuMode().stepFrames++;
                if (itemMenuMode().stepFrames >= 17 && toFromSelect)
                {
                    w.menuScreenFade = -1;
                    itemMenuMode().step = 0;
                    itemMenuMode().stepFrames = 0;
                    w.battleMenuFlag = 1;
                }
                break;
            }
            case 3:
            {
                int toFromSelect = ToFromSelect(1);
                if (!w.itemMenuModelBuilt)
                    w.itemMenuModelBuilt = DngActItemModelBuild(0);
                itemMenuMode().stepFrames++;
                if (itemMenuMode().stepFrames >= 18 && toFromSelect && w.itemMenuModelBuilt)
                {
                    ExistItemMenu();
                    w.battleMenuFlag = 0;
                }
                break;
            }
            case 4:
            {
                int state = menuWepLevelUp().state;
                int menuKind = menuWepLevelUp().menuKind;
                if (menuKind != 21 && menuKind != 29 && menuKind != 27 && menuKind != 31 && menuKind != 31 && menuKind != 25 && (menuKind != 23 || menuWepLevelUp().useTarget < 401))
                {
                    if ((menuKind == 13 || menuKind == 15 || (menuKind == 23 && menuWepLevelUp().useTarget < 400) || menuKind == 17) && state == 3)
                    {
                        itemMenuMode().step = 0;
                        CWeaponLevelUp_Initialize(g_MenuWepLevelUp);
                    }
                }
                else if (state == 3 && CGamePad_Down(GamePad, 96))
                {
                    itemMenuMode().step = 0;
                    CWeaponLevelUp_SetSnd(g_MenuWepLevelUp, menuWepLevelUp().soundA, menuWepLevelUp().soundB, 7);
                    CWeaponLevelUp_Initialize(g_MenuWepLevelUp);
                }
                break;
            }
            case 5:
                if (DebugItemGetKey() == -1)
                    itemMenuMode().step = 0;
                break;
            default:
                if (CGamePad_Down(GamePad, 20480))
                {
                    if (itemMenuMode().dialogChoice)
                        itemMenuMode().dialogChoice = 0;
                    else
                        itemMenuMode().dialogChoice = 1;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(GamePad, 64))
                {
                    if (!itemMenuMode().dialogChoice)
                    {
                        int itemUseFunc = ItemUseFunc(w.menuUserStatus, w.menuHaveData->itemId, itemMenuMode().chara, 2, itemMenuMode().equipWeapon);
                        if (uint32_t(itemUseFunc - 1) < 2)
                        {
                            itemMenuMainKeyFrame->gpConstant = *Pointer<uint64_t>(0x2a2088);
                            ComMenuSePlay(values[itemUseFunc]);
                        }
                        int dialogMessage = itemMenuMode().dialogMessage;
                        if (dialogMessage == 2)
                        {
                            f = -16.95f;
                            boardScroll = 1.0f;
                        }
                        if (dialogMessage == 4)
                        {
                            int boardCursor = itemMenuMode().boardCursor;
                            f = 4.3f + 3.2f * Float(boardCursor % 5);
                            boardScroll = 6.7f - 3.2f * Float(boardCursor / 5 - itemMenuMode().boardScroll);
                        }
                        int loadBuffer = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                        int n = fptosi(f);
                        int n2 = fptosi(boardScroll);
                        CWeaponLevelUp_CureEffect(g_MenuWepLevelUp, n, n2, loadBuffer, w.itemMenuTexBlock, 6);
                        InitHaveData(w.menuHaveData);
                        itemMenuMode().step = 0;
                        ComMenuSePlay(24);
                    }
                    else
                    {
                        itemMenuMode().step = 0;
                        ComMenuSePlay(2);
                    }
                }
                else if (CGamePad_Down(GamePad, 32))
                {
                    itemMenuMode().step = 0;
                    ComMenuSePlay(2);
                }
                break;
            }
        }
        if (itemMenuMainKeyFrame->oldMode != itemMenuMode().mode || itemMenuMainKeyFrame->oldBoardCursor != itemMenuMode().boardCursor || itemMenuMainKeyFrame->oldChara != itemMenuMode().chara || itemMenuMainKeyFrame->oldItemCategory != itemMenuMode().itemCategory)
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 15) && itemMenuMode().mode == 1 && itemMenuMainKeyFrame->oldChara == itemMenuMode().chara)
            ComMenuSePlay(2);
        int boardCursor = itemMenuMode().boardCursor;
        int chara2 = -1;
        itemMenuMainKeyFrame->msgArg2 = -1;
        itemMenuMainKeyFrame->msgArg1 = -1;
        GetCommonItemInfo(w.menuHaveData->itemId);
        int itemId = w.menuHaveData->itemId;
        if (itemId >= 81)
        {
            if (itemId == 90)
                itemMenuMainKeyFrame->msgArg1 = GetWeaponMsgNo2(itemMenuMode().attachMsgItem);
            itemMenuMainKeyFrame->msgArg2 = GetAttachVolumeForMsg(AddressOf(g_ItemMenuMode, gap066[246]));
        }
        uint64_t mode45Mes = itemModeMes().mode45Mes;
        Float mode6Mes = asFloat(itemModeMes().mode6Mes);
        copyBytes(AddressOf(itemMenuMainKeyFrame, modeMes[0]), 0x2934e0, 16);
        *AddressOf(itemMenuMainKeyFrame, modeMes[4]).as<uint64_t>() = mode45Mes;
        itemMenuMainKeyFrame->modeMes[6] = mode6Mes.bits;
        int mode = itemMenuMode().mode;
        int mesId = itemMenuMainKeyFrame->modeMes[mode];
        if (uint32_t(mode) < 6)
        {
            switch (mode)
            {
            case 0:
            {
                int slotItem = w.menuItems->slotItems[boardCursor];
                if (slotItem >= 132)
                    mesId = slotItem + 500;
                break;
            }
            case 1:
                chara2 = itemMenuMode().chara;
                break;
            case 2:
                GetNowEquipWeaponDataForMsg(AddressOf(itemMenuMainKeyFrame, msgArg1), AddressOf(itemMenuMainKeyFrame, msgArg2));
                break;
            case 3:
                break;
            case 4:
            {
                int keyMode = AddressOf(g_ItemMenuMode, gap020[0]).as<PersonalBoard>()->keyMode;
                if (keyMode == 2)
                {
                    if (w.menuHaveData->itemId < 81)
                        mesId = 190;
                }
                else if (keyMode == 1)
                {
                    switch (AddressOf(g_ItemMenuMode, gap020[0]).as<PersonalBoard>()->tab)
                    {
                    case 0:
                    {
                        int items = w.menuItems->items[boardCursor];
                        if (items >= 132)
                            mesId = items + 500;
                        break;
                    }
                    case 1:
                    {
                        int cursor = AddressOf(g_ItemMenuMode, gap020[0]).as<PersonalBoard>()->cursor;
                        int weapon = cursor % 10;
                        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                        int charaWeapon = cursor / 10;
                        int weaponId = menuUserStatus->charaWeapons[charaWeapon].weapons[weapon].weaponId;
                        if (weaponId >= 257)
                        {
                            mesId = GetWeaponMsgNo2(weaponId) + 500;
                            itemMenuMainKeyFrame->msgArg2 = menuUserStatus->charaWeapons[charaWeapon].weapons[weapon].level;
                        }
                        break;
                    }
                    case 2:
                    {
                        Pointer<AttachList> entries = AddressOf(g_ItemMenuMode, gap020[0]).as<PersonalBoard>()->entries;
                        int boardCursor2 = itemMenuMode().boardCursor;
                        int itemId2 = entries[boardCursor2].itemId;
                        if (itemId2 >= 81)
                        {
                            mesId = itemId2 + 500;
                            itemMenuMainKeyFrame->msgArg2 = GetAttachVolumeForMsg(entries + boardCursor2);
                            if (entries[boardCursor2].itemId == 90)
                                itemMenuMainKeyFrame->msgArg1 = GetWeaponMsgNo2(entries[boardCursor2].weaponId);
                        }
                        break;
                    }
                    }
                }
                break;
            }
            default:
                switch (int(itemMenuMode().itemCategory))
                {
                case 0:
                {
                    Pointer<ItemPack> menuItems = w.menuItems;
                    int items = menuItems->items[menuItems->size + itemMenuMode().boardCursor];
                    if (items >= 132)
                        mesId = items + 500;
                    break;
                }
                case 1:
                    for (int charaWeapon = 0; turn(charaWeapon < 6); charaWeapon++)
                    {
                        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                        int weaponId = menuUserStatus->charaWeapons[charaWeapon].weapons[10].weaponId;
                        if (weaponId >= 257)
                        {
                            mesId = GetWeaponMsgNo2(weaponId) + 500;
                            itemMenuMainKeyFrame->msgArg2 = menuUserStatus->charaWeapons[charaWeapon].weapons[10].level;
                            break;
                        }
                    }
                    break;
                case 2:
                {
                    Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                    int itemId2 = menuUserStatus->attachStock[boardCursor + 40].itemId;
                    if (itemId2 >= 81)
                    {
                        mesId = itemId2 + 500;
                        if (itemId2 == 90)
                            itemMenuMainKeyFrame->msgArg1 = GetWeaponMsgNo2(menuUserStatus->attachStock[boardCursor + 40].weaponId);
                        itemMenuMainKeyFrame->msgArg2 = GetAttachVolumeForMsg(AddressOf(menuUserStatus, attachStock[boardCursor + 40]));
                    }
                    break;
                }
                }
                break;
            }
        }
        if (mesId < 0)
            mesId = 0;
        if (itemMenuMode().step != 5)
        {
            int flag2 = 0;
            if (commonMenuMes2().mesId != mesId)
                flag2 = 1;
            int textVars = commonMenuMes2().textVars[0];
            int number = commonMenuMes2().number;
            int msgArg1 = itemMenuMainKeyFrame->msgArg1;
            if (msgArg1 <= 0 || textVars == msgArg1 + 100)
            {
                int msgArg2 = itemMenuMainKeyFrame->msgArg2;
                if ((msgArg2 < 0 || number == msgArg2) && (chara2 < 0 || textVars == chara2 + 50) && !flag2)
                    goto L1;
            }
            commonMenuMes2().numberSigned = 1;
            commonMenuMes2().numberZero = 0;
            commonMenuMes2().number = itemMenuMainKeyFrame->msgArg2;
            if (msgArg1 > 0)
                commonMenuMes2().textVars[0] = msgArg1 + 100;
            if (chara2 >= 0)
                commonMenuMes2().textVars[0] = chara2 + 50;
            commonMenuMes2().mesId = -1;
            ClsMes_MakeMesWin(CommonMenuMes2, mesId);
        }
    L1:
        if (!itemMenuMode().weaponFlag)
        {
            int mode2 = itemMenuMode().mode;
            if (uint32_t(mode2) < 6)
            {
                jumpTable();
                switch (mode2)
                {
                default:
                {
                    Float mode45Mes2 = asFloat(itemModeHelpMes().mode45Mes);
                    *Pointer<uint64_t>(frame + 0x200) = *Pointer<uint64_t>(0x293500);
                    *AddressOf(itemMenuMainKeyFrame, helpMes[4]).as<uint32_t>() = mode45Mes2.bits;
                    int helpMes = itemMenuMainKeyFrame->helpMes[mode2];
                    if (atoraNameMes().mesId != helpMes)
                        ClsMes_MakeMesWin(AtoraNameMes, helpMes);
                    break;
                }
                }
            }
        }
    }

    // void ItemMenuModeDraw(): the item menu drawn by its mode.
    DC_FUNCTION(0x2059b0, "ItemMenuModeDraw__Fv", void, ItemMenuModeDraw, ())
    {
        Frame<0xe0> frame;
        Pointer<ItemMenuModeDrawFrame> itemMenuModeDrawFrame(frame + 0x0);
        BtlMenuTexBlockEnter();
        world().statusTexture = CTextureManager_GetTexture2(TexManager, 0x29da80 /* "status" */, -1).address;
        int mode = itemMenuMode().mode;
        if (uint32_t(mode) < 6)
        {
            jumpTable();
            switch (mode)
            {
            default:
            {
                ActiveItemDraw(58, 74, 128);
                DrawPersonalBoard(340, 120, itemMenuMode().itemCategory, 128, 0);
                CommonTrushDraw(562, 268, 128);
                CommonMoneyBoardDraw(355, 288, world().menuUserStatus->money, 128);
                DrawTrushItem();
                CMenuIconAutoGet_IconAutoMove(IconAutoGet);
                CMenuIconAutoGet_IconAutoMoveDraw(IconAutoGet);
                ItemMenuCharaStatusDraw(58, 180, itemMenuMode().chara, 128);
                MenuTextureReload(world().battleMenuReadBlock);
                int n = -1;
                int n2 = -1;
                int n3 = -1;
                int mode2 = itemMenuMode().mode;
                if (uint32_t(mode2) < 6)
                {
                    jumpTable();
                    switch (mode2)
                    {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        if (world().menuUserStatus->partySize >= 2)
                        {
                            n = 50;
                            n2 = 156;
                            n3 = 232;
                        }
                        break;
                    default:
                        n = 326;
                        n2 = 42;
                        n3 = 230;
                        break;
                    }
                }
                if (n > 0)
                    DrawBtlMenuLRCursor(n, n2, n3, 128);
                break;
            }
            }
        }
        if (!itemMenuMode().weaponFlag)
        {
            MenuTextureReload(atoraNameMes().fontTexture);
            uint64_t lang45Arg = itemHelpWinArgs().lang45Arg;
            Float lang6Arg = itemHelpWinArgs().lang6Arg;
            copyBytes(AddressOf(itemMenuModeDrawFrame, helpArgs[0]), 0x293510 /* "ff6A33KA33KA33KA33KA33KA33KA" */, 16);
            *AddressOf(itemMenuModeDrawFrame, helpArgs[4]).as<uint64_t>() = lang45Arg;
            itemMenuModeDrawFrame->helpArgs[6] = lang6Arg;
            MenuHelpWinDraw(54, 340, itemMenuModeDrawFrame->helpArgs[world().menuLanguage], 1.2f, 128);
            atoraNameMes().fitToText = 0;
            atoraNameMes().x = 74;
            atoraNameMes().y = 344;
            atoraNameMes().alpha = 128;
            ClsMes_Step(AtoraNameMes);
            ClsMes_DrawMesWin(AtoraNameMes);
        }
        MenuTextureReload(world().battleMenuReadBlock);
        if (itemMenuMode().step == 5)
            DebugItemGetDraw();
        uint64_t mode45Pos = itemModePos().mode45Pos;
        Float mode6Pos = asFloat(itemModePos().mode6Pos);
        copyBytes(AddressOf(itemMenuModeDrawFrame, modePos[0]), 0x293530, 16);
        *AddressOf(itemMenuModeDrawFrame, modePos[8]).as<uint64_t>() = mode45Pos;
        *AddressOf(itemMenuModeDrawFrame, modePos[12]).as<uint32_t>() = mode6Pos.bits;
        int boardCursor = int16_t(uint16_t(itemMenuMode().boardCursor));
        itemMenuModeDrawFrame->modePos[0] = (boardCursor << 6) + 62;
        itemMenuModeDrawFrame->modePos[11] = boardCursor * 44 + 126;
        int mode2 = itemMenuMode().mode;
        int modePos = itemMenuModeDrawFrame->modePos[mode2 * 2];
        int modePos2 = itemMenuModeDrawFrame->modePos[mode2 * 2 + 1];
        if (mode2 == 4)
        {
            int boardPage = g_ItemMenuMode->boardPage;
            if (boardPage != 2)
            {
                if (boardPage == 1)
                {
                    int boardCursor2 = g_ItemMenuMode->boardCursor;
                    int n = boardCursor2 % 5;
                    modePos = n * 40 + 328;
                    int boardScroll = g_ItemMenuMode->boardScroll;
                    int n2 = (boardCursor2 - boardScroll * 5) / 5;
                    modePos2 = n2 * 40 + 124;
                }
            }
            else
            {
                modePos = 534;
                modePos2 = 272;
            }
        }
        int w = 42;
        int h = 34;
        int n = modePos + 23;
        int n2 = modePos2 - 2;
        if (mode2 == 1)
        {
            h = 104;
            w = 104;
            n = modePos + 14;
            n2 = modePos2 - 38;
        }
        int n3 = 0;
        if (g_ItemMenuMode->heldItem >= 81)
            n3 = 2;
        else if (mode2 != 4 && mode2 != 5)
        {
            if (!mode2)
            {
                int boardCursor2 = itemMenuMode().boardCursor;
                if (boardCursor2 >= 0 && world().menuItems->slotItems[boardCursor2] >= 132)
                    n3 = 1;
            }
        }
        else
        {
            if (SearchBoardNowPosItemExist(itemMenuMode().itemCategory, itemMenuMode().boardCursor) >= 81)
                n3 = 1;
            if (itemMenuMode().boardPage == 2 && g_ItemMenuMode->heldItem < 81)
                n3 = 0;
        }
        Float offset2 = asFloat(itemCursorOffsets().offset2);
        copyBytes(AddressOf(itemMenuModeDrawFrame, cursorOffsets[0]), 0x293550, 8);
        *AddressOf(itemMenuModeDrawFrame, cursorOffsets[4]).as<uint32_t>() = offset2.bits;
        int x = (n3 << 5) + 64;
        Float x2 = world().sysCur.x;
        world().sysCur.x = x2 + (Float(modePos + itemMenuModeDrawFrame->cursorOffsets[n3 * 2]) - x2) / 4.0f;
        Float y = world().sysCur.y;
        world().sysCur.y = y + (Float(modePos2 + itemMenuModeDrawFrame->cursorOffsets[n3 * 2 + 1]) - y) / 4.0f;
        int flag = 1;
        if (x >= 128)
            flag = 0;
        int heldItem = g_ItemMenuMode->heldItem;
        if (heldItem >= 81 && itemMenuMode().step != 6)
        {
            ItemNaviCursor(heldItem);
            Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(g_ItemMenuMode->heldItem);
            if (commonItemInfo)
            {
                int kind = commonItemInfo->kind;
                if (kind == 2 || !kind)
                    MenuTextureReload(world().menuTexture);
            }
            int x3 = fptosi(world().sysCur.x);
            DrawMenuVibeItem(x3, fptosi(world().sysCur.y), 2, -12, 128);
        }
        int step = itemMenuMode().step;
        switch (step)
        {
        case 1:
        case 2:
        case 3:
        {
            int stepFrames = 0;
            switch (step)
            {
            case 1:
                stepFrames = 128;
                break;
            case 2:
                stepFrames = 128 - (itemMenuMode().stepFrames << 3);
                break;
            case 3:
            {
                int stepFrames2 = itemMenuMode().stepFrames;
                stepFrames = stepFrames2 * 5 + 64;
                break;
            }
            }
            if (stepFrames < 0)
                stepFrames = 0;
            if (stepFrames >= 129)
                stepFrames = 128;
            FrameImageDraw(64, stepFrames);
            return;
        }
        case 4:
        case 5:
            return;
        case 6:
            break;
        default:
        {
            DrawMenuWaku(Float(n), Float(n2), w, h, 0, world().stayTexture, 128);
            int x3 = fptosi(world().sysCur.x);
            DrawMenuObjectVibe(x3, fptosi(world().sysCur.y), flag, x);
            return;
        }
        }
        Pointer<WeaponHave> equipWeapon = itemMenuMode().equipWeapon;
        int numbers = 0;
        int weaponHoleNum = GetWeaponHoleNum(equipWeapon->weaponId);
        for (int i = 0; turn(i < weaponHoleNum); i++)
        {
            if (equipWeapon->attach[i].itemId >= 81)
                numbers++;
        }
        commonMenuMes1().numberZero = 1;
        if (commonMenuMes1().mesId != 188 || commonMenuMes1().numbers[0] != numbers || commonMenuMes1().numbers[1] != weaponHoleNum)
        {
            for (int number = 0; turn(number < 10); number++)
            {
                CommonMenuMes1->textVars[number] = -1;
                CommonMenuMes1->numbers[number] = 0;
            }
            commonMenuMes1().numberSigned = 0;
            commonMenuMes1().mesId = -1;
            commonMenuMes1().numbers[0] = numbers;
            commonMenuMes1().numbers[1] = weaponHoleNum;
            ClsMes_MakeMesWin(CommonMenuMes1, 188);
        }
        int dialogMessage = itemMenuMode().dialogMessage;
        if (dialogMessage != 4 && dialogMessage != 2)
            return;
        commonMenuMes1().fitToText = 1;
        MenuTextureReload(commonMenuMes1().fontTexture);
        commonMenuMes1().anchorMode = 0;
        commonMenuMes1().x = 226;
        commonMenuMes1().y = 146;
        ClsMes_Step(CommonMenuMes1);
        ClsMes_DrawMesWin(CommonMenuMes1);
        setbilinear(0);
        MenuTextureReload(world().battleMenuReadBlock);
        int n4 = 316 - (weaponHoleNum * 18 + 10);
        DrawWepHole(n4, 90, equipWeapon, 1, 128);
        MenuTextureReload(world().menuTexture);
        DrawWepAttach(n4 + 14, 96, equipWeapon, 1, 128);
        MenuTextureReload(world().battleMenuReadBlock);
        DrawDngYesNoDialog(276, 230, 128);
        int dialogChoice = itemMenuMode().dialogChoice;
        int n5 = dialogChoice * 28 + 224;
        DrawMenuWaku(268.0f, Float(n5 - 2), 96, 24, 0, world().stayTexture, 128);
        DrawMenuObjectVibe(242, n5, 0, 64);
    }

    // void ActiveItemDraw(int, int, int): the active items' row drawn.
    DC_FUNCTION(0x2068c0, "ActiveItemDraw__Fiii", void, ActiveItemDraw, (int a0, int a1, int alpha))
    {
        Frame<0x100> frame;
        Pointer<ScreenRect> screenRect(frame + 0xb0);
        World &w = world();
        copyBytes(screenRect, 0x293570, 16);
        MenuTextureReload(w.menuTexture);
        int x = a0 + 14;
        DrawMenu2DSprite(w.statusTexture, Rect(x, a1 + 1, 224, 79), Rect(0, 0, 224, 80), alpha);
        Pointer<ItemPack> menuItems = w.menuItems;
        for (int slotCount = 0; turn(slotCount < 3); slotCount++)
        {
            int slotItem = menuItems->slotItems[slotCount];
            int n = slotItem < 132;
            if (!n)
            {
                if (!n)
                    x = a0 + 34 + (slotCount << 6);
                int y = a1 + 31;
                DrawMenu2DSprite(w.statusTexture, Rect(x, y, 44, 44), Rect(296, 0, 44, 44), alpha);
                DrawIconParts(slotItem, x + 6, y + 6, 0, 640, alpha, 0);
                int slotCounts = menuItems->slotCounts[slotCount];
                if (slotCounts >= 2)
                    DrawMenuNumber(slotCounts, x + 38, y + 30, w.perBrdTexture, screenRect, 0, alpha);
            }
        }
        if (w.menuMode)
            return;
        DngActiveItemTextureCopy();
    }

    // void ItemMenuCharaStatusDraw(int, int, int, int): the character's status drawn in the item menu.
    DC_FUNCTION(0x206b40, "ItemMenuCharaStatusDraw__Fiiii", void, ItemMenuCharaStatusDraw, (int x, int a1, int chara2, int alpha))
    {
        Frame<0x470> frame;
        Pointer<ItemMenuCharaStatusFrame> itemMenuCharaStatusFrame(frame + 0x0);
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<ScreenRect> screenRect(frame + 0x120);
        Pointer<IntRect> intRect(frame + 0x130);
        Pointer<SpriteRgba> spriteRgba(frame + 0x140);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x144);
        Pointer<SpriteRgba> spriteRgba3(frame + 0x148);
        Pointer<SpriteRgba> spriteRgba4(frame + 0x14c);
        Pointer<WeaponHave> weaponHave2(frame + 0x150);
        Pointer<IntRect> intRect2(frame + 0x280);
        Pointer<IntRect> intRect3(frame + 0x290);
        Pointer<SpriteRgba> spriteRgba5(frame + 0x460);
        Pointer<SpriteRgba> spriteRgba6(frame + 0x464);
        if (world().statusTexture)
        {
            MenuTextureReload(world().menuTexture);
            DrawMenu2DSprite(world().statusTexture, Rect(x, a1 + 1, 252, 133), Rect(0, 80, 252, 134), alpha);
            itemMenuCharaStatusFrame->charaOffset = chara2 << 2;
            int defense = Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + world().menuUserStatus.address)->defense[0];
            copyBytes(screenRect, 0x293580, 16);
            DrawMenuNumber(defense, x + 100, a1 + 36, world().statusTexture, screenRect, 1, alpha);
            if (world().menuWeaponModelRead == 2 && chara2 < world().menuUserStatus->partySize)
            {
                MenuTextureReload(world().menuWeaponModel);
                MGSetWindowRect2(Rect(x + 130, 93, 118, 63));
                MenuPolygonDraw(alpha, 0x206ab0);
                MGSetWindowRect();
                spriteRgba6->blue = 128;
                spriteRgba6->green = 128;
                spriteRgba6->red = 128;
                spriteRgba5->blue = 128;
                spriteRgba5->green = 128;
                spriteRgba5->red = 128;
                spriteRgba5->alpha = 0;
                spriteRgba6->alpha = alpha;
                MenuTextureReload(world().menuTexture);
                *intRect3 = {126, 190, 126, 24};
                *intRect2 = {x + 126, a1 + 111, 126, 23};
                int vif1Packet = GetVif1Packet();
                itemMenuCharaStatusFrame.as<StackArgs>()->arg9 = 1;
                set2DSprite7(vif1Packet, world().statusTexture, intRect2, intRect3, spriteRgba5, spriteRgba5, spriteRgba6, spriteRgba6, *value);
            }
            MenuTextureReload(world().battleMenuReadBlock);
            CharaStatusMsgDraw(x + 110, a1 + 20, chara2, 0, alpha);
            Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
            itemMenuCharaStatusFrame->hp = menuUserStatus->hp[chara2];
            int hpMax = menuUserStatus->hpMax[chara2];
            if (hpMax <= 0)
                hpMax = 1;
            int weaponSlots = menuUserStatus->weaponSlots[chara2];
            Pointer<WeaponHave> weaponHave;
            if (weaponSlots < 0)
                weaponHave = AddressOf(g_ItemMenuMode, haveWepNo).as<WeaponHave>();
            else
                weaponHave = AddressOf(menuUserStatus, charaWeapons[chara2].weapons[weaponSlots]);
            Float whp = 0.0f;
            Float nowMax = 0.0f;
            if (weaponHave)
            {
                whp = weaponHave->whp;
                nowMax = Float(weaponHave->maxWhp);
            }
            if (nowMax < 0.0f)
                nowMax = 1.0f;
            MenuTextureReload(world().menuTexture);
            int n = hpMax * 17;
            itemMenuCharaStatusFrame->hpBarLen = n * 9 / 200;
            itemMenuCharaStatusFrame->whpBarLen = fptosi(153.0f * nowMax / 99.0f);
            *intRect = {340, 0, 4, 16};
            int y = a1 + 65;
            DrawMenu2DSprite(world().statusTexture, Rect(x + 34, y, itemMenuCharaStatusFrame->hpBarLen, 16), intRect, alpha);
            DrawMenu2DSprite(world().statusTexture, Rect(x + 26 + itemMenuCharaStatusFrame->hpBarLen, y, 10, 16), Rect(340, 0, 10, 16), alpha);
            int y2 = a1 + 81;
            DrawMenu2DSprite(world().statusTexture, Rect(x + 34, y2, itemMenuCharaStatusFrame->whpBarLen, 16), intRect, alpha);
            DrawMenu2DSprite(world().statusTexture, Rect(x + 26 + itemMenuCharaStatusFrame->whpBarLen, y2, 10, 16), Rect(344, 0, 10, 16), alpha);
            itemMenuCharaStatusFrame->waterCells = fptosi(Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + world().menuUserStatus.address)->waterMax[0] / 10.0f);
            int x2 = x + 30;
            int n2 = a1 + 98;
            for (int i = 0; turn(i < int(itemMenuCharaStatusFrame->waterCells - 1)); i++)
            {
                DrawMenu2DSprite(world().statusTexture, Rect(x2, n2 + 2, 18, 21), Rect(340, 16, 18, 20), alpha);
                x2 += 18;
            }
            DrawMenu2DSprite(world().statusTexture, Rect(x2, n2 + 2, 24, 21), Rect(358, 16, 24, 20), alpha);
            int x3 = x + 31;
            int n3 = a1 + 71;
            Float f = Float(hpMax);
            Float w = Float(itemMenuCharaStatusFrame->hpBarLen * itemMenuCharaStatusFrame->hp) / f;
            int i = 0;
            Float f2 = 0.3f * f;
            if (Float(itemMenuCharaStatusFrame->hp) < f2)
                i = 1;
            if (Float(itemMenuCharaStatusFrame->hp) < 0.15f * Float(hpMax))
                i++;
            Pointer<SpriteRgba> gradationColorInfo = GetGradationColorInfo2(i + 22);
            memcpy(spriteRgba, gradationColorInfo, 16);
            spriteRgba4->alpha = alpha;
            spriteRgba3->alpha = alpha;
            spriteRgba2->alpha = alpha;
            spriteRgba->alpha = alpha;
            DrawMenuColorGradation(Rect(x3, n3 - 1, fptosi(w), 6), gradationColorInfo, gradationColorInfo + 1, gradationColorInfo + 2, gradationColorInfo + 3);
            copyBytes(AddressOf(itemMenuCharaStatusFrame, nowMax[0]), 0x2a2098, 8);
            itemMenuCharaStatusFrame->nowMax[0] = itemMenuCharaStatusFrame->hp;
            itemMenuCharaStatusFrame->nowMax[1] = hpMax;
            DrawStatusNumberNowAndMax(AddressOf(itemMenuCharaStatusFrame, nowMax[0]), x + 60 + itemMenuCharaStatusFrame->hpBarLen, a1 + 71, 1, alpha);
            int motionNo = menuCharaFrame().motionNo;
            int motionNo2;
            if (w < f2)
                motionNo2 = 1;
            else
                motionNo2 = 0;
            if (motionNo2 != motionNo)
            {
                menuCharaFrame().motionNo = motionNo2;
                menuCharaFrame().motionFlags = 0;
                menuCharaFrame().motionOverride = -1.0f;
            }
            Float w2 = Float(itemMenuCharaStatusFrame->whpBarLen) * whp / nowMax;
            memcpy(spriteRgba, GetGradationColorInfo2(25), 16);
            spriteRgba4->alpha = alpha;
            spriteRgba3->alpha = alpha;
            spriteRgba2->alpha = alpha;
            spriteRgba->alpha = alpha;
            DrawMenuColorGradation(Rect(x + 31, a1 + 86, fptosi(w2), 6), spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
            int whpBarLen = x + 60 + itemMenuCharaStatusFrame->whpBarLen;
            itemMenuCharaStatusFrame->nowMax[0] = GetDispVolumeForFloat(whp);
            itemMenuCharaStatusFrame->nowMax[1] = fptosi(nowMax);
            DrawStatusNumberNowAndMax(AddressOf(itemMenuCharaStatusFrame, nowMax[0]), whpBarLen, a1 + 87, 1, alpha);
            int x4 = x + 32;
            int y3 = a1 + 96;
            int n4 = fptosi(Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + world().menuUserStatus.address)->water[0]) / 10;
            for (int i2 = 0; turn(i2 < n4); i2++)
            {
                DrawMenu2DSprite(world().statusTexture, Rect(x4, y3, 16, 20), Rect(296, 44, 16, 20), alpha);
                x4 += 18;
            }
            int n5 = fptosi(Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + world().menuUserStatus.address)->water[0]) % 10;
            if (n5)
            {
                DrawMenu2DSprite(world().statusTexture, Rect(x4, y3, 16, 20), Rect(((3 - fptosi(Float(n5) / 2.5f)) << 4) + 296, 44, 16, 20), alpha);
            }
            int n6 = a1 - 20;
            itemMenuCharaStatusFrame->partySize = world().menuUserStatus->partySize;
            int i2 = 0;
            itemMenuCharaStatusFrame->member = 0;
            int flag = 0;
            while (turn(itemMenuCharaStatusFrame->partySize >= itemMenuCharaStatusFrame->member))
            {
                if (i2 == chara2)
                {
                    if (flag)
                    {
                        int x5 = x + 16 + chara2 * 12;
                        DrawMenu2DSprite(world().statusTexture, Rect(x5, n6 - 1, 32, 27), Rect(0, 216, 32, 28), alpha);
                        DrawMenu2DSprite(world().statusTexture, Rect(x5 + 32, n6 - 1, 94, 27), Rect(32, 216, 74, 28), alpha);
                        DrawMenu2DSprite(world().statusTexture, Rect(x5 + 126, n6 - 1, 32, 27), Rect(106, 216, 32, 28), alpha);
                    }
                    else
                    {
                        flag = 1;
                        i2 = itemMenuCharaStatusFrame->partySize - 1;
                    }
                }
                else
                {
                    int n7 = flag * 15;
                    int x5 = i2 * 12 + (x + 16 + n7 * 7);
                    n6 = a1 - 20;
                    itemMenuCharaStatusFrame->texV = 216;
                    if (!flag)
                    {
                        itemMenuCharaStatusFrame->texU = 166;
                        i2++;
                    }
                    else
                    {
                        itemMenuCharaStatusFrame->texU = 138;
                        i2--;
                        if (GetMenuLangFlag() > 0)
                            x5 += 20;
                    }
                    int texV = itemMenuCharaStatusFrame->texV;
                    DrawMenu2DSprite(world().statusTexture, Rect(x5, n6 + 2, 28, 19), Rect(itemMenuCharaStatusFrame->texU, texV, 28, 20), alpha);
                }
                itemMenuCharaStatusFrame->member++;
            }
            int weaponId = weaponHave->weaponId;
            int x5 = x + 22;
            int y4 = a1 + 16;
            RetCTex(weaponId, AddressOf(itemMenuCharaStatusFrame, texU), AddressOf(itemMenuCharaStatusFrame, texV));
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29d518 /* "wepicon" */, -1);
            if (texture && weaponId >= 257)
            {
                MenuTextureReload(world().menuTexture);
                WeaponAllValueSet(weaponHave, weaponHave2, 0);
                int texV = itemMenuCharaStatusFrame->texV;
                DrawMenu2DSprite(texture, Rect(x5, y4, 32, 32), Rect(itemMenuCharaStatusFrame->texU, texV, 32, 32), alpha);
                DrawMenuNumber(weaponHave2->attack, x5 + 32, y4 + 20, world().statusTexture, screenRect, 1, alpha);
            }
            MenuTextureReload(commonMenuMes3().fontTexture);
            int mesId = chara2 + 194;
            if (commonMenuMes3().mesId != mesId)
                ClsMes_MakeMesWin(CommonMenuMes3, mesId);
            int msgLengthCharaName = GetMsgLengthCharaName(chara2);
            commonMenuMes3().alpha = alpha;
            commonMenuMes3().fitToText = 0;
            int n7 = int16_t(*Pointer<uint16_t>(0x2a20a4));
            int nameShift = *Pointer<uint8_t>(0x2a20a6);
            *Pointer<uint32_t>(frame + 0x450) = *Pointer<uint32_t>(0x2a20a0);
            *AddressOf(itemMenuCharaStatusFrame, nameShift[4]).as<uint16_t>() = n7;
            itemMenuCharaStatusFrame->nameShift[6] = nameShift;
            int n8 = int16_t(*Pointer<uint16_t>(0x2a20ac));
            int nameOffset = *Pointer<uint8_t>(0x2a20ae);
            *Pointer<uint32_t>(frame + 0x458) = *Pointer<uint32_t>(0x2a20a8);
            *AddressOf(itemMenuCharaStatusFrame, nameOffset[4]).as<uint16_t>() = n8;
            itemMenuCharaStatusFrame->nameOffset[6] = nameOffset;
            int menuLanguage = world().menuLanguage;
            DrawMenuClsMes(CommonMenuMes3, Pointer<ItemMenuCharaStatusFrame>(menuLanguage + value.address)->nameOffset[0] + (x + 90 + chara2 * 12 - msgLengthCharaName * Pointer<ItemMenuCharaStatusFrame>(menuLanguage + value.address)->nameShift[0]), a1 - 18);
        }
    }

    // void DrawEscapeItem(int, int, int): the escape items drawn.
    DC_FUNCTION(0x209cc0, "DrawEscapeItem__Fiii", void, DrawEscapeItem, (int x, int y, int alpha))
    {
        Frame<0xe0> frame;
        Pointer<DrawEscapeItemFrame> drawEscapeItemFrame(frame + 0x0);
        Pointer<uint16_t> values(frame + 0xc8);
        Pointer<int> u(frame + 0xd8);
        Pointer<int> value(frame + 0xdc);
        World &w = world();
        uint64_t lang45Arg = escapeHelpWinArgs().lang45Arg;
        Float lang6Arg = escapeHelpWinArgs().lang6Arg;
        copyBytes(AddressOf(drawEscapeItemFrame, helpScales[0]), 0x293790, 16);
        *AddressOf(drawEscapeItemFrame, helpScales[4]).as<uint64_t>() = lang45Arg;
        drawEscapeItemFrame->helpScales[6] = lang6Arg;
        MenuHelpWinDraw(x, y, drawEscapeItemFrame->helpScales[w.menuLanguage], 1.0f, alpha);
        int y2 = y + 16;
        MenuTextureReload(w.battleMenuReadBlock);
        if (!w.perBrdTexture)
            w.perBrdTexture = CTextureManager_GetTexture2(TexManager, 0x29d530 /* "perbrd" */, -1);
        CommonMoneyBoardDraw(x, y - 30, w.menuUserStatus->money, alpha);
        int nowItemNum = GetNowItemNum(175, w.menuItems);
        Pointer<CTexture> retCTex = RetCTex(175, u, value);
        int y3 = *value;
        DrawMenu2DSprite(retCTex, Rect(x + 20, y2, 32, 32), Rect(*u, y3, 32, 32), alpha);
        DrawMenu2DSprite(w.btStatus2Texture, Rect(x + 134, y2 + 8, 16, 16), Rect(96, 88, 16, 16), alpha);
        int numberKeta = GetNumberKeta(nowItemNum);
        DrawMenuNumber(nowItemNum, x + 162 + numberKeta * 6, y2 + 8, w.stayTexture, AddressOf(g_NumberSprite, gap000[16]), 2, alpha);
        Float lang45Mes = asFloat(escapeHelpMes().lang45Mes);
        int lang6Mes = escapeHelpMes().lang6Mes;
        copyBytes(values, 0x2937b0, 8);
        *Pointer<uint32_t>(values.address + 8) = lang45Mes.bits;
        values[6] = lang6Mes;
        int mesId = int16_t(values[w.menuLanguage]);
        if (commonMenuMes1().mesId != mesId)
        {
            commonMenuMes1().textVars[0] = 275;
            ClsMes_MakeMesWin(CommonMenuMes1, mesId);
        }
        if (w.menuLanguage > 0)
        {
            y2 += 16;
            commonMenuMes1().lines[0].x = x + 56;
            commonMenuMes1().lines[0].y = y2 - 20;
            commonMenuMes1().lines[1].x = x + 60;
            commonMenuMes1().lines[1].y = y2;
        }
        MenuTextureReload(commonMenuMes1().fontTexture);
        commonMenuMes1().alpha = alpha;
        commonMenuMes1().fitToText = 0;
        DrawMenuClsMes(CommonMenuMes1, x + 56, y2 - 16);
    }

    // void ExistItemMenu(): the item menu left: its models and textures freed.
    DC_FUNCTION(0x202c90, "ExistItemMenu__Fv", void, ExistItemMenu, ())
    {
        Frame<0x30> frame;
        Pointer<int> values(frame + 0x20);
        World &w = world();
        Float endMark = asFloat(existItemList().endMark);
        copyBytes(values, 0x2934b8, 8);
        values[2] = endMark.bits;
        values[0] = w.menuWeaponModel;
        values[1] = w.menuTexture;
        MenuTextureDelete(values);
        CTextureManager_CleanUpTextureList(TexManager);
        BtlMenuTexBlockEnter();
        int weaponSlot = 0;
        for (;;)
        {
            if (weaponSlot >= 6)
            {
                ForBackMenu();
                return;
            }
            loopTurned();
            int weaponSlots = w.menuUserStatus->weaponSlots[weaponSlot];
            if (weaponSlots < 0 || weaponSlots >= 10)
                EquipDefaultWeapon(weaponSlot);
            weaponSlot++;
        }
    }

    // int ItemTrushKey(int *, int *, int): the trash dialog's keys.
    DC_FUNCTION(0x201e30, "ItemTrushKey__FPiPii", int, ItemTrushKey, (Pointer<int> a0, Pointer<int> a1, int boardCursor))
    {
        World &w = world();
        int itemCategory = itemMenuMode().itemCategory;
        int whatIsKindofItem = WhatIsKindofItem(w.menuHaveData->itemId);
        int itemId = w.menuHaveData->itemId;
        if (itemCategory == 2)
        {
            if (whatIsKindofItem != 2 && whatIsKindofItem != -1)
                return 0;
            Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
            int itemId2 = menuUserStatus->attachStock[boardCursor + 40].itemId;
            MenuDataSwap5(AddressOf(menuUserStatus, attachStock[boardCursor + 40]), AddressOf(g_ItemMenuMode, gap066[246]));
            w.menuHaveData->itemId = itemId2;
            menuUserStatus->attachStock[boardCursor + 40].itemId = itemId;
            return 1;
        }
        if (itemCategory != 1)
        {
            if (itemCategory)
                return 0;
            if (whatIsKindofItem && whatIsKindofItem != -1)
                return 0;
            Pointer<ItemPack> menuItems = w.menuItems;
            MenuDataSwap2(AddressOf(menuItems, items[menuItems->size + boardCursor]), AddressOf(g_ItemMenuMode, heldItem));
            Pointer<ItemPack> menuItems2 = w.menuItems;
            MenuDataSwap2(AddressOf(g_ItemMenuMode, gap062[0]), AddressOf(menuItems2, counts[menuItems2->size + boardCursor]));
            return 1;
        }
        if (whatIsKindofItem != 1 && whatIsKindofItem != -1)
            return 0;
        int owner = -1;
        int whoIsWeaponEquip = WhoIsWeaponEquip(int16_t(itemId));
        Pointer<WeaponHave> weaponHave;
        if (whoIsWeaponEquip < 0)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                weaponHave = AddressOf(w.menuUserStatus, charaWeapons[i].weapons[10]);
                if (weaponHave)
                {
                    int weaponId = weaponHave->weaponId;
                    if (weaponId >= 257)
                    {
                        Pointer<WeaponData> weaponData = GetWeaponData(weaponId);
                        owner = weaponData->owner;
                        break;
                    }
                }
            }
        }
        else
        {
            weaponHave = AddressOf(w.menuUserStatus, charaWeapons[whoIsWeaponEquip].weapons[10]);
            if (weaponHave)
                owner = whoIsWeaponEquip;
        }
        int flag = 0;
        for (int i = 0; turn(i < 6); i++)
        {
            int defaultWeaponNo = GetDefaultWeaponNo(i);
            int haveWepNo = itemMenuMode().haveWepNo;
            if (haveWepNo == defaultWeaponNo || haveWepNo == defaultWeaponNo + 1)
                flag = 1;
        }
        int flag2 = 1;
        if (itemMenuMode().word17C >= 0)
            flag2 = 0;
        if (flag)
            flag2 = 0;
        if (whoIsWeaponEquip >= 0 && owner != whoIsWeaponEquip && owner >= 0)
            flag2 = 0;
        if (!flag2)
            return 0;
        int weaponId = weaponHave->weaponId;
        MenuDataSwap4(weaponHave, AddressOf(g_ItemMenuMode, haveWepNo));
        w.menuHaveData->itemId = weaponId;
        weaponHave->weaponId = itemId;
        return 1;
    }

    // int CheckItemThrow(int *, int *): whether the item can be thrown.
    DC_FUNCTION(0x20f4d0, "CheckItemThrow__FPiPi", int, CheckItemThrow, (Pointer<int> out, Pointer<int> out2))
    {
        World &w = world();
        int i = 0;
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int items = menuUserStatus->items[menuUserStatus->packSize + i2];
            if (items >= 132)
            {
                i++;
                if (out)
                    out[i2] = items;
                if (out2)
                    out2[i2] = 0;
            }
        }
        for (int charaWeapon = 0; turn(charaWeapon < 6); charaWeapon++)
        {
            Pointer<CDngStatusData> menuUserStatus2 = w.menuUserStatus;
            int weaponId = menuUserStatus2->charaWeapons[charaWeapon].weapons[10].weaponId;
            if (weaponId >= 257)
            {
                i++;
                if (out)
                    out[3] = weaponId;
                if (out2)
                    out2[3] = menuUserStatus2->charaWeapons[charaWeapon].weapons[10].level;
                break;
            }
        }
        Pointer<CDngStatusData> menuUserStatus2 = w.menuUserStatus;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int itemId = menuUserStatus2->attachStock[i2 + 40].itemId;
            if (itemId >= 81)
            {
                i++;
                if (out)
                    out[i2 + 4] = itemId;
                if (out2 && itemId >= 91 && itemId < 95)
                    out2[i2 + 4] = Element(AttachList, values, int(AddressOf(menuUserStatus2, attachStock[i2 + 34].elements[itemId * 2 + 2]).address));
                if (out2 && itemId == 90)
                    out2[i2 + 4] = menuUserStatus2->attachStock[i2 + 40].weaponId;
            }
        }
        if (i > 0)
            return 1;
        return 0;
    }

    // int DngActItemModelReadStart(R *): the held item's model read started.
    DC_FUNCTION(0x22a210, "DngActItemModelReadStart__FP1", int, DngActItemModelReadStart, (int menuModelBuffer))
    {
        Frame<0xf0> frame;
        Pointer<char> path(frame + 0x60);
        Pointer<char> path2(frame + 0xa0);
        Pointer<FileSize> fileSize(frame + 0xec);
        fileSize->size = 0;
        Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
        if (!int(AddressOf(menuUserStatus, packSize).address))
            return 1;
        int dest = MenuCalcBufAlignment(menuModelBuffer);
        int dest2 = MenuCalcBufAlignment(dest + 64016);
        StartReadBG();
        for (int slotItem = 0; turn(slotItem < 3); slotItem++)
        {
            if (menuUserStatus->slotItems[slotItem] >= 132)
            {
                printf(0x29f020 /* "mds = %p\n" */, dest);
                printf(0x29f030 /* "img = %p\n" */, dest2);
                BtGetItemNamePath(path, path2, menuUserStatus->slotItems[slotItem]);
                LoadFileBG(path, dest, fileSize);
                dest += ((((fileSize->size >> 6) + 1) << 6) >> 4) << 4;
                LoadFileBG(path2, dest2, fileSize);
                dest2 += ((((fileSize->size >> 6) + 1) << 6) >> 4) << 4;
            }
            if (menuUserStatus->slotItems[slotItem] < 132)
                menuUserStatus->slotItems[slotItem] = -1;
        }
        return 0;
    }

    // int DngActItemModelBuild(int): the held item's model built; 1 when done.
    DC_FUNCTION(0x22a390, "DngActItemModelBuild__Fi", int, DngActItemModelBuild, (int a0))
    {
        Frame<0xb0> frame;
        Pointer<DngActItemModelBuildFrame> dngActItemModelBuildFrame(frame + 0x0);
        if (ReadBGSync())
        {
            if (!a0)
            {
                ReadBG();
                return 0;
            }
            do
            {
            } while (turn(ReadBGSync()));
        }
        Pointer<CDngStatusData> menuUserStatus = world().menuUserStatus;
        Float item2 = asFloat(actItemNoInit().item2);
        copyBytes(AddressOf(dngActItemModelBuildFrame, slotItems[0]), 0x2942c0, 8);
        dngActItemModelBuildFrame->slotItems[2] = item2.bits;
        dngActItemModelBuildFrame->slotItems[0] = menuUserStatus->slotItems[0];
        dngActItemModelBuildFrame->slotItems[1] = menuUserStatus->slotItems[1];
        dngActItemModelBuildFrame->slotItems[2] = menuUserStatus->slotItems[2];
        int i = 0;
        int data = 0;
        int data2 = 0;
        int size = 0;
        for (int slotItem = 0; turn(slotItem < 3); slotItem++)
        {
            int slotItems = dngActItemModelBuildFrame->slotItems[slotItem];
            if (slotItems >= 132)
            {
                int menuCharaSlot = i << 1;
                Pointer<ReadBGRequest> readBGFile = GetReadBGFile(menuCharaSlot);
                Pointer<ReadBGRequest> readBGFile2 = GetReadBGFile(menuCharaSlot + 1);
                i++;
                if (readBGFile)
                    data = readBGFile->data;
                if (readBGFile2)
                {
                    data2 = readBGFile2->data;
                    size = readBGFile2->size;
                }
                if (readBGFile && readBGFile2)
                {
                    int slotModels = g_activeItem->slotModels[slotItem + 1];
                    if (slotModels != -1)
                    {
                        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels);
                        g_activeItem->slotModels[slotItem + 1] = -1;
                    }
                    int slotModels2 = g_activeItem->slotModels[slotItem + 1];
                    if (slotModels2 != -1)
                        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels2);
                    g_activeItem->slotModels[slotItem + 1] = CMainItemModel_SetCashModel(activeItem().modelMan, slotItems, data, data2, size);
                    g_activeItem->slotFlags[slotItem + 1] = 0;
                    g_activeItem->itemIds[slotItem + 1] = slotItems;
                }
            }
        }
        return 1;
    }

    // void DrawDontSetItemMark(int, int, int, int, int): the can't-set mark drawn.
    DC_FUNCTION(0x22d4c0, "DrawDontSetItemMark__Fiiiii", void, DrawDontSetItemMark, (int x, int y, int top, int bottom, int scale))
    {
        Frame<0x60> frame;
        Pointer<IntRect> intRect(frame + 0x40);
        Pointer<MenuClipY> menuClipY(frame + 0x54);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x58);
        Pointer<MenuClipV> menuClipV(frame + 0x5c);
        if (y < top - 31)
            return;
        if (bottom - 1 < y)
            return;
        menuClipY->y = y;
        menuClipHeight->height = 32;
        menuClipV->v = 192;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect = {316, v, 32, height};
        int y2 = menuClipY->y;
        DrawMenu2DSprite(world().perBrdTexture, Rect(x, y2, 32, height), intRect, scale);
    }

    // int DngActiveItemTextureCopy(): the active items' textures copied to the menu.
    DC_FUNCTION(0x22a5a0, "DngActiveItemTextureCopy__Fv", void, DngActiveItemTextureCopy, ())
    {
        Frame<0x40> frame;
        Pointer<char> name(frame + 0x30);
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        if (!int(AddressOf(dunStatus, packSize).address))
            return;
        int terminator = itemIconName().terminator;
        copyBytes(name, 0x2942d0 /* "itemicon" */, 8);
        name[8] = terminator;
        for (int slotItem = 0; turn(slotItem < 3); slotItem++)
        {
            int slotItems = dunStatus->slotItems[slotItem];
            if (slotItems >= 132)
            {
                Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(slotItems);
                if (commonItemInfo)
                {
                    int icon = commonItemInfo->icon;
                    if (icon >= 0 && icon < 257)
                    {
                        int i = icon & 7;
                        if (icon < 0 && i)
                            i -= 8;
                        setItemToReserved(name, i << 5, (icon >> 3) << 5, 0x29f040 /* "itempack" */, (slotItem << 5) + 32, 0);
                    }
                }
            }
        }
    }

    // int DngActiveWeaponTextureCopy(): the weapons' textures copied to the menu.
    DC_FUNCTION(0x22a6b0, "DngActiveWeaponTextureCopy__Fv", void, DngActiveWeaponTextureCopy, ())
    {
        Frame<0x40> frame;
        Pointer<DngActiveWeaponTextureCopyFrame> dngActiveWeaponTextureCopyFrame(frame + 0x0);
        Pointer<char> name(frame + 0x20);
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        int chara2 = dunStatus->chara;
        dngActiveWeaponTextureCopyFrame.as<StackArgs>()->arg13 = *Pointer<uint64_t>(0x2a2190 /* "wepicon" */);
        int weaponSlots = dunStatus->weaponSlots[chara2];
        int defaultWeaponNo = GetDefaultWeaponNo(chara2);
        Float slot2Pos = asFloat(weaponTexPos().slot2Pos);
        copyBytes(AddressOf(dngActiveWeaponTextureCopyFrame, slotPos[0]), 0x2942e0, 8);
        *AddressOf(dngActiveWeaponTextureCopyFrame, slotPos[4]).as<uint32_t>() = slot2Pos.bits;
        int items = int16_t(*Pointer<uint16_t>(0x2a219c));
        *Pointer<uint32_t>(frame + 0x38) = *Pointer<uint32_t>(0x2a2198);
        dngActiveWeaponTextureCopyFrame->items[2] = items;
        dngActiveWeaponTextureCopyFrame->items[0] = uint16_t(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
        dngActiveWeaponTextureCopyFrame->items[1] = defaultWeaponNo + 1;
        dngActiveWeaponTextureCopyFrame->items[2] = defaultWeaponNo;
        for (int item = 0; turn(item < 3); item++)
        {
            Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(dngActiveWeaponTextureCopyFrame->items[item]);
            if (commonItemInfo)
            {
                int icon = commonItemInfo->icon;
                int i = icon & 7;
                if (icon < 0 && i)
                    i -= 8;
                setItemToReserved(name, i << 5, (icon >> 3) << 5, 0x29f040 /* "itempack" */, dngActiveWeaponTextureCopyFrame->slotPos[item * 2], dngActiveWeaponTextureCopyFrame->slotPos[item * 2 + 1]);
            }
        }
    }

    // ItemMenuModeKey(): it calls CGamePad::Down.
    DC_FUNCTION(0x2063e0, "ItemMenuModeKey__Fv", void, ItemMenuModeKey, ())
    {
        Frame<0x20> frame;
        Pointer<ItemMenuModeKeyFrame> itemMenuModeKeyFrame(frame + 0x0);
        if (itemMenuMode().mode == 5)
        {
            int boardCursor = int16_t(TrushMoveMax[int(itemMenuMode().itemCategory)]);
            if (itemMenuMode().boardCursor >= boardCursor)
                itemMenuMode().boardCursor = boardCursor - 1;
        }
        if (CGamePad_Down(GamePad, 4096))
        {
            int mode = itemMenuMode().mode;
            if (mode != 5)
            {
                if (mode != 3 && mode != 2)
                {
                    itemMenuMode().boardCursor = 1;
                    itemMenuMode().mode = 0;
                }
                else
                {
                    itemMenuMode().boardCursor = 0;
                    itemMenuMode().mode = 0;
                }
            }
            else
            {
                int boardCursor = itemMenuMode().boardCursor;
                if (boardCursor > 0)
                    itemMenuMode().boardCursor = boardCursor - 1;
                if (itemMenuMode().boardCursor < 0)
                    itemMenuMode().boardCursor = 0;
            }
        }
        if (CGamePad_Down(GamePad, 16384))
        {
            int mode = itemMenuMode().mode;
            if (!mode)
            {
                if (!itemMenuMode().boardCursor)
                    itemMenuMode().mode = 2;
                else
                    itemMenuMode().mode = 1;
            }
            else if (mode == 5)
            {
                itemMenuMode().boardCursor++;
                int categoryCounts = g_ItemMenuMode->categoryCounts[int(itemMenuMode().itemCategory)];
                if (itemMenuMode().boardCursor >= categoryCounts)
                    itemMenuMode().boardCursor = categoryCounts - 1;
                if (itemMenuMode().boardCursor < 0)
                    itemMenuMode().boardCursor = 0;
            }
            else
                itemMenuMode().mode = 1;
        }
        if (CGamePad_Down(GamePad, 32768))
        {
            switch (itemMenuMode().mode)
            {
            case 0:
            {
                int boardCursor = itemMenuMode().boardCursor;
                if (boardCursor > 0)
                    itemMenuMode().boardCursor = boardCursor - 1;
                break;
            }
            case 1:
                itemMenuMode().mode = 3;
                break;
            case 3:
                itemMenuMode().mode = 2;
                break;
            case 5:
                itemMenuMode().mode = 1;
                itemMenuMode().boardCursor = 0;
                break;
            }
        }
        if (!CGamePad_Down(GamePad, 8192))
            return;
        int mode = itemMenuMode().mode;
        switch (mode)
        {
        case 0:
        {
            int boardCursor = itemMenuMode().boardCursor;
            if (boardCursor < 2)
                itemMenuMode().boardCursor = boardCursor + 1;
            else
            {
                itemMenuMode().mode = 4;
                itemMenuMode().boardPage = 1;
                int boardScroll = itemMenuMode().boardScroll;
                itemMenuMode().boardCursor = boardScroll * 5;
            }
            break;
        }
        case 1:
        {
            itemMenuMode().mode = 4;
            itemMenuMode().boardPage = 1;
            int boardScroll = itemMenuMode().boardScroll;
            itemMenuMode().boardCursor = boardScroll * 5 + 5;
            break;
        }
        case 2:
            itemMenuMode().mode = 3;
            break;
        case 3:
            itemMenuMode().mode = 1;
            break;
        case 5:
        {
            itemMenuMode().mode = 4;
            itemMenuMode().boardPage = 1;
            int n = itemMenuMode().boardScroll + itemMenuMode().boardCursor;
            itemMenuMode().boardCursor = n * 5;
            break;
        }
        }
        if (mode == 5)
            return;
        if (itemMenuMode().mode != 4)
            return;
        copyBytes(AddressOf(itemMenuModeKeyFrame, boardCursors[0]), 0x293560, 16);
        if (!(itemMenuMode().categoryBits & (1 << ((itemMenuMode().itemCategory + 1) & 31))))
            return;
        if (!itemMenuMode().weaponFlag)
            return;
        itemMenuMode().boardCursor = itemMenuModeKeyFrame->boardCursors[mode];
        int boardCursor = g_ItemMenuMode->categoryCounts[int(itemMenuMode().itemCategory)] - 1;
        if (boardCursor < itemMenuMode().boardCursor)
            itemMenuMode().boardCursor = boardCursor;
        itemMenuMode().mode = 5;
    }

    // MenuCharaPolyDraw(): it calls SetNowCharaMotionNo, SetItemMenuColor, CCharacter::Step, CCharacter::ClothStep,
    // CCharacter::Draw, SetItemMenuOldAmbient.
    DC_FUNCTION(0x206ab0, "MenuCharaPolyDraw__Fv", void, MenuCharaPolyDraw, ())
    {
        SetNowCharaMotionNo(itemMenuMode().chara);
        SetItemMenuColor(itemMenuMode().chara);
        CCharacter_Step(MenuCharaFrame);
        if (!itemMenuMode().chara)
            CCharacter_ClothStep(MenuCharaFrame, 0);
        CCharacter_Draw(MenuCharaFrame);
        SetItemMenuOldAmbient();
    }

    // DrawIconParts(int, int, int, int, int, int, int): it calls GetCommonItemInfo, RetCTex, MenuTextureClip,
    // GetVif1Packet, set2DSprite, DrawMenu2DSprite, DrawAttachNumberOrWeapon.
    DC_FUNCTION(0x22d5a0, "DrawIconParts__Fiiiiiii", void, DrawIconParts, (int item, int x, int y, int top, int bottom, int alpha, int item2))
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<MenuClipY> menuClipY(frame + 0xc0);
        Pointer<int> u(frame + 0xc4);
        Pointer<MenuClipV> menuClipV(frame + 0xc8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xcc);
        if (y < top - 31)
            return;
        if (bottom - 1 < y)
            return;
        menuClipY->y = y;
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        if (!commonItemInfo)
            return;
        if (commonItemInfo->icon < 0)
            return;
        Pointer<CTexture> retCTex = RetCTex(int16_t(item), u, menuClipV);
        if (!retCTex)
            return;
        menuClipHeight->height = 32;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect = {*u, v, 32, height};
        int y2 = menuClipY->y + 1;
        set2DSprite6(GetVif1Packet(), retCTex, Rect(x + 2, y2, 32, height), intRect, 0, 0, 0, ((alpha * 80) >> 7) & 255);
        int height2 = menuClipHeight->height;
        int y3 = menuClipY->y;
        DrawMenu2DSprite(retCTex, Rect(x, y3, 32, height2), intRect, alpha);
        DrawAttachNumberOrWeapon(x, y, top, bottom, item, item2, alpha, 0);
    }

    // DrawMenuColorGradation(CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls GetVif1Packet,
    // set2DSpriteC4.
    DC_FUNCTION(0x22d3d0, "DrawMenuColorGradation__FR8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, DrawMenuColorGradation, (Pointer<IntRect> intRect, Pointer<SpriteRgba> spriteRgba, Pointer<SpriteRgba> spriteRgba2, Pointer<SpriteRgba> spriteRgba3, Pointer<SpriteRgba> spriteRgba4))
    {
        set2DSpriteC4(GetVif1Packet(), intRect, spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
    }

    // DrawMenuSideGradation(CRect<i> &, spRGBA *, spRGBA *): it calls GetVif1Packet, set2DSpriteC4.
    DC_FUNCTION(0x22d450, "DrawMenuSideGradation__FR8CRect<i>P6spRGBAP6spRGBA", void, DrawMenuSideGradation, (Pointer<IntRect> intRect, Pointer<SpriteRgba> spriteRgba, Pointer<SpriteRgba> spriteRgba2))
    {
        set2DSpriteC4(GetVif1Packet(), intRect, spriteRgba, spriteRgba2, spriteRgba, spriteRgba2);
    }
}
