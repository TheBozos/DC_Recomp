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
        World &w = world();
        InitPersonalBoardMode(w.menuUserStatus, AddressOf(g_ItemMenuMode, gap020[0]), 0, 0);
        itemMenuMode().mode = 4;
        itemMenuMode().chara = chara2;
        Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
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
            int mode2 = itemMenuMode().mode;
            if (mode2 < 0 || mode2 >= 5)
                itemMenuMode().mode = 4;
            personalRetMax = PersonalRetMax(menuCursor->itemCategory);
            itemMenuMode().boardCursor = menuCursor->cursor[0];
            itemMenuMode().boardScroll = itemMenuMode().boardCursor / 5 - 3;
            if (itemMenuMode().boardScroll < 0)
                itemMenuMode().boardScroll = 0;
        }
        memset(frame + 0x40, 0, 28);
        for (int i = 0; turn(i < 3); i++)
            g_ItemMenuMode->categoryCounts[i] = 0;
        itemMenuMode().categoryBits = 0;
        itemMenuMode().weaponFlag = 0;
        if (CheckItemThrow(frame + 0x40, 0))
        {
            for (int i = 0; turn(i < 3); i++)
            {
                if (initItemModeFrame->throwList[i] >= 132)
                    g_ItemMenuMode->categoryCounts[0]++;
            }
            int n = *Pointer<uint32_t>(frame + 0x4c);
            if (n >= 257)
                g_ItemMenuMode->categoryCounts[1]++;
            for (int i = 0; turn(i < 3); i++)
            {
                if (initItemModeFrame->throwList[i + 4] < 81)
                    break;
                g_ItemMenuMode->categoryCounts[2]++;
            }
            for (int i = 0; turn(i < 3); i++)
            {
                if (g_ItemMenuMode->categoryCounts[i] > 0)
                    itemMenuMode().categoryBits |= 1 << ((i + 1) & 31);
            }
            for (int i = 2; turn(i >= 0); i--)
            {
                if (itemMenuMode().categoryBits & (1 << ((i + 1) & 31)))
                    itemMenuMode().itemCategory = i;
            }
            if (itemMenuMode().itemCategory == 1)
            {
                int whoIsWeaponEquip = WhoIsWeaponEquip(n);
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
        StartBGReadItemMenuWepIcon(menuModelBuffer, frame + 0x5c);
        w.itemMenuBuffer = MenuCalcBufAlignment(menuModelBuffer + (((int(*Pointer<uint32_t>(frame + 0x5c)) >> 4) + 1) << 4));
        w.menuHaveData = AddressOf(g_ItemMenuMode, gap044[12]).as<HaveItem>();
        StartLoadCharaMDS(w.itemMenuBuffer, chara2, 1);
        w.menuWeaponModelRead = 0;
        memset(IconAutoGet.address, -1, 48);
        ClsMes_Preset(CommonMenuMes3, 4);
        commonMenuMes3().mesId = -1;
        commonMenuMes3().maxRows = 1;
        commonMenuMes3().cellW = 12;
        commonMenuMes1().mesId = -1;
        atoraNameMes().numberSigned = 0;
        ClsMes_Preset(AtoraNameMes, 1);
        atoraNameMes().mesId = -1;
        atoraNameMes().maxRows = 3;
        for (int i = 0; turn(i < 10); i++)
        {
            AtoraNameMes->textVars[i] = 0;
            AtoraNameMes->numbers[i] = 0;
            if (i >= 0 && i < 10)
            {
                AtoraNameMes->lines[i].x = -1;
                AtoraNameMes->lines[i].y = -1;
            }
        }
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        int chara3 = itemMenuMode().chara;
        int menuUserStatus = w.menuUserStatus.address;
        int n = menuUserStatus + chara3 * 2728 + 17676 + Pointer<CDngStatusData>(chara3 + menuUserStatus)->weaponSlots[0] * 248;
        if (!n)
        {
            SetNowEquipWeaponDataForMsg(0, 0);
            return;
        }
        SetNowEquipWeaponDataForMsg(int16_t(*Pointer<uint16_t>(n)), int16_t(*Pointer<uint16_t>(n + 2)));
    }

    // void ChangeMenuChara(): outside the menu's modes 4..13 (0x1DABBE2), L1 / R1 (CGamePad::Down 5 / 10) turn the
    // character back / on, wrapping by the party's size (the status + 5). A new one past the party marks the model read
    // (menuWeaponModelRead = 1); else the read in flight broken, the character's model read into the menu's buffer and
    // the weapon's data for the messages.
    DC_FUNCTION(0x202d50, "ChangeMenuChara__Fv", void, ChangeMenuChara, ())
    {
        World &w = world();
        int mode2 = menuWepLevelUp().mode;
        if (mode2 >= 4 && mode2 < 14)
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
        int menuUserStatus = w.menuUserStatus.address;
        int n = menuUserStatus + chara4 * 2728 + 17676 + Pointer<CDngStatusData>(chara4 + menuUserStatus)->weaponSlots[0] * 248;
        if (!n)
        {
            SetNowEquipWeaponDataForMsg(0, 0);
            return;
        }
        SetNowEquipWeaponDataForMsg(int16_t(*Pointer<uint16_t>(n)), int16_t(*Pointer<uint16_t>(n + 2)));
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
    DC_FUNCTION(0x20c3e0, "ItemUseFunc__FP11CUserStatusiiiP11WEAPON_HAVE", int, ItemUseFunc, (Pointer<CDngStatusData> status, int item, int chara2, int mode2, Pointer<WeaponHave> weapon))
    {
        Frame<0x270> frame;
        World &w = world();
        static constexpr int kCuresAilment[] = {4, 16, 32, 64};
        static constexpr int kCuresFlag[] = {0x4000, 0x8000, 0x10000, 0x20000};
        *Pointer<uint32_t>(frame + 0x15c) = chara2;
        *Pointer<uint32_t>(frame + 0x158) = mode2;
        int n = 0;
        w.menuItemUseVolume = 0;
        *Pointer<uint32_t>(frame + 0xe0) = chara2 << 1;
        Pointer<CDngStatusData> dngStatusData(*Pointer<uint32_t>(frame + 0xe0) + status.address);
        *Pointer<uint32_t>(frame + 0x140) = int(AddressOf(dngStatusData, hp[0]).address);
        int hp = dngStatusData->hp[0];
        *Pointer<uint32_t>(frame + 0x130) = int(AddressOf(dngStatusData, hpMax[0]).address);
        *Pointer<uint32_t>(frame + 0xb0) = dngStatusData->hpMax[0];
        *Pointer<uint32_t>(frame + 0xf0) = chara2 << 2;
        Pointer<CDngStatusData> dngStatusData2(*Pointer<uint32_t>(frame + 0xf0) + status.address);
        *Pointer<uint32_t>(frame + 0x100) = int(AddressOf(dngStatusData2, water[0]).address);
        *Pointer<uint32_t>(frame + 0xcc) = fptosi(dngStatusData2->water[0]);
        Pointer<CDngStatusData> dngStatusData3(*Pointer<uint32_t>(frame + 0xf0) + status.address);
        *Pointer<uint32_t>(frame + 0x110) = int(AddressOf(dngStatusData3, waterMax[0]).address);
        Float waterMax = dngStatusData3->waterMax[0];
        int statusErrors = dngStatusData3->statusErrors[0];
        printf(int(0x29dd60 /* "trueNo = %d\n" */), item);
        int i = 0;
        Pointer<UseItemData> itemData(GetItemData(item));
        if (!itemData)
            return 0;
        if (itemData->kind & 4 && *Pointer<uint32_t>(frame + 0x158) == 1)
        {
            if (item != 170)
            {
                if (itemData->effects & 64 && hp > 0 && hp < int(*Pointer<uint32_t>(frame + 0xb0)))
                {
                    i = 1;
                    CUserStatus_SetNextLife(status, *Pointer<uint32_t>(frame + 0x15c), int16_t(hp + itemData->amounts[0]), 5.0f);
                    n = 1;
                }
                if (itemData->effects & 128 && 2.0f + Float(int(*Pointer<uint32_t>(frame + 0xcc))) < waterMax)
                {
                    int amounts = itemData->amounts[i];
                    i++;
                    Float waterMax2 = Element(CDngStatusData, waterMax, *Pointer<uint32_t>(frame + 0x110));
                    Float f2 = Element(CDngStatusData, water, *Pointer<uint32_t>(frame + 0x100)) + Float(amounts);
                    if (waterMax2 < f2)
                        f2 = waterMax2;
                    Element(CDngStatusData, water, *Pointer<uint32_t>(frame + 0x100)) = f2;
                    n = 1;
                }
            }
            else if (hp > 0 && hp < int(*Pointer<uint32_t>(frame + 0xb0)))
            {
                i = 1;
                CUserStatus_SetNextLife(status, *Pointer<uint32_t>(frame + 0x15c), int16_t(hp + 200), 5.0f);
                CUserStatus_AddDrink(status, *Pointer<uint32_t>(frame + 0x15c), -20, 1.0f);
                n = 1;
            }
        }
        if (itemData->kind & 32 && itemData->effects & 32 && item >= 136 && item < 142)
        {
            if (*Pointer<uint32_t>(frame + 0x15c) != item - 136)
                n = 0;
            else
            {
                Pointer<CDngStatusData> dngStatusData4(*Pointer<uint32_t>(frame + 0xf0) + status.address);
                *Pointer<uint32_t>(frame + 0x120) = int(AddressOf(dngStatusData4, defense[0]).address);
                int defense = dngStatusData4->defense[0];
                *Pointer<uint32_t>(frame + 0xd0) = itemData->amounts[1];
                if (int(*Pointer<uint32_t>(frame + 0xd0)) <= 0)
                {
                    printf(int(0x29dd70 /* "value=0\n" */));
                    *Pointer<uint32_t>(frame + 0xd0) = 1;
                }
                int rand2 = rand();
                int n2 = itemData->amounts[0] + rand2 % int(*Pointer<uint32_t>(frame + 0xd0));
                w.menuItemUseVolume = n2;
                int n3 = defense + n2;
                if (n3 >= 99)
                    n3 = 99;
                Element(CDngStatusData, defense, *Pointer<uint32_t>(frame + 0x120)) = n3;
                n = 1;
            }
        }
        if (itemData->kind & 1)
        {
            if (*Pointer<uint32_t>(frame + 0x158) == 1)
            {
                if (itemData->effects & 32)
                {
                    if (item != 182)
                    {
                        if (item != 180)
                        {
                            if (item == 179)
                            {
                                // The fish count raised (up to 100), its new slots cleared (-1 below 132).
                                int packSize = status->packSize;
                                if (packSize < 96)
                                {
                                    status->packSize += int8_t(uint16_t(itemData->amounts[i]));
                                    w.menuItemUseVolume = status->packSize;
                                    if (status->packSize >= 101)
                                        status->packSize = 100;
                                    while (turn(packSize < status->packSize))
                                    {
                                        if (status->items[packSize] < 132)
                                            status->items[packSize] = -1;
                                        packSize++;
                                    }
                                    n = 1;
                                }
                            }
                        }
                        else
                        {
                            // The life cap raised by the item's value, up to the character's (0x293978's halves).
                            Float f2 = asFloat(*Pointer<uint32_t>(0x293980));
                            *Pointer<uint64_t>(frame + 0x260) = *Pointer<uint64_t>(0x293978);
                            *Pointer<uint32_t>(frame + 0x260 + 8) = f2.bits;
                            if (!(statusErrors & 2) && hp > 0)
                            {
                                int n2 = int16_t(*Pointer<uint16_t>(*Pointer<uint32_t>(frame + 0xe0) + (frame + 0) + 608));
                                if (int16_t(*Pointer<uint16_t>(frame + 0xb0)) >= n2)
                                    n = 0;
                                else
                                {
                                    int n3 = *Pointer<uint32_t>(frame + 0x130);
                                    Element(CDngStatusData, hpMax, uint32_t(n3)) = *Pointer<uint32_t>(frame + 0xb0) + itemData->amounts[i];
                                    int hpMax = Element(CDngStatusData, hpMax, uint32_t(n3));
                                    if (hpMax >= n2)
                                    {
                                        hpMax = int16_t(n2);
                                        Element(CDngStatusData, hpMax, *Pointer<uint32_t>(frame + 0x130)) = n2;
                                    }
                                    CUserStatus_SetNextLife(status, *Pointer<uint32_t>(frame + 0x15c), hpMax, 0.0f);
                                    n = 1;
                                }
                            }
                            else
                                n = 0;
                        }
                    }
                    else if (waterMax <= 90.0f)
                    {
                        Float f2 = waterMax + Float(itemData->amounts[i]);
                        Element(CDngStatusData, waterMax, *Pointer<uint32_t>(frame + 0x110)) = f2;
                        Element(CDngStatusData, water, *Pointer<uint32_t>(frame + 0x100)) = f2;
                        n = 1;
                    }
                }
                printf(int(0x29dd80 /* "prev status = %d\n" */), statusErrors);
                int n2 = itemData->effects;
                if (!(statusErrors & 2) && hp > 0)
                {
                    int n3;
                    for (int i2 = 0; i2 < 4; i2++)
                    {
                        if (i2 >= 2)
                        {
                            n2 = itemData->effects;
                            n3 = n2 & kCuresFlag[i2];
                        }
                        else if (i2 == 1)
                            n3 = itemData->effects & kCuresFlag[i2];
                        else
                            n3 = n2 & kCuresFlag[i2];
                        if (n3 && statusErrors & kCuresAilment[i2])
                        {
                            dngStatusData3->statusErrors[0] = dngStatusData3->statusErrors[0] ^ kCuresAilment[i2];
                            n = 1;
                        }
                    }
                    if (item == 154 && statusErrors & 116)
                    {
                        int n4 = dngStatusData3->statusErrors[0] & 8;
                        dngStatusData3->statusErrors[0] = 0;
                        if (n4)
                            dngStatusData3->statusErrors[0] |= 8;
                        n = 1;
                    }
                    if (!w.menuMode && itemData->effects & 4096)
                    {
                        int n4 = dngStatusData3->statusErrors[0];
                        if (!(n4 & 4))
                        {
                            dngStatusData3->statusErrors[0] = n4 | 8;
                            Pointer<CDngStatusData>(*Pointer<uint32_t>(frame + 0xe0) + status.address)->statusTimers[0] = 1800;
                            n = 1;
                        }
                    }
                }
                else if (item == 176)
                {
                    dngStatusData3->statusErrors[0] = 0;
                    Element(CDngStatusData, hp, *Pointer<uint32_t>(frame + 0x140)) = int(*Pointer<uint32_t>(frame + 0xb0)) >> 1;
                    n = 1;
                }
            }
            int n2 = *Pointer<uint32_t>(frame + 0x158);
            if (n2 == 4 || n2 == 2)
            {
                if (!weapon)
                    return n;
                int defaultWeaponNo = GetDefaultWeaponNo(*Pointer<uint32_t>(frame + 0x15c));
                if (item == 177)
                {
                    Float f2 = Float(weapon->maxWhp);
                    if (weapon->whp < f2)
                    {
                        weapon->whp = f2;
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
                        WeaponLevelUpValueCalc(weapon, frame + 0x160, 1, 0);
                        memcpy(weapon.address, frame + 0x160, 248);
                        weapon->level++;
                        memset(int(AddressOf(weapon, attach[0]).address), 0, 192);
                        n = 1;
                    }
                }
            }
        }
        // The ailments the item gives (outside the menu, on a living, unmarked character).
        if (!w.menuMode && !(statusErrors & 2) && hp > 0 && itemData->kind & 2 && *Pointer<uint32_t>(frame + 0x158) == 1)
        {
            int n2 = dngStatusData3->statusErrors[0];
            if (itemData->effects & 256)
            {
                if (statusErrors & 4)
                    dngStatusData3->statusErrors[0] = n2 ^ 4;
                else
                {
                    dngStatusData3->statusErrors[0] = n2 | 4;
                    dngStatusData3->statusErrors[0] &= -89;
                    Pointer<CDngStatusData>(*Pointer<uint32_t>(frame + 0xe0) + status.address)->statusTimers[0] = 300;
                }
                ComMenuSePlay(107);
            }
            if (itemData->effects & 512)
            {
                int n3 = dngStatusData3->statusErrors[0];
                if (!(n3 & 12))
                {
                    dngStatusData3->statusErrors[0] = n3 | 16;
                    dngStatusData3->statusErrors[0] &= -65;
                    ComMenuSePlay(107);
                }
            }
            if (itemData->effects & 1024)
            {
                dngStatusData3->statusErrors[0] |= 32;
                ComMenuSePlay(107);
            }
            if (itemData->effects & 2048)
            {
                int n3 = dngStatusData3->statusErrors[0];
                if (!(n3 & 28))
                {
                    dngStatusData3->statusErrors[0] = n3 | 64;
                    ComMenuSePlay(107);
                }
            }
            if (n2 != dngStatusData3->statusErrors[0])
                n = 1;
        }
        return n;
    }

    // void StartBGReadItemMenuWepIcon(R *, int): the weapon icons' file read in the background (itemMenuWepIconRead
    // cleared).
    DC_FUNCTION(0x2024b0, "StartBGReadItemMenuWepIcon__FP1Ri", void, StartBGReadItemMenuWepIcon, (int a0, int a1))
    {
        StartReadBG();
        *Pointer<uint32_t>(a1) = LoadFileBGMenuData(0x29da70 /* "wepchara.img" */, a0);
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
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int i = 0x293490;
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
        int menuTexture = w.menuTexture;
        textureFileEntry->slot = menuTexture;
        textureFileEntry2->name = readBGFile->data;
        textureFileEntry2->slot = menuTexture;
        w.statusTexture = CTextureManager_GetTexture2(TexManager, 0x29da80 /* "status" */, -1);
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
        World &w = world();
        Float f2 = 0;
        Pointer<FloatSaves>(itemMenuMainKeyFrame.address)->f21 = f2;
        Float f3 = 0;
        Pointer<FloatSaves>(itemMenuMainKeyFrame.address)->f20 = f3;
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
        int itemThrow = CheckItemThrow(frame + 0x120, frame + 0x170);
        int n = 0;
        for (int i = 0; turn(i < 3); i++)
        {
            itemMenuMainKeyFrame->modeMaxNum = 0;
            GetNowModeMaxNum(i, frame + 0x210);
            if (itemMenuMainKeyFrame->modeMaxNum)
                n = 1;
        }
        if (!CMenuIconAutoGet_IsMoveIcon(IconAutoGet) && !itemThrow && !n && w.menuHaveData->itemId < 81)
        {
            itemMenuMode().weaponFlag = 0;
            w.menuUserStatus->stockFull = 0;
            DeleteMenuTrushMark();
        }
        int step2 = itemMenuMode().step;
        if (uint32_t(step2) < 7)
        {
            jumpTable();
            switch (step2)
            {
            case 0:
            {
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
                        ChangeMenuChara();
                        break;
                    case 4:
                    {
                        int personalBoardKey = PersonalBoardKey();
                        int n2 = itemMenuMode().boardCursor / 5 - itemMenuMode().boardScroll;
                        if (!personalBoardKey)
                            goto L1;
                        if (n2 < 2)
                        {
                            itemMenuMode().mode = 0;
                            itemMenuMode().boardCursor = 2;
                        }
                        else
                            itemMenuMode().mode = 1;
                        int itemCategory = itemMenuMode().itemCategory;
                        int categoryCounts = g_ItemMenuMode->categoryCounts[itemCategory];
                        if (!(itemMenuMode().categoryBits & (1 << ((itemCategory + 1) & 31))) || !itemMenuMode().weaponFlag)
                            goto L1;
                        itemMenuMode().mode = 5;
                        itemMenuMode().boardCursor = n2;
                        int n3 = categoryCounts - 1;
                        if (n3 < itemMenuMode().boardCursor)
                            itemMenuMode().boardCursor = n3;
                        if (itemMenuMode().boardCursor > 0)
                            goto L1;
                        itemMenuMode().boardCursor = 0;
                        goto L1;
                    }
                    }
                    ItemMenuModeKey();
                }
            L1:
                if (w.menuWeaponModelRead >= 2 && menuWepLevelUp().mode == -1)
                {
                    if (CGamePad_Down(GamePad, 64))
                    {
                        int boardCursor = itemMenuMode().boardCursor;
                        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(w.menuHaveData->itemId));
                        int mode3 = itemMenuMode().mode;
                        if (uint32_t(mode3) < 6)
                        {
                            jumpTable();
                            switch (mode3)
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
                                        Pointer<ItemPack> itemPack(w.menuItems.address + (boardCursor << 1));
                                        Pointer<UseItemData> itemData(nullptr);
                                        int slotItems = itemPack->slotItems[0];
                                        if (slotItems >= 132)
                                            itemData = Pointer<UseItemData>(GetItemData(slotItems));
                                        int word10 = 0;
                                        Pointer<UseItemData> itemData2(nullptr);
                                        int itemId2 = w.menuHaveData->itemId;
                                        if (itemId2 >= 132)
                                        {
                                            itemData2 = Pointer<UseItemData>(GetItemData(itemId2));
                                            word10 = itemData2->word10;
                                        }
                                        int n2 = 0;
                                        int n3 = 0;
                                        int n4 = 0;
                                        if (word10)
                                        {
                                            if (word10 == 1)
                                            {
                                                if (!itemData)
                                                    n3 = 1;
                                                else
                                                {
                                                    int word102 = itemData->word10;
                                                    if (word102)
                                                    {
                                                        if (word102 == 1)
                                                            n3 = 1;
                                                    }
                                                    else
                                                    {
                                                        n3 = 1;
                                                        if (itemPack->slotCounts[0] >= 2)
                                                            n3 = 0;
                                                    }
                                                }
                                            }
                                        }
                                        else if (!itemData)
                                            n3 = 1;
                                        else
                                        {
                                            n3 = 1;
                                            if (!itemData->word10)
                                            {
                                                if (itemPack->slotItems[0] == w.menuHaveData->itemId)
                                                {
                                                    if (itemPack->slotCounts[0] < 9)
                                                        n2 = 1;
                                                    else
                                                        n3 = 0;
                                                }
                                                else if (!itemData2)
                                                    n4 = 1;
                                                else if (itemPack->slotCounts[0] >= 2)
                                                    n3 = 0;
                                            }
                                        }
                                        if (!n3)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            if (n2)
                                            {
                                                int slotCounts = itemPack->slotCounts[0];
                                                if (!slotCounts)
                                                    itemPack->slotCounts[0] = 1;
                                                else
                                                    itemPack->slotCounts[0] = slotCounts + 1;
                                                InitHaveData(w.menuHaveData);
                                            }
                                            else if (n4)
                                            {
                                                w.menuHaveData->itemId = uint16_t(itemPack->slotItems[0]);
                                                w.menuHaveData->source = 0;
                                                w.menuHaveData->fromSlot = boardCursor;
                                                itemPack->slotCounts[0]--;
                                                if (itemPack->slotCounts[0] <= 0)
                                                {
                                                    itemPack->slotItems[0] = -1;
                                                    itemPack->slotCounts[0] = 0;
                                                }
                                            }
                                            else if (n3)
                                            {
                                                MenuDataSwap2(AddressOf(itemPack, slotItems[0]), AddressOf(w.menuHaveData, itemId));
                                                int n5 = int(AddressOf(w.menuUserStatus, activeItemUses[boardCursor]).address);
                                                int activeItemUses = Element(CDngStatusData, activeItemUses, uint32_t(n5));
                                                Element(CDngStatusData, activeItemUses, uint32_t(n5)) = w.menuHaveData->count;
                                                w.menuHaveData->count = activeItemUses;
                                                if (itemPack->slotItems[0] >= 132)
                                                    itemPack->slotCounts[0] = 1;
                                                else
                                                    itemPack->slotCounts[0] = 0;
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
                                    *Pointer<Quad>(frame + 0x1c0) = *Pointer<Quad>(0x2934d0);
                                    int useSounds;
                                    if (itemUseFunc < 4)
                                        useSounds = itemMenuMainKeyFrame->useSounds[itemUseFunc];
                                    else
                                        useSounds = 2;
                                    if (useSounds == 2)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        Pointer<UseItemData> itemData(GetItemData(w.menuHaveData->itemId));
                                        int n2 = -1;
                                        if (useSounds > 0)
                                        {
                                            int effects = itemData->effects;
                                            if (effects & 128 && itemData->kind & 4)
                                            {
                                                n2 = 5;
                                                f3 = -5.0f;
                                                f2 = -3.0f;
                                            }
                                            if (effects & 64 && itemData->kind & 4)
                                            {
                                                n2 = 4;
                                                f3 = -5.5f;
                                                f2 = -6.0f;
                                                ComMenuSePlay(19);
                                            }
                                            if (itemData->effects & 32 && itemData->kind & 32)
                                            {
                                                n2 = 8;
                                                f3 = -5.5f;
                                                f2 = -6.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (itemData->kind & 1)
                                            {
                                                int effects2 = itemData->effects;
                                                if (effects2 & 16384 || effects2 & 32768 || effects2 & 0x10000 || effects2 & 0x20000 || effects2 & 0x3c000)
                                                {
                                                    int itemId = w.menuHaveData->itemId;
                                                    int n3;
                                                    if (itemId != 154)
                                                    {
                                                        if (itemId != 153)
                                                        {
                                                            if (itemId != 152)
                                                            {
                                                                if (itemId != 151)
                                                                    n3 = -1;
                                                                else
                                                                    n3 = 418;
                                                            }
                                                            else
                                                                n3 = 419;
                                                        }
                                                        else
                                                            n3 = 420;
                                                    }
                                                    else
                                                        n3 = 421;
                                                    menuWepLevelUp().useTarget = n3;
                                                    menuWepLevelUp().useVolume = 0;
                                                    n2 = 9;
                                                    f3 = -6.0f;
                                                    f2 = -2.0f;
                                                    ComMenuSePlay(19);
                                                }
                                            }
                                            if (itemData->kind & 1 && itemData->effects & 4096)
                                            {
                                                n2 = 9;
                                                if (!w.menuMode)
                                                    ComMenuSePlay(111);
                                                f3 = -6.0f;
                                                f2 = -2.0f;
                                            }
                                            if (w.menuHaveData->itemId == 179)
                                            {
                                                n2 = 13;
                                                f3 = 19.03f;
                                                f2 = 9.1f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (w.menuHaveData->itemId == 180)
                                            {
                                                n2 = 12;
                                                f3 = -5.5f;
                                                f2 = -6.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (w.menuHaveData->itemId == 182)
                                            {
                                                n2 = 11;
                                                f3 = -5.5f;
                                                f2 = -6.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (w.menuHaveData->itemId == 176)
                                            {
                                                n2 = 10;
                                                f3 = -5.5f;
                                                f2 = -2.0f;
                                                int menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = uint16_t(itemMenuMode().chara);
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (n2 > 0)
                                            {
                                                itemMenuMode().step = 4;
                                                int n3 = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                                                int fptosi2 = fptosi(f3);
                                                int fptosi3 = fptosi(f2);
                                                CWeaponLevelUp_CureEffect(g_MenuWepLevelUp, fptosi2, fptosi3, n3, w.itemMenuTexBlock, n2);
                                            }
                                            InitHaveData(w.menuHaveData);
                                        }
                                    }
                                }
                                break;
                            case 2:
                            {
                                int chara2 = itemMenuMode().chara;
                                int menuUserStatus = w.menuUserStatus.address;
                                int weaponSlots = Pointer<CDngStatusData>(chara2 + menuUserStatus)->weaponSlots[0];
                                itemMenuMode().equipWeapon = Pointer<WeaponHave>(menuUserStatus + chara2 * 2728 + 17676 + weaponSlots * 248);
                                int n2 = 0;
                                Pointer<WeaponHave> equipWeapon = itemMenuMode().equipWeapon;
                                int weaponId = equipWeapon->weaponId;
                                if (weaponId == GetDefaultWeaponNo(itemMenuMode().chara))
                                    n2 = 1;
                                int itemId = w.menuHaveData->itemId;
                                if (itemId == 178 && !n2)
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
                                        ComMenuSePlay(Element(ItemMenuMainKeyFrame, useSounds2, itemUseFunc * 2 + itemMenuMainKeyFrame.address + 530));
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
                                                        w.dunShotEffect = CharaMainEffectCrash.address;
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
                                    int n2 = int16_t(itemId);
                                    if (n2 < 81)
                                        ComMenuSePlay(2);
                                    else if (IsEnableTrushThrow(n2))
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
                                    int n2 = int16_t(itemId);
                                    if (itemMenuMode().itemCategory == 1)
                                    {
                                        int boardCursor2 = itemMenuMode().boardCursor;
                                        int n3 = boardCursor2 % 10;
                                        itemMenuMode().equipWeapon = AddressOf(w.menuUserStatus, charaWeapons[boardCursor2 / 10].weapons[n3]);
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
                                        Float f4 = 4.3f + 3.2f * Float(boardCursor2 % 5);
                                        Float f5 = 6.7f - 3.2f * Float(boardCursor2 / 5 - itemMenuMode().boardScroll);
                                        if (n2 == 177)
                                        {
                                            int n3 = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                                            int fptosi2 = fptosi(f4);
                                            int fptosi3 = fptosi(f5);
                                            CWeaponLevelUp_CureEffect(g_MenuWepLevelUp, fptosi2, fptosi3, n3, w.itemMenuTexBlock, 6);
                                        }
                                        if (itemMenuMode().itemCategory == 1)
                                        {
                                            if (n2 == 177)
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
                                            if (n2 == 178 && weaponId != GetDefaultWeaponNo(itemMenuMode().boardCursor / 10))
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
                                if (ItemTrushKey(frame + 0x120, frame + 0x170, itemMenuMode().boardCursor))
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
                            int n2 = int(AddressOf(menuHaveData, itemId).address);
                            int itemId = menuHaveData->itemId;
                            int source = menuHaveData->source;
                            if (source)
                            {
                                if (source != 4)
                                {
                                    if (source == 5)
                                    {
                                        int n3 = int16_t(itemId);
                                        int whatIsKindofItem = WhatIsKindofItem(n3);
                                        if (whatIsKindofItem != 2)
                                        {
                                            if (whatIsKindofItem != 1)
                                            {
                                                if (!whatIsKindofItem)
                                                {
                                                    Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
                                                    Pointer<ItemPack> menuItems = w.menuItems;
                                                    MenuDataSwap2(AddressOf(menuHaveData2, itemId), AddressOf(menuItems, items[menuItems->size + menuHaveData2->fromSlot]));
                                                    Pointer<HaveItem> menuHaveData3 = w.menuHaveData;
                                                    Pointer<ItemPack> menuItems2 = w.menuItems;
                                                    MenuDataSwap2(AddressOf(menuHaveData3, count), AddressOf(menuItems2, counts[menuItems2->size + menuHaveData3->fromSlot]));
                                                }
                                            }
                                            else
                                            {
                                                int n4 = WhoIsWeaponEquip(n3) * 2728;
                                                int n5 = w.menuUserStatus.address + n4;
                                                int weaponId = Member(CharaWeapons, weapons[10].weaponId, uint32_t(n5 + 20156));
                                                MenuDataSwap4(n5 + 20156, AddressOf(g_ItemMenuMode, haveWepNo));
                                                w.menuHaveData->itemId = weaponId;
                                                Pointer<WeaponHave>(n5 + 20156)->weaponId = itemId;
                                                Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
                                                if (menuHaveData2->itemId < 257)
                                                {
                                                    InitHaveData(menuHaveData2);
                                                    InitHaveWep(AddressOf(g_ItemMenuMode, haveWepNo));
                                                }
                                            }
                                        }
                                        else
                                        {
                                            Pointer<AttachList> attachList = AddressOf(w.menuUserStatus, attachStock[int(w.menuHaveData->fromSlot)]);
                                            int itemId2 = attachList->itemId;
                                            MenuDataSwap5(attachList, AddressOf(g_ItemMenuMode, gap066[246]));
                                            w.menuHaveData->itemId = itemId2;
                                            attachList->itemId = itemId;
                                        }
                                    }
                                }
                                else
                                    PersonalBoardItemCancel();
                            }
                            else
                            {
                                int fromSlot = menuHaveData->fromSlot;
                                Pointer<ItemPack> itemPack(w.menuItems.address + (fromSlot << 1));
                                int n3 = int(AddressOf(itemPack, slotItems[0]).address);
                                int activeItemUses = int16_t(uint16_t(w.menuUserStatus->activeItemUses[fromSlot]));
                                int slotCounts = itemPack->slotCounts[0];
                                if (slotCounts < 2)
                                {
                                    int n4 = int16_t(itemId);
                                    if (Element(ItemPack, slotItems, uint32_t(n3)) != n4 && n4 >= 132)
                                    {
                                        MenuDataSwap2(n3, n2);
                                        int count2 = w.menuHaveData->count;
                                        if (count2 <= 0)
                                            count2 = 0;
                                        w.menuUserStatus->activeItemUses[fromSlot] = count2;
                                        w.menuHaveData->count = activeItemUses;
                                        itemPack->slotCounts[0] = 1;
                                        break;
                                    }
                                }
                                int n4 = int16_t(itemId);
                                if (Element(ItemPack, slotItems, uint32_t(n3)) == n4 && n4 >= 132 && slotCounts < 9)
                                {
                                    Pointer<UseItemData> itemData(GetItemData(n4));
                                    int word10 = itemData->word10;
                                    if (word10)
                                    {
                                        if (word10 == 1)
                                        {
                                            MenuDataSwap2(n3, AddressOf(w.menuHaveData, itemId));
                                            int count2 = w.menuHaveData->count;
                                            if (count2 <= 0)
                                                count2 = 0;
                                            w.menuUserStatus->activeItemUses[fromSlot] = count2;
                                            w.menuHaveData->count = activeItemUses;
                                            itemPack->slotCounts[0] = 1;
                                        }
                                    }
                                    else
                                    {
                                        itemPack->slotCounts[0]++;
                                        InitHaveData(w.menuHaveData);
                                    }
                                    Pointer<HaveItem> menuHaveData2 = w.menuHaveData;
                                    if (menuHaveData2->itemId < 81)
                                        InitHaveData(menuHaveData2);
                                }
                            }
                        }
                    }
                    else if (CGamePad_Down(GamePad, 128))
                    {
                        int mode3 = itemMenuMode().mode;
                        if (mode3 != 1 && mode3 != 3 && mode3 != 4)
                        {
                            if (!mode3)
                            {
                                int boardCursor = itemMenuMode().boardCursor;
                                Pointer<ItemPack> menuItems = w.menuItems;
                                int activeItemUses = int16_t(uint16_t(w.menuUserStatus->activeItemUses[boardCursor]));
                                if (menuItems->slotItems[boardCursor] > 0)
                                {
                                    int i = 0;
                                    for (;;)
                                    {
                                        if (menuItems->slotCounts[boardCursor] <= 0)
                                        {
                                            if (i >= w.menuItems->size)
                                                break;
                                            loopTurned();
                                        }
                                        else
                                            loopTurned();
                                        if (menuItems->items[i] < 0)
                                        {
                                            menuItems->items[i] = uint16_t(menuItems->slotItems[boardCursor]);
                                            menuItems->counts[i] = activeItemUses;
                                            w.menuUserStatus->activeItemUses[boardCursor] = 0;
                                            menuItems->slotCounts[boardCursor]--;
                                            if (menuItems->slotCounts[boardCursor] <= 0)
                                            {
                                                menuItems->slotItems[boardCursor] = -1;
                                                break;
                                            }
                                        }
                                        i++;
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
                        int mode3 = itemMenuMode().mode;
                        if (mode3 != 4)
                        {
                            if (!mode3)
                            {
                                int n2 = itemMenuMainKeyFrame->boardCursor << 1;
                                int slotItems = Pointer<ItemPack>(menuItems.address + n2)->slotItems[0];
                                if (slotItems < 132)
                                    ComMenuSePlay(2);
                                else
                                {
                                    Pointer<UseItemData> itemData(GetItemData(slotItems));
                                    if (itemData->word10 == 2)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        int isSameItem = CMenuIconAutoGet_IsSameItem(IconAutoGet, Pointer<ItemPack>(menuItems.address + n2)->slotItems[0]);
                                        if (isSameItem > 0)
                                            ComMenuSePlay(1);
                                        else if (itemData->word10 == 1)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            int space = CMenuIconAutoGet_GetSpace(IconAutoGet);
                                            int slotCounts = Pointer<ItemPack>(menuItems.address + n2)->slotCounts[0];
                                            int n3 = slotCounts + isSameItem;
                                            if (n3 < 9 && space >= 0)
                                            {
                                                int itemId = w.menuHaveData->itemId;
                                                if (itemId >= 132 && itemId == Pointer<ItemPack>(menuItems.address + n2)->slotItems[0] && n3 == 8)
                                                {
                                                    Pointer<ItemPack>(menuItems.address + n2)->slotCounts[0] = slotCounts + 1;
                                                    w.menuHaveData->itemId = 0;
                                                    ComMenuSePlay(1);
                                                }
                                                else
                                                {
                                                    int n4 = 0;
                                                    int i = 0;
                                                    for (;;)
                                                    {
                                                        Pointer<ItemPack> menuItems2 = w.menuItems;
                                                        if (i >= menuItems2->size)
                                                            break;
                                                        loopTurned();
                                                        int slotItems2 = Pointer<ItemPack>(menuItems.address + n2)->slotItems[0];
                                                        if ((slotItems2 < 132 || slotItems2 == menuItems->items[i]) && (slotItems2 >= 132 || itemId == menuItems->items[i]))
                                                        {
                                                            int n5 = i / 5;
                                                            int fptosi2 = fptosi(itemMenuMode().boardListY + Float(n5 * 40));
                                                            if (fptosi2 >= 120 && fptosi2 < 281)
                                                            {
                                                                int n6 = i % 5;
                                                                int n7 = n6 * 40 + 360;
                                                                int n8 = int16_t(*Pointer<uint16_t>(n2 + menuItems2.address + 220));
                                                                if (slotItems2 < 0)
                                                                    slotItems2 = itemId;
                                                                CMenuIconAutoGet_IconMoveTarSet(IconAutoGet, space, itemMenuMainKeyFrame->boardCursor, slotItems2, n8, Float(n7), Float(fptosi2));
                                                            }
                                                            else
                                                            {
                                                                if (slotItems2 <= 0)
                                                                    Pointer<ItemPack>(menuItems.address + n2)->slotItems[0] = itemId;
                                                                Pointer<ItemPack>(menuItems.address + n2)->slotCounts[0]++;
                                                            }
                                                            menuItems->items[i] = -1;
                                                            n4 = 1;
                                                            break;
                                                        }
                                                        i++;
                                                    }
                                                    if (!n4)
                                                    {
                                                        int itemId2 = w.menuHaveData->itemId;
                                                        if (itemId2 > 0 && itemId2 == Pointer<ItemPack>(menuItems.address + n2)->slotItems[0])
                                                        {
                                                            Pointer<ItemPack>(menuItems.address + n2)->slotCounts[0]++;
                                                            w.menuHaveData->itemId = 0;
                                                            n4 = 1;
                                                        }
                                                    }
                                                    if (n4)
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
                                            Pointer<UseItemData> itemData(GetItemData(boardNowPosItemExist));
                                            itemMenuMainKeyFrame->itemData = itemData;
                                            if (itemData->word10 == 2)
                                                ComMenuSePlay(2);
                                            else
                                            {
                                                itemMenuMainKeyFrame->boardSlotValue = w.menuItems->counts[itemMenuMode().boardCursor];
                                                int n2 = 0;
                                                int n3 = -1;
                                                int i;
                                                for (i = 0; turn(i < 3); i++)
                                                {
                                                    int slotItems = w.menuItems->slotItems[i];
                                                    int moveIconGole = CMenuIconAutoGet_GetMoveIconGole(IconAutoGet, i, slotItems);
                                                    int word10 = itemMenuMainKeyFrame->itemData->word10;
                                                    if ((!word10 && slotItems == boardNowPosItemExist && w.menuItems->slotCounts[i] + moveIconGole < 9) || (word10 == 1 && slotItems < 132))
                                                    {
                                                        n2 = 1;
                                                        break;
                                                    }
                                                    if (slotItems < 132)
                                                    {
                                                        n3 = i;
                                                        break;
                                                    }
                                                }
                                                if (!n2 && n3 < 0)
                                                    ComMenuSePlay(2);
                                                else
                                                {
                                                    int n4 = 0;
                                                    if (!n2)
                                                    {
                                                        if (n3 >= 0)
                                                            n4 = n3;
                                                    }
                                                    else
                                                    {
                                                        n4 = i;
                                                        Pointer<UseItemData> itemData2(GetItemData(boardNowPosItemExist));
                                                        if (itemData2->word10 == 1 && w.menuItems->slotCounts[i] == 1)
                                                        {
                                                            ComMenuSePlay(2);
                                                            break;
                                                        }
                                                    }
                                                    int n5 = boardCursor / 5;
                                                    int fptosi2 = fptosi(itemMenuMode().boardListY + Float(n5 * 40));
                                                    if (fptosi2 >= 120 && fptosi2 < 281)
                                                    {
                                                        int n6 = boardCursor % 5;
                                                        CMenuIconAutoGet_IconMoveTarSet(IconAutoGet, space, n4, boardNowPosItemExist, itemMenuMainKeyFrame->boardSlotValue, Float(n6 * 40 + 374), Float(fptosi2));
                                                    }
                                                    else
                                                    {
                                                        Pointer<ItemPack> itemPack((n4 << 1) + w.menuItems.address);
                                                        itemPack->slotCounts[0]++;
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
                            ComMenuSePlay(*Pointer<uint32_t>(itemUseFunc * 4 + itemMenuMainKeyFrame.address + 500));
                        }
                        int dialogMessage = itemMenuMode().dialogMessage;
                        if (dialogMessage == 2)
                        {
                            f3 = -16.95f;
                            f2 = 1.0f;
                        }
                        if (dialogMessage == 4)
                        {
                            int boardCursor = itemMenuMode().boardCursor;
                            f3 = 4.3f + 3.2f * Float(boardCursor % 5);
                            f2 = 6.7f - 3.2f * Float(boardCursor / 5 - itemMenuMode().boardScroll);
                        }
                        int n2 = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                        int fptosi2 = fptosi(f3);
                        int fptosi3 = fptosi(f2);
                        CWeaponLevelUp_CureEffect(g_MenuWepLevelUp, fptosi2, fptosi3, n2, w.itemMenuTexBlock, 6);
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
        *Pointer<Quad>(frame + 0x1d0) = *Pointer<Quad>(0x2934e0);
        *Pointer<uint64_t>(frame + 0x1d0 + 16) = mode45Mes;
        itemMenuMainKeyFrame->modeMes[6] = mode6Mes.bits;
        int mode2 = itemMenuMode().mode;
        int modeMes = itemMenuMainKeyFrame->modeMes[mode2];
        if (uint32_t(mode2) < 6)
        {
            switch (mode2)
            {
            case 0:
            {
                int n2 = w.menuItems->slotItems[boardCursor];
                if (n2 >= 132)
                    modeMes = n2 + 500;
                break;
            }
            case 1:
                chara2 = itemMenuMode().chara;
                break;
            case 2:
                GetNowEquipWeaponDataForMsg(frame + 0x21c, frame + 0x218);
                break;
            case 3:
                break;
            case 4:
            {
                int keyMode = Pointer<PersonalBoard>(0x1d9ec10)->keyMode;
                if (keyMode == 2)
                {
                    if (w.menuHaveData->itemId < 81)
                        modeMes = 190;
                }
                else if (keyMode == 1)
                {
                    int tab = Pointer<PersonalBoard>(0x1d9ec10)->tab;
                    if (tab == 2)
                    {
                        Pointer<AttachList> attachList(Pointer<PersonalBoard>(0x1d9ec10)->entries.address + (itemMenuMode().boardCursor << 5));
                        int itemId2 = attachList->itemId;
                        if (itemId2 >= 81)
                        {
                            modeMes = itemId2 + 500;
                            itemMenuMainKeyFrame->msgArg2 = GetAttachVolumeForMsg(attachList);
                            if (attachList->itemId == 90)
                                itemMenuMainKeyFrame->msgArg1 = GetWeaponMsgNo2(attachList->weaponId);
                        }
                    }
                    else if (tab != 1)
                    {
                        if (!tab)
                        {
                            int items = w.menuItems->items[boardCursor];
                            if (items >= 132)
                                modeMes = items + 500;
                        }
                    }
                    else
                    {
                        int cursor = Pointer<PersonalBoard>(0x1d9ec10)->cursor;
                        int n2 = cursor % 10;
                        Pointer<WeaponHave> weaponHave = AddressOf(w.menuUserStatus, charaWeapons[cursor / 10].weapons[n2]);
                        int weaponId = weaponHave->weaponId;
                        if (weaponId >= 257)
                        {
                            modeMes = GetWeaponMsgNo2(weaponId) + 500;
                            itemMenuMainKeyFrame->msgArg2 = weaponHave->level;
                        }
                    }
                }
                break;
            }
            default:
            {
                int itemCategory = itemMenuMode().itemCategory;
                if (itemCategory != 2)
                {
                    if (itemCategory != 1)
                    {
                        if (!itemCategory)
                        {
                            Pointer<ItemPack> menuItems = w.menuItems;
                            int items = menuItems->items[menuItems->size + itemMenuMode().boardCursor];
                            if (items >= 132)
                                modeMes = items + 500;
                        }
                    }
                    else
                    {
                        for (int i = 0; turn(i < 6); i++)
                        {
                            int n2 = w.menuUserStatus.address + i * 2728;
                            int weaponId = Member(CharaWeapons, weapons[10].weaponId, uint32_t(n2 + 20156));
                            if (weaponId >= 257)
                            {
                                modeMes = GetWeaponMsgNo2(weaponId) + 500;
                                itemMenuMainKeyFrame->msgArg2 = Member(CharaWeapons, weapons[10].level, uint32_t(n2 + 20158));
                                break;
                            }
                        }
                    }
                }
                else
                {
                    int n2 = int(AddressOf(w.menuUserStatus, attachStock[boardCursor]).address);
                    int itemId2 = Pointer<AttachList>(n2 + 1280)->itemId;
                    if (itemId2 >= 81)
                    {
                        modeMes = itemId2 + 500;
                        if (itemId2 == 90)
                            itemMenuMainKeyFrame->msgArg1 = GetWeaponMsgNo2(Member(AttachList, weaponId, uint32_t(n2 + 1282)));
                        itemMenuMainKeyFrame->msgArg2 = GetAttachVolumeForMsg(n2 + 1280);
                    }
                }
                break;
            }
            }
        }
        if (modeMes < 0)
            modeMes = 0;
        if (itemMenuMode().step != 5)
        {
            int n2 = 0;
            if (commonMenuMes2().mesId != modeMes)
                n2 = 1;
            int textVars = commonMenuMes2().textVars[0];
            int number = commonMenuMes2().number;
            int msgArg1 = itemMenuMainKeyFrame->msgArg1;
            if (msgArg1 <= 0 || textVars == msgArg1 + 100)
            {
                int msgArg2 = itemMenuMainKeyFrame->msgArg2;
                if ((msgArg2 < 0 || number == msgArg2) && (chara2 < 0 || textVars == chara2 + 50))
                    goto L2;
            }
            n2 = 1;
        L2:
            if (n2)
            {
                commonMenuMes2().numberSigned = 1;
                commonMenuMes2().numberZero = 0;
                commonMenuMes2().number = itemMenuMainKeyFrame->msgArg2;
                if (msgArg1 > 0)
                    commonMenuMes2().textVars[0] = msgArg1 + 100;
                if (chara2 >= 0)
                    commonMenuMes2().textVars[0] = chara2 + 50;
                commonMenuMes2().mesId = -1;
                ClsMes_MakeMesWin(CommonMenuMes2, modeMes);
            }
        }
        if (!itemMenuMode().weaponFlag)
        {
            int mode3 = itemMenuMode().mode;
            if (uint32_t(mode3) < 6)
            {
                jumpTable();
                switch (mode3)
                {
                default:
                {
                    Float mode45Mes2 = asFloat(itemModeHelpMes().mode45Mes);
                    *Pointer<uint64_t>(frame + 0x200) = *Pointer<uint64_t>(0x293500);
                    *Pointer<uint32_t>(frame + 0x200 + 8) = mode45Mes2.bits;
                    int helpMes = itemMenuMainKeyFrame->helpMes[mode3];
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
        World &w = world();
        BtlMenuTexBlockEnter();
        w.statusTexture = CTextureManager_GetTexture2(TexManager, 0x29da80 /* "status" */, -1);
        int mode2 = itemMenuMode().mode;
        if (uint32_t(mode2) < 6)
        {
            jumpTable();
            switch (mode2)
            {
            default:
            {
                ActiveItemDraw(58, 74, 128);
                DrawPersonalBoard(340, 120, itemMenuMode().itemCategory, 128, 0);
                CommonTrushDraw(562, 268, 128);
                CommonMoneyBoardDraw(355, 288, w.menuUserStatus->money, 128);
                DrawTrushItem();
                CMenuIconAutoGet_IconAutoMove(IconAutoGet);
                CMenuIconAutoGet_IconAutoMoveDraw(IconAutoGet);
                ItemMenuCharaStatusDraw(58, 180, itemMenuMode().chara, 128);
                MenuTextureReload(w.battleMenuReadBlock);
                int n = -1;
                int n2 = -1;
                int n3 = -1;
                int mode3 = itemMenuMode().mode;
                if (uint32_t(mode3) < 6)
                {
                    jumpTable();
                    switch (mode3)
                    {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        if (w.menuUserStatus->partySize >= 2)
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
            *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x293510 /* "ff6A33KA33KA33KA33KA33KA33KA" */);
            *Pointer<uint64_t>(frame + 0x90 + 16) = lang45Arg;
            itemMenuModeDrawFrame->helpArgs[6] = lang6Arg;
            MenuHelpWinDraw(54, 340, itemMenuModeDrawFrame->helpArgs[w.menuLanguage], 1.2f, 128);
            atoraNameMes().fitToText = 0;
            atoraNameMes().x = 74;
            atoraNameMes().y = 344;
            atoraNameMes().alpha = 128;
            ClsMes_Step(AtoraNameMes);
            ClsMes_DrawMesWin(AtoraNameMes);
        }
        MenuTextureReload(w.battleMenuReadBlock);
        if (itemMenuMode().step == 5)
            DebugItemGetDraw();
        uint64_t mode45Pos = itemModePos().mode45Pos;
        Float mode6Pos = asFloat(itemModePos().mode6Pos);
        *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x293530);
        *Pointer<uint64_t>(frame + 0xb0 + 16) = mode45Pos;
        *Pointer<uint32_t>(frame + 0xb0 + 24) = mode6Pos.bits;
        int boardCursor = int16_t(uint16_t(itemMenuMode().boardCursor));
        itemMenuModeDrawFrame->modePos[0] = (boardCursor << 6) + 62;
        itemMenuModeDrawFrame->modePos[11] = boardCursor * 44 + 126;
        int mode3 = itemMenuMode().mode;
        int modePos = itemMenuModeDrawFrame->modePos[mode3 * 2];
        int modePos2 = itemMenuModeDrawFrame->modePos[mode3 * 2 + 1];
        if (mode3 == 4)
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
        int n = 42;
        int n2 = 34;
        int n3 = modePos + 23;
        int n4 = modePos2 - 2;
        if (mode3 == 1)
        {
            n2 = 104;
            n = 104;
            n3 = modePos + 14;
            n4 = modePos2 - 38;
        }
        int n5 = 0;
        if (g_ItemMenuMode->heldItem >= 81)
            n5 = 2;
        else if (mode3 != 4 && mode3 != 5)
        {
            if (!mode3)
            {
                int boardCursor2 = itemMenuMode().boardCursor;
                if (boardCursor2 >= 0 && w.menuItems->slotItems[boardCursor2] >= 132)
                    n5 = 1;
            }
        }
        else
        {
            if (SearchBoardNowPosItemExist(itemMenuMode().itemCategory, itemMenuMode().boardCursor) >= 81)
                n5 = 1;
            if (itemMenuMode().boardPage == 2 && g_ItemMenuMode->heldItem < 81)
                n5 = 0;
        }
        Float offset2 = asFloat(itemCursorOffsets().offset2);
        *Pointer<uint64_t>(frame + 0xd0) = *Pointer<uint64_t>(0x293550);
        *Pointer<uint32_t>(frame + 0xd0 + 8) = offset2.bits;
        int n6 = (n5 << 5) + 64;
        Float x4 = w.sysCur.x;
        w.sysCur.x = x4 + (Float(modePos + itemMenuModeDrawFrame->cursorOffsets[n5 * 2]) - x4) / 4.0f;
        Float y4 = w.sysCur.y;
        w.sysCur.y = y4 + (Float(modePos2 + itemMenuModeDrawFrame->cursorOffsets[n5 * 2 + 1]) - y4) / 4.0f;
        int n7 = 1;
        if (n6 >= 128)
            n7 = 0;
        int heldItem = g_ItemMenuMode->heldItem;
        if (heldItem >= 81 && itemMenuMode().step != 6)
        {
            ItemNaviCursor(heldItem);
            Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(g_ItemMenuMode->heldItem));
            if (commonItemInfo)
            {
                int kind = commonItemInfo->kind;
                if (kind == 2 || !kind)
                    MenuTextureReload(w.menuTexture);
            }
            int fptosi2 = fptosi(w.sysCur.x);
            DrawMenuVibeItem(fptosi2, fptosi(w.sysCur.y), 2, -12, 128);
        }
        int step2 = itemMenuMode().step;
        if (step2 != 6)
        {
            if (step2 != 3 && step2 != 2 && step2 != 1)
            {
                if (step2 == 5)
                    return;
                if (step2 == 4)
                    return;
                DrawMenuWaku(Float(n3), Float(n4), n, n2, 0, w.stayTexture, 128);
                int fptosi2 = fptosi(w.sysCur.x);
                DrawMenuObjectVibe(fptosi2, fptosi(w.sysCur.y), n7, n6);
                return;
            }
            int n8 = 0;
            if (step2 != 3)
            {
                if (step2 != 2)
                {
                    if (step2 == 1)
                        n8 = 128;
                }
                else
                    n8 = 128 - (itemMenuMode().stepFrames << 3);
            }
            else
            {
                int stepFrames = itemMenuMode().stepFrames;
                n8 = stepFrames * 5 + 64;
            }
            if (n8 < 0)
                n8 = 0;
            if (n8 >= 129)
                n8 = 128;
            FrameImageDraw(64, n8);
            return;
        }
        Pointer<WeaponHave> equipWeapon = itemMenuMode().equipWeapon;
        int i = 0;
        int weaponHoleNum = GetWeaponHoleNum(equipWeapon->weaponId);
        for (int i2 = 0; turn(i2 < weaponHoleNum); i2++)
        {
            if (equipWeapon->attach[i2].itemId >= 81)
                i++;
        }
        commonMenuMes1().numberZero = 1;
        if (commonMenuMes1().mesId != 188 || commonMenuMes1().numbers[0] != i || commonMenuMes1().numbers[1] != weaponHoleNum)
        {
            for (int i2 = 0; turn(i2 < 10); i2++)
            {
                CommonMenuMes1->textVars[i2] = -1;
                CommonMenuMes1->numbers[i2] = 0;
            }
            commonMenuMes1().numberSigned = 0;
            commonMenuMes1().mesId = -1;
            commonMenuMes1().numbers[0] = i;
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
        MenuTextureReload(w.battleMenuReadBlock);
        int n8 = 316 - (weaponHoleNum * 18 + 10);
        DrawWepHole(n8, 90, equipWeapon, 1, 128);
        MenuTextureReload(w.menuTexture);
        DrawWepAttach(n8 + 14, 96, equipWeapon, 1, 128);
        MenuTextureReload(w.battleMenuReadBlock);
        DrawDngYesNoDialog(276, 230, 128);
        int dialogChoice = itemMenuMode().dialogChoice;
        int n9 = dialogChoice * 28 + 224;
        DrawMenuWaku(268.0f, Float(n9 - 2), 96, 24, 0, w.stayTexture, 128);
        DrawMenuObjectVibe(242, n9, 0, 64);
    }

    // void ActiveItemDraw(int, int, int): the active items' row drawn.
    DC_FUNCTION(0x2068c0, "ActiveItemDraw__Fiii", void, ActiveItemDraw, (int a0, int a1, int a2))
    {
        Frame<0x100> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        World &w = world();
        *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x293570);
        MenuTextureReload(w.menuTexture);
        int n = a0 + 14;
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = 224;
        intRect2->h = 80;
        intRect->x = n;
        intRect->y = a1 + 1;
        intRect->w = 224;
        intRect->h = 79;
        DrawMenu2DSprite(w.statusTexture, intRect, intRect2, a2);
        Pointer<ItemPack> menuItems = w.menuItems;
        for (int i = 0; turn(i < 3); i++)
        {
            int n2 = menuItems->slotItems[i];
            int n3 = n2 < 132;
            if (!n3)
            {
                if (!n3)
                    n = a0 + 34 + (i << 6);
                int n4 = a1 + 31;
                intRect4->x = 296;
                intRect4->y = 0;
                intRect4->w = 44;
                intRect4->h = 44;
                intRect3->x = n;
                intRect3->y = n4;
                intRect3->w = 44;
                intRect3->h = 44;
                DrawMenu2DSprite(w.statusTexture, intRect3, intRect4, a2);
                DrawIconParts(n2, n + 6, n4 + 6, 0, 640, a2, 0);
                int slotCounts = menuItems->slotCounts[i];
                if (slotCounts >= 2)
                    DrawMenuNumber(slotCounts, n + 38, n4 + 30, w.perBrdTexture, frame + 0xb0, 0, a2);
            }
        }
        if (w.menuMode)
            return;
        DngActiveItemTextureCopy();
    }

    // void ItemMenuCharaStatusDraw(int, int, int, int): the character's status drawn in the item menu.
    DC_FUNCTION(0x206b40, "ItemMenuCharaStatusDraw__Fiiii", void, ItemMenuCharaStatusDraw, (int a0, int a1, int a2, int a3))
    {
        Frame<0x470> frame;
        Pointer<ItemMenuCharaStatusFrame> itemMenuCharaStatusFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x130);
        Pointer<SpriteRgba> spriteRgba(frame + 0x140);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x144);
        Pointer<SpriteRgba> spriteRgba3(frame + 0x148);
        Pointer<SpriteRgba> spriteRgba4(frame + 0x14c);
        Pointer<WeaponHave> weaponHave(frame + 0x150);
        Pointer<IntRect> intRect2(frame + 0x250);
        Pointer<IntRect> intRect3(frame + 0x260);
        Pointer<IntRect> intRect4(frame + 0x270);
        Pointer<IntRect> intRect5(frame + 0x280);
        Pointer<IntRect> intRect6(frame + 0x290);
        Pointer<IntRect> intRect7(frame + 0x2a0);
        Pointer<IntRect> intRect8(frame + 0x2b0);
        Pointer<IntRect> intRect9(frame + 0x2c0);
        Pointer<IntRect> intRect10(frame + 0x2d0);
        Pointer<IntRect> intRect11(frame + 0x2e0);
        Pointer<IntRect> intRect12(frame + 0x2f0);
        Pointer<IntRect> intRect13(frame + 0x300);
        Pointer<IntRect> intRect14(frame + 0x310);
        Pointer<IntRect> intRect15(frame + 0x320);
        Pointer<IntRect> intRect16(frame + 0x330);
        Pointer<IntRect> intRect17(frame + 0x340);
        Pointer<IntRect> intRect18(frame + 0x350);
        Pointer<IntRect> intRect19(frame + 0x360);
        Pointer<IntRect> intRect20(frame + 0x370);
        Pointer<IntRect> intRect21(frame + 0x380);
        Pointer<IntRect> intRect22(frame + 0x390);
        Pointer<IntRect> intRect23(frame + 0x3a0);
        Pointer<IntRect> intRect24(frame + 0x3b0);
        Pointer<IntRect> intRect25(frame + 0x3c0);
        Pointer<IntRect> intRect26(frame + 0x3d0);
        Pointer<IntRect> intRect27(frame + 0x3e0);
        Pointer<IntRect> intRect28(frame + 0x3f0);
        Pointer<IntRect> intRect29(frame + 0x400);
        Pointer<IntRect> intRect30(frame + 0x410);
        Pointer<IntRect> intRect31(frame + 0x420);
        Pointer<IntRect> intRect32(frame + 0x430);
        Pointer<SpriteRgba> spriteRgba5(frame + 0x460);
        Pointer<SpriteRgba> spriteRgba6(frame + 0x464);
        World &w = world();
        if (w.statusTexture)
        {
            MenuTextureReload(w.menuTexture);
            intRect3->x = 0;
            intRect3->y = 80;
            intRect3->w = 252;
            intRect3->h = 134;
            intRect2->x = a0;
            intRect2->y = a1 + 1;
            intRect2->w = 252;
            intRect2->h = 133;
            DrawMenu2DSprite(w.statusTexture, intRect2, intRect3, a3);
            itemMenuCharaStatusFrame->charaOffset = a2 << 2;
            int defense = Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + w.menuUserStatus.address)->defense[0];
            *Pointer<Quad>(frame + 0x120) = *Pointer<Quad>(0x293580);
            DrawMenuNumber(defense, a0 + 100, a1 + 36, w.statusTexture, frame + 0x120, 1, a3);
            if (w.menuWeaponModelRead == 2 && a2 < w.menuUserStatus->partySize)
            {
                MenuTextureReload(w.menuWeaponModel);
                intRect4->x = a0 + 130;
                intRect4->y = 93;
                intRect4->w = 118;
                intRect4->h = 63;
                MGSetWindowRect2(intRect4);
                MenuPolygonDraw(a3, 0x206ab0);
                MGSetWindowRect();
                spriteRgba6->blue = 128;
                spriteRgba6->green = 128;
                spriteRgba6->red = 128;
                spriteRgba5->blue = 128;
                spriteRgba5->green = 128;
                spriteRgba5->red = 128;
                spriteRgba5->alpha = 0;
                spriteRgba6->alpha = a3;
                MenuTextureReload(w.menuTexture);
                intRect6->x = 126;
                intRect6->y = 190;
                intRect6->w = 126;
                intRect6->h = 24;
                intRect5->x = a0 + 126;
                intRect5->y = a1 + 111;
                intRect5->w = 126;
                intRect5->h = 23;
                int vif1Packet = GetVif1Packet();
                Pointer<StackArgs>(itemMenuCharaStatusFrame.address)->arg9 = 1;
                set2DSprite7(vif1Packet, w.statusTexture, intRect5, intRect6, spriteRgba5, spriteRgba5, spriteRgba6, spriteRgba6, *Pointer<uint64_t>(itemMenuCharaStatusFrame.address));
            }
            MenuTextureReload(w.battleMenuReadBlock);
            CharaStatusMsgDraw(a0 + 110, a1 + 20, a2, 0, a3);
            Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
            itemMenuCharaStatusFrame->hp = menuUserStatus->hp[a2];
            int hpMax = menuUserStatus->hpMax[a2];
            if (hpMax <= 0)
                hpMax = 1;
            int weaponSlots = Pointer<CDngStatusData>(a2 + menuUserStatus.address)->weaponSlots[0];
            Pointer<WeaponHave> weaponHave2;
            if (weaponSlots < 0)
                weaponHave2 = AddressOf(g_ItemMenuMode, haveWepNo).as<WeaponHave>();
            else
                weaponHave2 = AddressOf(menuUserStatus, charaWeapons[a2].weapons[weaponSlots]);
            Float whp = 0.0f;
            Float f2 = 0.0f;
            if (weaponHave2)
            {
                whp = weaponHave2->whp;
                f2 = Float(weaponHave2->maxWhp);
            }
            if (f2 < 0.0f)
                f2 = 1.0f;
            MenuTextureReload(w.menuTexture);
            int n = hpMax * 17;
            itemMenuCharaStatusFrame->hpBarLen = n * 9 / 200;
            itemMenuCharaStatusFrame->whpBarLen = fptosi(153.0f * f2 / 99.0f);
            intRect->x = 340;
            intRect->y = 0;
            intRect->w = 4;
            intRect->h = 16;
            int n2 = a1 + 65;
            intRect7->x = a0 + 34;
            intRect7->y = n2;
            intRect7->w = itemMenuCharaStatusFrame->hpBarLen;
            intRect7->h = 16;
            DrawMenu2DSprite(w.statusTexture, intRect7, intRect, a3);
            intRect9->x = 340;
            intRect9->y = 0;
            intRect9->w = 10;
            intRect9->h = 16;
            intRect8->x = a0 + 26 + itemMenuCharaStatusFrame->hpBarLen;
            intRect8->y = n2;
            intRect8->w = 10;
            intRect8->h = 16;
            DrawMenu2DSprite(w.statusTexture, intRect8, intRect9, a3);
            int n3 = a1 + 81;
            intRect10->x = a0 + 34;
            intRect10->y = n3;
            intRect10->w = itemMenuCharaStatusFrame->whpBarLen;
            intRect10->h = 16;
            DrawMenu2DSprite(w.statusTexture, intRect10, intRect, a3);
            intRect12->x = 344;
            intRect12->y = 0;
            intRect12->w = 10;
            intRect12->h = 16;
            intRect11->x = a0 + 26 + itemMenuCharaStatusFrame->whpBarLen;
            intRect11->y = n3;
            intRect11->w = 10;
            intRect11->h = 16;
            DrawMenu2DSprite(w.statusTexture, intRect11, intRect12, a3);
            itemMenuCharaStatusFrame->waterCells = fptosi(Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + w.menuUserStatus.address)->waterMax[0] / 10.0f);
            int i = a0 + 30;
            int n4 = a1 + 98;
            for (int i2 = 0; turn(i2 < int(itemMenuCharaStatusFrame->waterCells - 1)); i2++)
            {
                intRect14->x = 340;
                intRect14->y = 16;
                intRect14->w = 18;
                intRect14->h = 20;
                intRect13->x = i;
                intRect13->y = n4 + 2;
                intRect13->w = 18;
                intRect13->h = 21;
                DrawMenu2DSprite(w.statusTexture, intRect13, intRect14, a3);
                i += 18;
            }
            intRect16->x = 358;
            intRect16->y = 16;
            intRect16->w = 24;
            intRect16->h = 20;
            intRect15->x = i;
            intRect15->y = n4 + 2;
            intRect15->w = 24;
            intRect15->h = 21;
            DrawMenu2DSprite(w.statusTexture, intRect15, intRect16, a3);
            int n5 = a0 + 31;
            int n6 = a1 + 71;
            Float f3 = Float(hpMax);
            Float f4 = Float(itemMenuCharaStatusFrame->hpBarLen * itemMenuCharaStatusFrame->hp) / f3;
            int i2 = 0;
            Float f5 = 0.3f * f3;
            if (Float(itemMenuCharaStatusFrame->hp) < f5)
                i2 = 1;
            if (Float(itemMenuCharaStatusFrame->hp) < 0.15f * Float(hpMax))
                i2++;
            int gradationColorInfo2 = GetGradationColorInfo2(i2 + 22);
            memcpy(spriteRgba.address, gradationColorInfo2, 16);
            spriteRgba4->alpha = a3;
            spriteRgba3->alpha = a3;
            spriteRgba2->alpha = a3;
            spriteRgba->alpha = a3;
            intRect17->x = n5;
            intRect17->y = n6 - 1;
            intRect17->w = fptosi(f4);
            intRect17->h = 6;
            DrawMenuColorGradation(intRect17, gradationColorInfo2, gradationColorInfo2 + 4, gradationColorInfo2 + 8, gradationColorInfo2 + 12);
            *Pointer<uint64_t>(frame + 0x448) = *Pointer<uint64_t>(0x2a2098);
            itemMenuCharaStatusFrame->nowMax[0] = itemMenuCharaStatusFrame->hp;
            itemMenuCharaStatusFrame->nowMax[1] = hpMax;
            DrawStatusNumberNowAndMax(frame + 0x448, a0 + 60 + itemMenuCharaStatusFrame->hpBarLen, a1 + 71, 1, a3);
            int motionNo = menuCharaFrame().motionNo;
            int n7;
            if (f4 < f5)
                n7 = 1;
            else
                n7 = 0;
            if (n7 != motionNo)
            {
                menuCharaFrame().motionNo = n7;
                menuCharaFrame().motionFlags = 0;
                menuCharaFrame().motionOverride = -1.0f;
            }
            Float f6 = Float(itemMenuCharaStatusFrame->whpBarLen) * whp / f2;
            memcpy(spriteRgba.address, GetGradationColorInfo2(25), 16);
            spriteRgba4->alpha = a3;
            spriteRgba3->alpha = a3;
            spriteRgba2->alpha = a3;
            spriteRgba->alpha = a3;
            intRect18->x = a0 + 31;
            intRect18->y = a1 + 86;
            intRect18->w = fptosi(f6);
            intRect18->h = 6;
            DrawMenuColorGradation(intRect18, spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
            int n8 = a0 + 60 + itemMenuCharaStatusFrame->whpBarLen;
            itemMenuCharaStatusFrame->nowMax[0] = GetDispVolumeForFloat(whp);
            itemMenuCharaStatusFrame->nowMax[1] = fptosi(f2);
            DrawStatusNumberNowAndMax(frame + 0x448, n8, a1 + 87, 1, a3);
            int i3 = a0 + 32;
            int n9 = a1 + 96;
            int n10 = fptosi(Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + w.menuUserStatus.address)->water[0]) / 10;
            for (int i4 = 0; turn(i4 < n10); i4++)
            {
                intRect20->x = 296;
                intRect20->y = 44;
                intRect20->w = 16;
                intRect20->h = 20;
                intRect19->x = i3;
                intRect19->y = n9;
                intRect19->w = 16;
                intRect19->h = 20;
                DrawMenu2DSprite(w.statusTexture, intRect19, intRect20, a3);
                i3 += 18;
            }
            int n11 = fptosi(Pointer<CDngStatusData>(itemMenuCharaStatusFrame->charaOffset + w.menuUserStatus.address)->water[0]) % 10;
            if (n11)
            {
                intRect22->x = ((3 - fptosi(Float(n11) / 2.5f)) << 4) + 296;
                intRect22->y = 44;
                intRect22->w = 16;
                intRect22->h = 20;
                intRect21->x = i3;
                intRect21->y = n9;
                intRect21->w = 16;
                intRect21->h = 20;
                DrawMenu2DSprite(w.statusTexture, intRect21, intRect22, a3);
            }
            int n12 = a1 - 20;
            itemMenuCharaStatusFrame->partySize = w.menuUserStatus->partySize;
            int i4 = 0;
            itemMenuCharaStatusFrame->member = 0;
            int n13 = 0;
            while (turn(itemMenuCharaStatusFrame->partySize >= itemMenuCharaStatusFrame->member))
            {
                if (i4 == a2)
                {
                    if (n13)
                    {
                        int n14 = a0 + 16 + a2 * 12;
                        intRect24->x = 0;
                        intRect24->y = 216;
                        intRect24->w = 32;
                        intRect24->h = 28;
                        intRect23->x = n14;
                        intRect23->y = n12 - 1;
                        intRect23->w = 32;
                        intRect23->h = 27;
                        DrawMenu2DSprite(w.statusTexture, intRect23, intRect24, a3);
                        intRect26->x = 32;
                        intRect26->y = 216;
                        intRect26->w = 74;
                        intRect26->h = 28;
                        intRect25->x = n14 + 32;
                        intRect25->y = n12 - 1;
                        intRect25->w = 94;
                        intRect25->h = 27;
                        DrawMenu2DSprite(w.statusTexture, intRect25, intRect26, a3);
                        intRect28->x = 106;
                        intRect28->y = 216;
                        intRect28->w = 32;
                        intRect28->h = 28;
                        intRect27->x = n14 + 126;
                        intRect27->y = n12 - 1;
                        intRect27->w = 32;
                        intRect27->h = 27;
                        DrawMenu2DSprite(w.statusTexture, intRect27, intRect28, a3);
                    }
                    else
                    {
                        n13 = 1;
                        i4 = itemMenuCharaStatusFrame->partySize - 1;
                    }
                }
                else
                {
                    int n14 = n13 * 15;
                    int i5 = i4 * 12 + (a0 + 16 + n14 * 7);
                    n12 = a1 - 20;
                    itemMenuCharaStatusFrame->texV = 216;
                    if (!n13)
                    {
                        itemMenuCharaStatusFrame->texU = 166;
                        i4++;
                    }
                    else
                    {
                        itemMenuCharaStatusFrame->texU = 138;
                        i4--;
                        if (GetMenuLangFlag() > 0)
                            i5 += 20;
                    }
                    int texV = itemMenuCharaStatusFrame->texV;
                    intRect30->x = itemMenuCharaStatusFrame->texU;
                    intRect30->y = texV;
                    intRect30->w = 28;
                    intRect30->h = 20;
                    intRect29->x = i5;
                    intRect29->y = n12 + 2;
                    intRect29->w = 28;
                    intRect29->h = 19;
                    DrawMenu2DSprite(w.statusTexture, intRect29, intRect30, a3);
                }
                itemMenuCharaStatusFrame->member++;
            }
            int weaponId = weaponHave2->weaponId;
            int n14 = a0 + 22;
            int n15 = a1 + 16;
            RetCTex(weaponId, frame + 0x468, frame + 0x46c);
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x29d518 /* "wepicon" */, -1);
            if (texture2 && weaponId >= 257)
            {
                MenuTextureReload(w.menuTexture);
                WeaponAllValueSet(weaponHave2, weaponHave, 0);
                int texV = itemMenuCharaStatusFrame->texV;
                intRect32->x = itemMenuCharaStatusFrame->texU;
                intRect32->y = texV;
                intRect32->w = 32;
                intRect32->h = 32;
                intRect31->x = n14;
                intRect31->y = n15;
                intRect31->w = 32;
                intRect31->h = 32;
                DrawMenu2DSprite(texture2, intRect31, intRect32, a3);
                DrawMenuNumber(weaponHave->attack, n14 + 32, n15 + 20, w.statusTexture, frame + 0x120, 1, a3);
            }
            MenuTextureReload(commonMenuMes3().fontTexture);
            int n16 = a2 + 194;
            if (commonMenuMes3().mesId != n16)
                ClsMes_MakeMesWin(CommonMenuMes3, n16);
            int msgLengthCharaName = GetMsgLengthCharaName(a2);
            commonMenuMes3().alpha = a3;
            commonMenuMes3().fitToText = 0;
            int n17 = int16_t(*Pointer<uint16_t>(0x2a20a4));
            int n18 = *Pointer<uint8_t>(0x2a20a6);
            *Pointer<uint32_t>(frame + 0x450) = *Pointer<uint32_t>(0x2a20a0);
            *Pointer<uint16_t>(frame + 0x450 + 4) = n17;
            itemMenuCharaStatusFrame->nameShift[6] = n18;
            int n19 = int16_t(*Pointer<uint16_t>(0x2a20ac));
            int n20 = *Pointer<uint8_t>(0x2a20ae);
            *Pointer<uint32_t>(frame + 0x458) = *Pointer<uint32_t>(0x2a20a8);
            *Pointer<uint16_t>(frame + 0x458 + 4) = n19;
            itemMenuCharaStatusFrame->nameOffset[6] = n20;
            Pointer<ItemMenuCharaStatusFrame> itemMenuCharaStatusFrame2(w.menuLanguage + itemMenuCharaStatusFrame.address);
            DrawMenuClsMes(CommonMenuMes3, itemMenuCharaStatusFrame2->nameOffset[0] + (a0 + 90 + a2 * 12 - msgLengthCharaName * itemMenuCharaStatusFrame2->nameShift[0]), a1 - 18);
        }
    }

    // void DrawEscapeItem(int, int, int): the escape items drawn.
    DC_FUNCTION(0x209cc0, "DrawEscapeItem__Fiii", void, DrawEscapeItem, (int a0, int a1, int a2))
    {
        Frame<0xe0> frame;
        Pointer<DrawEscapeItemFrame> drawEscapeItemFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0x90);
        Pointer<IntRect> intRect3(frame + 0xa0);
        Pointer<IntRect> intRect4(frame + 0xb0);
        World &w = world();
        uint64_t lang45Arg = escapeHelpWinArgs().lang45Arg;
        Float lang6Arg = escapeHelpWinArgs().lang6Arg;
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x293790);
        *Pointer<uint64_t>(frame + 0x60 + 16) = lang45Arg;
        drawEscapeItemFrame->helpScales[6] = lang6Arg;
        MenuHelpWinDraw(a0, a1, drawEscapeItemFrame->helpScales[w.menuLanguage], 1.0f, a2);
        int i = a1 + 16;
        MenuTextureReload(w.battleMenuReadBlock);
        if (!w.perBrdTexture)
            w.perBrdTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29d530 /* "perbrd" */, -1));
        CommonMoneyBoardDraw(a0, a1 - 30, w.menuUserStatus->money, a2);
        int nowItemNum = GetNowItemNum(175, w.menuItems);
        int retCTex = RetCTex(175, frame + 0xd8, frame + 0xdc);
        int n = *Pointer<uint32_t>(frame + 0xdc);
        intRect2->x = *Pointer<uint32_t>(frame + 0xd8);
        intRect2->y = n;
        intRect2->w = 32;
        intRect2->h = 32;
        intRect->x = a0 + 20;
        intRect->y = i;
        intRect->w = 32;
        intRect->h = 32;
        DrawMenu2DSprite(retCTex, intRect, intRect2, a2);
        intRect4->x = 96;
        intRect4->y = 88;
        intRect4->w = 16;
        intRect4->h = 16;
        intRect3->x = a0 + 134;
        intRect3->y = i + 8;
        intRect3->w = 16;
        intRect3->h = 16;
        DrawMenu2DSprite(w.btStatus2Texture, intRect3, intRect4, a2);
        int numberKeta = GetNumberKeta(nowItemNum);
        DrawMenuNumber(nowItemNum, a0 + 162 + numberKeta * 6, i + 8, w.stayTexture, AddressOf(g_NumberSprite, gap000[16]), 2, a2);
        Float lang45Mes = asFloat(escapeHelpMes().lang45Mes);
        int lang6Mes = escapeHelpMes().lang6Mes;
        *Pointer<uint64_t>(frame + 0xc8) = *Pointer<uint64_t>(0x2937b0);
        *Pointer<uint32_t>(frame + 0xc8 + 8) = lang45Mes.bits;
        *Pointer<uint16_t>(frame + 0xc8 + 12) = lang6Mes;
        int n2 = int16_t(*Pointer<uint16_t>((w.menuLanguage << 1) + drawEscapeItemFrame.address + 200));
        if (commonMenuMes1().mesId != n2)
        {
            commonMenuMes1().textVars[0] = 275;
            ClsMes_MakeMesWin(CommonMenuMes1, n2);
        }
        if (w.menuLanguage > 0)
        {
            i += 16;
            commonMenuMes1().lines[0].x = a0 + 56;
            commonMenuMes1().lines[0].y = i - 20;
            commonMenuMes1().lines[1].x = a0 + 60;
            commonMenuMes1().lines[1].y = i;
        }
        MenuTextureReload(commonMenuMes1().fontTexture);
        commonMenuMes1().alpha = a2;
        commonMenuMes1().fitToText = 0;
        DrawMenuClsMes(CommonMenuMes1, a0 + 56, i - 16);
    }

    // void ExistItemMenu(): the item menu left: its models and textures freed.
    DC_FUNCTION(0x202c90, "ExistItemMenu__Fv", void, ExistItemMenu, ())
    {
        Frame<0x30> frame;
        World &w = world();
        Float endMark = asFloat(existItemList().endMark);
        *Pointer<uint64_t>(frame + 0x20) = *Pointer<uint64_t>(0x2934b8);
        *Pointer<uint32_t>(frame + 0x20 + 8) = endMark.bits;
        *Pointer<uint32_t>(frame + 0x20) = w.menuWeaponModel;
        *Pointer<uint32_t>(frame + 0x24) = w.menuTexture;
        MenuTextureDelete(frame + 0x20);
        CTextureManager_CleanUpTextureList(TexManager);
        BtlMenuTexBlockEnter();
        int i = 0;
        for (;;)
        {
            if (i >= 6)
            {
                ForBackMenu();
                return;
            }
            loopTurned();
            int weaponSlots = Pointer<CDngStatusData>(i + w.menuUserStatus.address)->weaponSlots[0];
            if (weaponSlots < 0 || weaponSlots >= 10)
                EquipDefaultWeapon(i);
            i++;
        }
    }

    // int ItemTrushKey(int *, int *, int): the trash dialog's keys.
    DC_FUNCTION(0x201e30, "ItemTrushKey__FPiPii", int, ItemTrushKey, (int a0, int a1, int a2))
    {
        World &w = world();
        int itemCategory = itemMenuMode().itemCategory;
        int whatIsKindofItem = WhatIsKindofItem(w.menuHaveData->itemId);
        int itemId = w.menuHaveData->itemId;
        if (itemCategory == 2)
        {
            if (whatIsKindofItem != 2 && whatIsKindofItem != -1)
                return 0;
            int n = int(AddressOf(w.menuUserStatus, attachStock[a2]).address);
            int itemId2 = Pointer<AttachList>(n + 1280)->itemId;
            MenuDataSwap5(n + 1280, AddressOf(g_ItemMenuMode, gap066[246]));
            w.menuHaveData->itemId = itemId2;
            Pointer<AttachList>(n + 1280)->itemId = itemId;
            return 1;
        }
        if (itemCategory != 1)
        {
            if (itemCategory)
                return 0;
            if (whatIsKindofItem && whatIsKindofItem != -1)
                return 0;
            Pointer<ItemPack> menuItems = w.menuItems;
            MenuDataSwap2(AddressOf(menuItems, items[menuItems->size + a2]), AddressOf(g_ItemMenuMode, heldItem));
            Pointer<ItemPack> menuItems2 = w.menuItems;
            MenuDataSwap2(AddressOf(g_ItemMenuMode, gap062[0]), AddressOf(menuItems2, counts[menuItems2->size + a2]));
            return 1;
        }
        if (whatIsKindofItem != 1 && whatIsKindofItem != -1)
            return 0;
        int owner = -1;
        int whoIsWeaponEquip = WhoIsWeaponEquip(int16_t(itemId));
        int n = 0;
        if (whoIsWeaponEquip < 0)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                n = int(AddressOf(w.menuUserStatus, charaWeapons[i].weapons[10]).address);
                if (n)
                {
                    int weaponId = Member(CharaWeapons, weapons[10].weaponId, uint32_t(n));
                    if (weaponId >= 257)
                    {
                        Pointer<WeaponData> weaponData(GetWeaponData(weaponId));
                        owner = weaponData->owner;
                        break;
                    }
                }
            }
        }
        else
        {
            n = int(AddressOf(w.menuUserStatus, charaWeapons[whoIsWeaponEquip].weapons[10]).address);
            if (n)
                owner = whoIsWeaponEquip;
        }
        int n2 = 0;
        for (int i = 0; turn(i < 6); i++)
        {
            int defaultWeaponNo = GetDefaultWeaponNo(i);
            int haveWepNo = itemMenuMode().haveWepNo;
            if (haveWepNo == defaultWeaponNo || haveWepNo == defaultWeaponNo + 1)
                n2 = 1;
        }
        int n3 = 1;
        if (itemMenuMode().word17C >= 0)
            n3 = 0;
        if (n2)
            n3 = 0;
        if (whoIsWeaponEquip >= 0 && owner != whoIsWeaponEquip && owner >= 0)
            n3 = 0;
        if (!n3)
            return 0;
        int n4 = int16_t(*Pointer<uint16_t>(n));
        MenuDataSwap4(n, AddressOf(g_ItemMenuMode, haveWepNo));
        w.menuHaveData->itemId = n4;
        *Pointer<uint16_t>(n) = itemId;
        return 1;
    }

    // int CheckItemThrow(int *, int *): whether the item can be thrown.
    DC_FUNCTION(0x20f4d0, "CheckItemThrow__FPiPi", int, CheckItemThrow, (int a0, int a1))
    {
        World &w = world();
        int i = 0;
        int n = int(AddressOf(w.menuUserStatus, packSize).address);
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int items = Element(CDngStatusData, items, uint32_t(((Member(CDngStatusData, packSize, uint32_t(n)) + i2) << 1) + n + 14));
            if (items >= 132)
            {
                i++;
                if (a0)
                    *Pointer<uint32_t>(a0 + i2 * 4) = items;
                if (a1)
                    *Pointer<uint32_t>(a1 + i2 * 4) = 0;
            }
        }
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            int n2 = w.menuUserStatus.address + i2 * 2728;
            int weaponId = Member(CharaWeapons, weapons[10].weaponId, uint32_t(n2 + 20156));
            if (weaponId >= 257)
            {
                i++;
                if (a0)
                    *Pointer<uint32_t>(a0 + 12) = weaponId;
                if (a1)
                    *Pointer<uint32_t>(a1 + 12) = Member(CharaWeapons, weapons[10].level, uint32_t(n2 + 20158));
                break;
            }
        }
        Pointer<AttachList> attachList = AddressOf(w.menuUserStatus, attachStock[0]);
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int itemId = Pointer<AttachList>(i2 * 32 + attachList.address + 1280)->itemId;
            if (itemId >= 81)
            {
                i++;
                if (a0)
                    *Pointer<uint32_t>(i2 * 4 + a0 + 16) = itemId;
                if (a1 && itemId >= 91 && itemId < 95)
                    *Pointer<uint32_t>(i2 * 4 + a1 + 16) = attachList->values[i2 * 16 + itemId + 549];
                if (a1 && itemId == 90)
                    *Pointer<uint32_t>(i2 * 4 + a1 + 16) = Member(AttachList, weaponId, i2 * 32 + attachList.address + 1282);
            }
        }
        if (i > 0)
            return 1;
        return 0;
    }

    // int DngActItemModelReadStart(R *): the held item's model read started.
    DC_FUNCTION(0x22a210, "DngActItemModelReadStart__FP1", int, DngActItemModelReadStart, (int a0))
    {
        Frame<0xf0> frame;
        Pointer<FileSize> fileSize(frame + 0xec);
        fileSize->size = 0;
        int n = int(AddressOf(world().menuUserStatus, packSize).address);
        if (!n)
            return 1;
        int menuCalcBufAlignment = MenuCalcBufAlignment(a0);
        int menuCalcBufAlignment2 = MenuCalcBufAlignment(menuCalcBufAlignment + 64016);
        StartReadBG();
        for (int i = 0; turn(i < 3); i++)
        {
            if (Element(CDngStatusData, slotItems, uint32_t(i * 2 + n + 2)) >= 132)
            {
                printf(int(0x29f020 /* "mds = %p\n" */), menuCalcBufAlignment);
                printf(int(0x29f030 /* "img = %p\n" */), menuCalcBufAlignment2);
                BtGetItemNamePath(frame + 0x60, frame + 0xa0, Element(CDngStatusData, slotItems, uint32_t(i * 2 + n + 2)));
                LoadFileBG(frame + 0x60, menuCalcBufAlignment, fileSize);
                menuCalcBufAlignment += ((((fileSize->size >> 6) + 1) << 6) >> 4) << 4;
                LoadFileBG(frame + 0xa0, menuCalcBufAlignment2, fileSize);
                menuCalcBufAlignment2 += ((((fileSize->size >> 6) + 1) << 6) >> 4) << 4;
            }
            if (Element(CDngStatusData, slotItems, uint32_t(i * 2 + n + 2)) < 132)
                Element(CDngStatusData, slotItems, uint32_t(i * 2 + n + 2)) = -1;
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
        *Pointer<uint64_t>(frame + 0xa0) = *Pointer<uint64_t>(0x2942c0);
        dngActItemModelBuildFrame->slotItems[2] = item2.bits;
        dngActItemModelBuildFrame->slotItems[0] = menuUserStatus->slotItems[0];
        dngActItemModelBuildFrame->slotItems[1] = menuUserStatus->slotItems[1];
        dngActItemModelBuildFrame->slotItems[2] = menuUserStatus->slotItems[2];
        int i = 0;
        int data = 0;
        int data2 = 0;
        int size = 0;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            int slotItems = dngActItemModelBuildFrame->slotItems[i2];
            if (slotItems >= 132)
            {
                int n = i << 1;
                Pointer<ReadBGRequest> readBGFile(GetReadBGFile(n));
                Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(n + 1));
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
                    int slotModels = g_activeItem->slotModels[i2 + 1];
                    if (slotModels != -1)
                    {
                        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels);
                        g_activeItem->slotModels[i2 + 1] = -1;
                    }
                    int slotModels2 = g_activeItem->slotModels[i2 + 1];
                    if (slotModels2 != -1)
                        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels2);
                    g_activeItem->slotModels[i2 + 1] = CMainItemModel_SetCashModel(activeItem().modelMan, slotItems, data, data2, size);
                    g_activeItem->slotFlags[i2 + 1] = 0;
                    g_activeItem->itemIds[i2 + 1] = slotItems;
                }
            }
        }
        return 1;
    }

    // void DrawDontSetItemMark(int, int, int, int, int): the can't-set mark drawn.
    DC_FUNCTION(0x22d4c0, "DrawDontSetItemMark__Fiiiii", void, DrawDontSetItemMark, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x60> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        Pointer<MenuClipY> menuClipY(frame + 0x54);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x58);
        Pointer<MenuClipV> menuClipV(frame + 0x5c);
        if (a1 < a2 - 31)
            return;
        if (a3 - 1 < a1)
            return;
        menuClipY->y = a1;
        menuClipHeight->height = 32;
        menuClipV->v = 192;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a2, a3);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        intRect2->x = 316;
        intRect2->y = v;
        intRect2->w = 32;
        intRect2->h = height;
        int y4 = menuClipY->y;
        intRect->x = a0;
        intRect->y = y4;
        intRect->w = 32;
        intRect->h = height;
        DrawMenu2DSprite(world().perBrdTexture, intRect, intRect2, a4);
    }

    // int DngActiveItemTextureCopy(): the active items' textures copied to the menu.
    DC_FUNCTION(0x22a5a0, "DngActiveItemTextureCopy__Fv", void, DngActiveItemTextureCopy, ())
    {
        Frame<0x40> frame;
        int n = int(AddressOf(world().dunStatus, packSize).address);
        if (!n)
            return;
        int terminator = itemIconName().terminator;
        *Pointer<uint64_t>(frame + 0x30) = *Pointer<uint64_t>(0x2942d0 /* "itemicon" */);
        *Pointer<uint8_t>(frame + 0x30 + 8) = terminator;
        for (int i = 0; turn(i < 3); i++)
        {
            int slotItems = Element(CDngStatusData, slotItems, uint32_t(i * 2 + n + 2));
            if (slotItems >= 132)
            {
                Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(slotItems));
                if (commonItemInfo)
                {
                    int icon = commonItemInfo->icon;
                    if (icon >= 0 && icon < 257)
                    {
                        int i2 = icon & 7;
                        if (icon < 0 && i2)
                            i2 -= 8;
                        setItemToReserved(frame + 0x30, i2 << 5, (icon >> 3) << 5, 0x29f040 /* "itempack" */, (i << 5) + 32, 0);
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
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        int chara2 = dunStatus->chara;
        Pointer<StackArgs>(dngActiveWeaponTextureCopyFrame.address)->arg13 = *Pointer<uint64_t>(0x2a2190 /* "wepicon" */);
        int weaponSlots = Pointer<CDngStatusData>(chara2 + dunStatus.address)->weaponSlots[0];
        int defaultWeaponNo = GetDefaultWeaponNo(chara2);
        Float slot2Pos = asFloat(weaponTexPos().slot2Pos);
        *Pointer<uint64_t>(frame + 0x28) = *Pointer<uint64_t>(0x2942e0);
        *Pointer<uint32_t>(frame + 0x28 + 8) = slot2Pos.bits;
        int n = int16_t(*Pointer<uint16_t>(0x2a219c));
        *Pointer<uint32_t>(frame + 0x38) = *Pointer<uint32_t>(0x2a2198);
        dngActiveWeaponTextureCopyFrame->items[2] = n;
        dngActiveWeaponTextureCopyFrame->items[0] = uint16_t(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
        dngActiveWeaponTextureCopyFrame->items[1] = defaultWeaponNo + 1;
        dngActiveWeaponTextureCopyFrame->items[2] = defaultWeaponNo;
        for (int i = 0; turn(i < 3); i++)
        {
            Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(dngActiveWeaponTextureCopyFrame->items[i]));
            if (commonItemInfo)
            {
                int icon = commonItemInfo->icon;
                int i2 = icon & 7;
                if (icon < 0 && i2)
                    i2 -= 8;
                setItemToReserved(frame + 0x20, i2 << 5, (icon >> 3) << 5, 0x29f040 /* "itempack" */, dngActiveWeaponTextureCopyFrame->slotPos[i * 2], dngActiveWeaponTextureCopyFrame->slotPos[i * 2 + 1]);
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
            int n = int16_t(TrushMoveMax[int(itemMenuMode().itemCategory)]);
            if (itemMenuMode().boardCursor >= n)
                itemMenuMode().boardCursor = n - 1;
        }
        if (CGamePad_Down(GamePad, 4096))
        {
            int mode2 = itemMenuMode().mode;
            if (mode2 != 5)
            {
                if (mode2 != 3 && mode2 != 2)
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
            int mode2 = itemMenuMode().mode;
            if (!mode2)
            {
                if (!itemMenuMode().boardCursor)
                {
                    itemMenuMode().mode = 2;
                    goto L1;
                }
            }
            else if (mode2 == 5)
            {
                itemMenuMode().boardCursor++;
                int categoryCounts = g_ItemMenuMode->categoryCounts[int(itemMenuMode().itemCategory)];
                if (itemMenuMode().boardCursor >= categoryCounts)
                    itemMenuMode().boardCursor = categoryCounts - 1;
                if (itemMenuMode().boardCursor >= 0)
                    goto L1;
                itemMenuMode().boardCursor = 0;
                goto L1;
            }
            itemMenuMode().mode = 1;
        }
    L1:
        if (CGamePad_Down(GamePad, 32768))
        {
            int mode2 = itemMenuMode().mode;
            if (mode2 != 5)
            {
                if (mode2 != 1)
                {
                    if (mode2 != 3)
                    {
                        if (!mode2)
                        {
                            int boardCursor = itemMenuMode().boardCursor;
                            if (boardCursor > 0)
                                itemMenuMode().boardCursor = boardCursor - 1;
                        }
                    }
                    else
                        itemMenuMode().mode = 2;
                }
                else
                    itemMenuMode().mode = 3;
            }
            else
            {
                itemMenuMode().mode = 1;
                itemMenuMode().boardCursor = 0;
            }
        }
        if (!CGamePad_Down(GamePad, 8192))
            return;
        int mode2 = itemMenuMode().mode;
        if (mode2 != 1)
        {
            if (mode2 != 3)
            {
                if (mode2 != 2)
                {
                    if (mode2)
                    {
                        if (mode2 == 5)
                        {
                            itemMenuMode().mode = 4;
                            itemMenuMode().boardPage = 1;
                            int n = itemMenuMode().boardScroll + itemMenuMode().boardCursor;
                            itemMenuMode().boardCursor = n * 5;
                        }
                    }
                    else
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
                    }
                }
                else
                    itemMenuMode().mode = 3;
            }
            else
                itemMenuMode().mode = 1;
        }
        else
        {
            itemMenuMode().mode = 4;
            itemMenuMode().boardPage = 1;
            int boardScroll = itemMenuMode().boardScroll;
            itemMenuMode().boardCursor = boardScroll * 5 + 5;
        }
        if (mode2 == 5)
            return;
        if (itemMenuMode().mode != 4)
            return;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x293560);
        if (!(itemMenuMode().categoryBits & (1 << ((itemMenuMode().itemCategory + 1) & 31))))
            return;
        if (!itemMenuMode().weaponFlag)
            return;
        itemMenuMode().boardCursor = itemMenuModeKeyFrame->boardCursors[mode2];
        int n = g_ItemMenuMode->categoryCounts[int(itemMenuMode().itemCategory)] - 1;
        if (n < itemMenuMode().boardCursor)
            itemMenuMode().boardCursor = n;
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
    DC_FUNCTION(0x22d5a0, "DrawIconParts__Fiiiiiii", void, DrawIconParts, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<MenuClipY> menuClipY(frame + 0xc0);
        Pointer<MenuClipV> menuClipV(frame + 0xc8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xcc);
        if (a2 < a3 - 31)
            return;
        if (a4 - 1 < a2)
            return;
        menuClipY->y = a2;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return;
        if (commonItemInfo->icon < 0)
            return;
        int retCTex = RetCTex(int16_t(a0), frame + 0xc4, menuClipV);
        if (!retCTex)
            return;
        menuClipHeight->height = 32;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a3, a4);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        intRect->x = *Pointer<uint32_t>(frame + 0xc4);
        intRect->y = v;
        intRect->w = 32;
        intRect->h = height;
        int n = menuClipY->y + 1;
        intRect2->x = a1 + 2;
        intRect2->y = n;
        intRect2->w = 32;
        intRect2->h = height;
        set2DSprite6(GetVif1Packet(), retCTex, intRect2, intRect, 0, 0, 0, ((a5 * 80) >> 7) & 255);
        int height2 = menuClipHeight->height;
        int y4 = menuClipY->y;
        intRect3->x = a1;
        intRect3->y = y4;
        intRect3->w = 32;
        intRect3->h = height2;
        DrawMenu2DSprite(retCTex, intRect3, intRect, a5);
        DrawAttachNumberOrWeapon(a1, a2, a3, a4, a0, a6, a5, 0);
    }

    // DrawMenuColorGradation(CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls GetVif1Packet,
    // set2DSpriteC4.
    DC_FUNCTION(0x22d3d0, "DrawMenuColorGradation__FR8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", void, DrawMenuColorGradation, (int a0, int a1, int a2, int a3, int a4))
    {
        set2DSpriteC4(GetVif1Packet(), a0, a1, a2, a3, a4);
    }

    // DrawMenuSideGradation(CRect<i> &, spRGBA *, spRGBA *): it calls GetVif1Packet, set2DSpriteC4.
    DC_FUNCTION(0x22d450, "DrawMenuSideGradation__FR8CRect<i>P6spRGBAP6spRGBA", void, DrawMenuSideGradation, (int a0, int a1, int a2))
    {
        set2DSpriteC4(GetVif1Packet(), a0, a1, a2, a1, a2);
    }
}
