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

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void PersonalBoardTagDraw(int chosen, int x, int y, CTexture *tex, int offset, int alpha): s5 the chosen tab,
    // s4 x, s3 y, s7 the texture, fp the offset (the villages: their count), s2 the alpha; sp + 0xA0 the behind
    // tabs' alpha byte, sp + 0xB0 the row ended, sp + 0xC0 the tabs drawn, sp + 0xD0 a tab's x.
    DC_FUNCTION(0x230210, "PersonalBoardTagDraw__FiiiP8CTextureii", void, PersonalBoardTagDraw, (int chosen, int x, int y, int tex, int offset, int alpha))
    {
        Frame<0x200> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0xa0) = 128;
        int page = Pointer<PersonalBoard>(w.pbBoard)->page;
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
                    *Pointer<uint32_t>(frame + 0x140) = x;
                    *Pointer<uint32_t>(frame + 0x144) = y - 46;
                    *Pointer<uint32_t>(frame + 0x148) = 256;
                    *Pointer<uint32_t>(frame + 0x14c) = 47;
                    int vif1Packet = GetVif1Packet();
                    int n = *Pointer<uint8_t>(frame + 0xa0);
                    set2DSprite6(vif1Packet, tex, frame + 0x140, frame + 0x150, n, n, n, alpha & 255);
                }
                i2++;
                i++;
            }
            *Pointer<uint32_t>(frame + 0x170) = 256;
            *Pointer<uint32_t>(frame + 0x174) = chosen * 48;
            *Pointer<uint32_t>(frame + 0x178) = 256;
            *Pointer<uint32_t>(frame + 0x17c) = 48;
            *Pointer<uint32_t>(frame + 0x160) = x;
            *Pointer<uint32_t>(frame + 0x164) = y - 46;
            *Pointer<uint32_t>(frame + 0x168) = 256;
            *Pointer<uint32_t>(frame + 0x16c) = 47;
            DrawMenu2DSprite(tex, frame + 0x160, frame + 0x170, alpha);
            int n2 = y - 76;
            int n3 = frame + 0xe0;
            Float f = asFloat(*Pointer<uint32_t>(0x295580));
            int n4 = *Pointer<uint8_t>(0x295584);
            *Pointer<Quad>(n3) = *Pointer<Quad>(0x295570);
            *Pointer<uint32_t>(n3 + 16) = f.bits;
            *Pointer<uint8_t>(n3 + 20) = n4;
            int n5 = frame + 0x100;
            Float f2 = asFloat(*Pointer<uint32_t>(0x2955a0));
            int n6 = *Pointer<uint8_t>(0x2955a4);
            *Pointer<Quad>(n5) = *Pointer<Quad>(0x295590);
            *Pointer<uint32_t>(n5 + 16) = f2.bits;
            *Pointer<uint8_t>(n5 + 20) = n6;
            int n7 = frame + 0x120;
            Float f3 = asFloat(*Pointer<uint32_t>(0x2955c0));
            int n8 = *Pointer<uint8_t>(0x2955c4);
            *Pointer<Quad>(n7) = *Pointer<Quad>(0x2955b0);
            *Pointer<uint32_t>(n7 + 16) = f3.bits;
            *Pointer<uint8_t>(n7 + 20) = n8;
            int n9 = chosen + (GetMenuLangFlag() * 3 + (frame + 0));
            int n10 = int8_t(*Pointer<uint8_t>(n9 + 224));
            int n11 = int8_t(*Pointer<uint8_t>(n9 + 256));
            int n12 = x + 18 + chosen * 68 + int8_t(*Pointer<uint8_t>(n9 + 288)) + offset;
            if (offset)
                return;
            *Pointer<uint32_t>(frame + 0x190) = n11;
            *Pointer<uint32_t>(frame + 0x194) = 192;
            *Pointer<uint32_t>(frame + 0x198) = n10;
            *Pointer<uint32_t>(frame + 0x19c) = 28;
            *Pointer<uint32_t>(frame + 0x180) = n12;
            *Pointer<uint32_t>(frame + 0x184) = n2 + 1;
            *Pointer<uint32_t>(frame + 0x188) = n10;
            *Pointer<uint32_t>(frame + 0x18c) = 27;
            DrawMenu2DSprite(tex, frame + 0x180, frame + 0x190, alpha);
            return;
        }
        int atoraVilTag = w.atoraVilTag;
        if (!atoraVilTag)
            return;
        MenuTextureReload(*Pointer<int16_t>(atoraVilTag));
        *Pointer<uint32_t>(frame + 0xb0) = 0;
        int i3 = 2;
        int atoraMaxVillage = GetAtoraMaxVillage();
        int n13 = 1;
        *Pointer<uint32_t>(frame + 0xc0) = 0;
        int n14 = y - 48;
        do
        {
            if (!n13)
                break;
            loopTurned();
            i3 += n13;
            if (atoraMaxVillage < i3)
                i3 = atoraMaxVillage;
            if (i3 == chosen)
            {
                if (n13 == 1 && i3 == atoraMaxVillage)
                    *Pointer<uint32_t>(frame + 0xb0) = 1;
                else if (n13 == -1)
                    *Pointer<uint32_t>(frame + 0xb0) = 1;
                else if (n13 == 1)
                {
                    n13 = -1;
                    i3 = atoraMaxVillage;
                }
            }
            int n15 = i3 - 3;
            *Pointer<uint32_t>(frame + 0xd0) = x + n15 * 26;
            if (*Pointer<uint32_t>(frame + 0xb0))
            {
                *Pointer<uint32_t>(frame + 0x1b0) = 0;
                *Pointer<uint32_t>(frame + 0x1b4) = 144;
                *Pointer<uint32_t>(frame + 0x1b8) = 256;
                *Pointer<uint32_t>(frame + 0x1bc) = 20;
                *Pointer<uint32_t>(frame + 0x1a0) = x;
                *Pointer<uint32_t>(frame + 0x1a4) = y - 18;
                *Pointer<uint32_t>(frame + 0x1a8) = 256;
                *Pointer<uint32_t>(frame + 0x1ac) = 19;
                DrawMenu2DSprite(w.atoraVilTag, frame + 0x1a0, frame + 0x1b0, alpha);
                *Pointer<uint32_t>(frame + 0xa0) = 128;
            }
            int i4 = n15 & 1;
            if (n15 < 0 && i4)
                i4 -= 2;
            *Pointer<uint32_t>(frame + 0x1d0) = i4 * 96;
            *Pointer<uint32_t>(frame + 0x1d4) = (n15 >> 1) * 48;
            *Pointer<uint32_t>(frame + 0x1d8) = 96;
            *Pointer<uint32_t>(frame + 0x1dc) = 48;
            *Pointer<uint32_t>(frame + 0x1c0) = *Pointer<uint32_t>(frame + 0xd0);
            *Pointer<uint32_t>(frame + 0x1c4) = n14 + 2;
            *Pointer<uint32_t>(frame + 0x1c8) = 96;
            *Pointer<uint32_t>(frame + 0x1cc) = 47;
            int vif1Packet2 = GetVif1Packet();
            int n16 = *Pointer<uint8_t>(frame + 0xa0);
            set2DSprite6(vif1Packet2, w.atoraVilTag, frame + 0x1c0, frame + 0x1d0, n16, n16, n16, alpha & 255);
            if (*Pointer<uint32_t>(frame + 0xb0))
                break;
            ++*Pointer<uint32_t>(frame + 0xc0);
        } while (int(*Pointer<uint32_t>(frame + 0xc0)) < 7);
        *Pointer<uint32_t>(frame + 0x1f0) = 0;
        *Pointer<uint32_t>(frame + 0x1f4) = (chosen - 3) * 40;
        *Pointer<uint32_t>(frame + 0x1f8) = 256;
        *Pointer<uint32_t>(frame + 0x1fc) = 40;
        *Pointer<uint32_t>(frame + 0x1e0) = x;
        *Pointer<uint32_t>(frame + 0x1e4) = y - 89;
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
    DC_FUNCTION(0x22fad0, "CommonIconDraw__Fiiiiiii", void, CommonIconDraw, (int kind, int count, int x, int y, int z, int alpha, int scale))
    {
        World &w = world();
        uint32_t n = count;
        uint32_t n2 = x + 4;
        int i = y;
        if (uint32_t(kind) >= 9)
            return;
        jumpTable();
        switch (kind)
        {
        case 0:
        {
            // 0: the items (the board's + 0x24's list at + 0xE), each not set marked.
            int i2 = x;
            Pointer<ItemPack> itemPack(Pointer<PersonalBoard>(w.pbBoard)->itemPack);
            Pointer<ItemPack> itemPack2(itemPack.address + 14);
            int i3 = 0;
            for (int i4 = 0; turn(i4 < 3); i4++)
                i3 += int16_t(itemPack->slotCounts[i4]);
            int i5 = 0;
            for (;;)
            {
                if (i5 >= int(n))
                    return;
                loopTurned();
                DrawIconParts(int16_t(itemPack2->items[i5 - 7]), i2, i, z, alpha, scale, 0);
                if (Element(MenuTrushMarks, marks, uint32_t(i5 + 0x1da9010)))
                    DrawDontSetItemMark(i2, i, z, alpha, scale);
                i2 += 40;
                if (i5 % 5 == 4)
                {
                    i2 = x;
                    i += 40;
                }
                i5++;
            }
            break;
        }
        case 1:
        {
            // 1: the weapons, ten to a character (0xAA8 bytes each from + 0x450C); fp the character.
            int i6 = 0;
            uint32_t n3 = w.pbWeapons + 17676;
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29f1a8 /* "wepicon" */, -1));
            if (texture2)
            {
                MenuTextureReload(int16_t(texture2->group));
                w.weaponIconTexture = texture2.address;
            }
            int i7 = n2;
            uint32_t partySize = int8_t(Pointer<CDngStatusData>(w.pbWeapons)->partySize);
            int i8 = 0;
            for (;;)
            {
                if (i8 >= int(n))
                    return;
                loopTurned();
                int n4 = i8 % 10;
                uint32_t weaponId = int16_t(Pointer<WeaponHave>(n3 + n4 * 248)->weaponId);
                int n5 = i8 / 10;
                int weaponSlots = int8_t(Pointer<CDngStatusData>(n5 + w.pbWeapons)->weaponSlots[0]);
                if (int(partySize) >= n5 + 1 && weaponSlots >= 0 && n4 == weaponSlots)
                {
                    // The character's equipped weapon: its mark (DrawNowEquipWeaponMark), then the icons' texture again.
                    DrawNowEquipWeaponMark(i7 - 2, i - 4, z + 1, alpha, scale);
                    if (texture2)
                        MenuTextureReload(int16_t(texture2->group));
                }
                DrawIconParts(weaponId, i7, i, z, alpha, scale, 0);
                i7 += 40;
                if (i8 % 5 == 4)
                {
                    i7 = n2;
                    i += 40;
                    if (i8 && n4 == 9)
                    {
                        // A character's ten done: the next one's weapons.
                        i6++;
                        n3 = w.pbWeapons + i6 * 2728 + 17676;
                    }
                }
                i8++;
            }
            break;
        }
        case 2:
        {
            // 2: the board's entries; its texture block reloaded (its kind 1) or the weapon icons.
            if (Pointer<PersonalBoard>(w.pbBoard)->page == 1)
                MenuTextureReload(w.menuTexBlock);
            else
            {
                Pointer<CTexture> texture22(CTextureManager_GetTexture2(0x1c75870, 0x29f1a8 /* "wepicon" */, -1));
                if (texture22)
                {
                    MenuTextureReload(int16_t(texture22->group));
                    w.weaponIconTexture = texture22.address;
                }
            }
            int i9 = x + 2;
            int entries = Pointer<PersonalBoard>(w.pbBoard)->entries;
            int i10 = 0;
            int values = 0;
            for (;;)
            {
                if (i10 >= int(n))
                    return;
                loopTurned();
                int n6 = i10 << 5;
                Pointer<AttachList> attachList(entries + n6);
                int itemId = int16_t(attachList->itemId);
                if (itemId >= 91 && itemId < 95)
                    values = int16_t(attachList->values[itemId - 91]);
                if (itemId == 90)
                    values = int16_t(Pointer<AttachList>(n6 + entries)->weaponId);
                DrawIconParts(itemId, i9, i, z, alpha, scale, values);
                i9 += 40;
                if (i10 % 5 == 4)
                {
                    i9 = x + 2;
                    i += 40;
                }
                i10++;
            }
            break;
        }
        default:
        {
            int n7 = n2 - 2;
            int i11 = n7;
            int i12 = 0;
            for (;;)
            {
                if (i12 >= 120)
                    return;
                loopTurned();
                DrawAtoraParts(i11, i, int16_t(*Pointer<uint16_t>(Pointer<PersonalBoard>(w.pbBoard)->atoraParts + (i12 << 1))), z, alpha - 4, scale);
                i11 += 40;
                if (i12 % 5 == 4)
                {
                    i11 = n7;
                    i += 40;
                }
                i12++;
            }
            break;
        }
        }
    }

    // void InitPersonalBoardMode(CUserStatus *, PERSONAL_BOARD *, int, int): the personal board opened for a character:
    // its board and weapons (pbBoard, pbWeapons), the items' trash marks.
    DC_FUNCTION(0x22e740, "InitPersonalBoardMode__FP11CUserStatusP14PERSONAL_BOARDii", void, InitPersonalBoardMode, (int a0, int a1, int a2, int a3))
    {
        World &w = world();
        int n, topRow, n2, i;
        Pointer<PersonalBoard> pbBoard, pbBoard2, pbBoard3;
        Pointer<CDngStatusData> pbWeapons;
        Pointer<ItemPack> itemPack;
        w.pbWeapons = a0;
        w.pbBoard = a1;
        if (!w.perBrdTexture)
            w.perBrdTexture = CTextureManager_GetTexture2(0x1c75870, 0x29f1c8, -1);
        Pointer<PersonalBoard>(w.pbBoard)->page = a2;
        Pointer<PersonalBoard>(w.pbBoard)->tab = a3;
        Pointer<PersonalBoard>(w.pbBoard)->cursor = 0;
        Pointer<PersonalBoard>(w.pbBoard)->topRow = 0;
        Pointer<PersonalBoard>(w.pbBoard)->itemPack = w.pbWeapons + 17248;
        Pointer<PersonalBoard>(w.pbBoard)->entries = w.pbWeapons + 34044;
        n = PersonalRetMax(Pointer<PersonalBoard>(w.pbBoard)->tab) / 5;
        if (n <= 0)
            n = 1;
        pbBoard = Pointer<PersonalBoard>(w.pbBoard);
        topRow = pbBoard->topRow;
        pbBoard->scrollY = Float(127 - topRow * 40).bits;
        pbBoard2 = Pointer<PersonalBoard>(w.pbBoard);
        pbBoard2->barY = (140.0f + 114.0f * Float(int(pbBoard2->topRow)) / Float(n)).bits;
        Pointer<PersonalBoard>(w.pbBoard)->keyMode = 1;
        InitHaveData(w.pbBoard + 48);
        InitHaveWep(w.pbBoard + 68);
        Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot = -1;
        Pointer<PersonalBoard>(w.pbBoard)->half1C = 0;
        Pointer<PersonalBoard>(w.pbBoard)->word20 = 0;
        DeleteMenuTrushMark();
        n2 = -1;
        pbWeapons = Pointer<CDngStatusData>(w.pbWeapons);
        if (!pbWeapons->stockFull)
            return;
        pbBoard3 = Pointer<PersonalBoard>(w.pbBoard);
        itemPack = Pointer<ItemPack>(pbBoard3->itemPack);
        if (int16_t(itemPack->items[int8_t(itemPack->size)]) >= 132)
            n2 = 0;
        if (int16_t(*Pointer<uint16_t>(pbBoard3->entries + 1312)) >= 81)
            n2 = 2;
        i = 0;
        for (;;)
        {
            if (i >= 6)
                goto L1;
            loopTurned();
            if (int16_t(Member(CharaWeapons, weapons[10].weaponId, uint32_t(pbWeapons.address + i * 2728 + 20156))) >= 257)
                break;
            i++;
        }
        n2 = 1;
    L1:
        if (int16_t(n2))
            return;
        SetMenuTrushMark(itemPack);
    }

    // void DrawMenuVibeItem(int, int, int, int, int): an item's vibration mark drawn.
    DC_FUNCTION(0x22e180, "DrawMenuVibeItem__Fiiiii", void, DrawMenuVibeItem, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        World &w = world();
        int n = a0 + a2;
        int n2 = a1 + a3;
        int haveItemId = int16_t(Pointer<PersonalBoard>(w.pbBoard)->haveItemId);
        Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x80)).bits;
        Member(IntRect, y, frame + 0x74) = Float(Float::raw(0x28)).bits;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x20)).bits;
        int retCTex = RetCTex(haveItemId, frame + 0x98, frame + 0x9c);
        if (!retCTex)
            return;
        DrawObjectVibe(a0 + 4, a1 + 2, CTextureManager_GetTexture2(0x1c75870, 0x29f1c0, -1), frame + 0x70, 0, 80);
        int n3 = *Pointer<uint32_t>(frame + 0x9c);
        Pointer<IntRect>(frame + 0x80)->x = *Pointer<uint32_t>(frame + 0x98);
        Member(IntRect, y, frame + 0x84) = n3;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x20)).bits;
        DrawObjectVibe(n + 4, n2 + 2, retCTex, frame + 0x80, 0, 80);
        DrawObjectVibe(n, n2, retCTex, frame + 0x80, 128, 128);
        int attachVolumeForMsg = GetAttachVolumeForMsg(w.pbBoard + 316);
        int n4 = int16_t(haveItemId);
        if (n4 == 90)
            attachVolumeForMsg = int16_t(Pointer<PersonalBoard>(w.pbBoard)->haveAttachWeaponId);
        DrawAttachNumberOrWeapon(n, n2, 0, 640, n4, attachVolumeForMsg, 128, 1);
    }

    // int BoardModeChangeKey(): the board's mode changed by the keys.
    DC_FUNCTION(0x22e9b0, "BoardModeChangeKey__Fv", int, BoardModeChangeKey, ())
    {
        World &w = world();
        int tab = Pointer<PersonalBoard>(w.pbBoard)->tab;
        if (CGamePad_Down(0x1cbc540, 5))
        {
            Pointer<PersonalBoard> pbBoard(w.pbBoard);
            int page = pbBoard->page;
            if (page != 1 && page != 2 && !page)
            {
                pbBoard->tab--;
                Pointer<PersonalBoard> pbBoard2(w.pbBoard);
                int n = pbBoard2.address + 4;
                if (int(pbBoard2->tab) < 0)
                    Member(PersonalBoard, tab, uint32_t(n)) = 2;
            }
        }
        if (CGamePad_Down(0x1cbc540, 10))
        {
            Pointer<PersonalBoard> pbBoard3(w.pbBoard);
            int page2 = pbBoard3->page;
            if (page2 != 1 && page2 != 2 && !page2)
            {
                pbBoard3->tab++;
                Pointer<PersonalBoard> pbBoard4(w.pbBoard);
                int n2 = pbBoard4.address + 4;
                if (int(pbBoard4->tab) >= 3)
                    Member(PersonalBoard, tab, uint32_t(n2)) = 0;
            }
        }
        if (tab != Pointer<PersonalBoard>(w.pbBoard)->tab)
            return 1;
        return 0;
    }

    // void PersonalBoardLimmitCheck(): the board's entries checked against its limits.
    DC_FUNCTION(0x22eae0, "PersonalBoardLimmitCheck__Fv", void, PersonalBoardLimmitCheck, ())
    {
        World &w = world();
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        int n = pbBoard.address + 12;
        int personalRetMax = PersonalRetMax(pbBoard->tab);
        int topRow = Pointer<PersonalBoard>(w.pbBoard)->topRow;
        int n2 = personalRetMax / 5;
        int n3 = n2 - 4;
        if (n3 < 0)
            n3 = 0;
        if (personalRetMax - 1 >= int(Member(PersonalBoard, cursor, uint32_t(n))))
        {
            if (n3 >= topRow)
                return;
            if (n3 < 0)
                n3 = 0;
            for (;;)
            {
                Pointer<PersonalBoard> pbBoard2(w.pbBoard);
                int n4 = pbBoard2.address + 24;
                if (n3 >= int(pbBoard2->topRow))
                    return;
                loopTurned();
                --*Pointer<uint32_t>(n4);
            }
        }
        int cursor;
        for (;;)
        {
            cursor = Member(PersonalBoard, cursor, uint32_t(n));
            if (cursor < personalRetMax)
                break;
            loopTurned();
            Member(PersonalBoard, cursor, uint32_t(n)) -= 5;
        }
        Pointer<PersonalBoard>(w.pbBoard)->topRow = cursor / 5 - 3;
        Pointer<PersonalBoard> pbBoard3(w.pbBoard);
        int n5 = pbBoard3.address + 24;
        if (int(pbBoard3->topRow) < 0)
            Member(PersonalBoard, topRow, uint32_t(n5)) = 0;
        Pointer<PersonalBoard> pbBoard4(w.pbBoard);
        int topRow2 = pbBoard4->topRow;
        pbBoard4->scrollY = Float(127 - topRow2 * 40).bits;
        if (n2 <= 0)
            n2 = 4;
        Pointer<PersonalBoard> pbBoard5(w.pbBoard);
        pbBoard5->barY = (140.0f + 114.0f * Float(int(pbBoard5->topRow)) / Float(n2)).bits;
    }

    // int PersonalBoardKeySub(): the board's keys: the cursor and the entry chosen.
    DC_FUNCTION(0x22ec80, "PersonalBoardKeySub__Fv", int, PersonalBoardKeySub, ())
    {
        World &w = world();
        int n = 0;
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        int keyMode = pbBoard->keyMode;
        int n2 = pbBoard.address + 12;
        int personalRetMax = PersonalRetMax(pbBoard->tab);
        if (CGamePad_Down(0x1cbc540, 4096))
        {
            int keyMode2 = Pointer<PersonalBoard>(w.pbBoard)->keyMode;
            if (keyMode2 != 2 && keyMode2 == 1)
            {
                int cursor = Member(PersonalBoard, cursor, uint32_t(n2));
                if (cursor >= 5)
                    Member(PersonalBoard, cursor, uint32_t(n2)) = cursor - 5;
                Pointer<PersonalBoard> pbBoard2(w.pbBoard);
                int n3 = pbBoard2.address + 24;
                if (int(Member(PersonalBoard, cursor, uint32_t(n2))) / 5 < int(pbBoard2->topRow))
                    Member(PersonalBoard, topRow, uint32_t(n3))--;
            }
        }
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            int keyMode3 = Pointer<PersonalBoard>(w.pbBoard)->keyMode;
            if (keyMode3 != 2 && keyMode3 == 1)
            {
                int cursor2 = Member(PersonalBoard, cursor, uint32_t(n2));
                if (cursor2 < personalRetMax - 5)
                    Member(PersonalBoard, cursor, uint32_t(n2)) = cursor2 + 5;
                Pointer<PersonalBoard> pbBoard3(w.pbBoard);
                int n4 = pbBoard3.address + 24;
                if (int(pbBoard3->topRow + 3) < int(Member(PersonalBoard, cursor, uint32_t(n2))) / 5)
                    Member(PersonalBoard, topRow, uint32_t(n4))++;
            }
        }
        if (CGamePad_Down(0x1cbc540, 8192))
        {
            Pointer<PersonalBoard> pbBoard4(w.pbBoard);
            int n5 = pbBoard4.address + 8;
            if (pbBoard4->keyMode == 1)
            {
                int cursor3 = Member(PersonalBoard, cursor, uint32_t(n2));
                int n6 = cursor3 % 5;
                if (n6 < 4)
                    Member(PersonalBoard, cursor, uint32_t(n2)) = cursor3 + 1;
                else if (n6 == 4 && pbBoard4->page != 2)
                    Member(PersonalBoard, keyMode, uint32_t(n5)) = 2;
            }
        }
        if (CGamePad_Down(0x1cbc540, 32768))
        {
            Pointer<PersonalBoard> pbBoard5(w.pbBoard);
            int n7 = pbBoard5.address + 8;
            int keyMode4 = pbBoard5->keyMode;
            if (keyMode4 != 1)
            {
                if (keyMode4 == 2)
                    Member(PersonalBoard, keyMode, uint32_t(n7)) = 1;
            }
            else
            {
                int cursor4 = Member(PersonalBoard, cursor, uint32_t(n2));
                if (!(cursor4 % 5))
                    n = 1;
                else
                    Member(PersonalBoard, cursor, uint32_t(n2)) = cursor4 - 1;
            }
        }
        if (keyMode == Pointer<PersonalBoard>(w.pbBoard)->keyMode)
            return n;
        ComMenuSePlay(0);
        return n;
    }

    // int PersonalBoardItemPush(IHAVEITEM *, int): an item put on the board.
    DC_FUNCTION(0x22ef90, "PersonalBoardItemPush__FP9IHAVEITEMi", int, PersonalBoardItemPush, (Pointer<HaveItem> a0, int a1))
    {
        World &w = world();
        int whatIsKindofItem = WhatIsKindofItem(int16_t(a0->itemId));
        if (whatIsKindofItem && whatIsKindofItem >= 0)
            return 0;
        int n = Pointer<PersonalBoard>(w.pbBoard)->itemPack + (a1 << 1);
        int n2 = n + 14;
        int n3 = n + 220;
        if (int8_t(Element(MenuTrushMarks, marks, uint32_t(a1 + 0x1da9010))) == 1)
            return 0;
        MenuDataSwap2(n2, a0.address + 16);
        MenuDataSwap2(n3, a0.address + 18);
        if (int16_t(a0->itemId) >= 81)
        {
            a0->kind = 0;
            a0->fromSlot = Pointer<PersonalBoard>(w.pbBoard)->cursor;
        }
        if (int16_t(a0->itemId) < 132 && int16_t(*Pointer<uint16_t>(n2)) < 132)
            return 0;
        return 1;
    }

    // int PersonalBoardWeaponPush(IHAVEITEM *, int): a weapon put on the board.
    DC_FUNCTION(0x22f0a0, "PersonalBoardWeaponPush__FP9IHAVEITEMi", int, PersonalBoardWeaponPush, (Pointer<HaveItem> a0, int a1))
    {
        World &w = world();
        int n = 0;
        int whatIsKindofItem = WhatIsKindofItem(int16_t(a0->itemId));
        int n2 = a1 / 10;
        int n3 = a1 % 10;
        Pointer<WeaponHave> weaponHave(w.pbWeapons + n2 * 2728 + 17676 + n3 * 248);
        int weaponId = int16_t(weaponHave->weaponId);
        if (!whatIsKindofItem)
        {
            if (weaponId < 257)
                return 0;
            if (int16_t(a0->itemId) == 177)
            {
                Float f = Float(int16_t(weaponHave->maxWhp));
                if (asFloat(weaponHave->whp) < f)
                {
                    weaponHave->whp = f.bits;
                    if (int16_t(weaponHave->weaponId) == GetDefaultWeaponNo(n2))
                    {
                        weaponHave->weaponId++;
                        WepDataListToHaveCopy(int16_t(weaponHave->weaponId), weaponHave);
                    }
                    InitHaveData(a0);
                    n = 2;
                }
            }
            if (int16_t(a0->itemId) == 178 && int16_t(weaponHave->abs) < GetWeaponMaxExp(weaponHave) && int16_t(weaponHave->level) < 99)
            {
                int weaponId2 = int16_t(weaponHave->weaponId);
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
                int whoIsWeaponEquip = WhoIsWeaponEquip(int16_t(a0->itemId));
                if (whoIsWeaponEquip != n2)
                    n = 0;
                else
                {
                    int itemId = int16_t(a0->itemId);
                    int weaponId3 = int16_t(weaponHave->weaponId);
                    MenuDataSwap4(w.pbBoard + 68, weaponHave);
                    a0->itemId = weaponId3;
                    weaponHave->weaponId = itemId;
                    Pointer<CDngStatusData> dngStatusData(whoIsWeaponEquip + w.pbWeapons);
                    int n4 = dngStatusData.address + 17216;
                    if (n3 == int8_t(dngStatusData->weaponSlots[0]))
                    {
                        Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot = n3;
                        Pointer<CDngStatusData>(whoIsWeaponEquip + w.pbWeapons)->weaponSlots[0] = 255;
                    }
                    else if (int(Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot) >= 0)
                    {
                        Element(CDngStatusData, weaponSlots, uint32_t(n4)) = n3;
                        Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot = -1;
                    }
                    n = 1;
                    a0->kind = 1;
                    a0->fromSlot = a1;
                }
            }
            else
            {
                Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot = -1;
                if (n3 == int8_t(Pointer<CDngStatusData>(n2 + w.pbWeapons)->weaponSlots[0]))
                {
                    Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot = n3;
                    Pointer<CDngStatusData>(n2 + w.pbWeapons)->weaponSlots[0] = 255;
                }
                a0->kind = 1;
                a0->fromSlot = a1;
                a0->itemId = weaponHave->weaponId;
                memcpy(w.pbBoard + 68, weaponHave.address, 248);
                InitHaveWep(weaponHave);
                weaponHave->weaponId = 0;
                if (int16_t(weaponHave->weaponId) >= 257 || int16_t(a0->itemId) >= 257)
                    n = 1;
            }
        }
        return n;
    }

    // int PersonalBoardAttachPush(IHAVEITEM *, int): an attachment put on the board.
    DC_FUNCTION(0x22f3f0, "PersonalBoardAttachPush__FP9IHAVEITEMi", int, PersonalBoardAttachPush, (Pointer<HaveItem> a0, int a1))
    {
        World &w = world();
        int whatIsKindofItem = WhatIsKindofItem(int16_t(a0->itemId));
        if (whatIsKindofItem != 2 && whatIsKindofItem >= 0)
            return 0;
        a0->kind = 2;
        a0->fromSlot = a1;
        Pointer<AttachList> attachList(w.pbWeapons + 34044 + (a1 << 5));
        int itemId = int16_t(a0->itemId);
        int itemId2 = int16_t(attachList->itemId);
        MenuDataSwap5(attachList, w.pbBoard + 316);
        a0->itemId = itemId2;
        attachList->itemId = itemId;
        if (int16_t(a0->itemId) < 81 && int16_t(attachList->itemId) < 81)
            return 0;
        return 1;
    }

    // void PersonalBoardItemGetorSwap(int): the entry got or swapped by its kind.
    DC_FUNCTION(0x22f4d0, "PersonalBoardItemGetorSwap__Fi", int, PersonalBoardItemGetorSwap, (int a0))
    {
        World &w = world();
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        int n = pbBoard.address + 48;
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
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        int n = pbBoard.address + 48;
        int haveFromSlot = pbBoard->haveFromSlot;
        int haveKind = pbBoard->haveKind;
        if (haveKind == 2)
        {
            Pointer<AttachList> attachList(w.pbWeapons + 34044 + (haveFromSlot << 5));
            int haveItemId = int16_t(Member(PersonalBoard, haveItemId, uint32_t(n + 16)));
            int itemId = int16_t(attachList->itemId);
            MenuDataSwap5(attachList, pbBoard.address + 316);
            Member(PersonalBoard, haveItemId, uint32_t(n + 16)) = itemId;
            attachList->itemId = haveItemId;
        }
        else if (haveKind != 1)
        {
            if (!haveKind)
            {
                int n2 = pbBoard->itemPack + (haveFromSlot << 1);
                MenuDataSwap2(n2 + 14, n + 16);
                MenuDataSwap2(n2 + 220, n + 18);
            }
        }
        else
        {
            int haveItemId2 = int16_t(Member(PersonalBoard, haveItemId, uint32_t(n + 16)));
            if (haveItemId2 >= 257)
            {
                int n3 = haveFromSlot / 10;
                int n4 = haveFromSlot % 10;
                Pointer<WeaponHave> weaponHave(w.pbWeapons + n3 * 2728 + 17676 + n4 * 248);
                int weaponId = int16_t(weaponHave->weaponId);
                MenuDataSwap4(pbBoard.address + 68, weaponHave);
                Member(PersonalBoard, haveItemId, uint32_t(n + 16)) = weaponId;
                weaponHave->weaponId = haveItemId2;
                Pointer<PersonalBoard> pbBoard2(w.pbBoard);
                int n5 = pbBoard2.address + 348;
                if (int(pbBoard2->heldEquipSlot) >= 0)
                {
                    Pointer<CDngStatusData>(n3 + w.pbWeapons)->weaponSlots[0] = Member(PersonalBoard, heldEquipSlot, uint32_t(n5));
                    Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot = -1;
                }
                else if (n4 == int8_t(Pointer<CDngStatusData>(n3 + w.pbWeapons)->weaponSlots[0]))
                {
                    Member(PersonalBoard, heldEquipSlot, uint32_t(n5)) = n4;
                    Pointer<CDngStatusData>(n3 + w.pbWeapons)->weaponSlots[0] = 255;
                }
            }
        }
        if (int16_t(Member(PersonalBoard, haveItemId, uint32_t(n + 16))) >= 81)
            return;
        InitHaveData(n);
        InitHaveWep(w.pbBoard + 68);
        Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot = -1;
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
            return int8_t(*Pointer<uint8_t>(Pointer<PersonalBoard>(world().pbBoard)->itemPack));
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
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        int topRow = pbBoard->topRow;
        Float scrollY = asFloat(pbBoard->scrollY);
        pbBoard->scrollY = (scrollY + (Float(a1 + 6 - topRow * 40) - scrollY) / 4.0f).bits;
        Pointer<PersonalBoard> pbBoard2(w.pbBoard);
        int fptosi2 = fptosi(asFloat(pbBoard2->scrollY));
        int page = pbBoard2->page;
        if (!page || page == 2)
            MenuTextureReload(int16_t(Pointer<CTexture>(w.perBrdTexture)->group));
        int n4 = 0;
        if (a2 == 1)
            n4 = 2;
        DrawPerBoardDraw(n4, personalRetMax, n3, fptosi2, n, n2, w.perBrdTexture, a3);
        int page2 = Pointer<PersonalBoard>(w.pbBoard)->page;
        if (page2)
        {
            if (page2 == 2)
                MenuTextureReload(int16_t(Pointer<CTexture>(w.perBrdTexture)->group));
        }
        else
            MenuTextureReload(w.menuTexture);
        CommonIconDraw(a2, personalRetMax, n3 + 2, fptosi2 + 6, n, n2, a3);
        MenuTextureReload(int16_t(Pointer<CTexture>(w.perBrdTexture)->group));
        PersonalBoardOptionDraw(a2, personalRetMax, a0, a1, w.perBrdTexture, a3);
    }

    // void PersonalBoardOptionDraw(int, int, int, int, CTexture *, int): the board's option row drawn.
    DC_FUNCTION(0x230140, "PersonalBoardOptionDraw__FiiiiP8CTexturei", void, PersonalBoardOptionDraw, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        World &w = world();
        PersonalBoardTagDraw(a0, a2, a3, a4, 0, a5);
        PersonalBoardDrawWaku(a2, a3, a4, a5);
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        PersonalBoardScrlBarDraw(a1, a2, a3, pbBoard.address + 20, uint8_t(pbBoard->topRow), a4, a5);
        PersonalBoardMaxDraw(a1, a2, a3, a4, a5);
    }

    // void PersonalBoardMaxDraw(int, int, int, CTexture *, int): the board's counts against their limits drawn.
    DC_FUNCTION(0x2309c0, "PersonalBoardMaxDraw__FiiiP8CTexturei", void, PersonalBoardMaxDraw, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xc0> frame;
        World &w = world();
        Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0x100)).bits;
        Member(IntRect, y, frame + 0xa4) = Float(Float::raw(0x90)).bits;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x30)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x30)).bits;
        Pointer<IntRect>(frame + 0x90)->x = a1 + 210;
        Member(IntRect, y, frame + 0x94) = a2 - 39;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x30)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x2f)).bits;
        DrawMenu2DSprite(a3, frame + 0x90, frame + 0xa0, a4);
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x2955d0);
        int i = a1 + 247;
        int n = a2 - 14;
        if (Pointer<PersonalBoard>(w.pbBoard)->page == 2)
            i += 2;
        DrawMenuNumber(a0, i, n, a3, frame + 0x80, 1, a4);
        int n2 = a1 + 244;
        int n3 = a2 - 34;
        int nowModeMaxNum = 0;
        *Pointer<uint32_t>(frame + 0xbc) = 0;
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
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
                int haveItemId = int16_t(Pointer<PersonalBoard>(w.pbBoard)->haveItemId);
                if (haveItemId >= 81)
                {
                    int whatIsKindofItem = WhatIsKindofItem(haveItemId);
                    if (whatIsKindofItem == Pointer<PersonalBoard>(w.pbBoard)->tab)
                        nowModeMaxNum++;
                }
                if (a0 < nowModeMaxNum)
                    *Pointer<uint32_t>(frame + 0xbc) = 1;
                break;
            }
            default:
                for (int i2 = 0; turn(i2 < a0); i2++)
                {
                    if (int16_t(*Pointer<uint16_t>(pbBoard->atoraParts + (i2 << 1))) >= 0)
                        nowModeMaxNum++;
                }
                if (int16_t(pbBoard->haveItemId) >= 0)
                    nowModeMaxNum++;
                break;
            }
        }
        if (*Pointer<uint32_t>(frame + 0xbc))
            Member(ScreenRect, y, frame + 0x84) += Member(ScreenRect, height, frame + 0x8c);
        DrawMenuNumber(nowModeMaxNum, n2, n3, a3, frame + 0x80, 1, a4);
    }

    // void CommonTrushDraw(int, int, int): the trash mark drawn.
    DC_FUNCTION(0x231060, "CommonTrushDraw__Fiii", void, CommonTrushDraw, (int a0, int a1, int a2))
    {
        Frame<0x50> frame;
        World &w = world();
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        int n = pbBoard.address + 28;
        Pointer<IntRect>(frame + 0x30)->x = Float(Float::raw(0x190)).bits;
        Member(IntRect, y, frame + 0x34) = Float(Float::raw(0x90)).bits;
        Member(IntRect, w, frame + 0x38) = Float(Float::raw(0x30)).bits;
        Member(IntRect, h, frame + 0x3c) = Float(Float::raw(0x30)).bits;
        Pointer<IntRect>(frame + 0x40)->x = a0;
        Member(IntRect, y, frame + 0x44) = a1 + 1;
        Member(IntRect, w, frame + 0x48) = Float(Float::raw(0x30)).bits;
        Member(IntRect, h, frame + 0x4c) = Float(Float::raw(0x2f)).bits;
        if (int16_t(pbBoard->half1C) != 1)
        {
            if (pbBoard->keyMode == 2)
                Pointer<IntRect>(frame + 0x30)->x = Float(Float::raw(0x130)).bits;
            DrawMenu2DSprite(w.perBrdTexture, frame + 0x40, frame + 0x30, a2);
            return;
        }
        int word20 = Member(PersonalBoard, word20, uint32_t(n + 4));
        if (word20 >= 4 && word20 < 13)
        {
            if (word20 >= 7 && word20 < 10)
                Pointer<IntRect>(frame + 0x30)->x += 48;
        }
        else
            Pointer<IntRect>(frame + 0x30)->x -= 48;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x40, frame + 0x30, a2);
        Member(PersonalBoard, word20, uint32_t(n + 4))++;
        if (word20 < 16)
            return;
        Member(PersonalBoard, half1C, uint32_t(n)) = 0;
        Member(PersonalBoard, word20, uint32_t(n + 4)) = 0;
    }

    // int IsEnableTrushThrow(int): whether the entry can be thrown away.
    DC_FUNCTION(0x2311a0, "IsEnableTrushThrow__Fi", int, IsEnableTrushThrow, (int a0))
    {
        World &w = world();
        int n, whoIsWeaponEquip, defaultWeaponNo, i, weaponId, menuHebikiriFlag, kind;
        Pointer<WeaponHave> weaponHave;
        Pointer<ItemInfo> commonItemInfo;
        Pointer<UseItemData> itemData;
        n = 0;
        if (a0 >= 257)
        {
            whoIsWeaponEquip = WhoIsWeaponEquip(a0);
            weaponHave = Pointer<WeaponHave>(w.pbWeapons + whoIsWeaponEquip * 2728 + 17676);
            defaultWeaponNo = GetDefaultWeaponNo(whoIsWeaponEquip);
            i = 0;
            for (;;)
            {
                if (i >= 11)
                    goto L1;
                loopTurned();
                weaponId = int16_t(weaponHave[i].weaponId);
                if (weaponId == defaultWeaponNo || weaponId == defaultWeaponNo + 1)
                    break;
                i++;
            }
            n = 1;
        L1:
            if (int8_t(Pointer<CDngStatusData>(w.pbWeapons)->partySize) - 1 < whoIsWeaponEquip)
                n = 1;
            if (a0 == 268)
            {
                menuHebikiriFlag = GetMenuHebikiriFlag();
                if (!menuHebikiriFlag)
                    n = menuHebikiriFlag;
            }
            if (int(Pointer<PersonalBoard>(w.pbBoard)->heldEquipSlot) >= 0)
                n = 0;
        }
        if (a0 < 81)
            return n;
        if (a0 >= 257)
            return n;
        commonItemInfo = Pointer<ItemInfo>(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return n;
        kind = int8_t(commonItemInfo->kind);
        if (kind != 1)
        {
            if (kind)
                return n;
            if (!GetAttachData(a0))
                return n;
            return 1;
        }
        itemData = Pointer<UseItemData>(GetItemData(a0));
        if (!itemData)
            return n;
        if (int16_t(itemData->kind) & 16)
            return 0;
        return 1;
    }

    // int SearchBoardNowPosItemExist(int, int): whether the board holds an entry at a place.
    DC_FUNCTION(0x2314e0, "SearchBoardNowPosItemExist__Fii", int, SearchBoardNowPosItemExist, (int a0, int a1))
    {
        World &w = world();
        if (a0 == 2)
        {
            Pointer<AttachList> attachList(w.pbWeapons + 34044);
            if (attachList)
                return int16_t(attachList[a1].itemId);
            return -1;
        }
        if (a0 == 1)
        {
            int n = a1 % 10;
            Pointer<WeaponHave> weaponHave(w.pbWeapons + a1 / 10 * 2728 + 17676 + n * 248);
            if (weaponHave)
                return int16_t(weaponHave->weaponId);
            return -1;
        }
        if (a0)
            return -1;
        Pointer<ItemPack> itemPack(w.pbWeapons + 17248);
        if (!itemPack)
            return -1;
        return int16_t(itemPack->items[a1]);
    }

    // int GetBoardSpace(int, int *): the board's free space for a kind.
    DC_FUNCTION(0x2315c0, "GetBoardSpace__FiPi", int, GetBoardSpace, (int a0, int a1))
    {
        World &w = world();
        int n, personalRetMax, n2, i, i2, i3, whoIsWeaponEquip, i4, i5;
        Pointer<ItemPack> itemPack;
        Pointer<WeaponHave> weaponHave;
        Pointer<AttachList> attachList;
        n = -1;
        if (a0 < 81)
            return -1;
        *Pointer<uint32_t>(a1) = WhatIsKindofItem(a0);
        personalRetMax = PersonalRetMax(*Pointer<uint32_t>(a1));
        n2 = *Pointer<uint32_t>(a1);
        if (n2 != 2)
        {
            if (n2 != 1)
            {
                if (!n2)
                {
                    itemPack = Pointer<ItemPack>(w.pbWeapons + 17248);
                    i = 0;
                    for (i2 = 0; turn(i2 < 3); i2++)
                        i += int16_t(itemPack->slotCounts[i2]);
                    i3 = 0;
                    for (;;)
                    {
                        if (i3 >= personalRetMax - i)
                            goto L1;
                        loopTurned();
                        if (int16_t(itemPack->items[i3]) < 132 && !Element(MenuTrushMarks, marks, uint32_t(i3 + 0x1da9010)))
                            break;
                        i3++;
                    }
                    n = i3;
                }
            }
            else
            {
                whoIsWeaponEquip = WhoIsWeaponEquip(a0);
                weaponHave = Pointer<WeaponHave>(w.pbWeapons + whoIsWeaponEquip * 2728 + 17676);
                i4 = 0;
                for (;;)
                {
                    if (i4 >= 10)
                        goto L1;
                    loopTurned();
                    if (int16_t(weaponHave[i4].weaponId) < 257)
                        break;
                    i4++;
                }
                n = i4 + whoIsWeaponEquip * 10;
            }
        }
        else
        {
            attachList = Pointer<AttachList>(w.pbWeapons + 34044);
            i5 = 0;
            for (;;)
            {
                if (i5 >= personalRetMax)
                    goto L1;
                loopTurned();
                if (int16_t(attachList[i5].itemId) < 81)
                    break;
                i5++;
            }
            n = i5;
        }
    L1:
        return n;
    }

    // void CommonMoneyBoardDraw(int, int, int, int): the money board drawn.
    DC_FUNCTION(0x231360, "CommonMoneyBoardDraw__Fiiii", void, CommonMoneyBoardDraw, (int a0, int a1, int a2, int a3))
    {
        Frame<0xd0> frame;
        World &w = world();
        int n = a1 + 2;
        Pointer<IntRect>(frame + 0x80)->x = Float(Float::raw(0x160)).bits;
        Member(IntRect, y, frame + 0x84) = Float(Float::raw(0xc0)).bits;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x1c)).bits;
        Pointer<IntRect>(frame + 0x70)->x = a0;
        Member(IntRect, y, frame + 0x74) = n;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x1b)).bits;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x70, frame + 0x80, a3);
        Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0x17a)).bits;
        Member(IntRect, y, frame + 0xa4) = Float(Float::raw(0xc0)).bits;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x1c)).bits;
        Pointer<IntRect>(frame + 0x90)->x = a0 + 26;
        Member(IntRect, y, frame + 0x94) = n;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x2a)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x1b)).bits;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x90, frame + 0xa0, a3);
        Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x19a)).bits;
        Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0xc0)).bits;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x1c)).bits;
        Pointer<IntRect>(frame + 0xb0)->x = a0 + 68;
        Member(IntRect, y, frame + 0xb4) = n;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x1a)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x1b)).bits;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0xb0, frame + 0xc0, a3);
        int n2 = frame + 0x60;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x2955e0);
        DrawMenuNumber(a2, a0 + 85, a1 + 8, w.perBrdTexture, n2, 0, a3);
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
        *Pointer<uint32_t>(a0) = mainMenuRightHelpWinLangFrame->langOffsets[0].x;
        *Pointer<uint32_t>(a1) = mainMenuRightHelpWinLangFrame->langOffsets[0].y;
        *Pointer<uint32_t>(a2) = mainMenuRightHelpWinLangFrame->langOffsets[0].z;
        *Pointer<uint32_t>(a3) = mainMenuRightHelpWinLangFrame->langOffsets[0].w;
        return 0;
    }

    // GetMainMenuRightHelpMsgLangOffset(int &, int &): it calls GetMenuLangFlag.
    DC_FUNCTION(0x22e3c0, "GetMainMenuRightHelpMsgLangOffset__FRiRi", int, GetMainMenuRightHelpMsgLangOffset, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = frame + 0x30;
        Float offsets45 = asFloat(helpMsgLangOffsets().offsets45);
        int offsets6 = int16_t(helpMsgLangOffsets().offsets6);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x295560);
        *Pointer<uint32_t>(n + 8) = offsets45.bits;
        *Pointer<uint16_t>(n + 12) = offsets6;
        Pointer<HelpMsgLangOffsetFrame> helpMsgLangOffsetFrame((GetMenuLangFlag() << 1) + (frame + 0));
        *Pointer<uint32_t>(a0) = int8_t(helpMsgLangOffsetFrame->offsets[0].x);
        *Pointer<uint32_t>(a1) = int8_t(helpMsgLangOffsetFrame->offsets[0].y);
        return 1;
    }

    // InitHaveData(IHAVEITEM *): it calls memset.
    DC_FUNCTION(0x22e440, "InitHaveData__FP9IHAVEITEM", int, InitHaveData, (int a0))
    {
        return memset(a0, -1, 20);
    }

    // InitHaveWep(WEAPON_HAVE *): it calls memset.
    DC_FUNCTION(0x22e470, "InitHaveWep__FP11WEAPON_HAVE", int, InitHaveWep, (Pointer<WeaponHave> a0))
    {
        int memset2 = memset(a0.address, 0, 248);
        a0->weaponId = 65535;
        return memset2;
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
            i += int16_t(a0->slotCounts[i2]);
        int i3 = int8_t(a0->size) - 1;
        for (;;)
        {
            if (i3 < 0)
                return;
            loopTurned();
            if (int16_t(a0->items[i3]) < 132 && i > 0)
            {
                Element(MenuTrushMarks, marks, uint32_t(i3 + 0x1da9010)) = 1;
                i--;
            }
            else
                Element(MenuTrushMarks, marks, uint32_t(i3 + 0x1da9010)) = 0;
            i3--;
        }
    }

    // DeleteMenuTrushMark(): it calls memset.
    DC_FUNCTION(0x22e710, "DeleteMenuTrushMark__Fv", int, DeleteMenuTrushMark, ())
    {
        return memset(0x1da9010, 0, 100);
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
        Pointer<IntRect>(frame + 0x60)->x = 0;
        Member(IntRect, y, frame + 0x64) = 0;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x14)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0xc0)).bits;
        Pointer<IntRect>(frame + 0x50)->x = a0;
        Member(IntRect, y, frame + 0x54) = a1 + 1;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0x14)).bits;
        Member(IntRect, h, frame + 0x5c) = Float(Float::raw(0xbf)).bits;
        DrawMenu2DSprite(a2, frame + 0x50, frame + 0x60, a3);
        Pointer<IntRect>(frame + 0x80)->x = Float(Float::raw(0x14)).bits;
        Member(IntRect, y, frame + 0x84) = 0;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0xc8)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0x70)->x = a0 + 20;
        Member(IntRect, y, frame + 0x74) = a1 + 1;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0xc8)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x13)).bits;
        DrawMenu2DSprite(a2, frame + 0x70, frame + 0x80, a3);
        Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0xdc)).bits;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x24)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0xc0)).bits;
        Pointer<IntRect>(frame + 0x90)->x = a0 + 220;
        Member(IntRect, y, frame + 0x94) = a1 + 1;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x24)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0xbf)).bits;
        DrawMenu2DSprite(a2, frame + 0x90, frame + 0xa0, a3);
        Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x14)).bits;
        Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0xa0)).bits;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0xc8)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0xb0)->x = a0 + 20;
        Member(IntRect, y, frame + 0xb4) = a1 + 161;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0xc8)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x1f)).bits;
        DrawMenu2DSprite(a2, frame + 0xb0, frame + 0xc0, a3);
    }

    // PersonalBoardScrlBarDraw(int, int, int, float &, unsigned char, CTexture *, int): it calls fptosi,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x230720, "PersonalBoardScrlBarDraw__FiiiRfUcP8CTexturei", void, PersonalBoardScrlBarDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xf0> frame;
        int n = a1 + 232;
        int n2 = a0 / 5;
        if (n2 <= 0)
            n2 = 1;
        int fptosi2 = fptosi(456.0f / Float(n2) - 8.0f);
        int n3 = fptosi2;
        if (114.0f < Float(fptosi2))
            n3 = 105;
        Pointer<IntRect>(frame + 0xb0)->x = Float(Float::raw(0xae)).bits;
        int n4 = frame + 0xb4;
        Member(IntRect, y, uint32_t(n4)) = Float(Float::raw(0x14)).bits;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x4)).bits;
        Float f;
        if (a4 >= 0)
            f = Float(a4);
        else
        {
            Float f2 = Float(int((uint32_t(a4) >> 1) | (a4 & 1)));
            f = f2 + f2;
        }
        Float f3 = asFloat(*Pointer<uint32_t>(a3));
        Float f4 = f3 + (Float(a2 + 22) + 114.0f * f / Float(n2) - f3) / 4.0f;
        *Pointer<uint32_t>(a3) = f4.bits;
        Pointer<IntRect>(frame + 0xc0)->x = n;
        Member(IntRect, y, frame + 0xc4) = fptosi(f4);
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x4)).bits;
        DrawMenu2DSprite(a5, frame + 0xc0, frame + 0xb0, a6);
        Member(IntRect, y, uint32_t(n4)) += 4;
        Pointer<IntRect>(frame + 0xd0)->x = n;
        Float f5 = 4.0f + f4;
        Member(IntRect, y, frame + 0xd4) = fptosi(f5);
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0xdc) = n3 + 1;
        DrawMenu2DSprite(a5, frame + 0xd0, frame + 0xb0, a6);
        Member(IntRect, y, uint32_t(n4)) += 4;
        Pointer<IntRect>(frame + 0xe0)->x = n;
        Member(IntRect, y, frame + 0xe4) = fptosi(f5 + Float(n3));
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x4)).bits;
        DrawMenu2DSprite(a5, frame + 0xe0, frame + 0xb0, a6);
    }

    // DrawPersonalBoardBase(int, int, int, int, int, CTexture *, int): it calls MenuTextureClip, GetVif1Packet,
    // set2DSprite.
    DC_ROUTINE(0x230c00, "DrawPersonalBoardBase__FiiiiiP8CTexturei", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x230ca0: goto L230ca0;
        case 0x230d24: goto L230d24;
        case 0x230d54: goto L230d54;
        case 0x230ce8: goto L230ce8;
        default: break;
        }
        call.open(0xf0, saves);
        r[18] = r[4];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xbc) = r[5].uw[0];
        r[12] = r[6];
        r[11] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[20] = r[10];
        r[4].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xbc));
        r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(r[12].uw[0] - 0x27)) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L230c6c;
        r[3].ud[0] = sx(r[11].uw[0] - 0x1);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
        L230c6c:
        }
        else
        {
            DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe0) = 0x14;
            r[2].ud[0] = 0x28;
            DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xe4) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xbc);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xe4);
            r[7] = r[12];
            r[8] = r[11];
            if (call.callGuest(8, 0x22de80, 0x230ca0)) // MenuTextureClip
                return;
        L230ca0:
            r[19].ud[0] = 9;
            r[3].ud[0] = 0x80;
            r[30].ud[0] = sx(call.sp() + 0xea);
            DC_MEMBER(SpriteRgba, blue, call.ram, r[30].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[23].ud[0] = sx(call.sp() + 0xe9);
            DC_MEMBER(SpriteRgba, green, call.ram, r[23].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0xe8) = static_cast<uint8_t>(r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
            r[21].ud[0] = sx(call.sp() + 0xee);
            DC_MEMBER(SpriteRgba, blue, call.ram, r[21].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[22].ud[0] = sx(call.sp() + 0xed);
            DC_MEMBER(SpriteRgba, green, call.ram, r[22].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0xec) = static_cast<uint8_t>(r[3].uw[0]);
            DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xef) = static_cast<uint8_t>(r[20].uw[0]);
            DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0xeb) = static_cast<uint8_t>(r[20].uw[0]);
            r[20] = {};
            goto L230d80;
            for (;;)
            {
            L230ce8:
                r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xe4));
                r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe0));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0x20;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
                r[2].ud[0] = 0x28;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[4].uw[0];
                r[3].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0xbc));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[18].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[4].uw[0];
                if (call.callGuest(8, 0x12e280, 0x230d24)) // GetVif1Packet
                    return;
            L230d24:
                r[3].ud[0] = 1;
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
                r[4] = r[2];
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0xc0);
                r[7].ud[0] = sx(call.sp() + 0xd0);
                r[8].ud[0] = sx(call.sp() + 0xe8);
                r[9].ud[0] = sx(call.sp() + 0xec);
                r[10] = r[8];
                r[11] = r[9];
                if (call.callGuest(8, 0x15c980, 0x230d54)) // set2DSprite
                    return;
            L230d54:
                r[3].ud[0] = DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0xec);
                DC_MEMBER(SpriteRgba, blue, call.ram, r[30].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                DC_MEMBER(SpriteRgba, green, call.ram, r[23].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0xe8) = static_cast<uint8_t>(r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
                DC_MEMBER(SpriteRgba, blue, call.ram, r[21].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                DC_MEMBER(SpriteRgba, green, call.ram, r[22].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0xec) = static_cast<uint8_t>(r[3].uw[0]);
                r[19].ud[0] = sx(r[19].uw[0] - 0x1);
                r[18].ud[0] = sx(r[18].uw[0] + 0x28);
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L230d80:
                r[3].ud[0] = sd(r[20].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x230ce8))
                    return;
            }
        }
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x230c00, 0x230ca0, 0x230d24, 0x230d54, 0x230ce8);

    // DrawPerBoardDraw(int, int, int, int, int, int, CTexture *, int): it calls DrawPersonalBoardBase, MenuTextureClip,
    // GetVif1Packet, set2DSprite.
    DC_ROUTINE(0x230dc0, "DrawPerBoardDraw__FiiiiiiP8CTexturei", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x230e38: goto L230e38;
        case 0x230f08: goto L230f08;
        case 0x230f8c: goto L230f8c;
        case 0x230fbc: goto L230fbc;
        case 0x230f50: goto L230f50;
        case 0x230e14: goto L230e14;
        default: break;
        }
        call.open(0x110, saves);
        r[22] = r[4];
        DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xc0) = r[6].uw[0];
        r[21] = r[8];
        r[20] = r[9];
        DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xbc) = r[10].uw[0];
        r[19] = r[11];
        r[16] = r[7];
        r[17] = {};
        goto L231018;
    L230e14:
        r[4].ud[0] = sx(DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xc0));
        r[5] = r[16];
        r[6] = r[21];
        r[7] = r[20];
        r[8].ud[0] = 5;
        r[9].ud[0] = sx(DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xbc));
        r[10] = r[19];
        if (call.callGuest(8, 0x230c00, 0x230e38)) // DrawPersonalBoardBase
            return;
    L230e38:
        r[5] = {};
        r[4].ud[0] = 2;
        if (r[22].ud[0] != r[4].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[22].ud[0] != r[3].ud[0])
            {
                if (r[22].ud[0] == 0)
                    goto L230ea4;
                goto L230ea4;
            }
            if (r[17].ud[0] != r[4].ud[0])
                goto L230ea4;
            r[5] = r[3];
        }
        else
        {
            r[3].ud[0] = r[17].ud[0] & 0x1;
            if (sd(r[17].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                }
            }
            if (r[3].ud[0] == 0)
            {
                if (r[17].ud[0] != 0)
                {
                    r[5].ud[0] = 1;
                }
            }
        }
    L230ea4:
        if (r[5].ud[0] != 0)
        {
            r[30].ud[0] = sx(DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xc0) - 0x4);
            DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xfc) = r[16].uw[0] - 0x8;
            DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x100) = 0x3c;
            DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x104) = 0x10;
            r[4].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xfc));
            r[3].ud[0] = sx(r[4].uw[0] + 0x10);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0xfc);
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    r[6].ud[0] = sx(call.sp() + 0x104);
                    r[7] = r[21];
                    r[8] = r[20];
                    if (call.callGuest(8, 0x22de80, 0x230f08)) // MenuTextureClip
                        return;
                L230f08:
                    r[18].ud[0] = 9;
                    r[4].ud[0] = 0x80;
                    DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x10a) = static_cast<uint8_t>(r[4].uw[0]);
                    DC_MEMBER(SpriteRgba, green, call.ram, call.sp() + 0x109) = static_cast<uint8_t>(r[4].uw[0]);
                    DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x108) = static_cast<uint8_t>(r[4].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] - r[18].uw[0]);
                    DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x10e) = static_cast<uint8_t>(r[4].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0x10d);
                    DC_MEMBER(SpriteRgba, green, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x10c) = static_cast<uint8_t>(r[4].uw[0]);
                    DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x10f) = static_cast<uint8_t>(r[19].uw[0]);
                    DC_MEMBER(SpriteRgba, alpha, call.ram, call.sp() + 0x10b) = static_cast<uint8_t>(r[19].uw[0]);
                    r[23] = {};
                    goto L230ff8;
                    for (;;)
                    {
                    L230f50:
                        r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x104));
                        r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x100));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = 0x20;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[3].uw[0];
                        r[2].ud[0] = 0x28;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[4].uw[0];
                        r[3].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xfc));
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[30].uw[0];
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[4].uw[0];
                        if (call.callGuest(8, 0x12e280, 0x230f8c)) // GetVif1Packet
                            return;
                    L230f8c:
                        r[3].ud[0] = 1;
                        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
                        r[4] = r[2];
                        r[5].ud[0] = sx(DC_MEMBER(ArgSpills, r10, call.ram, call.sp() + 0xbc));
                        r[6].ud[0] = sx(call.sp() + 0xd0);
                        r[7].ud[0] = sx(call.sp() + 0xe0);
                        r[8].ud[0] = sx(call.sp() + 0x108);
                        r[9].ud[0] = sx(call.sp() + 0x10c);
                        r[10] = r[8];
                        r[11] = r[9];
                        if (call.callGuest(8, 0x15c980, 0x230fbc)) // set2DSprite
                            return;
                    L230fbc:
                        r[4].ud[0] = DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x10c);
                        DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x10a) = static_cast<uint8_t>(r[4].uw[0]);
                        DC_MEMBER(SpriteRgba, green, call.ram, call.sp() + 0x109) = static_cast<uint8_t>(r[4].uw[0]);
                        DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x108) = static_cast<uint8_t>(r[4].uw[0]);
                        r[4].ud[0] = sx(r[4].uw[0] - r[18].uw[0]);
                        DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x10e) = static_cast<uint8_t>(r[4].uw[0]);
                        r[3].ud[0] = sx(call.sp() + 0x10d);
                        DC_MEMBER(SpriteRgba, green, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                        DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x10c) = static_cast<uint8_t>(r[4].uw[0]);
                        r[18].ud[0] = sx(r[18].uw[0] - 0x1);
                        r[30].ud[0] = sx(r[30].uw[0] + 0x28);
                        r[23].ud[0] = sx(r[23].uw[0] + 0x1);
                    L230ff8:
                        r[3].ud[0] = sd(r[23].ud[0]) < 5 ? 1 : 0;
                        if (r[3].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x230f50))
                            return;
                    }
                }
            }
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x28);
        r[3].ud[0] = sd(r[20].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L231018:
            r[3].ud[0] = sd(r[17].ud[0]) < 26 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x230e14))
                    return;
                goto L230e14;
            }
        }
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x230dc0, 0x230e38, 0x230f08, 0x230f8c, 0x230fbc, 0x230f50, 0x230e14);
}
