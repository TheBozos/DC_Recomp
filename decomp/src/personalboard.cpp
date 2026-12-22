// The menus' tab row (PersonalBoardTagDraw), by the menu's kind (pbBoard's first word): the characters' (0) or the
// weapons' (1, the unchosen tabs at half alpha) tabs, the two unchosen behind (perbrd's 48-pixel rows), the chosen one
// in front with its name (0x295570's offsets by the language) unless a fourth argument offsets it; or (2) the villages'
// tabs on "viltag": up to seven tabs right of the chosen one, wrapping past the last village (GetAtoraMaxVillage) to
// the left, the chosen one ending the row in front of a bar, then "vilname"'s strip for the chosen village. "viltag"
// and "vilname" left guest RAM (world.h: atoraVilTag, atoraVilName). GS use, reported plainly: the behind tabs go out
// through GetVif1Packet's packet to set2DSprite (the port's 2D sprites run them natively). The menus' icon grids
// (CommonIconDraw): items, weapons, the board's entries or the atora parts, five to a row; the weapon icons' texture
// left guest RAM (world.h: weaponIconTexture).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // void PersonalBoardTagDraw(int chosen, int x, int y, CTexture *tex, int offset, int alpha): s5 the chosen tab,
    // s4 x, s3 y, s7 the texture, fp the offset (the villages: their count), s2 the alpha; sp + 0xA0 the behind
    // tabs' alpha byte, sp + 0xB0 the row ended, sp + 0xC0 the tabs drawn, sp + 0xD0 a tab's x.
    DC_FUNCTION(0x230210, "PersonalBoardTagDraw__FiiiP8CTextureii", void, PersonalBoardTagDraw, (int chosen, int x, int y, Pointer<CTexture> tex, int offset2, int alpha))
    {
        Frame<0x200> frame;
        Pointer<uint32_t> values(frame + 0xa0);
        Pointer<uint8_t> bytes(frame + 0xe0);
        Pointer<uint8_t> bytes2(frame + 0x100);
        Pointer<uint8_t> bytes3(frame + 0x120);
        Pointer<IntRect> intRect(frame + 0x140);
        Pointer<IntRect> intRect2(frame + 0x150);
        Pointer<IntRect> intRect3(frame + 0x1c0);
        Pointer<IntRect> intRect4(frame + 0x1d0);
        values[0] = 128;
        int page = world().pbBoard->page;
        if (page != 2)
        {
            switch (page)
            {
            case 1:
                values[0] = 64;
                [[fallthrough]];
            case 0:
            {
                int i = 0;
                int i2 = 0;
                while (turn(i2 < 3))
                {
                    if (chosen != i)
                    {
                        *intRect2 = {256, i * 48, 256, 48};
                        *intRect = {x, y - 46, 256, 47};
                        int vif1Packet = GetVif1Packet();
                        int cellValue = uint8_t(values[0]);
                        set2DSprite6(vif1Packet, tex, intRect, intRect2, cellValue, cellValue, cellValue, alpha & 255);
                    }
                    i2++;
                    i++;
                }
                DrawMenu2DSprite(tex, Rect(x, y - 46, 256, 47), Rect(256, chosen * 48, 256, 48), alpha);
                int n = y - 76;
                Float f = asFloat(*Pointer<uint32_t>(0x295580 /* "EN4EN" */));
                int n2 = *Pointer<uint8_t>(0x295584 /* "N" */);
                copyBytes(bytes, 0x295570 /* "4EN4EN4EN4EN4EN4EN4EN" */, 16);
                *Pointer<uint32_t>(bytes.address + 16) = f.bits;
                bytes[20] = n2;
                Float f2 = asFloat(*Pointer<uint32_t>(0x2955a0 /* "4y" */));
                int n3 = *Pointer<uint8_t>(0x2955a4 /* "y" */);
                copyBytes(bytes2, 0x295590, 16);
                *Pointer<uint32_t>(bytes2.address + 16) = f2.bits;
                bytes2[20] = n3;
                Float f3 = asFloat(*Pointer<uint32_t>(0x2955c0));
                int n4 = *Pointer<uint8_t>(0x2955c4);
                copyBytes(bytes3, 0x2955b0, 16);
                *Pointer<uint32_t>(bytes3.address + 16) = f3.bits;
                bytes3[20] = n4;
                int menuLangFlag = GetMenuLangFlag();
                int w = int8_t(*Pointer<uint8_t>(chosen + (menuLangFlag * 3 + (frame + 0)) + 224));
                int x2 = int8_t(*Pointer<uint8_t>(chosen + (menuLangFlag * 3 + (frame + 0)) + 256));
                int x3 = x + 18 + chosen * 68 + int8_t(*Pointer<uint8_t>(chosen + (menuLangFlag * 3 + (frame + 0)) + 288)) + offset2;
                if (offset2)
                    return;
                DrawMenu2DSprite(tex, Rect(x3, n + 1, w, 27), Rect(x2, 192, w, 28), alpha);
                return;
            }
            default:
                return;
            }
        }
        Pointer<int16_t> atoraVilTag(world().atoraVilTag);
        if (!atoraVilTag)
            return;
        MenuTextureReload(int16_t(*atoraVilTag));
        values[4] = 0;
        int i = 2;
        int atoraMaxVillage = GetAtoraMaxVillage();
        int n = 1;
        values[8] = 0;
        int n2 = y - 48;
        do
        {
            if (!n)
                break;
            loopTurned();
            i += n;
            if (atoraMaxVillage < i)
                i = atoraMaxVillage;
            if (i == chosen)
            {
                if (n == 1 && i == atoraMaxVillage)
                    values[4] = 1;
                else if (n == -1)
                    values[4] = 1;
                else if (n == 1)
                {
                    n = -1;
                    i = atoraMaxVillage;
                }
            }
            int n3 = i - 3;
            values[12] = x + n3 * 26;
            if (values[4])
            {
                DrawMenu2DSprite(world().atoraVilTag, Rect(x, y - 18, 256, 19), Rect(0, 144, 256, 20), alpha);
                values[0] = 128;
            }
            int i2 = n3 & 1;
            if (n3 < 0 && i2)
                i2 -= 2;
            *intRect4 = {i2 * 96, (n3 >> 1) * 48, 96, 48};
            *intRect3 = {values[12], n2 + 2, 96, 47};
            int vif1Packet = GetVif1Packet();
            int cellValue = uint8_t(values[0]);
            set2DSprite6(vif1Packet, world().atoraVilTag, intRect3, intRect4, cellValue, cellValue, cellValue, alpha & 255);
            if (values[4])
                break;
            values[8]++;
        } while (int(values[8]) < 7);
        DrawMenu2DSprite(world().atoraVilName, Rect(x, y - 89, 256, 39), Rect(0, (chosen - 3) * 40, 256, 40), alpha);
    }

    // void CommonIconDraw(int kind, int count, int x, int y, int z, int alpha, int scale): a grid of icons, five to
    // a row 40 pixels apart. By kind: 0 the items (the list at the board's + 0x24 + 0xE, a mark on the ones not set,
    // 0x1DA9010's bytes), 1 the weapons (the "wepicon" texture reloaded, kept native: world.h: weaponIconTexture;
    // per character's table of ten, the equipped one marked), 2 the board's entries (+ 0x28, 32 bytes each, the
    // icon by the item number: 91..94 and 90 read their own), 3..8 the 120 atora parts (+ 0x2C). s3 x, s1 y, s5 z,
    // s4 alpha, s6 scale; sp + 0xEC the count, sp + 0xA0 x + 4, sp + 0xB0 the characters, sp + 0xC0 an icon,
    // sp + 0xD0 the character's weapons.
    DC_FUNCTION(0x22fad0, "CommonIconDraw__Fiiiiiii", void, CommonIconDraw, (int kind, int count2, int x, int y, int z, int alpha, int scale))
    {
        World &w = world();
        uint32_t n = count2;
        uint32_t n2 = x + 4;
        int y2 = y;
        if (uint32_t(kind) >= 9)
            return;
        jumpTable();
        switch (kind)
        {
        case 0:
        {
            // 0: the items (the board's + 0x24's list at + 0xE), each not set marked.
            int x2 = x;
            Pointer<ItemPack> itemPack = w.pbBoard->itemPack;
            int i = 0;
            for (int slotCount = 0; turn(slotCount < 3); slotCount++)
                i += itemPack->slotCounts[slotCount];
            for (int item = 0; turn(item < int(n)); item++)
            {
                DrawIconParts(itemPack->items[item], x2, y2, z, alpha, scale, 0);
                if (MenuTrushMark->marks[item])
                    DrawDontSetItemMark(x2, y2, z, alpha, scale);
                x2 += 40;
                if (item % 5 == 4)
                {
                    x2 = x;
                    y2 += 40;
                }
            }
            return;
        }
        case 1:
        {
            // 1: the weapons, ten to a character (0xAA8 bytes each from + 0x450C); fp the character.
            int i = 0;
            uint32_t pbWeapons = AddressOf(w.pbWeapons, charaWeapons[0]).address;
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29f1a8 /* "wepicon" */, -1);
            if (texture)
            {
                MenuTextureReload(texture->group);
                w.weaponIconTexture = texture;
            }
            int x2 = n2;
            uint32_t partySize = w.pbWeapons->partySize;
            for (int i2 = 0; turn(i2 < int(n)); i2++)
            {
                int n3 = i2 % 10;
                uint32_t weaponId = Pointer<WeaponHave>(pbWeapons + n3 * 248)->weaponId;
                int weaponSlot = i2 / 10;
                int weaponSlots = w.pbWeapons->weaponSlots[weaponSlot];
                if (int(partySize) >= weaponSlot + 1 && weaponSlots >= 0 && n3 == weaponSlots)
                {
                    // The character's equipped weapon: its mark (DrawNowEquipWeaponMark), then the icons' texture again.
                    DrawNowEquipWeaponMark(x2 - 2, y2 - 4, z + 1, alpha, scale);
                    if (texture)
                        MenuTextureReload(texture->group);
                }
                DrawIconParts(weaponId, x2, y2, z, alpha, scale, 0);
                x2 += 40;
                if (i2 % 5 == 4)
                {
                    x2 = n2;
                    y2 += 40;
                    if (i2 && n3 == 9)
                    {
                        // A character's ten done: the next one's weapons.
                        i++;
                        pbWeapons = int(AddressOf(w.pbWeapons, charaWeapons[i]).address);
                    }
                }
            }
            return;
        }
        case 2:
        {
            // 2: the board's entries; its texture block reloaded (its kind 1) or the weapon icons.
            if (w.pbBoard->page == 1)
                MenuTextureReload(w.menuTexBlock);
            else
            {
                Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29f1a8 /* "wepicon" */, -1);
                if (texture)
                {
                    MenuTextureReload(texture->group);
                    w.weaponIconTexture = texture;
                }
            }
            int x2 = x + 2;
            Pointer<AttachList> entries = w.pbBoard->entries;
            int values = 0;
            for (int i = 0; turn(i < int(n)); i++)
            {
                int itemId = entries[i].itemId;
                if (itemId >= 91 && itemId < 95)
                    values = Element(AttachList, values, int(AddressOf(entries + i - 6, elements[itemId * 2 + 2]).address));
                if (itemId == 90)
                    values = entries[i].weaponId;
                DrawIconParts(itemId, x2, y2, z, alpha, scale, values);
                x2 += 40;
                if (i % 5 == 4)
                {
                    x2 = x + 2;
                    y2 += 40;
                }
            }
            return;
        }
        default:
        {
            int n3 = n2 - 2;
            int x2 = n3;
            for (int i = 0; turn(i < 120); i++)
            {
                DrawAtoraParts(x2, y2, int16_t(w.pbBoard->atoraParts[i]), z, alpha - 4, scale);
                x2 += 40;
                if (i % 5 == 4)
                {
                    x2 = n3;
                    y2 += 40;
                }
            }
            return;
        }
        }
    }

    // void InitPersonalBoardMode(CUserStatus *, PERSONAL_BOARD *, int, int): the personal board opened for a character:
    // its board and weapons (pbBoard, pbWeapons), the items' trash marks.
    DC_FUNCTION(0x22e740, "InitPersonalBoardMode__FP11CUserStatusP14PERSONAL_BOARDii", void, InitPersonalBoardMode, (Pointer<CDngStatusData> pbWeapons, Pointer<PersonalBoard> pbBoard, int page, int tab))
    {
        World &w = world();
        w.pbWeapons = pbWeapons;
        w.pbBoard = pbBoard;
        if (!w.perBrdTexture)
            w.perBrdTexture = CTextureManager_GetTexture2(TexManager, 0x29f1c8 /* "perbrd" */, -1);
        w.pbBoard->page = page;
        w.pbBoard->tab = tab;
        w.pbBoard->cursor = 0;
        w.pbBoard->topRow = 0;
        w.pbBoard->itemPack = AddressOf(w.pbWeapons, packSize).as<ItemPack>();
        w.pbBoard->entries = AddressOf(w.pbWeapons, attachStock[0]);
        int n = PersonalRetMax(w.pbBoard->tab) / 5;
        if (n <= 0)
            n = 1;
        Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
        int topRow = pbBoard2->topRow;
        pbBoard2->scrollY = Float(127 - topRow * 40);
        Pointer<PersonalBoard> pbBoard3 = w.pbBoard;
        pbBoard3->barY = 140.0f + 114.0f * Float(pbBoard3->topRow) / Float(n);
        w.pbBoard->keyMode = 1;
        InitHaveData(AddressOf(w.pbBoard, gap030[0]));
        InitHaveWep(AddressOf(w.pbBoard, gap042[2]));
        w.pbBoard->heldEquipSlot = -1;
        w.pbBoard->half1C = 0;
        w.pbBoard->word20 = 0;
        DeleteMenuTrushMark();
        int n2 = -1;
        Pointer<CDngStatusData> pbWeapons2 = w.pbWeapons;
        if (!pbWeapons2->stockFull)
            return;
        Pointer<PersonalBoard> pbBoard4 = w.pbBoard;
        Pointer<ItemPack> itemPack = pbBoard4->itemPack;
        if (itemPack->items[itemPack->size] >= 132)
            n2 = 0;
        if (int16_t(*(pbBoard4->entries + 41).as<uint16_t>()) >= 81)
            n2 = 2;
        for (int charaWeapon = 0; turn(charaWeapon < 6); charaWeapon++)
        {
            if (pbWeapons2->charaWeapons[charaWeapon].weapons[10].weaponId >= 257)
                return;
        }
        if (!int16_t(n2))
        {
            SetMenuTrushMark(itemPack);
            return;
        }
    }

    // void DrawMenuVibeItem(int, int, int, int, int): an item's vibration mark drawn.
    DC_FUNCTION(0x22e180, "DrawMenuVibeItem__Fiiiii", void, DrawMenuVibeItem, (int x, int a1, int a2, int a3, int alpha))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        Pointer<int> u(frame + 0x98);
        Pointer<int> value(frame + 0x9c);
        World &w = world();
        int x2 = x + a2;
        int y = a1 + a3;
        int haveItemId = w.pbBoard->haveItemId;
        *intRect = {128, 40, 32, 32};
        Pointer<CTexture> retCTex = RetCTex(haveItemId, u, value);
        if (!retCTex)
            return;
        DrawObjectVibe(x + 4, a1 + 2, CTextureManager_GetTexture2(TexManager, 0x29f1c0 /* "StayTex" */, -1), intRect, 0, 80);
        int y2 = *value;
        *intRect2 = {*u, y2, 32, 32};
        DrawObjectVibe(x2 + 4, y + 2, retCTex, intRect2, 0, 80);
        DrawObjectVibe(x2, y, retCTex, intRect2, 128, 128);
        int attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(w.pbBoard, gap042[250]));
        int item = int16_t(haveItemId);
        if (item == 90)
            attachVolumeForMsg = w.pbBoard->haveAttachWeaponId;
        DrawAttachNumberOrWeapon(x2, y, 0, 640, item, attachVolumeForMsg, 128, 1);
    }

    // int BoardModeChangeKey(): the board's mode changed by the keys.
    DC_FUNCTION(0x22e9b0, "BoardModeChangeKey__Fv", int, BoardModeChangeKey, ())
    {
        World &w = world();
        int tab = w.pbBoard->tab;
        if (CGamePad_Down(GamePad, 5))
        {
            Pointer<PersonalBoard> pbBoard = w.pbBoard;
            int page = pbBoard->page;
            if (page != 1 && page != 2 && !page)
            {
                pbBoard->tab--;
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (pbBoard2->tab < 0)
                    pbBoard2->tab = 2;
            }
        }
        if (CGamePad_Down(GamePad, 10))
        {
            Pointer<PersonalBoard> pbBoard = w.pbBoard;
            int page = pbBoard->page;
            if (page != 1 && page != 2 && !page)
            {
                pbBoard->tab++;
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (pbBoard2->tab >= 3)
                    pbBoard2->tab = 0;
            }
        }
        if (tab != w.pbBoard->tab)
            return 1;
        return 0;
    }

    // void PersonalBoardLimmitCheck(): the board's entries checked against its limits.
    DC_FUNCTION(0x22eae0, "PersonalBoardLimmitCheck__Fv", void, PersonalBoardLimmitCheck, ())
    {
        World &w = world();
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int personalRetMax = PersonalRetMax(pbBoard->tab);
        int topRow = w.pbBoard->topRow;
        int n = personalRetMax / 5;
        int topRow2 = n - 4;
        if (topRow2 < 0)
            topRow2 = 0;
        if (personalRetMax - 1 >= pbBoard->cursor)
        {
            if (topRow2 >= topRow)
                return;
            if (topRow2 < 0)
                topRow2 = 0;
            for (;;)
            {
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (topRow2 >= pbBoard2->topRow)
                    return;
                loopTurned();
                pbBoard2->topRow--;
            }
        }
        int cursor;
        for (;;)
        {
            cursor = pbBoard->cursor;
            if (cursor < personalRetMax)
                break;
            loopTurned();
            pbBoard->cursor -= 5;
        }
        w.pbBoard->topRow = cursor / 5 - 3;
        Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
        if (pbBoard2->topRow < 0)
            pbBoard2->topRow = 0;
        Pointer<PersonalBoard> pbBoard3 = w.pbBoard;
        int topRow3 = pbBoard3->topRow;
        pbBoard3->scrollY = Float(127 - topRow3 * 40);
        if (n <= 0)
            n = 4;
        Pointer<PersonalBoard> pbBoard4 = w.pbBoard;
        pbBoard4->barY = 140.0f + 114.0f * Float(pbBoard4->topRow) / Float(n);
    }

    // int PersonalBoardKeySub(): the board's keys: the cursor and the entry chosen.
    DC_FUNCTION(0x22ec80, "PersonalBoardKeySub__Fv", int, PersonalBoardKeySub, ())
    {
        World &w = world();
        int flag = 0;
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int keyMode = pbBoard->keyMode;
        int personalRetMax = PersonalRetMax(pbBoard->tab);
        if (CGamePad_Down(GamePad, 4096))
        {
            int keyMode2 = w.pbBoard->keyMode;
            if (keyMode2 != 2 && keyMode2 == 1)
            {
                int cursor = pbBoard->cursor;
                if (cursor >= 5)
                    pbBoard->cursor = cursor - 5;
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (pbBoard->cursor / 5 < pbBoard2->topRow)
                    pbBoard2->topRow--;
            }
        }
        if (CGamePad_Down(GamePad, 16384))
        {
            int keyMode2 = w.pbBoard->keyMode;
            if (keyMode2 != 2 && keyMode2 == 1)
            {
                int cursor = pbBoard->cursor;
                if (cursor < personalRetMax - 5)
                    pbBoard->cursor = cursor + 5;
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (pbBoard2->topRow + 3 < pbBoard->cursor / 5)
                    pbBoard2->topRow++;
            }
        }
        if (CGamePad_Down(GamePad, 8192))
        {
            Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
            if (pbBoard2->keyMode == 1)
            {
                int cursor = pbBoard->cursor;
                int n = cursor % 5;
                if (n < 4)
                    pbBoard->cursor = cursor + 1;
                else if (n == 4 && pbBoard2->page != 2)
                    pbBoard2->keyMode = 2;
            }
        }
        if (CGamePad_Down(GamePad, 32768))
        {
            Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
            int keyMode2 = pbBoard2->keyMode;
            if (keyMode2 != 1)
            {
                if (keyMode2 == 2)
                    pbBoard2->keyMode = 1;
            }
            else
            {
                int cursor = pbBoard->cursor;
                if (!(cursor % 5))
                    flag = 1;
                else
                    pbBoard->cursor = cursor - 1;
            }
        }
        if (keyMode == w.pbBoard->keyMode)
            return flag;
        ComMenuSePlay(0);
        return flag;
    }

    // int PersonalBoardItemPush(IHAVEITEM *, int): an item put on the board.
    DC_FUNCTION(0x22ef90, "PersonalBoardItemPush__FP9IHAVEITEMi", int, PersonalBoardItemPush, (Pointer<HaveItem> haveItem, int item))
    {
        World &w = world();
        int whatIsKindofItem = WhatIsKindofItem(haveItem->itemId);
        if (whatIsKindofItem && whatIsKindofItem >= 0)
            return 0;
        Pointer<ItemPack> itemPack = w.pbBoard->itemPack;
        int n = int(AddressOf(itemPack, counts[item]).address);
        if (MenuTrushMark->marks[item] == 1)
            return 0;
        MenuDataSwap2(AddressOf(itemPack, items[item]), AddressOf(haveItem, itemId));
        MenuDataSwap2(n, AddressOf(haveItem, count));
        if (haveItem->itemId >= 81)
        {
            haveItem->kind = 0;
            haveItem->fromSlot = w.pbBoard->cursor;
        }
        if (haveItem->itemId < 132 && itemPack->items[item] < 132)
            return 0;
        return 1;
    }

    // int PersonalBoardWeaponPush(IHAVEITEM *, int): a weapon put on the board.
    DC_FUNCTION(0x22f0a0, "PersonalBoardWeaponPush__FP9IHAVEITEMi", int, PersonalBoardWeaponPush, (Pointer<HaveItem> menuHaveData, int fromSlot))
    {
        World &w = world();
        int n = 0;
        int whatIsKindofItem = WhatIsKindofItem(menuHaveData->itemId);
        int charaWeapon = fromSlot / 10;
        int weapon = fromSlot % 10;
        Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
        int weaponId = pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId;
        if (!whatIsKindofItem)
        {
            if (weaponId < 257)
                return 0;
            if (menuHaveData->itemId == 177)
            {
                Float whp = Float(pbWeapons->charaWeapons[charaWeapon].weapons[weapon].maxWhp);
                if (pbWeapons->charaWeapons[charaWeapon].weapons[weapon].whp < whp)
                {
                    pbWeapons->charaWeapons[charaWeapon].weapons[weapon].whp = whp;
                    if (pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId == GetDefaultWeaponNo(charaWeapon))
                    {
                        pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId++;
                        WepDataListToHaveCopy(pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId, AddressOf(pbWeapons, charaWeapons[charaWeapon].weapons[weapon]));
                    }
                    InitHaveData(menuHaveData);
                    n = 2;
                }
            }
            if (menuHaveData->itemId == 178 && pbWeapons->charaWeapons[charaWeapon].weapons[weapon].abs < GetWeaponMaxExp(AddressOf(pbWeapons, charaWeapons[charaWeapon].weapons[weapon])) && pbWeapons->charaWeapons[charaWeapon].weapons[weapon].level < 99)
            {
                int weaponId2 = pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId;
                if (weaponId2 != GetDefaultWeaponNo(charaWeapon))
                {
                    if (weaponId2 != 268)
                        n = 2;
                    else if (GetMenuHebikiriFlag())
                        n = 2;
                }
            }
        }
        if (whatIsKindofItem == 1 || whatIsKindofItem < 0)
        {
            if (whatIsKindofItem == 1)
            {
                int whoIsWeaponEquip = WhoIsWeaponEquip(menuHaveData->itemId);
                if (whoIsWeaponEquip != charaWeapon)
                    n = 0;
                else
                {
                    int itemId = menuHaveData->itemId;
                    int weaponId2 = pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId;
                    MenuDataSwap4(AddressOf(w.pbBoard, gap042[2]), AddressOf(pbWeapons, charaWeapons[charaWeapon].weapons[weapon]));
                    menuHaveData->itemId = weaponId2;
                    pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId = itemId;
                    Pointer<CDngStatusData> pbWeapons2 = w.pbWeapons;
                    if (weapon == pbWeapons2->weaponSlots[whoIsWeaponEquip])
                    {
                        w.pbBoard->heldEquipSlot = weapon;
                        w.pbWeapons->weaponSlots[whoIsWeaponEquip] = -1;
                    }
                    else if (w.pbBoard->heldEquipSlot >= 0)
                    {
                        pbWeapons2->weaponSlots[whoIsWeaponEquip] = weapon;
                        w.pbBoard->heldEquipSlot = -1;
                    }
                    n = 1;
                    menuHaveData->kind = 1;
                    menuHaveData->fromSlot = fromSlot;
                }
            }
            else
            {
                w.pbBoard->heldEquipSlot = -1;
                if (weapon == w.pbWeapons->weaponSlots[charaWeapon])
                {
                    w.pbBoard->heldEquipSlot = weapon;
                    w.pbWeapons->weaponSlots[charaWeapon] = -1;
                }
                menuHaveData->kind = 1;
                menuHaveData->fromSlot = fromSlot;
                menuHaveData->itemId = uint16_t(pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId);
                memcpy(AddressOf(w.pbBoard, gap042[2]), AddressOf(pbWeapons, charaWeapons[charaWeapon].weapons[weapon]), 248);
                InitHaveWep(AddressOf(pbWeapons, charaWeapons[charaWeapon].weapons[weapon]));
                pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId = 0;
                if (pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId >= 257 || menuHaveData->itemId >= 257)
                    n = 1;
            }
        }
        return n;
    }

    // int PersonalBoardAttachPush(IHAVEITEM *, int): an attachment put on the board.
    DC_FUNCTION(0x22f3f0, "PersonalBoardAttachPush__FP9IHAVEITEMi", int, PersonalBoardAttachPush, (Pointer<HaveItem> haveItem, int fromSlot))
    {
        World &w = world();
        int whatIsKindofItem = WhatIsKindofItem(haveItem->itemId);
        if (whatIsKindofItem != 2 && whatIsKindofItem >= 0)
            return 0;
        haveItem->kind = 2;
        haveItem->fromSlot = fromSlot;
        Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
        int itemId = haveItem->itemId;
        int itemId2 = pbWeapons->attachStock[fromSlot].itemId;
        MenuDataSwap5(AddressOf(pbWeapons, attachStock[fromSlot]), AddressOf(w.pbBoard, gap042[250]));
        haveItem->itemId = itemId2;
        pbWeapons->attachStock[fromSlot].itemId = itemId;
        if (haveItem->itemId < 81 && pbWeapons->attachStock[fromSlot].itemId < 81)
            return 0;
        return 1;
    }

    // void PersonalBoardItemGetorSwap(int): the entry got or swapped by its kind.
    DC_FUNCTION(0x22f4d0, "PersonalBoardItemGetorSwap__Fi", int, PersonalBoardItemGetorSwap, (int cursor))
    {
        Pointer<PersonalBoard> pbBoard = world().pbBoard;
        int n = int(AddressOf(pbBoard, gap030[0]).address);
        int tab = pbBoard->tab;
        if (tab == 2)
            return PersonalBoardAttachPush(n, cursor);
        if (tab == 1)
            return PersonalBoardWeaponPush(n, cursor);
        if (tab)
            return 0;
        return PersonalBoardItemPush(n, cursor);
    }

    // void PersonalBoardItemCancel(): the entry being placed given back.
    DC_FUNCTION(0x22f550, "PersonalBoardItemCancel__Fv", void, PersonalBoardItemCancel, ())
    {
        World &w = world();
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int menuHaveData = int(AddressOf(pbBoard, gap030[0]).address);
        int haveFromSlot = pbBoard->haveFromSlot;
        switch (int(pbBoard->haveKind))
        {
        case 0:
        {
            int itemPack = pbBoard->itemPack.address + (haveFromSlot << 1);
            MenuDataSwap2(itemPack + 14, menuHaveData + 16);
            MenuDataSwap2(itemPack + 220, menuHaveData + 18);
            break;
        }
        case 1:
        {
            int haveItemId = Member(PersonalBoard, haveItemId, uint32_t(menuHaveData + 16));
            if (haveItemId >= 257)
            {
                int weaponSlot = haveFromSlot / 10;
                int heldEquipSlot = haveFromSlot % 10;
                Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
                int weaponId = pbWeapons->charaWeapons[weaponSlot].weapons[heldEquipSlot].weaponId;
                MenuDataSwap4(AddressOf(pbBoard, gap042[2]), AddressOf(pbWeapons, charaWeapons[weaponSlot].weapons[heldEquipSlot]));
                Member(PersonalBoard, haveItemId, uint32_t(menuHaveData + 16)) = weaponId;
                pbWeapons->charaWeapons[weaponSlot].weapons[heldEquipSlot].weaponId = haveItemId;
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (pbBoard2->heldEquipSlot >= 0)
                {
                    w.pbWeapons->weaponSlots[weaponSlot] = pbBoard2->heldEquipSlot;
                    w.pbBoard->heldEquipSlot = -1;
                }
                else if (heldEquipSlot == w.pbWeapons->weaponSlots[weaponSlot])
                {
                    pbBoard2->heldEquipSlot = heldEquipSlot;
                    w.pbWeapons->weaponSlots[weaponSlot] = -1;
                }
            }
            break;
        }
        case 2:
        {
            Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
            int haveItemId = Member(PersonalBoard, haveItemId, uint32_t(menuHaveData + 16));
            int itemId = pbWeapons->attachStock[haveFromSlot].itemId;
            MenuDataSwap5(AddressOf(pbWeapons, attachStock[haveFromSlot]), AddressOf(pbBoard, gap042[250]));
            Member(PersonalBoard, haveItemId, uint32_t(menuHaveData + 16)) = itemId;
            pbWeapons->attachStock[haveFromSlot].itemId = haveItemId;
            break;
        }
        }
        if (Member(PersonalBoard, haveItemId, uint32_t(menuHaveData + 16)) >= 81)
            return;
        InitHaveData(menuHaveData);
        InitHaveWep(AddressOf(w.pbBoard, gap042[2]));
        w.pbBoard->heldEquipSlot = -1;
    }

    // int PersonalRetMax(int kind): the board's limit for a kind (40 or 120).
    DC_FUNCTION(0x22f760, "PersonalRetMax__Fi", int, PersonalRetMax, (int kind))
    {
        if (uint32_t(kind) >= 9)
            return 0;
        jumpTable();
        switch (kind)
        {
        case 0:
            return world().pbBoard->itemPack->size;
        case 1:
            return 60;
        case 2:
            return 40;
        default:
            return 120;
        }
    }

    // void DrawPersonalBoard(int, int, int, int, int): the personal board drawn.
    DC_FUNCTION(0x22f7d0, "DrawPersonalBoard__Fiiiii", void, DrawPersonalBoard, (int a0, int a1, int kind, int alpha, int a4))
    {
        World &w = world();
        int personalRetMax = PersonalRetMax(kind);
        int z = a1 + 9;
        uint32_t alpha2 = z + 160;
        int n = a0 + 19;
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int topRow = pbBoard->topRow;
        Float scrollY = pbBoard->scrollY;
        pbBoard->scrollY = scrollY + (Float(a1 + 6 - topRow * 40) - scrollY) / 4.0f;
        Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
        int bagScrollY = fptosi(pbBoard2->scrollY);
        int page = pbBoard2->page;
        if (!page || page == 2)
            MenuTextureReload(w.perBrdTexture->group);
        int n2 = 0;
        if (kind == 1)
            n2 = 2;
        DrawPerBoardDraw(n2, personalRetMax, n, bagScrollY, z, alpha2, w.perBrdTexture, alpha);
        int page2 = w.pbBoard->page;
        if (page2)
        {
            if (page2 == 2)
                MenuTextureReload(w.perBrdTexture->group);
        }
        else
            MenuTextureReload(w.menuTexture);
        CommonIconDraw(kind, personalRetMax, n + 2, bagScrollY + 6, z, alpha2, alpha);
        MenuTextureReload(w.perBrdTexture->group);
        PersonalBoardOptionDraw(kind, personalRetMax, a0, a1, w.perBrdTexture, alpha);
    }

    // void PersonalBoardOptionDraw(int, int, int, int, CTexture *, int): the board's option row drawn.
    DC_FUNCTION(0x230140, "PersonalBoardOptionDraw__FiiiiP8CTexturei", void, PersonalBoardOptionDraw, (int chosen, int personalRetMax, int x, int y, Pointer<CTexture> texture, int alpha))
    {
        PersonalBoardTagDraw(chosen, x, y, texture, 0, alpha);
        PersonalBoardDrawWaku(x, y, texture, alpha);
        Pointer<PersonalBoard> pbBoard = world().pbBoard;
        PersonalBoardScrlBarDraw(personalRetMax, x, y, AddressOf(pbBoard, barY), uint8_t(pbBoard->topRow), texture, alpha);
        PersonalBoardMaxDraw(personalRetMax, x, y, texture, alpha);
    }

    // void PersonalBoardMaxDraw(int, int, int, CTexture *, int): the board's counts against their limits drawn.
    DC_FUNCTION(0x2309c0, "PersonalBoardMaxDraw__FiiiP8CTexturei", void, PersonalBoardMaxDraw, (int personalRetMax, int x, int y, Pointer<CTexture> texture, int alpha))
    {
        Frame<0xc0> frame;
        Pointer<ScreenRect> screenRect(frame + 0x80);
        Pointer<int> nowModeMaxNum2(frame + 0xbc);
        World &w = world();
        DrawMenu2DSprite(texture, Rect(x + 210, y - 39, 48, 47), Rect(256, 144, 48, 48), alpha);
        copyBytes(screenRect, 0x2955d0, 16);
        int penX = x + 247;
        int y2 = y - 14;
        if (w.pbBoard->page == 2)
            penX += 2;
        DrawMenuNumber(personalRetMax, penX, y2, texture, screenRect, 1, alpha);
        int penX2 = x + 244;
        int y3 = y - 34;
        int nowModeMaxNum = 0;
        *nowModeMaxNum2 = 0;
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int tab = pbBoard->tab;
        if (uint32_t(tab) < 9)
        {
            jumpTable();
            switch (tab)
            {
            case 0:
            case 1:
            case 2:
            {
                nowModeMaxNum = GetNowModeMaxNum(tab, nowModeMaxNum2);
                int haveItemId = w.pbBoard->haveItemId;
                if (haveItemId >= 81)
                {
                    int whatIsKindofItem = WhatIsKindofItem(haveItemId);
                    if (whatIsKindofItem == w.pbBoard->tab)
                        nowModeMaxNum++;
                }
                if (personalRetMax < nowModeMaxNum)
                    *nowModeMaxNum2 = 1;
                break;
            }
            default:
                for (int i = 0; turn(i < personalRetMax); i++)
                {
                    if (int16_t(pbBoard->atoraParts[i]) >= 0)
                        nowModeMaxNum++;
                }
                if (pbBoard->haveItemId >= 0)
                    nowModeMaxNum++;
                break;
            }
        }
        if (*nowModeMaxNum2)
            screenRect->y += screenRect->height;
        DrawMenuNumber(nowModeMaxNum, penX2, y3, texture, screenRect, 1, alpha);
    }

    // void CommonTrushDraw(int, int, int): the trash mark drawn.
    DC_FUNCTION(0x231060, "CommonTrushDraw__Fiii", void, CommonTrushDraw, (int x, int a1, int a2))
    {
        Frame<0x50> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        World &w = world();
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        *intRect = {400, 144, 48, 48};
        *intRect2 = {x, a1 + 1, 48, 47};
        if (pbBoard->half1C != 1)
        {
            if (pbBoard->keyMode == 2)
                intRect->x = 304;
            DrawMenu2DSprite(w.perBrdTexture, intRect2, intRect, a2);
            return;
        }
        int word20 = pbBoard->word20;
        if (word20 >= 4 && word20 < 13)
        {
            if (word20 >= 7 && word20 < 10)
                intRect->x += 48;
        }
        else
            intRect->x -= 48;
        DrawMenu2DSprite(w.perBrdTexture, intRect2, intRect, a2);
        pbBoard->word20++;
        if (word20 < 16)
            return;
        pbBoard->half1C = 0;
        pbBoard->word20 = 0;
    }

    // int IsEnableTrushThrow(int): whether the entry can be thrown away.
    DC_FUNCTION(0x2311a0, "IsEnableTrushThrow__Fi", int, IsEnableTrushThrow, (int item))
    {
        World &w = world();
        int n = 0;
        if (item >= 257)
        {
            int whoIsWeaponEquip = WhoIsWeaponEquip(item);
            Pointer<WeaponHave> weaponHave = AddressOf(w.pbWeapons, charaWeapons[whoIsWeaponEquip].weapons[0]);
            int defaultWeaponNo = GetDefaultWeaponNo(whoIsWeaponEquip);
            for (int i = 0; turn(i < 11); i++)
            {
                int weaponId = weaponHave[i].weaponId;
                if (weaponId == defaultWeaponNo || weaponId == defaultWeaponNo + 1)
                {
                    n = 1;
                    break;
                }
            }
            if (w.pbWeapons->partySize - 1 < whoIsWeaponEquip)
                n = 1;
            if (item == 268)
            {
                int menuHebikiriFlag = GetMenuHebikiriFlag();
                if (!menuHebikiriFlag)
                    n = menuHebikiriFlag;
            }
            if (w.pbBoard->heldEquipSlot >= 0)
                n = 0;
        }
        if (item < 81)
            return n;
        if (item >= 257)
            return n;
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        if (!commonItemInfo)
            return n;
        int kind = commonItemInfo->kind;
        if (kind != 1)
        {
            if (kind)
                return n;
            if (!GetAttachData(item))
                return n;
            return 1;
        }
        Pointer<UseItemData> itemData = GetItemData(item);
        if (!itemData)
            return n;
        if (itemData->kind & 16)
            return 0;
        return 1;
    }

    // int SearchBoardNowPosItemExist(int, int): whether the board holds an entry at a place.
    DC_FUNCTION(0x2314e0, "SearchBoardNowPosItemExist__Fii", int, SearchBoardNowPosItemExist, (int bagTab, int item))
    {
        World &w = world();
        if (bagTab == 2)
        {
            Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
            if (AddressOf(pbWeapons, attachStock[0]).address)
                return pbWeapons->attachStock[item].itemId;
            return -1;
        }
        if (bagTab != 1)
        {
            if (bagTab)
                return -1;
            Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
            if (!AddressOf(pbWeapons, packSize).address)
                return -1;
            return AddressOf(pbWeapons, packSize).as<ItemPack>()->items[item];
        }
        int weapon = item % 10;
        Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
        int charaWeapon = item / 10;
        if (int(AddressOf(pbWeapons, charaWeapons[charaWeapon].weapons[weapon]).address))
            return pbWeapons->charaWeapons[charaWeapon].weapons[weapon].weaponId;
        return -1;
    }

    // int GetBoardSpace(int, int *): the board's free space for a kind.
    DC_FUNCTION(0x2315c0, "GetBoardSpace__FiPi", int, GetBoardSpace, (int item, Pointer<int> a1))
    {
        World &w = world();
        int n = -1;
        if (item < 81)
            return -1;
        *a1 = WhatIsKindofItem(item);
        int personalRetMax = PersonalRetMax(*a1);
        switch (*a1)
        {
        case 0:
        {
            Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
            int i = 0;
            for (int slotCount = 0; turn(slotCount < 3); slotCount++)
                i += AddressOf(pbWeapons, packSize).as<ItemPack>()->slotCounts[slotCount];
            int item2 = 0;
            for (;;)
            {
                if (item2 >= personalRetMax - i)
                    return n;
                loopTurned();
                if (AddressOf(pbWeapons, packSize).as<ItemPack>()->items[item2] < 132 && !MenuTrushMark->marks[item2])
                    break;
                item2++;
            }
            n = item2;
            break;
        }
        case 1:
        {
            int whoIsWeaponEquip = WhoIsWeaponEquip(item);
            Pointer<WeaponHave> weaponHave = AddressOf(w.pbWeapons, charaWeapons[whoIsWeaponEquip].weapons[0]);
            int i = 0;
            for (;;)
            {
                if (i >= 10)
                    return n;
                loopTurned();
                if (weaponHave[i].weaponId < 257)
                    break;
                i++;
            }
            n = i + whoIsWeaponEquip * 10;
            break;
        }
        case 2:
        {
            Pointer<AttachList> pbWeapons = AddressOf(w.pbWeapons, attachStock[0]);
            int i = 0;
            for (;;)
            {
                if (i >= personalRetMax)
                    return n;
                loopTurned();
                if (pbWeapons[i].itemId < 81)
                    break;
                i++;
            }
            n = i;
            break;
        }
        }
        return n;
    }

    // void CommonMoneyBoardDraw(int, int, int, int): the money board drawn.
    DC_FUNCTION(0x231360, "CommonMoneyBoardDraw__Fiiii", void, CommonMoneyBoardDraw, (int x, int a1, int money, int alpha))
    {
        Frame<0xd0> frame;
        Pointer<ScreenRect> screenRect(frame + 0x60);
        World &w = world();
        int y = a1 + 2;
        DrawMenu2DSprite(w.perBrdTexture, Rect(x, y, 26, 27), Rect(352, 192, 26, 28), alpha);
        DrawMenu2DSprite(w.perBrdTexture, Rect(x + 26, y, 42, 27), Rect(378, 192, 32, 28), alpha);
        DrawMenu2DSprite(w.perBrdTexture, Rect(x + 68, y, 26, 27), Rect(410, 192, 26, 28), alpha);
        copyBytes(screenRect, 0x2955e0, 16);
        DrawMenuNumber(money, x + 85, a1 + 8, w.perBrdTexture, screenRect, 0, alpha);
    }

    // GetMainMenuRightHelpWinLangOffset(float &, float &, float &, float &): it calls GetMenuLangFlag.
    DC_FUNCTION(0x22e310, "GetMainMenuRightHelpWinLangOffset__FRfRfRfRf", int, GetMainMenuRightHelpWinLangOffset, (Pointer<Float> out, Pointer<Float> out2, Pointer<Float> out3, Pointer<Float> out4))
    {
        Frame<0xc0> frame;
        Pointer<MainMenuRightHelpWinLangFrame> mainMenuRightHelpWinLangFrame(frame + 0x0);
        copyBlock(AddressOf(mainMenuRightHelpWinLangFrame, langOffsets[0]), 0x2954f0, 112, 16);
        int menuLangFlag = GetMenuLangFlag();
        *out = mainMenuRightHelpWinLangFrame->langOffsets[menuLangFlag].x;
        *out2 = mainMenuRightHelpWinLangFrame->langOffsets[menuLangFlag].y;
        *out3 = mainMenuRightHelpWinLangFrame->langOffsets[menuLangFlag].z;
        *out4 = mainMenuRightHelpWinLangFrame->langOffsets[menuLangFlag].w;
        return 0;
    }

    // GetMainMenuRightHelpMsgLangOffset(int &, int &): it calls GetMenuLangFlag.
    DC_FUNCTION(0x22e3c0, "GetMainMenuRightHelpMsgLangOffset__FRiRi", int, GetMainMenuRightHelpMsgLangOffset, (Pointer<int> out, Pointer<int> out2))
    {
        Frame<0x40> frame;
        Pointer<HelpMsgLangOffsetFrame> helpMsgLangOffsetFrame(frame + 0x0);
        Float offsets45 = asFloat(helpMsgLangOffsets().offsets45);
        int offsets6 = helpMsgLangOffsets().offsets6;
        copyBytes(AddressOf(helpMsgLangOffsetFrame, offsets[0]), 0x295560, 8);
        *AddressOf(helpMsgLangOffsetFrame, offsets[4]).as<uint32_t>() = offsets45.bits;
        *AddressOf(helpMsgLangOffsetFrame, offsets[6]).as<uint16_t>() = offsets6;
        int menuLangFlag = GetMenuLangFlag();
        *out = helpMsgLangOffsetFrame->offsets[menuLangFlag].x;
        *out2 = helpMsgLangOffsetFrame->offsets[menuLangFlag].y;
        return 1;
    }

    // InitHaveData(IHAVEITEM *): it calls memset.
    DC_FUNCTION(0x22e440, "InitHaveData__FP9IHAVEITEM", void, InitHaveData, (int menuHaveData))
    {
        memset(menuHaveData, -1, 20);
    }

    // InitHaveWep(WEAPON_HAVE *): it calls memset.
    DC_FUNCTION(0x22e470, "InitHaveWep__FP11WEAPON_HAVE", void, InitHaveWep, (Pointer<WeaponHave> weaponHave))
    {
        memset(weaponHave, 0, 248);
        weaponHave->weaponId = -1;
    }

    // InitHaveAttach(ATTACH_LIST *): it calls memset.
    DC_FUNCTION(0x22e4b0, "InitHaveAttach__FP11ATTACH_LIST", void, InitHaveAttach, (Pointer<AttachList> attachList))
    {
        memset(attachList, 0, 32);
    }

    // MenuDataSwap(short *, short *): a leaf (no calls).
    DC_FUNCTION(0x22e4e0, "MenuDataSwap__FPsPs", void, MenuDataSwap2, (Pointer<int16_t> a0, Pointer<int16_t> a1))
    {
        if (!a0)
            return;
        if (!a1)
            return;
        int n = *a0;
        *a0 = uint16_t(*a1);
        *a1 = n;
    }

    // MenuDataSwap(int *, int *): a leaf (no calls).
    DC_FUNCTION(0x22e510, "MenuDataSwap__FPiPi", void, MenuDataSwap3, (Pointer<int> shopHaveItems, Pointer<int> a1))
    {
        if (!shopHaveItems)
            return;
        if (!a1)
            return;
        int n = *shopHaveItems;
        *shopHaveItems = *a1;
        *a1 = n;
    }

    // MenuDataSwap(WEAPON_HAVE *, WEAPON_HAVE *): it calls memcpy.
    DC_FUNCTION(0x22e540, "MenuDataSwap__FP11WEAPON_HAVEP11WEAPON_HAVE", void, MenuDataSwap4, (Pointer<WeaponHave> weaponHave, Pointer<WeaponHave> weaponHave2))
    {
        Frame<0x130> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        if (!weaponHave)
            return;
        if (!weaponHave2)
            return;
        memcpy(bytes, weaponHave, 248);
        memcpy(weaponHave, weaponHave2, 248);
        memcpy(weaponHave2, bytes, 248);
    }

    // MenuDataSwap(ATTACH_LIST *, ATTACH_LIST *): it calls memcpy.
    DC_FUNCTION(0x22e5d0, "MenuDataSwap__FP11ATTACH_LISTP11ATTACH_LIST", void, MenuDataSwap5, (Pointer<AttachList> attachList, Pointer<AttachList> attachList2))
    {
        Frame<0x50> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        if (!attachList)
            return;
        if (!attachList2)
            return;
        memcpy(bytes, attachList, 32);
        memcpy(attachList, attachList2, 32);
        memcpy(attachList2, bytes, 32);
    }

    // SetMenuTrushMark(ITEM_PACK *): a leaf (no calls).
    DC_FUNCTION(0x22e660, "SetMenuTrushMark__FP9ITEM_PACK", void, SetMenuTrushMark, (Pointer<ItemPack> itemPack))
    {
        int i = 0;
        for (int slotCount = 0; turn(slotCount < 3); slotCount++)
            i += itemPack->slotCounts[slotCount];
        for (int mark = itemPack->size - 1; turn(mark >= 0); mark--)
        {
            if (itemPack->items[mark] < 132 && i > 0)
            {
                MenuTrushMark->marks[mark] = 1;
                i--;
            }
            else
                MenuTrushMark->marks[mark] = 0;
        }
    }

    // DeleteMenuTrushMark(): it calls memset.
    DC_FUNCTION(0x22e710, "DeleteMenuTrushMark__Fv", void, DeleteMenuTrushMark, ())
    {
        memset(MenuTrushMark, 0, 100);
    }

    // PersonalBoardKey(): it calls BoardModeChangeKey, PersonalBoardLimmitCheck, PersonalBoardKeySub.
    DC_FUNCTION(0x22ef60, "PersonalBoardKey__Fv", int, PersonalBoardKey, ())
    {
        BoardModeChangeKey();
        PersonalBoardLimmitCheck();
        return PersonalBoardKeySub();
    }

    // PersonalBoardDrawWaku(int, int, CTexture *, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x22ffc0, "PersonalBoardDrawWaku__FiiP8CTexturei", void, PersonalBoardDrawWaku, (int x, int y, Pointer<CTexture> texture, int alpha))
    {
        DrawMenu2DSprite(texture, Rect(x, y + 1, 20, 191), Rect(0, 0, 20, 192), alpha);
        DrawMenu2DSprite(texture, Rect(x + 20, y + 1, 200, 19), Rect(20, 0, 200, 20), alpha);
        DrawMenu2DSprite(texture, Rect(x + 220, y + 1, 36, 191), Rect(220, 0, 36, 192), alpha);
        DrawMenu2DSprite(texture, Rect(x + 20, y + 161, 200, 31), Rect(20, 160, 200, 32), alpha);
    }

    // PersonalBoardScrlBarDraw(int, int, int, float &, unsigned char, CTexture *, int): it calls fptosi,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x230720, "PersonalBoardScrlBarDraw__FiiiRfUcP8CTexturei", void, PersonalBoardScrlBarDraw, (int personalRetMax, int x, int y, Pointer<Float> a3, int goodsFirstRow, Pointer<CTexture> texture, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        int x2 = x + 232;
        int n = personalRetMax / 5;
        if (n <= 0)
            n = 1;
        int n2 = fptosi(456.0f / Float(n) - 8.0f);
        int n3 = n2;
        if (114.0f < Float(n2))
            n3 = 105;
        *intRect = {174, 20, 8, 4};
        Float f;
        if (goodsFirstRow >= 0)
            f = Float(goodsFirstRow);
        else
        {
            Float f2 = Float(int((uint32_t(goodsFirstRow) >> 1) | (goodsFirstRow & 1)));
            f = f2 + f2;
        }
        Float f2 = *a3;
        Float y2 = f2 + (Float(y + 22) + 114.0f * f / Float(n) - f2) / 4.0f;
        *a3 = y2;
        DrawMenu2DSprite(texture, Rect(x2, fptosi(y2), 8, 4), intRect, alpha);
        intRect->y += 4;
        intRect2->x = x2;
        Float y3 = 4.0f + y2;
        intRect2->y = fptosi(y3);
        intRect2->w = 8;
        intRect2->h = n3 + 1;
        DrawMenu2DSprite(texture, intRect2, intRect, alpha);
        intRect->y += 4;
        DrawMenu2DSprite(texture, Rect(x2, fptosi(y3 + Float(n3)), 8, 4), intRect, alpha);
    }

    // DrawPersonalBoardBase(int, int, int, int, int, CTexture *, int): it calls MenuTextureClip, GetVif1Packet,
    // set2DSprite.
    DC_FUNCTION(0x230c00, "DrawPersonalBoardBase__FiiiiiP8CTexturei", void, DrawPersonalBoardBase, (int a0, int r5, int top, int bottom, int a4, Pointer<CTexture> texture, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<ArgSpills> argSpills(frame + 0xb8);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<MenuClipV> menuClipV(frame + 0xe0);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xe4);
        Pointer<SpriteRgba> spriteRgba(frame + 0xe8);
        Pointer<SpriteRgba> spriteRgba2(frame + 0xec);
        int x = a0;
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        Pointer<VillagerInfo> r52 = argSpills->r5;
        if (int(r52.address) < top - 39)
            return;
        if (bottom - 1 < int(r52.address))
            return;
        menuClipV->v = 20;
        menuClipHeight->height = 40;
        MenuTextureClip(AddressOf(argSpills, r5), menuClipV, menuClipHeight, top, bottom);
        int i = 9;
        spriteRgba->blue = 128;
        spriteRgba->green = 128;
        spriteRgba->red = 128;
        spriteRgba2->blue = 119;
        spriteRgba2->green = 119;
        spriteRgba2->red = 119;
        spriteRgba2->alpha = alpha;
        spriteRgba->alpha = alpha;
        for (int i2 = 0; turn(i2 < a4); i2++)
        {
            int height = menuClipHeight->height;
            int v = menuClipV->v;
            *intRect2 = {32, v, 40, height};
            Pointer<VillagerInfo> r53 = argSpills->r5;
            *intRect = {x, r53.address, 40, height};
            set2DSprite7(GetVif1Packet(), texture, intRect, intRect2, spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
            int red = spriteRgba2->red;
            spriteRgba->blue = red;
            spriteRgba->green = red;
            spriteRgba->red = red;
            int blue = red - i;
            spriteRgba2->blue = blue;
            spriteRgba2->green = blue;
            spriteRgba2->red = blue;
            i--;
            x += 40;
        }
    }

    // DrawPerBoardDraw(int, int, int, int, int, int, CTexture *, int): it calls DrawPersonalBoardBase, MenuTextureClip,
    // GetVif1Packet, set2DSprite.
    DC_FUNCTION(0x230dc0, "DrawPerBoardDraw__FiiiiiiP8CTexturei", void, DrawPerBoardDraw, (int a0, int personalRetMax, int a2, int bagScrollY, int top, int bottom, Pointer<CTexture> texture, int alpha))
    {
        Frame<0x110> frame;
        Pointer<IntRect> intRect(frame + 0xe0);
        Pointer<MenuClipY> menuClipY(frame + 0xfc);
        Pointer<MenuClipV> menuClipV(frame + 0x100);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x104);
        Pointer<SpriteRgba> spriteRgba(frame + 0x108);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x10c);
        uint32_t n = a2;
        uint32_t texture2 = texture.address;
        int r = bagScrollY;
        for (int i = 0; turn(i < 26); i++)
        {
            DrawPersonalBoardBase(n, r, top, bottom, 5, texture2, alpha);
            int flag = 0;
            if (a0 != 2)
            {
                if (a0 == 1 && i == 2)
                    flag = 1;
            }
            else
            {
                int i2 = i & 1;
                if (i < 0 && i2)
                    i2 -= 2;
                if (!i2 && i)
                    flag = 1;
            }
            if (flag)
            {
                int x = n - 4;
                menuClipY->y = r - 8;
                menuClipV->v = 60;
                menuClipHeight->height = 16;
                int y = menuClipY->y;
                if (y + 16 >= top && y < bottom)
                {
                    MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
                    int i2 = 9;
                    spriteRgba->blue = 128;
                    spriteRgba->green = 128;
                    spriteRgba->red = 128;
                    spriteRgba2->blue = 119;
                    spriteRgba2->green = 119;
                    spriteRgba2->red = 119;
                    spriteRgba2->alpha = alpha;
                    spriteRgba->alpha = alpha;
                    for (int i3 = 0; turn(i3 < 5); i3++)
                    {
                        int height = menuClipHeight->height;
                        int v = menuClipV->v;
                        *intRect = {32, v, 40, height};
                        int y2 = menuClipY->y;
                        set2DSprite7(GetVif1Packet(), texture2, Rect(x, y2, 40, height), intRect, spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
                        int red = spriteRgba2->red;
                        spriteRgba->blue = red;
                        spriteRgba->green = red;
                        spriteRgba->red = red;
                        int blue = red - i2;
                        spriteRgba2->blue = blue;
                        spriteRgba2->green = blue;
                        spriteRgba2->red = blue;
                        i2--;
                        x += 40;
                    }
                }
            }
            r += 40;
            if (bottom < r)
                return;
        }
    }
}
