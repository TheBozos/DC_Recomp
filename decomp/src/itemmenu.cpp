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
    DC_ROUTINE(0x202f10, "ItemMenuMainKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x202f6c: goto L202f6c;
        case 0x202f88: goto L202f88;
        case 0x202fb0: goto L202fb0;
        case 0x202fe0: goto L202fe0;
        case 0x203004: goto L203004;
        case 0x203058: goto L203058;
        case 0x203088: goto L203088;
        case 0x2030b0: goto L2030b0;
        case 0x20309c: goto L20309c;
        case 0x2030e0: goto L2030e0;
        case 0x203124: goto L203124;
        case 0x2035e8: goto L2035e8;
        case 0x203154: goto L203154;
        case 0x203168: goto L203168;
        case 0x2031d0: goto L2031d0;
        case 0x20324c: goto L20324c;
        case 0x205368: goto L205368;
        case 0x20339c: goto L20339c;
        case 0x203160: goto L203160;
        case 0x203174: goto L203174;
        case 0x2031dc: goto L2031dc;
        case 0x2031f8: goto L2031f8;
        case 0x203240: goto L203240;
        case 0x2032e0: goto L2032e0;
        case 0x203314: goto L203314;
        case 0x203324: goto L203324;
        case 0x203394: goto L203394;
        case 0x2033b0: goto L2033b0;
        case 0x2033f0: goto L2033f0;
        case 0x203404: goto L203404;
        case 0x203444: goto L203444;
        case 0x203474: goto L203474;
        case 0x203538: goto L203538;
        case 0x203548: goto L203548;
        case 0x20356c: goto L20356c;
        case 0x203578: goto L203578;
        case 0x20358c: goto L20358c;
        case 0x2035a8: goto L2035a8;
        case 0x2035c4: goto L2035c4;
        case 0x2035e0: goto L2035e0;
        case 0x203618: goto L203618;
        case 0x203630: goto L203630;
        case 0x203620: goto L203620;
        case 0x203628: goto L203628;
        case 0x203638: goto L203638;
        case 0x203770: goto L203770;
        case 0x203790: goto L203790;
        case 0x2037c0: goto L2037c0;
        case 0x203af0: goto L203af0;
        case 0x203f70: goto L203f70;
        case 0x204234: goto L204234;
        case 0x204248: goto L204248;
        case 0x204608: goto L204608;
        case 0x2037f8: goto L2037f8;
        case 0x203810: goto L203810;
        case 0x203824: goto L203824;
        case 0x20385c: goto L20385c;
        case 0x203884: goto L203884;
        case 0x2039b8: goto L2039b8;
        case 0x2039f8: goto L2039f8;
        case 0x203a6c: goto L203a6c;
        case 0x203ae8: goto L203ae8;
        case 0x203b04: goto L203b04;
        case 0x203b28: goto L203b28;
        case 0x203b50: goto L203b50;
        case 0x203b9c: goto L203b9c;
        case 0x203bb4: goto L203bb4;
        case 0x203c34: goto L203c34;
        case 0x203c70: goto L203c70;
        case 0x203d8c: goto L203d8c;
        case 0x203dc8: goto L203dc8;
        case 0x203e00: goto L203e00;
        case 0x203e48: goto L203e48;
        case 0x203e90: goto L203e90;
        case 0x203ed8: goto L203ed8;
        case 0x203f28: goto L203f28;
        case 0x203f38: goto L203f38;
        case 0x203f5c: goto L203f5c;
        case 0x203f68: goto L203f68;
        case 0x203fcc: goto L203fcc;
        case 0x20400c: goto L20400c;
        case 0x204024: goto L204024;
        case 0x204048: goto L204048;
        case 0x204068: goto L204068;
        case 0x20407c: goto L20407c;
        case 0x2040b0: goto L2040b0;
        case 0x2040dc: goto L2040dc;
        case 0x204100: goto L204100;
        case 0x20413c: goto L20413c;
        case 0x204174: goto L204174;
        case 0x2041b4: goto L2041b4;
        case 0x2041f4: goto L2041f4;
        case 0x20420c: goto L20420c;
        case 0x204218: goto L204218;
        case 0x20422c: goto L20422c;
        case 0x204240: goto L204240;
        case 0x204288: goto L204288;
        case 0x204298: goto L204298;
        case 0x2042b8: goto L2042b8;
        case 0x2042c4: goto L2042c4;
        case 0x2042d8: goto L2042d8;
        case 0x204380: goto L204380;
        case 0x204394: goto L204394;
        case 0x2043d4: goto L2043d4;
        case 0x2043e4: goto L2043e4;
        case 0x2043f4: goto L2043f4;
        case 0x204400: goto L204400;
        case 0x2044b4: goto L2044b4;
        case 0x2044c4: goto L2044c4;
        case 0x2044e8: goto L2044e8;
        case 0x204544: goto L204544;
        case 0x20455c: goto L20455c;
        case 0x204568: goto L204568;
        case 0x20459c: goto L20459c;
        case 0x2045d0: goto L2045d0;
        case 0x2045ec: goto L2045ec;
        case 0x204600: goto L204600;
        case 0x204620: goto L204620;
        case 0x204650: goto L204650;
        case 0x204664: goto L204664;
        case 0x204680: goto L204680;
        case 0x204694: goto L204694;
        case 0x2046b8: goto L2046b8;
        case 0x2046f8: goto L2046f8;
        case 0x204704: goto L204704;
        case 0x204730: goto L204730;
        case 0x204744: goto L204744;
        case 0x204798: goto L204798;
        case 0x2047ec: goto L2047ec;
        case 0x204818: goto L204818;
        case 0x20482c: goto L20482c;
        case 0x20485c: goto L20485c;
        case 0x204884: goto L204884;
        case 0x204894: goto L204894;
        case 0x2048d0: goto L2048d0;
        case 0x2048ec: goto L2048ec;
        case 0x204960: goto L204960;
        case 0x2049d4: goto L2049d4;
        case 0x204a08: goto L204a08;
        case 0x204a60: goto L204a60;
        case 0x204a7c: goto L204a7c;
        case 0x204a98: goto L204a98;
        case 0x204b30: goto L204b30;
        case 0x204bd0: goto L204bd0;
        case 0x204be0: goto L204be0;
        case 0x204bec: goto L204bec;
        case 0x204c24: goto L204c24;
        case 0x204c40: goto L204c40;
        case 0x204c4c: goto L204c4c;
        case 0x204c68: goto L204c68;
        case 0x204c74: goto L204c74;
        case 0x204c90: goto L204c90;
        case 0x204d00: goto L204d00;
        case 0x204d10: goto L204d10;
        case 0x204d2c: goto L204d2c;
        case 0x204d48: goto L204d48;
        case 0x204d60: goto L204d60;
        case 0x204d84: goto L204d84;
        case 0x204d9c: goto L204d9c;
        case 0x204dc8: goto L204dc8;
        case 0x204e18: goto L204e18;
        case 0x204eb8: goto L204eb8;
        case 0x204f3c: goto L204f3c;
        case 0x204e30: goto L204e30;
        case 0x204fe0: goto L204fe0;
        case 0x204ff4: goto L204ff4;
        case 0x205018: goto L205018;
        case 0x205048: goto L205048;
        case 0x205060: goto L205060;
        case 0x20507c: goto L20507c;
        case 0x205090: goto L205090;
        case 0x2050b4: goto L2050b4;
        case 0x2050d0: goto L2050d0;
        case 0x2050e4: goto L2050e4;
        case 0x205104: goto L205104;
        case 0x205164: goto L205164;
        case 0x20513c: goto L20513c;
        case 0x205210: goto L205210;
        case 0x205244: goto L205244;
        case 0x20529c: goto L20529c;
        case 0x205310: goto L205310;
        case 0x20534c: goto L20534c;
        case 0x205360: goto L205360;
        case 0x205370: goto L205370;
        case 0x2053e0: goto L2053e0;
        case 0x2053f4: goto L2053f4;
        case 0x205430: goto L205430;
        case 0x205458: goto L205458;
        case 0x205490: goto L205490;
        case 0x2054a4: goto L2054a4;
        case 0x20554c: goto L20554c;
        case 0x2055f8: goto L2055f8;
        case 0x2055c8: goto L2055c8;
        case 0x205668: goto L205668;
        case 0x205678: goto L205678;
        case 0x205760: goto L205760;
        case 0x2057a8: goto L2057a8;
        case 0x2057c8: goto L2057c8;
        case 0x2058e8: goto L2058e8;
        case 0x205928: goto L205928;
        case 0x205970: goto L205970;
        default: break;
        }
        call.open(0x220, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[3].ud[0] = sx(world().menuWeaponModelRead);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L20301c;
            }
            if (call.callGuest(8, 0x13ee30, 0x202f6c)) // ReadBGSync
                return;
        L202f6c:
            if (r[2].ud[0] != 0)
                goto L20301c;
            r[2].ud[0] = sx(w.itemMenuWepIconRead);
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x202510, 0x202f88)) // ReadSyncItemMenuWepIcon
                    return;
            L202f88:
                w.itemMenuWepIconRead = 1;
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
            r[5].ud[0] = sx(world().menuWeaponModel);
            if (call.callGuest(8, 0x20e280, 0x202fb0)) // MenuCharaMDSBuild2
                return;
        L202fb0:
            r[2].ud[0] = 1;
            world().menuWeaponModelRead = r[2].uw[0];
            world().menuChara = 0;
        }
        else
        {
            world().menuChara = world().menuChara + 0x1;
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90480;
            if (call.callGuest(8, 0x138530, 0x202fe0)) // CCharacter::Step
                return;
        L202fe0:
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1d90000;
                r[4].ud[0] = 0x1d90480;
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x203004)) // CCharacter::ClothStep
                    return;
            }
        L203004:
            r[2].ud[0] = sx(world().menuChara);
            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 2;
                world().menuWeaponModelRead = r[2].uw[0];
            }
        }
    L20301c:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        DC_MEMBER(ItemMenuMainKeyFrame, oldMode, call.ram, call.sp() + 0xb0) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        DC_MEMBER(ItemMenuMainKeyFrame, oldBoardCursor, call.ram, call.sp() + 0xc0) = itemMenuMode(call.ram).boardCursor;
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
        DC_MEMBER(ItemMenuMainKeyFrame, oldChara, call.ram, call.sp() + 0xd0) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
        DC_MEMBER(ItemMenuMainKeyFrame, oldItemCategory, call.ram, call.sp() + 0xe0) = r[2].uw[0];
        r[3] = {};
        goto L20306c;
        for (;;)
        {
        L203058:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
            DC_ELEMENT(ItemMenuMainKeyFrame, throwA, call.ram, r[2].uw[0] + 0x120) = 0;
            DC_ELEMENT(ItemMenuMainKeyFrame, throwB, call.ram, r[2].uw[0] + 0x170) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L20306c:
            r[2].ud[0] = sd(r[3].ud[0]) < 18 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x203058))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x20f4d0, 0x203088)) // CheckItemThrow
            return;
    L203088:
        r[16] = r[2];
        r[17] = {};
        r[18] = {};
        goto L2030c4;
        for (;;)
        {
        L20309c:
            DC_MEMBER(ItemMenuMainKeyFrame, modeMaxNum, call.ram, call.sp() + 0x210) = 0;
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x210);
            if (call.callGuest(8, 0x232290, 0x2030b0)) // GetNowModeMaxNum
                return;
        L2030b0:
            r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, modeMaxNum, call.ram, call.sp() + 0x210));
            if (r[2].ud[0] != 0)
            {
                r[17].ud[0] = 1;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L2030c4:
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20309c))
                return;
        }
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1d9ed80;
        if (call.callGuest(8, 0x2380b0, 0x2030e0)) // CMenuIconAutoGet::IsMoveIcon
            return;
    L2030e0:
        if (r[2].ud[0] == 0)
        {
            if (r[16].ud[0] == 0)
            {
                if (r[17].ud[0] == 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, world().menuHaveData)));
                    r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1da0000;
                        itemMenuMode(call.ram).weaponFlag = static_cast<uint16_t>(0);
                        r[2].ud[0] = sx(world().menuUserStatus);
                        DC_FIELD(CDngStatusData, stockFull, call.ram, r[2].uw[0]) = 0;
                        if (call.callGuest(8, 0x22e710, 0x203124)) // DeleteMenuTrushMark
                            return;
                    }
                }
            }
        }
    L203124:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).step));
        r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29db10;
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x2035e8: goto L2035e8;
                case 0x203154: goto L203154;
                case 0x203168: goto L203168;
                case 0x2031d0: goto L2031d0;
                case 0x20324c: goto L20324c;
                case 0x205368: goto L205368;
                case 0x20339c: goto L20339c;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L203154:
            r[4] = {};
            if (call.callGuest(8, 0x1f6f60, 0x203160)) // ToFromSelect
                return;
        L203160:
            goto L205384;
        L203168:
            r[4] = {};
            if (call.callGuest(8, 0x1f6f60, 0x203174)) // ToFromSelect
                return;
        L203174:
            r[16] = r[2];
            r[1].ud[0] = 0x1da0000;
            r[1].ud[0] = 0x1da0000;
            itemMenuMode(call.ram).stepFrames = itemMenuMode(call.ram).stepFrames + 0x1;
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sd(sx(itemMenuMode(call.ram).stepFrames)) < 17 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                if (r[16].ud[0] != 0)
                {
                    w.menuScreenFade = 0xffffffff;
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).stepFrames = 0;
                    r[2].ud[0] = 1;
                    world().battleMenuFlag = r[2].uw[0];
                    goto L205384;
                L2031d0:
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x1f6f60, 0x2031dc)) // ToFromSelect
                        return;
                L2031dc:
                    r[16] = r[2];
                    r[2].ud[0] = sx(w.itemMenuModelBuilt);
                    if (r[2].ud[0] == 0)
                    {
                        r[4] = {};
                        if (call.callGuest(8, 0x22a390, 0x2031f8)) // DngActItemModelBuild
                            return;
                    L2031f8:
                        w.itemMenuModelBuilt = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1da0000;
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).stepFrames = itemMenuMode(call.ram).stepFrames + 0x1;
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(itemMenuMode(call.ram).stepFrames);
                    r[1].ud[0] = sd(r[2].ud[0]) < 18 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        if (r[16].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(w.itemMenuModelBuilt);
                            if (r[2].ud[0] != 0)
                            {
                                if (call.callGuest(8, 0x202c90, 0x203240)) // ExistItemMenu
                                    return;
                            L203240:
                                world().battleMenuFlag = 0;
                                goto L205384;
                            L20324c:
                                r[1].ud[0] = 0x1db0000;
                                r[3].ud[0] = sx(menuWepLevelUp(call.ram).state);
                                r[1].ud[0] = 0x1db0000;
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).menuKind));
                                r[2].ud[0] = 0x15;
                                if (r[4].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x1d;
                                    if (r[4].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x1b;
                                        if (r[4].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0x1f;
                                            if (r[4].ud[0] != r[2].ud[0])
                                            {
                                                if (r[4].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0x19;
                                                    if (r[4].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x17;
                                                        if (r[4].ud[0] != r[2].ud[0])
                                                            goto L20332c;
                                                        r[1].ud[0] = 0x1db0000;
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).useTarget));
                                                        r[1].ud[0] = sd(r[2].ud[0]) < 401 ? 1 : 0;
                                                        if (r[1].ud[0] != 0)
                                                            goto L20332c;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x60;
                                    if (call.callGuest(8, 0x12b870, 0x2032e0)) // CGamePad::Down
                                        return;
                                L2032e0:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1da0000;
                                        itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                        r[1].ud[0] = 0x1db0000;
                                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).soundA));
                                        r[1].ud[0] = 0x1db0000;
                                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).soundB));
                                        r[2].ud[0] = 0x1db0000;
                                        r[4].ud[0] = 0x1daa8e0;
                                        r[7].ud[0] = 7;
                                        if (call.callGuest(8, 0x236eb0, 0x203314)) // CWeaponLevelUp::SetSnd
                                            return;
                                    L203314:
                                        r[2].ud[0] = 0x1db0000;
                                        r[4].ud[0] = 0x1daa8e0;
                                        if (call.callGuest(8, 0x2361f0, 0x203324)) // CWeaponLevelUp::Initialize
                                            return;
                                    L203324:
                                        goto L205384;
                                    L20332c:
                                        r[2].ud[0] = 0xd;
                                        if (r[4].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0xf;
                                            if (r[4].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 0x17;
                                                if (r[4].ud[0] != r[2].ud[0])
                                                    goto L203364;
                                                r[1].ud[0] = 0x1db0000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).useTarget));
                                                r[2].ud[0] = sd(r[2].ud[0]) < 400 ? 1 : 0;
                                                if (r[2].ud[0] == 0)
                                                {
                                                L203364:
                                                    r[2].ud[0] = 0x11;
                                                    if (r[4].ud[0] != r[2].ud[0])
                                                        goto L205384;
                                                }
                                            }
                                        }
                                        r[2].ud[0] = 3;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[1].ud[0] = 0x1da0000;
                                            itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                            r[2].ud[0] = 0x1db0000;
                                            r[4].ud[0] = 0x1daa8e0;
                                            if (call.callGuest(8, 0x2361f0, 0x203394)) // CWeaponLevelUp::Initialize
                                                return;
                                        L203394:
                                            goto L205384;
                                        L20339c:
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x5000;
                                            if (call.callGuest(8, 0x12b870, 0x2033b0)) // CGamePad::Down
                                                return;
                                        L2033b0:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogChoice));
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(0);
                                                }
                                                else
                                                {
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x1da0000;
                                                    itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(r[2].uw[0]);
                                                }
                                                r[4] = {};
                                                if (call.callGuest(8, 0x22cef0, 0x2033f0)) // ComMenuSePlay
                                                    return;
                                            }
                                        L2033f0:
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x40;
                                            if (call.callGuest(8, 0x12b870, 0x203404)) // CGamePad::Down
                                                return;
                                        L203404:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogChoice));
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[8].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                    r[4].ud[0] = sx(world().menuUserStatus);
                                                    r[7].ud[0] = 2;
                                                    if (call.callGuest(8, 0x20c3e0, 0x203444)) // ItemUseFunc
                                                        return;
                                                L203444:
                                                    r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                                                    r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
                                                    if (r[1].ud[0] != 0)
                                                    {
                                                        r[3].ud[0] = dword(call, call.gpRelative(-0x7768));
                                                        DC_MEMBER(ItemMenuMainKeyFrame, gpConstant, call.ram, call.sp() + 0x1f8) = r[3].ud[0];
                                                        r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x1f4));
                                                        if (call.callGuest(8, 0x22cef0, 0x203474)) // ComMenuSePlay
                                                            return;
                                                    }
                                                L203474:
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogMessage));
                                                    r[2].ud[0] = 2;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        f[20] = gpWord(call, -0x7d3c);
                                                        r[2].ud[0] = 0x3f800000;
                                                        f[21] = r[2].uw[0];
                                                    }
                                                    r[2].ud[0] = 4;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[6].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                        r[3].ud[0] = 5;
                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                        r[2].ud[0] = call.ctx->hi;
                                                        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d38), bozo::ps2f::fromInt(r[2].uw[0]));
                                                        f[0] = gpWord(call, -0x7d34);
                                                        f[20] = bozo::fadd(call.ctx, f[0], f[1]);
                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                        if (r[3].ud[0] == 0)
                                                        {
                                                            call.ctx->pc = 0x2034e4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                        }
                                                        r[3].ud[0] = call.ctx->lo;
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = sx(r[3].uw[0] - itemMenuMode(call.ram).boardScroll);
                                                        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d38), bozo::ps2f::fromInt(r[2].uw[0]));
                                                        f[0] = gpWord(call, -0x7d30);
                                                        f[21] = bozo::fsub(call.ctx, f[0], f[1]);
                                                    }
                                                    r[1].ud[0] = 0x1d90000;
                                                    r[3].ud[0] = sx(menuExCashBuffer(call.ram).used << 4);
                                                    r[1].ud[0] = 0x1d90000;
                                                    r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
                                                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    f[12] = f[20];
                                                    if (call.callGuest(8, 0x1110b0, 0x203538)) // fptosi
                                                        return;
                                                L203538:
                                                    r[16] = r[2];
                                                    f[12] = f[21];
                                                    if (call.callGuest(8, 0x1110b0, 0x203548)) // fptosi
                                                        return;
                                                L203548:
                                                    r[3].ud[0] = 0x1db0000;
                                                    r[4].ud[0] = 0x1daa8e0;
                                                    r[5] = r[16];
                                                    r[6] = r[2];
                                                    r[7] = r[17];
                                                    r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                    r[9].ud[0] = 6;
                                                    if (call.callGuest(8, 0x236d90, 0x20356c)) // CWeaponLevelUp::CureEffect
                                                        return;
                                                L20356c:
                                                    r[4].ud[0] = sx(world().menuHaveData);
                                                    if (call.callGuest(8, 0x22e440, 0x203578)) // InitHaveData
                                                        return;
                                                L203578:
                                                    r[1].ud[0] = 0x1da0000;
                                                    itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                                    r[4].ud[0] = 0x18;
                                                    if (call.callGuest(8, 0x22cef0, 0x20358c)) // ComMenuSePlay
                                                        return;
                                                L20358c:
                                                    goto L205384;
                                                }
                                                r[1].ud[0] = 0x1da0000;
                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                                r[4].ud[0] = 2;
                                                if (call.callGuest(8, 0x22cef0, 0x2035a8)) // ComMenuSePlay
                                                    return;
                                            L2035a8:
                                                goto L205384;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x20;
                                            if (call.callGuest(8, 0x12b870, 0x2035c4)) // CGamePad::Down
                                                return;
                                        L2035c4:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                                r[4].ud[0] = 2;
                                                if (call.callGuest(8, 0x22cef0, 0x2035e0)) // ComMenuSePlay
                                                    return;
                                            L2035e0:
                                                goto L205384;
                                            L2035e8:
                                                r[1].ud[0] = 0x1da0000;
                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
                                                if (r[1].ud[0] != 0)
                                                {
                                                    r[2].ud[0] = 0x2a0000;
                                                    r[3].ud[0] = 0x29daf0;
                                                    r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
                                                    {
                                                        const uint32_t target = r[2].uw[0];
                                                        if (call.checkpoint(8, target))
                                                            return;
                                                        if (call.jump(target))
                                                            return;
                                                        switch (target)
                                                        {
                                                        case 0x203618: goto L203618;
                                                        case 0x203630: goto L203630;
                                                        case 0x203620: goto L203620;
                                                        default: break;
                                                        }
                                                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                                        return;
                                                    }
                                                L203618:
                                                    if (call.callGuest(8, 0x202d50, 0x203620)) // ChangeMenuChara
                                                        return;
                                                L203620:
                                                    if (call.callGuest(8, 0x2063e0, 0x203628)) // ItemMenuModeKey
                                                        return;
                                                L203628:
                                                    goto L203738;
                                                L203630:
                                                    if (call.callGuest(8, 0x22ef60, 0x203638)) // PersonalBoardKey
                                                        return;
                                                L203638:
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[4].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                    r[3].ud[0] = 5;
                                                    bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                                                    if (r[3].ud[0] == 0)
                                                    {
                                                        call.ctx->pc = 0x203650; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                    }
                                                    r[4].ud[0] = call.ctx->lo;
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[3].ud[0] = sx(itemMenuMode(call.ram).boardScroll);
                                                    r[5].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
                                                        if (r[1].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).mode = static_cast<uint16_t>(0);
                                                            r[2].ud[0] = 2;
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                                                        }
                                                        else
                                                        {
                                                            r[2].ud[0] = 1;
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
                                                        }
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[6].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                        r[2].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = sx(0x1d9ebfeu + (r[6].uw[0] << 1));
                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemMenuMode, categoryCounts, call.ram, r[2].uw[0])));
                                                        r[3].ud[0] = sx(1u << ((r[6].uw[0] + 0x1) & 31));
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).categoryBits));
                                                        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).mode = static_cast<uint16_t>(5);
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).boardCursor = r[5].uw[0];
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = sx(r[4].uw[0] - 0x1);
                                                                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                                                                }
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                if (sd(r[2].ud[0]) <= 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).boardCursor = 0;
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            L203738:
                                                r[2].ud[0] = sd(sx(world().menuWeaponModelRead)) < 2 ? 1 : 0;
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[1].ud[0] = 0x1db0000;
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).mode));
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x40;
                                                        if (call.callGuest(8, 0x12b870, 0x203770)) // CGamePad::Down
                                                            return;
                                                    L203770:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[16].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            if (call.callGuest(8, 0x1d0dd0, 0x203790)) // GetCommonItemInfo
                                                                return;
                                                        L203790:
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                            r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
                                                            if (r[1].ud[0] == 0)
                                                                goto L205384;
                                                            r[3].ud[0] = 0x2a0000;
                                                            r[4].ud[0] = 0x29dad0;
                                                            r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
                                                            {
                                                                const uint32_t target = r[3].uw[0];
                                                                if (call.checkpoint(8, target))
                                                                    return;
                                                                if (call.jump(target))
                                                                    return;
                                                                switch (target)
                                                                {
                                                                case 0x2037c0: goto L2037c0;
                                                                case 0x203af0: goto L203af0;
                                                                case 0x203f70: goto L203f70;
                                                                case 0x204234: goto L204234;
                                                                case 0x204248: goto L204248;
                                                                case 0x204608: goto L204608;
                                                                default: break;
                                                                }
                                                                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                                                return;
                                                            }
                                                        L2037c0:
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                                                                if (r[2].ud[0] != 0)
                                                                    goto L2037ec;
                                                            }
                                                            r[2].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                            L2037ec:
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x2037f8)) // ComMenuSePlay
                                                                    return;
                                                            L2037f8:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = 0x1d9ed80;
                                                            if (call.callGuest(8, 0x2380b0, 0x203810)) // CMenuIconAutoGet::IsMoveIcon
                                                                return;
                                                        L203810:
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x203824)) // ComMenuSePlay
                                                                    return;
                                                            L203824:
                                                                goto L205384;
                                                            }
                                                            r[3].ud[0] = sx(r[16].uw[0] << 1);
                                                            r[2].ud[0] = sx(world().menuItems + r[3].uw[0]);
                                                            r[17].ud[0] = sx(r[2].uw[0] + 0x2);
                                                            r[18].ud[0] = sx(r[2].uw[0] + 0x8);
                                                            r[19] = {};
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[2].uw[0] + 0x2)));
                                                            r[2].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                if (call.callGuest(8, 0x1d0e80, 0x20385c)) // GetItemData
                                                                    return;
                                                            L20385c:
                                                                r[19] = r[2];
                                                            }
                                                            r[5] = {};
                                                            r[2] = {};
                                                            r[3].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                            r[3].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                            if (r[3].ud[0] == 0)
                                                            {
                                                                if (call.callGuest(8, 0x1d0e80, 0x203884)) // GetItemData
                                                                    return;
                                                            L203884:
                                                                r[5].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[2].uw[0]));
                                                            }
                                                            r[6] = {};
                                                            r[7] = {};
                                                            r[8] = {};
                                                            if (r[5].ud[0] != 0)
                                                            {
                                                                r[3].ud[0] = 1;
                                                                if (r[5].ud[0] != r[3].ud[0])
                                                                {
                                                                    r[2].ud[0] = 2;
                                                                    if (r[5].ud[0] == r[2].ud[0])
                                                                        goto L2039a4;
                                                                    goto L2039a4;
                                                                }
                                                                if (r[19].ud[0] == 0)
                                                                {
                                                                    r[7] = r[3];
                                                                    goto L2039a4;
                                                                }
                                                                r[2].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[19].uw[0]));
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    if (r[2].ud[0] != r[3].ud[0])
                                                                    {
                                                                        goto L2039a4;
                                                                    }
                                                                    r[7] = r[3];
                                                                    goto L2039a4;
                                                                }
                                                                r[7] = r[3];
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                                                                if (r[2].ud[0] != 0)
                                                                    goto L2039a4;
                                                                r[7] = {};
                                                            }
                                                            else
                                                            {
                                                                if (r[19].ud[0] == 0)
                                                                {
                                                                    r[7].ud[0] = 1;
                                                                    goto L2039a4;
                                                                }
                                                                r[7].ud[0] = 1;
                                                                r[3].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[19].uw[0]));
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0])));
                                                                    r[3].ud[0] = sx(world().menuHaveData);
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                                    if (r[4].ud[0] == r[3].ud[0])
                                                                    {
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                        r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                                                                        if (r[1].ud[0] != 0)
                                                                        {
                                                                            r[6] = r[7];
                                                                            goto L2039a4;
                                                                        }
                                                                        r[7] = {};
                                                                        goto L2039a4;
                                                                    }
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[8] = r[7];
                                                                        goto L2039a4;
                                                                    }
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[7] = {};
                                                                    }
                                                                }
                                                            }
                                                        L2039a4:
                                                            if (r[7].ud[0] == 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x2039b8)) // ComMenuSePlay
                                                                    return;
                                                            L2039b8:
                                                                goto L205384;
                                                            }
                                                            if (r[6].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = 1;
                                                                    DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                }
                                                                else
                                                                {
                                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                    DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                }
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                if (call.callGuest(8, 0x22e440, 0x2039f8)) // InitHaveData
                                                                    return;
                                                            L2039f8:
                                                            }
                                                            else
                                                            {
                                                                if (r[8].ud[0] != 0)
                                                                {
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0])));
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                    DC_FIELD(HaveItem, source, call.ram, world().menuHaveData) = 0;
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[16].uw[0];
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                    DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0] - 0x1);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                    if (sd(r[2].ud[0]) > 0)
                                                                        goto L203adc;
                                                                    r[2].ud[0] = sx(0xffffffff);
                                                                    DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                    DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
                                                                    goto L203adc;
                                                                }
                                                                if (r[7].ud[0] != 0)
                                                                {
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    r[4] = r[17];
                                                                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                                                    if (call.callGuest(8, 0x22e4e0, 0x203a6c)) // MenuDataSwap
                                                                        return;
                                                                L203a6c:
                                                                    r[4].ud[0] = sx(((r[16].uw[0] << 2) + world().menuUserStatus) + 0xb1c);
                                                                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                                                    r[3].ud[0] = sx(DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]));
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                                    DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) = r[2].uw[0];
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0])));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[2].ud[0] = 1;
                                                                        DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                    }
                                                                    else
                                                                    {
                                                                        DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
                                                                    }
                                                                    r[3].ud[0] = sx(world().menuHaveData);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        DC_FIELD(HaveItem, source, call.ram, r[3].uw[0]) = 0;
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[16].uw[0];
                                                                    }
                                                                }
                                                            }
                                                        L203adc:
                                                            r[4].ud[0] = 1;
                                                            if (call.callGuest(8, 0x22cef0, 0x203ae8)) // ComMenuSePlay
                                                                return;
                                                        L203ae8:
                                                            goto L205384;
                                                        L203af0:
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x203b04)) // ComMenuSePlay
                                                                    return;
                                                            L203b04:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemInfo, kind, call.ram, r[2].uw[0])));
                                                            r[7].ud[0] = 1;
                                                            if (r[2].ud[0] != r[7].ud[0])
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x203b28)) // ComMenuSePlay
                                                                    return;
                                                            L203b28:
                                                                goto L205384;
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[4].ud[0] = sx(world().menuUserStatus);
                                                            r[8] = {};
                                                            if (call.callGuest(8, 0x20c3e0, 0x203b50)) // ItemUseFunc
                                                                return;
                                                        L203b50:
                                                            r[3].ud[0] = 0x290000;
                                                            r[3].ud[0] = 0x2934d0;
                                                            r[4].ud[0] = sx(call.sp() + 0x1c0);
                                                            lq(call.ram, r[3].uw[0], &r[3]);
                                                            sq(call.ram, r[4].uw[0], &r[3]);
                                                            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                                                                r[18].ud[0] = sx(DC_ELEMENT(ItemMenuMainKeyFrame, useSounds, call.ram, r[2].uw[0] + 0x1c0));
                                                            }
                                                            else
                                                            {
                                                                r[18].ud[0] = 2;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (r[18].ud[0] == r[4].ud[0])
                                                            {
                                                                if (call.callGuest(8, 0x22cef0, 0x203b9c)) // ComMenuSePlay
                                                                    return;
                                                            L203b9c:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            if (call.callGuest(8, 0x1d0e80, 0x203bb4)) // GetItemData
                                                                return;
                                                        L203bb4:
                                                            r[16] = r[2];
                                                            r[17].ud[0] = sx(0xffffffff);
                                                            if (sd(r[18].ud[0]) <= 0)
                                                                goto L205384;
                                                            r[3].ud[0] = sx(DC_FIELD(UseItemData, effects, call.ram, r[16].uw[0]));
                                                            r[2].ud[0] = r[3].ud[0] & 0x80;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, kind, call.ram, r[16].uw[0])));
                                                                r[2].ud[0] = r[2].ud[0] & 0x4;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 5;
                                                                    r[2].ud[0] = 0xffffffffc0a00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0400000ull;
                                                                    f[21] = r[2].uw[0];
                                                                }
                                                            }
                                                            r[2].ud[0] = r[3].ud[0] & 0x40;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, kind, call.ram, r[16].uw[0])));
                                                                r[2].ud[0] = r[2].ud[0] & 0x4;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 4;
                                                                    r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                    f[21] = r[2].uw[0];
                                                                    r[4].ud[0] = 0x13;
                                                                    if (call.callGuest(8, 0x22cef0, 0x203c34)) // ComMenuSePlay
                                                                        return;
                                                                }
                                                            }
                                                        L203c34:
                                                            r[2].ud[0] = sx(DC_FIELD(UseItemData, effects, call.ram, r[16].uw[0])) & 0x20;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, kind, call.ram, r[16].uw[0])));
                                                                r[2].ud[0] = r[2].ud[0] & 0x20;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 8;
                                                                    r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                    f[21] = r[2].uw[0];
                                                                    if (call.callGuest(8, 0x20c3d0, 0x203c70)) // GetMenuItemUseVolume
                                                                        return;
                                                                L203c70:
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                    r[1].ud[0] = 0x1db0000;
                                                                    menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                    r[1].ud[0] = 0x1db0000;
                                                                    menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                                }
                                                            }
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, kind, call.ram, r[16].uw[0])));
                                                            r[2].ud[0] = r[2].ud[0] & 0x1;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[3].ud[0] = sx(DC_FIELD(UseItemData, effects, call.ram, r[16].uw[0]));
                                                                r[2].ud[0] = r[3].ud[0] & 0x4000;
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = r[3].ud[0] & 0x8000;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[2].ud[0] = 0x10000;
                                                                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            r[2].ud[0] = 0x20000;
                                                                            r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                                                                            if (r[2].ud[0] == 0)
                                                                            {
                                                                                r[2].ud[0] = 0x30000;
                                                                                r[2].ud[0] = r[3].ud[0] & (r[2].ud[0] | 0xc000);
                                                                                if (r[2].ud[0] == 0)
                                                                                    goto L203d8c;
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                r[2].ud[0] = 0x9a;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 0x99;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        r[2].ud[0] = 0x98;
                                                                        if (r[3].ud[0] != r[2].ud[0])
                                                                        {
                                                                            r[2].ud[0] = 0x97;
                                                                            if (r[3].ud[0] != r[2].ud[0])
                                                                            {
                                                                                goto L203d58;
                                                                            }
                                                                            r[2].ud[0] = 0x1a2;
                                                                            goto L203d5c;
                                                                        }
                                                                        r[2].ud[0] = 0x1a3;
                                                                        goto L203d5c;
                                                                    }
                                                                    r[2].ud[0] = 0x1a4;
                                                                }
                                                                else
                                                                {
                                                                    r[2].ud[0] = 0x1a5;
                                                                    goto L203d5c;
                                                                L203d58:
                                                                    r[2].ud[0] = sx(0xffffffff);
                                                                }
                                                            L203d5c:
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = 0;
                                                                r[17].ud[0] = 9;
                                                                r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0000000ull;
                                                                f[21] = r[2].uw[0];
                                                                r[4].ud[0] = 0x13;
                                                                if (call.callGuest(8, 0x22cef0, 0x203d8c)) // ComMenuSePlay
                                                                    return;
                                                            }
                                                        L203d8c:
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, kind, call.ram, r[16].uw[0])));
                                                            r[2].ud[0] = r[2].ud[0] & 0x1;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = sx(DC_FIELD(UseItemData, effects, call.ram, r[16].uw[0])) & 0x1000;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 9;
                                                                    r[2].ud[0] = sx(world().menuMode);
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4].ud[0] = 0x6f;
                                                                        if (call.callGuest(8, 0x22cef0, 0x203dc8)) // ComMenuSePlay
                                                                            return;
                                                                    }
                                                                L203dc8:
                                                                    r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0000000ull;
                                                                    f[21] = r[2].uw[0];
                                                                }
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb3;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xd;
                                                                f[20] = gpWord(call, -0x7d2c);
                                                                f[21] = gpWord(call, -0x7d28);
                                                                if (call.callGuest(8, 0x20c3d0, 0x203e00)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203e00:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb4;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xc;
                                                                r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                f[21] = r[2].uw[0];
                                                                if (call.callGuest(8, 0x20c3d0, 0x203e48)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203e48:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb6;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xb;
                                                                r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                f[21] = r[2].uw[0];
                                                                if (call.callGuest(8, 0x20c3d0, 0x203e90)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203e90:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb0;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xa;
                                                                r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0000000ull;
                                                                f[21] = r[2].uw[0];
                                                                if (call.callGuest(8, 0x20c3d0, 0x203ed8)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203ed8:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            if (sd(r[17].ud[0]) > 0)
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(4);
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[3].ud[0] = sx(menuExCashBuffer(call.ram).used << 4);
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
                                                                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                f[12] = f[20];
                                                                if (call.callGuest(8, 0x1110b0, 0x203f28)) // fptosi
                                                                    return;
                                                            L203f28:
                                                                r[16] = r[2];
                                                                f[12] = f[21];
                                                                if (call.callGuest(8, 0x1110b0, 0x203f38)) // fptosi
                                                                    return;
                                                            L203f38:
                                                                r[3].ud[0] = 0x1db0000;
                                                                r[4].ud[0] = 0x1daa8e0;
                                                                r[5] = r[16];
                                                                r[6] = r[2];
                                                                r[7] = r[18];
                                                                r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                                r[9] = r[17];
                                                                if (call.callGuest(8, 0x236d90, 0x203f5c)) // CWeaponLevelUp::CureEffect
                                                                    return;
                                                            }
                                                        L203f5c:
                                                            r[4].ud[0] = sx(world().menuHaveData);
                                                            if (call.callGuest(8, 0x22e440, 0x203f68)) // InitHaveData
                                                                return;
                                                        L203f68:
                                                            goto L205384;
                                                        L203f70:
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            r[5].ud[0] = sx(world().menuUserStatus);
                                                            r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340)));
                                                            r[2].ud[0] = 0xaa8;
                                                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                                            r[4].ud[0] = sx((r[5].uw[0] + r[2].uw[0]) + 0x450c);
                                                            r[2].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).equipWeapon = r[2].uw[0];
                                                            r[18] = {};
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[16].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            if (call.callGuest(8, 0x1f3da0, 0x203fcc)) // GetDefaultWeaponNo
                                                                return;
                                                        L203fcc:
                                                            if (r[17].ud[0] == r[2].ud[0])
                                                            {
                                                                r[18].ud[0] = 1;
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb2;
                                                            if (r[5].ud[0] == r[2].ud[0])
                                                            {
                                                                if (r[18].ud[0] == 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[18].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                    r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[18].uw[0])));
                                                                    r[4] = r[16];
                                                                    if (call.callGuest(8, 0x232080, 0x20400c)) // GetWeaponMaxExp
                                                                        return;
                                                                L20400c:
                                                                    r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x204024)) // ComMenuSePlay
                                                                            return;
                                                                    L204024:
                                                                        goto L205384;
                                                                    }
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[18].uw[0])));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x204048)) // ComMenuSePlay
                                                                            return;
                                                                    L204048:
                                                                        goto L205384;
                                                                    }
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[18].uw[0])));
                                                                    r[2].ud[0] = 0x10c;
                                                                    if (r[3].ud[0] == r[2].ud[0])
                                                                    {
                                                                        if (call.callGuest(8, 0x20bf80, 0x204068)) // GetMenuHebikiriFlag
                                                                            return;
                                                                    L204068:
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            r[4].ud[0] = 2;
                                                                            if (call.callGuest(8, 0x22cef0, 0x20407c)) // ComMenuSePlay
                                                                                return;
                                                                        L20407c:
                                                                            goto L205384;
                                                                        }
                                                                    }
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).step = static_cast<uint16_t>(6);
                                                                    r[2].ud[0] = 2;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).dialogMessage = static_cast<uint16_t>(r[2].uw[0]);
                                                                    r[4].ud[0] = 1;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(r[4].uw[0]);
                                                                    if (call.callGuest(8, 0x22cef0, 0x2040b0)) // ComMenuSePlay
                                                                        return;
                                                                L2040b0:
                                                                    goto L205384;
                                                                }
                                                            }
                                                            r[2].ud[0] = 0xb2;
                                                            if (r[5].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 0xb1;
                                                                if (r[5].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x2040dc)) // ComMenuSePlay
                                                                        return;
                                                                L2040dc:
                                                                    goto L205384;
                                                                }
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            r[4].ud[0] = sx(world().menuUserStatus);
                                                            r[7].ud[0] = 4;
                                                            r[8] = r[16];
                                                            if (call.callGuest(8, 0x20c3e0, 0x204100)) // ItemUseFunc
                                                                return;
                                                        L204100:
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[3].uw[0])));
                                                            r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                                                            r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[3].ud[0] = sx(call.sp() + 0x214);
                                                                f[0] = gpWord(call, -0x7760);
                                                                word(call, r[3].uw[0]) = f[0];
                                                                r[2].ud[0] = sx((r[2].uw[0] << 1) + call.sp());
                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemMenuMainKeyFrame, useSounds2, call.ram, r[2].uw[0] + 0x212)));
                                                                if (call.callGuest(8, 0x22cef0, 0x20413c)) // ComMenuSePlay
                                                                    return;
                                                            L20413c:
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[3].ud[0] = sx(menuExCashBuffer(call.ram).used << 4);
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[7].ud[0] = sx(menuExCashBuffer(call.ram).base + r[3].uw[0]);
                                                                r[2].ud[0] = 0x1db0000;
                                                                r[4].ud[0] = 0x1daa8e0;
                                                                r[5].ud[0] = sx(0xfffffff0);
                                                                r[6].ud[0] = 1;
                                                                r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                                r[9].ud[0] = 6;
                                                                if (call.callGuest(8, 0x236d90, 0x204174)) // CWeaponLevelUp::CureEffect
                                                                    return;
                                                            L204174:
                                                                r[2].ud[0] = sx(world().menuMode);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    if (r[17].ud[0] != r[16].ud[0])
                                                                    {
                                                                        r[2].ud[0] = sx(world().menuUserStatus);
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                        if (r[5].ud[0] == r[2].ud[0])
                                                                        {
                                                                            r[2].ud[0] = 0x1ea0000;
                                                                            r[4].ud[0] = 0x1ea5230;
                                                                            r[6].ud[0] = sx(world().dunWeaponFlag);
                                                                            if (call.callGuest(8, 0x1db9660, 0x2041b4)) // EquipWeaponFrame
                                                                                return;
                                                                        L2041b4:
                                                                            r[2].ud[0] = sx(world().menuUserStatus);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                                            r[2].ud[0] = 5;
                                                                            if (r[3].ud[0] == r[2].ud[0])
                                                                            {
                                                                                r[2].ud[0] = 0x1e90000;
                                                                                r[2].ud[0] = 0x1e97bc0;
                                                                                world().dunShotEffect = r[2].uw[0];
                                                                                r[1].ud[0] = 0x1dc0000;
                                                                                btActStatus(call.ram).weaponEffectKind = 0;
                                                                            }
                                                                        }
                                                                    }
                                                                    r[2].ud[0] = 0x1ea0000;
                                                                    r[4].ud[0] = 0x1ea4080;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[5].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                    if (call.callGuest(8, 0x20cf30, 0x2041f4)) // MenuWeaponSpSet
                                                                        return;
                                                                }
                                                            L2041f4:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[2].uw[0])));
                                                                if (call.callGuest(8, 0x1f3e50, 0x20420c)) // SetNowEquipWeaponDataForMsg
                                                                    return;
                                                            L20420c:
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                if (call.callGuest(8, 0x22e440, 0x204218)) // InitHaveData
                                                                    return;
                                                            L204218:
                                                                goto L205384;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x20422c)) // ComMenuSePlay
                                                                return;
                                                        L20422c:
                                                            goto L205384;
                                                        L204234:
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x204240)) // ComMenuSePlay
                                                                return;
                                                        L204240:
                                                            goto L205384;
                                                        L204248:
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[16].ud[0] = 0x1d9ec10;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).boardPage);
                                                            r[2].ud[0] = 2;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 48) >> 48);
                                                                r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[4] = r[2];
                                                                    if (call.callGuest(8, 0x22cef0, 0x204288)) // ComMenuSePlay
                                                                        return;
                                                                L204288:
                                                                    goto L205384;
                                                                }
                                                                if (call.callGuest(8, 0x2311a0, 0x204298)) // IsEnableTrushThrow
                                                                    return;
                                                            L204298:
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[2].ud[0] = 1;
                                                                    DC_MEMBER(ItemMenuMode, half3C, call.ram, r[16].uw[0] + 0x1c) = static_cast<uint16_t>(r[2].uw[0]);
                                                                    DC_MEMBER(ItemMenuMode, word40, call.ram, r[16].uw[0] + 0x20) = 0;
                                                                    r[4].ud[0] = sx(world().menuHaveData);
                                                                    if (call.callGuest(8, 0x22e440, 0x2042b8)) // InitHaveData
                                                                        return;
                                                                L2042b8:
                                                                    r[4].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x22cef0, 0x2042c4)) // ComMenuSePlay
                                                                        return;
                                                                L2042c4:
                                                                    goto L205384;
                                                                }
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x2042d8)) // ComMenuSePlay
                                                                    return;
                                                            L2042d8:
                                                                goto L205384;
                                                            }
                                                            r[16].ud[0] = sx(0xffffffff);
                                                            r[17].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 48) >> 48);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                            r[2].ud[0] = 1;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = 0xa;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x204318; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[4].ud[0] = call.ctx->lo;
                                                                r[2].ud[0] = 0xa;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                r[5].ud[0] = call.ctx->hi;
                                                                r[3].ud[0] = sx(world().menuUserStatus);
                                                                r[2].ud[0] = 0xaa8;
                                                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                                                r[3].ud[0] = sx((r[3].uw[0] + r[2].uw[0]) + 0x450c);
                                                                r[2].ud[0] = sx(r[3].uw[0] + (((r[5].uw[0] << 5) - r[5].uw[0]) << 3));
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).equipWeapon = r[2].uw[0];
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                            if (call.callGuest(8, 0x22f4d0, 0x204380)) // PersonalBoardItemGetorSwap
                                                                return;
                                                        L204380:
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204394)) // ComMenuSePlay
                                                                    return;
                                                            L204394:
                                                                goto L205384;
                                                            }
                                                            r[6].ud[0] = 1;
                                                            if (r[2].ud[0] == r[6].ud[0])
                                                            {
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
                                                                r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = 4;
                                                                    DC_FIELD(HaveItem, source, call.ram, r[4].uw[0]) = r[2].uw[0];
                                                                }
                                                                else
                                                                {
                                                                    if (call.callGuest(8, 0x22e440, 0x2043d4)) // InitHaveData
                                                                        return;
                                                                L2043d4:
                                                                    r[2].ud[0] = 0x1da0000;
                                                                    r[4].ud[0] = 0x1d9ec54;
                                                                    if (call.callGuest(8, 0x22e470, 0x2043e4)) // InitHaveWep
                                                                        return;
                                                                L2043e4:
                                                                    r[2].ud[0] = 0x1da0000;
                                                                    r[4].ud[0] = 0x1d9ed4c;
                                                                    if (call.callGuest(8, 0x22e4b0, 0x2043f4)) // InitHaveAttach
                                                                        return;
                                                                }
                                                            L2043f4:
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x204400)) // ComMenuSePlay
                                                                    return;
                                                            L204400:
                                                                goto L205384;
                                                            }
                                                            r[3].ud[0] = 2;
                                                            if (r[2].ud[0] == r[3].ud[0])
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[6].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[3].ud[0] = 5;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                                r[2].ud[0] = call.ctx->hi;
                                                                f[0] = gpWord(call, -0x7d38);
                                                                f[1] = bozo::fmul(call.ctx, f[0], bozo::ps2f::fromInt(r[2].uw[0]));
                                                                f[0] = gpWord(call, -0x7d34);
                                                                f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x204458; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[3].ud[0] = call.ctx->lo;
                                                                r[1].ud[0] = 0x1da0000;
                                                                f[1] = bozo::ps2f::fromInt(r[3].uw[0] - itemMenuMode(call.ram).boardScroll);
                                                                f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d38), f[1]);
                                                                f[0] = gpWord(call, -0x7d30);
                                                                f[20] = bozo::fsub(call.ctx, f[0], f[1]);
                                                                r[2].ud[0] = 0xb1;
                                                                if (r[17].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1d90000;
                                                                    r[3].ud[0] = sx(menuExCashBuffer(call.ram).used << 4);
                                                                    r[1].ud[0] = 0x1d90000;
                                                                    r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
                                                                    r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                    if (call.callGuest(8, 0x1110b0, 0x2044b4)) // fptosi
                                                                        return;
                                                                L2044b4:
                                                                    r[18] = r[2];
                                                                    f[12] = f[20];
                                                                    if (call.callGuest(8, 0x1110b0, 0x2044c4)) // fptosi
                                                                        return;
                                                                L2044c4:
                                                                    r[3].ud[0] = 0x1db0000;
                                                                    r[4].ud[0] = 0x1daa8e0;
                                                                    r[5] = r[18];
                                                                    r[6] = r[2];
                                                                    r[7] = r[19];
                                                                    r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                                    r[9].ud[0] = 6;
                                                                    if (call.callGuest(8, 0x236d90, 0x2044e8)) // CWeaponLevelUp::CureEffect
                                                                        return;
                                                                }
                                                            L2044e8:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                                r[2].ud[0] = 1;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                    goto L205384;
                                                                r[2].ud[0] = 0xb1;
                                                                if (r[17].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[2].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                                    r[2].ud[0] = sx(world().menuMode);
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        if (r[3].ud[0] != r[16].ud[0])
                                                                        {
                                                                            r[1].ud[0] = 0x1da0000;
                                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                            r[2].ud[0] = 0x1ea0000;
                                                                            r[4].ud[0] = 0x1ea5230;
                                                                            r[6].ud[0] = sx(world().dunWeaponFlag);
                                                                            if (call.callGuest(8, 0x1db9660, 0x204544)) // EquipWeaponFrame
                                                                                return;
                                                                        }
                                                                    L204544:
                                                                        r[2].ud[0] = 0x1ea0000;
                                                                        r[4].ud[0] = 0x1ea4080;
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        r[5].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                        if (call.callGuest(8, 0x20cf30, 0x20455c)) // MenuWeaponSpSet
                                                                            return;
                                                                    }
                                                                L20455c:
                                                                    r[4].ud[0] = 0x18;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204568)) // ComMenuSePlay
                                                                        return;
                                                                }
                                                            L204568:
                                                                r[2].ud[0] = 0xb2;
                                                                if (r[17].ud[0] != r[2].ud[0])
                                                                    goto L205384;
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = 0xa;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x20458c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[4].ud[0] = call.ctx->lo;
                                                                if (call.callGuest(8, 0x1f3da0, 0x20459c)) // GetDefaultWeaponNo
                                                                    return;
                                                            L20459c:
                                                                if (r[16].ud[0] == r[2].ud[0])
                                                                    goto L205384;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(6);
                                                                r[2].ud[0] = 4;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).dialogMessage = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[4].ud[0] = 1;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(r[4].uw[0]);
                                                                if (call.callGuest(8, 0x22cef0, 0x2045d0)) // ComMenuSePlay
                                                                    return;
                                                            L2045d0:
                                                                goto L205384;
                                                            }
                                                            if (r[2].ud[0] == r[6].ud[0])
                                                            {
                                                                r[4] = r[6];
                                                                if (call.callGuest(8, 0x22cef0, 0x2045ec)) // ComMenuSePlay
                                                                    return;
                                                            L2045ec:
                                                                goto L205384;
                                                            }
                                                            r[4] = r[3];
                                                            if (call.callGuest(8, 0x22cef0, 0x204600)) // ComMenuSePlay
                                                                return;
                                                        L204600:
                                                            goto L205384;
                                                        L204608:
                                                            r[4].ud[0] = sx(call.sp() + 0x120);
                                                            r[5].ud[0] = sx(call.sp() + 0x170);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[6].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                            if (call.callGuest(8, 0x201e30, 0x204620)) // ItemTrushKey
                                                                return;
                                                        L204620:
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                DC_FIELD(HaveItem, source, call.ram, world().menuHaveData) = 5;
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[3].uw[0];
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x204650)) // ComMenuSePlay
                                                                    return;
                                                            L204650:
                                                                goto L205384;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x204664)) // ComMenuSePlay
                                                                return;
                                                        L204664:
                                                            goto L205384;
                                                        }
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x20;
                                                        if (call.callGuest(8, 0x12b870, 0x204680)) // CGamePad::Down
                                                            return;
                                                    L204680:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x204694)) // ComMenuSePlay
                                                                return;
                                                        L204694:
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x2380b0, 0x2046b8)) // CMenuIconAutoGet::IsMoveIcon
                                                                    return;
                                                            L2046b8:
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        world().battleMenuFlag = 0x11;
                                                                        r[4].ud[0] = sx(world().menuModelBuffer);
                                                                        r[2].ud[0] = sx(world().menuMode);
                                                                        if (r[2].ud[0] != 0)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            if (call.callGuest(8, 0x22a210, 0x2046f8)) // DngActItemModelReadStart
                                                                                return;
                                                                        L2046f8:
                                                                            w.itemMenuModelBuilt = r[2].uw[0];
                                                                        }
                                                                        if (call.callGuest(8, 0x202420, 0x204704)) // ExitItemSelect
                                                                            return;
                                                                    L204704:
                                                                        r[2].ud[0] = 3;
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        itemMenuMode(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        itemMenuMode(call.ram).stepFrames = 0;
                                                                        goto L205384;
                                                                    }
                                                                }
                                                            }
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = 0x1d9ed80;
                                                            if (call.callGuest(8, 0x2380b0, 0x204730)) // CMenuIconAutoGet::IsMoveIcon
                                                                return;
                                                        L204730:
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204744)) // ComMenuSePlay
                                                                    return;
                                                            L204744:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                                            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[3].ud[0] = sx(DC_FIELD(HaveItem, source, call.ram, r[2].uw[0]));
                                                            if (r[3].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = 4;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 5;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        goto L205384;
                                                                    }
                                                                    r[16].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 48) >> 48);
                                                                    r[4] = r[16];
                                                                    if (call.callGuest(8, 0x231e20, 0x204798)) // WhatIsKindofItem
                                                                        return;
                                                                L204798:
                                                                    r[3].ud[0] = 2;
                                                                    if (r[2].ud[0] != r[3].ud[0])
                                                                    {
                                                                        r[3].ud[0] = 1;
                                                                        if (r[2].ud[0] != r[3].ud[0])
                                                                        {
                                                                            if (r[2].ud[0] != 0)
                                                                            {
                                                                                goto L205384;
                                                                            }
                                                                            r[5].ud[0] = sx(world().menuHaveData);
                                                                            r[4].ud[0] = sx(world().menuItems);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[4].uw[0])));
                                                                            r[2].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[5].uw[0]));
                                                                            r[2].ud[0] = sx(r[4].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 1));
                                                                            r[4].ud[0] = sx(r[5].uw[0] + 0x10);
                                                                            r[5].ud[0] = sx(r[2].uw[0] + 0xe);
                                                                            if (call.callGuest(8, 0x22e4e0, 0x2047ec)) // MenuDataSwap
                                                                                return;
                                                                        L2047ec:
                                                                            r[5].ud[0] = sx(world().menuHaveData);
                                                                            r[4].ud[0] = sx(world().menuItems);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[4].uw[0])));
                                                                            r[2].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[5].uw[0]));
                                                                            r[2].ud[0] = sx(r[4].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 1));
                                                                            r[4].ud[0] = sx(r[5].uw[0] + 0x12);
                                                                            r[5].ud[0] = sx(r[2].uw[0] + 0xdc);
                                                                            if (call.callGuest(8, 0x22e4e0, 0x204818)) // MenuDataSwap
                                                                                return;
                                                                        L204818:
                                                                            goto L205384;
                                                                        }
                                                                        r[4] = r[16];
                                                                        if (call.callGuest(8, 0x231e90, 0x20482c)) // WhoIsWeaponEquip
                                                                            return;
                                                                    L20482c:
                                                                        r[4].ud[0] = sx(world().menuUserStatus);
                                                                        r[3].ud[0] = 0xaa8;
                                                                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                                                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                                        r[3].ud[0] = sx(r[2].uw[0] + 0x450c);
                                                                        r[17].ud[0] = sx(r[3].uw[0] + 0x9b0);
                                                                        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CharaWeapons, weapons[10].weaponId, call.ram, r[2].uw[0] + 0x4ebc)));
                                                                        r[4] = r[17];
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[5].ud[0] = 0x1d9ec54;
                                                                        if (call.callGuest(8, 0x22e540, 0x20485c)) // MenuDataSwap
                                                                            return;
                                                                    L20485c:
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                                                                        DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                                                                        r[4].ud[0] = sx(world().menuHaveData);
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
                                                                        r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
                                                                        if (r[1].ud[0] == 0)
                                                                            goto L205384;
                                                                        if (call.callGuest(8, 0x22e440, 0x204884)) // InitHaveData
                                                                            return;
                                                                    L204884:
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[4].ud[0] = 0x1d9ec54;
                                                                        if (call.callGuest(8, 0x22e470, 0x204894)) // InitHaveWep
                                                                            return;
                                                                    L204894:
                                                                        goto L205384;
                                                                    }
                                                                    r[3].ud[0] = sx((world().menuUserStatus + 0x504) + 0x7ff8);
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    r[2].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]));
                                                                    r[17].ud[0] = sx(r[3].uw[0] + (r[2].uw[0] << 5));
                                                                    r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0])));
                                                                    r[4] = r[17];
                                                                    r[2].ud[0] = 0x1da0000;
                                                                    r[5].ud[0] = 0x1d9ed4c;
                                                                    if (call.callGuest(8, 0x22e5d0, 0x2048d0)) // MenuDataSwap
                                                                        return;
                                                                L2048d0:
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                                                                    DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                                                                    goto L205384;
                                                                }
                                                                if (call.callGuest(8, 0x22f550, 0x2048ec)) // PersonalBoardItemCancel
                                                                    return;
                                                            L2048ec:
                                                                goto L205384;
                                                            }
                                                            r[4].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]));
                                                            r[3].ud[0] = sx(world().menuItems + (r[4].uw[0] << 1));
                                                            r[16].ud[0] = sx(r[3].uw[0] + 0x2);
                                                            r[17].ud[0] = sx(r[3].uw[0] + 0x8);
                                                            r[20].ud[0] = sx(r[4].uw[0] << 2);
                                                            r[2].ud[0] = sx(r[20].uw[0] + world().menuUserStatus);
                                                            r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                                                            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[1].uw[0] - 0x74ec))));
                                                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[3].uw[0] + 0x8)));
                                                            r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[16].uw[0])));
                                                                r[3].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 48) >> 48);
                                                                if (r[2].ud[0] != r[3].ud[0])
                                                                {
                                                                    r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4] = r[16];
                                                                        if (call.callGuest(8, 0x22e4e0, 0x204960)) // MenuDataSwap
                                                                            return;
                                                                    L204960:
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                                        if (sd(r[3].ud[0]) <= 0)
                                                                        {
                                                                            r[3] = {};
                                                                        }
                                                                        r[2].ud[0] = sx(r[20].uw[0] + world().menuUserStatus);
                                                                        r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                                                                        DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[1].uw[0] - 0x74ec) = r[3].uw[0];
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                                                                        r[2].ud[0] = 1;
                                                                        DC_ELEMENT(ItemPack, slotCounts, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                        goto L205384;
                                                                    }
                                                                }
                                                            }
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[16].uw[0])));
                                                            r[4].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 48) >> 48);
                                                            if (r[2].ud[0] != r[4].ud[0])
                                                                goto L205384;
                                                            r[2].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                            if (r[2].ud[0] != 0)
                                                                goto L205384;
                                                            r[1].ud[0] = sd(r[6].ud[0]) < 9 ? 1 : 0;
                                                            if (r[1].ud[0] == 0)
                                                                goto L205384;
                                                            if (call.callGuest(8, 0x1d0e80, 0x2049d4)) // GetItemData
                                                                return;
                                                        L2049d4:
                                                            r[3].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[2].uw[0]));
                                                            if (r[3].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = 1;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    goto L204a60;
                                                                }
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[4] = r[16];
                                                                r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                                                if (call.callGuest(8, 0x22e4e0, 0x204a08)) // MenuDataSwap
                                                                    return;
                                                            L204a08:
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                                if (sd(r[3].ud[0]) <= 0)
                                                                {
                                                                    r[3] = {};
                                                                }
                                                                r[1].ud[0] = sx((r[20].uw[0] + world().menuUserStatus) + 0x10000u);
                                                                DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[1].uw[0] - 0x74ec) = r[3].uw[0];
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                                                                r[2].ud[0] = 1;
                                                                DC_ELEMENT(ItemPack, slotCounts, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                            }
                                                            else
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[17].uw[0])));
                                                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                DC_ELEMENT(ItemPack, slotCounts, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                if (call.callGuest(8, 0x22e440, 0x204a60)) // InitHaveData
                                                                    return;
                                                            }
                                                        L204a60:
                                                            r[4].ud[0] = sx(world().menuHaveData);
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
                                                            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                            if (r[1].ud[0] == 0)
                                                                goto L205384;
                                                            if (call.callGuest(8, 0x22e440, 0x204a7c)) // InitHaveData
                                                                return;
                                                        L204a7c:
                                                            goto L205384;
                                                        }
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x80;
                                                        if (call.callGuest(8, 0x12b870, 0x204a98)) // CGamePad::Down
                                                            return;
                                                    L204a98:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                            r[2].ud[0] = 1;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 3;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 4;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        if (r[3].ud[0] != 0)
                                                                        {
                                                                            goto L205384;
                                                                        }
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                        r[6].ud[0] = sx(world().menuItems);
                                                                        r[4].ud[0] = sx(r[6].uw[0] + 0xe);
                                                                        r[5].ud[0] = sx(r[6].uw[0] + 0xdc);
                                                                        r[8].ud[0] = sx(r[6].uw[0] + (r[3].uw[0] << 1));
                                                                        r[6].ud[0] = sx(r[8].uw[0] + 0x2);
                                                                        r[7].ud[0] = sx(r[8].uw[0] + 0x8);
                                                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                                        r[1].ud[0] = sx((r[2].uw[0] + world().menuUserStatus) + 0x10000u);
                                                                        r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[1].uw[0] - 0x74ec))));
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[8].uw[0] + 0x2)));
                                                                        if (sd(r[3].ud[0]) > 0)
                                                                        {
                                                                            r[8] = {};
                                                                            goto L204b94;
                                                                            for (;;)
                                                                            {
                                                                            L204b30:
                                                                                r[11].ud[0] = sx(r[8].uw[0] << 1);
                                                                                r[10].ud[0] = sx(r[4].uw[0] + r[11].uw[0]);
                                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[10].uw[0])));
                                                                                if (sd(r[3].ud[0]) < 0)
                                                                                {
                                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[6].uw[0])));
                                                                                    DC_ELEMENT(ItemPack, items, call.ram, r[10].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                    r[3].ud[0] = sx(r[5].uw[0] + r[11].uw[0]);
                                                                                    DC_ELEMENT(ItemPack, counts, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[9].uw[0]);
                                                                                    r[3].ud[0] = sx(r[2].uw[0] + world().menuUserStatus);
                                                                                    r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                                                                                    DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[1].uw[0] - 0x74ec) = 0;
                                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[7].uw[0])));
                                                                                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                                                                    DC_ELEMENT(ItemPack, slotCounts, call.ram, r[7].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[7].uw[0])));
                                                                                    if (sd(r[3].ud[0]) <= 0)
                                                                                    {
                                                                                        r[2].ud[0] = sx(0xffffffff);
                                                                                        DC_ELEMENT(ItemPack, slotItems, call.ram, r[6].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                                        goto L204bb8;
                                                                                    }
                                                                                }
                                                                                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                                                                            L204b94:
                                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[7].uw[0])));
                                                                                r[3].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                                if (r[3].ud[0] == 0)
                                                                                    break;
                                                                                if (call.checkpoint(32, 0x204b30))
                                                                                    return;
                                                                            }
                                                                            r[3].ud[0] = sx(world().menuItems);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[3].uw[0])));
                                                                            r[3].ud[0] = sd(r[8].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                            if (r[3].ud[0] != 0)
                                                                            {
                                                                                if (call.checkpoint(32, 0x204b30))
                                                                                    return;
                                                                                goto L204b30;
                                                                            }
                                                                        }
                                                                    L204bb8:
                                                                        r[2].ud[0] = sx(world().menuUserStatus);
                                                                        r[2].ud[0] = sx(DC_FIELD(CDngStatusData, stockFull, call.ram, r[2].uw[0]));
                                                                        if (r[2].ud[0] != 0)
                                                                        {
                                                                            if (call.callGuest(8, 0x22e710, 0x204bd0)) // DeleteMenuTrushMark
                                                                                return;
                                                                        L204bd0:
                                                                            r[2].ud[0] = sx(world().menuUserStatus);
                                                                            r[4].ud[0] = sx(r[2].uw[0] + 0x4360);
                                                                            if (call.callGuest(8, 0x22e660, 0x204be0)) // SetMenuTrushMark
                                                                                return;
                                                                        }
                                                                    L204be0:
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x204bec)) // ComMenuSePlay
                                                                            return;
                                                                    L204bec:
                                                                        goto L205384;
                                                                    }
                                                                }
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                            r[2].ud[0] = 2;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != 0)
                                                                {
                                                                    goto L205384;
                                                                }
                                                                r[4].ud[0] = sx(world().menuItems);
                                                                if (call.callGuest(8, 0x231a40, 0x204c24)) // SeitonItemBoard
                                                                    return;
                                                            L204c24:
                                                                r[3].ud[0] = sx(world().menuUserStatus);
                                                                r[2].ud[0] = sx(DC_FIELD(CDngStatusData, stockFull, call.ram, r[3].uw[0]));
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = sx(r[3].uw[0] + 0x4360);
                                                                    if (call.callGuest(8, 0x22e660, 0x204c40)) // SetMenuTrushMark
                                                                        return;
                                                                }
                                                            L204c40:
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x204c4c)) // ComMenuSePlay
                                                                    return;
                                                            L204c4c:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = sx(world().menuUserStatus);
                                                            r[4].ud[0] = sx((r[2].uw[0] + 0x504) + 0x7ff8);
                                                            if (call.callGuest(8, 0x231d90, 0x204c68)) // SeitonAttachBoard
                                                                return;
                                                        L204c68:
                                                            r[4].ud[0] = 1;
                                                            if (call.callGuest(8, 0x22cef0, 0x204c74)) // ComMenuSePlay
                                                                return;
                                                        L204c74:
                                                            goto L205384;
                                                        }
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x10;
                                                        if (call.callGuest(8, 0x12b870, 0x204c90)) // CGamePad::Down
                                                            return;
                                                    L204c90:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            DC_MEMBER(ItemMenuMainKeyFrame, boardCursor, call.ram, call.sp() + 0xf0) = itemMenuMode(call.ram).boardCursor;
                                                            r[4].ud[0] = sx(world().menuItems);
                                                            r[16].ud[0] = sx(r[4].uw[0] + 0xe);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                            r[2].ud[0] = 4;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != 0)
                                                                {
                                                                    goto L205384;
                                                                }
                                                                r[23].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, boardCursor, call.ram, call.sp() + 0xf0) << 1);
                                                                r[2].ud[0] = sx(r[4].uw[0] + r[23].uw[0]);
                                                                r[17].ud[0] = sx(r[2].uw[0] + 0x2);
                                                                r[18].ud[0] = sx(r[2].uw[0] + 0x8);
                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[2].uw[0] + 0x2)));
                                                                r[1].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d00)) // ComMenuSePlay
                                                                        return;
                                                                L204d00:
                                                                    goto L205384;
                                                                }
                                                                if (call.callGuest(8, 0x1d0e80, 0x204d10)) // GetItemData
                                                                    return;
                                                            L204d10:
                                                                r[20] = r[2];
                                                                r[2].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[2].uw[0]));
                                                                r[4].ud[0] = 2;
                                                                if (r[2].ud[0] == r[4].ud[0])
                                                                {
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d2c)) // ComMenuSePlay
                                                                        return;
                                                                L204d2c:
                                                                    goto L205384;
                                                                }
                                                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0])));
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x2380f0, 0x204d48)) // CMenuIconAutoGet::IsSameItem
                                                                    return;
                                                            L204d48:
                                                                r[19] = r[2];
                                                                if (sd(r[19].ud[0]) > 0)
                                                                {
                                                                    r[4].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d60)) // ComMenuSePlay
                                                                        return;
                                                                L204d60:
                                                                    goto L205384;
                                                                }
                                                                r[3].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[20].uw[0]));
                                                                r[2].ud[0] = 1;
                                                                if (r[3].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d84)) // ComMenuSePlay
                                                                        return;
                                                                L204d84:
                                                                    goto L205384;
                                                                }
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x238180, 0x204d9c)) // CMenuIconAutoGet::GetSpace
                                                                    return;
                                                            L204d9c:
                                                                r[30] = r[2];
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                r[6].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                                                                r[1].ud[0] = sd(r[6].ud[0]) < 9 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    if (sd(r[30].ud[0]) >= 0)
                                                                        goto L204dd0;
                                                                }
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204dc8)) // ComMenuSePlay
                                                                    return;
                                                            L204dc8:
                                                                goto L205384;
                                                            L204dd0:
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                r[2].ud[0] = sd(r[21].ud[0]) < 132 ? 1 : 0;
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0])));
                                                                    if (r[21].ud[0] == r[2].ud[0])
                                                                    {
                                                                        r[2].ud[0] = 8;
                                                                        if (r[6].ud[0] == r[2].ud[0])
                                                                        {
                                                                            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                                                                            DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                                            DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(0);
                                                                            r[4].ud[0] = 1;
                                                                            if (call.callGuest(8, 0x22cef0, 0x204e18)) // ComMenuSePlay
                                                                                return;
                                                                        L204e18:
                                                                            goto L205384;
                                                                        }
                                                                    }
                                                                }
                                                                r[2] = {};
                                                                r[19] = {};
                                                                goto L204f7c;
                                                                for (;;)
                                                                {
                                                                L204e30:
                                                                    r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0])));
                                                                    r[3].ud[0] = sd(r[20].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[3].ud[0] == 0)
                                                                    {
                                                                        r[3].ud[0] = sx(r[16].uw[0] + (r[19].uw[0] << 1));
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[3].uw[0])));
                                                                        if (r[20].ud[0] != r[3].ud[0])
                                                                            goto L204f78;
                                                                    }
                                                                    r[1].ud[0] = sd(r[20].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[1].ud[0] != 0)
                                                                    {
                                                                        r[3].ud[0] = sx(r[16].uw[0] + (r[19].uw[0] << 1));
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[3].uw[0])));
                                                                        if (r[21].ud[0] != r[3].ud[0])
                                                                            goto L204f78;
                                                                    }
                                                                    r[2].ud[0] = 5;
                                                                    bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        call.ctx->pc = 0x204e84; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                    }
                                                                    r[3].ud[0] = call.ctx->lo;
                                                                    r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                                                                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    f[0] = itemMenuMode(call.ram).boardListY;
                                                                    f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                                                                    if (call.callGuest(8, 0x1110b0, 0x204eb8)) // fptosi
                                                                        return;
                                                                L204eb8:
                                                                    r[3].ud[0] = sd(r[2].ud[0]) < 120 ? 1 : 0;
                                                                    if (r[3].ud[0] == 0)
                                                                    {
                                                                        r[1].ud[0] = sd(r[2].ud[0]) < 281 ? 1 : 0;
                                                                        if (r[1].ud[0] != 0)
                                                                        {
                                                                            r[3].ud[0] = 5;
                                                                            bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
                                                                            r[4].ud[0] = call.ctx->hi;
                                                                            r[4].ud[0] = sx((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) + 0x168);
                                                                            r[3].ud[0] = sx(r[23].uw[0] + r[22].uw[0]);
                                                                            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xdc)));
                                                                            if (sd(r[20].ud[0]) < 0)
                                                                            {
                                                                                r[20] = r[21];
                                                                            }
                                                                            f[12] = bozo::ps2f::fromInt(r[4].uw[0]);
                                                                            f[0] = r[2].uw[0];
                                                                            f[13] = bozo::ps2f::fromInt(f[0]);
                                                                            r[2].ud[0] = 0x1da0000;
                                                                            r[4].ud[0] = 0x1d9ed80;
                                                                            r[5] = r[30];
                                                                            r[6].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, boardCursor, call.ram, call.sp() + 0xf0));
                                                                            r[7] = r[20];
                                                                            if (call.callGuest(8, 0x238360, 0x204f3c)) // CMenuIconAutoGet::IconMoveTarSet
                                                                                return;
                                                                        L204f3c:
                                                                            goto L204f5c;
                                                                        }
                                                                    }
                                                                    if (sd(r[20].ud[0]) <= 0)
                                                                    {
                                                                        DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[21].uw[0]);
                                                                    }
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                    DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                L204f5c:
                                                                    r[3].ud[0] = sx(0xffffffff);
                                                                    r[2].ud[0] = sx(r[16].uw[0] + (r[19].uw[0] << 1));
                                                                    DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                    r[2].ud[0] = 1;
                                                                    goto L204f90;
                                                                L204f78:
                                                                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                                                L204f7c:
                                                                    r[22].ud[0] = sx(world().menuItems);
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[22].uw[0])));
                                                                    r[3].ud[0] = sd(r[19].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                    if (r[3].ud[0] == 0)
                                                                        break;
                                                                    if (call.checkpoint(32, 0x204e30))
                                                                        return;
                                                                }
                                                            L204f90:
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[3].ud[0] = sx(world().menuHaveData);
                                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                                    if (sd(r[4].ud[0]) > 0)
                                                                    {
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[17].uw[0])));
                                                                        if (r[4].ud[0] == r[3].ud[0])
                                                                        {
                                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0])));
                                                                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                            DC_ELEMENT(ItemPack, slotCounts, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                                            DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(0);
                                                                            r[2].ud[0] = 1;
                                                                        }
                                                                    }
                                                                }
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204fe0)) // ComMenuSePlay
                                                                        return;
                                                                L204fe0:
                                                                    goto L205384;
                                                                }
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204ff4)) // ComMenuSePlay
                                                                    return;
                                                            L204ff4:
                                                                goto L205384;
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = sx(itemMenuMode(call.ram).boardPage);
                                                            r[4].ud[0] = 2;
                                                            if (r[2].ud[0] == r[4].ud[0])
                                                            {
                                                                if (call.callGuest(8, 0x22cef0, 0x205018)) // ComMenuSePlay
                                                                    return;
                                                            L205018:
                                                                goto L205384;
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                            r[2].ud[0] = 1;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != r[4].ud[0])
                                                                    goto L205050;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x205048)) // ComMenuSePlay
                                                                return;
                                                        L205048:
                                                            goto L205384;
                                                        L205050:
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = 0x1d9ed80;
                                                            if (call.callGuest(8, 0x238180, 0x205060)) // CMenuIconAutoGet::GetSpace
                                                                return;
                                                        L205060:
                                                            r[30] = r[2];
                                                            if (sd(r[30].ud[0]) >= 0)
                                                            {
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x2380b0, 0x20507c)) // CMenuIconAutoGet::IsMoveIcon
                                                                    return;
                                                            L20507c:
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x205090)) // ComMenuSePlay
                                                                        return;
                                                                L205090:
                                                                    goto L205384;
                                                                }
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[17].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                                r[5] = r[17];
                                                                if (call.callGuest(8, 0x2314e0, 0x2050b4)) // SearchBoardNowPosItemExist
                                                                    return;
                                                            L2050b4:
                                                                r[18] = r[2];
                                                                r[1].ud[0] = sd(r[18].ud[0]) < 132 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x2050d0)) // ComMenuSePlay
                                                                        return;
                                                                L2050d0:
                                                                    goto L205384;
                                                                }
                                                                r[4] = r[18];
                                                                if (call.callGuest(8, 0x1d0e80, 0x2050e4)) // GetItemData
                                                                    return;
                                                            L2050e4:
                                                                DC_MEMBER(ItemMenuMainKeyFrame, itemData, call.ram, call.sp() + 0x10c) = r[2].uw[0];
                                                                r[3].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[2].uw[0]));
                                                                r[2].ud[0] = 2;
                                                                if (r[3].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[4] = r[2];
                                                                    if (call.callGuest(8, 0x22cef0, 0x205104)) // ComMenuSePlay
                                                                        return;
                                                                L205104:
                                                                    goto L205384;
                                                                }
                                                                r[3].ud[0] = sx(world().menuItems);
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx((itemMenuMode(call.ram).boardCursor << 1) + r[3].uw[0]);
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, counts, call.ram, r[2].uw[0] + 0xdc)));
                                                                DC_MEMBER(ItemMenuMainKeyFrame, boardSlotValue, call.ram, call.sp() + 0x110) = r[2].uw[0];
                                                                r[22] = {};
                                                                r[20].ud[0] = sx(0xffffffff);
                                                                r[19] = {};
                                                                goto L2051d8;
                                                            L20513c:
                                                                r[23].ud[0] = sx(r[19].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[23].uw[0] + world().menuItems);
                                                                r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotItems, call.ram, r[2].uw[0] + 0x2)));
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                r[5] = r[19];
                                                                r[6] = r[21];
                                                                if (call.callGuest(8, 0x238130, 0x205164)) // CMenuIconAutoGet::GetMoveIconGole
                                                                    return;
                                                            L205164:
                                                                r[3].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, itemData, call.ram, call.sp() + 0x10c));
                                                                r[6].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[3].uw[0]));
                                                                if (r[6].ud[0] == 0)
                                                                {
                                                                    if (r[21].ud[0] == r[18].ud[0])
                                                                    {
                                                                        r[3].ud[0] = sx(r[23].uw[0] + world().menuItems);
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[3].uw[0] + 0x8)));
                                                                        r[2].ud[0] = sd(sx(r[3].uw[0] + r[2].uw[0])) < 9 ? 1 : 0;
                                                                        if (r[2].ud[0] != 0)
                                                                            goto L2051b0;
                                                                    }
                                                                }
                                                                r[2].ud[0] = 1;
                                                                if (r[6].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = sd(r[21].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[1].ud[0] != 0)
                                                                    {
                                                                    L2051b0:
                                                                        r[22].ud[0] = 1;
                                                                        goto L2051e4;
                                                                    }
                                                                }
                                                                r[1].ud[0] = sd(r[21].ud[0]) < 132 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[20] = r[19];
                                                                }
                                                                else
                                                                {
                                                                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                                                L2051d8:
                                                                    r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
                                                                    if (r[2].ud[0] != 0)
                                                                    {
                                                                        if (call.checkpoint(32, 0x20513c))
                                                                            return;
                                                                        goto L20513c;
                                                                    }
                                                                }
                                                            L2051e4:
                                                                if (r[22].ud[0] == 0)
                                                                {
                                                                    if (sd(r[20].ud[0]) < 0)
                                                                        goto L205354;
                                                                }
                                                                r[21] = {};
                                                                if (r[22].ud[0] == 0)
                                                                    goto L20524c;
                                                                r[21] = r[19];
                                                                r[4] = r[18];
                                                                if (call.callGuest(8, 0x1d0e80, 0x205210)) // GetItemData
                                                                    return;
                                                            L205210:
                                                                r[2].ud[0] = sx(DC_FIELD(UseItemData, word10, call.ram, r[2].uw[0]));
                                                                r[6].ud[0] = 1;
                                                                if (r[2].ud[0] == r[6].ud[0])
                                                                {
                                                                    r[3].ud[0] = sx(world().menuItems);
                                                                    r[2].ud[0] = sx((r[19].uw[0] << 1) + r[3].uw[0]);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[2].uw[0] + 0x8)));
                                                                    if (r[2].ud[0] == r[6].ud[0])
                                                                    {
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x205244)) // ComMenuSePlay
                                                                            return;
                                                                    L205244:
                                                                        goto L205384;
                                                                    L20524c:
                                                                        if (sd(r[20].ud[0]) >= 0)
                                                                        {
                                                                            r[21] = r[20];
                                                                        }
                                                                    }
                                                                }
                                                                r[2].ud[0] = 5;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x205268; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[3].ud[0] = call.ctx->lo;
                                                                r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                                                                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                                                                r[1].ud[0] = 0x1da0000;
                                                                f[0] = itemMenuMode(call.ram).boardListY;
                                                                f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                                                                if (call.callGuest(8, 0x1110b0, 0x20529c)) // fptosi
                                                                    return;
                                                            L20529c:
                                                                r[3].ud[0] = sd(r[2].ud[0]) < 120 ? 1 : 0;
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    r[1].ud[0] = sd(r[2].ud[0]) < 281 ? 1 : 0;
                                                                    if (r[1].ud[0] != 0)
                                                                    {
                                                                        r[3].ud[0] = 5;
                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
                                                                        r[4].ud[0] = call.ctx->hi;
                                                                        r[3].ud[0] = sx((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) + 0x176);
                                                                        f[12] = bozo::ps2f::fromInt(r[3].uw[0]);
                                                                        f[0] = r[2].uw[0];
                                                                        f[13] = bozo::ps2f::fromInt(f[0]);
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[4].ud[0] = 0x1d9ed80;
                                                                        r[5] = r[30];
                                                                        r[6] = r[21];
                                                                        r[7] = r[18];
                                                                        r[8].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, boardSlotValue, call.ram, call.sp() + 0x110));
                                                                        if (call.callGuest(8, 0x238360, 0x205310)) // CMenuIconAutoGet::IconMoveTarSet
                                                                            return;
                                                                    L205310:
                                                                        goto L205330;
                                                                    }
                                                                }
                                                                r[3].ud[0] = sx((r[21].uw[0] << 1) + world().menuItems);
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, slotCounts, call.ram, r[3].uw[0] + 0x8)));
                                                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                DC_ELEMENT(ItemPack, slotCounts, call.ram, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
                                                            L205330:
                                                                r[3].ud[0] = sx(0xffffffff);
                                                                r[2].ud[0] = sx(r[16].uw[0] + (r[17].uw[0] << 1));
                                                                DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x20534c)) // ComMenuSePlay
                                                                    return;
                                                            L20534c:
                                                                goto L205384;
                                                            L205354:
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x205360)) // ComMenuSePlay
                                                                    return;
                                                            L205360:
                                                                goto L205384;
                                                            L205368:
                                                                if (call.callGuest(8, 0x22b240, 0x205370)) // DebugItemGetKey
                                                                    return;
                                                            L205370:
                                                                r[3].ud[0] = sx(0xffffffff);
                                                                if (r[2].ud[0] == r[3].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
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
                }
            }
        }
    L205384:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, oldMode, call.ram, call.sp() + 0xb0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L2053d4;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
        r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, oldBoardCursor, call.ram, call.sp() + 0xc0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L2053d4;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
        r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, oldChara, call.ram, call.sp() + 0xd0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L2053d4;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
        r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, oldItemCategory, call.ram, call.sp() + 0xe0));
        if (r[2].ud[0] != r[3].ud[0])
        {
        L2053d4:
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x2053e0)) // ComMenuSePlay
                return;
        }
    L2053e0:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf;
        if (call.callGuest(8, 0x12b870, 0x2053f4)) // CGamePad::Down
            return;
    L2053f4:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, oldChara, call.ram, call.sp() + 0xd0));
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x205430)) // ComMenuSePlay
                        return;
                }
            }
        }
    L205430:
        r[2].ud[0] = 0x1da0000;
        r[16].ud[0] = 0x1d9ec10;
        r[17].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
        r[18].ud[0] = sx(0xffffffff);
        DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218) = r[18].uw[0];
        DC_MEMBER(ItemMenuMainKeyFrame, msgArg1, call.ram, call.sp() + 0x21c) = r[18].uw[0];
        r[2].ud[0] = sx(world().menuHaveData);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x1d0dd0, 0x205458)) // GetCommonItemInfo
            return;
    L205458:
        if (r[2].ud[0] == 0)
            goto L205460;
    L205460:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, world().menuHaveData)));
        r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x5a;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).attachMsgItem));
                if (call.callGuest(8, 0x22a840, 0x205490)) // GetWeaponMsgNo2
                    return;
            L205490:
                DC_MEMBER(ItemMenuMainKeyFrame, msgArg1, call.ram, call.sp() + 0x21c) = r[2].uw[0];
            }
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1d9ed4c;
            if (call.callGuest(8, 0x2260b0, 0x2054a4)) // GetAttachVolumeForMsg
                return;
        L2054a4:
            DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218) = r[2].uw[0];
        }
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2934e0;
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        lq(call.ram, r[2].uw[0], &r[4]);
        r[3].ud[0] = itemModeMes(call.ram).mode45Mes;
        f[2] = itemModeMes(call.ram).mode6Mes;
        sq(call.ram, r[5].uw[0], &r[4]);
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        DC_MEMBER(ItemMenuMainKeyFrame, modeMes[6], call.ram, r[5].uw[0] + 0x18) = f[2];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + call.sp());
        r[19].ud[0] = sx(DC_ELEMENT(ItemMenuMainKeyFrame, modeMes, call.ram, r[2].uw[0] + 0x1d0));
        r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[2].ud[0] = sx(r[3].uw[0] + 0x29dab0u);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            switch (r[2].uw[0]) // the jump table at 0x29DAB0
            {
            case 0x205504: goto L205504;
            case 0x20552c: goto L20552c;
            case 0x20553c: goto L20553c;
            case 0x2057ec: goto L2057ec;
            case 0x205684: goto L205684;
            case 0x205554: goto L205554;
            default: break;
            }
            call.tailCall(r[2].uw[0]); // not a case of the table: dispatched (bozo_call_indirect)
            return;
        L205504:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (world().menuItems + (r[17].uw[0] << 1)) + 0x2)));
            r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                goto L2057ec;
            L20552c:
                r[1].ud[0] = 0x1da0000;
                r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                goto L2057ec;
            L20553c:
                r[4].ud[0] = sx(call.sp() + 0x21c);
                r[5].ud[0] = sx(call.sp() + 0x218);
                if (call.callGuest(8, 0x1f3e70, 0x20554c)) // GetNowEquipWeaponDataForMsg
                    return;
            L20554c:
                goto L2057ec;
            L205554:
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L2057ec;
                        }
                        r[4].ud[0] = sx(world().menuItems);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[4].uw[0])));
                        r[1].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(((r[3].uw[0] + itemMenuMode(call.ram).boardCursor) << 1) + r[4].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0] + 0xe)));
                        r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                            goto L2057ec;
                        r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                        goto L2057ec;
                    }
                    r[3] = {};
                    goto L205610;
                    for (;;)
                    {
                    L2055c8:
                        r[4].ud[0] = sx(world().menuUserStatus);
                        r[2].ud[0] = 0xaa8;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[16].ud[0] = sx((r[2].uw[0] + 0x450c) + 0x9b0);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CharaWeapons, weapons[10].weaponId, call.ram, r[2].uw[0] + 0x4ebc)));
                        r[2].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            if (call.callGuest(8, 0x22a840, 0x2055f8)) // GetWeaponMsgNo2
                                return;
                        L2055f8:
                            r[19].ud[0] = sx(r[2].uw[0] + 0x1f4);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CharaWeapons, weapons[10].level, call.ram, r[16].uw[0] + 0x2)));
                            DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218) = r[2].uw[0];
                            goto L2057ec;
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L205610:
                        r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x2055c8))
                            return;
                    }
                    goto L2057ec;
                }
                r[2].ud[0] = sx(((world().menuUserStatus + 0x504) + 0x7ff8) + (r[17].uw[0] << 5));
                r[16].ud[0] = sx(r[2].uw[0] + 0x500);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[2].uw[0] + 0x500)));
                r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                    r[2].ud[0] = 0x5a;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, weaponId, call.ram, r[16].uw[0] + 0x2)));
                        if (call.callGuest(8, 0x22a840, 0x205668)) // GetWeaponMsgNo2
                            return;
                    L205668:
                        DC_MEMBER(ItemMenuMainKeyFrame, msgArg1, call.ram, call.sp() + 0x21c) = r[2].uw[0];
                    }
                    r[4] = r[16];
                    if (call.callGuest(8, 0x2260b0, 0x205678)) // GetAttachVolumeForMsg
                        return;
                L205678:
                    DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218) = r[2].uw[0];
                    goto L2057ec;
                L205684:
                    r[2].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, r[16].uw[0]));
                    r[4].ud[0] = 2;
                    if (r[2].ud[0] == r[4].ud[0])
                        goto L2057d4;
                    r[3].ud[0] = 1;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        goto L2057ec;
                    }
                    r[2].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] == r[4].ud[0])
                        goto L205774;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        if (r[2].ud[0] != 0)
                        {
                            goto L2057ec;
                        }
                        r[2].ud[0] = sx(world().menuItems + (r[17].uw[0] << 1));
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0] + 0xe)));
                        r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                            goto L2057ec;
                        r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                        goto L2057ec;
                    }
                    r[5].ud[0] = sx(DC_FIELD(PersonalBoard, cursor, call.ram, r[16].uw[0]));
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x205708; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[3].ud[0] = call.ctx->lo;
                    r[4].ud[0] = sx(world().menuUserStatus);
                    r[2].ud[0] = 0xaa8;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[16].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[16].uw[0])));
                    r[2].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x22a840, 0x205760)) // GetWeaponMsgNo2
                            return;
                    L205760:
                        r[19].ud[0] = sx(r[2].uw[0] + 0x1f4);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, level, call.ram, r[16].uw[0] + 0x2)));
                        DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218) = r[2].uw[0];
                        goto L2057ec;
                    L205774:
                        r[1].ud[0] = 0x1da0000;
                        r[16].ud[0] = sx(DC_FIELD(PersonalBoard, entries, call.ram, r[16].uw[0]) + (itemMenuMode(call.ram).boardCursor << 5));
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
                        r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                            r[4] = r[16];
                            if (call.callGuest(8, 0x2260b0, 0x2057a8)) // GetAttachVolumeForMsg
                                return;
                        L2057a8:
                            DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218) = r[2].uw[0];
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
                            r[2].ud[0] = 0x5a;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, r[16].uw[0])));
                                if (call.callGuest(8, 0x22a840, 0x2057c8)) // GetWeaponMsgNo2
                                    return;
                            L2057c8:
                                DC_MEMBER(ItemMenuMainKeyFrame, msgArg1, call.ram, call.sp() + 0x21c) = r[2].uw[0];
                                goto L2057ec;
                            L2057d4:
                                r[2].ud[0] = sx(world().menuHaveData);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[19].ud[0] = 0xbe;
                                }
                            }
                        }
                    }
                }
            }
        }
    L2057ec:
        if (sd(r[19].ud[0]) < 0)
        {
            r[19] = {};
        }
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).step));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3] = {};
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
            if (r[2].ud[0] != r[19].ud[0])
            {
                r[3].ud[0] = 1;
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes2(call.ram).textVars[0]);
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = sx(commonMenuMes2(call.ram).number);
            r[6].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, msgArg1, call.ram, call.sp() + 0x21c));
            if (sd(r[6].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[6].uw[0] + 0x64);
                if (r[4].ud[0] != r[2].ud[0])
                    goto L205874;
            }
            r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218));
            if (sd(r[2].ud[0]) >= 0)
            {
                if (r[5].ud[0] != r[2].ud[0])
                    goto L205874;
            }
            if (sd(r[18].ud[0]) >= 0)
            {
                r[2].ud[0] = sx(r[18].uw[0] + 0x32);
                if (r[4].ud[0] != r[2].ud[0])
                {
                L205874:
                    r[3].ud[0] = 1;
                }
            }
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).numberSigned = 1;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).numberZero = 0;
                r[2].ud[0] = sx(DC_MEMBER(ItemMenuMainKeyFrame, msgArg2, call.ram, call.sp() + 0x218));
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).number = r[2].uw[0];
                if (sd(r[6].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[6].uw[0] + 0x64);
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes2(call.ram).textVars[0] = r[2].uw[0];
                }
                if (sd(r[18].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx(r[18].uw[0] + 0x32);
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes2(call.ram).textVars[0] = r[2].uw[0];
                }
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).mesId = 0xffffffff;
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                r[5] = r[19];
                if (call.callGuest(8, 0x150550, 0x2058e8)) // ClsMes::MakeMesWin
                    return;
            }
        }
    L2058e8:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29da90;
                r[2].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[3].uw[0]));
                {
                    const uint32_t target = r[2].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x205928: goto L205928;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L205928:
                r[2].ud[0] = 0x290000;
                r[4].ud[0] = 0x293500;
                r[3].ud[0] = sx(call.sp() + 0x200);
                f[0] = itemModeHelpMes(call.ram).mode45Mes;
                dword(call, r[3].uw[0]) = dword(call, r[4].uw[0]);
                word(call, r[3].uw[0] + 0x8) = f[0];
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(atoraNameMes(call.ram).mesId);
                r[2].ud[0] = sx((r[5].uw[0] << 1) + call.sp());
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemMenuMainKeyFrame, helpMes, call.ram, r[2].uw[0] + 0x200)));
                if (r[3].ud[0] != r[5].ud[0])
                {
                    r[2].ud[0] = 0x1da0000;
                    r[4].ud[0] = 0x1da52d0;
                    if (call.callGuest(8, 0x150550, 0x205970)) // ClsMes::MakeMesWin
                        return;
                }
            }
        }
    L205970:
        r[2].ud[0] = 1;
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x220, saves);
    }
    DC_RESUMES(0x202f10, 0x202f6c, 0x202f88, 0x202fb0, 0x202fe0, 0x203004, 0x203058, 0x203088, 0x2030b0, 0x20309c,
               0x2030e0, 0x203124, 0x2035e8, 0x203154, 0x203168, 0x2031d0, 0x20324c, 0x205368, 0x20339c, 0x203160,
               0x203174, 0x2031dc, 0x2031f8, 0x203240, 0x2032e0, 0x203314, 0x203324, 0x203394, 0x2033b0, 0x2033f0,
               0x203404, 0x203444, 0x203474, 0x203538, 0x203548, 0x20356c, 0x203578, 0x20358c, 0x2035a8, 0x2035c4,
               0x2035e0, 0x203618, 0x203630, 0x203620, 0x203628, 0x203638, 0x203770, 0x203790, 0x2037c0, 0x203af0,
               0x203f70, 0x204234, 0x204248, 0x204608, 0x2037f8, 0x203810, 0x203824, 0x20385c, 0x203884, 0x2039b8,
               0x2039f8, 0x203a6c, 0x203ae8, 0x203b04, 0x203b28, 0x203b50, 0x203b9c, 0x203bb4, 0x203c34, 0x203c70,
               0x203d8c, 0x203dc8, 0x203e00, 0x203e48, 0x203e90, 0x203ed8, 0x203f28, 0x203f38, 0x203f5c, 0x203f68,
               0x203fcc, 0x20400c, 0x204024, 0x204048, 0x204068, 0x20407c, 0x2040b0, 0x2040dc, 0x204100, 0x20413c,
               0x204174, 0x2041b4, 0x2041f4, 0x20420c, 0x204218, 0x20422c, 0x204240, 0x204288, 0x204298, 0x2042b8,
               0x2042c4, 0x2042d8, 0x204380, 0x204394, 0x2043d4, 0x2043e4, 0x2043f4, 0x204400, 0x2044b4, 0x2044c4,
               0x2044e8, 0x204544, 0x20455c, 0x204568, 0x20459c, 0x2045d0, 0x2045ec, 0x204600, 0x204620, 0x204650,
               0x204664, 0x204680, 0x204694, 0x2046b8, 0x2046f8, 0x204704, 0x204730, 0x204744, 0x204798, 0x2047ec,
               0x204818, 0x20482c, 0x20485c, 0x204884, 0x204894, 0x2048d0, 0x2048ec, 0x204960, 0x2049d4, 0x204a08,
               0x204a60, 0x204a7c, 0x204a98, 0x204b30, 0x204bd0, 0x204be0, 0x204bec, 0x204c24, 0x204c40, 0x204c4c,
               0x204c68, 0x204c74, 0x204c90, 0x204d00, 0x204d10, 0x204d2c, 0x204d48, 0x204d60, 0x204d84, 0x204d9c,
               0x204dc8, 0x204e18, 0x204eb8, 0x204f3c, 0x204e30, 0x204fe0, 0x204ff4, 0x205018, 0x205048, 0x205060,
               0x20507c, 0x205090, 0x2050b4, 0x2050d0, 0x2050e4, 0x205104, 0x205164, 0x20513c, 0x205210, 0x205244,
               0x20529c, 0x205310, 0x20534c, 0x205360, 0x205370, 0x2053e0, 0x2053f4, 0x205430, 0x205458, 0x205490,
               0x2054a4, 0x20554c, 0x2055f8, 0x2055c8, 0x205668, 0x205678, 0x205760, 0x2057a8, 0x2057c8, 0x2058e8,
               0x205928, 0x205970);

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
                set2DSprite7(vif1Packet, w.statusTexture, frame + 0x280, frame + 0x290, n2, n2, n3, n3, *Pointer<uint32_t>(frame + 0));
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
    DC_FUNCTION(0x2063e0, "ItemMenuModeKey__Fv", int, ItemMenuModeKey, ())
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
            return 0;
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
            return 0;
        if (int16_t(itemMenuMode().mode) != 4)
            return 0;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x293560);
        if (!(int16_t(itemMenuMode().categoryBits) & (1 << ((itemMenuMode().itemCategory + 1) & 31))))
            return 0;
        if (!itemMenuMode().weaponFlag)
            return 0;
        itemMenuMode().boardCursor = Pointer<ItemMenuModeKeyFrame>(frame + 0)->boardCursors[mode4];
        n3 = int16_t(Element(ItemMenuMode, categoryCounts, uint32_t((itemMenuMode().itemCategory << 1) + 0x1d9ebfe))) - 1;
        if (n3 < int(itemMenuMode().boardCursor))
            itemMenuMode().boardCursor = n3;
        itemMenuMode().mode = 5;
        return 0;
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
