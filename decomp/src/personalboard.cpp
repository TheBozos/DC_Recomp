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
        uint64_t sbyte(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*Ptr<uint8_t>{call.ram, a})));
        }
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
        r[3].ud[0] = sx(world().pbBoard);
        r[4].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[3].uw[0]));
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
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2302a4))
                    return;
                goto tab;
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
            r[3].ud[0] = sx(r[2].uw[0] * 3);
            r[3].ud[0] = sx(r[3].uw[0] + call.sp());
            r[3].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sbyte(call, r[3].uw[0] + 0xe0);
            r[4].ud[0] = sbyte(call, r[3].uw[0] + 0x100);
            r[3].ud[0] = sbyte(call, r[3].uw[0] + 0x120);
            r[20].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
            r[20].ud[0] = sx(r[20].uw[0] + r[30].uw[0]);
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
        r[2].ud[0] = sx(r[22].uw[0] * 26);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        local(0xd0) = r[2].uw[0];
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
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[22].uw[0]) >> 1));
        r[2].ud[0] = sx(r[3].uw[0] * 0x30);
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
        r[3].ud[0] = sx(r[21].uw[0] - 3);
        r[2].ud[0] = sx(r[3].uw[0] * 40);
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
    DC_ROUTINE(0x22fad0, "CommonIconDraw__Fiiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
            {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kReload = 0x22d0e0, kIconParts = 0x22d5a0, kTextures = 0x1c75870;
        uint32_t target = 0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto shalf = [&](uint32_t a) {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        };
        // A row ends at five: s0 back to `x` and s1 down 40.
        const auto rowEnd = [&](uint32_t i) {
            r[3].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, i, 5);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = 4;
            return r[4].ud[0] == 4;
        };
        // The "wepicon" texture (any block) reloaded and kept; s2 it.
        const auto weaponIcons = [&](uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29f1a8); // "wepicon"
            r[6].ud[0] = sx(0xffffffff);
            return call.callGuest(8, 0x1312d0, ret); // CTextureManager::GetTexture
        };
        const auto iconParts = [&](uint32_t x, uint32_t last, uint32_t ret) {
            r[5].ud[0] = x;
            r[6] = r[17];
            r[7] = r[21];
            r[8] = r[20];
            r[9] = r[22];
            r[10].ud[0] = last;
            return call.callGuest(8, kIconParts, ret); // DrawIconParts
        };
        switch (call.from)
        {
        case 0x22fb44: goto board;
        case 0x22fb64: goto boardReady;
        case 0x22fb88: goto boardTexture;
        case 0x22fba0: goto boardReloaded;
        case 0x22fbbc: goto boardIcon;
        case 0x22fc28: goto boardDrawn;
        case 0x22fc70: goto items;
        case 0x22fc90: goto itemsSum;
        case 0x22fcbc: goto item;
        case 0x22fce8: goto itemDrawn;
        case 0x22fd1c: goto itemMarked;
        case 0x22fd64: goto weapons;
        case 0x22fd90: goto weaponTexture;
        case 0x22fda8: goto weaponReloaded;
        case 0x22fdc8: goto weapon;
        case 0x22fe58: goto weaponEquipped;
        case 0x22fe6c: goto weaponIcon;
        case 0x22fe90: goto weaponDrawn;
        case 0x22ff08: goto parts;
        case 0x22ff20: goto part;
        case 0x22ff50: goto partDrawn;
        default: break;
        }
        call.open(0xf0, saves);
        local(0xec) = r[5].uw[0];
        r[19] = r[6];
        r[21] = r[8];
        r[20] = r[9];
        r[22] = r[10];
        r[3].ud[0] = sx(r[19].uw[0] + 4);
        local(0xa0) = r[3].uw[0];
        r[17] = r[7];
        r[1].ud[0] = r[4].ud[0] < 9 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29f200);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        target = r[3].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
            return;
        switch (target)
        {
        case 0x22fc70: goto items;
        case 0x22fd64: goto weapons;
        case 0x22fb44: goto board;
        case 0x22ff08: goto parts;
        default: break;
        }
        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
        return;

    board:
        // 2: the board's entries; its texture block reloaded (its kind 1) or the weapon icons.
        r[2].ud[0] = sx(world().pbBoard);
        r[3].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[2].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(world().menuTexBlock);
            if (call.callGuest(8, kReload, 0x22fb64)) // MenuTextureReload
                return;
        boardReady:
        }
        else
        {
            if (weaponIcons(0x22fb88))
                return;
        boardTexture:
            r[18] = r[2];
            if (r[18].ud[0] != 0)
            {
                r[4].ud[0] = shalf(r[18].uw[0]);
                if (call.callGuest(8, kReload, 0x22fba0))
                    return;
            boardReloaded:
                w.weaponIconTexture = r[18].uw[0];
            }
        }
        r[16].ud[0] = sx(r[19].uw[0] + 2);
        r[3].ud[0] = sx(world().pbBoard);
        r[23].ud[0] = sx(DC_FIELD(PersonalBoard, entries, call.ram, r[3].uw[0]));
        r[18] = {};
        goto boardTest;
    boardIcon:
        r[5].ud[0] = sx(r[18].uw[0] << 5);
        r[3].ud[0] = sx(r[23].uw[0] + r[5].uw[0]);
        r[4].ud[0] = shalf(r[3].uw[0]);
        r[2].ud[0] = sd(r[4].ud[0]) < 91 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 95 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[30].ud[0] = shalf(r[2].uw[0] - 0xae);
            }
        }
        r[2].ud[0] = 0x5a;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[5].uw[0] + r[23].uw[0]);
            r[30].ud[0] = shalf(r[2].uw[0] + 2);
        }
        if (iconParts(r[16].ud[0], r[30].ud[0], 0x22fc28))
            return;
    boardDrawn:
        r[16].ud[0] = sx(r[16].uw[0] + 0x28);
        if (rowEnd(r[18].uw[0]))
        {
            r[16].ud[0] = sx(r[19].uw[0] + 2);
            r[17].ud[0] = sx(r[17].uw[0] + 0x28);
        }
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    boardTest:
        r[3].ud[0] = sx(local(0xec));
        r[3].ud[0] = sd(r[18].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22fbbc))
                return;
            goto boardIcon;
        }
        goto out;

    items:
        // 0: the items (the board's + 0x24's list at + 0xE), each not set marked.
        r[16] = r[19];
        r[3].ud[0] = sx(world().pbBoard);
        r[6].ud[0] = sx(DC_FIELD(PersonalBoard, itemPack, call.ram, r[3].uw[0]));
        r[23].ud[0] = sx(r[6].uw[0] + 0xe);
        r[4] = {};
        r[5] = {};
        goto itemsSumTest;
    itemsSum:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = shalf(r[3].uw[0] + 8);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    itemsSumTest:
        r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22fc90))
                return;
            goto itemsSum;
        }
        r[18] = {};
        goto itemTest;
    item:
        r[2].ud[0] = sx(r[18].uw[0] << 1);
        r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        r[4].ud[0] = shalf(r[2].uw[0]);
        if (iconParts(r[16].ud[0], 0, 0x22fce8))
            return;
    itemDrawn:
        r[3].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(0x1da9010);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sbyte(call, r[3].uw[0]);
        if (r[3].ud[0] != 0)
        {
            r[4] = r[16];
            r[5] = r[17];
            r[6] = r[21];
            r[7] = r[20];
            r[8] = r[22];
            if (call.callGuest(8, 0x22d4c0, 0x22fd1c)) // DrawDontSetItemMark
                return;
        }
    itemMarked:
        r[16].ud[0] = sx(r[16].uw[0] + 0x28);
        if (rowEnd(r[18].uw[0]))
        {
            r[16] = r[19];
            r[17].ud[0] = sx(r[17].uw[0] + 0x28);
        }
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    itemTest:
        r[3].ud[0] = sx(local(0xec));
        r[3].ud[0] = sd(r[18].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22fcbc))
                return;
            goto item;
        }
        goto out;

    weapons:
        // 1: the weapons, ten to a character (0xAA8 bytes each from + 0x450C); fp the character.
        r[30] = {};
        r[2].ud[0] = sx(world().pbWeapons);
        r[2].ud[0] = sx(r[2].uw[0] + 0x450c);
        local(0xd0) = r[2].uw[0];
        if (weaponIcons(0x22fd90))
            return;
    weaponTexture:
        r[18] = r[2];
        if (r[18].ud[0] != 0)
        {
            r[4].ud[0] = shalf(r[18].uw[0]);
            if (call.callGuest(8, kReload, 0x22fda8))
                return;
        weaponReloaded:
            w.weaponIconTexture = r[18].uw[0];
        }
        r[16].ud[0] = sx(local(0xa0));
        r[3].ud[0] = sx(world().pbWeapons);
        r[3].ud[0] = sbyte(call, r[3].uw[0] + 5);
        local(0xb0) = r[3].uw[0];
        r[19] = {};
        goto weaponTest;
    weapon:
        r[4].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[4].uw[0]);
        r[23].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[23].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(local(0xd0));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = shalf(r[2].uw[0]);
        local(0xc0) = r[2].uw[0];
        r[2].ud[0] = sx(world().pbWeapons);
        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sbyte(call, r[2].uw[0] + 0x4340);
        r[3].ud[0] = sx(r[3].uw[0] + 1);
        r[2].ud[0] = sx(local(0xb0));
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (!(r[2].ud[0] != 0 || sd(r[4].ud[0]) < 0 || r[23].ud[0] != r[4].ud[0]))
        {
            // The character's equipped weapon: its mark (DrawNowEquipWeaponMark), then the icons' texture again.
            r[4].ud[0] = sx(r[16].uw[0] - 2);
            r[5].ud[0] = sx(r[17].uw[0] - 4);
            r[6].ud[0] = sx(r[21].uw[0] + 1);
            r[7] = r[20];
            r[8] = r[22];
            if (call.callGuest(8, 0x22f9d0, 0x22fe58)) // DrawNowEquipWeaponMark
                return;
        weaponEquipped:
            if (r[18].ud[0] != 0)
            {
                r[4].ud[0] = shalf(r[18].uw[0]);
                if (call.callGuest(8, kReload, 0x22fe6c))
                    return;
            }
        }
    weaponIcon:
        r[4].ud[0] = sx(local(0xc0));
        if (iconParts(r[16].ud[0], 0, 0x22fe90))
            return;
    weaponDrawn:
        r[16].ud[0] = sx(r[16].uw[0] + 0x28);
        if (rowEnd(r[19].uw[0]))
        {
            r[16].ud[0] = sx(local(0xa0));
            r[17].ud[0] = sx(r[17].uw[0] + 0x28);
            if (r[19].ud[0] != 0)
            {
                r[3].ud[0] = 9;
                if (r[23].ud[0] == r[3].ud[0])
                {
                    // A character's ten done: the next one's weapons.
                    r[30].ud[0] = sx(r[30].uw[0] + 1);
                    r[4].ud[0] = sx(world().pbWeapons);
                    r[3].ud[0] = 0xaa8;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[30].uw[0], r[3].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x450c);
                    local(0xd0) = r[3].uw[0];
                }
            }
        }
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    weaponTest:
        r[3].ud[0] = sx(local(0xec));
        r[3].ud[0] = sd(r[19].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22fdc8))
                return;
            goto weapon;
        }
        goto out;

    parts:
        // 3..8: the 120 atora parts (the board's + 0x2C).
        r[3].ud[0] = sx(local(0xa0));
        r[18].ud[0] = sx(r[3].uw[0] - 2);
        r[16] = r[18];
        r[19] = {};
        goto partTest;
    part:
        r[2].ud[0] = sx(world().pbBoard);
        r[3].ud[0] = sx(r[19].uw[0] << 1);
        r[2].ud[0] = sx(DC_FIELD(PersonalBoard, atoraParts, call.ram, r[2].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[6].ud[0] = shalf(r[2].uw[0]);
        r[8].ud[0] = sx(r[20].uw[0] - 4);
        r[4] = r[16];
        r[5] = r[17];
        r[7] = r[21];
        r[9] = r[22];
        if (call.callGuest(8, 0x2182c0, 0x22ff50)) // DrawAtoraParts
            return;
    partDrawn:
        r[16].ud[0] = sx(r[16].uw[0] + 0x28);
        if (rowEnd(r[19].uw[0]))
        {
            r[16] = r[18];
            r[17].ud[0] = sx(r[17].uw[0] + 0x28);
        }
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    partTest:
        r[3].ud[0] = sd(r[19].ud[0]) < 120 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22ff20))
                return;
            goto part;
        }
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x22fad0, 0x22fb44, 0x22fb64, 0x22fb88, 0x22fba0, 0x22fbbc, 0x22fc28, 0x22fc70, 0x22fc90, 0x22fcbc,
               0x22fce8, 0x22fd1c, 0x22fd64, 0x22fd90, 0x22fda8, 0x22fdc8, 0x22fe58, 0x22fe6c, 0x22fe90, 0x22ff08,
               0x22ff20, 0x22ff50);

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
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, page, call.ram, r[2].uw[0]) = r[17].uw[0];
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]) = r[16].uw[0];
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, cursor, call.ram, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, topRow, call.ram, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(w.pbWeapons);
        r[3].ud[0] = sx(r[2].uw[0] + 0x4360);
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, itemPack, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(w.pbWeapons);
        r[3].ud[0] = sx(r[2].uw[0] + 0x504);
        r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, entries, call.ram, r[2].uw[0]) = r[3].uw[0];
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
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = 0x7f;
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        DC_FIELD(PersonalBoard, scrollY, call.ram, r[5].uw[0]) = f[0];
        r[3].ud[0] = sx(w.pbBoard);
        f[0] = DC_FIELD(PersonalBoard, topRow, call.ram, r[3].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42e40000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = r[4].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x430c0000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(PersonalBoard, barY, call.ram, r[3].uw[0]) = f[0];
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, keyMode, call.ram, r[2].uw[0]) = r[3].uw[0];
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
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, half1C, call.ram, r[2].uw[0]) = static_cast<uint16_t>(0);
        r[2].ud[0] = sx(w.pbBoard);
        DC_FIELD(PersonalBoard, word20, call.ram, r[2].uw[0]) = 0;
        if (call.callGuest(8, 0x22e710, 0x22e8c0)) // DeleteMenuTrushMark
            return;
    L22e8c0:
        r[3].ud[0] = sx(0xffffffff);
        r[5].ud[0] = r[3].ud[0] << 48;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
        r[7].ud[0] = sx(w.pbWeapons);
        r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x431c));
        if (r[3].ud[0] != 0)
        {
            r[6].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(DC_FIELD(PersonalBoard, itemPack, call.ram, r[6].uw[0]));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xe)));
            r[3].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[5] = {};
            }
            r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x28));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x520)));
            r[3].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 2;
                r[5].ud[0] = r[3].ud[0] << 48;
                r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
            }
            r[6] = {};
            goto L22e964;
        L22e930:
            r[3].ud[0] = 0xaa8;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4ebc)));
            r[3].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[5].ud[0] = r[3].ud[0] << 48;
                r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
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
            r[3].ud[0] = r[5].ud[0] << 48;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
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
    DC_ROUTINE(0x22e180, "DrawMenuVibeItem__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e1e8: goto L22e1e8;
        case 0x22e210: goto L22e210;
        case 0x22e230: goto L22e230;
        case 0x22e26c: goto L22e26c;
        case 0x22e28c: goto L22e28c;
        case 0x22e29c: goto L22e29c;
        case 0x22e2e0: goto L22e2e0;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[16].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
        r[17].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
        r[2].ud[0] = sx(w.pbBoard);
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(PersonalBoard, haveItemId, call.ram, r[2].uw[0])));
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0x70) = r[2].uw[0];
        r[2].ud[0] = 0x28;
        word(call, call.sp() + 0x74) = r[2].uw[0];
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0x78) = r[2].uw[0];
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x98);
        r[6].ud[0] = sx(call.sp() + 0x9c);
        if (call.callGuest(8, 0x22dd90, 0x22e1e8)) // RetCTex
            return;
    L22e1e8:
        r[19] = r[2];
        if (r[19].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29f1c0;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x22e210)) // CTextureManager::GetTexture
                return;
        L22e210:
            r[4].ud[0] = sx(r[21].uw[0] + 0x4);
            r[5].ud[0] = sx(r[20].uw[0] + 0x2);
            r[6] = r[2];
            r[7].ud[0] = sx(call.sp() + 0x70);
            r[8] = {};
            r[9].ud[0] = 0x50;
            if (call.callGuest(8, 0x216d90, 0x22e230)) // DrawObjectVibe
                return;
        L22e230:
            r[3].ud[0] = sx(word(call, call.sp() + 0x9c));
            r[2].ud[0] = sx(word(call, call.sp() + 0x98));
            word(call, call.sp() + 0x80) = r[2].uw[0];
            word(call, call.sp() + 0x84) = r[3].uw[0];
            r[2].ud[0] = 0x20;
            word(call, call.sp() + 0x88) = r[2].uw[0];
            word(call, call.sp() + 0x8c) = r[2].uw[0];
            r[4].ud[0] = sx(r[16].uw[0] + 0x4);
            r[5].ud[0] = sx(r[17].uw[0] + 0x2);
            r[6] = r[19];
            r[7].ud[0] = sx(call.sp() + 0x80);
            r[8] = {};
            r[9].ud[0] = 0x50;
            if (call.callGuest(8, 0x216d90, 0x22e26c)) // DrawObjectVibe
                return;
        L22e26c:
            r[4] = r[16];
            r[5] = r[17];
            r[6] = r[19];
            r[7].ud[0] = sx(call.sp() + 0x80);
            r[8].ud[0] = 0x80;
            r[9] = r[8];
            if (call.callGuest(8, 0x216d90, 0x22e28c)) // DrawObjectVibe
                return;
        L22e28c:
            r[2].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(r[2].uw[0] + 0x13c);
            if (call.callGuest(8, 0x2260b0, 0x22e29c)) // GetAttachVolumeForMsg
                return;
        L22e29c:
            r[8].ud[0] = r[18].ud[0] << 48;
            r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 48);
            r[3].ud[0] = 0x5a;
            if (r[8].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(w.pbBoard);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(PersonalBoard, haveAttachWeaponId, call.ram, r[2].uw[0])));
            }
            r[4] = r[16];
            r[5] = r[17];
            r[6] = {};
            r[7].ud[0] = 0x280;
            r[9] = r[2];
            r[10].ud[0] = 0x80;
            r[11].ud[0] = 1;
            if (call.callGuest(8, 0x22d780, 0x22e2e0)) // DrawAttachNumberOrWeapon
                return;
        }
    L22e2e0:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x22e180, 0x22e1e8, 0x22e210, 0x22e230, 0x22e26c, 0x22e28c, 0x22e29c, 0x22e2e0);

    // int BoardModeChangeKey(): the board's mode changed by the keys.
    DC_ROUTINE(0x22e9b0, "BoardModeChangeKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e9d8: goto L22e9d8;
        case 0x22ea48: goto L22ea48;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(w.pbBoard);
        r[16].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]));
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x12b870, 0x22e9d8)) // CGamePad::Down
            return;
    L22e9d8:
        if (r[2].ud[0] != 0)
        {
            r[5].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[5].uw[0]));
            r[2].ud[0] = 1;
            if (r[4].ud[0] != r[2].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        goto L22ea34;
                    }
                    r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[2].ud[0] = sx(w.pbBoard);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x4);
                    r[2].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]));
                    if (sd(r[2].ud[0]) < 0)
                    {
                        DC_MEMBER(PersonalBoard, tab, call.ram, r[4].uw[0]) = r[3].uw[0];
                    }
                }
            }
        }
    L22ea34:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x12b870, 0x22ea48)) // CGamePad::Down
            return;
    L22ea48:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(w.pbBoard);
            r[3].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[4].uw[0]));
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L22eaa8;
                    }
                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    word(call, r[4].uw[0] + 0x4) = r[2].uw[0];
                    r[2].ud[0] = sx(w.pbBoard);
                    r[3].ud[0] = sx(r[2].uw[0] + 0x4);
                    r[2].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]));
                    r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        DC_MEMBER(PersonalBoard, tab, call.ram, r[3].uw[0]) = 0;
                    }
                }
            }
        }
    L22eaa8:
        r[2].ud[0] = sx(w.pbBoard);
        r[2].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[2].uw[0]));
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[2] = {};
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x22e9b0, 0x22e9d8, 0x22ea48);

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
        r[3].ud[0] = sx(w.pbBoard);
        r[6].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[3].uw[0]));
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
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            goto L22eb58;
        L22eb4c:
            r[4].ud[0] = sx(word(call, r[16].uw[0]));
            r[4].ud[0] = sx(r[4].uw[0] - 0x5);
            word(call, r[16].uw[0]) = r[4].uw[0];
        L22eb58:
            r[5].ud[0] = sx(word(call, r[16].uw[0]));
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x22eb4c))
                    return;
                goto L22eb4c;
            }
            r[4].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x22eb78; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[5].ud[0] = sx(r[4].uw[0] - 0x3);
            r[4].ud[0] = sx(w.pbBoard);
            DC_FIELD(PersonalBoard, topRow, call.ram, r[4].uw[0]) = r[5].uw[0];
            r[4].ud[0] = sx(w.pbBoard);
            r[5].ud[0] = sx(r[4].uw[0] + 0x18);
            r[4].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[4].uw[0]));
            if (sd(r[4].ud[0]) < 0)
            {
                DC_MEMBER(PersonalBoard, topRow, call.ram, r[5].uw[0]) = 0;
            }
            r[6].ud[0] = sx(w.pbBoard);
            r[5].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[6].uw[0]));
            r[4].ud[0] = sx(r[5].uw[0] << 2);
            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[4].uw[0] << 3);
            r[4].ud[0] = 0x7f;
            r[4].ud[0] = sx(r[4].uw[0] - r[5].uw[0]);
            f[0] = r[4].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            DC_FIELD(PersonalBoard, scrollY, call.ram, r[6].uw[0]) = f[0];
            if (sd(r[3].ud[0]) <= 0)
            {
                r[3].ud[0] = 4;
            }
            r[5].ud[0] = sx(w.pbBoard);
            f[0] = DC_FIELD(PersonalBoard, topRow, call.ram, r[5].uw[0]);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[4].ud[0] = 0x42e40000;
            f[0] = r[4].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[3].ud[0] = 0x430c0000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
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
                    r[3].ud[0] = sx(word(call, r[4].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    word(call, r[4].uw[0]) = r[3].uw[0];
                }
            L22ec50:
                r[3].ud[0] = sx(w.pbBoard);
                r[4].ud[0] = sx(r[3].uw[0] + 0x18);
                r[3].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[3].uw[0]));
                r[3].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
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
            r[2].ud[0] = sx(w.pbBoard);
            r[3].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, r[2].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L22ed54;
                }
                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x5);
                    word(call, r[18].uw[0]) = r[2].uw[0];
                }
                r[3].ud[0] = sx(word(call, r[18].uw[0]));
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
                    r[2].ud[0] = sx(DC_MEMBER(PersonalBoard, topRow, call.ram, r[4].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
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
            r[2].ud[0] = sx(w.pbBoard);
            r[3].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, r[2].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L22edf8;
                }
                r[3].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[19].uw[0] - 0x5);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + 0x5);
                    word(call, r[18].uw[0]) = r[2].uw[0];
                }
                r[3].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x22edc8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[2].ud[0] = sx(w.pbBoard);
                r[4].ud[0] = sx(r[2].uw[0] + 0x18);
                r[2].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[2].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x3);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(PersonalBoard, topRow, call.ram, r[4].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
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
            r[3].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[1].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                word(call, r[18].uw[0]) = r[2].uw[0];
                goto L22ee94;
            }
            r[2].ud[0] = 4;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(word(call, r[5].uw[0]));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    word(call, r[6].uw[0]) = r[2].uw[0];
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
                word(call, r[5].uw[0]) = r[4].uw[0];
                goto L22ef1c;
            }
            r[3].ud[0] = sx(word(call, r[18].uw[0]));
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            if (r[2].ud[0] == 0)
            {
                r[16] = r[4];
                goto L22ef1c;
            }
            r[2].ud[0] = sx(r[3].uw[0] - 0x1);
            word(call, r[18].uw[0]) = r[2].uw[0];
        }
    L22ef1c:
        r[2].ud[0] = sx(w.pbBoard);
        r[2].ud[0] = sx(DC_FIELD(PersonalBoard, keyMode, call.ram, r[2].uw[0]));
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
    DC_ROUTINE(0x22ef90, "PersonalBoardItemPush__FP9IHAVEITEMi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22efc4: goto L22efc4;
        case 0x22f024: goto L22f024;
        case 0x22f034: goto L22f034;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[16] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x231e20, 0x22efc4)) // WhatIsKindofItem
            return;
    L22efc4:
        if (r[2].ud[0] != 0)
        {
            if (sd(r[2].ud[0]) >= 0)
                goto L22f078;
        }
        r[2].ud[0] = sx(w.pbBoard);
        r[3].ud[0] = sx(r[19].uw[0] << 1);
        r[2].ud[0] = sx(DC_FIELD(PersonalBoard, itemPack, call.ram, r[2].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0xe);
        r[18].ud[0] = sx(r[2].uw[0] + 0xdc);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da9010;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[16] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(r[20].uw[0] + 0x10);
            if (call.callGuest(8, 0x22e4e0, 0x22f024)) // MenuDataSwap
                return;
        L22f024:
            r[4] = r[18];
            r[5].ud[0] = sx(r[20].uw[0] + 0x12);
            if (call.callGuest(8, 0x22e4e0, 0x22f034)) // MenuDataSwap
                return;
        L22f034:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[20].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                DC_FIELD(HaveItem, kind, call.ram, r[20].uw[0]) = 0;
                r[2].ud[0] = sx(w.pbBoard);
                r[2].ud[0] = sx(DC_FIELD(PersonalBoard, cursor, call.ram, r[2].uw[0]));
                DC_FIELD(HaveItem, fromSlot, call.ram, r[20].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[20].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L22f074;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L22f074:
                r[16].ud[0] = 1;
            }
        }
    L22f078:
        r[2] = r[16];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x22ef90, 0x22efc4, 0x22f024, 0x22f034);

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
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[2].ud[0] = sx(r[19].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[20].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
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
                f[1] = word(call, r[20].uw[0] + 0x10);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0xc)));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L22f1d4;
                }
                word(call, r[20].uw[0] + 0x10) = f[0];
                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
                r[4] = r[18];
                if (call.callGuest(8, 0x1f3da0, 0x22f1a0)) // GetDefaultWeaponNo
                    return;
            L22f1a0:
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    half(call, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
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
                r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x14)));
                r[4] = r[20];
                if (call.callGuest(8, 0x232080, 0x22f1f4)) // GetWeaponMaxExp
                    return;
            L22f1f4:
                r[1].ud[0] = sd(r[23].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x2)));
                    r[1].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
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
            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
            r[2].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = sx(r[2].uw[0] + 0x44);
            r[5] = r[20];
            if (call.callGuest(8, 0x22e540, 0x22f2b4)) // MenuDataSwap
                return;
        L22f2b4:
            DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
            half(call, r[20].uw[0]) = static_cast<uint16_t>(r[17].uw[0]);
            r[2].ud[0] = sx(w.pbWeapons);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] + 0x4340);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
            if (r[19].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(w.pbBoard);
                DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[2].uw[0]) = r[19].uw[0];
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = sx(w.pbWeapons);
                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                byte(call, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[3].uw[0]);
            }
            else
            {
                r[2].ud[0] = sx(w.pbBoard);
                r[2].ud[0] = sx(DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[2].uw[0]));
                if (sd(r[2].ud[0]) >= 0)
                {
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[19].uw[0]);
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
            r[2].ud[0] = sx(w.pbBoard);
            DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = sx(w.pbWeapons);
            r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
            if (r[19].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(w.pbBoard);
                DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[2].uw[0]) = r[19].uw[0];
                r[2].ud[0] = sx(w.pbWeapons);
                r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                byte(call, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[2].ud[0] = 1;
            DC_FIELD(HaveItem, kind, call.ram, r[22].uw[0]) = r[2].uw[0];
            DC_FIELD(HaveItem, fromSlot, call.ram, r[22].uw[0]) = r[21].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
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
            half(call, r[20].uw[0]) = static_cast<uint16_t>(0);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L22f3b8;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[22].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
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
    DC_ROUTINE(0x22f3f0, "PersonalBoardAttachPush__FP9IHAVEITEMi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22f424: goto L22f424;
        case 0x22f474: goto L22f474;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[18] = r[5];
        r[16] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x231e20, 0x22f424)) // WhatIsKindofItem
            return;
    L22f424:
        r[3].ud[0] = 2;
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (sd(r[2].ud[0]) >= 0)
                goto L22f4a0;
        }
        r[2].ud[0] = 2;
        DC_FIELD(HaveItem, kind, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_FIELD(HaveItem, fromSlot, call.ram, r[17].uw[0]) = r[18].uw[0];
        r[2].ud[0] = sx(w.pbWeapons);
        r[3].ud[0] = sx(r[2].uw[0] + 0x504);
        r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
        r[2].ud[0] = sx(r[18].uw[0] << 5);
        r[18].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[17].uw[0])));
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[18].uw[0])));
        r[2].ud[0] = sx(w.pbBoard);
        r[4] = r[18];
        r[5].ud[0] = sx(r[2].uw[0] + 0x13c);
        if (call.callGuest(8, 0x22e5d0, 0x22f474)) // MenuDataSwap
            return;
    L22f474:
        DC_FIELD(HaveItem, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
        DC_FIELD(AttachList, itemId, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[17].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L22f49c;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[18].uw[0])));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
        L22f49c:
            r[16].ud[0] = 1;
        }
    L22f4a0:
        r[2] = r[16];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x22f3f0, 0x22f424, 0x22f474);

    // void PersonalBoardItemGetorSwap(int): the entry got or swapped by its kind.
    DC_ROUTINE(0x22f4d0, "PersonalBoardItemGetorSwap__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22f51c: goto L22f51c;
        case 0x22f52c: goto L22f52c;
        case 0x22f53c: goto L22f53c;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[4];
        r[2] = {};
        r[3].ud[0] = sx(w.pbBoard);
        r[4].ud[0] = sx(r[3].uw[0] + 0x30);
        r[6].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[3].uw[0]));
        r[3].ud[0] = 2;
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
            {
                if (r[6].ud[0] != 0)
                {
                    goto L22f53c;
                }
                if (call.callGuest(8, 0x22ef90, 0x22f51c)) // PersonalBoardItemPush
                    return;
            L22f51c:
                goto L22f53c;
            }
            if (call.callGuest(8, 0x22f0a0, 0x22f52c)) // PersonalBoardWeaponPush
                return;
        L22f52c:
        }
        else
        {
            if (call.callGuest(8, 0x22f3f0, 0x22f53c)) // PersonalBoardAttachPush
                return;
        }
    L22f53c:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22f4d0, 0x22f51c, 0x22f52c, 0x22f53c);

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
            r[4].ud[0] = sx(r[6].uw[0] << 1);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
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
            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x10)));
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
                r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
                r[2].ud[0] = sx(r[18].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[20].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                r[4].ud[0] = sx(r[3].uw[0] + 0x44);
                r[5] = r[20];
                if (call.callGuest(8, 0x22e540, 0x22f654)) // MenuDataSwap
                    return;
            L22f654:
                half(call, r[16].uw[0] + 0x10) = static_cast<uint16_t>(r[21].uw[0]);
                DC_FIELD(WeaponHave, weaponId, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                r[3].ud[0] = sx(w.pbBoard);
                r[4].ud[0] = sx(r[3].uw[0] + 0x15c);
                r[3].ud[0] = sx(DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[3].uw[0]));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(static_cast<uint8_t>(DC_MEMBER(PersonalBoard, heldEquipSlot, call.ram, r[4].uw[0]))));
                    r[3].ud[0] = sx(w.pbWeapons);
                    r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                    byte(call, r[3].uw[0] + 0x4340) = static_cast<uint8_t>(r[4].uw[0]);
                    r[4].ud[0] = sx(0xffffffff);
                    r[3].ud[0] = sx(w.pbBoard);
                    DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[3].uw[0]) = r[4].uw[0];
                    goto L22f6f8;
                }
                r[3].ud[0] = sx(w.pbWeapons);
                r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x4340)));
                if (r[18].ud[0] == r[3].ud[0])
                {
                    word(call, r[4].uw[0]) = r[18].uw[0];
                    r[4].ud[0] = sx(0xffffffff);
                    r[3].ud[0] = sx(w.pbWeapons);
                    r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                    byte(call, r[3].uw[0] + 0x4340) = static_cast<uint8_t>(r[4].uw[0]);
                    goto L22f6f8;
                L22f6c4:
                    r[2].ud[0] = sx(w.pbWeapons);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x504);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                    r[2].ud[0] = sx(r[6].uw[0] << 5);
                    r[17].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x10)));
                    r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0])));
                    r[4] = r[17];
                    r[5].ud[0] = sx(r[3].uw[0] + 0x13c);
                    if (call.callGuest(8, 0x22e5d0, 0x22f6f0)) // MenuDataSwap
                        return;
                L22f6f0:
                    half(call, r[16].uw[0] + 0x10) = static_cast<uint16_t>(r[19].uw[0]);
                    DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                }
            }
        }
    L22f6f8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x10)));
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
    DC_ROUTINE(0x22f760, "PersonalRetMax__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        switch (call.from)
        {
        case 0x22f78c: goto L22f78c;
        case 0x22f7a0: goto L22f7a0;
        case 0x22f7ac: goto L22f7ac;
        case 0x22f7b8: goto L22f7b8;
        default: break;
        }
        r[2] = {};
        r[1].ud[0] = r[4].ud[0] < 0x9 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29f1d0;
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x22f78c: goto L22f78c;
                case 0x22f7a0: goto L22f7a0;
                case 0x22f7ac: goto L22f7ac;
                case 0x22f7b8: goto L22f7b8;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L22f78c:
            r[2].ud[0] = sx(w.pbBoard);
            r[2].ud[0] = sx(DC_FIELD(PersonalBoard, itemPack, call.ram, r[2].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
            goto L22f7bc;
        L22f7a0:
            r[2].ud[0] = 0x3c;
            goto L22f7bc;
        L22f7ac:
            r[2].ud[0] = 0x28;
            goto L22f7bc;
        L22f7b8:
            r[2].ud[0] = 0x78;
        }
    L22f7bc:
        return;
    }
    DC_RESUMES(0x22f760, 0x22f78c, 0x22f7a0, 0x22f7ac, 0x22f7b8);

    // void DrawPersonalBoard(int, int, int, int, int): the personal board drawn.
    DC_ROUTINE(0x22f7d0, "DrawPersonalBoard__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22f818: goto L22f818;
        case 0x22f888: goto L22f888;
        case 0x22f8bc: goto L22f8bc;
        case 0x22f8fc: goto L22f8fc;
        case 0x22f930: goto L22f930;
        case 0x22f944: goto L22f944;
        case 0x22f968: goto L22f968;
        case 0x22f978: goto L22f978;
        case 0x22f998: goto L22f998;
        default: break;
        }
        call.open(0xb0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[4] = r[20];
        if (call.callGuest(8, 0x22f760, 0x22f818)) // PersonalRetMax
            return;
    L22f818:
        r[16] = r[2];
        r[17].ud[0] = sx(r[21].uw[0] + 0x9);
        r[2].ud[0] = sx(r[17].uw[0] + 0xa0);
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[30].ud[0] = sx(r[22].uw[0] + 0x13);
        r[18].ud[0] = sx(r[21].uw[0] - 0x11);
        r[6].ud[0] = sx(w.pbBoard);
        r[3].ud[0] = sx(DC_FIELD(PersonalBoard, topRow, call.ram, r[6].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[18].uw[0] + 0x17);
        r[18].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        f[0] = r[18].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[2] = DC_FIELD(PersonalBoard, scrollY, call.ram, r[6].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        DC_FIELD(PersonalBoard, scrollY, call.ram, r[6].uw[0]) = f[0];
        r[23].ud[0] = sx(w.pbBoard);
        f[12] = DC_FIELD(PersonalBoard, scrollY, call.ram, r[23].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x22f888)) // fptosi
            return;
    L22f888:
        r[18] = r[2];
        r[3].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[23].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L22f8bc;
            }
        }
        r[2].ud[0] = sx(world().perBrdTexture);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x22d0e0, 0x22f8bc)) // MenuTextureReload
            return;
    L22f8bc:
        r[4] = {};
        r[2].ud[0] = 1;
        if (r[20].ud[0] != r[2].ud[0])
        {
        }
        else
        {
            r[4].ud[0] = 2;
        }
        r[5] = r[16];
        r[6] = r[30];
        r[7] = r[18];
        r[8] = r[17];
        r[9].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[10].ud[0] = sx(world().perBrdTexture);
        r[11] = r[19];
        if (call.callGuest(8, 0x230dc0, 0x22f8fc)) // DrawPerBoardDraw
            return;
    L22f8fc:
        r[2].ud[0] = sx(w.pbBoard);
        r[3].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[2].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L22f944;
            }
            r[2].ud[0] = sx(world().perBrdTexture);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
            if (call.callGuest(8, 0x22d0e0, 0x22f930)) // MenuTextureReload
                return;
        L22f930:
        }
        else
        {
            r[4].ud[0] = sx(world().menuTexture);
            if (call.callGuest(8, 0x22d0e0, 0x22f944)) // MenuTextureReload
                return;
        }
    L22f944:
        r[6].ud[0] = sx(r[30].uw[0] + 0x2);
        r[7].ud[0] = sx(r[18].uw[0] + 0x6);
        r[4] = r[20];
        r[5] = r[16];
        r[8] = r[17];
        r[9].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[10] = r[19];
        if (call.callGuest(8, 0x22fad0, 0x22f968)) // CommonIconDraw
            return;
    L22f968:
        r[2].ud[0] = sx(world().perBrdTexture);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x22d0e0, 0x22f978)) // MenuTextureReload
            return;
    L22f978:
        r[4] = r[20];
        r[5] = r[16];
        r[6] = r[22];
        r[7] = r[21];
        r[8].ud[0] = sx(world().perBrdTexture);
        r[9] = r[19];
        if (call.callGuest(8, 0x230140, 0x22f998)) // PersonalBoardOptionDraw
            return;
    L22f998:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x22f7d0, 0x22f818, 0x22f888, 0x22f8bc, 0x22f8fc, 0x22f930, 0x22f944, 0x22f968, 0x22f978, 0x22f998);

    // void PersonalBoardOptionDraw(int, int, int, int, CTexture *, int): the board's option row drawn.
    DC_ROUTINE(0x230140, "PersonalBoardOptionDraw__FiiiiP8CTexturei", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x230188: goto L230188;
        case 0x2301a0: goto L2301a0;
        case 0x2301c8: goto L2301c8;
        case 0x2301e4: goto L2301e4;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        r[8] = {};
        if (call.callGuest(8, 0x230210, 0x230188)) // PersonalBoardTagDraw
            return;
    L230188:
        r[4] = r[19];
        r[5] = r[18];
        r[6] = r[17];
        r[7] = r[16];
        if (call.callGuest(8, 0x22ffc0, 0x2301a0)) // PersonalBoardDrawWaku
            return;
    L2301a0:
        r[2].ud[0] = sx(w.pbBoard);
        r[8].ud[0] = static_cast<uint8_t>(DC_FIELD(PersonalBoard, topRow, call.ram, r[2].uw[0]));
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7].ud[0] = sx(r[2].uw[0] + 0x14);
        r[9] = r[17];
        r[10] = r[16];
        if (call.callGuest(8, 0x230720, 0x2301c8)) // PersonalBoardScrlBarDraw
            return;
    L2301c8:
        r[4] = r[20];
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        r[8] = r[16];
        if (call.callGuest(8, 0x2309c0, 0x2301e4)) // PersonalBoardMaxDraw
            return;
    L2301e4:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x230140, 0x230188, 0x2301a0, 0x2301c8, 0x2301e4);

    // void PersonalBoardMaxDraw(int, int, int, CTexture *, int): the board's counts against their limits drawn.
    DC_ROUTINE(0x2309c0, "PersonalBoardMaxDraw__FiiiP8CTexturei", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x230a4c: goto L230a4c;
        case 0x230aa4: goto L230aa4;
        case 0x230ae4: goto L230ae4;
        case 0x230b40: goto L230b40;
        case 0x230af0: goto L230af0;
        case 0x230b10: goto L230b10;
        case 0x230b4c: goto L230b4c;
        case 0x230bcc: goto L230bcc;
        default: break;
        }
        call.open(0xc0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[22] = r[8];
        r[16].ud[0] = sx(r[20].uw[0] + 0xd2);
        r[17].ud[0] = sx(r[19].uw[0] - 0x28);
        r[2].ud[0] = 0x100;
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = 0x90;
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        r[3].ud[0] = 0x30;
        word(call, call.sp() + 0xa8) = r[3].uw[0];
        word(call, call.sp() + 0xac) = r[3].uw[0];
        word(call, call.sp() + 0x90) = r[16].uw[0];
        r[2].ud[0] = sx(r[17].uw[0] + 0x1);
        word(call, call.sp() + 0x94) = r[2].uw[0];
        word(call, call.sp() + 0x98) = r[3].uw[0];
        r[2].ud[0] = 0x2f;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[22];
        if (call.callGuest(8, 0x22cf20, 0x230a4c)) // DrawMenu2DSprite
            return;
    L230a4c:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2955d0;
        r[3].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16].ud[0] = sx(r[20].uw[0] + 0xf7);
        r[17].ud[0] = sx(r[19].uw[0] - 0xe);
        r[2].ud[0] = sx(w.pbBoard);
        r[3].ud[0] = sx(DC_FIELD(PersonalBoard, page, call.ram, r[2].uw[0]));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x2);
        }
        r[4] = r[21];
        r[5] = r[16];
        r[6] = r[17];
        r[7] = r[18];
        r[8].ud[0] = sx(call.sp() + 0x80);
        r[9].ud[0] = 1;
        r[10] = r[22];
        if (call.callGuest(8, 0x217dc0, 0x230aa4)) // DrawMenuNumber
            return;
    L230aa4:
        r[16].ud[0] = sx(r[20].uw[0] + 0xf4);
        r[17].ud[0] = sx(r[19].uw[0] - 0x22);
        r[19] = {};
        word(call, call.sp() + 0xbc) = 0;
        r[5].ud[0] = sx(w.pbBoard);
        r[4].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[5].uw[0]));
        r[1].ud[0] = r[4].ud[0] < 0x9 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29f230;
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x230ae4: goto L230ae4;
                case 0x230b40: goto L230b40;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L230ae4:
            r[5].ud[0] = sx(call.sp() + 0xbc);
            if (call.callGuest(8, 0x232290, 0x230af0)) // GetNowModeMaxNum
                return;
        L230af0:
            r[19] = r[2];
            r[2].ud[0] = sx(w.pbBoard);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(PersonalBoard, haveItemId, call.ram, r[2].uw[0])));
            r[2].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x231e20, 0x230b10)) // WhatIsKindofItem
                    return;
            L230b10:
                r[3].ud[0] = sx(w.pbBoard);
                r[3].ud[0] = sx(DC_FIELD(PersonalBoard, tab, call.ram, r[3].uw[0]));
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                }
            }
            r[1].ud[0] = sd(r[21].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                word(call, call.sp() + 0xbc) = r[2].uw[0];
                goto L230b8c;
            L230b40:
                r[4] = {};
                goto L230b6c;
            L230b4c:
                r[3].ud[0] = sx(r[4].uw[0] << 1);
                r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x2c));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L230b6c:
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x230b4c))
                        return;
                    goto L230b4c;
                }
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x40)));
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                }
            }
        }
    L230b8c:
        r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, call.sp() + 0x84));
            r[2].ud[0] = sx(word(call, call.sp() + 0x8c));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0x84) = r[2].uw[0];
        }
        r[4] = r[19];
        r[5] = r[16];
        r[6] = r[17];
        r[7] = r[18];
        r[8].ud[0] = sx(call.sp() + 0x80);
        r[9].ud[0] = 1;
        r[10] = r[22];
        if (call.callGuest(8, 0x217dc0, 0x230bcc)) // DrawMenuNumber
            return;
    L230bcc:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x2309c0, 0x230a4c, 0x230aa4, 0x230ae4, 0x230b40, 0x230af0, 0x230b10, 0x230b4c, 0x230bcc);

    // void CommonTrushDraw(int, int, int): the trash mark drawn.
    DC_ROUTINE(0x231060, "CommonTrushDraw__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x231130: goto L231130;
        case 0x231184: goto L231184;
        default: break;
        }
        call.open(0x50, saves);
        r[7] = r[6];
        r[6].ud[0] = sx(w.pbBoard);
        r[16].ud[0] = sx(r[6].uw[0] + 0x1c);
        r[2].ud[0] = 0x190;
        word(call, call.sp() + 0x30) = r[2].uw[0];
        r[2].ud[0] = 0x90;
        word(call, call.sp() + 0x34) = r[2].uw[0];
        r[3].ud[0] = 0x30;
        word(call, call.sp() + 0x38) = r[3].uw[0];
        word(call, call.sp() + 0x3c) = r[3].uw[0];
        word(call, call.sp() + 0x40) = r[4].uw[0];
        r[2].ud[0] = sx(r[5].uw[0] + 0x1);
        word(call, call.sp() + 0x44) = r[2].uw[0];
        word(call, call.sp() + 0x48) = r[3].uw[0];
        r[2].ud[0] = 0x2f;
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(PersonalBoard, half1C, call.ram, r[6].uw[0])));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            goto L231158;
        }
        r[17].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[1].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 13 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L2310f8;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x30));
        r[2].ud[0] = sx(r[2].uw[0] - 0x30);
        word(call, call.sp() + 0x30) = r[2].uw[0];
        goto L23111c;
    L2310f8:
        r[1].ud[0] = sd(r[17].ud[0]) < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0x30));
                r[2].ud[0] = sx(r[2].uw[0] + 0x30);
                word(call, call.sp() + 0x30) = r[2].uw[0];
            }
        }
    L23111c:
        r[4].ud[0] = sx(world().perBrdTexture);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x22cf20, 0x231130)) // DrawMenu2DSprite
            return;
    L231130:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        word(call, r[16].uw[0] + 0x4) = r[3].uw[0];
        r[1].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            half(call, r[16].uw[0]) = static_cast<uint16_t>(0);
            word(call, r[16].uw[0] + 0x4) = 0;
            goto L231184;
        L231158:
            r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x130;
                word(call, call.sp() + 0x30) = r[2].uw[0];
            }
            r[4].ud[0] = sx(world().perBrdTexture);
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x22cf20, 0x231184)) // DrawMenu2DSprite
                return;
        }
    L231184:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x231060, 0x231130, 0x231184);

    // int IsEnableTrushThrow(int): whether the entry can be thrown away.
    DC_ROUTINE(0x2311a0, "IsEnableTrushThrow__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2311d4: goto L2311d4;
        case 0x2311f8: goto L2311f8;
        case 0x231204: goto L231204;
        case 0x231278: goto L231278;
        case 0x2312bc: goto L2312bc;
        case 0x2312f0: goto L2312f0;
        case 0x231310: goto L231310;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[16] = {};
        r[2].ud[0] = sd(r[19].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x231e90, 0x2311d4)) // WhoIsWeaponEquip
                return;
        L2311d4:
            r[17] = r[2];
            r[3].ud[0] = sx(w.pbWeapons);
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[18].ud[0] = sx(r[2].uw[0] + 0x450c);
            r[4] = r[17];
            if (call.callGuest(8, 0x1f3da0, 0x2311f8)) // GetDefaultWeaponNo
                return;
        L2311f8:
            r[5] = {};
            goto L23123c;
        L231204:
            r[3].ud[0] = sx(r[5].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            if (r[4].ud[0] != r[2].ud[0])
            {
                r[3].ud[0] = sx(r[2].uw[0] + 0x1);
                if (r[4].ud[0] != r[3].ud[0])
                    goto L231238;
            }
            r[16].ud[0] = 1;
            goto L231248;
        L231238:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L23123c:
            r[3].ud[0] = sd(r[5].ud[0]) < 11 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x231204))
                    return;
                goto L231204;
            }
        L231248:
            r[2].ud[0] = sx(w.pbWeapons);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[16].ud[0] = 1;
            }
            r[2].ud[0] = 0x10c;
            if (r[19].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x20bf80, 0x231278)) // GetMenuHebikiriFlag
                    return;
            L231278:
                if (r[2].ud[0] == 0)
                {
                    r[16] = r[2];
                }
            }
            r[2].ud[0] = sx(w.pbBoard);
            r[2].ud[0] = sx(DC_FIELD(PersonalBoard, heldEquipSlot, call.ram, r[2].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[16] = {};
            }
        }
        r[2].ud[0] = sd(r[19].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[19].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x1d0dd0, 0x2312bc)) // GetCommonItemInfo
                    return;
            L2312bc:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L231330;
                        }
                        r[4] = r[19];
                        if (call.callGuest(8, 0x1d0ef0, 0x2312f0)) // GetAttachData
                            return;
                    L2312f0:
                        if (r[2].ud[0] == 0)
                            goto L231330;
                        r[16].ud[0] = 1;
                        goto L231330;
                    }
                    r[4] = r[19];
                    if (call.callGuest(8, 0x1d0e80, 0x231310)) // GetItemData
                        return;
                L231310:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x8)));
                        r[2].ud[0] = r[2].ud[0] & 0x10;
                        r[16].ud[0] = 1;
                        if (r[2].ud[0] != 0) r[16].ud[0] = 0;
                        goto L231330;
                    }
                }
            }
        }
    L231330:
        r[2] = r[16];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x2311a0, 0x2311d4, 0x2311f8, 0x231204, 0x231278, 0x2312bc, 0x2312f0, 0x231310);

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
            r[3].ud[0] = sx(w.pbWeapons);
            r[3].ud[0] = sx(r[3].uw[0] + 0x4360);
            if (r[3].ud[0] == 0)
                goto L2315b8;
            r[2].ud[0] = sx(r[5].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xe)));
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
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] + 0x450c);
            r[3].ud[0] = sx(r[6].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                goto L2315b8;
            L231594:
                r[3].ud[0] = sx(w.pbWeapons);
                r[3].ud[0] = sx(r[3].uw[0] + 0x504);
                r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[5].uw[0] << 5);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                }
            }
        }
    L2315b8:
        return;
    }

    // int GetBoardSpace(int, int *): the board's free space for a kind.
    DC_ROUTINE(0x2315c0, "GetBoardSpace__FiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x231600: goto L231600;
        case 0x231610: goto L231610;
        case 0x231654: goto L231654;
        case 0x231680: goto L231680;
        case 0x2316e4: goto L2316e4;
        case 0x231704: goto L231704;
        case 0x23176c: goto L23176c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16].ud[0] = sx(0xffffffff);
        r[1].ud[0] = sd(r[18].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = r[16];
        }
        else
        {
            if (call.callGuest(8, 0x231e20, 0x231600)) // WhatIsKindofItem
                return;
        L231600:
            word(call, r[17].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            if (call.callGuest(8, 0x22f760, 0x231610)) // PersonalRetMax
                return;
        L231610:
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        goto L2317a0;
                    }
                    r[3].ud[0] = sx(w.pbWeapons);
                    r[6].ud[0] = sx(r[3].uw[0] + 0x4360);
                    r[4] = {};
                    r[5] = {};
                    goto L231668;
                L231654:
                    r[3].ud[0] = sx(r[5].uw[0] << 1);
                    r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
                    r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L231668:
                    r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x231654))
                            return;
                        goto L231654;
                    }
                    r[5] = {};
                    goto L2316c0;
                L231680:
                    r[3].ud[0] = sx(r[5].uw[0] << 1);
                    r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xe)));
                    r[1].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x1db0000;
                        r[3].ud[0] = 0x1da9010;
                        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
                        if (r[3].ud[0] == 0)
                        {
                            r[16] = r[5];
                            goto L2317a0;
                        }
                    }
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L2316c0:
                    r[3].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
                    r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x231680))
                            return;
                        goto L231680;
                    }
                    goto L2317a0;
                }
                r[4] = r[18];
                if (call.callGuest(8, 0x231e90, 0x2316e4)) // WhoIsWeaponEquip
                    return;
            L2316e4:
                r[4].ud[0] = sx(w.pbWeapons);
                r[3].ud[0] = 0xaa8;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[5].ud[0] = sx(r[3].uw[0] + 0x450c);
                r[4] = {};
                goto L231740;
            L231704:
                r[3].ud[0] = sx(r[4].uw[0] << 5);
                r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                r[1].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[16].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    goto L2317a0;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L231740:
                r[3].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x231704))
                        return;
                    goto L231704;
                }
            }
            else
            {
                r[3].ud[0] = sx(w.pbWeapons);
                r[5].ud[0] = sx(r[3].uw[0] + 0x504);
                r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                r[4] = {};
                goto L231794;
            L23176c:
                r[3].ud[0] = sx(r[4].uw[0] << 5);
                r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16] = r[4];
                    goto L2317a0;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L231794:
                r[3].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x23176c))
                        return;
                    goto L23176c;
                }
            }
        L2317a0:
            r[2] = r[16];
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x2315c0, 0x231600, 0x231610, 0x231654, 0x231680, 0x2316e4, 0x231704, 0x23176c);

    // void CommonMoneyBoardDraw(int, int, int, int): the money board drawn.
    DC_ROUTINE(0x231360, "CommonMoneyBoardDraw__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2313d8: goto L2313d8;
        case 0x23142c: goto L23142c;
        case 0x23147c: goto L23147c;
        case 0x2314b0: goto L2314b0;
        default: break;
        }
        call.open(0xd0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16].ud[0] = sx(r[19].uw[0] + 0x2);
        r[2].ud[0] = 0x160;
        word(call, call.sp() + 0x80) = r[2].uw[0];
        r[2].ud[0] = 0xc0;
        word(call, call.sp() + 0x84) = r[2].uw[0];
        r[3].ud[0] = 0x1a;
        word(call, call.sp() + 0x88) = r[3].uw[0];
        r[2].ud[0] = 0x1c;
        word(call, call.sp() + 0x8c) = r[2].uw[0];
        word(call, call.sp() + 0x70) = r[20].uw[0];
        word(call, call.sp() + 0x74) = r[16].uw[0];
        word(call, call.sp() + 0x78) = r[3].uw[0];
        r[2].ud[0] = 0x1b;
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        r[4].ud[0] = sx(w.perBrdTexture);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x22cf20, 0x2313d8)) // DrawMenu2DSprite
            return;
    L2313d8:
        r[2].ud[0] = 0x17a;
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = 0xc0;
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0xa8) = r[2].uw[0];
        r[2].ud[0] = 0x1c;
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x1a);
        word(call, call.sp() + 0x90) = r[2].uw[0];
        word(call, call.sp() + 0x94) = r[16].uw[0];
        r[2].ud[0] = 0x2a;
        word(call, call.sp() + 0x98) = r[2].uw[0];
        r[2].ud[0] = 0x1b;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(w.perBrdTexture);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[17];
        if (call.callGuest(8, 0x22cf20, 0x23142c)) // DrawMenu2DSprite
            return;
    L23142c:
        r[2].ud[0] = 0x19a;
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = 0xc0;
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        r[3].ud[0] = 0x1a;
        word(call, call.sp() + 0xc8) = r[3].uw[0];
        r[2].ud[0] = 0x1c;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x44);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        word(call, call.sp() + 0xb4) = r[16].uw[0];
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        r[2].ud[0] = 0x1b;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[4].ud[0] = sx(w.perBrdTexture);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = r[17];
        if (call.callGuest(8, 0x22cf20, 0x23147c)) // DrawMenu2DSprite
            return;
    L23147c:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2955e0;
        r[8].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[5].ud[0] = sx(r[20].uw[0] + 0x55);
        r[6].ud[0] = sx(r[19].uw[0] + 0x8);
        r[4] = r[18];
        r[7].ud[0] = sx(w.perBrdTexture);
        r[9] = {};
        r[10] = r[17];
        if (call.callGuest(8, 0x217dc0, 0x2314b0)) // DrawMenuNumber
            return;
    L2314b0:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x231360, 0x2313d8, 0x23142c, 0x23147c, 0x2314b0);

    // GetMainMenuRightHelpWinLangOffset(float &, float &, float &, float &): it calls GetMenuLangFlag.
    DC_ROUTINE(0x22e310, "GetMainMenuRightHelpWinLangOffset__FRfRfRfRf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x22e348: goto L22e348;
        case 0x22e36c: goto L22e36c;
        default: break;
        }
        call.open(0xc0, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x2954f0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[3].ud[0] = 7;
    L22e348:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x22e348))
                return;
            goto L22e348;
        }
        if (call.callGuest(8, 0x22ba00, 0x22e36c)) // GetMenuLangFlag
            return;
    L22e36c:
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x50);
        word(call, r[19].uw[0]) = f[0];
        f[0] = word(call, r[2].uw[0] + 0x54);
        word(call, r[18].uw[0]) = f[0];
        f[0] = word(call, r[2].uw[0] + 0x58);
        word(call, r[17].uw[0]) = f[0];
        f[0] = word(call, r[2].uw[0] + 0x5c);
        word(call, r[16].uw[0]) = f[0];
        r[2] = {};
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x22e310, 0x22e348, 0x22e36c);

    // GetMainMenuRightHelpMsgLangOffset(int &, int &): it calls GetMenuLangFlag.
    DC_ROUTINE(0x22e3c0, "GetMainMenuRightHelpMsgLangOffset__FRiRi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e404: goto L22e404;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x295560;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = dword(call, r[2].uw[0]);
        f[0] = helpMsgLangOffsets(call.ram).offsets45;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(helpMsgLangOffsets(call.ram).offsets6));
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x22ba00, 0x22e404)) // GetMenuLangFlag
            return;
    L22e404:
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x30)));
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x31)));
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22e3c0, 0x22e404);

    // InitHaveData(IHAVEITEM *): it calls memset.
    DC_ROUTINE(0x22e440, "InitHaveData__FP9IHAVEITEM", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22e458: goto L22e458;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = 0x14;
        if (call.callGuest(8, 0x103568, 0x22e458)) // memset
            return;
    L22e458:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22e440, 0x22e458);

    // InitHaveWep(WEAPON_HAVE *): it calls memset.
    DC_ROUTINE(0x22e470, "InitHaveWep__FP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e490: goto L22e490;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x103568, 0x22e490)) // memset
            return;
    L22e490:
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x22e470, 0x22e490);

    // InitHaveAttach(ATTACH_LIST *): it calls memset.
    DC_ROUTINE(0x22e4b0, "InitHaveAttach__FP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22e4c8: goto L22e4c8;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = {};
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x103568, 0x22e4c8)) // memset
            return;
    L22e4c8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22e4b0, 0x22e4c8);

    // MenuDataSwap(short *, short *): a leaf (no calls).
    DC_ROUTINE(0x22e4e0, "MenuDataSwap__FPsPs", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[4].ud[0] != 0)
        {
            if (r[5].ud[0] != 0)
                goto L22e4f8;
        }
        goto L22e508;
    L22e4f8:
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
    L22e508:
        return;
    }

    // MenuDataSwap(int *, int *): a leaf (no calls).
    DC_ROUTINE(0x22e510, "MenuDataSwap__FPiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[4].ud[0] != 0)
        {
            if (r[5].ud[0] != 0)
                goto L22e528;
        }
        goto L22e538;
    L22e528:
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        word(call, r[4].uw[0]) = r[3].uw[0];
        word(call, r[5].uw[0]) = r[6].uw[0];
    L22e538:
        return;
    }

    // MenuDataSwap(WEAPON_HAVE *, WEAPON_HAVE *): it calls memcpy.
    DC_ROUTINE(0x22e540, "MenuDataSwap__FP11WEAPON_HAVEP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e584: goto L22e584;
        case 0x22e598: goto L22e598;
        case 0x22e5ac: goto L22e5ac;
        default: break;
        }
        call.open(0x130, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (r[17].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
                goto L22e570;
        }
        goto L22e5ac;
    L22e570:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17];
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x22e584)) // memcpy
            return;
    L22e584:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x22e598)) // memcpy
            return;
    L22e598:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x22e5ac)) // memcpy
            return;
    L22e5ac:
        goto out;
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x22e540, 0x22e584, 0x22e598, 0x22e5ac);

    // MenuDataSwap(ATTACH_LIST *, ATTACH_LIST *): it calls memcpy.
    DC_ROUTINE(0x22e5d0, "MenuDataSwap__FP11ATTACH_LISTP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22e614: goto L22e614;
        case 0x22e628: goto L22e628;
        case 0x22e63c: goto L22e63c;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (r[17].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
                goto L22e600;
        }
        goto L22e63c;
    L22e600:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x22e614)) // memcpy
            return;
    L22e614:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x22e628)) // memcpy
            return;
    L22e628:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x22e63c)) // memcpy
            return;
    L22e63c:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x22e5d0, 0x22e614, 0x22e628, 0x22e63c);

    // SetMenuTrushMark(ITEM_PACK *): a leaf (no calls).
    DC_ROUTINE(0x22e660, "SetMenuTrushMark__FP9ITEM_PACK", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x22e670: goto L22e670;
        case 0x22e6a0: goto L22e6a0;
        default: break;
        }
        r[6] = {};
        r[5] = {};
        goto L22e684;
    L22e670:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L22e684:
        r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22e670))
                return;
            goto L22e670;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[7].ud[0] = sx(r[3].uw[0] - 0x1);
        goto L22e6f4;
    L22e6a0:
        r[3].ud[0] = sx(r[7].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xe)));
        r[1].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (sd(r[6].ud[0]) > 0)
            {
                r[5].ud[0] = 1;
                r[3].ud[0] = 0x1db0000;
                r[3].ud[0] = 0x1da9010;
                r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] - 0x1);
                goto L22e6f0;
            }
        }
        r[3].ud[0] = 0x1db0000;
        r[3].ud[0] = 0x1da9010;
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
    L22e6f0:
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
    L22e6f4:
        if (sd(r[7].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x22e6a0))
                return;
            goto L22e6a0;
        }
        return;
    }
    DC_RESUMES(0x22e660, 0x22e670, 0x22e6a0);

    // DeleteMenuTrushMark(): it calls memset.
    DC_ROUTINE(0x22e710, "DeleteMenuTrushMark__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22e730: goto L22e730;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da9010;
        r[5] = {};
        r[6].ud[0] = 0x64;
        if (call.callGuest(8, 0x103568, 0x22e730)) // memset
            return;
    L22e730:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22e710, 0x22e730);

    // PersonalBoardKey(): it calls BoardModeChangeKey, PersonalBoardLimmitCheck, PersonalBoardKeySub.
    DC_ROUTINE(0x22ef60, "PersonalBoardKey__Fv", calls, v0)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x22ef70: goto L22ef70;
        case 0x22ef78: goto L22ef78;
        case 0x22ef80: goto L22ef80;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x22e9b0, 0x22ef70)) // BoardModeChangeKey
            return;
    L22ef70:
        if (call.callGuest(8, 0x22eae0, 0x22ef78)) // PersonalBoardLimmitCheck
            return;
    L22ef78:
        if (call.callGuest(8, 0x22ec80, 0x22ef80)) // PersonalBoardKeySub
            return;
    L22ef80:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x22ef60, 0x22ef70, 0x22ef78, 0x22ef80);

    // PersonalBoardDrawWaku(int, int, CTexture *, int): it calls DrawMenu2DSprite.
    DC_ROUTINE(0x22ffc0, "PersonalBoardDrawWaku__FiiP8CTexturei", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x23002c: goto L23002c;
        case 0x230078: goto L230078;
        case 0x2300c8: goto L2300c8;
        case 0x23011c: goto L23011c;
        default: break;
        }
        call.open(0xd0, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        word(call, call.sp() + 0x60) = 0;
        word(call, call.sp() + 0x64) = 0;
        r[3].ud[0] = 0x14;
        word(call, call.sp() + 0x68) = r[3].uw[0];
        r[2].ud[0] = 0xc0;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        word(call, call.sp() + 0x50) = r[19].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x1);
        word(call, call.sp() + 0x54) = r[2].uw[0];
        word(call, call.sp() + 0x58) = r[3].uw[0];
        r[2].ud[0] = 0xbf;
        word(call, call.sp() + 0x5c) = r[2].uw[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x22cf20, 0x23002c)) // DrawMenu2DSprite
            return;
    L23002c:
        r[2].ud[0] = 0x14;
        word(call, call.sp() + 0x80) = r[2].uw[0];
        word(call, call.sp() + 0x84) = 0;
        r[3].ud[0] = 0xc8;
        word(call, call.sp() + 0x88) = r[3].uw[0];
        word(call, call.sp() + 0x8c) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x14);
        word(call, call.sp() + 0x70) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x1);
        word(call, call.sp() + 0x74) = r[2].uw[0];
        word(call, call.sp() + 0x78) = r[3].uw[0];
        r[2].ud[0] = 0x13;
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x230078)) // DrawMenu2DSprite
            return;
    L230078:
        r[2].ud[0] = 0xdc;
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        word(call, call.sp() + 0xa4) = 0;
        r[3].ud[0] = 0x24;
        word(call, call.sp() + 0xa8) = r[3].uw[0];
        r[2].ud[0] = 0xc0;
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0xdc);
        word(call, call.sp() + 0x90) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x1);
        word(call, call.sp() + 0x94) = r[2].uw[0];
        word(call, call.sp() + 0x98) = r[3].uw[0];
        r[2].ud[0] = 0xbf;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2300c8)) // DrawMenu2DSprite
            return;
    L2300c8:
        r[2].ud[0] = 0x14;
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = 0xa0;
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        r[3].ud[0] = 0xc8;
        word(call, call.sp() + 0xc8) = r[3].uw[0];
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x14);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0xa1);
        word(call, call.sp() + 0xb4) = r[2].uw[0];
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        r[2].ud[0] = 0x1f;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x23011c)) // DrawMenu2DSprite
            return;
    L23011c:
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x22ffc0, 0x23002c, 0x230078, 0x2300c8, 0x23011c);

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
        word(call, call.sp()) = f[20];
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
        r[2].ud[0] = 0x43e40000;
        f[1] = r[2].uw[0];
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x2307bc)) // fptosi
            return;
    L2307bc:
        r[18] = r[2];
        r[3].ud[0] = 0x42e40000;
        f[1] = r[3].uw[0];
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2307e8;
        }
        r[18].ud[0] = 0x69;
    L2307e8:
        r[2].ud[0] = 0xae;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[2].ud[0] = 0x14;
        r[19].ud[0] = sx(call.sp() + 0xb4);
        word(call, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 8;
        word(call, call.sp() + 0xb8) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[2].ud[0] = 0x42e40000;
        f[1] = r[2].uw[0];
        if (sd(r[22].ud[0]) >= 0)
        {
            f[0] = r[22].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[22].uw[0] >> 1);
            r[2].ud[0] = r[22].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(r[30].uw[0] + 0x16);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[20] = bozo::fadd(call.ctx, f[0], f[1]);
        f[2] = word(call, r[23].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[20], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[20] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, r[23].uw[0]) = f[20];
        word(call, call.sp() + 0xc0) = r[16].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x2308a4)) // fptosi
            return;
    L2308a4:
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        r[2].ud[0] = 8;
        word(call, call.sp() + 0xc8) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x2308d0)) // DrawMenu2DSprite
            return;
    L2308d0:
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
        word(call, r[19].uw[0]) = r[2].uw[0];
        word(call, call.sp() + 0xd0) = r[16].uw[0];
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fadd(call.ctx, f[0], f[20]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x2308fc)) // fptosi
            return;
    L2308fc:
        word(call, call.sp() + 0xd4) = r[2].uw[0];
        r[2].ud[0] = 8;
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x1);
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x230928)) // DrawMenu2DSprite
            return;
    L230928:
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
        word(call, r[19].uw[0]) = r[2].uw[0];
        word(call, call.sp() + 0xe0) = r[16].uw[0];
        f[0] = r[18].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x230950)) // fptosi
            return;
    L230950:
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        r[2].ud[0] = 8;
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0xec) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x23097c)) // DrawMenu2DSprite
            return;
    L23097c:
        f[20] = word(call, call.sp());
        goto out;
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
        word(call, call.sp() + 0xbc) = r[5].uw[0];
        r[12] = r[6];
        r[11] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[20] = r[10];
        r[4].ud[0] = sx(word(call, call.sp() + 0xbc));
        r[3].ud[0] = sx(r[12].uw[0] - 0x27);
        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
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
            r[2].ud[0] = 0x14;
            word(call, call.sp() + 0xe0) = r[2].uw[0];
            r[2].ud[0] = 0x28;
            word(call, call.sp() + 0xe4) = r[2].uw[0];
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
            byte(call, r[30].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[23].ud[0] = sx(call.sp() + 0xe9);
            byte(call, r[23].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
            r[21].ud[0] = sx(call.sp() + 0xee);
            byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            r[22].ud[0] = sx(call.sp() + 0xed);
            byte(call, r[22].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            byte(call, call.sp() + 0xec) = static_cast<uint8_t>(r[3].uw[0]);
            byte(call, call.sp() + 0xef) = static_cast<uint8_t>(r[20].uw[0]);
            byte(call, call.sp() + 0xeb) = static_cast<uint8_t>(r[20].uw[0]);
            r[20] = {};
            goto L230d80;
        L230ce8:
            r[4].ud[0] = sx(word(call, call.sp() + 0xe4));
            r[3].ud[0] = sx(word(call, call.sp() + 0xe0));
            r[2].ud[0] = 0x20;
            word(call, call.sp() + 0xd0) = r[2].uw[0];
            word(call, call.sp() + 0xd4) = r[3].uw[0];
            r[2].ud[0] = 0x28;
            word(call, call.sp() + 0xd8) = r[2].uw[0];
            word(call, call.sp() + 0xdc) = r[4].uw[0];
            r[3].ud[0] = sx(word(call, call.sp() + 0xbc));
            word(call, call.sp() + 0xc0) = r[18].uw[0];
            word(call, call.sp() + 0xc4) = r[3].uw[0];
            word(call, call.sp() + 0xc8) = r[2].uw[0];
            word(call, call.sp() + 0xcc) = r[4].uw[0];
            if (call.callGuest(8, 0x12e280, 0x230d24)) // GetVif1Packet
                return;
        L230d24:
            r[3].ud[0] = 1;
            dword(call, call.sp()) = r[3].ud[0];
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
            r[3].ud[0] = byte(call, call.sp() + 0xec);
            byte(call, r[30].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            byte(call, r[23].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            byte(call, call.sp() + 0xe8) = static_cast<uint8_t>(r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
            byte(call, r[21].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            byte(call, r[22].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            byte(call, call.sp() + 0xec) = static_cast<uint8_t>(r[3].uw[0]);
            r[19].ud[0] = sx(r[19].uw[0] - 0x1);
            r[18].ud[0] = sx(r[18].uw[0] + 0x28);
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L230d80:
            r[3].ud[0] = sd(r[20].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x230ce8))
                    return;
                goto L230ce8;
            }
        }
        goto out;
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
        word(call, call.sp() + 0xc0) = r[6].uw[0];
        r[21] = r[8];
        r[20] = r[9];
        word(call, call.sp() + 0xbc) = r[10].uw[0];
        r[19] = r[11];
        r[16] = r[7];
        r[17] = {};
        goto L231018;
    L230e14:
        r[4].ud[0] = sx(word(call, call.sp() + 0xc0));
        r[5] = r[16];
        r[6] = r[21];
        r[7] = r[20];
        r[8].ud[0] = 5;
        r[9].ud[0] = sx(word(call, call.sp() + 0xbc));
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
            r[3].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[30].ud[0] = sx(r[3].uw[0] - 0x4);
            r[3].ud[0] = sx(r[16].uw[0] - 0x8);
            word(call, call.sp() + 0xfc) = r[3].uw[0];
            r[3].ud[0] = 0x3c;
            word(call, call.sp() + 0x100) = r[3].uw[0];
            r[3].ud[0] = 0x10;
            word(call, call.sp() + 0x104) = r[3].uw[0];
            r[4].ud[0] = sx(word(call, call.sp() + 0xfc));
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
                    r[3].ud[0] = sx(call.sp() + 0x10a);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0x109);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    byte(call, call.sp() + 0x108) = static_cast<uint8_t>(r[4].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] - r[18].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0x10e);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0x10d);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    byte(call, call.sp() + 0x10c) = static_cast<uint8_t>(r[4].uw[0]);
                    byte(call, call.sp() + 0x10f) = static_cast<uint8_t>(r[19].uw[0]);
                    byte(call, call.sp() + 0x10b) = static_cast<uint8_t>(r[19].uw[0]);
                    r[23] = {};
                    goto L230ff8;
                L230f50:
                    r[4].ud[0] = sx(word(call, call.sp() + 0x104));
                    r[3].ud[0] = sx(word(call, call.sp() + 0x100));
                    r[2].ud[0] = 0x20;
                    word(call, call.sp() + 0xe0) = r[2].uw[0];
                    word(call, call.sp() + 0xe4) = r[3].uw[0];
                    r[2].ud[0] = 0x28;
                    word(call, call.sp() + 0xe8) = r[2].uw[0];
                    word(call, call.sp() + 0xec) = r[4].uw[0];
                    r[3].ud[0] = sx(word(call, call.sp() + 0xfc));
                    word(call, call.sp() + 0xd0) = r[30].uw[0];
                    word(call, call.sp() + 0xd4) = r[3].uw[0];
                    word(call, call.sp() + 0xd8) = r[2].uw[0];
                    word(call, call.sp() + 0xdc) = r[4].uw[0];
                    if (call.callGuest(8, 0x12e280, 0x230f8c)) // GetVif1Packet
                        return;
                L230f8c:
                    r[3].ud[0] = 1;
                    dword(call, call.sp()) = r[3].ud[0];
                    r[4] = r[2];
                    r[5].ud[0] = sx(word(call, call.sp() + 0xbc));
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    r[7].ud[0] = sx(call.sp() + 0xe0);
                    r[8].ud[0] = sx(call.sp() + 0x108);
                    r[9].ud[0] = sx(call.sp() + 0x10c);
                    r[10] = r[8];
                    r[11] = r[9];
                    if (call.callGuest(8, 0x15c980, 0x230fbc)) // set2DSprite
                        return;
                L230fbc:
                    r[4].ud[0] = byte(call, call.sp() + 0x10c);
                    r[3].ud[0] = sx(call.sp() + 0x10a);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0x109);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    byte(call, call.sp() + 0x108) = static_cast<uint8_t>(r[4].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] - r[18].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0x10e);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0x10d);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    byte(call, call.sp() + 0x10c) = static_cast<uint8_t>(r[4].uw[0]);
                    r[18].ud[0] = sx(r[18].uw[0] - 0x1);
                    r[30].ud[0] = sx(r[30].uw[0] + 0x28);
                    r[23].ud[0] = sx(r[23].uw[0] + 0x1);
                L230ff8:
                    r[3].ud[0] = sd(r[23].ud[0]) < 5 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x230f50))
                            return;
                        goto L230f50;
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
        goto out;
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x230dc0, 0x230e38, 0x230f08, 0x230f8c, 0x230fbc, 0x230f50, 0x230e14);
}
