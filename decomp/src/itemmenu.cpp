// The menus' item mode: its set-up (InitItemMode: the personal board, the cursor from the save data, the bag's
// throwable goods counted, the weapon's slot, the board's scroll, the weapon icons' read, the character's model, the
// messages, the equipped weapon's data for the messages) and the character change with L1 / R1 (ChangeMenuChara: the
// read broken, the next character's model read, the weapon's data). The menu's buffer (MenuCalcBufAlignment's, where
// the characters' models go) left guest RAM for the native world (world.h: itemMenuBuffer). An item used from the menu
// (ItemUseFunc: life, thirst, stock, caps, ailments, a weapon's whetstone and level); the amount it gave left guest RAM
// (world.h: menuItemUseVolume, GetMenuItemUseVolume).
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

        // The item mode's work: + 0 its mode (a half), + 2 the character, + 0xA the slots' bits, + 0xC the weapon's
        // flag, + 0xE the goods, + 0x10 the attachments, + 0x12 the weapons (halves), + 0x18, + 0x1C, + 0x20 the
        // personal board, + 0x24 the slot, + 0x28, + 0x2C the cursor, + 0x30 / + 0x34 the board's (floats), + 0x38
        // the scroll, + 0x50 the model's read.
        constexpr uint32_t kItem = 0x1d9ebf0;
        constexpr uint32_t kStartLoadCharaMds = 0x20e1a0, kSetWeaponForMsg = 0x1f3e50;

        // The character's equipped weapon (its data at the status + 0x450C + the character x 0xAA8 + its slot (+
        // 0x4340) x 248): SetNowEquipWeaponDataForMsg(its kind, its number), or (0, 0) with none.
        bool equip(const Call &call, uint32_t ret, uint32_t retNone)
        {
            auto &r = call.ctx->r;
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
            r[5].ud[0] = sx(world().menuUserStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[4].uw[0] + r[5].uw[0]) + 0x4340)));
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx((r[5].uw[0] + r[2].uw[0]) + 0x450c);
            r[2].ud[0] = sx(r[4].uw[0] + ((r[3].uw[0] * 31) << 3));
            if (r[2].ud[0] == 0)
            {
                r[4] = {};
                r[5] = {};
                return call.callGuest(8, kSetWeaponForMsg, retNone);
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 2)));
            return call.callGuest(8, kSetWeaponForMsg, ret);
        }
    }

    // void InitItemMode(int, int chara): sp + 0x40 CheckItemThrow's seven words, sp + 0x5C the icons' read size.
    DC_FUNCTION(0x2025e0, "InitItemMode__Fii", void, InitItemMode, (int a0, int chara))
    {
        Frame<0x60> frame;
        World &w = world();
        InitPersonalBoardMode(w.menuUserStatus, 0x1d9ec10, 0, 0);
        itemMenuMode().mode = 4;
        itemMenuMode().chara = chara;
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
            itemMenuMode().mode = menuCursor->screen[0];
            int mode = int16_t(itemMenuMode().mode);
            if (mode < 0 || mode >= 5)
                itemMenuMode().mode = 4;
            personalRetMax = PersonalRetMax(int16_t(menuCursor->itemCategory));
            itemMenuMode().boardCursor = int16_t(menuCursor->cursor[0]);
            itemMenuMode().boardScroll = int(itemMenuMode().boardCursor) / 5 - 3;
            if (int(itemMenuMode().boardScroll) < 0)
                itemMenuMode().boardScroll = 0;
        }
        memset(frame + 0x40, 0, 28);
        for (int i = 0; turn(i < 3); i++)
            *Pointer<uint16_t>((i << 1) + 0x1d9ebfe) = 0;
        itemMenuMode().categoryBits = 0;
        itemMenuMode().weaponFlag = 0;
        if (CheckItemThrow(frame + 0x40, 0))
        {
            for (int i2 = 0; turn(i2 < 3); i2++)
            {
                if (int(Pointer<InitItemModeFrame>(frame + 0)->throwList[i2]) >= 132)
                    ++*Pointer<uint16_t>(0x1d9ebfe);
            }
            int n = *Pointer<uint32_t>(frame + 0x4c);
            if (n >= 257)
                ++*Pointer<uint16_t>(0x1d9ec00);
            for (int i3 = 0; turn(i3 < 3); i3++)
            {
                if (int(Pointer<InitItemModeFrame>(frame + 0)->throwList[i3 + 4]) < 81)
                    break;
                ++*Pointer<uint16_t>(0x1d9ec02);
            }
            for (int i4 = 0; turn(i4 < 3); i4++)
            {
                if (int16_t(*Pointer<uint16_t>((i4 << 1) + 0x1d9ebfe)) > 0)
                    itemMenuMode().categoryBits |= 1 << ((i4 + 1) & 31);
            }
            for (int i5 = 2; turn(i5 >= 0); i5--)
            {
                if (int16_t(itemMenuMode().categoryBits) & (1 << ((i5 + 1) & 31)))
                    itemMenuMode().itemCategory = i5;
            }
            if (itemMenuMode().itemCategory == 1)
            {
                int whoIsWeaponEquip = WhoIsWeaponEquip(n);
                itemMenuMode().boardCursor = whoIsWeaponEquip * 10;
                itemMenuMode().boardScroll = int(itemMenuMode().boardCursor) / 5;
                if (int(itemMenuMode().boardScroll) < 0)
                    itemMenuMode().boardScroll = 0;
                if (int(itemMenuMode().boardScroll) >= 10)
                    itemMenuMode().boardScroll = 9;
            }
            itemMenuMode().weaponFlag = 1;
            Pointer<CDngStatusData>(w.menuUserStatus)->stockFull = 1;
        }
        itemMenuMode().boardListY = Float(int(127 - itemMenuMode().boardScroll * 40)).bits;
        itemMenuMode().boardBarY = (140.0f + 114.0f * Float(int(itemMenuMode().boardScroll)) / Float(personalRetMax / 5)).bits;
        itemMenuMode().boardPage = 1;
        itemMenuMode().step = 1;
        itemMenuMode().stepFrames = 0;
        int menuModelBuffer = w.menuModelBuffer;
        StartBGReadItemMenuWepIcon(menuModelBuffer, frame + 0x5c);
        w.itemMenuBuffer = MenuCalcBufAlignment(menuModelBuffer + (((int(*Pointer<uint32_t>(frame + 0x5c)) >> 4) + 1) << 4));
        w.menuHaveData = 0x1d9ec40;
        StartLoadCharaMDS(w.itemMenuBuffer, chara, 1);
        w.menuWeaponModelRead = 0;
        memset(0x1d9ed80, -1, 48);
        ClsMes_Preset(0x1da3b10, 4);
        commonMenuMes3().mesId = -1;
        commonMenuMes3().maxRows = 1;
        commonMenuMes3().cellW = 12;
        commonMenuMes1().mesId = -1;
        atoraNameMes().numberSigned = 0;
        ClsMes_Preset(0x1da52d0, 1);
        atoraNameMes().mesId = -1;
        atoraNameMes().maxRows = 3;
        for (int i6 = 0; turn(i6 < 10); i6++)
        {
            int n2 = i6 << 2;
            Element(ClsMes, textVars, uint32_t(n2 + 0x1da69b0)) = 0;
            Element(ClsMes, numbers, uint32_t(n2 + 0x1da69d8)) = 0;
            if (i6 >= 0 && i6 < 10)
            {
                int n3 = i6 << 3;
                Pointer<MesLinePos>(n3 + 0x1da6a20)->x = -1;
                Member(MesLinePos, y, uint32_t(n3 + 0x1da6a24)) = -1;
            }
        }
        atoraNameMes().cellW = GetMenuCommonFontW(w.menuLanguage, -1);
        int chara2 = int16_t(itemMenuMode().chara);
        int menuUserStatus = w.menuUserStatus;
        int n4 = menuUserStatus + chara2 * 2728 + 17676 + int8_t(Pointer<CDngStatusData>(chara2 + menuUserStatus)->weaponSlots[0]) * 248;
        if (!n4)
        {
            SetNowEquipWeaponDataForMsg(0, 0);
            return;
        }
        SetNowEquipWeaponDataForMsg(int16_t(*Pointer<uint16_t>(n4)), int16_t(*Pointer<uint16_t>(n4 + 2)));
    }

    // void ChangeMenuChara(): outside the menu's modes 4..13 (0x1DABBE2), L1 / R1 (CGamePad::Down 5 / 10) turn the
    // character back / on, wrapping by the party's size (the status + 5). A new one past the party marks the model read
    // (menuWeaponModelRead = 1); else the read in flight broken, the character's model read into the menu's buffer and
    // the weapon's data for the messages.
    DC_FUNCTION(0x202d50, "ChangeMenuChara__Fv", void, ChangeMenuChara, ())
    {
        World &w = world();
        int mode = int16_t(menuWepLevelUp().mode);
        if (mode >= 4 && mode < 14)
            return;
        int chara = int16_t(itemMenuMode().chara);
        int partySize = int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize);
        if (CGamePad_Down(0x1cbc540, 5))
        {
            itemMenuMode().chara--;
            if (int16_t(itemMenuMode().chara) < 0)
                itemMenuMode().chara = partySize - 1;
        }
        if (CGamePad_Down(0x1cbc540, 10))
        {
            itemMenuMode().chara++;
            if (partySize - 1 < int16_t(itemMenuMode().chara))
                itemMenuMode().chara = 0;
        }
        int chara2 = int16_t(itemMenuMode().chara);
        if (chara == chara2)
            return;
        if (int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize) < chara2)
        {
            w.menuWeaponModelRead = 1;
            return;
        }
        if (ReadBGSync())
            BreakReadBG();
        w.menuWeaponModelRead = StartLoadCharaMDS(w.itemMenuBuffer, int16_t(itemMenuMode().chara), 0);
        int chara3 = int16_t(itemMenuMode().chara);
        int menuUserStatus = w.menuUserStatus;
        int n = menuUserStatus + chara3 * 2728 + 17676 + int8_t(Pointer<CDngStatusData>(chara3 + menuUserStatus)->weaponSlots[0]) * 248;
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
    DC_FUNCTION(0x20c3e0, "ItemUseFunc__FP11CUserStatusiiiP11WEAPON_HAVE", int, ItemUseFunc, (Pointer<CDngStatusData> status, int item, int chara, int mode, Pointer<WeaponHave> weapon))
    {
        Frame<0x270> frame;
        World &w = world();
        static constexpr int kCuresAilment[] = {4, 16, 32, 64};
        static constexpr int kCuresFlag[] = {0x4000, 0x8000, 0x10000, 0x20000};
        *Pointer<uint32_t>(frame + 0x15c) = chara;
        *Pointer<uint32_t>(frame + 0x158) = mode;
        int n = 0;
        w.menuItemUseVolume = 0;
        *Pointer<uint32_t>(frame + 0xe0) = chara << 1;
        Pointer<CDngStatusData> dngStatusData(*Pointer<uint32_t>(frame + 0xe0) + status.address);
        *Pointer<uint32_t>(frame + 0x140) = dngStatusData.address + 18;
        int hp = int16_t(dngStatusData->hp[0]);
        *Pointer<uint32_t>(frame + 0x130) = dngStatusData.address + 6;
        *Pointer<uint32_t>(frame + 0xb0) = int16_t(dngStatusData->hpMax[0]);
        *Pointer<uint32_t>(frame + 0xf0) = chara << 2;
        Pointer<CDngStatusData> dngStatusData2(*Pointer<uint32_t>(frame + 0xf0) + status.address);
        *Pointer<uint32_t>(frame + 0x100) = dngStatusData2.address + 17156;
        *Pointer<uint32_t>(frame + 0xcc) = fptosi(asFloat(dngStatusData2->water[0]));
        Pointer<CDngStatusData> dngStatusData3(*Pointer<uint32_t>(frame + 0xf0) + status.address);
        *Pointer<uint32_t>(frame + 0x110) = dngStatusData3.address + 17132;
        Float waterMax = asFloat(dngStatusData3->waterMax[0]);
        int n2 = dngStatusData3.address + 17096;
        int statusErrors = dngStatusData3->statusErrors[0];
        printf(int(0x29dd60 /* "trueNo = %d\n" */), item);
        int i = 0;
        Pointer<UseItemData> itemData(GetItemData(item));
        if (!itemData)
            return 0;
        if (int16_t(*Pointer<uint16_t>(itemData.address + 8)) & 4 && *Pointer<uint32_t>(frame + 0x158) == 1)
        {
            if (item != 170)
            {
                if (*Pointer<uint32_t>(itemData.address + 4) & 64 && hp > 0 && hp < int(*Pointer<uint32_t>(frame + 0xb0)))
                {
                    i = 1;
                    CUserStatus_SetNextLife(status, *Pointer<uint32_t>(frame + 0x15c), int16_t(hp + int16_t(itemData->amounts[0])), 5.0f);
                    n = 1;
                }
                if (*Pointer<uint32_t>(itemData.address + 4) & 128 && 2.0f + Float(int(*Pointer<uint32_t>(frame + 0xcc))) < waterMax)
                {
                    int amounts = int16_t(itemData->amounts[i]);
                    i++;
                    Float waterMax2 = asFloat(Element(CDngStatusData, waterMax, *Pointer<uint32_t>(frame + 0x110)));
                    Float f = asFloat(Element(CDngStatusData, water, *Pointer<uint32_t>(frame + 0x100))) + Float(amounts);
                    if (waterMax2 < f)
                        f = waterMax2;
                    Element(CDngStatusData, water, *Pointer<uint32_t>(frame + 0x100)) = f.bits;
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
        if (int16_t(*Pointer<uint16_t>(itemData.address + 8)) & 32 && *Pointer<uint32_t>(itemData.address + 4) & 32 && item >= 136 && item < 142)
        {
            if (*Pointer<uint32_t>(frame + 0x15c) != item - 136)
                n = 0;
            else
            {
                Pointer<CDngStatusData> dngStatusData4(*Pointer<uint32_t>(frame + 0xf0) + status.address);
                *Pointer<uint32_t>(frame + 0x120) = dngStatusData4.address + 17224;
                int defense = dngStatusData4->defense[0];
                *Pointer<uint32_t>(frame + 0xd0) = int16_t(itemData->amounts[1]);
                if (int(*Pointer<uint32_t>(frame + 0xd0)) <= 0)
                {
                    printf(int(0x29dd70 /* "value=0\n" */));
                    *Pointer<uint32_t>(frame + 0xd0) = 1;
                }
                int rand2 = rand();
                int n3 = int16_t(itemData->amounts[0]) + rand2 % int(*Pointer<uint32_t>(frame + 0xd0));
                w.menuItemUseVolume = n3;
                int n4 = defense + n3;
                if (n4 >= 99)
                    n4 = 99;
                Element(CDngStatusData, defense, *Pointer<uint32_t>(frame + 0x120)) = n4;
                n = 1;
            }
        }
        if (int16_t(*Pointer<uint16_t>(itemData.address + 8)) & 1)
        {
            if (*Pointer<uint32_t>(frame + 0x158) == 1)
            {
                if (*Pointer<uint32_t>(itemData.address + 4) & 32)
                {
                    if (item != 182)
                    {
                        if (item != 180)
                        {
                            if (item == 179)
                            {
                                // The fish count raised (up to 100), its new slots cleared (-1 below 132).
                                int n5 = status.address + 17248;
                                int packSize = int8_t(status->packSize);
                                if (packSize < 96)
                                {
                                    Member(CDngStatusData, packSize, uint32_t(n5)) += int8_t(itemData->amounts[i]);
                                    w.menuItemUseVolume = int8_t(Member(CDngStatusData, packSize, uint32_t(n5)));
                                    if (int8_t(Member(CDngStatusData, packSize, uint32_t(n5))) >= 101)
                                        Member(CDngStatusData, packSize, uint32_t(n5)) = 100;
                                    while (turn(packSize < int8_t(Member(CDngStatusData, packSize, uint32_t(n5)))))
                                    {
                                        int n6 = (packSize << 1) + n5;
                                        int n7 = n6 + 14;
                                        if (int16_t(Element(CDngStatusData, items, uint32_t(n6 + 14))) < 132)
                                            Element(CDngStatusData, items, uint32_t(n7)) = 65535;
                                        packSize++;
                                    }
                                    n = 1;
                                }
                            }
                        }
                        else
                        {
                            // The life cap raised by the item's value, up to the character's (0x293978's halves).
                            int n8 = frame + 0x260;
                            Float f2 = asFloat(*Pointer<uint32_t>(0x293980));
                            *Pointer<uint64_t>(n8) = *Pointer<uint64_t>(0x293978);
                            *Pointer<uint32_t>(n8 + 8) = f2.bits;
                            if (!(statusErrors & 2) && hp > 0)
                            {
                                int n9 = int16_t(*Pointer<uint16_t>(*Pointer<uint32_t>(frame + 0xe0) + (frame + 0) + 608));
                                if (int16_t(*Pointer<uint16_t>(frame + 0xb0)) >= n9)
                                    n = 0;
                                else
                                {
                                    int n10 = *Pointer<uint32_t>(frame + 0x130);
                                    Element(CDngStatusData, hpMax, uint32_t(n10)) = *Pointer<uint32_t>(frame + 0xb0) + int16_t(itemData->amounts[i]);
                                    int hpMax = int16_t(Element(CDngStatusData, hpMax, uint32_t(n10)));
                                    if (hpMax >= n9)
                                    {
                                        hpMax = int16_t(n9);
                                        Element(CDngStatusData, hpMax, *Pointer<uint32_t>(frame + 0x130)) = n9;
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
                        Float f3 = waterMax + Float(int16_t(itemData->amounts[i]));
                        Element(CDngStatusData, waterMax, *Pointer<uint32_t>(frame + 0x110)) = f3.bits;
                        Element(CDngStatusData, water, *Pointer<uint32_t>(frame + 0x100)) = f3.bits;
                        n = 1;
                    }
                }
                printf(int(0x29dd80 /* "prev status = %d\n" */), statusErrors);
                int n11 = *Pointer<uint32_t>(itemData.address + 4);
                if (!(statusErrors & 2) && hp > 0)
                {
                    int n12;
                    for (int i2 = 0; i2 < 4; i2++)
                    {
                        if (i2 >= 2)
                        {
                            n11 = *Pointer<uint32_t>(itemData.address + 4);
                            n12 = n11 & kCuresFlag[i2];
                        }
                        else if (i2 == 1)
                            n12 = *Pointer<uint32_t>(itemData.address + 4) & kCuresFlag[i2];
                        else
                            n12 = n11 & kCuresFlag[i2];
                        if (n12 && statusErrors & kCuresAilment[i2])
                        {
                            *Pointer<uint32_t>(n2) = *Pointer<uint32_t>(n2) ^ kCuresAilment[i2];
                            n = 1;
                        }
                    }
                    if (item == 154 && statusErrors & 116)
                    {
                        int n13 = *Pointer<uint32_t>(n2) & 8;
                        *Pointer<uint32_t>(n2) = 0;
                        if (n13)
                            *Pointer<uint32_t>(n2) |= 8;
                        n = 1;
                    }
                    if (!w.menuMode && *Pointer<uint32_t>(itemData.address + 4) & 4096)
                    {
                        int n14 = *Pointer<uint32_t>(n2);
                        if (!(n14 & 4))
                        {
                            *Pointer<uint32_t>(n2) = n14 | 8;
                            Pointer<CDngStatusData>(*Pointer<uint32_t>(frame + 0xe0) + status.address)->statusTimers[0] = 1800;
                            n = 1;
                        }
                    }
                }
                else if (item == 176)
                {
                    *Pointer<uint32_t>(n2) = 0;
                    Element(CDngStatusData, hp, *Pointer<uint32_t>(frame + 0x140)) = int(*Pointer<uint32_t>(frame + 0xb0)) >> 1;
                    n = 1;
                }
            }
            int n15 = *Pointer<uint32_t>(frame + 0x158);
            if (n15 == 4 || n15 == 2)
            {
                if (!weapon)
                    return n;
                int defaultWeaponNo = GetDefaultWeaponNo(*Pointer<uint32_t>(frame + 0x15c));
                if (item == 177)
                {
                    Float f4 = Float(int16_t(weapon->maxWhp));
                    if (asFloat(weapon->whp) < f4)
                    {
                        weapon->whp = f4.bits;
                        int weaponId = int16_t(weapon->weaponId);
                        if (weaponId == defaultWeaponNo)
                        {
                            weapon->weaponId = weaponId + 1;
                            WepDataListToHaveCopy(int16_t(weapon->weaponId), weapon);
                        }
                        n = 2;
                    }
                }
                if (item == 178)
                {
                    if (int16_t(weapon->weaponId) == 268 && !GetMenuHebikiriFlag())
                        return 0;
                    if (int16_t(weapon->level) >= 99)
                        return 0;
                    if (int16_t(weapon->weaponId) != defaultWeaponNo && int16_t(weapon->abs) < GetWeaponMaxExp(weapon))
                    {
                        WeaponLevelUpValueCalc(weapon, frame + 0x160, 1, 0);
                        memcpy(weapon.address, frame + 0x160, 248);
                        weapon->level++;
                        memset(weapon.address + 40, 0, 192);
                        n = 1;
                    }
                }
            }
        }
        // The ailments the item gives (outside the menu, on a living, unmarked character).
        if (!w.menuMode && !(statusErrors & 2) && hp > 0 && int16_t(*Pointer<uint16_t>(itemData.address + 8)) & 2 && *Pointer<uint32_t>(frame + 0x158) == 1)
        {
            int n16 = *Pointer<uint32_t>(n2);
            if (*Pointer<uint32_t>(itemData.address + 4) & 256)
            {
                if (statusErrors & 4)
                    *Pointer<uint32_t>(n2) = n16 ^ 4;
                else
                {
                    *Pointer<uint32_t>(n2) = n16 | 4;
                    *Pointer<uint32_t>(n2) &= -89;
                    Pointer<CDngStatusData>(*Pointer<uint32_t>(frame + 0xe0) + status.address)->statusTimers[0] = 300;
                }
                ComMenuSePlay(107);
            }
            if (*Pointer<uint32_t>(itemData.address + 4) & 512)
            {
                int n17 = *Pointer<uint32_t>(n2);
                if (!(n17 & 12))
                {
                    *Pointer<uint32_t>(n2) = n17 | 16;
                    *Pointer<uint32_t>(n2) &= -65;
                    ComMenuSePlay(107);
                }
            }
            if (*Pointer<uint32_t>(itemData.address + 4) & 1024)
            {
                *Pointer<uint32_t>(n2) |= 32;
                ComMenuSePlay(107);
            }
            if (*Pointer<uint32_t>(itemData.address + 4) & 2048)
            {
                int n18 = *Pointer<uint32_t>(n2);
                if (!(n18 & 28))
                {
                    *Pointer<uint32_t>(n2) = n18 | 64;
                    ComMenuSePlay(107);
                }
            }
            if (n16 != *Pointer<uint32_t>(n2))
                n = 1;
        }
        return n;
    }

    // void StartBGReadItemMenuWepIcon(R *, int): the weapon icons' file read in the background (itemMenuWepIconRead
    // cleared).
    DC_FUNCTION(0x2024b0, "StartBGReadItemMenuWepIcon__FP1Ri", void, StartBGReadItemMenuWepIcon, (int a0, int a1))
    {
        StartReadBG();
        *Pointer<uint32_t>(a1) = LoadFileBGMenuData(0x29da70, a0);
        world().itemMenuWepIconRead = 0;
    }

    // void ReadSyncItemMenuWepIcon(): the weapon icons' read waited for and their textures loaded ("status":
    // statusTexture).
    DC_FUNCTION(0x202510, "ReadSyncItemMenuWepIcon__Fv", void, ReadSyncItemMenuWepIcon, ())
    {
        Frame<0x40> frame;
        World &w = world();
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int i = 0x293490;
        int i2 = frame + 0x10;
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
        Member(TextureFileEntry, slot, frame + 0x14) = menuTexture;
        Pointer<TextureFileEntry>(frame + 0x1c)->name = readBGFile->data;
        Member(TextureFileEntry, slot, frame + 0x20) = menuTexture;
        w.statusTexture = CTextureManager_GetTexture2(0x1c75870, 0x29da80, -1);
        CTextureManager_DeleteTextureBlock(0x1c75870, w.menuTexture);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x10);
    }

    // void ItemMenuMainKey(): the item menu's keys: the modes, the items used, thrown or equipped, the held item's
    // model.
    DC_FUNCTION(0x202f10, "ItemMenuMainKey__Fv", void, ItemMenuMainKey, ())
    {
        Frame<0x220> frame;
        World &w = world();
        Float f = 0, f2 = 0, f3, f4, mode6Mes, mode45Mes2;
        int menuWeaponModelRead, i, itemThrow, n, i2, step, mode, personalBoardKey, n2, itemCategory;
        int categoryCounts, n3, boardCursor, mode2, itemId, n4, n5, slotItems, word10, itemId2;
        int n6, n7, n8, word102, slotCounts, n9, activeItemUses, itemUseFunc, useSounds, n10;
        int effects, menuItemUseVolume, effects2, itemId3, n11, menuItemUseVolume2, menuItemUseVolume3, menuItemUseVolume4, menuItemUseVolume5, n12;
        int fptosi2, fptosi3, chara, menuUserStatus, weaponSlots, n13, weaponId, itemId4, itemUseFunc2, weaponId2;
        int chara2, itemId5, n14, weaponId3, n15, boardCursor2, n16, personalBoardItemGetorSwap, boardCursor3, n17;
        int fptosi4, fptosi5, weaponId4, menuModelBuffer, n18, itemId6, source, n19, whatIsKindofItem, n20;
        int n21, weaponId5, itemId7, fromSlot, n22, n23, n24, activeItemUses2, slotCounts2, n25;
        int count, n26, word103, count2, mode3, boardCursor4, menuItems3, n27, n28, n29;
        int n30, n31, activeItemUses3, i3, n32, n33, itemCategory2, menuItems4, mode4, n34;
        int n35, n36, slotItems2, isSameItem, space, slotCounts3, n37, itemId8, n38, i4;
        int slotItems3, n39, fptosi6, n40, n41, n42, itemId9, itemCategory3, space2, boardCursor5;
        int boardNowPosItemExist, n43, n44, i5, n45, slotItems4, moveIconGole, word104, n46, n47;
        int fptosi7, n48, toFromSelect, toFromSelect2, state, menuKind, itemUseFunc3, dialogMessage, boardCursor6, n49;
        int fptosi8, fptosi9, boardCursor7, chara3, itemId10, n50, mode5, modeMes, n51, keyMode;
        int tab, itemId11, items, cursor, n52, weaponId6, itemCategory4, items2, i6, n53;
        int weaponId7, n54, itemId12, n55, textVars, number, msgArg1, msgArg2, mode6, n56;
        int helpMes;
        Pointer<ItemMenuMainKeyFrame> itemMenuMainKeyFrame;
        Pointer<ItemInfo> commonItemInfo;
        Pointer<ItemPack> itemPack, menuItems, menuItems2, itemPack2, itemPack3, itemPack4, itemPack5, menuItems5, itemPack6, menuItems6;
        Pointer<UseItemData> itemData, itemData2, itemData3, itemData4, itemData5, itemData6, itemData7;
        Pointer<HaveItem> menuHaveData, menuHaveData2, menuHaveData3, menuHaveData4, menuHaveData5, menuHaveData6, menuHaveData7;
        Pointer<WeaponHave> equipWeapon, equipWeapon2, equipWeapon3, weaponHave, weaponHave2;
        Pointer<AttachList> attachList, attachList2, attachList3;
        Pointer<CDngStatusData> menuUserStatus2;
        uint64_t mode45Mes;
        Pointer<CharaWeapons> charaWeapons;
        Member(FloatSaves, f21, frame + 0x4) = f.bits;
        Pointer<FloatSaves>(frame + 0)->f20 = f2.bits;
        menuWeaponModelRead = w.menuWeaponModelRead;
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
                MenuCharaMDSBuild2(int16_t(itemMenuMode().chara), w.menuWeaponModel);
                w.menuWeaponModelRead = 1;
                w.menuChara = 0;
            }
        }
        else
        {
            w.menuChara++;
            CCharacter_Step(0x1d90480);
            if (!itemMenuMode().chara)
                CCharacter_ClothStep(0x1d90480, 0);
            if (int(w.menuChara) >= 4)
                w.menuWeaponModelRead = 2;
        }
        Member(ItemMenuMainKeyFrame, oldMode, frame + 0xb0) = int16_t(itemMenuMode().mode);
        Member(ItemMenuMainKeyFrame, oldBoardCursor, frame + 0xc0) = itemMenuMode().boardCursor;
        Member(ItemMenuMainKeyFrame, oldChara, frame + 0xd0) = int16_t(itemMenuMode().chara);
        Member(ItemMenuMainKeyFrame, oldItemCategory, frame + 0xe0) = itemMenuMode().itemCategory;
        for (i = 0; turn(i < 18); i++)
        {
            itemMenuMainKeyFrame = Pointer<ItemMenuMainKeyFrame>((i << 2) + (frame + 0));
            itemMenuMainKeyFrame->throwA[0] = 0;
            itemMenuMainKeyFrame->throwB[0] = 0;
        }
        itemThrow = CheckItemThrow(frame + 0x120, frame + 0x170);
        n = 0;
        for (i2 = 0; turn(i2 < 3); i2++)
        {
            Member(ItemMenuMainKeyFrame, modeMaxNum, frame + 0x210) = 0;
            GetNowModeMaxNum(i2, frame + 0x210);
            if (Member(ItemMenuMainKeyFrame, modeMaxNum, frame + 0x210))
                n = 1;
        }
        if (!CMenuIconAutoGet_IsMoveIcon(0x1d9ed80) && !itemThrow && !n && int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) < 81)
        {
            itemMenuMode().weaponFlag = 0;
            Pointer<CDngStatusData>(w.menuUserStatus)->stockFull = 0;
            DeleteMenuTrushMark();
        }
        step = int16_t(itemMenuMode().step);
        if (uint32_t(step) < 7)
        {
            jumpTable();
            switch (step)
            {
            case 0:
                mode = int16_t(itemMenuMode().mode);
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
                        break;
                    case 4:
                        personalBoardKey = PersonalBoardKey();
                        n2 = int(itemMenuMode().boardCursor) / 5 - itemMenuMode().boardScroll;
                        if (!personalBoardKey)
                            goto L1;
                        if (n2 < 2)
                        {
                            itemMenuMode().mode = 0;
                            itemMenuMode().boardCursor = 2;
                        }
                        else
                            itemMenuMode().mode = 1;
                        itemCategory = itemMenuMode().itemCategory;
                        categoryCounts = int16_t(Element(ItemMenuMode, categoryCounts, uint32_t((itemCategory << 1) + 0x1d9ebfe)));
                        if (!(int16_t(itemMenuMode().categoryBits) & (1 << ((itemCategory + 1) & 31))) || !itemMenuMode().weaponFlag)
                            goto L1;
                        itemMenuMode().mode = 5;
                        itemMenuMode().boardCursor = n2;
                        n3 = categoryCounts - 1;
                        if (n3 < int(itemMenuMode().boardCursor))
                            itemMenuMode().boardCursor = n3;
                        if (int(itemMenuMode().boardCursor) > 0)
                            goto L1;
                        itemMenuMode().boardCursor = 0;
                        goto L1;
                    }
                    ItemMenuModeKey();
                }
            L1:
                if (int(w.menuWeaponModelRead) >= 2 && int16_t(menuWepLevelUp().mode) == -1)
                {
                    if (CGamePad_Down(0x1cbc540, 64))
                    {
                        boardCursor = itemMenuMode().boardCursor;
                        commonItemInfo = Pointer<ItemInfo>(GetCommonItemInfo(int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId)));
                        mode2 = int16_t(itemMenuMode().mode);
                        if (uint32_t(mode2) < 6)
                        {
                            jumpTable();
                            switch (mode2)
                            {
                            case 0:
                                itemId = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                                if ((itemId < 81 || itemId >= 132) && itemId < 257)
                                {
                                    if (CMenuIconAutoGet_IsMoveIcon(0x1d9ed80))
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        itemPack = Pointer<ItemPack>(w.menuItems + (boardCursor << 1));
                                        n4 = itemPack.address + 2;
                                        n5 = itemPack.address + 8;
                                        itemData = nullptr;
                                        slotItems = int16_t(itemPack->slotItems[0]);
                                        if (slotItems >= 132)
                                            itemData = Pointer<UseItemData>(GetItemData(slotItems));
                                        word10 = 0;
                                        itemData2 = nullptr;
                                        itemId2 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                                        if (itemId2 >= 132)
                                        {
                                            itemData2 = Pointer<UseItemData>(GetItemData(itemId2));
                                            word10 = itemData2->word10;
                                        }
                                        n6 = 0;
                                        n7 = 0;
                                        n8 = 0;
                                        if (word10)
                                        {
                                            if (word10 == 1)
                                            {
                                                if (!itemData)
                                                    n7 = 1;
                                                else
                                                {
                                                    word102 = itemData->word10;
                                                    if (word102)
                                                    {
                                                        if (word102 == 1)
                                                            n7 = 1;
                                                    }
                                                    else
                                                    {
                                                        n7 = 1;
                                                        if (int16_t(Element(ItemPack, slotCounts, uint32_t(n5))) >= 2)
                                                            n7 = 0;
                                                    }
                                                }
                                            }
                                        }
                                        else if (!itemData)
                                            n7 = 1;
                                        else
                                        {
                                            n7 = 1;
                                            if (!itemData->word10)
                                            {
                                                if (int16_t(Element(ItemPack, slotItems, uint32_t(n4))) == int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId))
                                                {
                                                    if (int16_t(Element(ItemPack, slotCounts, uint32_t(n5))) < 9)
                                                        n6 = 1;
                                                    else
                                                        n7 = 0;
                                                }
                                                else if (!itemData2)
                                                    n8 = 1;
                                                else if (int16_t(Element(ItemPack, slotCounts, uint32_t(n5))) >= 2)
                                                    n7 = 0;
                                            }
                                        }
                                        if (!n7)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            if (n6)
                                            {
                                                slotCounts = int16_t(Element(ItemPack, slotCounts, uint32_t(n5)));
                                                if (!slotCounts)
                                                    Element(ItemPack, slotCounts, uint32_t(n5)) = 1;
                                                else
                                                    Element(ItemPack, slotCounts, uint32_t(n5)) = slotCounts + 1;
                                                InitHaveData(w.menuHaveData);
                                            }
                                            else if (n8)
                                            {
                                                Pointer<HaveItem>(w.menuHaveData)->itemId = Element(ItemPack, slotItems, uint32_t(n4));
                                                Pointer<HaveItem>(w.menuHaveData)->source = 0;
                                                Pointer<HaveItem>(w.menuHaveData)->fromSlot = boardCursor;
                                                Element(ItemPack, slotCounts, uint32_t(n5))--;
                                                if (int16_t(Element(ItemPack, slotCounts, uint32_t(n5))) <= 0)
                                                {
                                                    Element(ItemPack, slotItems, uint32_t(n4)) = 65535;
                                                    Element(ItemPack, slotCounts, uint32_t(n5)) = 0;
                                                }
                                            }
                                            else if (n7)
                                            {
                                                MenuDataSwap2(n4, w.menuHaveData + 16);
                                                n9 = (boardCursor << 2) + w.menuUserStatus + 35604;
                                                activeItemUses = Element(CDngStatusData, activeItemUses, uint32_t(n9));
                                                Element(CDngStatusData, activeItemUses, uint32_t(n9)) = int16_t(Pointer<HaveItem>(w.menuHaveData)->count);
                                                Pointer<HaveItem>(w.menuHaveData)->count = activeItemUses;
                                                if (int16_t(Element(ItemPack, slotItems, uint32_t(n4))) >= 132)
                                                    Element(ItemPack, slotCounts, uint32_t(n5)) = 1;
                                                else
                                                    Element(ItemPack, slotCounts, uint32_t(n5)) = 0;
                                                menuHaveData = Pointer<HaveItem>(w.menuHaveData);
                                                if (int16_t(menuHaveData->itemId) >= 132)
                                                {
                                                    menuHaveData->source = 0;
                                                    Pointer<HaveItem>(w.menuHaveData)->fromSlot = boardCursor;
                                                }
                                            }
                                            ComMenuSePlay(1);
                                        }
                                    }
                                }
                                else
                                    ComMenuSePlay(2);
                                break;
                            case 1:
                                if (!commonItemInfo)
                                    ComMenuSePlay(2);
                                else if (int8_t(commonItemInfo->kind) != 1)
                                    ComMenuSePlay(2);
                                else
                                {
                                    itemUseFunc = ItemUseFunc(w.menuUserStatus, int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId), int16_t(itemMenuMode().chara), 1, 0);
                                    *Pointer<Quad>(frame + 0x1c0) = *Pointer<Quad>(0x2934d0);
                                    if (itemUseFunc < 4)
                                        useSounds = Pointer<ItemMenuMainKeyFrame>(frame + 0)->useSounds[itemUseFunc];
                                    else
                                        useSounds = 2;
                                    if (useSounds == 2)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        itemData3 = Pointer<UseItemData>(GetItemData(int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId)));
                                        n10 = -1;
                                        if (useSounds > 0)
                                        {
                                            effects = itemData3->effects;
                                            if (effects & 128 && int16_t(itemData3->kind) & 4)
                                            {
                                                n10 = 5;
                                                f2 = -5.0f;
                                                f = -3.0f;
                                            }
                                            if (effects & 64 && int16_t(itemData3->kind) & 4)
                                            {
                                                n10 = 4;
                                                f2 = -5.5f;
                                                f = -6.0f;
                                                ComMenuSePlay(19);
                                            }
                                            if (itemData3->effects & 32 && int16_t(itemData3->kind) & 32)
                                            {
                                                n10 = 8;
                                                f2 = -5.5f;
                                                f = -6.0f;
                                                menuItemUseVolume = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = itemMenuMode().chara;
                                                menuWepLevelUp().useVolume = menuItemUseVolume;
                                            }
                                            if (int16_t(itemData3->kind) & 1)
                                            {
                                                effects2 = itemData3->effects;
                                                if (effects2 & 16384 || effects2 & 32768 || effects2 & 0x10000 || effects2 & 0x20000 || effects2 & 0x3c000)
                                                {
                                                    itemId3 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                                                    if (itemId3 != 154)
                                                    {
                                                        if (itemId3 != 153)
                                                        {
                                                            if (itemId3 != 152)
                                                            {
                                                                if (itemId3 != 151)
                                                                    n11 = -1;
                                                                else
                                                                    n11 = 418;
                                                            }
                                                            else
                                                                n11 = 419;
                                                        }
                                                        else
                                                            n11 = 420;
                                                    }
                                                    else
                                                        n11 = 421;
                                                    menuWepLevelUp().useTarget = n11;
                                                    menuWepLevelUp().useVolume = 0;
                                                    n10 = 9;
                                                    f2 = -6.0f;
                                                    f = -2.0f;
                                                    ComMenuSePlay(19);
                                                }
                                            }
                                            if (int16_t(itemData3->kind) & 1 && itemData3->effects & 4096)
                                            {
                                                n10 = 9;
                                                if (!w.menuMode)
                                                    ComMenuSePlay(111);
                                                f2 = -6.0f;
                                                f = -2.0f;
                                            }
                                            if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 179)
                                            {
                                                n10 = 13;
                                                f2 = asFloat(*Pointer<uint32_t>(0x2a1ac4));
                                                f = asFloat(*Pointer<uint32_t>(0x2a1ac8));
                                                menuItemUseVolume2 = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = itemMenuMode().chara;
                                                menuWepLevelUp().useVolume = menuItemUseVolume2;
                                            }
                                            if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 180)
                                            {
                                                n10 = 12;
                                                f2 = -5.5f;
                                                f = -6.0f;
                                                menuItemUseVolume3 = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = itemMenuMode().chara;
                                                menuWepLevelUp().useVolume = menuItemUseVolume3;
                                            }
                                            if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 182)
                                            {
                                                n10 = 11;
                                                f2 = -5.5f;
                                                f = -6.0f;
                                                menuItemUseVolume4 = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = itemMenuMode().chara;
                                                menuWepLevelUp().useVolume = menuItemUseVolume4;
                                            }
                                            if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) == 176)
                                            {
                                                n10 = 10;
                                                f2 = -5.5f;
                                                f = -2.0f;
                                                menuItemUseVolume5 = GetMenuItemUseVolume();
                                                menuWepLevelUp().useTarget = itemMenuMode().chara;
                                                menuWepLevelUp().useVolume = menuItemUseVolume5;
                                            }
                                            if (n10 > 0)
                                            {
                                                itemMenuMode().step = 4;
                                                n12 = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                                                fptosi2 = fptosi(f2);
                                                fptosi3 = fptosi(f);
                                                CWeaponLevelUp_CureEffect(0x1daa8e0, fptosi2, fptosi3, n12, w.itemMenuTexBlock, n10);
                                            }
                                            InitHaveData(w.menuHaveData);
                                        }
                                    }
                                }
                                break;
                            case 2:
                                chara = int16_t(itemMenuMode().chara);
                                menuUserStatus = w.menuUserStatus;
                                weaponSlots = int8_t(Pointer<CDngStatusData>(chara + menuUserStatus)->weaponSlots[0]);
                                itemMenuMode().equipWeapon = menuUserStatus + chara * 2728 + 17676 + weaponSlots * 248;
                                n13 = 0;
                                equipWeapon = Pointer<WeaponHave>(itemMenuMode().equipWeapon);
                                weaponId = int16_t(equipWeapon->weaponId);
                                if (weaponId == GetDefaultWeaponNo(int16_t(itemMenuMode().chara)))
                                    n13 = 1;
                                itemId4 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                                if (itemId4 == 178 && !n13)
                                {
                                    equipWeapon2 = Pointer<WeaponHave>(itemMenuMode().equipWeapon);
                                    if (int16_t(equipWeapon2->abs) >= GetWeaponMaxExp(equipWeapon))
                                        ComMenuSePlay(2);
                                    else if (int16_t(equipWeapon2->level) >= 99)
                                        ComMenuSePlay(2);
                                    else if (int16_t(equipWeapon2->weaponId) == 268 && !GetMenuHebikiriFlag())
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        itemMenuMode().step = 6;
                                        itemMenuMode().dialogMessage = 2;
                                        itemMenuMode().dialogChoice = 1;
                                        ComMenuSePlay(1);
                                    }
                                }
                                else if (itemId4 != 178 && itemId4 != 177)
                                    ComMenuSePlay(2);
                                else
                                {
                                    itemUseFunc2 = ItemUseFunc(w.menuUserStatus, itemId4, int16_t(itemMenuMode().chara), 4, equipWeapon);
                                    weaponId2 = int16_t(Pointer<WeaponHave>(itemMenuMode().equipWeapon)->weaponId);
                                    if (uint32_t(itemUseFunc2 - 1) < 2)
                                    {
                                        *Pointer<uint32_t>(frame + 0x214) = *Pointer<uint32_t>(0x2a2090);
                                        ComMenuSePlay(int16_t(Pointer<ItemMenuMainKeyFrame>(frame + 0)->useSounds2[itemUseFunc2 - 1]));
                                        CWeaponLevelUp_CureEffect(0x1daa8e0, -16, 1, menuExCashBuffer().base + (menuExCashBuffer().used << 4), w.itemMenuTexBlock, 6);
                                        if (!w.menuMode)
                                        {
                                            if (weaponId != weaponId2)
                                            {
                                                chara2 = int16_t(itemMenuMode().chara);
                                                if (chara2 == int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara))
                                                {
                                                    EquipWeaponFrame(0x1ea5230, chara2, w.dunWeaponFlag);
                                                    if (int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->chara) == 5)
                                                    {
                                                        w.dunShotEffect = 0x1e97bc0;
                                                        btActStatus().weaponEffectKind = 0;
                                                    }
                                                }
                                            }
                                            MenuWeaponSpSet(0x1ea4080, itemMenuMode().equipWeapon);
                                        }
                                        equipWeapon3 = Pointer<WeaponHave>(itemMenuMode().equipWeapon);
                                        SetNowEquipWeaponDataForMsg(int16_t(equipWeapon3->weaponId), int16_t(equipWeapon3->level));
                                        InitHaveData(w.menuHaveData);
                                    }
                                    else
                                        ComMenuSePlay(2);
                                }
                                break;
                            case 3:
                                ComMenuSePlay(2);
                                break;
                            case 4:
                                itemId5 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                                if (itemMenuMode().boardPage == 2)
                                {
                                    n14 = int16_t(itemId5);
                                    if (n14 < 81)
                                        ComMenuSePlay(2);
                                    else if (IsEnableTrushThrow(n14))
                                    {
                                        Member(ItemMenuMode, half3C, 0x1d9ec2c) = 1;
                                        Member(ItemMenuMode, word40, 0x1d9ec30) = 0;
                                        InitHaveData(w.menuHaveData);
                                        ComMenuSePlay(1);
                                    }
                                    else
                                        ComMenuSePlay(2);
                                }
                                else
                                {
                                    weaponId3 = -1;
                                    n15 = int16_t(itemId5);
                                    if (itemMenuMode().itemCategory == 1)
                                    {
                                        boardCursor2 = itemMenuMode().boardCursor;
                                        n16 = boardCursor2 % 10;
                                        itemMenuMode().equipWeapon = w.menuUserStatus + boardCursor2 / 10 * 2728 + 17676 + n16 * 248;
                                        weaponId3 = int16_t(Pointer<WeaponHave>(itemMenuMode().equipWeapon)->weaponId);
                                    }
                                    personalBoardItemGetorSwap = PersonalBoardItemGetorSwap(itemMenuMode().boardCursor);
                                    if (!personalBoardItemGetorSwap)
                                        ComMenuSePlay(2);
                                    else if (personalBoardItemGetorSwap == 1)
                                    {
                                        menuHaveData2 = Pointer<HaveItem>(w.menuHaveData);
                                        if (int16_t(menuHaveData2->itemId) >= 81)
                                            menuHaveData2->source = 4;
                                        else
                                        {
                                            InitHaveData(menuHaveData2);
                                            InitHaveWep(0x1d9ec54);
                                            InitHaveAttach(0x1d9ed4c);
                                        }
                                        ComMenuSePlay(1);
                                    }
                                    else if (personalBoardItemGetorSwap == 2)
                                    {
                                        boardCursor3 = itemMenuMode().boardCursor;
                                        f3 = asFloat(*Pointer<uint32_t>(0x2a1abc)) + asFloat(*Pointer<uint32_t>(0x2a1ab8)) * Float(boardCursor3 % 5);
                                        f4 = asFloat(*Pointer<uint32_t>(0x2a1ac0)) - asFloat(*Pointer<uint32_t>(0x2a1ab8)) * Float(int(boardCursor3 / 5 - itemMenuMode().boardScroll));
                                        if (n15 == 177)
                                        {
                                            n17 = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                                            fptosi4 = fptosi(f3);
                                            fptosi5 = fptosi(f4);
                                            CWeaponLevelUp_CureEffect(0x1daa8e0, fptosi4, fptosi5, n17, w.itemMenuTexBlock, 6);
                                        }
                                        if (itemMenuMode().itemCategory == 1)
                                        {
                                            if (n15 == 177)
                                            {
                                                weaponId4 = int16_t(Pointer<WeaponHave>(itemMenuMode().equipWeapon)->weaponId);
                                                if (!w.menuMode)
                                                {
                                                    if (weaponId4 != weaponId3)
                                                        EquipWeaponFrame(0x1ea5230, int16_t(itemMenuMode().chara), w.dunWeaponFlag);
                                                    MenuWeaponSpSet(0x1ea4080, itemMenuMode().equipWeapon);
                                                }
                                                ComMenuSePlay(24);
                                            }
                                            if (n15 == 178 && weaponId3 != GetDefaultWeaponNo(int(itemMenuMode().boardCursor) / 10))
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
                            default:
                                if (ItemTrushKey(frame + 0x120, frame + 0x170, itemMenuMode().boardCursor))
                                {
                                    Pointer<HaveItem>(w.menuHaveData)->source = 5;
                                    Pointer<HaveItem>(w.menuHaveData)->fromSlot = itemMenuMode().boardCursor;
                                    ComMenuSePlay(1);
                                }
                                else
                                    ComMenuSePlay(2);
                                break;
                            }
                        }
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
                    {
                        ComMenuSePlay(2);
                        if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) < 81 && !CMenuIconAutoGet_IsMoveIcon(0x1d9ed80) && !itemMenuMode().weaponFlag)
                        {
                            w.battleMenuFlag = 17;
                            menuModelBuffer = w.menuModelBuffer;
                            if (!w.menuMode)
                                w.itemMenuModelBuilt = DngActItemModelReadStart(menuModelBuffer);
                            ExitItemSelect();
                            itemMenuMode().step = 3;
                            itemMenuMode().stepFrames = 0;
                        }
                        else if (CMenuIconAutoGet_IsMoveIcon(0x1d9ed80))
                            ComMenuSePlay(2);
                        else
                        {
                            menuHaveData3 = Pointer<HaveItem>(w.menuHaveData);
                            n18 = menuHaveData3.address + 16;
                            itemId6 = int16_t(menuHaveData3->itemId);
                            source = menuHaveData3->source;
                            if (source)
                            {
                                if (source != 4)
                                {
                                    if (source == 5)
                                    {
                                        n19 = int16_t(itemId6);
                                        whatIsKindofItem = WhatIsKindofItem(n19);
                                        if (whatIsKindofItem != 2)
                                        {
                                            if (whatIsKindofItem != 1)
                                            {
                                                if (!whatIsKindofItem)
                                                {
                                                    menuHaveData4 = Pointer<HaveItem>(w.menuHaveData);
                                                    menuItems = Pointer<ItemPack>(w.menuItems);
                                                    MenuDataSwap2(menuHaveData4.address + 16, menuItems.address + ((int8_t(menuItems->size) + menuHaveData4->fromSlot) << 1) + 14);
                                                    menuHaveData5 = Pointer<HaveItem>(w.menuHaveData);
                                                    menuItems2 = Pointer<ItemPack>(w.menuItems);
                                                    MenuDataSwap2(menuHaveData5.address + 18, menuItems2.address + ((int8_t(menuItems2->size) + menuHaveData5->fromSlot) << 1) + 220);
                                                }
                                            }
                                            else
                                            {
                                                n20 = WhoIsWeaponEquip(n19) * 2728;
                                                n21 = w.menuUserStatus + n20;
                                                weaponHave = Pointer<WeaponHave>(n21 + 20156);
                                                weaponId5 = int16_t(Member(CharaWeapons, weapons[10].weaponId, uint32_t(n21 + 20156)));
                                                MenuDataSwap4(weaponHave, 0x1d9ec54);
                                                Pointer<HaveItem>(w.menuHaveData)->itemId = weaponId5;
                                                weaponHave->weaponId = itemId6;
                                                menuHaveData6 = Pointer<HaveItem>(w.menuHaveData);
                                                if (int16_t(menuHaveData6->itemId) < 257)
                                                {
                                                    InitHaveData(menuHaveData6);
                                                    InitHaveWep(0x1d9ec54);
                                                }
                                            }
                                        }
                                        else
                                        {
                                            attachList = Pointer<AttachList>(w.menuUserStatus + 34044 + (Pointer<HaveItem>(w.menuHaveData)->fromSlot << 5));
                                            itemId7 = int16_t(attachList->itemId);
                                            MenuDataSwap5(attachList, 0x1d9ed4c);
                                            Pointer<HaveItem>(w.menuHaveData)->itemId = itemId7;
                                            attachList->itemId = itemId6;
                                        }
                                    }
                                }
                                else
                                    PersonalBoardItemCancel();
                            }
                            else
                            {
                                fromSlot = menuHaveData3->fromSlot;
                                itemPack2 = Pointer<ItemPack>(w.menuItems + (fromSlot << 1));
                                n22 = itemPack2.address + 2;
                                n23 = itemPack2.address + 8;
                                n24 = fromSlot << 2;
                                activeItemUses2 = int16_t(uint16_t(Pointer<CDngStatusData>(n24 + w.menuUserStatus)->activeItemUses[0]));
                                slotCounts2 = int16_t(itemPack2->slotCounts[0]);
                                if (slotCounts2 < 2)
                                {
                                    n25 = int16_t(itemId6);
                                    if (int16_t(Element(ItemPack, slotItems, uint32_t(n22))) != n25 && n25 >= 132)
                                    {
                                        MenuDataSwap2(n22, n18);
                                        count = int16_t(Pointer<HaveItem>(w.menuHaveData)->count);
                                        if (count <= 0)
                                            count = 0;
                                        Pointer<CDngStatusData>(n24 + w.menuUserStatus)->activeItemUses[0] = count;
                                        Pointer<HaveItem>(w.menuHaveData)->count = activeItemUses2;
                                        Element(ItemPack, slotCounts, uint32_t(n23)) = 1;
                                        break;
                                    }
                                }
                                n26 = int16_t(itemId6);
                                if (int16_t(Element(ItemPack, slotItems, uint32_t(n22))) == n26 && n26 >= 132 && slotCounts2 < 9)
                                {
                                    itemData4 = Pointer<UseItemData>(GetItemData(n26));
                                    word103 = itemData4->word10;
                                    if (word103)
                                    {
                                        if (word103 == 1)
                                        {
                                            MenuDataSwap2(n22, w.menuHaveData + 16);
                                            count2 = int16_t(Pointer<HaveItem>(w.menuHaveData)->count);
                                            if (count2 <= 0)
                                                count2 = 0;
                                            Pointer<CDngStatusData>(n24 + w.menuUserStatus)->activeItemUses[0] = count2;
                                            Pointer<HaveItem>(w.menuHaveData)->count = activeItemUses2;
                                            Element(ItemPack, slotCounts, uint32_t(n23)) = 1;
                                        }
                                    }
                                    else
                                    {
                                        Element(ItemPack, slotCounts, uint32_t(n23))++;
                                        InitHaveData(w.menuHaveData);
                                    }
                                    menuHaveData7 = Pointer<HaveItem>(w.menuHaveData);
                                    if (int16_t(menuHaveData7->itemId) < 81)
                                        InitHaveData(menuHaveData7);
                                }
                            }
                        }
                    }
                    else if (CGamePad_Down(0x1cbc540, 128))
                    {
                        mode3 = int16_t(itemMenuMode().mode);
                        if (mode3 != 1 && mode3 != 3 && mode3 != 4)
                        {
                            if (!mode3)
                            {
                                boardCursor4 = itemMenuMode().boardCursor;
                                menuItems3 = w.menuItems;
                                n27 = menuItems3 + 14;
                                n28 = menuItems3 + 220;
                                itemPack3 = Pointer<ItemPack>(menuItems3 + (boardCursor4 << 1));
                                n29 = itemPack3.address + 2;
                                n30 = itemPack3.address + 8;
                                n31 = boardCursor4 << 2;
                                activeItemUses3 = int16_t(uint16_t(Pointer<CDngStatusData>(n31 + w.menuUserStatus)->activeItemUses[0]));
                                if (int16_t(itemPack3->slotItems[0]) > 0)
                                {
                                    i3 = 0;
                                    for (;;)
                                    {
                                        if (int16_t(Element(ItemPack, slotCounts, uint32_t(n30))) <= 0)
                                        {
                                            if (i3 >= int8_t(Pointer<ItemPack>(w.menuItems)->size))
                                                goto L2;
                                            loopTurned();
                                        }
                                        else
                                            loopTurned();
                                        n32 = i3 << 1;
                                        n33 = n27 + n32;
                                        if (int16_t(Element(ItemPack, items, uint32_t(n33))) < 0)
                                        {
                                            Element(ItemPack, items, uint32_t(n33)) = Element(ItemPack, slotItems, uint32_t(n29));
                                            Element(ItemPack, counts, uint32_t(n28 + n32)) = activeItemUses3;
                                            Pointer<CDngStatusData>(n31 + w.menuUserStatus)->activeItemUses[0] = 0;
                                            Element(ItemPack, slotCounts, uint32_t(n30))--;
                                            if (int16_t(Element(ItemPack, slotCounts, uint32_t(n30))) <= 0)
                                                break;
                                        }
                                        i3++;
                                    }
                                    Element(ItemPack, slotItems, uint32_t(n29)) = 65535;
                                }
                            L2:
                                if (Pointer<CDngStatusData>(w.menuUserStatus)->stockFull)
                                {
                                    DeleteMenuTrushMark();
                                    SetMenuTrushMark(w.menuUserStatus + 17248);
                                }
                                ComMenuSePlay(2);
                            }
                        }
                        else
                        {
                            itemCategory2 = itemMenuMode().itemCategory;
                            if (itemCategory2 != 2)
                            {
                                if (!itemCategory2)
                                {
                                    SeitonItemBoard(w.menuItems);
                                    menuUserStatus2 = Pointer<CDngStatusData>(w.menuUserStatus);
                                    if (menuUserStatus2->stockFull)
                                        SetMenuTrushMark(menuUserStatus2.address + 17248);
                                    ComMenuSePlay(1);
                                }
                            }
                            else
                            {
                                SeitonAttachBoard(w.menuUserStatus + 34044);
                                ComMenuSePlay(1);
                            }
                        }
                    }
                    else if (CGamePad_Down(0x1cbc540, 16))
                    {
                        Member(ItemMenuMainKeyFrame, boardCursor, frame + 0xf0) = itemMenuMode().boardCursor;
                        menuItems4 = w.menuItems;
                        itemPack4 = Pointer<ItemPack>(menuItems4 + 14);
                        mode4 = int16_t(itemMenuMode().mode);
                        if (mode4 != 4)
                        {
                            if (!mode4)
                            {
                                n34 = Member(ItemMenuMainKeyFrame, boardCursor, frame + 0xf0) << 1;
                                itemPack5 = Pointer<ItemPack>(menuItems4 + n34);
                                n35 = itemPack5.address + 2;
                                n36 = itemPack5.address + 8;
                                slotItems2 = int16_t(itemPack5->slotItems[0]);
                                if (slotItems2 < 132)
                                    ComMenuSePlay(2);
                                else
                                {
                                    itemData5 = Pointer<UseItemData>(GetItemData(slotItems2));
                                    if (itemData5->word10 == 2)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        isSameItem = CMenuIconAutoGet_IsSameItem(0x1d9ed80, int16_t(Element(ItemPack, slotItems, uint32_t(n35))));
                                        if (isSameItem > 0)
                                            ComMenuSePlay(1);
                                        else if (itemData5->word10 == 1)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            space = CMenuIconAutoGet_GetSpace(0x1d9ed80);
                                            slotCounts3 = int16_t(Element(ItemPack, slotCounts, uint32_t(n36)));
                                            n37 = slotCounts3 + isSameItem;
                                            if (n37 < 9 && space >= 0)
                                            {
                                                itemId8 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                                                if (itemId8 >= 132 && itemId8 == int16_t(Element(ItemPack, slotItems, uint32_t(n35))) && n37 == 8)
                                                {
                                                    Element(ItemPack, slotCounts, uint32_t(n36)) = slotCounts3 + 1;
                                                    Pointer<HaveItem>(w.menuHaveData)->itemId = 0;
                                                    ComMenuSePlay(1);
                                                }
                                                else
                                                {
                                                    n38 = 0;
                                                    i4 = 0;
                                                    for (;;)
                                                    {
                                                        menuItems5 = Pointer<ItemPack>(w.menuItems);
                                                        if (i4 >= int8_t(menuItems5->size))
                                                            goto L3;
                                                        loopTurned();
                                                        slotItems3 = int16_t(Element(ItemPack, slotItems, uint32_t(n35)));
                                                        if ((slotItems3 < 132 || slotItems3 == int16_t(itemPack4->items[i4 - 7])) && (slotItems3 >= 132 || itemId8 == int16_t(itemPack4->items[i4 - 7])))
                                                            break;
                                                        i4++;
                                                    }
                                                    n39 = i4 / 5;
                                                    fptosi6 = fptosi(asFloat(itemMenuMode().boardListY) + Float(n39 * 40));
                                                    if (fptosi6 >= 120 && fptosi6 < 281)
                                                    {
                                                        n40 = i4 % 5;
                                                        n41 = n40 * 40 + 360;
                                                        n42 = int16_t(*Pointer<uint16_t>(n34 + menuItems5.address + 220));
                                                        if (slotItems3 < 0)
                                                            slotItems3 = itemId8;
                                                        CMenuIconAutoGet_IconMoveTarSet(0x1d9ed80, space, Member(ItemMenuMainKeyFrame, boardCursor, frame + 0xf0), slotItems3, n42, Float(n41), Float(fptosi6));
                                                    }
                                                    else
                                                    {
                                                        if (slotItems3 <= 0)
                                                            Element(ItemPack, slotItems, uint32_t(n35)) = itemId8;
                                                        Element(ItemPack, slotCounts, uint32_t(n36))++;
                                                    }
                                                    itemPack4->items[i4 - 7] = 65535;
                                                    n38 = 1;
                                                L3:
                                                    if (!n38)
                                                    {
                                                        itemId9 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
                                                        if (itemId9 > 0 && itemId9 == int16_t(Element(ItemPack, slotItems, uint32_t(n35))))
                                                        {
                                                            Element(ItemPack, slotCounts, uint32_t(n36))++;
                                                            Pointer<HaveItem>(w.menuHaveData)->itemId = 0;
                                                            n38 = 1;
                                                        }
                                                    }
                                                    if (n38)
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
                            itemCategory3 = itemMenuMode().itemCategory;
                            if (itemCategory3 != 1 && itemCategory3 != 2)
                            {
                                space2 = CMenuIconAutoGet_GetSpace(0x1d9ed80);
                                if (space2 >= 0)
                                {
                                    if (CMenuIconAutoGet_IsMoveIcon(0x1d9ed80))
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        boardCursor5 = itemMenuMode().boardCursor;
                                        boardNowPosItemExist = SearchBoardNowPosItemExist(itemMenuMode().itemCategory, boardCursor5);
                                        if (boardNowPosItemExist < 132)
                                            ComMenuSePlay(2);
                                        else
                                        {
                                            itemData6 = Pointer<UseItemData>(GetItemData(boardNowPosItemExist));
                                            Member(ItemMenuMainKeyFrame, itemData, frame + 0x10c) = itemData6.address;
                                            if (itemData6->word10 == 2)
                                                ComMenuSePlay(2);
                                            else
                                            {
                                                Member(ItemMenuMainKeyFrame, boardSlotValue, frame + 0x110) = int16_t(Pointer<ItemPack>(w.menuItems)->counts[int(itemMenuMode().boardCursor)]);
                                                n43 = 0;
                                                n44 = -1;
                                                i5 = 0;
                                                for (;;)
                                                {
                                                    if (i5 >= 3)
                                                        goto L4;
                                                    loopTurned();
                                                    n45 = i5 << 1;
                                                    slotItems4 = int16_t(Pointer<ItemPack>(n45 + w.menuItems)->slotItems[0]);
                                                    moveIconGole = CMenuIconAutoGet_GetMoveIconGole(0x1d9ed80, i5, slotItems4);
                                                    word104 = Pointer<UseItemData>(Member(ItemMenuMainKeyFrame, itemData, frame + 0x10c))->word10;
                                                    if ((!word104 && slotItems4 == boardNowPosItemExist && int16_t(Pointer<ItemPack>(n45 + w.menuItems)->slotCounts[0]) + moveIconGole < 9) || (word104 == 1 && slotItems4 < 132))
                                                        break;
                                                    if (slotItems4 < 132)
                                                        goto L5;
                                                    i5++;
                                                }
                                                n43 = 1;
                                                goto L4;
                                            L5:
                                                n44 = i5;
                                            L4:
                                                if (!n43 && n44 < 0)
                                                    ComMenuSePlay(2);
                                                else
                                                {
                                                    n46 = 0;
                                                    if (!n43)
                                                    {
                                                        if (n44 >= 0)
                                                            n46 = n44;
                                                    }
                                                    else
                                                    {
                                                        n46 = i5;
                                                        itemData7 = Pointer<UseItemData>(GetItemData(boardNowPosItemExist));
                                                        if (itemData7->word10 == 1 && int16_t(Pointer<ItemPack>(w.menuItems)->slotCounts[i5]) == 1)
                                                        {
                                                            ComMenuSePlay(2);
                                                            break;
                                                        }
                                                    }
                                                    n47 = boardCursor5 / 5;
                                                    fptosi7 = fptosi(asFloat(itemMenuMode().boardListY) + Float(n47 * 40));
                                                    if (fptosi7 >= 120 && fptosi7 < 281)
                                                    {
                                                        n48 = boardCursor5 % 5;
                                                        CMenuIconAutoGet_IconMoveTarSet(0x1d9ed80, space2, n46, boardNowPosItemExist, Member(ItemMenuMainKeyFrame, boardSlotValue, frame + 0x110), Float(n48 * 40 + 374), Float(fptosi7));
                                                    }
                                                    else
                                                    {
                                                        itemPack6 = Pointer<ItemPack>((n46 << 1) + w.menuItems);
                                                        itemPack6->slotCounts[0]++;
                                                    }
                                                    itemPack4->items[boardCursor5 - 7] = 65535;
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
            case 1:
                ToFromSelect(0);
                break;
            case 2:
                toFromSelect = ToFromSelect(0);
                itemMenuMode().stepFrames++;
                if (int(itemMenuMode().stepFrames) >= 17 && toFromSelect)
                {
                    w.menuScreenFade = -1;
                    itemMenuMode().step = 0;
                    itemMenuMode().stepFrames = 0;
                    w.battleMenuFlag = 1;
                }
                break;
            case 3:
                toFromSelect2 = ToFromSelect(1);
                if (!w.itemMenuModelBuilt)
                    w.itemMenuModelBuilt = DngActItemModelBuild(0);
                itemMenuMode().stepFrames++;
                if (int(itemMenuMode().stepFrames) >= 18 && toFromSelect2 && w.itemMenuModelBuilt)
                {
                    ExistItemMenu();
                    w.battleMenuFlag = 0;
                }
                break;
            case 4:
                state = menuWepLevelUp().state;
                menuKind = int16_t(menuWepLevelUp().menuKind);
                if (menuKind != 21 && menuKind != 29 && menuKind != 27 && menuKind != 31 && menuKind != 31 && menuKind != 25 && (menuKind != 23 || int16_t(menuWepLevelUp().useTarget) < 401))
                {
                    if ((menuKind == 13 || menuKind == 15 || (menuKind == 23 && int16_t(menuWepLevelUp().useTarget) < 400) || menuKind == 17) && state == 3)
                    {
                        itemMenuMode().step = 0;
                        CWeaponLevelUp_Initialize(0x1daa8e0);
                    }
                }
                else if (state == 3 && CGamePad_Down(0x1cbc540, 96))
                {
                    itemMenuMode().step = 0;
                    CWeaponLevelUp_SetSnd(0x1daa8e0, int16_t(menuWepLevelUp().soundA), int16_t(menuWepLevelUp().soundB), 7);
                    CWeaponLevelUp_Initialize(0x1daa8e0);
                }
                break;
            case 5:
                if (DebugItemGetKey() == -1)
                    itemMenuMode().step = 0;
                break;
            default:
                if (CGamePad_Down(0x1cbc540, 20480))
                {
                    if (itemMenuMode().dialogChoice)
                        itemMenuMode().dialogChoice = 0;
                    else
                        itemMenuMode().dialogChoice = 1;
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    if (!itemMenuMode().dialogChoice)
                    {
                        itemUseFunc3 = ItemUseFunc(w.menuUserStatus, int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId), int16_t(itemMenuMode().chara), 2, itemMenuMode().equipWeapon);
                        if (uint32_t(itemUseFunc3 - 1) < 2)
                        {
                            Member(ItemMenuMainKeyFrame, gpConstant, frame + 0x1f8) = *Pointer<uint64_t>(0x2a2088);
                            ComMenuSePlay(*Pointer<uint32_t>((itemUseFunc3 << 2) + (frame + 0) + 500));
                        }
                        dialogMessage = int16_t(itemMenuMode().dialogMessage);
                        if (dialogMessage == 2)
                        {
                            f2 = asFloat(*Pointer<uint32_t>(0x2a1ab4));
                            f = 1.0f;
                        }
                        if (dialogMessage == 4)
                        {
                            boardCursor6 = itemMenuMode().boardCursor;
                            f2 = asFloat(*Pointer<uint32_t>(0x2a1abc)) + asFloat(*Pointer<uint32_t>(0x2a1ab8)) * Float(boardCursor6 % 5);
                            f = asFloat(*Pointer<uint32_t>(0x2a1ac0)) - asFloat(*Pointer<uint32_t>(0x2a1ab8)) * Float(int(boardCursor6 / 5 - itemMenuMode().boardScroll));
                        }
                        n49 = menuExCashBuffer().base + (menuExCashBuffer().used << 4);
                        fptosi8 = fptosi(f2);
                        fptosi9 = fptosi(f);
                        CWeaponLevelUp_CureEffect(0x1daa8e0, fptosi8, fptosi9, n49, w.itemMenuTexBlock, 6);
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
                else if (CGamePad_Down(0x1cbc540, 32))
                {
                    itemMenuMode().step = 0;
                    ComMenuSePlay(2);
                }
                break;
            }
        }
        if (Member(ItemMenuMainKeyFrame, oldMode, frame + 0xb0) != int16_t(itemMenuMode().mode) || Member(ItemMenuMainKeyFrame, oldBoardCursor, frame + 0xc0) != itemMenuMode().boardCursor || Member(ItemMenuMainKeyFrame, oldChara, frame + 0xd0) != int16_t(itemMenuMode().chara) || Member(ItemMenuMainKeyFrame, oldItemCategory, frame + 0xe0) != itemMenuMode().itemCategory)
            ComMenuSePlay(0);
        if (CGamePad_Down(0x1cbc540, 15) && int16_t(itemMenuMode().mode) == 1 && Member(ItemMenuMainKeyFrame, oldChara, frame + 0xd0) == int16_t(itemMenuMode().chara))
            ComMenuSePlay(2);
        boardCursor7 = itemMenuMode().boardCursor;
        chara3 = -1;
        Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218) = -1;
        Member(ItemMenuMainKeyFrame, msgArg1, frame + 0x21c) = -1;
        GetCommonItemInfo(int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId));
        itemId10 = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
        if (itemId10 >= 81)
        {
            if (itemId10 == 90)
                Member(ItemMenuMainKeyFrame, msgArg1, frame + 0x21c) = GetWeaponMsgNo2(int16_t(itemMenuMode().attachMsgItem));
            Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218) = GetAttachVolumeForMsg(0x1d9ed4c);
        }
        n50 = frame + 0x1d0;
        mode45Mes = itemModeMes().mode45Mes;
        mode6Mes = asFloat(itemModeMes().mode6Mes);
        *Pointer<Quad>(n50) = *Pointer<Quad>(0x2934e0);
        *Pointer<uint64_t>(n50 + 16) = mode45Mes;
        Member(ItemMenuMainKeyFrame, modeMes[6], uint32_t(n50 + 24)) = mode6Mes.bits;
        mode5 = int16_t(itemMenuMode().mode);
        modeMes = Pointer<ItemMenuMainKeyFrame>(frame + 0)->modeMes[mode5];
        if (uint32_t(mode5) < 6)
        {
            switch (mode5)
            {
            case 0:
                n51 = int16_t(*Pointer<uint16_t>(w.menuItems + (boardCursor7 << 1) + 2));
                if (n51 >= 132)
                    modeMes = n51 + 500;
                break;
            case 1:
                chara3 = int16_t(itemMenuMode().chara);
                break;
            case 2:
                GetNowEquipWeaponDataForMsg(frame + 0x21c, frame + 0x218);
                break;
            case 3:
                break;
            case 4:
                keyMode = Pointer<PersonalBoard>(0x1d9ec10)->keyMode;
                if (keyMode == 2)
                {
                    if (int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId) < 81)
                        modeMes = 190;
                }
                else if (keyMode == 1)
                {
                    tab = Pointer<PersonalBoard>(0x1d9ec10)->tab;
                    if (tab == 2)
                    {
                        attachList2 = Pointer<AttachList>(Pointer<PersonalBoard>(0x1d9ec10)->entries + (itemMenuMode().boardCursor << 5));
                        itemId11 = int16_t(attachList2->itemId);
                        if (itemId11 >= 81)
                        {
                            modeMes = itemId11 + 500;
                            Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218) = GetAttachVolumeForMsg(attachList2);
                            if (int16_t(attachList2->itemId) == 90)
                                Member(ItemMenuMainKeyFrame, msgArg1, frame + 0x21c) = GetWeaponMsgNo2(int16_t(attachList2->weaponId));
                        }
                    }
                    else if (tab != 1)
                    {
                        if (!tab)
                        {
                            items = int16_t(Pointer<ItemPack>(w.menuItems)->items[boardCursor7]);
                            if (items >= 132)
                                modeMes = items + 500;
                        }
                    }
                    else
                    {
                        cursor = Pointer<PersonalBoard>(0x1d9ec10)->cursor;
                        n52 = cursor % 10;
                        weaponHave2 = Pointer<WeaponHave>(w.menuUserStatus + cursor / 10 * 2728 + 17676 + n52 * 248);
                        weaponId6 = int16_t(weaponHave2->weaponId);
                        if (weaponId6 >= 257)
                        {
                            modeMes = GetWeaponMsgNo2(weaponId6) + 500;
                            Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218) = int16_t(weaponHave2->level);
                        }
                    }
                }
                break;
            default:
                itemCategory4 = itemMenuMode().itemCategory;
                if (itemCategory4 != 2)
                {
                    if (itemCategory4 != 1)
                    {
                        if (!itemCategory4)
                        {
                            menuItems6 = Pointer<ItemPack>(w.menuItems);
                            items2 = int16_t(menuItems6->items[int8_t(menuItems6->size) + itemMenuMode().boardCursor]);
                            if (items2 >= 132)
                                modeMes = items2 + 500;
                        }
                    }
                    else
                    {
                        i6 = 0;
                        for (;;)
                        {
                            if (i6 >= 6)
                                goto L6;
                            loopTurned();
                            n53 = w.menuUserStatus + i6 * 2728;
                            charaWeapons = Pointer<CharaWeapons>(n53 + 20156);
                            weaponId7 = int16_t(Member(CharaWeapons, weapons[10].weaponId, uint32_t(n53 + 20156)));
                            if (weaponId7 >= 257)
                                break;
                            i6++;
                        }
                        modeMes = GetWeaponMsgNo2(weaponId7) + 500;
                        Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218) = int16_t(charaWeapons->weapons[0].level);
                    }
                }
                else
                {
                    n54 = w.menuUserStatus + 34044 + (boardCursor7 << 5);
                    attachList3 = Pointer<AttachList>(n54 + 1280);
                    itemId12 = int16_t(Pointer<AttachList>(n54 + 1280)->itemId);
                    if (itemId12 >= 81)
                    {
                        modeMes = itemId12 + 500;
                        if (itemId12 == 90)
                            Member(ItemMenuMainKeyFrame, msgArg1, frame + 0x21c) = GetWeaponMsgNo2(int16_t(attachList3->weaponId));
                        Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218) = GetAttachVolumeForMsg(attachList3);
                    }
                }
                break;
            }
        }
    L6:
        if (modeMes < 0)
            modeMes = 0;
        if (int16_t(itemMenuMode().step) != 5)
        {
            n55 = 0;
            if (commonMenuMes2().mesId != modeMes)
                n55 = 1;
            textVars = commonMenuMes2().textVars[0];
            number = commonMenuMes2().number;
            msgArg1 = Member(ItemMenuMainKeyFrame, msgArg1, frame + 0x21c);
            if (msgArg1 <= 0 || textVars == msgArg1 + 100)
            {
                msgArg2 = Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218);
                if ((msgArg2 < 0 || number == msgArg2) && (chara3 < 0 || textVars == chara3 + 50))
                    goto L7;
            }
            n55 = 1;
        L7:
            if (n55)
            {
                commonMenuMes2().numberSigned = 1;
                commonMenuMes2().numberZero = 0;
                commonMenuMes2().number = Member(ItemMenuMainKeyFrame, msgArg2, frame + 0x218);
                if (msgArg1 > 0)
                    commonMenuMes2().textVars[0] = msgArg1 + 100;
                if (chara3 >= 0)
                    commonMenuMes2().textVars[0] = chara3 + 50;
                commonMenuMes2().mesId = -1;
                ClsMes_MakeMesWin(0x1da2350, modeMes);
            }
        }
        if (!itemMenuMode().weaponFlag)
        {
            mode6 = int16_t(itemMenuMode().mode);
            if (uint32_t(mode6) < 6)
            {
                jumpTable();
                switch (mode6)
                {
                default:
                    n56 = frame + 0x200;
                    mode45Mes2 = asFloat(itemModeHelpMes().mode45Mes);
                    *Pointer<uint64_t>(n56) = *Pointer<uint64_t>(0x293500);
                    *Pointer<uint32_t>(n56 + 8) = mode45Mes2.bits;
                    helpMes = int16_t(Pointer<ItemMenuMainKeyFrame>(frame + 0)->helpMes[mode6]);
                    if (atoraNameMes().mesId != helpMes)
                        ClsMes_MakeMesWin(0x1da52d0, helpMes);
                    break;
                }
            }
        }
    }

    // void ItemMenuModeDraw(): the item menu drawn by its mode.
    DC_FUNCTION(0x2059b0, "ItemMenuModeDraw__Fv", void, ItemMenuModeDraw, ())
    {
        Frame<0xe0> frame;
        World &w = world();
        BtlMenuTexBlockEnter();
        w.statusTexture = CTextureManager_GetTexture2(0x1c75870, 0x29da80, -1);
        int mode = int16_t(itemMenuMode().mode);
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
                CommonMoneyBoardDraw(355, 288, Pointer<CDngStatusData>(w.menuUserStatus)->money, 128);
                DrawTrushItem();
                CMenuIconAutoGet_IconAutoMove(0x1d9ed80);
                CMenuIconAutoGet_IconAutoMoveDraw(0x1d9ed80);
                ItemMenuCharaStatusDraw(58, 180, int16_t(itemMenuMode().chara), 128);
                MenuTextureReload(w.battleMenuReadBlock);
                int n = -1;
                int n2 = -1;
                int n3 = -1;
                int mode2 = int16_t(itemMenuMode().mode);
                if (uint32_t(mode2) < 6)
                {
                    jumpTable();
                    switch (mode2)
                    {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        if (int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize) >= 2)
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
            int n4 = frame + 0x90;
            uint64_t lang45Arg = itemHelpWinArgs().lang45Arg;
            Float lang6Arg = asFloat(itemHelpWinArgs().lang6Arg);
            *Pointer<Quad>(n4) = *Pointer<Quad>(0x293510);
            *Pointer<uint64_t>(n4 + 16) = lang45Arg;
            Member(ItemMenuModeDrawFrame, helpArgs[6], uint32_t(n4 + 24)) = lang6Arg.bits;
            MenuHelpWinDraw(54, 340, asFloat(Pointer<ItemMenuModeDrawFrame>(frame + 0)->helpArgs[w.menuLanguage]), asFloat(*Pointer<uint32_t>(0x2a1af8)), 128);
            atoraNameMes().fitToText = 0;
            atoraNameMes().x = 74;
            atoraNameMes().y = 344;
            atoraNameMes().alpha = 128;
            ClsMes_Step(0x1da52d0);
            ClsMes_DrawMesWin(0x1da52d0);
        }
        MenuTextureReload(w.battleMenuReadBlock);
        if (int16_t(itemMenuMode().step) == 5)
            DebugItemGetDraw();
        int n5 = frame + 0xb0;
        uint64_t mode45Pos = itemModePos().mode45Pos;
        Float mode6Pos = asFloat(itemModePos().mode6Pos);
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x293530);
        *Pointer<uint64_t>(n5 + 16) = mode45Pos;
        *Pointer<uint32_t>(n5 + 24) = mode6Pos.bits;
        int boardCursor = int16_t(uint16_t(itemMenuMode().boardCursor));
        Member(ItemMenuModeDrawFrame, modePos[0], frame + 0xb0) = (boardCursor << 6) + 62;
        Member(ItemMenuModeDrawFrame, modePos[11], frame + 0xc6) = boardCursor * 44 + 126;
        int mode3 = int16_t(itemMenuMode().mode);
        Pointer<ItemMenuModeDrawFrame> itemMenuModeDrawFrame((mode3 << 2) + (frame + 0));
        int modePos = int16_t(itemMenuModeDrawFrame->modePos[0]);
        int modePos2 = int16_t(itemMenuModeDrawFrame->modePos[1]);
        if (mode3 == 4)
        {
            int boardPage = Member(ItemMenuMode, boardPage, 0x1d9ec18);
            if (boardPage != 2)
            {
                if (boardPage == 1)
                {
                    int boardCursor2 = Member(ItemMenuMode, boardCursor, 0x1d9ec1c);
                    int n6 = boardCursor2 % 5;
                    modePos = n6 * 40 + 328;
                    int boardScroll = Member(ItemMenuMode, boardScroll, 0x1d9ec28);
                    int n7 = (boardCursor2 - boardScroll * 5) / 5;
                    modePos2 = n7 * 40 + 124;
                }
            }
            else
            {
                modePos = 534;
                modePos2 = 272;
            }
        }
        int n8 = 42;
        int n9 = 34;
        int n10 = modePos + 23;
        int n11 = modePos2 - 2;
        if (mode3 == 1)
        {
            n9 = 104;
            n8 = 104;
            n10 = modePos + 14;
            n11 = modePos2 - 38;
        }
        int n12 = 0;
        if (int16_t(Member(ItemMenuMode, heldItem, 0x1d9ec50)) >= 81)
            n12 = 2;
        else if (mode3 != 4 && mode3 != 5)
        {
            if (!mode3)
            {
                int boardCursor3 = itemMenuMode().boardCursor;
                if (boardCursor3 >= 0 && int16_t(Pointer<ItemPack>(w.menuItems)->slotItems[boardCursor3]) >= 132)
                    n12 = 1;
            }
        }
        else
        {
            if (SearchBoardNowPosItemExist(itemMenuMode().itemCategory, itemMenuMode().boardCursor) >= 81)
                n12 = 1;
            if (itemMenuMode().boardPage == 2 && int16_t(Member(ItemMenuMode, heldItem, 0x1d9ec50)) < 81)
                n12 = 0;
        }
        int n13 = frame + 0xd0;
        Float offset2 = asFloat(itemCursorOffsets().offset2);
        *Pointer<uint64_t>(n13) = *Pointer<uint64_t>(0x293550);
        *Pointer<uint32_t>(n13 + 8) = offset2.bits;
        Pointer<ItemMenuModeDrawFrame> itemMenuModeDrawFrame2((n12 << 2) + (frame + 0));
        int n14 = (n12 << 5) + 64;
        Float x = asFloat(w.sysCur.x);
        w.sysCur.x = (x + (Float(modePos + int16_t(itemMenuModeDrawFrame2->cursorOffsets[0])) - x) / 4.0f).bits;
        Float y = asFloat(w.sysCur.y);
        w.sysCur.y = (y + (Float(modePos2 + int16_t(itemMenuModeDrawFrame2->cursorOffsets[1])) - y) / 4.0f).bits;
        int n15 = 1;
        if (n14 >= 128)
            n15 = 0;
        int heldItem = int16_t(Member(ItemMenuMode, heldItem, 0x1d9ec50));
        if (heldItem >= 81 && int16_t(itemMenuMode().step) != 6)
        {
            ItemNaviCursor(heldItem);
            Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(int16_t(Member(ItemMenuMode, heldItem, 0x1d9ec50))));
            if (commonItemInfo)
            {
                int kind = int8_t(commonItemInfo->kind);
                if (kind == 2 || !kind)
                    MenuTextureReload(w.menuTexture);
            }
            int fptosi2 = fptosi(asFloat(w.sysCur.x));
            DrawMenuVibeItem(fptosi2, fptosi(asFloat(w.sysCur.y)), 2, -12, 128);
        }
        int step = int16_t(itemMenuMode().step);
        if (step != 6)
        {
            if (step != 3 && step != 2 && step != 1)
            {
                if (step == 5)
                    return;
                if (step == 4)
                    return;
                DrawMenuWaku(Float(n10), Float(n11), n8, n9, 0, w.stayTexture, 128);
                int fptosi3 = fptosi(asFloat(w.sysCur.x));
                DrawMenuObjectVibe(fptosi3, fptosi(asFloat(w.sysCur.y)), n15, n14);
                return;
            }
            int n16 = 0;
            if (step != 3)
            {
                if (step != 2)
                {
                    if (step == 1)
                        n16 = 128;
                }
                else
                    n16 = 128 - (itemMenuMode().stepFrames << 3);
            }
            else
            {
                int stepFrames = itemMenuMode().stepFrames;
                n16 = stepFrames * 5 + 64;
            }
            if (n16 < 0)
                n16 = 0;
            if (n16 >= 129)
                n16 = 128;
            FrameImageDraw(64, n16);
            return;
        }
        Pointer<WeaponHave> equipWeapon(itemMenuMode().equipWeapon);
        int i = 0;
        int weaponHoleNum = GetWeaponHoleNum(int16_t(equipWeapon->weaponId));
        for (int i2 = 0; turn(i2 < weaponHoleNum); i2++)
        {
            if (int16_t(Pointer<AttachList>((i2 << 5) + equipWeapon.address + 40)->itemId) >= 81)
                i++;
        }
        commonMenuMes1().numberZero = 1;
        if (commonMenuMes1().mesId != 188 || commonMenuMes1().numbers[0] != i || commonMenuMes1().numbers[1] != weaponHoleNum)
        {
            for (int i3 = 0; turn(i3 < 10); i3++)
            {
                int n17 = i3 << 2;
                Element(ClsMes, textVars, uint32_t(n17 + 0x1da2270)) = -1;
                Element(ClsMes, numbers, uint32_t(n17 + 0x1da2298)) = 0;
            }
            commonMenuMes1().numberSigned = 0;
            commonMenuMes1().mesId = -1;
            commonMenuMes1().numbers[0] = i;
            commonMenuMes1().numbers[1] = weaponHoleNum;
            ClsMes_MakeMesWin(0x1da0b90, 188);
        }
        int dialogMessage = int16_t(itemMenuMode().dialogMessage);
        if (dialogMessage != 4 && dialogMessage != 2)
            return;
        commonMenuMes1().fitToText = 1;
        MenuTextureReload(commonMenuMes1().fontTexture);
        commonMenuMes1().anchorMode = 0;
        commonMenuMes1().x = 226;
        commonMenuMes1().y = 146;
        ClsMes_Step(0x1da0b90);
        ClsMes_DrawMesWin(0x1da0b90);
        setbilinear(0);
        MenuTextureReload(w.battleMenuReadBlock);
        int n18 = 316 - (weaponHoleNum * 18 + 10);
        DrawWepHole(n18, 90, equipWeapon, 1, 128);
        MenuTextureReload(w.menuTexture);
        DrawWepAttach(n18 + 14, 96, equipWeapon, 1, 128);
        MenuTextureReload(w.battleMenuReadBlock);
        DrawDngYesNoDialog(276, 230, 128);
        int dialogChoice = int16_t(itemMenuMode().dialogChoice);
        int n19 = dialogChoice * 28 + 224;
        DrawMenuWaku(268.0f, Float(n19 - 2), 96, 24, 0, w.stayTexture, 128);
        DrawMenuObjectVibe(242, n19, 0, 64);
    }

    // void ActiveItemDraw(int, int, int): the active items' row drawn.
    DC_FUNCTION(0x2068c0, "ActiveItemDraw__Fiii", void, ActiveItemDraw, (int a0, int a1, int a2))
    {
        Frame<0x100> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x293570);
        MenuTextureReload(w.menuTexture);
        int n = a0 + 14;
        Pointer<IntRect>(frame + 0xd0)->x = 0;
        Member(IntRect, y, frame + 0xd4) = 0;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0xe0)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x50)).bits;
        Pointer<IntRect>(frame + 0xc0)->x = n;
        Member(IntRect, y, frame + 0xc4) = a1 + 1;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0xe0)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x4f)).bits;
        DrawMenu2DSprite(w.statusTexture, frame + 0xc0, frame + 0xd0, a2);
        int menuItems = w.menuItems;
        uint32_t n2 = menuItems + 2;
        int n3 = menuItems + 8;
        for (int i = 0; turn(i < 3); i++)
        {
            int n4 = i << 1;
            int n5 = int16_t(*Pointer<uint16_t>(n2 + n4));
            int n6 = n5 < 132;
            if (!n6)
            {
                if (!n6)
                    n = a0 + 34 + (i << 6);
                int n7 = a1 + 31;
                Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0x128)).bits;
                Member(IntRect, y, frame + 0xf4) = 0;
                Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x2c)).bits;
                Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x2c)).bits;
                Pointer<IntRect>(frame + 0xe0)->x = n;
                Member(IntRect, y, frame + 0xe4) = n7;
                Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x2c)).bits;
                Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x2c)).bits;
                DrawMenu2DSprite(w.statusTexture, frame + 0xe0, frame + 0xf0, a2);
                DrawIconParts(n5, n + 6, n7 + 6, 0, 640, a2, 0);
                int slotCounts = int16_t(Element(ItemPack, slotCounts, uint32_t(n3 + n4)));
                if (slotCounts >= 2)
                    DrawMenuNumber(slotCounts, n + 38, n7 + 30, w.perBrdTexture, frame + 0xb0, 0, a2);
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
        World &w = world();
        if (w.statusTexture)
        {
            MenuTextureReload(w.menuTexture);
            Pointer<IntRect>(frame + 0x260)->x = 0;
            Member(IntRect, y, frame + 0x264) = Float(Float::raw(0x50)).bits;
            Member(IntRect, w, frame + 0x268) = Float(Float::raw(0xfc)).bits;
            Member(IntRect, h, frame + 0x26c) = Float(Float::raw(0x86)).bits;
            Pointer<IntRect>(frame + 0x250)->x = a0;
            Member(IntRect, y, frame + 0x254) = a1 + 1;
            Member(IntRect, w, frame + 0x258) = Float(Float::raw(0xfc)).bits;
            Member(IntRect, h, frame + 0x25c) = Float(Float::raw(0x85)).bits;
            DrawMenu2DSprite(w.statusTexture, frame + 0x250, frame + 0x260, a3);
            Member(ItemMenuCharaStatusFrame, charaOffset, frame + 0x110) = a2 << 2;
            int defense = Pointer<CDngStatusData>(Member(ItemMenuCharaStatusFrame, charaOffset, frame + 0x110) + w.menuUserStatus)->defense[0];
            int n = frame + 0x120;
            *Pointer<Quad>(n) = *Pointer<Quad>(0x293580);
            DrawMenuNumber(defense, a0 + 100, a1 + 36, w.statusTexture, n, 1, a3);
            if (w.menuWeaponModelRead == 2 && a2 < int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize))
            {
                MenuTextureReload(w.menuWeaponModel);
                Pointer<IntRect>(frame + 0x270)->x = a0 + 130;
                Member(IntRect, y, frame + 0x274) = Float(Float::raw(0x5d)).bits;
                Member(IntRect, w, frame + 0x278) = Float(Float::raw(0x76)).bits;
                Member(IntRect, h, frame + 0x27c) = Float(Float::raw(0x3f)).bits;
                MGSetWindowRect2(frame + 0x270);
                MenuPolygonDraw(a3, 0x206ab0);
                MGSetWindowRect();
                Member(SpriteRgba, blue, frame + 0x466) = 128;
                Member(SpriteRgba, green, frame + 0x465) = 128;
                Pointer<SpriteRgba>(frame + 0x464)->red = 128;
                Member(SpriteRgba, blue, frame + 0x462) = 128;
                Member(SpriteRgba, green, frame + 0x461) = 128;
                Pointer<SpriteRgba>(frame + 0x460)->red = 128;
                Member(SpriteRgba, alpha, frame + 0x463) = 0;
                Member(SpriteRgba, alpha, frame + 0x467) = a3;
                MenuTextureReload(w.menuTexture);
                Pointer<IntRect>(frame + 0x290)->x = Float(Float::raw(0x7e)).bits;
                Member(IntRect, y, frame + 0x294) = Float(Float::raw(0xbe)).bits;
                Member(IntRect, w, frame + 0x298) = Float(Float::raw(0x7e)).bits;
                Member(IntRect, h, frame + 0x29c) = Float(Float::raw(0x18)).bits;
                Pointer<IntRect>(frame + 0x280)->x = a0 + 126;
                Member(IntRect, y, frame + 0x284) = a1 + 111;
                Member(IntRect, w, frame + 0x288) = Float(Float::raw(0x7e)).bits;
                Member(IntRect, h, frame + 0x28c) = Float(Float::raw(0x17)).bits;
                int vif1Packet = GetVif1Packet();
                Pointer<StackArgs>(frame + 0)->arg9 = 1;
                int n2 = frame + 0x460;
                int n3 = frame + 0x464;
                set2DSprite7(vif1Packet, w.statusTexture, frame + 0x280, frame + 0x290, n2, n2, n3, n3, *Pointer<uint64_t>(frame + 0));
            }
            MenuTextureReload(w.battleMenuReadBlock);
            CharaStatusMsgDraw(a0 + 110, a1 + 20, a2, 0, a3);
            int menuUserStatus = w.menuUserStatus;
            Pointer<CDngStatusData> dngStatusData((a2 << 1) + menuUserStatus);
            Member(ItemMenuCharaStatusFrame, hp, frame + 0xc0) = int16_t(dngStatusData->hp[0]);
            int hpMax = int16_t(dngStatusData->hpMax[0]);
            if (hpMax <= 0)
                hpMax = 1;
            int weaponSlots = int8_t(Pointer<CDngStatusData>(a2 + menuUserStatus)->weaponSlots[0]);
            Pointer<WeaponHave> weaponHave;
            if (weaponSlots < 0)
                weaponHave = Pointer<WeaponHave>(0x1d9ec54);
            else
                weaponHave = Pointer<WeaponHave>(menuUserStatus + a2 * 2728 + 17676 + weaponSlots * 248);
            Float whp = 0.0f;
            Float f = 0.0f;
            if (weaponHave)
            {
                whp = asFloat(weaponHave->whp);
                f = Float(int16_t(weaponHave->maxWhp));
            }
            if (f < 0.0f)
                f = 1.0f;
            MenuTextureReload(w.menuTexture);
            int n4 = hpMax * 17;
            Member(ItemMenuCharaStatusFrame, hpBarLen, frame + 0xd0) = n4 * 9 / 200;
            Member(ItemMenuCharaStatusFrame, whpBarLen, frame + 0xe8) = fptosi(153.0f * f / 99.0f);
            Pointer<IntRect>(frame + 0x130)->x = Float(Float::raw(0x154)).bits;
            Member(IntRect, y, frame + 0x134) = 0;
            Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x4)).bits;
            Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x10)).bits;
            int n5 = a1 + 65;
            Pointer<IntRect>(frame + 0x2a0)->x = a0 + 34;
            Member(IntRect, y, frame + 0x2a4) = n5;
            Member(IntRect, w, frame + 0x2a8) = Member(ItemMenuCharaStatusFrame, hpBarLen, frame + 0xd0);
            Member(IntRect, h, frame + 0x2ac) = Float(Float::raw(0x10)).bits;
            DrawMenu2DSprite(w.statusTexture, frame + 0x2a0, frame + 0x130, a3);
            Pointer<IntRect>(frame + 0x2c0)->x = Float(Float::raw(0x154)).bits;
            Member(IntRect, y, frame + 0x2c4) = 0;
            Member(IntRect, w, frame + 0x2c8) = Float(Float::raw(0xa)).bits;
            Member(IntRect, h, frame + 0x2cc) = Float(Float::raw(0x10)).bits;
            Pointer<IntRect>(frame + 0x2b0)->x = a0 + 26 + Member(ItemMenuCharaStatusFrame, hpBarLen, frame + 0xd0);
            Member(IntRect, y, frame + 0x2b4) = n5;
            Member(IntRect, w, frame + 0x2b8) = Float(Float::raw(0xa)).bits;
            Member(IntRect, h, frame + 0x2bc) = Float(Float::raw(0x10)).bits;
            DrawMenu2DSprite(w.statusTexture, frame + 0x2b0, frame + 0x2c0, a3);
            int n6 = a1 + 81;
            Pointer<IntRect>(frame + 0x2d0)->x = a0 + 34;
            Member(IntRect, y, frame + 0x2d4) = n6;
            Member(IntRect, w, frame + 0x2d8) = Member(ItemMenuCharaStatusFrame, whpBarLen, frame + 0xe8);
            Member(IntRect, h, frame + 0x2dc) = Float(Float::raw(0x10)).bits;
            DrawMenu2DSprite(w.statusTexture, frame + 0x2d0, frame + 0x130, a3);
            Pointer<IntRect>(frame + 0x2f0)->x = Float(Float::raw(0x158)).bits;
            Member(IntRect, y, frame + 0x2f4) = 0;
            Member(IntRect, w, frame + 0x2f8) = Float(Float::raw(0xa)).bits;
            Member(IntRect, h, frame + 0x2fc) = Float(Float::raw(0x10)).bits;
            Pointer<IntRect>(frame + 0x2e0)->x = a0 + 26 + Member(ItemMenuCharaStatusFrame, whpBarLen, frame + 0xe8);
            Member(IntRect, y, frame + 0x2e4) = n6;
            Member(IntRect, w, frame + 0x2e8) = Float(Float::raw(0xa)).bits;
            Member(IntRect, h, frame + 0x2ec) = Float(Float::raw(0x10)).bits;
            DrawMenu2DSprite(w.statusTexture, frame + 0x2e0, frame + 0x2f0, a3);
            Member(ItemMenuCharaStatusFrame, waterCells, frame + 0xec) = fptosi(asFloat(Pointer<CDngStatusData>(Member(ItemMenuCharaStatusFrame, charaOffset, frame + 0x110) + w.menuUserStatus)->waterMax[0]) / 10.0f);
            int i = a0 + 30;
            int n7 = a1 + 98;
            for (int i2 = 0; turn(i2 < int(Member(ItemMenuCharaStatusFrame, waterCells, frame + 0xec) - 1)); i2++)
            {
                Pointer<IntRect>(frame + 0x310)->x = Float(Float::raw(0x154)).bits;
                Member(IntRect, y, frame + 0x314) = Float(Float::raw(0x10)).bits;
                Member(IntRect, w, frame + 0x318) = Float(Float::raw(0x12)).bits;
                Member(IntRect, h, frame + 0x31c) = Float(Float::raw(0x14)).bits;
                Pointer<IntRect>(frame + 0x300)->x = i;
                Member(IntRect, y, frame + 0x304) = n7 + 2;
                Member(IntRect, w, frame + 0x308) = Float(Float::raw(0x12)).bits;
                Member(IntRect, h, frame + 0x30c) = Float(Float::raw(0x15)).bits;
                DrawMenu2DSprite(w.statusTexture, frame + 0x300, frame + 0x310, a3);
                i += 18;
            }
            Pointer<IntRect>(frame + 0x330)->x = Float(Float::raw(0x166)).bits;
            Member(IntRect, y, frame + 0x334) = Float(Float::raw(0x10)).bits;
            Member(IntRect, w, frame + 0x338) = Float(Float::raw(0x18)).bits;
            Member(IntRect, h, frame + 0x33c) = Float(Float::raw(0x14)).bits;
            Pointer<IntRect>(frame + 0x320)->x = i;
            Member(IntRect, y, frame + 0x324) = n7 + 2;
            Member(IntRect, w, frame + 0x328) = Float(Float::raw(0x18)).bits;
            Member(IntRect, h, frame + 0x32c) = Float(Float::raw(0x15)).bits;
            DrawMenu2DSprite(w.statusTexture, frame + 0x320, frame + 0x330, a3);
            int n8 = a0 + 31;
            int n9 = a1 + 71;
            Float f2 = Float(hpMax);
            Float f3 = Float(int(Member(ItemMenuCharaStatusFrame, hpBarLen, frame + 0xd0) * Member(ItemMenuCharaStatusFrame, hp, frame + 0xc0))) / f2;
            int i3 = 0;
            Float f4 = asFloat(*Pointer<uint32_t>(0x2a1a80)) * f2;
            if (Float(int(Member(ItemMenuCharaStatusFrame, hp, frame + 0xc0))) < f4)
                i3 = 1;
            if (Float(int(Member(ItemMenuCharaStatusFrame, hp, frame + 0xc0))) < asFloat(*Pointer<uint32_t>(0x2a1a38)) * Float(hpMax))
                i3++;
            int gradationColorInfo2 = GetGradationColorInfo2(i3 + 22);
            memcpy(frame + 0x140, gradationColorInfo2, 16);
            Member(SpriteRgba, alpha, frame + 0x14f) = a3;
            Member(SpriteRgba, alpha, frame + 0x14b) = a3;
            Member(SpriteRgba, alpha, frame + 0x147) = a3;
            Member(SpriteRgba, alpha, frame + 0x143) = a3;
            Pointer<IntRect>(frame + 0x340)->x = n8;
            Member(IntRect, y, frame + 0x344) = n9 - 1;
            Member(IntRect, w, frame + 0x348) = fptosi(f3);
            Member(IntRect, h, frame + 0x34c) = Float(Float::raw(0x6)).bits;
            DrawMenuColorGradation(frame + 0x340, gradationColorInfo2, gradationColorInfo2 + 4, gradationColorInfo2 + 8, gradationColorInfo2 + 12);
            int n10 = frame + 0x448;
            *Pointer<uint64_t>(n10) = *Pointer<uint64_t>(0x2a2098);
            Member(ItemMenuCharaStatusFrame, nowMax[0], frame + 0x448) = Member(ItemMenuCharaStatusFrame, hp, frame + 0xc0);
            Member(ItemMenuCharaStatusFrame, nowMax[1], frame + 0x44c) = hpMax;
            DrawStatusNumberNowAndMax(n10, a0 + 60 + Member(ItemMenuCharaStatusFrame, hpBarLen, frame + 0xd0), a1 + 71, 1, a3);
            int motionNo = menuCharaFrame().motionNo;
            int n11;
            if (f3 < f4)
                n11 = 1;
            else
                n11 = 0;
            if (n11 != motionNo)
            {
                menuCharaFrame().motionNo = n11;
                menuCharaFrame().motionFlags = 0;
                menuCharaFrame().motionOverride = Float(-1.0f).bits;
            }
            Float f5 = Float(int(Member(ItemMenuCharaStatusFrame, whpBarLen, frame + 0xe8))) * whp / f;
            memcpy(frame + 0x140, GetGradationColorInfo2(25), 16);
            Member(SpriteRgba, alpha, frame + 0x14f) = a3;
            Member(SpriteRgba, alpha, frame + 0x14b) = a3;
            Member(SpriteRgba, alpha, frame + 0x147) = a3;
            Member(SpriteRgba, alpha, frame + 0x143) = a3;
            Pointer<IntRect>(frame + 0x350)->x = a0 + 31;
            Member(IntRect, y, frame + 0x354) = a1 + 86;
            Member(IntRect, w, frame + 0x358) = fptosi(f5);
            Member(IntRect, h, frame + 0x35c) = Float(Float::raw(0x6)).bits;
            DrawMenuColorGradation(frame + 0x350, frame + 0x140, frame + 0x144, frame + 0x148, frame + 0x14c);
            int n12 = a0 + 60 + Member(ItemMenuCharaStatusFrame, whpBarLen, frame + 0xe8);
            Member(ItemMenuCharaStatusFrame, nowMax[0], frame + 0x448) = GetDispVolumeForFloat(whp);
            Member(ItemMenuCharaStatusFrame, nowMax[1], frame + 0x44c) = fptosi(f);
            DrawStatusNumberNowAndMax(frame + 0x448, n12, a1 + 87, 1, a3);
            int i4 = a0 + 32;
            int n13 = a1 + 96;
            int n14 = fptosi(asFloat(Pointer<CDngStatusData>(Member(ItemMenuCharaStatusFrame, charaOffset, frame + 0x110) + w.menuUserStatus)->water[0])) / 10;
            for (int i5 = 0; turn(i5 < n14); i5++)
            {
                Pointer<IntRect>(frame + 0x370)->x = Float(Float::raw(0x128)).bits;
                Member(IntRect, y, frame + 0x374) = Float(Float::raw(0x2c)).bits;
                Member(IntRect, w, frame + 0x378) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0x37c) = Float(Float::raw(0x14)).bits;
                Pointer<IntRect>(frame + 0x360)->x = i4;
                Member(IntRect, y, frame + 0x364) = n13;
                Member(IntRect, w, frame + 0x368) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0x36c) = Float(Float::raw(0x14)).bits;
                DrawMenu2DSprite(w.statusTexture, frame + 0x360, frame + 0x370, a3);
                i4 += 18;
            }
            int n15 = fptosi(asFloat(Pointer<CDngStatusData>(Member(ItemMenuCharaStatusFrame, charaOffset, frame + 0x110) + w.menuUserStatus)->water[0])) % 10;
            if (n15)
            {
                Pointer<IntRect>(frame + 0x390)->x = ((3 - fptosi(Float(n15) / 2.5f)) << 4) + 296;
                Member(IntRect, y, frame + 0x394) = Float(Float::raw(0x2c)).bits;
                Member(IntRect, w, frame + 0x398) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0x39c) = Float(Float::raw(0x14)).bits;
                Pointer<IntRect>(frame + 0x380)->x = i4;
                Member(IntRect, y, frame + 0x384) = n13;
                Member(IntRect, w, frame + 0x388) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0x38c) = Float(Float::raw(0x14)).bits;
                DrawMenu2DSprite(w.statusTexture, frame + 0x380, frame + 0x390, a3);
            }
            int n16 = a1 - 20;
            Member(ItemMenuCharaStatusFrame, partySize, frame + 0xf0) = int8_t(Pointer<CDngStatusData>(w.menuUserStatus)->partySize);
            int i6 = 0;
            Member(ItemMenuCharaStatusFrame, member, frame + 0x100) = 0;
            int n17 = 0;
            while (turn(int(Member(ItemMenuCharaStatusFrame, partySize, frame + 0xf0)) >= int(Member(ItemMenuCharaStatusFrame, member, frame + 0x100))))
            {
                if (i6 == a2)
                {
                    if (n17)
                    {
                        int n18 = a0 + 16 + a2 * 12;
                        Pointer<IntRect>(frame + 0x3b0)->x = 0;
                        Member(IntRect, y, frame + 0x3b4) = Float(Float::raw(0xd8)).bits;
                        Member(IntRect, w, frame + 0x3b8) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, h, frame + 0x3bc) = Float(Float::raw(0x1c)).bits;
                        Pointer<IntRect>(frame + 0x3a0)->x = n18;
                        Member(IntRect, y, frame + 0x3a4) = n16 - 1;
                        Member(IntRect, w, frame + 0x3a8) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, h, frame + 0x3ac) = Float(Float::raw(0x1b)).bits;
                        DrawMenu2DSprite(w.statusTexture, frame + 0x3a0, frame + 0x3b0, a3);
                        Pointer<IntRect>(frame + 0x3d0)->x = Float(Float::raw(0x20)).bits;
                        Member(IntRect, y, frame + 0x3d4) = Float(Float::raw(0xd8)).bits;
                        Member(IntRect, w, frame + 0x3d8) = Float(Float::raw(0x4a)).bits;
                        Member(IntRect, h, frame + 0x3dc) = Float(Float::raw(0x1c)).bits;
                        Pointer<IntRect>(frame + 0x3c0)->x = n18 + 32;
                        Member(IntRect, y, frame + 0x3c4) = n16 - 1;
                        Member(IntRect, w, frame + 0x3c8) = Float(Float::raw(0x5e)).bits;
                        Member(IntRect, h, frame + 0x3cc) = Float(Float::raw(0x1b)).bits;
                        DrawMenu2DSprite(w.statusTexture, frame + 0x3c0, frame + 0x3d0, a3);
                        Pointer<IntRect>(frame + 0x3f0)->x = Float(Float::raw(0x6a)).bits;
                        Member(IntRect, y, frame + 0x3f4) = Float(Float::raw(0xd8)).bits;
                        Member(IntRect, w, frame + 0x3f8) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, h, frame + 0x3fc) = Float(Float::raw(0x1c)).bits;
                        Pointer<IntRect>(frame + 0x3e0)->x = n18 + 126;
                        Member(IntRect, y, frame + 0x3e4) = n16 - 1;
                        Member(IntRect, w, frame + 0x3e8) = Float(Float::raw(0x20)).bits;
                        Member(IntRect, h, frame + 0x3ec) = Float(Float::raw(0x1b)).bits;
                        DrawMenu2DSprite(w.statusTexture, frame + 0x3e0, frame + 0x3f0, a3);
                    }
                    else
                    {
                        n17 = 1;
                        i6 = Member(ItemMenuCharaStatusFrame, partySize, frame + 0xf0) - 1;
                    }
                }
                else
                {
                    int n19 = n17 * 15;
                    int i7 = i6 * 12 + (a0 + 16 + n19 * 7);
                    n16 = a1 - 20;
                    Member(ItemMenuCharaStatusFrame, texV, frame + 0x46c) = 216;
                    if (!n17)
                    {
                        Member(ItemMenuCharaStatusFrame, texU, frame + 0x468) = 166;
                        i6++;
                    }
                    else
                    {
                        Member(ItemMenuCharaStatusFrame, texU, frame + 0x468) = 138;
                        i6--;
                        if (GetMenuLangFlag() > 0)
                            i7 += 20;
                    }
                    int texV = Member(ItemMenuCharaStatusFrame, texV, frame + 0x46c);
                    Pointer<IntRect>(frame + 0x410)->x = Member(ItemMenuCharaStatusFrame, texU, frame + 0x468);
                    Member(IntRect, y, frame + 0x414) = texV;
                    Member(IntRect, w, frame + 0x418) = Float(Float::raw(0x1c)).bits;
                    Member(IntRect, h, frame + 0x41c) = Float(Float::raw(0x14)).bits;
                    Pointer<IntRect>(frame + 0x400)->x = i7;
                    Member(IntRect, y, frame + 0x404) = n16 + 2;
                    Member(IntRect, w, frame + 0x408) = Float(Float::raw(0x1c)).bits;
                    Member(IntRect, h, frame + 0x40c) = Float(Float::raw(0x13)).bits;
                    DrawMenu2DSprite(w.statusTexture, frame + 0x400, frame + 0x410, a3);
                }
                Member(ItemMenuCharaStatusFrame, member, frame + 0x100)++;
            }
            int weaponId = int16_t(weaponHave->weaponId);
            int n20 = a0 + 22;
            int n21 = a1 + 16;
            RetCTex(weaponId, frame + 0x468, frame + 0x46c);
            int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29d518, -1);
            if (texture2 && weaponId >= 257)
            {
                MenuTextureReload(w.menuTexture);
                WeaponAllValueSet(weaponHave, frame + 0x150, 0);
                int texV2 = Member(ItemMenuCharaStatusFrame, texV, frame + 0x46c);
                Pointer<IntRect>(frame + 0x430)->x = Member(ItemMenuCharaStatusFrame, texU, frame + 0x468);
                Member(IntRect, y, frame + 0x434) = texV2;
                Member(IntRect, w, frame + 0x438) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0x43c) = Float(Float::raw(0x20)).bits;
                Pointer<IntRect>(frame + 0x420)->x = n20;
                Member(IntRect, y, frame + 0x424) = n21;
                Member(IntRect, w, frame + 0x428) = Float(Float::raw(0x20)).bits;
                Member(IntRect, h, frame + 0x42c) = Float(Float::raw(0x20)).bits;
                DrawMenu2DSprite(texture2, frame + 0x420, frame + 0x430, a3);
                DrawMenuNumber(int16_t(Member(WeaponHave, attack, frame + 0x154)), n20 + 32, n21 + 20, w.statusTexture, frame + 0x120, 1, a3);
            }
            MenuTextureReload(commonMenuMes3().fontTexture);
            int n22 = a2 + 194;
            if (commonMenuMes3().mesId != n22)
                ClsMes_MakeMesWin(0x1da3b10, n22);
            int msgLengthCharaName = GetMsgLengthCharaName(a2);
            commonMenuMes3().alpha = a3;
            commonMenuMes3().fitToText = 0;
            int n23 = frame + 0x450;
            int n24 = int16_t(*Pointer<uint16_t>(0x2a20a4));
            int n25 = *Pointer<uint8_t>(0x2a20a6);
            *Pointer<uint32_t>(n23) = *Pointer<uint32_t>(0x2a20a0);
            *Pointer<uint16_t>(n23 + 4) = n24;
            Member(ItemMenuCharaStatusFrame, nameShift[6], uint32_t(n23 + 6)) = n25;
            int n26 = frame + 0x458;
            int n27 = int16_t(*Pointer<uint16_t>(0x2a20ac));
            int n28 = *Pointer<uint8_t>(0x2a20ae);
            *Pointer<uint32_t>(n26) = *Pointer<uint32_t>(0x2a20a8);
            *Pointer<uint16_t>(n26 + 4) = n27;
            Member(ItemMenuCharaStatusFrame, nameOffset[6], uint32_t(n26 + 6)) = n28;
            Pointer<ItemMenuCharaStatusFrame> itemMenuCharaStatusFrame(w.menuLanguage + (frame + 0));
            DrawMenuClsMes(0x1da3b10, int8_t(itemMenuCharaStatusFrame->nameOffset[0]) + (a0 + 90 + a2 * 12 - msgLengthCharaName * int8_t(itemMenuCharaStatusFrame->nameShift[0])), a1 - 18);
        }
    }

    // void DrawEscapeItem(int, int, int): the escape items drawn.
    DC_FUNCTION(0x209cc0, "DrawEscapeItem__Fiii", void, DrawEscapeItem, (int a0, int a1, int a2))
    {
        Frame<0xe0> frame;
        World &w = world();
        int n = frame + 0x60;
        uint64_t lang45Arg = escapeHelpWinArgs().lang45Arg;
        Float lang6Arg = asFloat(escapeHelpWinArgs().lang6Arg);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x293790);
        *Pointer<uint64_t>(n + 16) = lang45Arg;
        Member(DrawEscapeItemFrame, helpScales[6], uint32_t(n + 24)) = lang6Arg.bits;
        MenuHelpWinDraw(a0, a1, asFloat(Pointer<DrawEscapeItemFrame>(frame + 0)->helpScales[w.menuLanguage]), 1.0f, a2);
        int i = a1 + 16;
        MenuTextureReload(w.battleMenuReadBlock);
        if (!w.perBrdTexture)
            w.perBrdTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d530, -1);
        CommonMoneyBoardDraw(a0, a1 - 30, Pointer<CDngStatusData>(w.menuUserStatus)->money, a2);
        int nowItemNum = GetNowItemNum(175, w.menuItems);
        int retCTex = RetCTex(175, frame + 0xd8, frame + 0xdc);
        int n2 = *Pointer<uint32_t>(frame + 0xdc);
        Pointer<IntRect>(frame + 0x90)->x = *Pointer<uint32_t>(frame + 0xd8);
        Member(IntRect, y, frame + 0x94) = n2;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0x80)->x = a0 + 20;
        Member(IntRect, y, frame + 0x84) = i;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x20)).bits;
        DrawMenu2DSprite(retCTex, frame + 0x80, frame + 0x90, a2);
        Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0x60)).bits;
        Member(IntRect, y, frame + 0xb4) = Float(Float::raw(0x58)).bits;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0xa0)->x = a0 + 134;
        Member(IntRect, y, frame + 0xa4) = i + 8;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x10)).bits;
        DrawMenu2DSprite(w.btStatus2Texture, frame + 0xa0, frame + 0xb0, a2);
        int numberKeta = GetNumberKeta(nowItemNum);
        DrawMenuNumber(nowItemNum, a0 + 162 + numberKeta * 6, i + 8, w.stayTexture, 0x292b20, 2, a2);
        int n3 = frame + 0xc8;
        Float lang45Mes = asFloat(escapeHelpMes().lang45Mes);
        int lang6Mes = int16_t(escapeHelpMes().lang6Mes);
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2937b0);
        *Pointer<uint32_t>(n3 + 8) = lang45Mes.bits;
        *Pointer<uint16_t>(n3 + 12) = lang6Mes;
        int n4 = int16_t(*Pointer<uint16_t>((w.menuLanguage << 1) + (frame + 0) + 200));
        if (commonMenuMes1().mesId != n4)
        {
            commonMenuMes1().textVars[0] = 275;
            ClsMes_MakeMesWin(0x1da0b90, n4);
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
        DrawMenuClsMes(0x1da0b90, a0 + 56, i - 16);
    }

    // void ExistItemMenu(): the item menu left: its models and textures freed.
    DC_FUNCTION(0x202c90, "ExistItemMenu__Fv", void, ExistItemMenu, ())
    {
        Frame<0x30> frame;
        World &w = world();
        int n = frame + 0x20;
        Float endMark = asFloat(existItemList().endMark);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2934b8);
        *Pointer<uint32_t>(n + 8) = endMark.bits;
        *Pointer<uint32_t>(frame + 0x20) = w.menuWeaponModel;
        *Pointer<uint32_t>(frame + 0x24) = w.menuTexture;
        MenuTextureDelete(n);
        CTextureManager_CleanUpTextureList(0x1c75870);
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
            int weaponSlots = int8_t(Pointer<CDngStatusData>(i + w.menuUserStatus)->weaponSlots[0]);
            if (weaponSlots < 0 || weaponSlots >= 10)
                EquipDefaultWeapon(i);
            i++;
        }
    }

    // int ItemTrushKey(int *, int *, int): the trash dialog's keys.
    DC_FUNCTION(0x201e30, "ItemTrushKey__FPiPii", int, ItemTrushKey, (int a0, int a1, int a2))
    {
        World &w = world();
        int itemCategory, whatIsKindofItem, itemId, n, itemId2, owner, whoIsWeaponEquip, i, weaponId, n2;
        int i2, defaultWeaponNo, haveWepNo, n3, n4;
        Pointer<AttachList> attachList;
        Pointer<ItemPack> menuItems, menuItems2;
        Pointer<CharaWeapons> charaWeapons;
        Pointer<WeaponData> weaponData;
        itemCategory = itemMenuMode().itemCategory;
        whatIsKindofItem = WhatIsKindofItem(int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId));
        itemId = int16_t(Pointer<HaveItem>(w.menuHaveData)->itemId);
        if (itemCategory == 2)
        {
            if (whatIsKindofItem != 2 && whatIsKindofItem != -1)
                return 0;
            n = w.menuUserStatus + 34044 + (a2 << 5);
            attachList = Pointer<AttachList>(n + 1280);
            itemId2 = int16_t(Pointer<AttachList>(n + 1280)->itemId);
            MenuDataSwap5(attachList, 0x1d9ed4c);
            Pointer<HaveItem>(w.menuHaveData)->itemId = itemId2;
            attachList->itemId = itemId;
            return 1;
        }
        if (itemCategory != 1)
        {
            if (itemCategory)
                return 0;
            if (whatIsKindofItem && whatIsKindofItem != -1)
                return 0;
            menuItems = Pointer<ItemPack>(w.menuItems);
            MenuDataSwap2(menuItems.address + ((int8_t(menuItems->size) + a2) << 1) + 14, 0x1d9ec50);
            menuItems2 = Pointer<ItemPack>(w.menuItems);
            MenuDataSwap2(0x1d9ec52, menuItems2.address + ((int8_t(menuItems2->size) + a2) << 1) + 220);
            return 1;
        }
        if (whatIsKindofItem != 1 && whatIsKindofItem != -1)
            return 0;
        owner = -1;
        whoIsWeaponEquip = WhoIsWeaponEquip(int16_t(itemId));
        if (whoIsWeaponEquip < 0)
        {
            i = 0;
            for (;;)
            {
                if (i >= 6)
                    goto L1;
                loopTurned();
                charaWeapons = Pointer<CharaWeapons>(w.menuUserStatus + i * 2728 + 20156);
                if (charaWeapons)
                {
                    weaponId = int16_t(charaWeapons->weapons[0].weaponId);
                    if (weaponId >= 257)
                        break;
                }
                i++;
            }
            weaponData = Pointer<WeaponData>(GetWeaponData(weaponId));
            owner = int8_t(weaponData->owner);
        }
        else
        {
            charaWeapons = Pointer<CharaWeapons>(w.menuUserStatus + whoIsWeaponEquip * 2728 + 20156);
            if (charaWeapons)
                owner = whoIsWeaponEquip;
        }
    L1:
        n2 = 0;
        for (i2 = 0; turn(i2 < 6); i2++)
        {
            defaultWeaponNo = GetDefaultWeaponNo(i2);
            haveWepNo = int16_t(itemMenuMode().haveWepNo);
            if (haveWepNo == defaultWeaponNo || haveWepNo == defaultWeaponNo + 1)
                n2 = 1;
        }
        n3 = 1;
        if (int(itemMenuMode().word17C) >= 0)
            n3 = 0;
        if (n2)
            n3 = 0;
        if (whoIsWeaponEquip >= 0 && owner != whoIsWeaponEquip && owner >= 0)
            n3 = 0;
        if (!n3)
            return 0;
        n4 = int16_t(*Pointer<uint16_t>(charaWeapons.address));
        MenuDataSwap4(charaWeapons, 0x1d9ec54);
        Pointer<HaveItem>(w.menuHaveData)->itemId = n4;
        *Pointer<uint16_t>(charaWeapons.address) = itemId;
        return 1;
    }

    // int CheckItemThrow(int *, int *): whether the item can be thrown.
    DC_FUNCTION(0x20f4d0, "CheckItemThrow__FPiPi", int, CheckItemThrow, (int a0, int a1))
    {
        World &w = world();
        int i, n, i2, items, i3, n2, weaponId, n3, i4, n4;
        int itemId;
        Pointer<CharaWeapons> charaWeapons;
        i = 0;
        n = w.menuUserStatus + 17248;
        for (i2 = 0; turn(i2 < 3); i2++)
        {
            items = int16_t(Element(CDngStatusData, items, uint32_t(((int8_t(Member(CDngStatusData, packSize, uint32_t(n))) + i2) << 1) + n + 14)));
            if (items >= 132)
            {
                i++;
                if (a0)
                    *Pointer<uint32_t>(a0 + (i2 << 2)) = items;
                if (a1)
                    *Pointer<uint32_t>(a1 + (i2 << 2)) = 0;
            }
        }
        i3 = 0;
        for (;;)
        {
            if (i3 >= 6)
                goto L1;
            loopTurned();
            n2 = w.menuUserStatus + i3 * 2728;
            charaWeapons = Pointer<CharaWeapons>(n2 + 17676);
            weaponId = int16_t(Member(CharaWeapons, weapons[10].weaponId, uint32_t(n2 + 20156)));
            if (weaponId >= 257)
                break;
            i3++;
        }
        i++;
        if (a0)
            *Pointer<uint32_t>(a0 + 12) = weaponId;
        if (a1)
            *Pointer<uint32_t>(a1 + 12) = int16_t(charaWeapons->weapons[10].level);
    L1:
        n3 = w.menuUserStatus + 34044;
        for (i4 = 0; turn(i4 < 3); i4++)
        {
            n4 = i4 << 5;
            itemId = int16_t(Pointer<AttachList>(n4 + n3 + 1280)->itemId);
            if (itemId >= 81)
            {
                i++;
                if (a0)
                    *Pointer<uint32_t>((i4 << 2) + a0 + 16) = itemId;
                if (a1 && itemId >= 91 && itemId < 95)
                    *Pointer<uint32_t>((i4 << 2) + a1 + 16) = int16_t(Pointer<AttachList>(n4 + n3)->values[itemId + 549]);
                if (a1 && itemId == 90)
                    *Pointer<uint32_t>((i4 << 2) + a1 + 16) = int16_t(Member(AttachList, weaponId, uint32_t(n4 + n3 + 1282)));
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
        Pointer<FileSize>(frame + 0xec)->size = 0;
        int n = world().menuUserStatus + 17248;
        if (!n)
            return 1;
        int menuCalcBufAlignment = MenuCalcBufAlignment(a0);
        int menuCalcBufAlignment2 = MenuCalcBufAlignment(menuCalcBufAlignment + 64016);
        StartReadBG();
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return 0;
            loopTurned();
            int n2 = (i << 1) + n;
            int n3 = n2 + 2;
            if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n2 + 2))) >= 132)
            {
                printf(int(0x29f020), menuCalcBufAlignment);
                printf(int(0x29f030), menuCalcBufAlignment2);
                BtGetItemNamePath(frame + 0x60, frame + 0xa0, int16_t(Element(CDngStatusData, slotItems, uint32_t(n3))));
                LoadFileBG(frame + 0x60, menuCalcBufAlignment, frame + 0xec);
                menuCalcBufAlignment += ((((int(Pointer<FileSize>(frame + 0xec)->size) >> 6) + 1) << 6) >> 4) << 4;
                LoadFileBG(frame + 0xa0, menuCalcBufAlignment2, frame + 0xec);
                menuCalcBufAlignment2 += ((((int(Pointer<FileSize>(frame + 0xec)->size) >> 6) + 1) << 6) >> 4) << 4;
            }
            if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n3))) < 132)
                Element(CDngStatusData, slotItems, uint32_t(n3)) = 65535;
            i++;
        }
    }

    // int DngActItemModelBuild(int): the held item's model built; 1 when done.
    DC_FUNCTION(0x22a390, "DngActItemModelBuild__Fi", int, DngActItemModelBuild, (int a0))
    {
        Frame<0xb0> frame;
        World &w = world();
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
        Pointer<CDngStatusData> menuUserStatus(w.menuUserStatus);
        int n = frame + 0xa0;
        Float item2 = asFloat(actItemNoInit().item2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2942c0);
        Member(DngActItemModelBuildFrame, slotItems[2], uint32_t(n + 8)) = item2.bits;
        Member(DngActItemModelBuildFrame, slotItems[0], frame + 0xa0) = int16_t(menuUserStatus->slotItems[0]);
        Member(DngActItemModelBuildFrame, slotItems[1], frame + 0xa4) = int16_t(menuUserStatus->slotItems[1]);
        Member(DngActItemModelBuildFrame, slotItems[2], frame + 0xa8) = int16_t(menuUserStatus->slotItems[2]);
        int i = 0;
        int i2 = 0;
        int data = 0;
        int data2 = 0;
        int size = 0;
        for (;;)
        {
            if (i2 >= 3)
                return 1;
            loopTurned();
            int n2 = i2 << 2;
            int slotItems = Pointer<DngActItemModelBuildFrame>(n2 + (frame + 0))->slotItems[0];
            if (slotItems >= 132)
            {
                int n3 = i << 1;
                Pointer<ReadBGRequest> readBGFile(GetReadBGFile(n3));
                Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(n3 + 1));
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
                    int n4 = n2 + 0x1ec7888;
                    int slotModels = Element(ActiveItem, slotModels, uint32_t(n4));
                    if (slotModels != -1)
                    {
                        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels);
                        Element(ActiveItem, slotModels, uint32_t(n4)) = -1;
                    }
                    int slotModels2 = Element(ActiveItem, slotModels, uint32_t(n4));
                    if (slotModels2 != -1)
                        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels2);
                    Element(ActiveItem, slotModels, uint32_t(n4)) = CMainItemModel_SetCashModel(activeItem().modelMan, slotItems, data, data2, size);
                    Element(ActiveItem, slotFlags, uint32_t(n2 + 0x1ec7898)) = 0;
                    Element(ActiveItem, itemIds, uint32_t(n2 + 0x1ec7878)) = slotItems;
                }
            }
            i2++;
        }
    }

    // void DrawDontSetItemMark(int, int, int, int, int): the can't-set mark drawn.
    DC_FUNCTION(0x22d4c0, "DrawDontSetItemMark__Fiiiii", void, DrawDontSetItemMark, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x60> frame;
        if (a1 < a2 - 31)
            return;
        if (a3 - 1 < a1)
            return;
        Pointer<MenuClipY>(frame + 0x54)->y = a1;
        Pointer<MenuClipHeight>(frame + 0x58)->height = 32;
        Pointer<MenuClipV>(frame + 0x5c)->v = 192;
        MenuTextureClip(frame + 0x54, frame + 0x5c, frame + 0x58, a2, a3);
        int height = Pointer<MenuClipHeight>(frame + 0x58)->height;
        int v = Pointer<MenuClipV>(frame + 0x5c)->v;
        Pointer<IntRect>(frame + 0x40)->x = Float(Float::raw(0x13c)).bits;
        Member(IntRect, y, frame + 0x44) = v;
        Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x4c) = height;
        int y = Pointer<MenuClipY>(frame + 0x54)->y;
        Pointer<IntRect>(frame + 0x30)->x = a0;
        Member(IntRect, y, frame + 0x34) = y;
        Member(IntRect, w, frame + 0x38) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x3c) = height;
        DrawMenu2DSprite(world().perBrdTexture, frame + 0x30, frame + 0x40, a4);
    }

    // int DngActiveItemTextureCopy(): the active items' textures copied to the menu.
    DC_FUNCTION(0x22a5a0, "DngActiveItemTextureCopy__Fv", void, DngActiveItemTextureCopy, ())
    {
        Frame<0x40> frame;
        int n = world().dunStatus + 17248;
        if (!n)
            return;
        int n2 = frame + 0x30;
        int terminator = itemIconName().terminator;
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2942d0);
        *Pointer<uint8_t>(n2 + 8) = terminator;
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            int slotItems = int16_t(Element(CDngStatusData, slotItems, uint32_t((i << 1) + n + 2)));
            if (slotItems >= 132)
            {
                Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(slotItems));
                if (commonItemInfo)
                {
                    int icon = int16_t(commonItemInfo->icon);
                    if (icon >= 0 && icon < 257)
                    {
                        int i2 = icon & 7;
                        if (icon < 0 && i2)
                            i2 -= 8;
                        setItemToReserved(frame + 0x30, i2 << 5, (icon >> 3) << 5, 0x29f040, (i << 5) + 32, 0);
                    }
                }
            }
            i++;
        }
    }

    // int DngActiveWeaponTextureCopy(): the weapons' textures copied to the menu.
    DC_FUNCTION(0x22a6b0, "DngActiveWeaponTextureCopy__Fv", void, DngActiveWeaponTextureCopy, ())
    {
        Frame<0x40> frame;
        World &w = world();
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int chara = int8_t(dunStatus->chara);
        Member(StackArgs, arg13, frame + 0x20) = *Pointer<uint64_t>(0x2a2190);
        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus.address)->weaponSlots[0]);
        int defaultWeaponNo = GetDefaultWeaponNo(chara);
        int n = frame + 0x28;
        Float slot2Pos = asFloat(weaponTexPos().slot2Pos);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2942e0);
        *Pointer<uint32_t>(n + 8) = slot2Pos.bits;
        int n2 = frame + 0x38;
        int n3 = int16_t(*Pointer<uint16_t>(0x2a219c));
        *Pointer<uint32_t>(n2) = *Pointer<uint32_t>(0x2a2198);
        Member(DngActiveWeaponTextureCopyFrame, items[2], uint32_t(n2 + 4)) = n3;
        Member(DngActiveWeaponTextureCopyFrame, items[0], frame + 0x38) = Pointer<WeaponHave>(dunStatus.address + chara * 2728 + 17676 + weaponSlots * 248)->weaponId;
        Member(DngActiveWeaponTextureCopyFrame, items[1], frame + 0x3a) = defaultWeaponNo + 1;
        Member(DngActiveWeaponTextureCopyFrame, items[2], frame + 0x3c) = defaultWeaponNo;
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(int16_t(Pointer<DngActiveWeaponTextureCopyFrame>(frame + 0)->items[i])));
            if (commonItemInfo)
            {
                int icon = int16_t(commonItemInfo->icon);
                int i2 = icon & 7;
                if (icon < 0 && i2)
                    i2 -= 8;
                Pointer<DngActiveWeaponTextureCopyFrame> dngActiveWeaponTextureCopyFrame((i << 2) + (frame + 0));
                setItemToReserved(frame + 0x20, i2 << 5, (icon >> 3) << 5, 0x29f040, int16_t(dngActiveWeaponTextureCopyFrame->slotPos[0]), int16_t(dngActiveWeaponTextureCopyFrame->slotPos[1]));
            }
            i++;
        }
    }

    // ItemMenuModeKey(): it calls CGamePad::Down.
    DC_FUNCTION(0x2063e0, "ItemMenuModeKey__Fv", void, ItemMenuModeKey, ())
    {
        Frame<0x20> frame;
        int n, mode, boardCursor, mode2, categoryCounts, mode3, boardCursor2, mode4, n2, boardCursor3;
        int boardScroll, boardScroll2, n3;
        if (int16_t(itemMenuMode().mode) == 5)
        {
            n = int16_t(*Pointer<uint16_t>((itemMenuMode().itemCategory << 1) + 0x2a2018));
            if (int(itemMenuMode().boardCursor) >= n)
                itemMenuMode().boardCursor = n - 1;
        }
        if (CGamePad_Down(0x1cbc540, 4096))
        {
            mode = int16_t(itemMenuMode().mode);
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
                boardCursor = itemMenuMode().boardCursor;
                if (boardCursor > 0)
                    itemMenuMode().boardCursor = boardCursor - 1;
                if (int(itemMenuMode().boardCursor) < 0)
                    itemMenuMode().boardCursor = 0;
            }
        }
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            mode2 = int16_t(itemMenuMode().mode);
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
                categoryCounts = int16_t(Element(ItemMenuMode, categoryCounts, uint32_t((itemMenuMode().itemCategory << 1) + 0x1d9ebfe)));
                if (int(itemMenuMode().boardCursor) >= categoryCounts)
                    itemMenuMode().boardCursor = categoryCounts - 1;
                if (int(itemMenuMode().boardCursor) >= 0)
                    goto L1;
                itemMenuMode().boardCursor = 0;
                goto L1;
            }
            itemMenuMode().mode = 1;
        }
    L1:
        if (CGamePad_Down(0x1cbc540, 32768))
        {
            mode3 = int16_t(itemMenuMode().mode);
            if (mode3 != 5)
            {
                if (mode3 != 1)
                {
                    if (mode3 != 3)
                    {
                        if (!mode3)
                        {
                            boardCursor2 = itemMenuMode().boardCursor;
                            if (boardCursor2 > 0)
                                itemMenuMode().boardCursor = boardCursor2 - 1;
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
        if (!CGamePad_Down(0x1cbc540, 8192))
            return;
        mode4 = int16_t(itemMenuMode().mode);
        if (mode4 != 1)
        {
            if (mode4 != 3)
            {
                if (mode4 != 2)
                {
                    if (mode4)
                    {
                        if (mode4 == 5)
                        {
                            itemMenuMode().mode = 4;
                            itemMenuMode().boardPage = 1;
                            n2 = itemMenuMode().boardScroll + itemMenuMode().boardCursor;
                            itemMenuMode().boardCursor = n2 * 5;
                        }
                    }
                    else
                    {
                        boardCursor3 = itemMenuMode().boardCursor;
                        if (boardCursor3 < 2)
                            itemMenuMode().boardCursor = boardCursor3 + 1;
                        else
                        {
                            itemMenuMode().mode = 4;
                            itemMenuMode().boardPage = 1;
                            boardScroll = itemMenuMode().boardScroll;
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
            boardScroll2 = itemMenuMode().boardScroll;
            itemMenuMode().boardCursor = boardScroll2 * 5 + 5;
        }
        if (mode4 == 5)
            return;
        if (int16_t(itemMenuMode().mode) != 4)
            return;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x293560);
        if (!(int16_t(itemMenuMode().categoryBits) & (1 << ((itemMenuMode().itemCategory + 1) & 31))))
            return;
        if (!itemMenuMode().weaponFlag)
            return;
        itemMenuMode().boardCursor = Pointer<ItemMenuModeKeyFrame>(frame + 0)->boardCursors[mode4];
        n3 = int16_t(Element(ItemMenuMode, categoryCounts, uint32_t((itemMenuMode().itemCategory << 1) + 0x1d9ebfe))) - 1;
        if (n3 < int(itemMenuMode().boardCursor))
            itemMenuMode().boardCursor = n3;
        itemMenuMode().mode = 5;
    }

    // MenuCharaPolyDraw(): it calls SetNowCharaMotionNo, SetItemMenuColor, CCharacter::Step, CCharacter::ClothStep,
    // CCharacter::Draw, SetItemMenuOldAmbient.
    DC_FUNCTION(0x206ab0, "MenuCharaPolyDraw__Fv", void, MenuCharaPolyDraw, ())
    {
        SetNowCharaMotionNo(int16_t(itemMenuMode().chara));
        SetItemMenuColor(int16_t(itemMenuMode().chara));
        CCharacter_Step(0x1d90480);
        if (!itemMenuMode().chara)
            CCharacter_ClothStep(0x1d90480, 0);
        CCharacter_Draw(0x1d90480);
        SetItemMenuOldAmbient();
    }

    // DrawIconParts(int, int, int, int, int, int, int): it calls GetCommonItemInfo, RetCTex, MenuTextureClip,
    // GetVif1Packet, set2DSprite, DrawMenu2DSprite, DrawAttachNumberOrWeapon.
    DC_FUNCTION(0x22d5a0, "DrawIconParts__Fiiiiiii", void, DrawIconParts, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xd0> frame;
        if (a2 < a3 - 31)
            return;
        if (a4 - 1 < a2)
            return;
        Pointer<MenuClipY>(frame + 0xc0)->y = a2;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return;
        if (int16_t(commonItemInfo->icon) < 0)
            return;
        int retCTex = RetCTex(int16_t(a0), frame + 0xc4, frame + 0xc8);
        if (!retCTex)
            return;
        Pointer<MenuClipHeight>(frame + 0xcc)->height = 32;
        MenuTextureClip(frame + 0xc0, frame + 0xc8, frame + 0xcc, a3, a4);
        int height = Pointer<MenuClipHeight>(frame + 0xcc)->height;
        int v = Pointer<MenuClipV>(frame + 0xc8)->v;
        Pointer<IntRect>(frame + 0x90)->x = *Pointer<uint32_t>(frame + 0xc4);
        Member(IntRect, y, frame + 0x94) = v;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x9c) = height;
        int n = Pointer<MenuClipY>(frame + 0xc0)->y + 1;
        Pointer<IntRect>(frame + 0xa0)->x = a1 + 2;
        Member(IntRect, y, frame + 0xa4) = n;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0xac) = height;
        set2DSprite6(GetVif1Packet(), retCTex, frame + 0xa0, frame + 0x90, 0, 0, 0, ((a5 * 80) >> 7) & 255);
        int height2 = Pointer<MenuClipHeight>(frame + 0xcc)->height;
        int y = Pointer<MenuClipY>(frame + 0xc0)->y;
        Pointer<IntRect>(frame + 0xb0)->x = a1;
        Member(IntRect, y, frame + 0xb4) = y;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0xbc) = height2;
        DrawMenu2DSprite(retCTex, frame + 0xb0, frame + 0x90, a5);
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
