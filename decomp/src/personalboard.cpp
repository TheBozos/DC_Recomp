// The menus' tab row (PersonalBoardTagDraw), by the menu's kind (gp - 0x6858's word): the characters' (0) or the
// weapons' (1, the unchosen tabs at half alpha) tabs, the two unchosen behind (perbrd's 48-pixel rows), the chosen one
// in front with its name (0x295570's offsets by the language) unless a fourth argument offsets it; or (2) the villages'
// tabs on "viltag": up to seven tabs right of the chosen one, wrapping past the last village (GetAtoraMaxVillage) to
// the left, the chosen one ending the row in front of a bar, then "vilname"'s strip for the chosen village. "viltag"
// and "vilname" left guest RAM (world.h: atoraVilTag, atoraVilName). GS use, reported plainly: the behind tabs go out
// through GetVif1Packet's packet to set2DSprite (the port's 2D sprites run them natively). The menus' icon grids
// (CommonIconDraw): items, weapons, the board's entries or the atora parts, five to a row; the weapon icons' texture
// left guest RAM (world.h: weaponIconTexture).
#include "dc/decomp/routine.h"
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
        r[3].ud[0] = sx(gpWord(call, -0x6858));
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto villageTabs;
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
        if (r[21].ud[0] == r[17].ud[0])
            goto tabDrawn;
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
            bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[4]);
            call.ctx->fu[3] = word(call, r[2].uw[0] + 0x10);
            r[2].ud[0] = *Ptr<uint8_t>{call.ram, r[2].uw[0] + 0x14};
            bozo::store128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[4]);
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
    villageTabs:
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
        if (r[2].ud[0] == 0)
            goto villageTab;
        r[3].ud[0] = 0x100;
        rect(0x1b0, 0, 0x90, 0x100, 0x14);
        rect(0x1a0, r[20].uw[0], r[19].uw[0] - 0x12, 0x100, 0x13);
        r[2].ud[0] = 0x13;
        if (sprite(w.atoraVilTag, 0x1a0, 0x1b0, 0x2305b8))
            return;
    barDrawn:
        r[2].ud[0] = 0x80;
        local(0xa0) = 0x80;
    villageTab:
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
        if (r[2].ud[0] != 0)
            goto name;
        r[2].ud[0] = sx(local(0xc0) + 1);
        local(0xc0) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xc0));
        r[1].ud[0] = sd(r[2].ud[0]) < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto name;
    villagesTest:
        if (r[23].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2304d4))
                return;
            goto village;
        }
    name:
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
        constexpr int16_t kBoard = -0x6858, kBlock = -0x6b0c, kWeapons = -0x6860;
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
        switch (target)
        {
        case 0x22fc70: goto items;
        case 0x22fd64: goto weapons;
        case 0x22fb44: goto board;
        case 0x22ff08: goto parts;
        default: break;
        }
        call.callGuest(8, target, 0);
        return;

    board:
        // 2: the board's entries; its texture block reloaded (its kind 1) or the weapon icons.
        r[2].ud[0] = sx(gpWord(call, kBoard));
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto boardIcons;
        r[4].ud[0] = sx(gpWord(call, kBlock));
        if (call.callGuest(8, kReload, 0x22fb64)) // MenuTextureReload
            return;
    boardReady:
        goto boardGrid;
    boardIcons:
        if (weaponIcons(0x22fb88))
            return;
    boardTexture:
        r[18] = r[2];
        if (r[18].ud[0] == 0)
            goto boardGrid;
        r[4].ud[0] = shalf(r[18].uw[0]);
        if (call.callGuest(8, kReload, 0x22fba0))
            return;
    boardReloaded:
        w.weaponIconTexture = r[18].uw[0];
    boardGrid:
        r[16].ud[0] = sx(r[19].uw[0] + 2);
        r[3].ud[0] = sx(gpWord(call, kBoard));
        r[23].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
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
        r[3].ud[0] = sx(gpWord(call, kBoard));
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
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
        r[2].ud[0] = sx(gpWord(call, kWeapons));
        r[2].ud[0] = sx(r[2].uw[0] + 0x450c);
        local(0xd0) = r[2].uw[0];
        if (weaponIcons(0x22fd90))
            return;
    weaponTexture:
        r[18] = r[2];
        if (r[18].ud[0] == 0)
            goto weaponGrid;
        r[4].ud[0] = shalf(r[18].uw[0]);
        if (call.callGuest(8, kReload, 0x22fda8))
            return;
    weaponReloaded:
        w.weaponIconTexture = r[18].uw[0];
    weaponGrid:
        r[16].ud[0] = sx(local(0xa0));
        r[3].ud[0] = sx(gpWord(call, kWeapons));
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
        r[2].ud[0] = sx(gpWord(call, kWeapons));
        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sbyte(call, r[2].uw[0] + 0x4340);
        r[3].ud[0] = sx(r[3].uw[0] + 1);
        r[2].ud[0] = sx(local(0xb0));
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0 || sd(r[4].ud[0]) < 0 || r[23].ud[0] != r[4].ud[0])
            goto weaponIcon;
        // The character's equipped weapon: its mark (DrawNowEquipWeaponMark), then the icons' texture again.
        r[4].ud[0] = sx(r[16].uw[0] - 2);
        r[5].ud[0] = sx(r[17].uw[0] - 4);
        r[6].ud[0] = sx(r[21].uw[0] + 1);
        r[7] = r[20];
        r[8] = r[22];
        if (call.callGuest(8, 0x22f9d0, 0x22fe58)) // DrawNowEquipWeaponMark
            return;
    weaponEquipped:
        if (r[18].ud[0] == 0)
            goto weaponIcon;
        r[4].ud[0] = shalf(r[18].uw[0]);
        if (call.callGuest(8, kReload, 0x22fe6c))
            return;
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
                    r[4].ud[0] = sx(gpWord(call, kWeapons));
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
        r[2].ud[0] = sx(gpWord(call, kBoard));
        r[3].ud[0] = sx(r[19].uw[0] << 1);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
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
}
