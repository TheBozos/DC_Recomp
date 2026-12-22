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
    DC_FUNCTION(0x230210, "PersonalBoardTagDraw__FiiiP8CTextureii", void, PersonalBoardTagDraw, (int chosen, int x4, int y4, int tex3, int offset2, int alpha))
    {
        Frame<0x200> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0xa0) = 128;
        int page = w.pbBoard->page;
        if (page != 2)
        {
            if (page)
            {
                if (page != 1)
                    return;
                *Pointer<uint32_t>(frame + 0xa0) = 64;
            }
            int i = 0;
            int i2 = 0;
            while (turn(i2 < 3))
            {
                if (chosen != i)
                {
                    *Pointer<uint32_t>(frame + 0x150) = 256;
                    *Pointer<uint32_t>(frame + 0x154) = i * 48;
                    *Pointer<uint32_t>(frame + 0x158) = 256;
                    *Pointer<uint32_t>(frame + 0x15c) = 48;
                    *Pointer<uint32_t>(frame + 0x140) = x4;
                    *Pointer<uint32_t>(frame + 0x144) = y4 - 46;
                    *Pointer<uint32_t>(frame + 0x148) = 256;
                    *Pointer<uint32_t>(frame + 0x14c) = 47;
                    int vif1Packet = GetVif1Packet();
                    int n = *Pointer<uint8_t>(frame + 0xa0);
                    set2DSprite6(vif1Packet, tex3, frame + 0x140, frame + 0x150, n, n, n, alpha & 255);
                }
                i2++;
                i++;
            }
            *Pointer<uint32_t>(frame + 0x170) = 256;
            *Pointer<uint32_t>(frame + 0x174) = chosen * 48;
            *Pointer<uint32_t>(frame + 0x178) = 256;
            *Pointer<uint32_t>(frame + 0x17c) = 48;
            *Pointer<uint32_t>(frame + 0x160) = x4;
            *Pointer<uint32_t>(frame + 0x164) = y4 - 46;
            *Pointer<uint32_t>(frame + 0x168) = 256;
            *Pointer<uint32_t>(frame + 0x16c) = 47;
            DrawMenu2DSprite(tex3, frame + 0x160, frame + 0x170, alpha);
            int n = y4 - 76;
            Float f2 = asFloat(*Pointer<uint32_t>(0x295580 /* "EN4EN" */));
            int n2 = *Pointer<uint8_t>(0x295584 /* "N" */);
            *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x295570 /* "4EN4EN4EN4EN4EN4EN4EN" */);
            *Pointer<uint32_t>(frame + 0xe0 + 16) = f2.bits;
            *Pointer<uint8_t>(frame + 0xe0 + 20) = n2;
            Float f3 = asFloat(*Pointer<uint32_t>(0x2955a0 /* "4y" */));
            int n3 = *Pointer<uint8_t>(0x2955a4 /* "y" */);
            *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x295590);
            *Pointer<uint32_t>(frame + 0x100 + 16) = f3.bits;
            *Pointer<uint8_t>(frame + 0x100 + 20) = n3;
            Float f4 = asFloat(*Pointer<uint32_t>(0x2955c0));
            int n4 = *Pointer<uint8_t>(0x2955c4);
            *Pointer<Quad>(frame + 0x120) = *Pointer<Quad>(0x2955b0);
            *Pointer<uint32_t>(frame + 0x120 + 16) = f4.bits;
            *Pointer<uint8_t>(frame + 0x120 + 20) = n4;
            int n5 = chosen + (GetMenuLangFlag() * 3 + (frame + 0));
            int n6 = int8_t(*Pointer<uint8_t>(n5 + 224));
            int n7 = int8_t(*Pointer<uint8_t>(n5 + 256));
            int n8 = x4 + 18 + chosen * 68 + int8_t(*Pointer<uint8_t>(n5 + 288)) + offset2;
            if (offset2)
                return;
            *Pointer<uint32_t>(frame + 0x190) = n7;
            *Pointer<uint32_t>(frame + 0x194) = 192;
            *Pointer<uint32_t>(frame + 0x198) = n6;
            *Pointer<uint32_t>(frame + 0x19c) = 28;
            *Pointer<uint32_t>(frame + 0x180) = n8;
            *Pointer<uint32_t>(frame + 0x184) = n + 1;
            *Pointer<uint32_t>(frame + 0x188) = n6;
            *Pointer<uint32_t>(frame + 0x18c) = 27;
            DrawMenu2DSprite(tex3, frame + 0x180, frame + 0x190, alpha);
            return;
        }
        int atoraVilTag = w.atoraVilTag;
        if (!atoraVilTag)
            return;
        MenuTextureReload(*Pointer<int16_t>(atoraVilTag));
        *Pointer<uint32_t>(frame + 0xb0) = 0;
        int i = 2;
        int atoraMaxVillage = GetAtoraMaxVillage();
        int n = 1;
        *Pointer<uint32_t>(frame + 0xc0) = 0;
        int n2 = y4 - 48;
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
                    *Pointer<uint32_t>(frame + 0xb0) = 1;
                else if (n == -1)
                    *Pointer<uint32_t>(frame + 0xb0) = 1;
                else if (n == 1)
                {
                    n = -1;
                    i = atoraMaxVillage;
                }
            }
            int n3 = i - 3;
            *Pointer<uint32_t>(frame + 0xd0) = x4 + n3 * 26;
            if (*Pointer<uint32_t>(frame + 0xb0))
            {
                *Pointer<uint32_t>(frame + 0x1b0) = 0;
                *Pointer<uint32_t>(frame + 0x1b4) = 144;
                *Pointer<uint32_t>(frame + 0x1b8) = 256;
                *Pointer<uint32_t>(frame + 0x1bc) = 20;
                *Pointer<uint32_t>(frame + 0x1a0) = x4;
                *Pointer<uint32_t>(frame + 0x1a4) = y4 - 18;
                *Pointer<uint32_t>(frame + 0x1a8) = 256;
                *Pointer<uint32_t>(frame + 0x1ac) = 19;
                DrawMenu2DSprite(w.atoraVilTag, frame + 0x1a0, frame + 0x1b0, alpha);
                *Pointer<uint32_t>(frame + 0xa0) = 128;
            }
            int i2 = n3 & 1;
            if (n3 < 0 && i2)
                i2 -= 2;
            *Pointer<uint32_t>(frame + 0x1d0) = i2 * 96;
            *Pointer<uint32_t>(frame + 0x1d4) = (n3 >> 1) * 48;
            *Pointer<uint32_t>(frame + 0x1d8) = 96;
            *Pointer<uint32_t>(frame + 0x1dc) = 48;
            *Pointer<uint32_t>(frame + 0x1c0) = *Pointer<uint32_t>(frame + 0xd0);
            *Pointer<uint32_t>(frame + 0x1c4) = n2 + 2;
            *Pointer<uint32_t>(frame + 0x1c8) = 96;
            *Pointer<uint32_t>(frame + 0x1cc) = 47;
            int vif1Packet = GetVif1Packet();
            int n4 = *Pointer<uint8_t>(frame + 0xa0);
            set2DSprite6(vif1Packet, w.atoraVilTag, frame + 0x1c0, frame + 0x1d0, n4, n4, n4, alpha & 255);
            if (*Pointer<uint32_t>(frame + 0xb0))
                break;
            ++*Pointer<uint32_t>(frame + 0xc0);
        } while (int(*Pointer<uint32_t>(frame + 0xc0)) < 7);
        *Pointer<uint32_t>(frame + 0x1f0) = 0;
        *Pointer<uint32_t>(frame + 0x1f4) = (chosen - 3) * 40;
        *Pointer<uint32_t>(frame + 0x1f8) = 256;
        *Pointer<uint32_t>(frame + 0x1fc) = 40;
        *Pointer<uint32_t>(frame + 0x1e0) = x4;
        *Pointer<uint32_t>(frame + 0x1e4) = y4 - 89;
        *Pointer<uint32_t>(frame + 0x1e8) = 256;
        *Pointer<uint32_t>(frame + 0x1ec) = 39;
        DrawMenu2DSprite(w.atoraVilName, frame + 0x1e0, frame + 0x1f0, alpha);
    }

    // void CommonIconDraw(int kind, int count, int x, int y, int z, int alpha, int scale): a grid of icons, five to
    // a row 40 pixels apart. By kind: 0 the items (the list at the board's + 0x24 + 0xE, a mark on the ones not set,
    // 0x1DA9010's bytes), 1 the weapons (the "wepicon" texture reloaded, kept native: world.h: weaponIconTexture;
    // per character's table of ten, the equipped one marked), 2 the board's entries (+ 0x28, 32 bytes each, the
    // icon by the item number: 91..94 and 90 read their own), 3..8 the 120 atora parts (+ 0x2C). s3 x, s1 y, s5 z,
    // s4 alpha, s6 scale; sp + 0xEC the count, sp + 0xA0 x + 4, sp + 0xB0 the characters, sp + 0xC0 an icon,
    // sp + 0xD0 the character's weapons.
    DC_FUNCTION(0x22fad0, "CommonIconDraw__Fiiiiiii", void, CommonIconDraw, (int kind, int count2, int x4, int y4, int z, int alpha, int scale))
    {
        World &w = world();
        uint32_t n = count2;
        uint32_t n2 = x4 + 4;
        int i = y4;
        if (uint32_t(kind) >= 9)
            return;
        jumpTable();
        switch (kind)
        {
        case 0:
        {
            // 0: the items (the board's + 0x24's list at + 0xE), each not set marked.
            int i2 = x4;
            Pointer<ItemPack> itemPack = w.pbBoard->itemPack;
            int i3 = 0;
            for (int i4 = 0; turn(i4 < 3); i4++)
                i3 += itemPack->slotCounts[i4];
            for (int i4 = 0; turn(i4 < int(n)); i4++)
            {
                DrawIconParts(itemPack->items[i4], i2, i, z, alpha, scale, 0);
                if (MenuTrushMark->marks[i4])
                    DrawDontSetItemMark(i2, i, z, alpha, scale);
                i2 += 40;
                if (i4 % 5 == 4)
                {
                    i2 = x4;
                    i += 40;
                }
            }
            return;
        }
        case 1:
        {
            // 1: the weapons, ten to a character (0xAA8 bytes each from + 0x450C); fp the character.
            int i2 = 0;
            uint32_t n3 = AddressOf(w.pbWeapons, charaWeapons[0]).address;
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29f1a8 /* "wepicon" */, -1));
            if (texture2)
            {
                MenuTextureReload(texture2->group);
                w.weaponIconTexture = texture2;
            }
            int i3 = n2;
            uint32_t partySize = w.pbWeapons->partySize;
            for (int i4 = 0; turn(i4 < int(n)); i4++)
            {
                int n4 = i4 % 10;
                uint32_t weaponId = Pointer<WeaponHave>(n3 + n4 * 248)->weaponId;
                int n5 = i4 / 10;
                int weaponSlots = Pointer<CDngStatusData>(n5 + w.pbWeapons.address)->weaponSlots[0];
                if (int(partySize) >= n5 + 1 && weaponSlots >= 0 && n4 == weaponSlots)
                {
                    // The character's equipped weapon: its mark (DrawNowEquipWeaponMark), then the icons' texture again.
                    DrawNowEquipWeaponMark(i3 - 2, i - 4, z + 1, alpha, scale);
                    if (texture2)
                        MenuTextureReload(texture2->group);
                }
                DrawIconParts(weaponId, i3, i, z, alpha, scale, 0);
                i3 += 40;
                if (i4 % 5 == 4)
                {
                    i3 = n2;
                    i += 40;
                    if (i4 && n4 == 9)
                    {
                        // A character's ten done: the next one's weapons.
                        i2++;
                        n3 = int(AddressOf(w.pbWeapons, charaWeapons[i2]).address);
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
                Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29f1a8 /* "wepicon" */, -1));
                if (texture2)
                {
                    MenuTextureReload(texture2->group);
                    w.weaponIconTexture = texture2;
                }
            }
            int i2 = x4 + 2;
            Pointer<AttachList> entries = w.pbBoard->entries;
            int values = 0;
            for (int i3 = 0; turn(i3 < int(n)); i3++)
            {
                int itemId = entries[i3].itemId;
                if (itemId >= 91 && itemId < 95)
                    values = Element(AttachList, values, itemId * 2 + (entries.address + i3 * 32) - 174);
                if (itemId == 90)
                    values = entries[i3].weaponId;
                DrawIconParts(itemId, i2, i, z, alpha, scale, values);
                i2 += 40;
                if (i3 % 5 == 4)
                {
                    i2 = x4 + 2;
                    i += 40;
                }
            }
            return;
        }
        default:
        {
            int n3 = n2 - 2;
            int i2 = n3;
            for (int i3 = 0; turn(i3 < 120); i3++)
            {
                DrawAtoraParts(i2, i, int16_t(*Pointer<uint16_t>(w.pbBoard->atoraParts + i3 * 2)), z, alpha - 4, scale);
                i2 += 40;
                if (i3 % 5 == 4)
                {
                    i2 = n3;
                    i += 40;
                }
            }
            return;
        }
        }
    }

    // void InitPersonalBoardMode(CUserStatus *, PERSONAL_BOARD *, int, int): the personal board opened for a character:
    // its board and weapons (pbBoard, pbWeapons), the items' trash marks.
    DC_FUNCTION(0x22e740, "InitPersonalBoardMode__FP11CUserStatusP14PERSONAL_BOARDii", void, InitPersonalBoardMode, (int a0, int a1, int a2, int a3))
    {
        World &w = world();
        w.pbWeapons = Pointer<CDngStatusData>(a0);
        w.pbBoard = Pointer<PersonalBoard>(a1);
        if (!w.perBrdTexture)
            w.perBrdTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29f1c8 /* "perbrd" */, -1));
        w.pbBoard->page = a2;
        w.pbBoard->tab = a3;
        w.pbBoard->cursor = 0;
        w.pbBoard->topRow = 0;
        w.pbBoard->itemPack = AddressOf(w.pbWeapons, packSize).as<ItemPack>();
        w.pbBoard->entries = AddressOf(w.pbWeapons, attachStock[0]);
        int n = PersonalRetMax(w.pbBoard->tab) / 5;
        if (n <= 0)
            n = 1;
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int topRow = pbBoard->topRow;
        pbBoard->scrollY = Float(127 - topRow * 40);
        Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
        pbBoard2->barY = 140.0f + 114.0f * Float(pbBoard2->topRow) / Float(n);
        w.pbBoard->keyMode = 1;
        InitHaveData(AddressOf(w.pbBoard, gap030[0]));
        InitHaveWep(AddressOf(w.pbBoard, gap042[2]));
        w.pbBoard->heldEquipSlot = -1;
        w.pbBoard->half1C = 0;
        w.pbBoard->word20 = 0;
        DeleteMenuTrushMark();
        int n2 = -1;
        Pointer<CDngStatusData> pbWeapons = w.pbWeapons;
        if (!pbWeapons->stockFull)
            return;
        Pointer<PersonalBoard> pbBoard3 = w.pbBoard;
        Pointer<ItemPack> itemPack = pbBoard3->itemPack;
        if (itemPack->items[itemPack->size] >= 132)
            n2 = 0;
        if (int16_t(*Pointer<uint16_t>(pbBoard3->entries.address + 1312)) >= 81)
            n2 = 2;
        for (int i = 0; turn(i < 6); i++)
        {
            if (pbWeapons->charaWeapons[i].weapons[10].weaponId >= 257)
            {
                n2 = 1;
                break;
            }
        }
        if (int16_t(n2))
            return;
        SetMenuTrushMark(itemPack);
    }

    // void DrawMenuVibeItem(int, int, int, int, int): an item's vibration mark drawn.
    DC_FUNCTION(0x22e180, "DrawMenuVibeItem__Fiiiii", void, DrawMenuVibeItem, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        World &w = world();
        int n = a0 + a2;
        int n2 = a1 + a3;
        int haveItemId = w.pbBoard->haveItemId;
        intRect->x = 128;
        intRect->y = 40;
        intRect->w = 32;
        intRect->h = 32;
        int retCTex = RetCTex(haveItemId, frame + 0x98, frame + 0x9c);
        if (!retCTex)
            return;
        DrawObjectVibe(a0 + 4, a1 + 2, CTextureManager_GetTexture2(TexManager, 0x29f1c0 /* "StayTex" */, -1), intRect, 0, 80);
        int n3 = *Pointer<uint32_t>(frame + 0x9c);
        intRect2->x = *Pointer<uint32_t>(frame + 0x98);
        intRect2->y = n3;
        intRect2->w = 32;
        intRect2->h = 32;
        DrawObjectVibe(n + 4, n2 + 2, retCTex, intRect2, 0, 80);
        DrawObjectVibe(n, n2, retCTex, intRect2, 128, 128);
        int attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(w.pbBoard, gap042[250]));
        int n4 = int16_t(haveItemId);
        if (n4 == 90)
            attachVolumeForMsg = w.pbBoard->haveAttachWeaponId;
        DrawAttachNumberOrWeapon(n, n2, 0, 640, n4, attachVolumeForMsg, 128, 1);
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
        int n2 = n - 4;
        if (n2 < 0)
            n2 = 0;
        if (personalRetMax - 1 >= pbBoard->cursor)
        {
            if (n2 >= topRow)
                return;
            if (n2 < 0)
                n2 = 0;
            for (;;)
            {
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (n2 >= pbBoard2->topRow)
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
        int topRow2 = pbBoard3->topRow;
        pbBoard3->scrollY = Float(127 - topRow2 * 40);
        if (n <= 0)
            n = 4;
        Pointer<PersonalBoard> pbBoard4 = w.pbBoard;
        pbBoard4->barY = 140.0f + 114.0f * Float(pbBoard4->topRow) / Float(n);
    }

    // int PersonalBoardKeySub(): the board's keys: the cursor and the entry chosen.
    DC_FUNCTION(0x22ec80, "PersonalBoardKeySub__Fv", int, PersonalBoardKeySub, ())
    {
        World &w = world();
        int n = 0;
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
                int n2 = cursor % 5;
                if (n2 < 4)
                    pbBoard->cursor = cursor + 1;
                else if (n2 == 4 && pbBoard2->page != 2)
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
                    n = 1;
                else
                    pbBoard->cursor = cursor - 1;
            }
        }
        if (keyMode == w.pbBoard->keyMode)
            return n;
        ComMenuSePlay(0);
        return n;
    }

    // int PersonalBoardItemPush(IHAVEITEM *, int): an item put on the board.
    DC_FUNCTION(0x22ef90, "PersonalBoardItemPush__FP9IHAVEITEMi", int, PersonalBoardItemPush, (Pointer<HaveItem> a0, int a1))
    {
        World &w = world();
        int whatIsKindofItem = WhatIsKindofItem(a0->itemId);
        if (whatIsKindofItem && whatIsKindofItem >= 0)
            return 0;
        int n = w.pbBoard->itemPack.address + (a1 << 1);
        int n2 = n + 220;
        if (MenuTrushMark->marks[a1] == 1)
            return 0;
        MenuDataSwap2(n + 14, AddressOf(a0, itemId));
        MenuDataSwap2(n2, AddressOf(a0, count));
        if (a0->itemId >= 81)
        {
            a0->kind = 0;
            a0->fromSlot = w.pbBoard->cursor;
        }
        if (a0->itemId < 132 && int16_t(*Pointer<uint16_t>(n + 14)) < 132)
            return 0;
        return 1;
    }

    // int PersonalBoardWeaponPush(IHAVEITEM *, int): a weapon put on the board.
    DC_FUNCTION(0x22f0a0, "PersonalBoardWeaponPush__FP9IHAVEITEMi", int, PersonalBoardWeaponPush, (Pointer<HaveItem> a0, int a1))
    {
        World &w = world();
        int n = 0;
        int whatIsKindofItem = WhatIsKindofItem(a0->itemId);
        int n2 = a1 / 10;
        int n3 = a1 % 10;
        Pointer<WeaponHave> weaponHave = AddressOf(w.pbWeapons, charaWeapons[n2].weapons[n3]);
        int weaponId = weaponHave->weaponId;
        if (!whatIsKindofItem)
        {
            if (weaponId < 257)
                return 0;
            if (a0->itemId == 177)
            {
                Float f2 = Float(weaponHave->maxWhp);
                if (weaponHave->whp < f2)
                {
                    weaponHave->whp = f2;
                    if (weaponHave->weaponId == GetDefaultWeaponNo(n2))
                    {
                        weaponHave->weaponId++;
                        WepDataListToHaveCopy(weaponHave->weaponId, weaponHave);
                    }
                    InitHaveData(a0);
                    n = 2;
                }
            }
            if (a0->itemId == 178 && weaponHave->abs < GetWeaponMaxExp(weaponHave) && weaponHave->level < 99)
            {
                int weaponId2 = weaponHave->weaponId;
                if (weaponId2 != GetDefaultWeaponNo(n2))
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
                int whoIsWeaponEquip = WhoIsWeaponEquip(a0->itemId);
                if (whoIsWeaponEquip != n2)
                    n = 0;
                else
                {
                    int itemId = a0->itemId;
                    int weaponId2 = weaponHave->weaponId;
                    MenuDataSwap4(AddressOf(w.pbBoard, gap042[2]), weaponHave);
                    a0->itemId = weaponId2;
                    weaponHave->weaponId = itemId;
                    Pointer<CDngStatusData> dngStatusData(whoIsWeaponEquip + w.pbWeapons.address);
                    if (n3 == dngStatusData->weaponSlots[0])
                    {
                        w.pbBoard->heldEquipSlot = n3;
                        Pointer<CDngStatusData>(whoIsWeaponEquip + w.pbWeapons.address)->weaponSlots[0] = -1;
                    }
                    else if (w.pbBoard->heldEquipSlot >= 0)
                    {
                        dngStatusData->weaponSlots[0] = n3;
                        w.pbBoard->heldEquipSlot = -1;
                    }
                    n = 1;
                    a0->kind = 1;
                    a0->fromSlot = a1;
                }
            }
            else
            {
                w.pbBoard->heldEquipSlot = -1;
                if (n3 == Pointer<CDngStatusData>(n2 + w.pbWeapons.address)->weaponSlots[0])
                {
                    w.pbBoard->heldEquipSlot = n3;
                    Pointer<CDngStatusData>(n2 + w.pbWeapons.address)->weaponSlots[0] = -1;
                }
                a0->kind = 1;
                a0->fromSlot = a1;
                a0->itemId = uint16_t(weaponHave->weaponId);
                memcpy(int(AddressOf(w.pbBoard, gap042[2]).address), weaponHave.address, 248);
                InitHaveWep(weaponHave);
                weaponHave->weaponId = 0;
                if (weaponHave->weaponId >= 257 || a0->itemId >= 257)
                    n = 1;
            }
        }
        return n;
    }

    // int PersonalBoardAttachPush(IHAVEITEM *, int): an attachment put on the board.
    DC_FUNCTION(0x22f3f0, "PersonalBoardAttachPush__FP9IHAVEITEMi", int, PersonalBoardAttachPush, (Pointer<HaveItem> a0, int a1))
    {
        World &w = world();
        int whatIsKindofItem = WhatIsKindofItem(a0->itemId);
        if (whatIsKindofItem != 2 && whatIsKindofItem >= 0)
            return 0;
        a0->kind = 2;
        a0->fromSlot = a1;
        Pointer<AttachList> attachList = AddressOf(w.pbWeapons, attachStock[a1]);
        int itemId = a0->itemId;
        int itemId2 = attachList->itemId;
        MenuDataSwap5(attachList, AddressOf(w.pbBoard, gap042[250]));
        a0->itemId = itemId2;
        attachList->itemId = itemId;
        if (a0->itemId < 81 && attachList->itemId < 81)
            return 0;
        return 1;
    }

    // void PersonalBoardItemGetorSwap(int): the entry got or swapped by its kind.
    DC_FUNCTION(0x22f4d0, "PersonalBoardItemGetorSwap__Fi", int, PersonalBoardItemGetorSwap, (int a0))
    {
        Pointer<PersonalBoard> pbBoard = world().pbBoard;
        int n = int(AddressOf(pbBoard, gap030[0]).address);
        int tab = pbBoard->tab;
        if (tab == 2)
            return PersonalBoardAttachPush(n, a0);
        if (tab == 1)
            return PersonalBoardWeaponPush(n, a0);
        if (tab)
            return 0;
        return PersonalBoardItemPush(n, a0);
    }

    // void PersonalBoardItemCancel(): the entry being placed given back.
    DC_FUNCTION(0x22f550, "PersonalBoardItemCancel__Fv", void, PersonalBoardItemCancel, ())
    {
        World &w = world();
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int n = int(AddressOf(pbBoard, gap030[0]).address);
        int haveFromSlot = pbBoard->haveFromSlot;
        int haveKind = pbBoard->haveKind;
        if (haveKind == 2)
        {
            Pointer<AttachList> attachList = AddressOf(w.pbWeapons, attachStock[haveFromSlot]);
            int haveItemId = Member(PersonalBoard, haveItemId, uint32_t(n + 16));
            int itemId = attachList->itemId;
            MenuDataSwap5(attachList, AddressOf(pbBoard, gap042[250]));
            Member(PersonalBoard, haveItemId, uint32_t(n + 16)) = itemId;
            attachList->itemId = haveItemId;
        }
        else if (haveKind != 1)
        {
            if (!haveKind)
            {
                int n2 = pbBoard->itemPack.address + (haveFromSlot << 1);
                MenuDataSwap2(n2 + 14, n + 16);
                MenuDataSwap2(n2 + 220, n + 18);
            }
        }
        else
        {
            int haveItemId = Member(PersonalBoard, haveItemId, uint32_t(n + 16));
            if (haveItemId >= 257)
            {
                int n2 = haveFromSlot / 10;
                int n3 = haveFromSlot % 10;
                Pointer<WeaponHave> weaponHave = AddressOf(w.pbWeapons, charaWeapons[n2].weapons[n3]);
                int weaponId = weaponHave->weaponId;
                MenuDataSwap4(AddressOf(pbBoard, gap042[2]), weaponHave);
                Member(PersonalBoard, haveItemId, uint32_t(n + 16)) = weaponId;
                weaponHave->weaponId = haveItemId;
                Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
                if (pbBoard2->heldEquipSlot >= 0)
                {
                    Pointer<CDngStatusData>(n2 + w.pbWeapons.address)->weaponSlots[0] = pbBoard2->heldEquipSlot;
                    w.pbBoard->heldEquipSlot = -1;
                }
                else if (n3 == Pointer<CDngStatusData>(n2 + w.pbWeapons.address)->weaponSlots[0])
                {
                    pbBoard2->heldEquipSlot = n3;
                    Pointer<CDngStatusData>(n2 + w.pbWeapons.address)->weaponSlots[0] = -1;
                }
            }
        }
        if (Member(PersonalBoard, haveItemId, uint32_t(n + 16)) >= 81)
            return;
        InitHaveData(n);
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
    DC_FUNCTION(0x22f7d0, "DrawPersonalBoard__Fiiiii", void, DrawPersonalBoard, (int a0, int a1, int a2, int a3, int a4))
    {
        World &w = world();
        int personalRetMax = PersonalRetMax(a2);
        int n = a1 + 9;
        uint32_t n2 = n + 160;
        int n3 = a0 + 19;
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        int topRow = pbBoard->topRow;
        Float scrollY = pbBoard->scrollY;
        pbBoard->scrollY = scrollY + (Float(a1 + 6 - topRow * 40) - scrollY) / 4.0f;
        Pointer<PersonalBoard> pbBoard2 = w.pbBoard;
        int fptosi2 = fptosi(pbBoard2->scrollY);
        int page = pbBoard2->page;
        if (!page || page == 2)
            MenuTextureReload(w.perBrdTexture->group);
        int n4 = 0;
        if (a2 == 1)
            n4 = 2;
        DrawPerBoardDraw(n4, personalRetMax, n3, fptosi2, n, n2, w.perBrdTexture, a3);
        int page2 = w.pbBoard->page;
        if (page2)
        {
            if (page2 == 2)
                MenuTextureReload(w.perBrdTexture->group);
        }
        else
            MenuTextureReload(w.menuTexture);
        CommonIconDraw(a2, personalRetMax, n3 + 2, fptosi2 + 6, n, n2, a3);
        MenuTextureReload(w.perBrdTexture->group);
        PersonalBoardOptionDraw(a2, personalRetMax, a0, a1, w.perBrdTexture, a3);
    }

    // void PersonalBoardOptionDraw(int, int, int, int, CTexture *, int): the board's option row drawn.
    DC_FUNCTION(0x230140, "PersonalBoardOptionDraw__FiiiiP8CTexturei", void, PersonalBoardOptionDraw, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        PersonalBoardTagDraw(a0, a2, a3, a4, 0, a5);
        PersonalBoardDrawWaku(a2, a3, a4, a5);
        Pointer<PersonalBoard> pbBoard = world().pbBoard;
        PersonalBoardScrlBarDraw(a1, a2, a3, AddressOf(pbBoard, barY), uint8_t(pbBoard->topRow), a4, a5);
        PersonalBoardMaxDraw(a1, a2, a3, a4, a5);
    }

    // void PersonalBoardMaxDraw(int, int, int, CTexture *, int): the board's counts against their limits drawn.
    DC_FUNCTION(0x2309c0, "PersonalBoardMaxDraw__FiiiP8CTexturei", void, PersonalBoardMaxDraw, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xc0> frame;
        Pointer<ScreenRect> screenRect(frame + 0x80);
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        World &w = world();
        intRect2->x = 256;
        intRect2->y = 144;
        intRect2->w = 48;
        intRect2->h = 48;
        intRect->x = a1 + 210;
        intRect->y = a2 - 39;
        intRect->w = 48;
        intRect->h = 47;
        DrawMenu2DSprite(a3, intRect, intRect2, a4);
        *Pointer<Quad>(screenRect.address) = *Pointer<Quad>(0x2955d0);
        int i = a1 + 247;
        int n = a2 - 14;
        if (w.pbBoard->page == 2)
            i += 2;
        DrawMenuNumber(a0, i, n, a3, screenRect, 1, a4);
        int n2 = a1 + 244;
        int n3 = a2 - 34;
        int nowModeMaxNum = 0;
        *Pointer<uint32_t>(frame + 0xbc) = 0;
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
                nowModeMaxNum = GetNowModeMaxNum(tab, frame + 0xbc);
                int haveItemId = w.pbBoard->haveItemId;
                if (haveItemId >= 81)
                {
                    int whatIsKindofItem = WhatIsKindofItem(haveItemId);
                    if (whatIsKindofItem == w.pbBoard->tab)
                        nowModeMaxNum++;
                }
                if (a0 < nowModeMaxNum)
                    *Pointer<uint32_t>(frame + 0xbc) = 1;
                break;
            }
            default:
                for (int i2 = 0; turn(i2 < a0); i2++)
                {
                    if (int16_t(*Pointer<uint16_t>(pbBoard->atoraParts + i2 * 2)) >= 0)
                        nowModeMaxNum++;
                }
                if (pbBoard->haveItemId >= 0)
                    nowModeMaxNum++;
                break;
            }
        }
        if (*Pointer<uint32_t>(frame + 0xbc))
            screenRect->y += screenRect->height;
        DrawMenuNumber(nowModeMaxNum, n2, n3, a3, screenRect, 1, a4);
    }

    // void CommonTrushDraw(int, int, int): the trash mark drawn.
    DC_FUNCTION(0x231060, "CommonTrushDraw__Fiii", void, CommonTrushDraw, (int a0, int a1, int a2))
    {
        Frame<0x50> frame;
        Pointer<IntRect> intRect(frame + 0x30);
        Pointer<IntRect> intRect2(frame + 0x40);
        World &w = world();
        Pointer<PersonalBoard> pbBoard = w.pbBoard;
        intRect->x = 400;
        intRect->y = 144;
        intRect->w = 48;
        intRect->h = 48;
        intRect2->x = a0;
        intRect2->y = a1 + 1;
        intRect2->w = 48;
        intRect2->h = 47;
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
    DC_FUNCTION(0x2311a0, "IsEnableTrushThrow__Fi", int, IsEnableTrushThrow, (int a0))
    {
        World &w = world();
        int n = 0;
        if (a0 >= 257)
        {
            int whoIsWeaponEquip = WhoIsWeaponEquip(a0);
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
            if (a0 == 268)
            {
                int menuHebikiriFlag = GetMenuHebikiriFlag();
                if (!menuHebikiriFlag)
                    n = menuHebikiriFlag;
            }
            if (w.pbBoard->heldEquipSlot >= 0)
                n = 0;
        }
        if (a0 < 81)
            return n;
        if (a0 >= 257)
            return n;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return n;
        int kind = commonItemInfo->kind;
        if (kind != 1)
        {
            if (kind)
                return n;
            if (!GetAttachData(a0))
                return n;
            return 1;
        }
        Pointer<UseItemData> itemData(GetItemData(a0));
        if (!itemData)
            return n;
        if (itemData->kind & 16)
            return 0;
        return 1;
    }

    // int SearchBoardNowPosItemExist(int, int): whether the board holds an entry at a place.
    DC_FUNCTION(0x2314e0, "SearchBoardNowPosItemExist__Fii", int, SearchBoardNowPosItemExist, (int a0, int a1))
    {
        World &w = world();
        if (a0 == 2)
        {
            Pointer<AttachList> attachList = AddressOf(w.pbWeapons, attachStock[0]);
            if (attachList)
                return attachList[a1].itemId;
            return -1;
        }
        if (a0 == 1)
        {
            int n = a1 % 10;
            Pointer<WeaponHave> weaponHave = AddressOf(w.pbWeapons, charaWeapons[a1 / 10].weapons[n]);
            if (weaponHave)
                return weaponHave->weaponId;
            return -1;
        }
        if (a0)
            return -1;
        Pointer<ItemPack> itemPack = AddressOf(w.pbWeapons, packSize).as<ItemPack>();
        if (!itemPack)
            return -1;
        return itemPack->items[a1];
    }

    // int GetBoardSpace(int, int *): the board's free space for a kind.
    DC_FUNCTION(0x2315c0, "GetBoardSpace__FiPi", int, GetBoardSpace, (int a0, int a1))
    {
        World &w = world();
        int n = -1;
        if (a0 < 81)
            return -1;
        *Pointer<uint32_t>(a1) = WhatIsKindofItem(a0);
        int personalRetMax = PersonalRetMax(*Pointer<uint32_t>(a1));
        int n2 = *Pointer<uint32_t>(a1);
        if (n2 != 2)
        {
            if (n2 != 1)
            {
                if (!n2)
                {
                    Pointer<ItemPack> itemPack = AddressOf(w.pbWeapons, packSize).as<ItemPack>();
                    int i = 0;
                    for (int i2 = 0; turn(i2 < 3); i2++)
                        i += itemPack->slotCounts[i2];
                    int i2 = 0;
                    for (;;)
                    {
                        if (i2 >= personalRetMax - i)
                            return n;
                        loopTurned();
                        if (itemPack->items[i2] < 132 && !MenuTrushMark->marks[i2])
                            break;
                        i2++;
                    }
                    n = i2;
                }
            }
            else
            {
                int whoIsWeaponEquip = WhoIsWeaponEquip(a0);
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
            }
        }
        else
        {
            Pointer<AttachList> attachList = AddressOf(w.pbWeapons, attachStock[0]);
            int i = 0;
            for (;;)
            {
                if (i >= personalRetMax)
                    return n;
                loopTurned();
                if (attachList[i].itemId < 81)
                    break;
                i++;
            }
            n = i;
        }
        return n;
    }

    // void CommonMoneyBoardDraw(int, int, int, int): the money board drawn.
    DC_FUNCTION(0x231360, "CommonMoneyBoardDraw__Fiiii", void, CommonMoneyBoardDraw, (int a0, int a1, int a2, int a3))
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        Pointer<IntRect> intRect3(frame + 0x90);
        Pointer<IntRect> intRect4(frame + 0xa0);
        Pointer<IntRect> intRect5(frame + 0xb0);
        Pointer<IntRect> intRect6(frame + 0xc0);
        World &w = world();
        int n = a1 + 2;
        intRect2->x = 352;
        intRect2->y = 192;
        intRect2->w = 26;
        intRect2->h = 28;
        intRect->x = a0;
        intRect->y = n;
        intRect->w = 26;
        intRect->h = 27;
        DrawMenu2DSprite(w.perBrdTexture, intRect, intRect2, a3);
        intRect4->x = 378;
        intRect4->y = 192;
        intRect4->w = 32;
        intRect4->h = 28;
        intRect3->x = a0 + 26;
        intRect3->y = n;
        intRect3->w = 42;
        intRect3->h = 27;
        DrawMenu2DSprite(w.perBrdTexture, intRect3, intRect4, a3);
        intRect6->x = 410;
        intRect6->y = 192;
        intRect6->w = 26;
        intRect6->h = 28;
        intRect5->x = a0 + 68;
        intRect5->y = n;
        intRect5->w = 26;
        intRect5->h = 27;
        DrawMenu2DSprite(w.perBrdTexture, intRect5, intRect6, a3);
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x2955e0);
        DrawMenuNumber(a2, a0 + 85, a1 + 8, w.perBrdTexture, frame + 0x60, 0, a3);
    }

    // GetMainMenuRightHelpWinLangOffset(float &, float &, float &, float &): it calls GetMenuLangFlag.
    DC_FUNCTION(0x22e310, "GetMainMenuRightHelpWinLangOffset__FRfRfRfRf", int, GetMainMenuRightHelpWinLangOffset, (int a0, int a1, int a2, int a3))
    {
        Frame<0xc0> frame;
        int i = 0x2954f0;
        int i2 = frame + 0x50;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        Pointer<MainMenuRightHelpWinLangFrame> mainMenuRightHelpWinLangFrame((GetMenuLangFlag() << 4) + (frame + 0));
        *Pointer<uint32_t>(a0) = mainMenuRightHelpWinLangFrame->langOffsets[0].x.bits;
        *Pointer<uint32_t>(a1) = mainMenuRightHelpWinLangFrame->langOffsets[0].y.bits;
        *Pointer<uint32_t>(a2) = mainMenuRightHelpWinLangFrame->langOffsets[0].z.bits;
        *Pointer<uint32_t>(a3) = mainMenuRightHelpWinLangFrame->langOffsets[0].w.bits;
        return 0;
    }

    // GetMainMenuRightHelpMsgLangOffset(int &, int &): it calls GetMenuLangFlag.
    DC_FUNCTION(0x22e3c0, "GetMainMenuRightHelpMsgLangOffset__FRiRi", int, GetMainMenuRightHelpMsgLangOffset, (int a0, int a1))
    {
        Frame<0x40> frame;
        Float offsets45 = asFloat(helpMsgLangOffsets().offsets45);
        int offsets6 = helpMsgLangOffsets().offsets6;
        *Pointer<uint64_t>(frame + 0x30) = *Pointer<uint64_t>(0x295560);
        *Pointer<uint32_t>(frame + 0x30 + 8) = offsets45.bits;
        *Pointer<uint16_t>(frame + 0x30 + 12) = offsets6;
        Pointer<HelpMsgLangOffsetFrame> helpMsgLangOffsetFrame((GetMenuLangFlag() << 1) + (frame + 0));
        *Pointer<uint32_t>(a0) = helpMsgLangOffsetFrame->offsets[0].x;
        *Pointer<uint32_t>(a1) = helpMsgLangOffsetFrame->offsets[0].y;
        return 1;
    }

    // InitHaveData(IHAVEITEM *): it calls memset.
    DC_FUNCTION(0x22e440, "InitHaveData__FP9IHAVEITEM", void, InitHaveData, (int a0))
    {
        memset(a0, -1, 20);
    }

    // InitHaveWep(WEAPON_HAVE *): it calls memset.
    DC_FUNCTION(0x22e470, "InitHaveWep__FP11WEAPON_HAVE", void, InitHaveWep, (Pointer<WeaponHave> a0))
    {
        memset(a0.address, 0, 248);
        a0->weaponId = -1;
    }

    // InitHaveAttach(ATTACH_LIST *): it calls memset.
    DC_FUNCTION(0x22e4b0, "InitHaveAttach__FP11ATTACH_LIST", void, InitHaveAttach, (int a0))
    {
        memset(a0, 0, 32);
    }

    // MenuDataSwap(short *, short *): a leaf (no calls).
    DC_FUNCTION(0x22e4e0, "MenuDataSwap__FPsPs", void, MenuDataSwap2, (int a0, int a1))
    {
        if (!a0)
            return;
        if (!a1)
            return;
        int n = int16_t(*Pointer<uint16_t>(a0));
        *Pointer<uint16_t>(a0) = *Pointer<uint16_t>(a1);
        *Pointer<uint16_t>(a1) = n;
    }

    // MenuDataSwap(int *, int *): a leaf (no calls).
    DC_FUNCTION(0x22e510, "MenuDataSwap__FPiPi", void, MenuDataSwap3, (int a0, int a1))
    {
        if (!a0)
            return;
        if (!a1)
            return;
        int n = *Pointer<uint32_t>(a0);
        *Pointer<uint32_t>(a0) = *Pointer<uint32_t>(a1);
        *Pointer<uint32_t>(a1) = n;
    }

    // MenuDataSwap(WEAPON_HAVE *, WEAPON_HAVE *): it calls memcpy.
    DC_FUNCTION(0x22e540, "MenuDataSwap__FP11WEAPON_HAVEP11WEAPON_HAVE", void, MenuDataSwap4, (int a0, int a1))
    {
        Frame<0x130> frame;
        if (!a0)
            return;
        if (!a1)
            return;
        memcpy(frame + 0x30, a0, 248);
        memcpy(a0, a1, 248);
        memcpy(a1, frame + 0x30, 248);
    }

    // MenuDataSwap(ATTACH_LIST *, ATTACH_LIST *): it calls memcpy.
    DC_FUNCTION(0x22e5d0, "MenuDataSwap__FP11ATTACH_LISTP11ATTACH_LIST", void, MenuDataSwap5, (int a0, int a1))
    {
        Frame<0x50> frame;
        if (!a0)
            return;
        if (!a1)
            return;
        memcpy(frame + 0x30, a0, 32);
        memcpy(a0, a1, 32);
        memcpy(a1, frame + 0x30, 32);
    }

    // SetMenuTrushMark(ITEM_PACK *): a leaf (no calls).
    DC_FUNCTION(0x22e660, "SetMenuTrushMark__FP9ITEM_PACK", void, SetMenuTrushMark, (Pointer<ItemPack> a0))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 3); i2++)
            i += a0->slotCounts[i2];
        for (int i2 = a0->size - 1; turn(i2 >= 0); i2--)
        {
            if (a0->items[i2] < 132 && i > 0)
            {
                MenuTrushMark->marks[i2] = 1;
                i--;
            }
            else
                MenuTrushMark->marks[i2] = 0;
        }
    }

    // DeleteMenuTrushMark(): it calls memset.
    DC_FUNCTION(0x22e710, "DeleteMenuTrushMark__Fv", void, DeleteMenuTrushMark, ())
    {
        memset(MenuTrushMark.address, 0, 100);
    }

    // PersonalBoardKey(): it calls BoardModeChangeKey, PersonalBoardLimmitCheck, PersonalBoardKeySub.
    DC_FUNCTION(0x22ef60, "PersonalBoardKey__Fv", int, PersonalBoardKey, ())
    {
        BoardModeChangeKey();
        PersonalBoardLimmitCheck();
        return PersonalBoardKeySub();
    }

    // PersonalBoardDrawWaku(int, int, CTexture *, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x22ffc0, "PersonalBoardDrawWaku__FiiP8CTexturei", void, PersonalBoardDrawWaku, (int a0, int a1, int a2, int a3))
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0x50);
        Pointer<IntRect> intRect2(frame + 0x60);
        Pointer<IntRect> intRect3(frame + 0x70);
        Pointer<IntRect> intRect4(frame + 0x80);
        Pointer<IntRect> intRect5(frame + 0x90);
        Pointer<IntRect> intRect6(frame + 0xa0);
        Pointer<IntRect> intRect7(frame + 0xb0);
        Pointer<IntRect> intRect8(frame + 0xc0);
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = 20;
        intRect2->h = 192;
        intRect->x = a0;
        intRect->y = a1 + 1;
        intRect->w = 20;
        intRect->h = 191;
        DrawMenu2DSprite(a2, intRect, intRect2, a3);
        intRect4->x = 20;
        intRect4->y = 0;
        intRect4->w = 200;
        intRect4->h = 20;
        intRect3->x = a0 + 20;
        intRect3->y = a1 + 1;
        intRect3->w = 200;
        intRect3->h = 19;
        DrawMenu2DSprite(a2, intRect3, intRect4, a3);
        intRect6->x = 220;
        intRect6->y = 0;
        intRect6->w = 36;
        intRect6->h = 192;
        intRect5->x = a0 + 220;
        intRect5->y = a1 + 1;
        intRect5->w = 36;
        intRect5->h = 191;
        DrawMenu2DSprite(a2, intRect5, intRect6, a3);
        intRect8->x = 20;
        intRect8->y = 160;
        intRect8->w = 200;
        intRect8->h = 32;
        intRect7->x = a0 + 20;
        intRect7->y = a1 + 161;
        intRect7->w = 200;
        intRect7->h = 31;
        DrawMenu2DSprite(a2, intRect7, intRect8, a3);
    }

    // PersonalBoardScrlBarDraw(int, int, int, float &, unsigned char, CTexture *, int): it calls fptosi,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x230720, "PersonalBoardScrlBarDraw__FiiiRfUcP8CTexturei", void, PersonalBoardScrlBarDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        Pointer<IntRect> intRect4(frame + 0xe0);
        int n = a1 + 232;
        int n2 = a0 / 5;
        if (n2 <= 0)
            n2 = 1;
        int fptosi2 = fptosi(456.0f / Float(n2) - 8.0f);
        int n3 = fptosi2;
        if (114.0f < Float(fptosi2))
            n3 = 105;
        intRect->x = 174;
        intRect->y = 20;
        intRect->w = 8;
        intRect->h = 4;
        Float f2;
        if (a4 >= 0)
            f2 = Float(a4);
        else
        {
            Float f3 = Float(int((uint32_t(a4) >> 1) | (a4 & 1)));
            f2 = f3 + f3;
        }
        Float f3 = asFloat(*Pointer<uint32_t>(a3));
        Float f4 = f3 + (Float(a2 + 22) + 114.0f * f2 / Float(n2) - f3) / 4.0f;
        *Pointer<uint32_t>(a3) = f4.bits;
        intRect2->x = n;
        intRect2->y = fptosi(f4);
        intRect2->w = 8;
        intRect2->h = 4;
        DrawMenu2DSprite(a5, intRect2, intRect, a6);
        intRect->y += 4;
        intRect3->x = n;
        Float f5 = 4.0f + f4;
        intRect3->y = fptosi(f5);
        intRect3->w = 8;
        intRect3->h = n3 + 1;
        DrawMenu2DSprite(a5, intRect3, intRect, a6);
        intRect->y += 4;
        intRect4->x = n;
        intRect4->y = fptosi(f5 + Float(n3));
        intRect4->w = 8;
        intRect4->h = 4;
        DrawMenu2DSprite(a5, intRect4, intRect, a6);
    }

    // DrawPersonalBoardBase(int, int, int, int, int, CTexture *, int): it calls MenuTextureClip, GetVif1Packet,
    // set2DSprite.
    DC_FUNCTION(0x230c00, "DrawPersonalBoardBase__FiiiiiP8CTexturei", void, DrawPersonalBoardBase, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xf0> frame;
        Pointer<ArgSpills> argSpills(frame + 0xb8);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<MenuClipV> menuClipV(frame + 0xe0);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xe4);
        Pointer<SpriteRgba> spriteRgba(frame + 0xe8);
        Pointer<SpriteRgba> spriteRgba2(frame + 0xec);
        int i = a0;
        argSpills->r5 = a1;
        int r5 = argSpills->r5;
        if (r5 < a2 - 39)
            return;
        if (a3 - 1 < r5)
            return;
        menuClipV->v = 20;
        menuClipHeight->height = 40;
        MenuTextureClip(frame + 0xbc, menuClipV, menuClipHeight, a2, a3);
        int i2 = 9;
        spriteRgba->blue = 128;
        spriteRgba->green = 128;
        spriteRgba->red = 128;
        spriteRgba2->blue = 119;
        spriteRgba2->green = 119;
        spriteRgba2->red = 119;
        spriteRgba2->alpha = a6;
        spriteRgba->alpha = a6;
        for (int i3 = 0; turn(i3 < a4); i3++)
        {
            int height = menuClipHeight->height;
            int v = menuClipV->v;
            intRect2->x = 32;
            intRect2->y = v;
            intRect2->w = 40;
            intRect2->h = height;
            int r52 = argSpills->r5;
            intRect->x = i;
            intRect->y = r52;
            intRect->w = 40;
            intRect->h = height;
            set2DSprite7(GetVif1Packet(), a5, intRect, intRect2, spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
            int red = spriteRgba2->red;
            spriteRgba->blue = red;
            spriteRgba->green = red;
            spriteRgba->red = red;
            int n = red - i2;
            spriteRgba2->blue = n;
            spriteRgba2->green = n;
            spriteRgba2->red = n;
            i2--;
            i += 40;
        }
    }

    // DrawPerBoardDraw(int, int, int, int, int, int, CTexture *, int): it calls DrawPersonalBoardBase, MenuTextureClip,
    // GetVif1Packet, set2DSprite.
    DC_FUNCTION(0x230dc0, "DrawPerBoardDraw__FiiiiiiP8CTexturei", void, DrawPerBoardDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x110> frame;
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        Pointer<MenuClipY> menuClipY(frame + 0xfc);
        Pointer<MenuClipV> menuClipV(frame + 0x100);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x104);
        Pointer<SpriteRgba> spriteRgba(frame + 0x108);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x10c);
        uint32_t n = a2;
        uint32_t n2 = a6;
        int i = a3;
        for (int i2 = 0; turn(i2 < 26); i2++)
        {
            DrawPersonalBoardBase(n, i, a4, a5, 5, n2, a7);
            int n3 = 0;
            if (a0 != 2)
            {
                if (a0 == 1 && i2 == 2)
                    n3 = 1;
            }
            else
            {
                int i3 = i2 & 1;
                if (i2 < 0 && i3)
                    i3 -= 2;
                if (!i3 && i2)
                    n3 = 1;
            }
            if (n3)
            {
                int i3 = n - 4;
                menuClipY->y = i - 8;
                menuClipV->v = 60;
                menuClipHeight->height = 16;
                int y4 = menuClipY->y;
                if (y4 + 16 >= a4 && y4 < a5)
                {
                    MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a4, a5);
                    int i4 = 9;
                    spriteRgba->blue = 128;
                    spriteRgba->green = 128;
                    spriteRgba->red = 128;
                    spriteRgba2->blue = 119;
                    spriteRgba2->green = 119;
                    spriteRgba2->red = 119;
                    spriteRgba2->alpha = a7;
                    spriteRgba->alpha = a7;
                    for (int i5 = 0; turn(i5 < 5); i5++)
                    {
                        int height = menuClipHeight->height;
                        int v = menuClipV->v;
                        intRect2->x = 32;
                        intRect2->y = v;
                        intRect2->w = 40;
                        intRect2->h = height;
                        int y5 = menuClipY->y;
                        intRect->x = i3;
                        intRect->y = y5;
                        intRect->w = 40;
                        intRect->h = height;
                        set2DSprite7(GetVif1Packet(), n2, intRect, intRect2, spriteRgba, spriteRgba2, spriteRgba, spriteRgba2, 1);
                        int red = spriteRgba2->red;
                        spriteRgba->blue = red;
                        spriteRgba->green = red;
                        spriteRgba->red = red;
                        int n4 = red - i4;
                        spriteRgba2->blue = n4;
                        spriteRgba2->green = n4;
                        spriteRgba2->red = n4;
                        i4--;
                        i3 += 40;
                    }
                }
            }
            i += 40;
            if (a5 < i)
                return;
        }
    }
}
