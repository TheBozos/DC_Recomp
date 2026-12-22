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
    DC_ROUTINE(0x230210, "PersonalBoardTagDraw__FiiiP8CTextureii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        constexpr uint32_t kSprite = 0x22cf20, kPacket = 0x12e280, kSet2DSprite = 0x15c630;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t off, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(off) = x;
            local(off + 4) = y;
            local(off + 8) = width;
            local(off + 0xc) = height;
        };
        // set2DSprite(packet (r2), texture, sp + to, sp + from, the behind alpha x3, alpha).
        const auto behind = [&](uint32_t texture, uint32_t to, uint32_t from, uint32_t ret) {
            r[3].ud[0] = *Ptr<uint8_t>{call.ram, call.sp() + 0xa0};
            r[8] = r[3];
            r[9] = r[8];
            r[10] = r[8];
            r[11].ud[0] = r[18].ud[0] & 0xff;
            r[4] = r[2];
            r[5].ud[0] = sx(texture);
            r[6].ud[0] = sx(call.sp() + to);
            r[7].ud[0] = sx(call.sp() + from);
            return call.callGuest(8, kSet2DSprite, ret);
        };
        const auto sprite = [&](uint32_t texture, uint32_t to, uint32_t from, uint32_t ret) {
            r[4].ud[0] = sx(texture);
            r[5].ud[0] = sx(call.sp() + to);
            r[6].ud[0] = sx(call.sp() + from);
            r[7] = r[18];
            return call.callGuest(8, kSprite, ret); // DrawMenu2DSprite
        };
        switch (call.from)
        {
        case 0x2302a4: goto tab;
        case 0x2302f4: goto tabPacket;
        case 0x230320: goto tabDrawn;
        case 0x23038c: goto front;
        case 0x230418: goto lang;
        case 0x23048c: goto out;
        case 0x2304ac: goto reloaded;
        case 0x2304bc: goto villages;
        case 0x2304d4: goto village;
        case 0x2305b8: goto barDrawn;
        case 0x230630: goto villagePacket;
        case 0x23065c: goto villageDrawn;
        case 0x2306e8: goto out;
        default: break;
        }
        call.open(0x200, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[23] = r[7];
        r[30] = r[8];
        r[18] = r[9];
        r[3].ud[0] = 0x80;
        local(0xa0) = 0x80;
        r[4].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, world().pbBoard));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                    goto out;
                r[2].ud[0] = 0x40;
                local(0xa0) = 0x40;
            }
            r[17] = {};
            r[22] = {};
            goto tabsTest;
            for (;;)
            {
            tab:
                if (r[21].ud[0] != r[17].ud[0])
                {
                    r[16].ud[0] = sx(r[19].uw[0] - 0x30);
                    r[2].ud[0] = sx(r[17].uw[0] * 0x30);
                    r[3].ud[0] = 0x100;
                    rect(0x150, 0x100, r[2].uw[0], 0x100, 0x30);
                    rect(0x140, r[20].uw[0], r[16].uw[0] + 2, 0x100, 0x2f);
                    r[2].ud[0] = 0x2f;
                    if (call.callGuest(8, kPacket, 0x2302f4)) // GetVif1Packet
                        return;
                tabPacket:
                    if (behind(r[23].uw[0], 0x140, 0x150, 0x230320))
                        return;
                }
            tabDrawn:
                r[22].ud[0] = sx(r[22].uw[0] + 1);
                r[17].ud[0] = sx(r[17].uw[0] + 1);
            tabsTest:
                r[2].ud[0] = sd(r[22].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x2302a4))
                    return;
            }
            r[16].ud[0] = sx(r[19].uw[0] - 0x30);
            r[2].ud[0] = sx(r[21].uw[0] * 0x30);
            r[3].ud[0] = 0x100;
            rect(0x170, 0x100, r[2].uw[0], 0x100, 0x30);
            rect(0x160, r[20].uw[0], r[16].uw[0] + 2, 0x100, 0x2f);
            r[2].ud[0] = 0x2f;
            if (sprite(r[23].uw[0], 0x160, 0x170, 0x23038c))
                return;
        front:
            r[3].ud[0] = sx(r[20].uw[0] + 0x12);
            r[2].ud[0] = sx(r[21].uw[0] * 0x44);
            r[20].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[16].ud[0] = sx(r[19].uw[0] - 0x4c);
            for (const auto [from, to] : {std::pair<uint32_t, uint32_t>{0x295570, 0xe0}, {0x295590, 0x100},
                                          {0x2955b0, 0x120}})
            {
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(from);
                r[5].ud[0] = sx(call.sp() + to);
                lq(call.ram, r[2].uw[0], &r[4]);
                call.ctx->fu[3] = word(call, r[2].uw[0] + 0x10);
                r[2].ud[0] = *Ptr<uint8_t>{call.ram, r[2].uw[0] + 0x14};
                sq(call.ram, r[5].uw[0], &r[4]);
                word(call, r[5].uw[0] + 0x10) = call.ctx->fu[3];
                *Ptr<uint8_t>{call.ram, r[5].uw[0] + 0x14} = static_cast<uint8_t>(r[2].uw[0]);
            }
            if (call.callGuest(8, 0x22ba00, 0x230418)) // GetMenuLangFlag
                return;
        lang:
            r[3].ud[0] = sx(r[21].uw[0] + ((r[2].uw[0] * 3) + call.sp()));
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0xe0)));
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x100)));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x120)));
            r[20].ud[0] = sx((r[20].uw[0] + r[3].uw[0]) + r[30].uw[0]);
            if (r[30].ud[0] != 0)
                goto out;
            rect(0x190, r[4].uw[0], 0xc0, r[5].uw[0], 0x1c);
            rect(0x180, r[20].uw[0], r[16].uw[0] + 1, r[5].uw[0], 0x1b);
            r[2].ud[0] = 0x1b;
            if (sprite(r[23].uw[0], 0x180, 0x190, 0x23048c))
                return;
            goto out;
        }
        r[3].ud[0] = sx(w.atoraVilTag);
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0]}));
        if (call.callGuest(8, 0x22d0e0, 0x2304ac)) // MenuTextureReload
            return;
    reloaded:
        local(0xb0) = 0;
        r[17].ud[0] = 2;
        if (call.callGuest(8, 0x22bc40, 0x2304bc)) // GetAtoraMaxVillage
            return;
    villages:
        r[30] = r[2];
        r[23].ud[0] = 1;
        local(0xc0) = 0;
        r[16].ud[0] = sx(r[19].uw[0] - 0x30);
        goto villagesTest;
    village:
        r[17].ud[0] = sx(r[17].uw[0] + r[23].uw[0]);
        r[1].ud[0] = sd(r[30].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[17] = r[30];
        if (r[17].ud[0] == r[21].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[23].ud[0] == r[2].ud[0] && r[17].ud[0] == r[30].ud[0])
            {
                local(0xb0) = 1;
            }
            else
            {
                r[3].ud[0] = sx(0xffffffff);
                if (r[23].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 1;
                    local(0xb0) = 1;
                }
                else
                {
                    r[2].ud[0] = 1;
                    if (r[23].ud[0] == r[2].ud[0])
                    {
                        r[23] = r[3];
                        r[17] = r[30];
                    }
                }
            }
        }
        r[22].ud[0] = sx(r[17].uw[0] - 3);
        local(0xd0) = r[20].uw[0] + (r[22].uw[0] * 26);
        r[2].ud[0] = sx(local(0xb0));
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0x100;
            rect(0x1b0, 0, 0x90, 0x100, 0x14);
            rect(0x1a0, r[20].uw[0], r[19].uw[0] - 0x12, 0x100, 0x13);
            r[2].ud[0] = 0x13;
            if (sprite(w.atoraVilTag, 0x1a0, 0x1b0, 0x2305b8))
                return;
        barDrawn:
            r[2].ud[0] = 0x80;
            local(0xa0) = 0x80;
        }
        r[3].ud[0] = r[22].ud[0] & 1;
        if (sd(r[22].ud[0]) < 0 && r[3].ud[0] != 0)
            r[3].ud[0] = sx(r[3].uw[0] - 2);
        r[4].ud[0] = sx(r[3].uw[0] * 0x60);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[22].uw[0]) >> 1) * 0x30);
        r[3].ud[0] = 0x60;
        rect(0x1d0, r[4].uw[0], r[2].uw[0], 0x60, 0x30);
        rect(0x1c0, local(0xd0), r[16].uw[0] + 2, 0x60, 0x2f);
        r[2].ud[0] = 0x2f;
        if (call.callGuest(8, kPacket, 0x230630))
            return;
    villagePacket:
        if (behind(w.atoraVilTag, 0x1c0, 0x1d0, 0x23065c))
            return;
    villageDrawn:
        r[2].ud[0] = sx(local(0xb0));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(local(0xc0) + 1);
            local(0xc0) = r[2].uw[0];
            r[2].ud[0] = sx(local(0xc0));
            r[1].ud[0] = sd(r[2].ud[0]) < 7 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            villagesTest:
                if (r[23].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x2304d4))
                        return;
                    goto village;
                }
            }
        }
        r[16].ud[0] = sx(r[19].uw[0] - 0x5a);
        r[2].ud[0] = sx((r[21].uw[0] - 3) * 40);
        r[3].ud[0] = 0x100;
        rect(0x1f0, 0, r[2].uw[0], 0x100, 0x28);
        rect(0x1e0, r[20].uw[0], r[16].uw[0] + 1, 0x100, 0x27);
        r[2].ud[0] = 0x27;
        if (sprite(w.atoraVilName, 0x1e0, 0x1f0, 0x2306e8))
            return;
    out:
        call.close(0x200, saves);
    }
    DC_RESUMES(0x230210, 0x2302a4, 0x2302f4, 0x230320, 0x23038c, 0x230418, 0x23048c, 0x2304ac, 0x2304bc, 0x2304d4,
               0x2305b8, 0x230630, 0x23065c, 0x2306e8);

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
                uint32_t weaponId = int16_t(Pointer<WeaponHave>(n3 + (((n4 << 5) - n4) << 3))->weaponId);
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
    DC_ROUTINE(0x22e740, "InitPersonalBoardMode__FP11CUserStatusP14PERSONAL_BOARDii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e788: goto L22e788;
        case 0x22e7e0: goto L22e7e0;
        case 0x22e88c: goto L22e88c;
        case 0x22e89c: goto L22e89c;
        case 0x22e8c0: goto L22e8c0;
        case 0x22e930: goto L22e930;
        case 0x22e990: goto L22e990;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[6];
        r[16] = r[7];
        w.pbWeapons = r[4].uw[0];
        w.pbBoard = r[5].uw[0];
        r[2].ud[0] = sx(world().perBrdTexture);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29f1c8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x22e788)) // CTextureManager::GetTexture
                return;
        L22e788:
            world().perBrdTexture = r[2].uw[0];
        }
        DC_FIELD(PersonalBoard, page, call.ram, w.pbBoard) = r[17].uw[0];
        DC_FIELD(PersonalBoard, tab, call.ram, w.pbBoard) = r[16].uw[0];
        DC_FIELD(PersonalBoard, cursor, call.ram, w.pbBoard) = 0;
        DC_FIELD(PersonalBoard, topRow, call.ram, w.pbBoard) = 0;
        DC_FIELD(PersonalBoard, itemPack, call.ram, w.pbBoard) = w.pbWeapons + 0x4360;
        r[3].ud[0] = sx((w.pbWeapons + 0x504) + 0x7ff8);
        DC_FIELD(PersonalBoard, entries, call.ram, w.pbBoard) = r[3].uw[0];
        r[2].ud[0] = sx(w.pbBoard);
        r[4].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x22f760, 0x22e7e0)) // PersonalRetMax
            return;
    L22e7e0:
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x22e7f0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[4].ud[0] = call.ctx->lo;
        if (sd(r[4].ud[0]) <= 0)
        {
            r[4].ud[0] = 1;
        }
        r[5].ud[0] = sx(w.pbBoard);
        r[3].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(0x7fu - (((r[3].uw[0] << 2) + r[3].uw[0]) << 3));
        DC_FIELD(PersonalBoard, scrollY, call.ram, r[5].uw[0]) = bozo::ps2f::fromInt(r[2].uw[0]);
        r[3].ud[0] = sx(w.pbBoard);
        f[1] = bozo::fmul(call.ctx, 0x42e40000u, bozo::ps2f::fromInt(DC_FIELD(PersonalBoard, topRow, call.ram, r[3].uw[0])));
        f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[4].uw[0]));
        f[0] = bozo::fadd(call.ctx, 0x430c0000u, f[1]);
        DC_FIELD(PersonalBoard, barY, call.ram, r[3].uw[0]) = f[0];
        r[3].ud[0] = 1;
        DC_FIELD(PersonalBoard, keyMode, call.ram, w.pbBoard) = r[3].uw[0];
        r[2].ud[0] = sx(w.pbBoard);
        r[4].ud[0] = sx(r[2].uw[0] + 0x30);
        if (call.callGuest(8, 0x22e440, 0x22e88c)) // InitHaveData
            return;
    L22e88c:
        r[2].ud[0] = sx(w.pbBoard);
        r[4].ud[0] = sx(r[2].uw[0] + 0x44);
        if (call.callGuest(8, 0x22e470, 0x22e89c)) // InitHaveWep
            return;
    L22e89c:
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, w.pbBoard) = r[3].uw[0];
        DC_FIELD(PersonalBoard, half1C, call.ram, w.pbBoard) = static_cast<uint16_t>(0);
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, word20, call.ram, r[2].uw[0]) = 0;
        if (call.callGuest(8, 0x22e710, 0x22e8c0)) // DeleteMenuTrushMark
            return;
    L22e8c0:
        r[5].ud[0] = static_cast<uint64_t>(sd(sx(0xffffffff) << 48) >> 48);
        r[7].ud[0] = sx(w.pbWeapons);
        r[3].ud[0] = sx(DC_MEMBER(CDngStatusData, stockFull, call.ram, r[7].uw[0] + 0x431c));
        if (r[3].ud[0] != 0)
        {
            r[6].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(DC_FIELD(PersonalBoard, itemPack, call.ram, r[6].uw[0]));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[4].uw[0])));
            r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, ((r[3].uw[0] << 1) + r[4].uw[0]) + 0xe)))) < 132 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[5] = {};
            }
            r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(half(call, DC_FIELD(PersonalBoard, entries, call.ram, r[6].uw[0]) + 0x520)))) < 81 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 2;
                r[5].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 48) >> 48);
            }
            r[6] = {};
            goto L22e964;
        L22e930:
            r[3].ud[0] = 0xaa8;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
            r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CharaWeapons, weapons[10].weaponId, call.ram, (r[7].uw[0] + r[3].uw[0]) + 0x4ebc)))) < 257 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[5].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 48) >> 48);
            }
            else
            {
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L22e964:
                r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x22e930))
                        return;
                    goto L22e930;
                }
            }
            r[3].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0] << 48) >> 48);
            if (r[3].ud[0] != 0)
            {
                goto L22e990;
            }
            if (call.callGuest(8, 0x22e660, 0x22e990)) // SetMenuTrushMark
                return;
        }
    L22e990:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x22e740, 0x22e788, 0x22e7e0, 0x22e88c, 0x22e89c, 0x22e8c0, 0x22e930, 0x22e990);

    // void DrawMenuVibeItem(int, int, int, int, int): an item's vibration mark drawn.
    DC_FUNCTION(0x22e180, "DrawMenuVibeItem__Fiiiii", void, DrawMenuVibeItem, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        World &w = world();
        int n = a0 + a2;
        int n2 = a1 + a3;
        int haveItemId = int16_t(Pointer<PersonalBoard>(w.pbBoard)->haveItemId);
        Pointer<IntRect>(frame + 0x70)->x = 128;
        Member(IntRect, y, frame + 0x74) = 40;
        Member(IntRect, w, frame + 0x78) = 32;
        Member(IntRect, h, frame + 0x7c) = 32;
        int retCTex = RetCTex(haveItemId, frame + 0x98, frame + 0x9c);
        if (!retCTex)
            return;
        DrawObjectVibe(a0 + 4, a1 + 2, CTextureManager_GetTexture2(0x1c75870, 0x29f1c0, -1), frame + 0x70, 0, 80);
        int n3 = *Pointer<uint32_t>(frame + 0x9c);
        Pointer<IntRect>(frame + 0x80)->x = *Pointer<uint32_t>(frame + 0x98);
        Member(IntRect, y, frame + 0x84) = n3;
        Member(IntRect, w, frame + 0x88) = 32;
        Member(IntRect, h, frame + 0x8c) = 32;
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
    DC_ROUTINE(0x22eae0, "PersonalBoardLimmitCheck__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22eb00: goto L22eb00;
        case 0x22eb4c: goto L22eb4c;
        case 0x22ec44: goto L22ec44;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.pbBoard);
        r[4].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]));
        r[16].ud[0] = sx(r[2].uw[0] + 0xc);
        if (call.callGuest(8, 0x22f760, 0x22eb00)) // PersonalRetMax
            return;
    L22eb00:
        r[6].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, w.pbBoard));
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x22eb18; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[7].ud[0] = sx(r[3].uw[0] - 0x4);
        if (sd(r[7].ud[0]) < 0)
        {
            r[7] = {};
        }
        r[5].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            goto L22eb58;
            for (;;)
            {
            L22eb4c:
                r[4].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[16].uw[0]) - 0x5);
                DC_MEMBER(PersonalBoard, cursor, call.ram, r[16].uw[0]) = r[4].uw[0];
            L22eb58:
                r[5].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[16].uw[0]));
                r[1].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                    break;
                if (call.checkpoint(32, 0x22eb4c))
                    return;
            }
            r[4].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x22eb78; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[5].ud[0] = sx(r[4].uw[0] - 0x3);
            DC_FIELD(PersonalBoard, topRow, call.ram, w.pbBoard) = r[5].uw[0];
            r[4].ud[0] = sx(w.pbBoard);
            r[5].ud[0] = sx(r[4].uw[0] + 0x18);
            r[4].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[4].uw[0]));
            if (sd(r[4].ud[0]) < 0)
            {
                DC_MEMBER(PersonalBoard, topRow, call.ram, r[5].uw[0]) = 0;
            }
            r[6].ud[0] = sx(w.pbBoard);
            r[5].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[6].uw[0]));
            r[5].ud[0] = sx(((r[5].uw[0] << 2) + r[5].uw[0]) << 3);
            r[4].ud[0] = sx(0x7fu - r[5].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
            DC_FIELD(PersonalBoard, scrollY, call.ram, r[6].uw[0]) = f[0];
            if (sd(r[3].ud[0]) <= 0)
            {
                r[3].ud[0] = 4;
            }
            r[5].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = 0x42e40000;
            f[1] = bozo::fmul(call.ctx, r[4].uw[0], bozo::ps2f::fromInt(DC_FIELD(PersonalBoard, topRow, call.ram, r[5].uw[0])));
            f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
            r[3].ud[0] = 0x430c0000;
            f[0] = bozo::fadd(call.ctx, r[3].uw[0], f[1]);
            DC_FIELD(PersonalBoard, barY, call.ram, r[5].uw[0]) = f[0];
        }
        else
        {
            r[1].ud[0] = sd(r[7].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (sd(r[7].ud[0]) < 0)
                {
                    r[7] = {};
                    goto L22ec50;
                L22ec44:
                    r[3].ud[0] = sx(word(call, r[4].uw[0]) - 0x1);
                    word(call, r[4].uw[0]) = r[3].uw[0];
                }
            L22ec50:
                r[3].ud[0] = sx(w.pbBoard);
                r[4].ud[0] = sx(r[3].uw[0] + 0x18);
                r[3].ud[0] = sd(r[7].ud[0]) < sd(sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[3].uw[0]))) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x22ec44))
                        return;
                    goto L22ec44;
                }
            }
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x22eae0, 0x22eb00, 0x22eb4c, 0x22ec44);

    // int PersonalBoardKeySub(): the board's keys: the cursor and the entry chosen.
    DC_ROUTINE(0x22ec80, "PersonalBoardKeySub__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x22ecb4: goto L22ecb4;
        case 0x22eccc: goto L22eccc;
        case 0x22ed68: goto L22ed68;
        case 0x22ee0c: goto L22ee0c;
        case 0x22eea8: goto L22eea8;
        case 0x22ef38: goto L22ef38;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        r[2].ud[0] = sx(w.pbBoard);
        r[17].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, r[2].uw[0]));
        r[4].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]));
        r[18].ud[0] = sx(r[2].uw[0] + 0xc);
        if (call.callGuest(8, 0x22f760, 0x22ecb4)) // PersonalRetMax
            return;
    L22ecb4:
        r[19] = r[2];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x22eccc)) // CGamePad::Down
            return;
    L22eccc:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, w.pbBoard));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L22ed54;
                }
                r[2].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x5);
                    DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]) = r[2].uw[0];
                }
                r[3].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]));
                r[2].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x22ed28; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[2].ud[0] = sx(w.pbBoard);
                r[4].ud[0] = sx(r[2].uw[0] + 0x18);
                r[2].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[2].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(PersonalBoard, topRow, call.ram, r[4].uw[0]) - 0x1);
                    DC_MEMBER(PersonalBoard, topRow, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
            }
        }
    L22ed54:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x22ed68)) // CGamePad::Down
            return;
    L22ed68:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, w.pbBoard));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L22edf8;
                }
                r[3].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]));
                r[2].ud[0] = sx(r[19].uw[0] - 0x5);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + 0x5);
                    DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]) = r[2].uw[0];
                }
                r[3].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]));
                r[2].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x22edc8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[2].ud[0] = sx(w.pbBoard);
                r[4].ud[0] = sx(r[2].uw[0] + 0x18);
                r[2].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[2].uw[0]) + 0x3);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(PersonalBoard, topRow, call.ram, r[4].uw[0]) + 0x1);
                    DC_MEMBER(PersonalBoard, topRow, call.ram, r[4].uw[0]) = r[2].uw[0];
                }
            }
        }
    L22edf8:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x22ee0c)) // CGamePad::Down
            return;
    L22ee0c:
        if (r[2].ud[0] != 0)
        {
            r[5].ud[0] = sx(w.pbBoard);
            r[6].ud[0] = sx(r[5].uw[0] + 0x8);
            r[3].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, r[5].uw[0]));
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L22ee94;
                goto L22ee94;
            }
            r[3].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]));
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[1].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]) = r[2].uw[0];
                goto L22ee94;
            }
            r[2].ud[0] = 4;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[5].uw[0]));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    DC_MEMBER(PersonalBoard, keyMode, call.ram, r[6].uw[0]) = r[2].uw[0];
                }
            }
        }
    L22ee94:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x8000;
        if (call.callGuest(8, 0x12b870, 0x22eea8)) // CGamePad::Down
            return;
    L22eea8:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.pbBoard);
            r[5].ud[0] = sx(r[2].uw[0] + 0x8);
            r[3].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, r[2].uw[0]));
            r[4].ud[0] = 1;
            if (r[3].ud[0] != r[4].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L22ef1c;
                }
                DC_MEMBER(PersonalBoard, keyMode, call.ram, r[5].uw[0]) = r[4].uw[0];
                goto L22ef1c;
            }
            r[3].ud[0] = sx(DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]));
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            if (r[2].ud[0] == 0)
            {
                r[16] = r[4];
                goto L22ef1c;
            }
            r[2].ud[0] = sx(r[3].uw[0] - 0x1);
            DC_MEMBER(PersonalBoard, cursor, call.ram, r[18].uw[0]) = r[2].uw[0];
        }
    L22ef1c:
        r[2].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, w.pbBoard));
        if (r[17].ud[0] != r[2].ud[0])
        {
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x22ef38)) // ComMenuSePlay
                return;
        }
    L22ef38:
        r[2] = r[16];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x22ec80, 0x22ecb4, 0x22eccc, 0x22ed68, 0x22ee0c, 0x22eea8, 0x22ef38);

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
    DC_ROUTINE(0x22f0a0, "PersonalBoardWeaponPush__FP9IHAVEITEMi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x22f0e0: goto L22f0e0;
        case 0x22f1a0: goto L22f1a0;
        case 0x22f1c4: goto L22f1c4;
        case 0x22f1d0: goto L22f1d0;
        case 0x22f1f4: goto L22f1f4;
        case 0x22f220: goto L22f220;
        case 0x22f23c: goto L22f23c;
        case 0x22f280: goto L22f280;
        case 0x22f2b4: goto L22f2b4;
        case 0x22f388: goto L22f388;
        case 0x22f394: goto L22f394;
        default: break;
        }
        call.open(0x90, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[16] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x231e20, 0x22f0e0)) // WhatIsKindofItem
            return;
    L22f0e0:
        r[17] = r[2];
        r[2].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x22f0f4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[18].ud[0] = call.ctx->lo;
        r[2].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
        r[19].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx(w.pbWeapons);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[3].ud[0] = sx((r[3].uw[0] + r[2].uw[0]) + 0x450c);
        r[20].ud[0] = sx(r[3].uw[0] + (((r[19].uw[0] << 5) - r[19].uw[0]) << 3)); // the character's weapon i (WeaponHave)
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
        if (r[17].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L22f3c0;
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0])));
            r[2].ud[0] = 0xb1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[1] = DC_FIELD(WeaponHave, whp, call.ram, r[20].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[20].uw[0])));
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L22f1d4;
                }
                DC_FIELD(WeaponHave, whp, call.ram, r[20].uw[0]) = f[0];
                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                r[4] = r[18];
                if (call.callGuest(8, 0x1f3da0, 0x22f1a0)) // GetDefaultWeaponNo
                    return;
            L22f1a0:
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                    r[5] = r[20];
                    if (call.callGuest(8, 0x232490, 0x22f1c4)) // WepDataListToHaveCopy
                        return;
                }
            L22f1c4:
                r[4] = r[22];
                if (call.callGuest(8, 0x22e440, 0x22f1d0)) // InitHaveData
                    return;
            L22f1d0:
                r[16].ud[0] = 2;
            }
        L22f1d4:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0])));
            r[2].ud[0] = 0xb2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[20].uw[0])));
                r[4] = r[20];
                if (call.callGuest(8, 0x232080, 0x22f1f4)) // GetWeaponMaxExp
                    return;
            L22f1f4:
                r[1].ud[0] = sd(r[23].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[20].uw[0])));
                    r[1].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                        r[4] = r[18];
                        if (call.callGuest(8, 0x1f3da0, 0x22f220)) // GetDefaultWeaponNo
                            return;
                    L22f220:
                        if (r[23].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x10c;
                            if (r[23].ud[0] != r[2].ud[0])
                                goto L22f250;
                            if (call.callGuest(8, 0x20bf80, 0x22f23c)) // GetMenuHebikiriFlag
                                return;
                        L22f23c:
                            if (r[2].ud[0] != 0)
                            {
                                r[16].ud[0] = 2;
                                goto L22f254;
                            L22f250:
                                r[16].ud[0] = 2;
                            }
                        }
                    }
                }
            }
        }
    L22f254:
        r[2].ud[0] = 1;
        if (r[17].ud[0] != r[2].ud[0])
        {
            if (sd(r[17].ud[0]) >= 0)
                goto L22f3bc;
        }
        r[2].ud[0] = 1;
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0])));
            if (call.callGuest(8, 0x231e90, 0x22f280)) // WhoIsWeaponEquip
                return;
        L22f280:
            r[16] = r[2];
            if (r[16].ud[0] != r[18].ud[0])
            {
                r[16] = {};
                goto L22f3bc;
            }
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0])));
            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
            r[2].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(r[2].uw[0] + 0x44);
            r[5] = r[20];
            if (call.callGuest(8, 0x22e540, 0x22f2b4)) // MenuDataSwap
                return;
        L22f2b4:
            DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
            DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[17].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] + w.pbWeapons);
            r[3].ud[0] = sx(r[2].uw[0] + 0x4340);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340)));
            if (r[19].ud[0] == r[2].ud[0])
            {
                DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, w.pbBoard) = r[19].uw[0];
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = sx(r[16].uw[0] + w.pbWeapons);
                DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[3].uw[0]);
            }
            else
            {
                r[2].ud[0] = sx(DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, w.pbBoard));
                if (sd(r[2].ud[0]) >= 0)
                {
                    DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
                    r[3].ud[0] = sx(0xffffffff);
                    r[2].ud[0] = sx(w.pbBoard);
                    DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[2].uw[0]) = r[3].uw[0];
                }
            }
            r[16].ud[0] = 1;
            DC_FIELD(HaveItem, kind, call.ram, r[22].uw[0]) = r[16].uw[0];
            DC_FIELD(HaveItem, fromSlot, call.ram, r[22].uw[0]) = r[21].uw[0];
        }
        else
        {
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, w.pbBoard) = r[3].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[18].uw[0] + w.pbWeapons) + 0x4340)));
            if (r[19].ud[0] == r[2].ud[0])
            {
                DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, w.pbBoard) = r[19].uw[0];
                r[2].ud[0] = sx(r[18].uw[0] + w.pbWeapons);
                DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[3].uw[0]);
            }
            DC_FIELD(HaveItem, kind, call.ram, r[22].uw[0]) = 1;
            DC_FIELD(HaveItem, fromSlot, call.ram, r[22].uw[0]) = r[21].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
            DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(r[2].uw[0] + 0x44);
            r[5] = r[20];
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x1033b0, 0x22f388)) // memcpy
                return;
        L22f388:
            r[4] = r[20];
            if (call.callGuest(8, 0x22e470, 0x22f394)) // InitHaveWep
                return;
        L22f394:
            DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0]) = static_cast<uint16_t>(0);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L22f3b8;
            r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0])))) < 257 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L22f3b8:
                r[16].ud[0] = 1;
            }
        }
    L22f3bc:
        r[2] = r[16];
    L22f3c0:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x22f0a0, 0x22f0e0, 0x22f1a0, 0x22f1c4, 0x22f1d0, 0x22f1f4, 0x22f220, 0x22f23c, 0x22f280, 0x22f2b4,
               0x22f388, 0x22f394);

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
    DC_FUNCTION(0x22f4d0, "PersonalBoardItemGetorSwap__Fi", void, PersonalBoardItemGetorSwap, (int a0))
    {
        World &w = world();
        Pointer<PersonalBoard> pbBoard(w.pbBoard);
        int n = pbBoard.address + 48;
        int tab = pbBoard->tab;
        if (tab == 2)
        {
            PersonalBoardAttachPush(n, a0);
            return;
        }
        if (tab == 1)
        {
            PersonalBoardWeaponPush(n, a0);
            return;
        }
        if (tab)
            return;
        PersonalBoardItemPush(n, a0);
    }

    // void PersonalBoardItemCancel(): the entry being placed given back.
    DC_ROUTINE(0x22f550, "PersonalBoardItemCancel__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22f5c8: goto L22f5c8;
        case 0x22f5d8: goto L22f5d8;
        case 0x22f654: goto L22f654;
        case 0x22f6f0: goto L22f6f0;
        case 0x22f714: goto L22f714;
        case 0x22f724: goto L22f724;
        default: break;
        }
        call.open(0x70, saves);
        r[3].ud[0] = sx(w.pbBoard);
        r[16].ud[0] = sx(r[3].uw[0] + 0x30);
        r[6].ud[0] = sx(DC_FIELD(PersonalBoard, haveFromSlot, call.ram, r[3].uw[0]));
        r[5].ud[0] = sx(DC_FIELD(PersonalBoard, haveKind, call.ram, r[3].uw[0]));
        r[4].ud[0] = 2;
        if (r[5].ud[0] == r[4].ud[0])
            goto L22f6c4;
        r[4].ud[0] = 1;
        if (r[5].ud[0] != r[4].ud[0])
        {
            if (r[5].ud[0] != 0)
            {
                goto L22f6f8;
            }
            r[2].ud[0] = sx(DC_FIELD(PersonalBoard, itemPack, call.ram, r[3].uw[0]) + (r[6].uw[0] << 1));
            r[4].ud[0] = sx(r[2].uw[0] + 0xe);
            r[17].ud[0] = sx(r[2].uw[0] + 0xdc);
            r[5].ud[0] = sx(r[16].uw[0] + 0x10);
            if (call.callGuest(8, 0x22e4e0, 0x22f5c8)) // MenuDataSwap
                return;
        L22f5c8:
            r[4] = r[17];
            r[5].ud[0] = sx(r[16].uw[0] + 0x12);
            if (call.callGuest(8, 0x22e4e0, 0x22f5d8)) // MenuDataSwap
                return;
        L22f5d8:
        }
        else
        {
            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(PersonalBoard, haveItemId, call.ram, r[16].uw[0] + 0x10)));
            r[4].ud[0] = sd(r[19].ud[0]) < 257 ? 1 : 0;
            if (r[4].ud[0] == 0)
            {
                r[2].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x22f600; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[17].ud[0] = call.ctx->lo;
                r[2].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
                r[18].ud[0] = call.ctx->hi;
                r[4].ud[0] = sx(w.pbWeapons);
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                r[2].ud[0] = sx(((r[18].uw[0] << 5) - r[18].uw[0]) << 3);
                r[20].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                r[4].ud[0] = sx(r[3].uw[0] + 0x44);
                r[5] = r[20];
                if (call.callGuest(8, 0x22e540, 0x22f654)) // MenuDataSwap
                    return;
            L22f654:
                DC_MEMBER(PersonalBoard, haveItemId, call.ram, r[16].uw[0] + 0x10) = static_cast<uint16_t>(r[21].uw[0]);
                DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                r[3].ud[0] = sx(w.pbBoard);
                r[4].ud[0] = sx(r[3].uw[0] + 0x15c);
                r[3].ud[0] = sx(DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[3].uw[0]));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(static_cast<uint8_t>(DC_MEMBER(PersonalBoard, heldEquipSlot, call.ram, r[4].uw[0]))));
                    DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[17].uw[0] + w.pbWeapons) + 0x4340) = static_cast<uint8_t>(r[4].uw[0]);
                    r[4].ud[0] = sx(0xffffffff);
                    r[3].ud[0] = sx(w.pbBoard);
                    DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[3].uw[0]) = r[4].uw[0];
                    goto L22f6f8;
                }
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[17].uw[0] + w.pbWeapons) + 0x4340)));
                if (r[18].ud[0] == r[3].ud[0])
                {
                    DC_MEMBER(PersonalBoard, heldEquipSlot, call.ram, r[4].uw[0]) = r[18].uw[0];
                    r[4].ud[0] = sx(0xffffffff);
                    r[3].ud[0] = sx(r[17].uw[0] + w.pbWeapons);
                    DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[3].uw[0] + 0x4340) = static_cast<uint8_t>(r[4].uw[0]);
                    goto L22f6f8;
                L22f6c4:
                    r[2].ud[0] = sx(r[6].uw[0] << 5);
                    r[17].ud[0] = sx(((w.pbWeapons + 0x504) + 0x7ff8) + r[2].uw[0]);
                    r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(PersonalBoard, haveItemId, call.ram, r[16].uw[0] + 0x10)));
                    r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0])));
                    r[4] = r[17];
                    r[5].ud[0] = sx(r[3].uw[0] + 0x13c);
                    if (call.callGuest(8, 0x22e5d0, 0x22f6f0)) // MenuDataSwap
                        return;
                L22f6f0:
                    DC_MEMBER(PersonalBoard, haveItemId, call.ram, r[16].uw[0] + 0x10) = static_cast<uint16_t>(r[19].uw[0]);
                    DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                }
            }
        }
    L22f6f8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(PersonalBoard, haveItemId, call.ram, r[16].uw[0] + 0x10)));
        r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x22e440, 0x22f714)) // InitHaveData
                return;
        L22f714:
            r[2].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(r[2].uw[0] + 0x44);
            if (call.callGuest(8, 0x22e470, 0x22f724)) // InitHaveWep
                return;
        L22f724:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(w.pbBoard);
            DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[3].uw[0]) = r[4].uw[0];
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x22f550, 0x22f5c8, 0x22f5d8, 0x22f654, 0x22f6f0, 0x22f714, 0x22f724);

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
        pbBoard->scrollY = (scrollY + (Float(a1 + 6 - (((topRow << 2) + topRow) << 3)) - scrollY) / 4.0f).bits;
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
        Pointer<IntRect>(frame + 0xa0)->x = 256;
        Member(IntRect, y, frame + 0xa4) = 144;
        Member(IntRect, w, frame + 0xa8) = 48;
        Member(IntRect, h, frame + 0xac) = 48;
        Pointer<IntRect>(frame + 0x90)->x = a1 + 210;
        Member(IntRect, y, frame + 0x94) = a2 - 39;
        Member(IntRect, w, frame + 0x98) = 48;
        Member(IntRect, h, frame + 0x9c) = 47;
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
        Pointer<IntRect>(frame + 0x30)->x = 400;
        Member(IntRect, y, frame + 0x34) = 144;
        Member(IntRect, w, frame + 0x38) = 48;
        Member(IntRect, h, frame + 0x3c) = 48;
        Pointer<IntRect>(frame + 0x40)->x = a0;
        Member(IntRect, y, frame + 0x44) = a1 + 1;
        Member(IntRect, w, frame + 0x48) = 48;
        Member(IntRect, h, frame + 0x4c) = 47;
        if (int16_t(pbBoard->half1C) != 1)
        {
            if (pbBoard->keyMode == 2)
                Pointer<IntRect>(frame + 0x30)->x = 304;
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
    DC_ROUTINE(0x2314e0, "SearchBoardNowPosItemExist__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[2].ud[0] = sx(0xffffffff);
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L231594;
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (r[4].ud[0] != 0)
            {
                goto L2315b8;
            }
            r[3].ud[0] = sx(w.pbWeapons + 0x4360);
            if (r[3].ud[0] == 0)
                goto L2315b8;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, ((r[5].uw[0] << 1) + r[3].uw[0]) + 0xe)));
        }
        else
        {
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x231540; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
            r[6].ud[0] = call.ctx->hi;
            r[5].ud[0] = sx(w.pbWeapons);
            r[3].ud[0] = 0xaa8;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[4].ud[0] = sx((r[5].uw[0] + r[3].uw[0]) + 0x450c);
            r[3].ud[0] = sx(r[4].uw[0] + (((r[6].uw[0] << 5) - r[6].uw[0]) << 3));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[3].uw[0])));
                goto L2315b8;
            L231594:
                r[3].ud[0] = sx((w.pbWeapons + 0x504) + 0x7ff8);
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[3].uw[0] + (r[5].uw[0] << 5))));
                }
            }
        }
    L2315b8:
        return;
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
                n = i4 + (((whoIsWeaponEquip << 2) + whoIsWeaponEquip) << 1);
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
        Pointer<IntRect>(frame + 0x80)->x = 352;
        Member(IntRect, y, frame + 0x84) = 192;
        Member(IntRect, w, frame + 0x88) = 26;
        Member(IntRect, h, frame + 0x8c) = 28;
        Pointer<IntRect>(frame + 0x70)->x = a0;
        Member(IntRect, y, frame + 0x74) = n;
        Member(IntRect, w, frame + 0x78) = 26;
        Member(IntRect, h, frame + 0x7c) = 27;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x70, frame + 0x80, a3);
        Pointer<IntRect>(frame + 0xa0)->x = 378;
        Member(IntRect, y, frame + 0xa4) = 192;
        Member(IntRect, w, frame + 0xa8) = 32;
        Member(IntRect, h, frame + 0xac) = 28;
        Pointer<IntRect>(frame + 0x90)->x = a0 + 26;
        Member(IntRect, y, frame + 0x94) = n;
        Member(IntRect, w, frame + 0x98) = 42;
        Member(IntRect, h, frame + 0x9c) = 27;
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x90, frame + 0xa0, a3);
        Pointer<IntRect>(frame + 0xc0)->x = 410;
        Member(IntRect, y, frame + 0xc4) = 192;
        Member(IntRect, w, frame + 0xc8) = 26;
        Member(IntRect, h, frame + 0xcc) = 28;
        Pointer<IntRect>(frame + 0xb0)->x = a0 + 68;
        Member(IntRect, y, frame + 0xb4) = n;
        Member(IntRect, w, frame + 0xb8) = 26;
        Member(IntRect, h, frame + 0xbc) = 27;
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
        return at_103568(a0, -1, 20);
    }

    // InitHaveWep(WEAPON_HAVE *): it calls memset.
    DC_FUNCTION(0x22e470, "InitHaveWep__FP11WEAPON_HAVE", int, InitHaveWep, (Pointer<WeaponHave> a0))
    {
        int at_1035682 = at_103568(a0.address, 0, 248);
        a0->weaponId = 65535;
        return at_1035682;
    }

    // InitHaveAttach(ATTACH_LIST *): it calls memset.
    DC_FUNCTION(0x22e4b0, "InitHaveAttach__FP11ATTACH_LIST", int, InitHaveAttach, (int a0))
    {
        return at_103568(a0, 0, 32);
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
        at_1033b0(frame + 0x30, a0, 248);
        at_1033b0(a0, a1, 248);
        at_1033b0(a1, frame + 0x30, 248);
    }

    // MenuDataSwap(ATTACH_LIST *, ATTACH_LIST *): it calls memcpy.
    DC_FUNCTION(0x22e5d0, "MenuDataSwap__FP11ATTACH_LISTP11ATTACH_LIST", void, MenuDataSwap5, (int a0, int a1))
    {
        Frame<0x50> frame;
        if (!a0)
            return;
        if (!a1)
            return;
        at_1033b0(frame + 0x30, a0, 32);
        at_1033b0(a0, a1, 32);
        at_1033b0(a1, frame + 0x30, 32);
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
        return at_103568(0x1da9010, 0, 100);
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
        Member(IntRect, w, frame + 0x68) = 20;
        Member(IntRect, h, frame + 0x6c) = 192;
        Pointer<IntRect>(frame + 0x50)->x = a0;
        Member(IntRect, y, frame + 0x54) = a1 + 1;
        Member(IntRect, w, frame + 0x58) = 20;
        Member(IntRect, h, frame + 0x5c) = 191;
        DrawMenu2DSprite(a2, frame + 0x50, frame + 0x60, a3);
        Pointer<IntRect>(frame + 0x80)->x = 20;
        Member(IntRect, y, frame + 0x84) = 0;
        Member(IntRect, w, frame + 0x88) = 200;
        Member(IntRect, h, frame + 0x8c) = 20;
        Pointer<IntRect>(frame + 0x70)->x = a0 + 20;
        Member(IntRect, y, frame + 0x74) = a1 + 1;
        Member(IntRect, w, frame + 0x78) = 200;
        Member(IntRect, h, frame + 0x7c) = 19;
        DrawMenu2DSprite(a2, frame + 0x70, frame + 0x80, a3);
        Pointer<IntRect>(frame + 0xa0)->x = 220;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = 36;
        Member(IntRect, h, frame + 0xac) = 192;
        Pointer<IntRect>(frame + 0x90)->x = a0 + 220;
        Member(IntRect, y, frame + 0x94) = a1 + 1;
        Member(IntRect, w, frame + 0x98) = 36;
        Member(IntRect, h, frame + 0x9c) = 191;
        DrawMenu2DSprite(a2, frame + 0x90, frame + 0xa0, a3);
        Pointer<IntRect>(frame + 0xc0)->x = 20;
        Member(IntRect, y, frame + 0xc4) = 160;
        Member(IntRect, w, frame + 0xc8) = 200;
        Member(IntRect, h, frame + 0xcc) = 32;
        Pointer<IntRect>(frame + 0xb0)->x = a0 + 20;
        Member(IntRect, y, frame + 0xb4) = a1 + 161;
        Member(IntRect, w, frame + 0xb8) = 200;
        Member(IntRect, h, frame + 0xbc) = 31;
        DrawMenu2DSprite(a2, frame + 0xb0, frame + 0xc0, a3);
    }

    // PersonalBoardScrlBarDraw(int, int, int, float &, unsigned char, CTexture *, int): it calls fptosi,
    // DrawMenu2DSprite.
    DC_ROUTINE(0x230720, "PersonalBoardScrlBarDraw__FiiiRfUcP8CTexturei", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x2307bc: goto L2307bc;
        case 0x2308a4: goto L2308a4;
        case 0x2308d0: goto L2308d0;
        case 0x2308fc: goto L2308fc;
        case 0x230928: goto L230928;
        case 0x230950: goto L230950;
        case 0x23097c: goto L23097c;
        default: break;
        }
        call.open(0xf0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[30] = r[6];
        r[23] = r[7];
        r[22] = r[8];
        r[21] = r[9];
        r[20] = r[10];
        r[16].ud[0] = sx(r[5].uw[0] + 0xe8);
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x230778; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[17].ud[0] = call.ctx->lo;
        if (sd(r[17].ud[0]) <= 0)
        {
            r[17].ud[0] = 1;
        }
        f[1] = bozo::fdiv(call.ctx, 0x43e40000u, bozo::ps2f::fromInt(r[17].uw[0]));
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x2307bc)) // fptosi
            return;
    L2307bc:
        r[18] = r[2];
        r[3].ud[0] = 0x42e40000;
        f[1] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2307e8;
        }
        r[18].ud[0] = 0x69;
    L2307e8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0xae;
        r[19].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(IntRect, y, call.ram, r[19].uw[0]) = 0x14;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = 8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = 4;
        r[2].ud[0] = 0x42e40000;
        f[1] = r[2].uw[0];
        if (sd(r[22].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[22].uw[0]);
        }
        else
        {
            r[2].ud[0] = r[22].ud[0] & 0x1;
            r[3].ud[0] = sx(r[22].uw[0] >> 1) | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[20] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(r[30].uw[0] + 0x16), bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[17].uw[0])));
        f[2] = word(call, r[23].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[20], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        f[20] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, r[23].uw[0]) = f[20];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[16].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x2308a4)) // fptosi
            return;
    L2308a4:
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = 8;
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x2308d0)) // DrawMenu2DSprite
            return;
    L2308d0:
        DC_MEMBER(IntRect, y, call.ram, r[19].uw[0]) = DC_MEMBER(IntRect, y, call.ram, r[19].uw[0]) + 0x4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[16].uw[0];
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x2308fc)) // fptosi
            return;
    L2308fc:
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 8;
        r[2].ud[0] = sx(r[18].uw[0] + 0x1);
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x230928)) // DrawMenu2DSprite
            return;
    L230928:
        r[2].ud[0] = sx(DC_MEMBER(IntRect, y, call.ram, r[19].uw[0]) + 0x4);
        DC_MEMBER(IntRect, y, call.ram, r[19].uw[0]) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(r[18].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x230950)) // fptosi
            return;
    L230950:
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = 8;
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x23097c)) // DrawMenu2DSprite
            return;
    L23097c:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x230720, 0x2307bc, 0x2308a4, 0x2308d0, 0x2308fc, 0x230928, 0x230950, 0x23097c);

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
