// The item shop's work lists (ItemShopMemoryAlloc): from the shop's allocator (0x1D900B0) the flags of the shop's
// 30 goods (gp - 0x6B70) and of the bag's 100 items, 60 weapons (ten per character) and 40 attachments (gp - 0x6B6C,
// - 0x6B68, - 0x6B64), all cleared, then two lists of 30 goods of 0xFC bytes each (a kind, then the item's data):
// the shop's (gp - 0x6B60, cleared) and a holding list. ShopCancelGoodReturn2 undoes a deal: the bag's goods marked
// to sell (1) move into the holding list and leave the bag, the shop's goods marked bought (2) go back into the bag
// where GetBoardSpace finds room (their kind's flag set to 2), and the held goods fill the shop's free slots (marked
// 1). The holding list's pointer left guest RAM for the native world (world.h: itemShopHeld).
#include "dc/decomp/routine.h"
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, a))));
        }

        constexpr int16_t kParty = -0x6b7c, kShopFlags = -0x6b70, kItemFlags = -0x6b6c, kWeaponFlags = -0x6b68,
                          kAttachFlags = -0x6b64, kShopList = -0x6b60;
        constexpr uint32_t kMemcpy = 0x1033b0, kMemset = 0x103568;
    }

    // void ItemShopMemoryAlloc().
    DC_ROUTINE(0x1edbf0, "ItemShopMemoryAlloc__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        // CDataAlloc2<1>::Alloc(the shop's allocator, size).
        const auto alloc = [&](uint32_t size, uint32_t ret) {
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(0x1d900b0);
            r[5].ud[0] = size;
            return call.callGuest(8, 0x1278a0, ret);
        };
        const auto clear = [&](uint32_t at, uint32_t size, uint32_t ret) {
            r[4].ud[0] = sx(at);
            r[5] = {};
            r[6].ud[0] = size;
            return call.callGuest(8, kMemset, ret);
        };
        switch (call.from)
        {
        case 0x1edc0c: goto shopFlags;
        case 0x1edc24: goto itemFlags;
        case 0x1edc3c: goto weaponFlags;
        case 0x1edc54: goto attachFlags;
        case 0x1edc6c: goto clear1;
        case 0x1edc80: goto clear2;
        case 0x1edc94: goto clear3;
        case 0x1edca8: goto clear4;
        case 0x1edcbc: goto shopList;
        case 0x1edcd4: goto shopCleared;
        case 0x1edce8: goto held;
        default: break;
        }
        call.open(0x10, saves);
        if (alloc(0x78, 0x1edc0c))
            return;
    shopFlags:
        gpWord(call, kShopFlags) = r[2].uw[0];
        if (alloc(0x190, 0x1edc24))
            return;
    itemFlags:
        gpWord(call, kItemFlags) = r[2].uw[0];
        if (alloc(0xf0, 0x1edc3c))
            return;
    weaponFlags:
        gpWord(call, kWeaponFlags) = r[2].uw[0];
        if (alloc(0xa0, 0x1edc54))
            return;
    attachFlags:
        gpWord(call, kAttachFlags) = r[2].uw[0];
        if (clear(gpWord(call, kShopFlags), 0x78, 0x1edc6c))
            return;
    clear1:
        if (clear(gpWord(call, kItemFlags), 0x190, 0x1edc80))
            return;
    clear2:
        if (clear(gpWord(call, kWeaponFlags), 0xf0, 0x1edc94))
            return;
    clear3:
        if (clear(gpWord(call, kAttachFlags), 0xa0, 0x1edca8))
            return;
    clear4:
        if (alloc(0x1d88, 0x1edcbc))
            return;
    shopList:
        gpWord(call, kShopList) = r[2].uw[0];
        if (clear(gpWord(call, kShopList), 0x1d88, 0x1edcd4))
            return;
    shopCleared:
        if (alloc(0x1d88, 0x1edce8))
            return;
    held:
        world().itemShopHeld = r[2].uw[0];
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1edbf0, 0x1edc0c, 0x1edc24, 0x1edc3c, 0x1edc54, 0x1edc6c, 0x1edc80, 0x1edc94, 0x1edca8, 0x1edcbc,
               0x1edcd4, 0x1edce8);

    // void ShopCancelGoodReturn2(): s0 the held goods (from -1), s6 the bag's attachments (party + 0x84FC), sp + 0xA0
    // the bag's items (party + 0x4360, ids at + 0xE and counts at + 0xDC, halves), sp + 0xBC GetBoardSpace's kind.
    DC_ROUTINE(0x1ecf90, "ShopCancelGoodReturn2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto entry = [&](uint64_t i) { return sx(static_cast<uint32_t>(i) * 0xfc); }; // a 0xFC-byte good
        // The weapon r18 / 10's (a character's 0xAA8 bytes) r18 % 10th (0xF8 bytes) at party + 0x450C, into s1.
        const auto weapon = [&](int n) {
            r[n].ud[0] = 10;
            bozo::div(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[n].uw[0]);
            r[4].ud[0] = call.ctx->lo;
            r[n].ud[0] = 10;
            bozo::div(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[n].uw[0]);
            r[5].ud[0] = call.ctx->hi;
            const int m = n == 3 ? 6 : 3;
            r[m].ud[0] = sx(gpWord(call, kParty));
            r[n].ud[0] = 0xaa8;
            r[n].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[n].uw[0]);
            r[n].ud[0] = sx(r[m].uw[0] + r[n].uw[0]);
            const int k = n == 3 ? 4 : 3;
            r[k].ud[0] = sx(r[n].uw[0] + 0x450c);
            r[n].ud[0] = sx(r[5].uw[0] * 0xf8);
            r[17].ud[0] = sx(r[k].uw[0] + r[n].uw[0]);
        };
        switch (call.from)
        {
        case 0x1ecfe4: goto item;
        case 0x1ed06c: goto weaponSold;
        case 0x1ed120: goto weaponCopied;
        case 0x1ed12c: goto weaponCleared;
        case 0x1ed154: goto attach;
        case 0x1ed1bc: goto attachCopied;
        case 0x1ed1c8: goto attachCleared;
        case 0x1ed1f0: goto bought;
        case 0x1ed240: goto space;
        case 0x1ed310: goto weaponBacked;
        case 0x1ed344: goto attachBacked;
        case 0x1ed378: goto boughtCleared;
        case 0x1ed3a4: goto fill;
        case 0x1ed410: goto filled;
        default: break;
        }
        call.open(0xc0, saves);
        r[16].ud[0] = sx(0xffffffff);
        local(0xbc) = r[16].uw[0];
        r[3].ud[0] = sx(gpWord(call, kParty));
        r[22].ud[0] = sx(r[3].uw[0] + 0x504);
        r[22].ud[0] = sx(r[22].uw[0] + 0x7ff8);
        r[3].ud[0] = sx(r[3].uw[0] + 0x4360);
        local(0xa0) = r[3].uw[0];
        r[6] = {};
        goto itemsTest;
    item:
        r[8].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(gpWord(call, kItemFlags) + r[8].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[4].ud[0] = sx(r[6].uw[0] << 1);
            r[3].ud[0] = sx(local(0xa0));
            r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = shalf(call, r[5].uw[0] + 0xe);
            r[7].ud[0] = entry(r[16].ud[0]);
            r[3].ud[0] = sx(w.itemShopHeld + r[7].uw[0]);
            half(call, r[3].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
            r[4].ud[0] = shalf(call, r[5].uw[0] + 0xdc);
            r[3].ud[0] = sx(r[7].uw[0] + w.itemShopHeld);
            word(call, r[3].uw[0] + 4) = r[4].uw[0];
            half(call, r[5].uw[0] + 0xe) = 0;
            half(call, r[5].uw[0] + 0xdc) = 0;
            r[3].ud[0] = sx(gpWord(call, kItemFlags) + r[8].uw[0]);
            word(call, r[3].uw[0]) = 0;
        }
        r[6].ud[0] = sx(r[6].uw[0] + 1);
    itemsTest:
        r[3].ud[0] = sd(r[6].ud[0]) < 100 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ecfe4))
                return;
            goto item;
        }
        r[18] = {};
        goto weaponsTest;
    weaponSold:
        r[19].ud[0] = sx(r[18].uw[0] << 2);
        r[3].ud[0] = sx(gpWord(call, kWeaponFlags) + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto weaponNext;
        weapon(3);
        r[4].ud[0] = shalf(call, r[17].uw[0]);
        r[3].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto weaponNext;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[2].ud[0] = sx(r[16].uw[0] * 63);
        r[3].ud[0] = entry(r[16].ud[0]);
        r[2].ud[0] = sx(w.itemShopHeld + r[3].uw[0]);
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 4);
        r[5] = r[17];
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, kMemcpy, 0x1ed120))
            return;
    weaponCopied:
        r[4] = r[17];
        if (call.callGuest(8, 0x22e470, 0x1ed12c)) // InitHaveWep
            return;
    weaponCleared:
        r[3].ud[0] = sx(gpWord(call, kWeaponFlags) + r[19].uw[0]);
        word(call, r[3].uw[0]) = 0;
    weaponNext:
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    weaponsTest:
        r[3].ud[0] = sd(r[18].ud[0]) < 60 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ed06c))
                return;
            goto weaponSold;
        }
        r[17] = {};
        goto attachesTest;
    attach:
        r[19].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(gpWord(call, kAttachFlags) + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0] || r[22].ud[0] == 0)
            goto attachNext;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[2].ud[0] = sx(r[17].uw[0] << 5);
        r[18].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[3].ud[0] = shalf(call, r[18].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] * 63);
        r[4].ud[0] = entry(r[16].ud[0]);
        r[2].ud[0] = sx(w.itemShopHeld + r[4].uw[0]);
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 4);
        r[5] = r[18];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, kMemcpy, 0x1ed1bc))
            return;
    attachCopied:
        r[4] = r[18];
        if (call.callGuest(8, 0x22e4b0, 0x1ed1c8)) // InitHaveAttach
            return;
    attachCleared:
        r[3].ud[0] = sx(gpWord(call, kAttachFlags) + r[19].uw[0]);
        word(call, r[3].uw[0]) = 0;
    attachNext:
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    attachesTest:
        r[3].ud[0] = sd(r[17].ud[0]) < 40 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ed154))
                return;
            goto attach;
        }
        r[19] = {};
        goto boughtTest;
    bought:
        r[30].ud[0] = sx(r[19].uw[0] << 2);
        r[3].ud[0] = sx(gpWord(call, kShopFlags) + r[30].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
            goto boughtNext;
        r[3].ud[0] = sx(r[19].uw[0] * 63);
        r[21].ud[0] = entry(r[19].ud[0]);
        r[3].ud[0] = sx(gpWord(call, kShopList) + r[21].uw[0]);
        r[20].ud[0] = shalf(call, r[3].uw[0]);
        r[3].ud[0] = sd(r[20].ud[0]) < 81 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto boughtNext;
        r[4] = r[20];
        r[5].ud[0] = sx(call.sp() + 0xbc);
        if (call.callGuest(8, 0x2315c0, 0x1ed240)) // GetBoardSpace
            return;
    space:
        r[18] = r[2];
        if (sd(r[18].ud[0]) < 0)
            goto boughtNext;
        r[3].ud[0] = sx(local(0xbc));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto attachBack;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto weaponBack;
        if (r[3].ud[0] != 0)
            goto boughtClear;
        r[3].ud[0] = sx(r[18].uw[0] << 1);
        r[2].ud[0] = sx(local(0xa0));
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        half(call, r[3].uw[0] + 0xe) = static_cast<uint16_t>(r[20].uw[0]);
        r[2].ud[0] = sx(r[21].uw[0] + gpWord(call, kShopList));
        r[2].ud[0] = shalf(call, r[2].uw[0] + 4);
        half(call, r[3].uw[0] + 0xdc) = static_cast<uint16_t>(r[2].uw[0]);
        r[23].ud[0] = sx(gpWord(call, kItemFlags));
        goto boughtClear;
    weaponBack:
        weapon(2);
        r[2].ud[0] = sx(gpWord(call, kShopList) + r[21].uw[0]);
        r[4] = r[17];
        r[5].ud[0] = sx(r[2].uw[0] + 4);
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, kMemcpy, 0x1ed310))
            return;
    weaponBacked:
        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
        r[23].ud[0] = sx(gpWord(call, kWeaponFlags));
        goto boughtClear;
    attachBack:
        r[2].ud[0] = sx(r[18].uw[0] << 5);
        r[17].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(gpWord(call, kShopList) + r[21].uw[0]);
        r[4] = r[17];
        r[5].ud[0] = sx(r[2].uw[0] + 4);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, kMemcpy, 0x1ed344))
            return;
    attachBacked:
        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
        r[23].ud[0] = sx(gpWord(call, kAttachFlags));
    boughtClear:
        r[3].ud[0] = 2;
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(gpWord(call, kShopList));
        r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[5] = {};
        r[6].ud[0] = 0xfc;
        if (call.callGuest(8, kMemset, 0x1ed378))
            return;
    boughtCleared:
        r[3].ud[0] = sx(gpWord(call, kShopFlags) + r[30].uw[0]);
        word(call, r[3].uw[0]) = 0;
    boughtNext:
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    boughtTest:
        r[3].ud[0] = sd(r[19].ud[0]) < 30 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ed1f0))
                return;
            goto bought;
        }
        r[17] = {};
        r[18] = {};
        goto fillTest;
    fill:
        r[3].ud[0] = sx(r[18].uw[0] * 63);
        r[19].ud[0] = entry(r[18].ud[0]);
        r[3].ud[0] = sx(gpWord(call, kShopList) + r[19].uw[0]);
        r[3].ud[0] = shalf(call, r[3].uw[0]);
        r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto fillNext;
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        r[4].ud[0] = 1;
        r[3].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(gpWord(call, kShopFlags) + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[2].ud[0] = sx(gpWord(call, kShopList));
        r[4].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] * 63);
        r[20].ud[0] = entry(r[17].ud[0]);
        r[2].ud[0] = sx(w.itemShopHeld);
        r[5].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[6].ud[0] = 0xfc;
        if (call.callGuest(8, kMemcpy, 0x1ed410))
            return;
    filled:
        r[3].ud[0] = sx(w.itemShopHeld + r[20].uw[0]);
        r[4].ud[0] = shalf(call, r[3].uw[0]);
        r[3].ud[0] = sx(gpWord(call, kShopList) + r[19].uw[0]);
        half(call, r[3].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    fillNext:
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    fillTest:
        r[3].ud[0] = sd(r[18].ud[0]) < 30 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ed3a4))
                return;
            goto fill;
        }
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1ecf90, 0x1ecfe4, 0x1ed06c, 0x1ed120, 0x1ed12c, 0x1ed154, 0x1ed1bc, 0x1ed1c8, 0x1ed1f0, 0x1ed240,
               0x1ed310, 0x1ed344, 0x1ed378, 0x1ed3a4, 0x1ed410);

    // void ShopTextureLoadFix(): the shop's textures again: its texture entries (0x2926E0, the town's block at
    // 0x1D9025A) with "shop"'s file from the background pack (GetReadBGFile(0) + 0x8C) loaded after the block is
    // deleted and the list cleaned; four textures by name kept (the shop's, gp - 0x685C, the weapon and the item icons,
    // world.h: shopTexture, weaponIconTexture, itemIconTexture); 0x1D90258 set; two message files from the pack: the
    // menu's messages (2) and the help window's (0x1DA3B10).
    DC_ROUTINE(0x1e7cd0, "ShopTextureLoadFix__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kBlock = 0x1d9025a, kGetTexture = 0x1312d0, kPackFile = 0x13f720;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // GetPackFile(the background pack, name, 0).
        const auto packFile = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kPackFile, ret);
        };
        // CTextureManager::GetTexture(the textures, name, the block).
        const auto texture = [&](uint32_t name, uint32_t ret) {
            r[1].ud[0] = 0x1d90000;
            r[6].ud[0] = shalf(call, kBlock);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            return call.callGuest(8, kGetTexture, ret);
        };
        switch (call.from)
        {
        case 0x1e7cf0: goto copy;
        case 0x1e7d30: goto bgFile;
        case 0x1e7d4c: goto file;
        case 0x1e7d68: goto deleted;
        case 0x1e7d78: goto cleaned;
        case 0x1e7d90: goto loaded;
        case 0x1e7db0: goto tex1;
        case 0x1e7dd4: goto tex2;
        case 0x1e7df8: goto tex3;
        case 0x1e7e1c: goto tex4;
        case 0x1e7e44: goto mes;
        case 0x1e7e60: goto help;
        case 0x1e7e74: goto set;
        case 0x1e7e88: goto out;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2926e0);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 2;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1e7cf0))
                return;
            goto copy;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = shalf(call, kBlock);
        local(0x34) = r[2].uw[0];
        local(0x40) = r[2].uw[0];
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x1e7d30)) // GetReadBGFile
            return;
    bgFile:
        r[16] = r[2];
        if (packFile(0x29d190, 0x1e7d4c))
            return;
    file:
        local(0x3c) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = shalf(call, kBlock);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133700, 0x1e7d68)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x1e7d78)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1340c0, 0x1e7d90)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
        if (texture(0x29d1a0, 0x1e7db0))
            return;
    tex1:
        world().shopTexture = r[2].uw[0];
        if (texture(0x29d1a8, 0x1e7dd4))
            return;
    tex2:
        gpWord(call, -0x685c) = r[2].uw[0];
        if (texture(0x29d1b0, 0x1e7df8))
            return;
    tex3:
        world().weaponIconTexture = r[2].uw[0];
        if (texture(0x29d1b8, 0x1e7e1c)) // "itemicon"
            return;
    tex4:
        w.itemIconTexture = r[2].uw[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d90258) = 1;
        if (packFile(0x29d1c8, 0x1e7e44))
            return;
    mes:
        r[17] = r[2];
        if (packFile(0x29d1d8, 0x1e7e60))
            return;
    help:
        r[16] = r[2];
        r[4].ud[0] = 2;
        r[5] = r[17];
        if (call.callGuest(8, 0x22c140, 0x1e7e74)) // InitMenuMesSet
            return;
    set:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da3b10);
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1e7e88)) // ClsMes::SetBuff
            return;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1e7cd0, 0x1e7cf0, 0x1e7d30, 0x1e7d4c, 0x1e7d68, 0x1e7d78, 0x1e7d90, 0x1e7db0, 0x1e7dd4, 0x1e7df8,
               0x1e7e1c, 0x1e7e44, 0x1e7e60, 0x1e7e74, 0x1e7e88);
}
