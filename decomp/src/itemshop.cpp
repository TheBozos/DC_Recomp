// The item shop's work lists (ItemShopMemoryAlloc): from the shop's allocator (0x1D900B0) the flags of the shop's
// 30 goods (shopFlags) and of the bag's 100 items, 60 weapons (ten per character) and 40 attachments (shopItemFlags,
// - 0x6B68, - 0x6B64), all cleared, then two lists of 30 goods of 0xFC bytes each (a kind, then the item's data):
// the shop's (shopList, cleared) and a holding list. ShopCancelGoodReturn2 undoes a deal: the bag's goods marked
// to sell (1) move into the holding list and leave the bag, the shop's goods marked bought (2) go back into the bag
// where GetBoardSpace finds room (their kind's flag set to 2), and the held goods fill the shop's free slots (marked
// 1). The holding list's pointer left guest RAM for the native world (world.h: itemShopHeld).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        constexpr uint32_t kMemcpy = 0x1033b0, kMemset = 0x103568;
    }

    // void ItemShopMemoryAlloc().
    DC_FUNCTION(0x1edbf0, "ItemShopMemoryAlloc__Fv", void, ItemShopMemoryAlloc, ())
    {
        World &w = world();
        w.shopFlags = CDataAlloc2_1_Alloc(0x1d900b0, 120);
        w.shopItemFlags = CDataAlloc2_1_Alloc(0x1d900b0, 400);
        w.shopWeaponFlags = CDataAlloc2_1_Alloc(0x1d900b0, 240);
        w.shopAttachFlags = CDataAlloc2_1_Alloc(0x1d900b0, 160);
        at_103568(w.shopFlags, 0, 120);
        at_103568(w.shopItemFlags, 0, 400);
        at_103568(w.shopWeaponFlags, 0, 240);
        at_103568(w.shopAttachFlags, 0, 160);
        w.shopList = CDataAlloc2_1_Alloc(0x1d900b0, 7560);
        at_103568(w.shopList, 0, 7560);
        w.itemShopHeld = CDataAlloc2_1_Alloc(0x1d900b0, 7560);
    }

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
            r[m].ud[0] = sx(world().shopParty);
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
        DC_MEMBER(ShopCancelGoodReturn2Frame, boardKind, call.ram, call.sp() + 0xbc) = r[16].uw[0];
        r[3].ud[0] = sx(world().shopParty);
        r[22].ud[0] = sx((r[3].uw[0] + 0x504) + 0x7ff8);
        r[3].ud[0] = sx(r[3].uw[0] + 0x4360);
        DC_MEMBER(ShopCancelGoodReturn2Frame, itemPack, call.ram, call.sp() + 0xa0) = r[3].uw[0];
        r[6] = {};
        goto itemsTest;
        for (;;)
        {
        item:
            r[8].ud[0] = sx(r[6].uw[0] << 2);
            r[4].ud[0] = sx(word(call, world().shopItemFlags + r[8].uw[0]));
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[16].ud[0] = sx(r[16].uw[0] + 1);
                r[3].ud[0] = sx(DC_MEMBER(ShopCancelGoodReturn2Frame, itemPack, call.ram, call.sp() + 0xa0));
                r[5].ud[0] = sx((r[6].uw[0] << 1) + r[3].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[5].uw[0] + 0xe)));
                r[7].ud[0] = entry(r[16].ud[0]);
                DC_MEMBER(ShopGood, item, call.ram, w.itemShopHeld + r[7].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, counts, call.ram, r[5].uw[0] + 0xdc)));
                DC_MEMBER(ShopGood, count, call.ram, (r[7].uw[0] + w.itemShopHeld) + 4) = r[4].uw[0];
                DC_ELEMENT(ItemPack, items, call.ram, r[5].uw[0] + 0xe) = 0;
                DC_ELEMENT(ItemPack, counts, call.ram, r[5].uw[0] + 0xdc) = 0;
                r[3].ud[0] = sx(world().shopItemFlags + r[8].uw[0]);
                word(call, r[3].uw[0]) = 0;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 1);
        itemsTest:
            r[3].ud[0] = sd(r[6].ud[0]) < 100 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ecfe4))
                return;
        }
        r[18] = {};
        goto weaponsTest;
        for (;;)
        {
        weaponSold:
            r[19].ud[0] = sx(r[18].uw[0] << 2);
            r[4].ud[0] = sx(word(call, world().shopWeaponFlags + r[19].uw[0]));
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                weapon(3);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                r[3].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] + 1);
                    r[2].ud[0] = sx(r[16].uw[0] * 63);
                    r[3].ud[0] = entry(r[16].ud[0]);
                    r[2].ud[0] = sx(w.itemShopHeld + r[3].uw[0]);
                    DC_MEMBER(ShopGood, item, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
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
                    r[3].ud[0] = sx(world().shopWeaponFlags + r[19].uw[0]);
                    word(call, r[3].uw[0]) = 0;
                }
            }
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        weaponsTest:
            r[3].ud[0] = sd(r[18].ud[0]) < 60 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ed06c))
                return;
        }
        r[17] = {};
        goto attachesTest;
        for (;;)
        {
        attach:
            r[19].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(word(call, world().shopAttachFlags + r[19].uw[0]));
            r[3].ud[0] = 1;
            if (!(r[4].ud[0] != r[3].ud[0] || r[22].ud[0] == 0))
            {
                r[16].ud[0] = sx(r[16].uw[0] + 1);
                r[18].ud[0] = sx(r[22].uw[0] + (r[17].uw[0] << 5));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[18].uw[0]))));
                r[2].ud[0] = sx(r[16].uw[0] * 63);
                r[4].ud[0] = entry(r[16].ud[0]);
                r[2].ud[0] = sx(w.itemShopHeld + r[4].uw[0]);
                DC_MEMBER(ShopGood, item, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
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
                r[3].ud[0] = sx(world().shopAttachFlags + r[19].uw[0]);
                word(call, r[3].uw[0]) = 0;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        attachesTest:
            r[3].ud[0] = sd(r[17].ud[0]) < 40 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ed154))
                return;
        }
        r[19] = {};
        goto boughtTest;
        for (;;)
        {
        bought:
            r[30].ud[0] = sx(r[19].uw[0] << 2);
            r[4].ud[0] = sx(word(call, world().shopFlags + r[30].uw[0]));
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(r[19].uw[0] * 63);
                r[21].ud[0] = entry(r[19].ud[0]);
                r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, item, call.ram, world().shopList + r[21].uw[0])));
                r[3].ud[0] = sd(r[20].ud[0]) < 81 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0xbc);
                    if (call.callGuest(8, 0x2315c0, 0x1ed240)) // GetBoardSpace
                        return;
                space:
                    r[18] = r[2];
                    if (sd(r[18].ud[0]) >= 0)
                    {
                        r[3].ud[0] = sx(DC_MEMBER(ShopCancelGoodReturn2Frame, boardKind, call.ram, call.sp() + 0xbc));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                    goto boughtClear;
                                r[2].ud[0] = sx(DC_MEMBER(ShopCancelGoodReturn2Frame, itemPack, call.ram, call.sp() + 0xa0));
                                r[3].ud[0] = sx((r[18].uw[0] << 1) + r[2].uw[0]);
                                DC_ELEMENT(ItemPack, items, call.ram, r[3].uw[0] + 0xe) = static_cast<uint16_t>(r[20].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, count, call.ram, (r[21].uw[0] + world().shopList) + 4)));
                                DC_ELEMENT(ItemPack, counts, call.ram, r[3].uw[0] + 0xdc) = static_cast<uint16_t>(r[2].uw[0]);
                                r[23].ud[0] = sx(world().shopItemFlags);
                                goto boughtClear;
                            }
                            weapon(2);
                            r[2].ud[0] = sx(world().shopList + r[21].uw[0]);
                            r[4] = r[17];
                            r[5].ud[0] = sx(r[2].uw[0] + 4);
                            r[6].ud[0] = 0xf8;
                            if (call.callGuest(8, kMemcpy, 0x1ed310))
                                return;
                        weaponBacked:
                            DC_MEMBER(WeaponHave, weaponId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
                            r[23].ud[0] = sx(world().shopWeaponFlags);
                        }
                        else
                        {
                            r[17].ud[0] = sx(r[22].uw[0] + (r[18].uw[0] << 5));
                            r[2].ud[0] = sx(world().shopList + r[21].uw[0]);
                            r[4] = r[17];
                            r[5].ud[0] = sx(r[2].uw[0] + 4);
                            r[6].ud[0] = 0x20;
                            if (call.callGuest(8, kMemcpy, 0x1ed344))
                                return;
                        attachBacked:
                            DC_MEMBER(AttachList, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[20].uw[0]);
                            r[23].ud[0] = sx(world().shopAttachFlags);
                        }
                    boughtClear:
                        r[3].ud[0] = 2;
                        word(call, r[23].uw[0] + (r[18].uw[0] << 2)) = r[3].uw[0];
                        r[2].ud[0] = sx(world().shopList);
                        r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[5] = {};
                        r[6].ud[0] = 0xfc;
                        if (call.callGuest(8, kMemset, 0x1ed378))
                            return;
                    boughtCleared:
                        r[3].ud[0] = sx(world().shopFlags + r[30].uw[0]);
                        word(call, r[3].uw[0]) = 0;
                    }
                }
            }
            r[19].ud[0] = sx(r[19].uw[0] + 1);
        boughtTest:
            r[3].ud[0] = sd(r[19].ud[0]) < 30 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ed1f0))
                return;
        }
        r[17] = {};
        r[18] = {};
        goto fillTest;
        for (;;)
        {
        fill:
            r[3].ud[0] = sx(r[18].uw[0] * 63);
            r[19].ud[0] = entry(r[18].ud[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, item, call.ram, world().shopList + r[19].uw[0])));
            r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto out;
                r[3].ud[0] = sx(r[18].uw[0] << 2);
                word(call, world().shopFlags + r[3].uw[0]) = 1;
                r[4].ud[0] = sx(world().shopList + r[19].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] * 63);
                r[20].ud[0] = entry(r[17].ud[0]);
                r[2].ud[0] = sx(w.itemShopHeld);
                r[5].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                r[6].ud[0] = 0xfc;
                if (call.callGuest(8, kMemcpy, 0x1ed410))
                    return;
            filled:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, item, call.ram, w.itemShopHeld + r[20].uw[0])));
                r[3].ud[0] = sx(world().shopList + r[19].uw[0]);
                DC_MEMBER(ShopGood, item, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                r[17].ud[0] = sx(r[17].uw[0] + 1);
            }
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        fillTest:
            r[3].ud[0] = sd(r[18].ud[0]) < 30 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ed3a4))
                return;
        }
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1ecf90, 0x1ecfe4, 0x1ed06c, 0x1ed120, 0x1ed12c, 0x1ed154, 0x1ed1bc, 0x1ed1c8, 0x1ed1f0, 0x1ed240,
               0x1ed310, 0x1ed344, 0x1ed378, 0x1ed3a4, 0x1ed410);

    // void ShopTextureLoadFix(): the shop's textures again: its texture entries (0x2926E0, the town's block at
    // 0x1D9025A) with "shop"'s file from the background pack (GetReadBGFile(0) + 0x8C) loaded after the block is
    // deleted and the list cleaned; four textures by name kept (the shop's, the board's, the weapon and the item icons,
    // world.h: shopTexture, perBrdTexture, weaponIconTexture, itemIconTexture); 0x1D90258 set; two message files from
    // the pack: the menu's messages (2) and the help window's (0x1DA3B10).
    DC_FUNCTION(0x1e7cd0, "ShopTextureLoadFix__Fv", void, ShopTextureLoadFix, ())
    {
        Frame<0x60> frame;
        World &w = world();
        // GetPackFile(the background pack, name, 0).
        // CTextureManager::GetTexture(the textures, name, the block).
        int i = 0x2926e0;
        int i2 = frame + 0x30;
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
        int townBlock = int16_t(shopMenu().townBlock);
        *Pointer<uint32_t>(frame + 0x34) = townBlock;
        *Pointer<uint32_t>(frame + 0x40) = townBlock;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        *Pointer<uint32_t>(frame + 0x3c) = GetPackFile2(readBGFile->data, 0x29d190, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, int16_t(shopMenu().townBlock));
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x30);
        w.shopTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d1a0, int16_t(shopMenu().townBlock));
        w.perBrdTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d1a8, int16_t(shopMenu().townBlock));
        w.weaponIconTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d1b0, int16_t(shopMenu().townBlock));
        w.itemIconTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d1b8, int16_t(shopMenu().townBlock));
        shopMenu().texturesLoaded = 1;
        int packFile2 = GetPackFile2(readBGFile->data, 0x29d1c8, 0);
        int packFile22 = GetPackFile2(readBGFile->data, 0x29d1d8, 0);
        InitMenuMesSet(2, packFile2);
        ClsMes_SetBuff(0x1da3b10, packFile22);
    }

    // void ChargeShopLRDraw(int): the charge shop's L / R marks drawn.
    DC_FUNCTION(0x1e7320, "ChargeShopLRDraw__Fi", void, ChargeShopLRDraw, (int a0))
    {
        Frame<0xa0> frame;
        World &w = world();
        int n = -1;
        int n2 = -1;
        int focus = int16_t(shopMenu().focus);
        if (focus != 1)
        {
            if (!focus)
            {
                n = 56;
                n2 = 216;
            }
        }
        else
        {
            n = 326;
            n2 = 230;
        }
        if (n <= 0)
            return;
        Pointer<IntRect>(frame + 0x70)->x = 98;
        Member(IntRect, y, frame + 0x74) = 20;
        int n3 = frame + 0x78;
        Member(IntRect, w, uint32_t(n3)) = 26;
        int n4 = frame + 0x7c;
        Member(IntRect, h, uint32_t(n4)) = 24;
        int fptosi2 = fptosi(66.0f + 4.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(int(w.cursorVibeCnt) % 79 - 40) / 40.0f));
        Pointer<IntRect>(frame + 0x80)->x = n;
        Member(IntRect, y, frame + 0x84) = fptosi2;
        Member(IntRect, w, frame + 0x88) = Member(IntRect, w, uint32_t(n3));
        Member(IntRect, h, frame + 0x8c) = Member(IntRect, h, uint32_t(n4));
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x80, frame + 0x70, a0);
        Pointer<IntRect>(frame + 0x70)->x += Member(IntRect, w, uint32_t(n3));
        Pointer<IntRect>(frame + 0x90)->x = n + n2;
        Member(IntRect, y, frame + 0x94) = fptosi2;
        Member(IntRect, w, frame + 0x98) = Member(IntRect, w, uint32_t(n3));
        Member(IntRect, h, frame + 0x9c) = Member(IntRect, h, uint32_t(n4));
        DrawMenu2DSprite(w.perBrdTexture, frame + 0x90, frame + 0x70, a0);
    }

    // void ItemShopDraw2(): the item shop drawn.
    DC_ROUTINE(0x1f0800, "ItemShopDraw2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f0828: goto L1f0828;
        case 0x1f0838: goto L1f0838;
        case 0x1f08c0: goto L1f08c0;
        case 0x1f08e0: goto L1f08e0;
        case 0x1f08f0: goto L1f08f0;
        case 0x1f0958: goto L1f0958;
        case 0x1f099c: goto L1f099c;
        case 0x1f09c4: goto L1f09c4;
        case 0x1f09e8: goto L1f09e8;
        case 0x1f09fc: goto L1f09fc;
        case 0x1f0a18: goto L1f0a18;
        case 0x1f0a2c: goto L1f0a2c;
        case 0x1f0a40: goto L1f0a40;
        case 0x1f0a4c: goto L1f0a4c;
        case 0x1f0a5c: goto L1f0a5c;
        case 0x1f0a74: goto L1f0a74;
        case 0x1f0b2c: goto L1f0b2c;
        case 0x1f0bc0: goto L1f0bc0;
        case 0x1f0bd8: goto L1f0bd8;
        case 0x1f0c5c: goto L1f0c5c;
        case 0x1f0c80: goto L1f0c80;
        case 0x1f0d00: goto L1f0d00;
        case 0x1f0d20: goto L1f0d20;
        case 0x1f0e30: goto L1f0e30;
        case 0x1f0e44: goto L1f0e44;
        case 0x1f0eb8: goto L1f0eb8;
        case 0x1f0f2c: goto L1f0f2c;
        case 0x1f0f48: goto L1f0f48;
        case 0x1f0f64: goto L1f0f64;
        case 0x1f0f70: goto L1f0f70;
        case 0x1f0f80: goto L1f0f80;
        case 0x1f0f9c: goto L1f0f9c;
        case 0x1f0fac: goto L1f0fac;
        case 0x1f0fc4: goto L1f0fc4;
        case 0x1f0fe4: goto L1f0fe4;
        case 0x1f1010: goto L1f1010;
        case 0x1f1030: goto L1f1030;
        case 0x1f1040: goto L1f1040;
        case 0x1f1050: goto L1f1050;
        case 0x1f10b4: goto L1f10b4;
        case 0x1f10e8: goto L1f10e8;
        case 0x1f10f8: goto L1f10f8;
        case 0x1f1158: goto L1f1158;
        case 0x1f11e8: goto L1f11e8;
        case 0x1f11f8: goto L1f11f8;
        case 0x1f1214: goto L1f1214;
        case 0x1f121c: goto L1f121c;
        case 0x1f1228: goto L1f1228;
        default: break;
        }
        call.open(0x90, saves);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1f0828)) // setbilinear
            return;
    L1f0828:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x22bdf0, 0x1f0838)) // MenuWorldTrans
            return;
    L1f0838:
        r[4].ud[0] = 0x40;
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L1f0894;
            }
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).phaseFrames);
            r[2].ud[0] = sx((r[3].uw[0] << 1) + r[3].uw[0]);
            r[4].ud[0] = sx(0x80u - r[2].uw[0]);
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(shopMenu(call.ram).phaseFrames << 2);
            r[4].ud[0] = sx(r[2].uw[0] + 0x40);
        }
    L1f0894:
        r[1].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 0x40;
        }
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0x80;
        }
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x1f08c0)) // FrameImageDraw
            return;
    L1f08c0:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).townBlock));
            if (call.callGuest(8, 0x22d0e0, 0x1f08e0)) // MenuTextureReload
                return;
        L1f08e0:
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
            if (call.callGuest(8, 0x22f760, 0x1f08f0)) // PersonalRetMax
                return;
        L1f08f0:
            r[18] = r[2];
            r[6].ud[0] = 0x7f;
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).bagFirstRow);
            r[17].ud[0] = sx(r[6].uw[0] - (((r[3].uw[0] << 2) + r[3].uw[0]) << 3));
            r[1].ud[0] = 0x1d90000;
            f[2] = shopMenu(call.ram).bagScrollY;
            f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[17].uw[0]), f[2]);
            r[2].ud[0] = 0x40800000;
            f[0] = bozo::fadd(call.ctx, f[2], bozo::fdiv(call.ctx, f[1], r[2].uw[0]));
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).bagScrollY = f[0];
            r[16].ud[0] = 0x168;
            r[1].ud[0] = 0x1d90000;
            f[12] = shopMenu(call.ram).bagScrollY;
            if (call.callGuest(8, 0x1110b0, 0x1f0958)) // fptosi
                return;
        L1f0958:
            r[17] = r[2];
            r[4] = {};
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = 2;
            }
            r[5] = r[18];
            r[6].ud[0] = 0x168;
            r[7] = r[17];
            r[8].ud[0] = 0x81;
            r[9].ud[0] = 0x121;
            r[10].ud[0] = sx(w.perBrdTexture);
            r[11].ud[0] = 0x80;
            if (call.callGuest(8, 0x230dc0, 0x1f099c)) // DrawPerBoardDraw
                return;
        L1f099c:
            r[7].ud[0] = sx(r[17].uw[0] + 0x6);
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
            r[5] = r[18];
            r[6].ud[0] = 0x16a;
            r[8].ud[0] = 0x81;
            r[9].ud[0] = 0x121;
            r[10].ud[0] = 0x80;
            if (call.callGuest(8, 0x22fad0, 0x1f09c4)) // CommonIconDraw
                return;
        L1f09c4:
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
            r[5] = r[18];
            r[6].ud[0] = 0x154;
            r[7].ud[0] = 0x78;
            r[8].ud[0] = sx(w.perBrdTexture);
            r[9].ud[0] = 0x80;
            if (call.callGuest(8, 0x230140, 0x1f09e8)) // PersonalBoardOptionDraw
                return;
        L1f09e8:
            r[4].ud[0] = 0x232;
            r[5].ud[0] = 0x10c;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x231060, 0x1f09fc)) // CommonTrushDraw
                return;
        L1f09fc:
            r[2].ud[0] = sx(world().shopParty);
            r[6].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[2].uw[0]);
            r[4].ud[0] = 0x163;
            r[5].ud[0] = 0x120;
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x231360, 0x1f0a18)) // CommonMoneyBoardDraw
                return;
        L1f0a18:
            r[4].ud[0] = 0x1c8;
            r[5].ud[0] = 0x120;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x1ec640, 0x1f0a2c)) // DrawMoneyCheckBoard2
                return;
        L1f0a2c:
            r[4].ud[0] = 0x32;
            r[5].ud[0] = 0x78;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x1ec370, 0x1f0a40)) // DrawItemShopBoard2
                return;
        L1f0a40:
            r[4].ud[0] = 0x80;
            if (call.callGuest(8, 0x1e7320, 0x1f0a4c)) // ChargeShopLRDraw
                return;
        L1f0a4c:
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90280;
            if (call.callGuest(8, 0x1e6e00, 0x1f0a5c)) // ShopIconMove::IconAutoMoveDraw
                return;
        L1f0a5c:
            r[5].ud[0] = static_cast<uint64_t>(world().shopNoInput);
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90280;
            r[6] = {};
            if (call.callGuest(8, 0x1e69a0, 0x1f0a74)) // ShopIconMove::IconAutoMove
                return;
        L1f0a74:
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
            r[2].ud[0] = 1;
            if (r[4].ud[0] != r[2].ud[0])
            {
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = 2;
                    if (r[4].ud[0] != r[2].ud[0])
                    {
                        goto L1f0ac8;
                    }
                }
                r[16].ud[0] = 0x22;
                r[1].ud[0] = 0x1d90000;
                r[19].ud[0] = shopMenu(call.ram).goodsFirstRow;
            }
            else
            {
                r[16].ud[0] = 0x144;
                r[1].ud[0] = 0x1d90000;
                r[19].ud[0] = sx(shopMenu(call.ram).bagFirstRow);
            }
        L1f0ac8:
            r[2] = {};
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, world().shopHaveItems)));
            r[3].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 2;
            }
            else
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[4].ud[0] != 0)
                    {
                        r[3].ud[0] = 1;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            goto L1f0b78;
                        }
                        r[1].ud[0] = 0x1d90000;
                        r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                        if (call.callGuest(8, 0x2314e0, 0x1f0b2c)) // SearchBoardNowPosItemExist
                            return;
                    L1f0b2c:
                        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                        r[2].ud[0] = 1;
                        if (r[1].ud[0] != 0) r[2].ud[0] = 0;
                        goto L1f0b78;
                    }
                    r[1].ud[0] = 0x1d90000;
                    r[4].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[4].ud[0] = sx(((r[4].uw[0] << 6) - r[4].uw[0]) << 2);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, item, call.ram, world().shopList + r[4].uw[0])));
                    r[1].ud[0] = sd(r[3].ud[0]) < 82 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = 1;
                        goto L1f0b78;
                    }
                }
            }
        L1f0b78:
            r[8] = {};
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
            }
            else
            {
                r[8].ud[0] = 1;
            }
            r[4] = r[16];
            r[5].ud[0] = 0x84;
            r[1].ud[0] = 0x1d90000;
            r[6].ud[0] = sx(shopMenu(call.ram).cursor);
            r[7] = r[19];
            r[9] = r[2];
            r[10].ud[0] = 0x80;
            if (call.callGuest(8, 0x1e74d0, 0x1f0bc0)) // ShopCurDraw
                return;
        L1f0bc0:
            r[4].ud[0] = 0x4c;
            r[5].ud[0] = 0x2a;
            r[6] = {};
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x1e77d0, 0x1f0bd8)) // DrawShopIcon
                return;
        L1f0bd8:
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
            r[6].ud[0] = 1;
            if (r[2].ud[0] != r[6].ud[0])
            {
                if (r[2].ud[0] != 0)
                {
                    goto L1f0f2c;
                }
                r[1].ud[0] = 0x1d90000;
                r[9].ud[0] = sx(shopMenu(call.ram).cursor);
                r[8].ud[0] = sx(((r[9].uw[0] << 6) - r[9].uw[0]) << 2);
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, item, call.ram, world().shopList + r[8].uw[0])));
                r[2].ud[0] = sd(r[7].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L1f0f2c;
                r[18] = {};
                r[3].ud[0] = sx(word(call, world().shopFlags + (r[9].uw[0] << 2)));
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[18] = r[6];
                }
                r[4] = r[7];
                r[5] = r[18];
                if (call.callGuest(8, 0x1eb2d0, 0x1f0c5c)) // CalItemMoney
                    return;
            L1f0c5c:
                r[19] = r[2];
                r[2].ud[0] = sd(r[7].ud[0]) < 257 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(world().shopList + r[8].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x4);
                    if (call.callGuest(8, 0x1eb310, 0x1f0c80)) // WeaponCalMoney
                        return;
                L1f0c80:
                    r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                }
                if (sd(r[19].ud[0]) < 0)
                {
                    r[19].ud[0] = 1;
                }
                r[6].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[9].uw[0], r[6].uw[0]);
                r[3].ud[0] = call.ctx->hi;
                r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                r[16].ud[0] = sx(r[2].uw[0] + 0x4a);
                bozo::div(call.ctx->hi, call.ctx->lo, r[9].uw[0], r[6].uw[0]);
                if (r[6].ud[0] == 0)
                {
                    call.ctx->pc = 0x1f0cc0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                f[2] = bozo::ps2f::fromInt(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                r[2].ud[0] = 0x40c00000;
                f[1] = r[2].uw[0];
                r[1].ud[0] = 0x1d90000;
                f[0] = bozo::fadd(call.ctx, f[1], shopMenu(call.ram).goodsScrollY);
                f[12] = bozo::fadd(call.ctx, f[0], f[2]);
                if (call.callGuest(8, 0x1110b0, 0x1f0d00)) // fptosi
                    return;
            L1f0d00:
                r[17] = r[2];
                r[4] = r[18];
                r[5] = r[19];
                r[6] = r[16];
                r[7] = r[17];
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x1ec950, 0x1f0d20)) // DrawBigSellTicket
                    return;
            L1f0d20:
            }
            else
            {
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
                r[2].ud[0] = 0xe;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                    if (r[3].ud[0] != r[6].ud[0])
                    {
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            if (r[3].ud[0] != 0)
                            {
                                goto L1f0e14;
                            }
                            r[3].ud[0] = sx(world().shopParty + 0x4360);
                            r[1].ud[0] = 0x1d90000;
                            r[2].ud[0] = sx((shopMenu(call.ram).cursor << 1) + r[3].uw[0]);
                            r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0] + 0xe)));
                            goto L1f0e14;
                        }
                        r[3].ud[0] = sx((world().shopParty + 0x504) + 0x7ff8);
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = sx(r[3].uw[0] + (shopMenu(call.ram).cursor << 5));
                        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                    }
                    else
                    {
                        r[1].ud[0] = 0x1d90000;
                        r[7].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[2].ud[0] = 0xa;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x1f0dcc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[3].ud[0] = call.ctx->lo;
                        r[6].ud[0] = sx(world().shopParty);
                        r[2].ud[0] = 0xaa8;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[6].ud[0] = sx((r[6].uw[0] + r[2].uw[0]) + 0x450c);
                        r[2].ud[0] = 0xa;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                        r[3].ud[0] = call.ctx->hi;
                        r[2].ud[0] = sx(r[6].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
                        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                    }
                L1f0e14:
                    r[2].ud[0] = 0x40c00000;
                    f[1] = r[2].uw[0];
                    r[1].ud[0] = 0x1d90000;
                    f[0] = shopMenu(call.ram).bagScrollY;
                    f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1f0e30)) // fptosi
                        return;
                L1f0e30:
                    r[9] = r[2];
                    r[4] = r[20];
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x1eb2d0, 0x1f0e44)) // CalItemMoney
                        return;
                L1f0e44:
                    r[10] = r[2];
                    r[2].ud[0] = sd(r[20].ud[0]) < 257 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[2].ud[0] = 0xa;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x1f0e6c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[3].ud[0] = call.ctx->lo;
                        r[4].ud[0] = sx(world().shopParty);
                        r[2].ud[0] = 0xaa8;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                        r[2].ud[0] = 0xa;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                        r[3].ud[0] = call.ctx->hi;
                        r[2].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                        r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1eb310, 0x1f0eb8)) // WeaponCalMoney
                            return;
                    L1f0eb8:
                        r[10].ud[0] = sx(r[10].uw[0] + r[2].uw[0]);
                    }
                    if (sd(r[10].ud[0]) <= 0)
                    {
                        r[10].ud[0] = 1;
                    }
                    r[1].ud[0] = 0x1d90000;
                    r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[4].ud[0] = 5;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                    r[6].ud[0] = sx(r[2].uw[0] + 0x16a);
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
                    if (r[4].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1f0f00; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[3].ud[0] = call.ctx->lo;
                    r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                    r[7].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = 1;
                    r[5] = r[10];
                    r[8].ud[0] = 0x80;
                    if (call.callGuest(8, 0x1ec950, 0x1f0f2c)) // DrawBigSellTicket
                        return;
                }
            }
        L1f0f2c:
            r[2].ud[0] = 0x40c00000;
            f[1] = r[2].uw[0];
            r[1].ud[0] = 0x1d90000;
            f[0] = shopMenu(call.ram).bagScrollY;
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1f0f48)) // fptosi
                return;
        L1f0f48:
            r[4].ud[0] = 0x16a;
            r[5] = r[2];
            r[6].ud[0] = 0x81;
            r[7].ud[0] = 0x121;
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x1ecd10, 0x1f0f64)) // DrawSellTicket22
                return;
        L1f0f64:
            f[12] = gpWord(call, -0x6b58);
            if (call.callGuest(8, 0x1110b0, 0x1f0f70)) // fptosi
                return;
        L1f0f70:
            r[16] = r[2];
            f[12] = gpWord(call, -0x6b54);
            if (call.callGuest(8, 0x1110b0, 0x1f0f80)) // fptosi
                return;
        L1f0f80:
            r[4] = r[16];
            r[5] = r[2];
            f[12] = gpWord(call, -0x6b4c);
            f[13] = gpWord(call, -0x6b50);
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x217a60, 0x1f0f9c)) // MenuHelpWinDraw
                return;
        L1f0f9c:
            r[4].ud[0] = sx(call.sp() + 0x84);
            r[5].ud[0] = sx(call.sp() + 0x88);
            if (call.callGuest(8, 0x22e3c0, 0x1f0fac)) // GetMainMenuRightHelpMsgLangOffset
                return;
        L1f0fac:
            f[1] = gpWord(call, -0x6b58);
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(ItemShopDraw2Frame, helpMsgX, call.ram, call.sp() + 0x84));
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1f0fc4)) // fptosi
                return;
        L1f0fc4:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).x = r[2].uw[0];
            f[1] = gpWord(call, -0x6b54);
            f[0] = bozo::ps2f::fromInt(DC_MEMBER(ItemShopDraw2Frame, helpMsgY, call.ram, call.sp() + 0x88));
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1f0fe4)) // fptosi
                return;
        L1f0fe4:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).y = r[2].uw[0];
        }
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).keeperState));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).shopId));
            if (call.callGuest(8, 0x1e8370, 0x1f1010)) // ShopPersonDraw
                return;
        }
    L1f1010:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x1f1030)) // MenuTextureReload
                return;
        L1f1030:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x14dd90, 0x1f1040)) // ClsMes::Step
                return;
        L1f1040:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x153310, 0x1f1050)) // ClsMes::DrawMesWin
                return;
        L1f1050:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, world().shopHaveItems)));
            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x290000;
                r[4].ud[0] = 0x2929b0;
                r[3].ud[0] = sx(call.sp() + 0x60);
                f[0] = itemShopFocusMes(call.ram).focus2Mes;
                dword(call, r[3].uw[0]) = dword(call, r[4].uw[0]);
                DC_MEMBER(ItemShopDraw2Frame, focusMes[2], call.ram, r[3].uw[0] + 0x8) = f[0];
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
                r[5].ud[0] = sx(DC_ELEMENT(ItemShopDraw2Frame, focusMes, call.ram, ((r[2].uw[0] << 2) + call.sp()) + 0x60));
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(atoraNameMes(call.ram).mesId);
                if (r[2].ud[0] != r[5].ud[0])
                {
                    r[2].ud[0] = 0x1da0000;
                    r[4].ud[0] = 0x1da52d0;
                    if (call.callGuest(8, 0x150550, 0x1f10b4)) // ClsMes::MakeMesWin
                        return;
                }
            L1f10b4:
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).fitToText = 1;
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).x = 0xb4;
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).y = 0x168;
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da52d0;
                if (call.callGuest(8, 0x14dd90, 0x1f10e8)) // ClsMes::Step
                    return;
            L1f10e8:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da52d0;
                if (call.callGuest(8, 0x153310, 0x1f10f8)) // ClsMes::DrawMesWin
                    return;
            }
        L1f10f8:
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0xd;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L1f1200;
                }
            }
            f[0] = gpWord(call, -0x77e8);
            word(call, call.sp() + 0x8c) = f[0];
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, ((r[3].uw[0] << 1) + call.sp()) + 0x72)));
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes1(call.ram).mesId);
            if (r[2].ud[0] != r[5].ud[0])
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                if (call.callGuest(8, 0x150550, 0x1f1158)) // ClsMes::MakeMesWin
                    return;
            }
        L1f1158:
            r[2].ud[0] = 0x290000;
            r[4].ud[0] = sx(call.sp() + 0x70);
            f[0] = itemShopMesOffsets(call.ram).lang4And5;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemShopMesOffsets(call.ram).lang6));
            dword(call, r[4].uw[0]) = dword(call, 0x2929c0u);
            word(call, r[4].uw[0] + 0x8) = f[0];
            half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).language));
            r[4].ud[0] = sx((r[2].uw[0] << 1) + call.sp());
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(ItemShopDraw2Frame, mesOffsets, call.ram, r[4].uw[0] + 0x70)));
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).x = r[2].uw[0] + 0x12c;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).y = 0xbe;
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(ItemShopDraw2Frame, mesOffsets, call.ram, r[4].uw[0] + 0x71)));
                r[2].ud[0] = sx(r[2].uw[0] + 0x64);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).x = r[2].uw[0];
            }
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 1;
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x14dd90, 0x1f11e8)) // ClsMes::Step
                return;
        L1f11e8:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x153310, 0x1f11f8)) // ClsMes::DrawMesWin
                return;
        L1f11f8:
            goto L1f1208;
        L1f1200:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 0;
        }
    L1f1208:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x1ed6e0, 0x1f1214)) // ShopModelMsgFunc
            return;
    L1f1214:
        if (call.callGuest(8, 0x1e7ea0, 0x1f121c)) // ShopFadeoutDraw
            return;
    L1f121c:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x1f1228)) // setbilinear
            return;
    L1f1228:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1f0800, 0x1f0828, 0x1f0838, 0x1f08c0, 0x1f08e0, 0x1f08f0, 0x1f0958, 0x1f099c, 0x1f09c4, 0x1f09e8,
               0x1f09fc, 0x1f0a18, 0x1f0a2c, 0x1f0a40, 0x1f0a4c, 0x1f0a5c, 0x1f0a74, 0x1f0b2c, 0x1f0bc0, 0x1f0bd8,
               0x1f0c5c, 0x1f0c80, 0x1f0d00, 0x1f0d20, 0x1f0e30, 0x1f0e44, 0x1f0eb8, 0x1f0f2c, 0x1f0f48, 0x1f0f64,
               0x1f0f70, 0x1f0f80, 0x1f0f9c, 0x1f0fac, 0x1f0fc4, 0x1f0fe4, 0x1f1010, 0x1f1030, 0x1f1040, 0x1f1050,
               0x1f10b4, 0x1f10e8, 0x1f10f8, 0x1f1158, 0x1f11e8, 0x1f11f8, 0x1f1214, 0x1f121c, 0x1f1228);

    // int ShopIconMove::IconAutoMove(int, int): a shop icon moved toward its place; whether it arrived.
    DC_ROUTINE(0x1e69a0, "IconAutoMove__12ShopIconMoveFii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e6a68: goto L1e6a68;
        case 0x1e6aa0: goto L1e6aa0;
        case 0x1e6af4: goto L1e6af4;
        case 0x1e6b00: goto L1e6b00;
        case 0x1e6b60: goto L1e6b60;
        case 0x1e6b6c: goto L1e6b6c;
        case 0x1e6bc0: goto L1e6bc0;
        case 0x1e6c1c: goto L1e6c1c;
        case 0x1e6c8c: goto L1e6c8c;
        case 0x1e6cbc: goto L1e6cbc;
        case 0x1e6d08: goto L1e6d08;
        case 0x1e6d78: goto L1e6d78;
        case 0x1e6dd4: goto L1e6dd4;
        default: break;
        }
        call.open(0x80, saves);
        r[21] = r[4];
        r[20] = r[6];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, item, call.ram, r[4].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, cell, call.ram, r[21].uw[0])));
            r[6].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[8].ud[0] = sx(r[2].uw[0] << 3);
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
            if (r[6].ud[0] == 0)
            {
                call.ctx->pc = 0x1e6a14; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[2].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            if (r[5].ud[0] != 0)
            {
                r[16].ud[0] = sx(r[8].uw[0] + 0x16a);
                r[17].ud[0] = sx(r[3].uw[0] + 0x86);
            }
            else
            {
                r[16].ud[0] = sx(r[8].uw[0] + 0x16a);
                r[17].ud[0] = sx(r[3].uw[0] + 0x90);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, toBag, call.ram, r[21].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = sx(r[8].uw[0] + 0x3e);
                r[17].ud[0] = sx(r[3].uw[0] + 0x90);
            }
            f[12] = DC_FIELD(ShopIconMove, x, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1e6a68)) // fptosi
                return;
        L1e6a68:
            f[1] = bozo::ps2f::fromInt(r[16].uw[0] - r[2].uw[0]);
            r[2].ud[0] = 0x40800000;
            f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
            f[0] = bozo::fadd(call.ctx, DC_FIELD(ShopIconMove, x, call.ram, r[21].uw[0]), f[1]);
            DC_FIELD(ShopIconMove, x, call.ram, r[21].uw[0]) = f[0];
            f[12] = DC_FIELD(ShopIconMove, y, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1e6aa0)) // fptosi
                return;
        L1e6aa0:
            f[1] = bozo::ps2f::fromInt(r[17].uw[0] - r[2].uw[0]);
            r[2].ud[0] = 0x40800000;
            f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
            f[0] = bozo::fadd(call.ctx, DC_FIELD(ShopIconMove, y, call.ram, r[21].uw[0]), f[1]);
            DC_FIELD(ShopIconMove, y, call.ram, r[21].uw[0]) = f[0];
            r[18] = {};
            if (r[20].ud[0] == 0)
            {
                f[1] = DC_FIELD(ShopIconMove, x, call.ram, r[21].uw[0]);
                f[0] = bozo::ps2f::fromInt(r[16].uw[0]);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1e6af4)) // fptosi
                    return;
            L1e6af4:
                r[4] = r[2];
                if (call.callGuest(8, 0x1001c8, 0x1e6b00)) // abs
                    return;
            L1e6b00:
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                r[2].ud[0] = 0x40800000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1e6b3c;
                }
            }
            f[0] = bozo::ps2f::fromInt(r[16].uw[0]);
            DC_FIELD(ShopIconMove, x, call.ram, r[21].uw[0]) = f[0];
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1e6b3c:
            if (r[20].ud[0] == 0)
            {
                f[1] = DC_FIELD(ShopIconMove, y, call.ram, r[21].uw[0]);
                f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1e6b60)) // fptosi
                    return;
            L1e6b60:
                r[4] = r[2];
                if (call.callGuest(8, 0x1001c8, 0x1e6b6c)) // abs
                    return;
            L1e6b6c:
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                r[2].ud[0] = 0x40800000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1e6ba8;
                }
            }
            f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
            DC_FIELD(ShopIconMove, y, call.ram, r[21].uw[0]) = f[0];
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1e6ba8:
            r[2].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, item, call.ram, r[21].uw[0])));
                if (call.callGuest(8, 0x231e20, 0x1e6bc0)) // WhatIsKindofItem
                    return;
            L1e6bc0:
                r[3].ud[0] = 1;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        if (r[2].ud[0] != 0)
                        {
                            goto L1e6d90;
                        }
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, toBag, call.ram, r[21].uw[0])));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, item, call.ram, r[21].uw[0])));
                            half(call, call.sp() + 0x7c) = static_cast<uint16_t>(r[2].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, data.weaponId, call.ram, r[21].uw[0])));
                            half(call, call.sp() + 0x7e) = static_cast<uint16_t>(r[2].uw[0]);
                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                            r[4].ud[0] = sx(w.shopBag);
                            r[6].ud[0] = sx(call.sp() + 0x7c);
                            r[7].ud[0] = sx(call.sp() + 0x7e);
                            if (call.callGuest(8, 0x23f6c0, 0x1e6c1c)) // CStockItem::SetItemToPos
                                return;
                        L1e6c1c:
                            goto L1e6d90;
                        }
                        r[4].ud[0] = sx(w.shopParty + 0x4360);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, item, call.ram, r[21].uw[0])));
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                        DC_ELEMENT(CDngStatusData, items, call.ram, ((r[2].uw[0] << 1) + r[4].uw[0]) + 0xe) = static_cast<uint16_t>(r[3].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, data.weaponId, call.ram, r[21].uw[0])));
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                        DC_ELEMENT(CDngStatusData, itemCounts, call.ram, ((r[2].uw[0] << 1) + r[4].uw[0]) + 0xdc) = static_cast<uint16_t>(r[3].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(w.shopItemFlags);
                        r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        goto L1e6d90;
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, toBag, call.ram, r[21].uw[0])));
                    if (r[2].ud[0] != 0)
                    {
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                        r[4].ud[0] = sx(w.shopBag);
                        r[6].ud[0] = sx(r[21].uw[0] + 0x14);
                        if (call.callGuest(8, 0x23f7d0, 0x1e6c8c)) // CStockItem::SetAttachToPos
                            return;
                    L1e6c8c:
                        goto L1e6d90;
                    }
                    r[16].ud[0] = sx((w.shopParty + 0x504) + 0x7ff8);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[4].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    r[5].ud[0] = sx(r[21].uw[0] + 0x14);
                    r[6].ud[0] = 0x20;
                    if (call.callGuest(8, 0x1033b0, 0x1e6cbc)) // memcpy
                        return;
                L1e6cbc:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, item, call.ram, r[21].uw[0])));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                    DC_MEMBER(AttachList, itemId, call.ram, r[16].uw[0] + (r[2].uw[0] << 5)) = static_cast<uint16_t>(r[3].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(w.shopAttachFlags);
                    r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                }
                else
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, toBag, call.ram, r[21].uw[0])));
                    if (r[2].ud[0] != 0)
                    {
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                        r[4].ud[0] = sx(w.shopBag);
                        r[6].ud[0] = sx(r[21].uw[0] + 0x14);
                        if (call.callGuest(8, 0x23f710, 0x1e6d08)) // CStockItem::SetWepToPos
                            return;
                    L1e6d08:
                        goto L1e6d90;
                    }
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1e6d24; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[3].ud[0] = call.ctx->lo;
                    r[4].ud[0] = sx(w.shopParty);
                    r[2].ud[0] = 0xaa8;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                    r[16].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4] = r[16];
                    r[5].ud[0] = sx(r[21].uw[0] + 0x14);
                    r[6].ud[0] = 0xf8;
                    if (call.callGuest(8, 0x1033b0, 0x1e6d78)) // memcpy
                        return;
                L1e6d78:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, item, call.ram, r[21].uw[0])));
                    DC_MEMBER(WeaponHave, weaponId, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0])));
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(w.shopWeaponFlags);
                    r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                }
            L1e6d90:
                r[2].ud[0] = static_cast<uint64_t>(w.shopNoInput);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 2;
                    word(call, r[19].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(0xffffffff);
                DC_FIELD(ShopIconMove, half02, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                DC_FIELD(ShopIconMove, slot, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                DC_FIELD(ShopIconMove, cell, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                DC_FIELD(ShopIconMove, item, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                DC_FIELD(ShopIconMove, y, call.ram, r[21].uw[0]) = 0;
                DC_FIELD(ShopIconMove, x, call.ram, r[21].uw[0]) = 0;
                r[4].ud[0] = sx(r[21].uw[0] + 0x14);
                r[5] = {};
                r[6].ud[0] = 0xf8;
                if (call.callGuest(8, 0x103568, 0x1e6dd4)) // memset
                    return;
            }
        L1e6dd4:
            r[2] = {};
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1e69a0, 0x1e6a68, 0x1e6aa0, 0x1e6af4, 0x1e6b00, 0x1e6b60, 0x1e6b6c, 0x1e6bc0, 0x1e6c1c, 0x1e6c8c,
               0x1e6cbc, 0x1e6d08, 0x1e6d78, 0x1e6dd4);

    // int ShopNoInput(int *, int, int): whether the shop takes no input this frame (shopNoInput).
    DC_FUNCTION(0x1e6f40, "ShopNoInput__FPiii", int, ShopNoInput, (int a0, int a1, int a2))
    {
        World &w = world();
        if (a1 < 0 || a1 >= 201)
            a1 = 0;
        if (a1 < 100)
        {
            if (a1 >= 21)
                a1 = 0;
            InitItemShop2(a0, a1, a2);
            w.shopNoInput = 1;
            return 1;
        }
        int n = a1 - 100;
        if (n >= 6)
            n = 0;
        InitChargeShop(a0, n, a2);
        w.shopNoInput = 0;
        return 1;
    }

    // void InitAllHaveData(): the had data cleared.
    DC_FUNCTION(0x1e6fd0, "InitAllHaveData__Fv", void, InitAllHaveData, ())
    {
        World &w = world();
        InitHaveData(w.shopHaveItems);
        InitHaveWep(w.shopHaveWeapons);
        InitHaveAttach(w.shopHaveAttach);
        Pointer<HaveItem>(w.shopHaveItems)->source = 0;
    }

    // void CommonShopLoop(): the shop's frame by its kind (the charge shop or the item shop).
    DC_FUNCTION(0x1e7020, "CommonShopLoop__Fv", void, CommonShopLoop, ())
    {
        shopMenu().keyHandled = 0;
        int shopNoInput = world().shopNoInput;
        if (shopNoInput == 1)
        {
            ItemShopLoop2();
            return;
        }
        if (shopNoInput)
            return;
        ChargeShopLoop();
    }

    // int IsEnableCharge(int): whether a weapon can be charged.
    DC_FUNCTION(0x1e7840, "IsEnableCharge__Fi", int, IsEnableCharge, (int a0))
    {
        World &w = world();
        int n, whoIsWeaponEquip, defaultWeaponNo, i, weaponId;
        Pointer<WeaponHave> weaponHave;
        n = 0;
        if (a0 < 257)
        {
            if (a0 == 242)
                return 0;
            return 1;
        }
        whoIsWeaponEquip = WhoIsWeaponEquip(a0);
        weaponHave = Pointer<WeaponHave>(w.shopParty + whoIsWeaponEquip * 2728 + 17676);
        defaultWeaponNo = GetDefaultWeaponNo(whoIsWeaponEquip);
        i = 0;
        for (;;)
        {
            if (i >= 10)
                goto L1;
            loopTurned();
            weaponId = int16_t(weaponHave[i].weaponId);
            if (weaponId == defaultWeaponNo || weaponId == defaultWeaponNo + 1)
                break;
            i++;
        }
        n = 1;
    L1:
        if (int8_t(Pointer<CDngStatusData>(w.shopParty)->partySize) - 1 < whoIsWeaponEquip)
            n = 1;
        if (int(shopMenu().heldGoods) >= 0)
            return 0;
        return n;
    }

    // void ShopMenuInit(int *, int, int): the shop opened: its had data (shopHaveItems, shopHaveWeapons,
    // shopHaveAttach), the pad's repeat and menu mode.
    DC_FUNCTION(0x1e7950, "ShopMenuInit__FPiii", void, ShopMenuInit, (int a0, int a1, int a2))
    {
        World &w = world();
        int menuCalcBufAlignment = MenuCalcBufAlignment(BtlMenuBufferSet(a2));
        shopCashBuffer().base = menuCalcBufAlignment;
        shopCashBuffer().size = int(edMenuBuffer().size) >> 1;
        shopCashBuffer().used = 0;
        w.shopParty = CSaveData_GetDngStatus(w.saveDataPtr);
        shopMenu().language = GetMenuLangFlag();
        StartReadBG();
        CDataAlloc2_1_Alloc(0x1d900b0, (LoadFileBGMenuData(0x29d150, menuCalcBufAlignment) >> 4) + 258);
        shopMenu().shopId = a1;
        shopMenu().initArg = a2;
        shopMenu().townBlock = *Pointer<uint16_t>(a0);
        shopMenu().texturesLoaded = 0;
        shopMenu().keeperBlock = *Pointer<uint16_t>(a0 + 4);
        shopMenu().keeperState = 1;
        shopMenu().fadeLevel = 0;
        shopMenu().focus = 1;
        InitPersonalBoardMode(w.shopParty, 0x1d900d8, 0, 0);
        w.shopHaveItems = 0x1d90108;
        w.shopHaveWeapons = 0x1d9011c;
        w.shopHaveAttach = 0x1d90214;
        shopMenu().goodsFirstRow = 0;
        shopMenu().half174 = 0;
        shopMenu().phaseFrames = 0;
        shopMenu().phase = 1;
        w.stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29d160, -1);
        CMenuItemStep_CheckItemVolume(0x1dabc10);
        shopDataMove().half02 = 65535;
        shopDataMove().destSlot = 65535;
        shopDataMove().boardSlot = 65535;
        shopDataMove().item = 65535;
        shopDataMove().y = 0;
        shopDataMove().x = 0;
        at_103568(0x1d90294, 0, 248);
        SetMenuTrushMark(w.shopParty + 17248);
        CGamePad_SetAutoRepeat(0x1cbc540, 61440, 30, 5);
        CGamePad_MenuModeOn(0x1cbc540, 120);
    }

    // void ShopMenuExit(): the shop closed: the pad's menu mode off.
    DC_FUNCTION(0x1e7ba0, "ShopMenuExit__Fv", void, ShopMenuExit, ())
    {
        World &w = world();
        Pointer<CDngStatusData> shopParty(w.shopParty);
        int n = shopParty.address + 17248;
        shopParty->byte4361 = 0;
        for (int i = 0; turn(i < 3); i++)
        {
            int n2 = (i << 1) + n;
            if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n2 + 2))) >= 132)
                Member(CDngStatusData, byte4361, uint32_t(n + 1)) += int8_t(uint8_t(Element(CDngStatusData, slotCounts, uint32_t(n2 + 8))));
        }
        for (int i2 = 0; turn(i2 < int8_t(Member(CDngStatusData, packSize, uint32_t(n)))); i2++)
        {
            if (int16_t(Element(CDngStatusData, items, uint32_t((i2 << 1) + n + 14))) >= 132)
                Member(CDngStatusData, byte4361, uint32_t(n + 1))++;
        }
        DeleteMenuTrushMark();
        commonMenuMes3().anchorMode = -1;
        atoraNameMes().maxRows = 4;
        CTextureManager_DeleteTextureBlock(0x1c75870, int16_t(shopMenu().townBlock));
        CTextureManager_DeleteTextureBlock(0x1c75870, int16_t(shopMenu().keeperBlock));
        CTextureManager_CleanUpTextureList(0x1c75870);
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
    }

    // void InitChargeShop(int *, int, int): the charge shop set up.
    DC_ROUTINE(0x1e8490, "InitChargeShop__FPiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e84b0: goto L1e84b0;
        case 0x1e851c: goto L1e851c;
        case 0x1e8608: goto L1e8608;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sd(r[5].ud[0]) < 100 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = sx(r[5].uw[0] - 0x64);
        }
        if (call.callGuest(8, 0x1e7950, 0x1e84b0)) // ShopMenuInit
            return;
    L1e84b0:
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).cursor = 0;
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).focus = static_cast<uint16_t>(1);
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(shopMenu(call.ram).cursor);
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        f[0] = bozo::ps2f::fromInt((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x154);
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).cursorX = f[0];
        r[2].ud[0] = 0x42f00000;
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).cursorY = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581f0, 0x1e851c)) // CSaveData::GetStockItem
            return;
    L1e851c:
        w.shopBag = r[2].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7800))));
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x1e8534; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[4].ud[0] = call.ctx->lo;
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = shopMenu(call.ram).goodsFirstRow;
        r[3].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
        r[2].ud[0] = sx(0x8au - r[3].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).goodsScrollY = f[0];
        f[1] = 0x42e40000;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[4].uw[0]));
        r[2].ud[0] = 0x430e0000;
        f[0] = bozo::fadd(call.ctx, r[2].uw[0], f[1]);
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).scrollBarPos = f[0];
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).half174 = static_cast<uint16_t>(0);
        r[4].ud[0] = sx(call.gpRelative(-0x6b58));
        r[5].ud[0] = sx(call.gpRelative(-0x6b54));
        r[6].ud[0] = sx(call.gpRelative(-0x6b4c));
        r[7].ud[0] = sx(call.gpRelative(-0x6b50));
        if (call.callGuest(8, 0x22e310, 0x1e8608)) // GetMainMenuRightHelpWinLangOffset
            return;
    L1e8608:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e8490, 0x1e84b0, 0x1e851c, 0x1e8608);

    // int ChargeShopKey(): the charge shop's keys.
    DC_ROUTINE(0x1e8910, "ChargeShopKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1e8954: goto L1e8954;
        case 0x1e8964: goto L1e8964;
        case 0x1e8978: goto L1e8978;
        case 0x1e8b08: goto L1e8b08;
        case 0x1e8b20: goto L1e8b20;
        case 0x1e8b3c: goto L1e8b3c;
        case 0x1e8b6c: goto L1e8b6c;
        case 0x1e8b88: goto L1e8b88;
        case 0x1e8bb0: goto L1e8bb0;
        case 0x1e8bc8: goto L1e8bc8;
        case 0x1e8bd4: goto L1e8bd4;
        case 0x1e8bf8: goto L1e8bf8;
        case 0x1e8c14: goto L1e8c14;
        case 0x1e8c30: goto L1e8c30;
        case 0x1e8c60: goto L1e8c60;
        case 0x1e8cac: goto L1e8cac;
        case 0x1e8cc0: goto L1e8cc0;
        case 0x1e8d50: goto L1e8d50;
        case 0x1e8d98: goto L1e8d98;
        case 0x1e8dac: goto L1e8dac;
        case 0x1e8e24: goto L1e8e24;
        case 0x1e8e38: goto L1e8e38;
        case 0x1e8ed4: goto L1e8ed4;
        case 0x1e8f00: goto L1e8f00;
        case 0x1e8f4c: goto L1e8f4c;
        case 0x1e8f5c: goto L1e8f5c;
        case 0x1e8f68: goto L1e8f68;
        case 0x1e8f84: goto L1e8f84;
        case 0x1e8fb4: goto L1e8fb4;
        case 0x1e9000: goto L1e9000;
        case 0x1e9018: goto L1e9018;
        case 0x1e9068: goto L1e9068;
        case 0x1e9090: goto L1e9090;
        case 0x1e90b8: goto L1e90b8;
        case 0x1e90d0: goto L1e90d0;
        case 0x1e9180: goto L1e9180;
        case 0x1e91ac: goto L1e91ac;
        case 0x1e91f8: goto L1e91f8;
        case 0x1e9208: goto L1e9208;
        case 0x1e9214: goto L1e9214;
        case 0x1e9230: goto L1e9230;
        case 0x1e924c: goto L1e924c;
        case 0x1e9274: goto L1e9274;
        case 0x1e92a4: goto L1e92a4;
        case 0x1e92c8: goto L1e92c8;
        case 0x1e92e0: goto L1e92e0;
        case 0x1e92ec: goto L1e92ec;
        case 0x1e9310: goto L1e9310;
        case 0x1e9328: goto L1e9328;
        case 0x1e9334: goto L1e9334;
        case 0x1e9368: goto L1e9368;
        case 0x1e93b0: goto L1e93b0;
        case 0x1e93d8: goto L1e93d8;
        case 0x1e93e0: goto L1e93e0;
        case 0x1e93e8: goto L1e93e8;
        case 0x1e93f0: goto L1e93f0;
        case 0x1e9410: goto L1e9410;
        case 0x1e946c: goto L1e946c;
        case 0x1e947c: goto L1e947c;
        case 0x1e9498: goto L1e9498;
        case 0x1e94a4: goto L1e94a4;
        case 0x1e94bc: goto L1e94bc;
        case 0x1e94f0: goto L1e94f0;
        case 0x1e9508: goto L1e9508;
        case 0x1e951c: goto L1e951c;
        case 0x1e9540: goto L1e9540;
        case 0x1e957c: goto L1e957c;
        case 0x1e958c: goto L1e958c;
        case 0x1e95a8: goto L1e95a8;
        case 0x1e95b4: goto L1e95b4;
        case 0x1e95d8: goto L1e95d8;
        case 0x1e9600: goto L1e9600;
        case 0x1e9624: goto L1e9624;
        case 0x1e9644: goto L1e9644;
        case 0x1e9690: goto L1e9690;
        case 0x1e96ac: goto L1e96ac;
        case 0x1e96c0: goto L1e96c0;
        case 0x1e96d8: goto L1e96d8;
        case 0x1e971c: goto L1e971c;
        case 0x1e9738: goto L1e9738;
        case 0x1e9754: goto L1e9754;
        case 0x1e9768: goto L1e9768;
        case 0x1e9784: goto L1e9784;
        case 0x1e97a8: goto L1e97a8;
        case 0x1e97cc: goto L1e97cc;
        case 0x1e97e0: goto L1e97e0;
        case 0x1e97f4: goto L1e97f4;
        case 0x1e9808: goto L1e9808;
        case 0x1e9830: goto L1e9830;
        case 0x1e9860: goto L1e9860;
        case 0x1e98a8: goto L1e98a8;
        case 0x1e98c4: goto L1e98c4;
        case 0x1e98e0: goto L1e98e0;
        case 0x1e9904: goto L1e9904;
        case 0x1e9920: goto L1e9920;
        case 0x1e9944: goto L1e9944;
        case 0x1e9b20: goto L1e9b20;
        case 0x1e9b58: goto L1e9b58;
        case 0x1e9b7c: goto L1e9b7c;
        case 0x1e9c28: goto L1e9c28;
        case 0x1e9c8c: goto L1e9c8c;
        case 0x1e9d68: goto L1e9d68;
        case 0x1e9dcc: goto L1e9dcc;
        case 0x1e9e88: goto L1e9e88;
        case 0x1e9ea8: goto L1e9ea8;
        default: break;
        }
        call.open(0x3c0, saves);
        r[16] = {};
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ee30, 0x1e8954)) // ReadBGSync
                return;
        L1e8954:
            if (r[2].ud[0] != 0)
                goto L1e9ea8;
            if (call.callGuest(8, 0x1e7cd0, 0x1e8964)) // ShopTextureLoadFix
                return;
        L1e8964:
            r[1].ud[0] = 0x1d90000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).shopId));
            r[4] = {};
            if (call.callGuest(8, 0x1e7fa0, 0x1e8978)) // ShopPersonReadStart
                return;
        L1e8978:
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
            if (r[3].ud[0] == 0)
                goto L1e9344;
            r[2].ud[0] = 0x18;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x19;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x12;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x11;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0xa;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 7;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 8;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 3;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 2;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 1;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    goto L1e9b20;
                                                }
                                                r[1].ud[0] = 0x1d90000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                                                r[1].ud[0] = 0x1d90000;
                                                shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(r[2].uw[0] + 0x8);
                                                r[1].ud[0] = 0x1d90000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                                                r[2].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 0x80;
                                                    r[1].ud[0] = 0x1d90000;
                                                    shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(r[2].uw[0]);
                                                }
                                                r[1].ud[0] = 0x1d90000;
                                                r[2].ud[0] = sx(shopMenu(call.ram).phaseFrames);
                                                r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
                                                if (r[1].ud[0] != 0)
                                                    goto L1e9b20;
                                                r[1].ud[0] = 0x1d90000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
                                                if (r[2].ud[0] == 0)
                                                    goto L1e9b20;
                                                r[1].ud[0] = 0x1d90000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                                                r[2].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
                                                if (r[2].ud[0] != 0)
                                                    goto L1e9b20;
                                                r[1].ud[0] = 0x1d90000;
                                                shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                                                goto L1e9b20;
                                            }
                                            r[1].ud[0] = 0x1d90000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                                            r[1].ud[0] = 0x1d90000;
                                            shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(r[2].uw[0] - 0x8);
                                            r[1].ud[0] = 0x1d90000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                                            if (sd(r[2].ud[0]) <= 0)
                                            {
                                                r[1].ud[0] = 0x1d90000;
                                                shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(0);
                                            }
                                            r[1].ud[0] = 0x1d90000;
                                            r[2].ud[0] = sx(shopMenu(call.ram).phaseFrames);
                                            r[1].ud[0] = sd(r[2].ud[0]) < 27 ? 1 : 0;
                                            if (r[1].ud[0] != 0)
                                                goto L1e9b20;
                                            r[1].ud[0] = 0x1d90000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                                            if (sd(r[2].ud[0]) > 0)
                                                goto L1e9b20;
                                            r[16].ud[0] = 1;
                                            goto L1e9b20;
                                        }
                                        r[1].ud[0] = 0x1da0000;
                                        commonMenuMes3(call.ram).endCursor = 1;
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 0xf000;
                                        if (call.callGuest(8, 0x12b870, 0x1e8b08)) // CGamePad::Down
                                            return;
                                    L1e8b08:
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            if (call.callGuest(8, 0x12b430, 0x1e8b20)) // CGamePad::AllOn
                                                return;
                                        L1e8b20:
                                            if (r[2].ud[0] == 0)
                                                goto L1e9b20;
                                        }
                                        r[1].ud[0] = 0x1d90000;
                                        shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                                        r[4].ud[0] = 2;
                                        if (call.callGuest(8, 0x22cef0, 0x1e8b3c)) // ComMenuSePlay
                                            return;
                                    L1e8b3c:
                                        r[1].ud[0] = 0x1da0000;
                                        commonMenuMes3(call.ram).endCursor = 0;
                                        goto L1e9b20;
                                    }
                                    r[1].ud[0] = 0x1da0000;
                                    commonMenuMes3(call.ram).endCursor = 1;
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0xf000;
                                    if (call.callGuest(8, 0x12b870, 0x1e8b6c)) // CGamePad::Down
                                        return;
                                L1e8b6c:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1d90000;
                                        shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                                        r[4].ud[0] = 2;
                                        if (call.callGuest(8, 0x22cef0, 0x1e8b88)) // ComMenuSePlay
                                            return;
                                    L1e8b88:
                                        r[1].ud[0] = 0x1da0000;
                                        commonMenuMes3(call.ram).endCursor = 0;
                                    }
                                }
                            }
                            r[1].ud[0] = 0x1da0000;
                            commonMenuMes3(call.ram).endCursor = 1;
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x60;
                            if (call.callGuest(8, 0x12b870, 0x1e8bb0)) // CGamePad::Down
                                return;
                        L1e8bb0:
                            if (r[2].ud[0] == 0)
                                goto L1e9b20;
                            r[4] = {};
                            r[5] = {};
                            if (call.callGuest(8, 0x1e71d0, 0x1e8bc8)) // SetItemShopTalkMode
                                return;
                        L1e8bc8:
                            r[4].ud[0] = 2;
                            if (call.callGuest(8, 0x22cef0, 0x1e8bd4)) // ComMenuSePlay
                                return;
                        L1e8bd4:
                            r[1].ud[0] = 0x1da0000;
                            commonMenuMes3(call.ram).endCursor = 0;
                            goto L1e9b20;
                        }
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x20;
                        if (call.callGuest(8, 0x12b870, 0x1e8bf8)) // CGamePad::Down
                            return;
                    L1e8bf8:
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1d90000;
                            shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                            r[4].ud[0] = 2;
                            if (call.callGuest(8, 0x22cef0, 0x1e8c14)) // ComMenuSePlay
                                return;
                        L1e8c14:
                            goto L1e9b20;
                        }
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 0x50;
                        if (call.callGuest(8, 0x12b870, 0x1e8c30)) // CGamePad::Down
                            return;
                    L1e8c30:
                        if (r[2].ud[0] == 0)
                            goto L1e9b20;
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopDataMove(call.ram).boardSlot));
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[5].ud[0] = static_cast<uint64_t>(w.shopNoInput);
                            r[2].ud[0] = 0x1d90000;
                            r[4].ud[0] = 0x1d90280;
                            r[6].ud[0] = 1;
                            if (call.callGuest(8, 0x1e69a0, 0x1e8c60)) // ShopIconMove::IconAutoMove
                                return;
                        L1e8c60:
                            r[2].ud[0] = sx(0xffffffff);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).half02 = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).destSlot = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).boardSlot = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).item = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).y = 0;
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).x = 0;
                            r[2].ud[0] = 0x1d90000;
                            r[4].ud[0] = 0x1d90294;
                            r[5] = {};
                            r[6].ud[0] = 0xf8;
                            if (call.callGuest(8, 0x103568, 0x1e8cac)) // memset
                                return;
                        }
                    L1e8cac:
                        r[4].ud[0] = sx(w.shopBag);
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(shopMenu(call.ram).bagTab);
                        if (call.callGuest(8, 0x23ff90, 0x1e8cc0)) // CStockItem::GetNowModeSpace
                            return;
                    L1e8cc0:
                        r[17] = r[2];
                        r[1].ud[0] = 0x1d90000;
                        r[3].ud[0] = shopMenu(call.ram).goodsFirstRow;
                        r[18].ud[0] = sx(r[17].uw[0] - ((r[3].uw[0] << 2) + r[3].uw[0]));
                        r[1].ud[0] = 0x1d90000;
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(shopMenu(call.ram).cursor)));
                        r[1].ud[0] = 0x1d90000;
                        r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    goto L1e8e38;
                                }
                                r[3].ud[0] = sx(w.shopParty + 0x4360);
                                r[2].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 48) >> 48);
                                r[2].ud[0] = sx((r[2].uw[0] << 1) + r[3].uw[0]);
                                r[20].ud[0] = sx(r[2].uw[0] + 0xe);
                                r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[2].uw[0] + 0xe)));
                                r[21].ud[0] = sx(r[2].uw[0] + 0xdc);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[2].uw[0] + 0xdc)));
                                DC_MEMBER(ChargeShopKeyFrame, iconData[0], call.ram, call.sp() + 0x90) = r[2].uw[0];
                                r[2].ud[0] = 0x2a0000;
                                r[4].ud[0] = 0x29d230;
                                r[5].ud[0] = sx(DC_MEMBER(ChargeShopKeyFrame, iconData[0], call.ram, call.sp() + 0x90));
                                if (call.callGuest(8, 0x104698, 0x1e8d50)) // printf
                                    return;
                            L1e8d50:
                                r[2].ud[0] = sx(0xffffffff);
                                DC_ELEMENT(CDngStatusData, items, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[21].uw[0]) = static_cast<uint16_t>(0);
                                goto L1e8e38;
                            }
                            r[3].ud[0] = sx((w.shopParty + 0x504) + 0x7ff8);
                            r[2].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 48) >> 48);
                            r[2].ud[0] = sx(r[2].uw[0] << 5);
                            r[20].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[20].uw[0])));
                            r[4].ud[0] = sx(call.sp() + 0x90);
                            r[5] = r[20];
                            r[6].ud[0] = 0x20;
                            if (call.callGuest(8, 0x1033b0, 0x1e8d98)) // memcpy
                                return;
                        L1e8d98:
                            r[4] = r[20];
                            r[5] = {};
                            r[6].ud[0] = 0x20;
                            if (call.callGuest(8, 0x103568, 0x1e8dac)) // memset
                                return;
                        L1e8dac:
                        }
                        else
                        {
                            r[5].ud[0] = sx(w.shopParty);
                            r[6].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 48) >> 48);
                            r[2].ud[0] = 0xa;
                            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
                            if (r[2].ud[0] == 0)
                            {
                                call.ctx->pc = 0x1e8dd0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                            }
                            r[3].ud[0] = call.ctx->lo;
                            r[2].ud[0] = 0xaa8;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                            r[4].ud[0] = sx((r[5].uw[0] + r[2].uw[0]) + 0x450c);
                            r[2].ud[0] = 0xa;
                            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
                            r[3].ud[0] = call.ctx->hi;
                            r[2].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                            r[20].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                            r[4].ud[0] = sx(call.sp() + 0x90);
                            r[5] = r[20];
                            r[6].ud[0] = 0xf8;
                            if (call.callGuest(8, 0x1033b0, 0x1e8e24)) // memcpy
                                return;
                        L1e8e24:
                            r[4] = r[20];
                            r[5] = {};
                            r[6].ud[0] = 0xf8;
                            if (call.callGuest(8, 0x103568, 0x1e8e38)) // memset
                                return;
                        }
                    L1e8e38:
                        r[1].ud[0] = 0x1d90000;
                        r[4].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[2].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x1e8e50; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[3].ud[0] = call.ctx->lo;
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(r[3].uw[0] - shopMenu(call.ram).bagFirstRow);
                        r[2].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                        r[3].ud[0] = call.ctx->hi;
                        r[3].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x156);
                        f[12] = bozo::ps2f::fromInt(r[3].uw[0]);
                        f[0] = (((r[5].uw[0] << 2) + r[5].uw[0]) << 3) + 0x94;
                        f[13] = bozo::ps2f::fromInt(f[0]);
                        r[2].ud[0] = 0x1d90000;
                        r[4].ud[0] = 0x1d90280;
                        r[5] = r[17];
                        r[6] = r[18];
                        r[7] = r[19];
                        r[8].ud[0] = sx(call.sp() + 0x90);
                        r[9].ud[0] = 1;
                        if (call.callGuest(8, 0x1e6930, 0x1e8ed4)) // ShopIconMove::IconMoveTarSet
                            return;
                    L1e8ed4:
                        if (sd(r[18].ud[0]) >= 0)
                        {
                            r[2].ud[0] = sd(r[18].ud[0]) < 20 ? 1 : 0;
                            if (r[2].ud[0] != 0)
                                goto L1e8f4c;
                        }
                        r[5].ud[0] = static_cast<uint64_t>(w.shopNoInput);
                        r[2].ud[0] = 0x1d90000;
                        r[4].ud[0] = 0x1d90280;
                        r[6].ud[0] = 1;
                        if (call.callGuest(8, 0x1e69a0, 0x1e8f00)) // ShopIconMove::IconAutoMove
                            return;
                    L1e8f00:
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).half02 = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).destSlot = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).boardSlot = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).item = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).y = 0;
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).x = 0;
                        r[2].ud[0] = 0x1d90000;
                        r[4].ud[0] = 0x1d90294;
                        r[5] = {};
                        r[6].ud[0] = 0xf8;
                        if (call.callGuest(8, 0x103568, 0x1e8f4c)) // memset
                            return;
                    L1e8f4c:
                        r[4] = {};
                        r[5] = {};
                        if (call.callGuest(8, 0x1e71d0, 0x1e8f5c)) // SetItemShopTalkMode
                            return;
                    L1e8f5c:
                        r[4].ud[0] = 1;
                        if (call.callGuest(8, 0x22cef0, 0x1e8f68)) // ComMenuSePlay
                            return;
                    L1e8f68:
                        goto L1e9b20;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x50;
                    if (call.callGuest(8, 0x12b870, 0x1e8f84)) // CGamePad::Down
                        return;
                L1e8f84:
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopDataMove(call.ram).boardSlot));
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[5].ud[0] = static_cast<uint64_t>(w.shopNoInput);
                            r[2].ud[0] = 0x1d90000;
                            r[4].ud[0] = 0x1d90280;
                            r[6].ud[0] = 1;
                            if (call.callGuest(8, 0x1e69a0, 0x1e8fb4)) // ShopIconMove::IconAutoMove
                                return;
                        L1e8fb4:
                            r[2].ud[0] = sx(0xffffffff);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).half02 = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).destSlot = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).boardSlot = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).item = static_cast<uint16_t>(r[2].uw[0]);
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).y = 0;
                            r[1].ud[0] = 0x1d90000;
                            shopDataMove(call.ram).x = 0;
                            r[2].ud[0] = 0x1d90000;
                            r[4].ud[0] = 0x1d90294;
                            r[5] = {};
                            r[6].ud[0] = 0xf8;
                            if (call.callGuest(8, 0x103568, 0x1e9000)) // memset
                                return;
                        }
                    L1e9000:
                        DC_MEMBER(ChargeShopKeyFrame, goodItem, call.ram, call.sp() + 0x3bc) = static_cast<uint16_t>(0);
                        r[4].ud[0] = sx(call.sp() + 0x190);
                        r[5] = {};
                        r[6].ud[0] = 0xf8;
                        if (call.callGuest(8, 0x103568, 0x1e9018)) // memset
                            return;
                    L1e9018:
                        r[1].ud[0] = 0x1d90000;
                        r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    goto L1e90c0;
                                }
                                DC_MEMBER(ChargeShopKeyFrame, goodCount, call.ram, call.sp() + 0x3be) = static_cast<uint16_t>(0);
                                r[4].ud[0] = sx(w.shopBag);
                                r[1].ud[0] = 0x1d90000;
                                r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                                r[6].ud[0] = sx(call.sp() + 0x3bc);
                                r[7].ud[0] = sx(call.sp() + 0x3be);
                                if (call.callGuest(8, 0x23f6c0, 0x1e9068)) // CStockItem::SetItemToPos
                                    return;
                            L1e9068:
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ChargeShopKeyFrame, goodCount, call.ram, call.sp() + 0x3be)));
                                DC_MEMBER(ChargeShopKeyFrame, bagData[0], call.ram, call.sp() + 0x190) = r[2].uw[0];
                                goto L1e90c0;
                            }
                            r[4].ud[0] = sx(w.shopBag);
                            r[1].ud[0] = 0x1d90000;
                            r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                            r[6].ud[0] = sx(call.sp() + 0x190);
                            if (call.callGuest(8, 0x23f7d0, 0x1e9090)) // CStockItem::SetAttachToPos
                                return;
                        L1e9090:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(ChargeShopKeyFrame, bagData[0], call.ram, call.sp() + 0x190))));
                            DC_MEMBER(ChargeShopKeyFrame, goodItem, call.ram, call.sp() + 0x3bc) = static_cast<uint16_t>(r[2].uw[0]);
                        }
                        else
                        {
                            r[4].ud[0] = sx(w.shopBag);
                            r[1].ud[0] = 0x1d90000;
                            r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                            r[6].ud[0] = sx(call.sp() + 0x190);
                            if (call.callGuest(8, 0x23f710, 0x1e90b8)) // CStockItem::SetWepToPos
                                return;
                        L1e90b8:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(ChargeShopKeyFrame, bagData[0], call.ram, call.sp() + 0x190))));
                            DC_MEMBER(ChargeShopKeyFrame, goodItem, call.ram, call.sp() + 0x3bc) = static_cast<uint16_t>(r[2].uw[0]);
                        }
                    L1e90c0:
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ChargeShopKeyFrame, goodItem, call.ram, call.sp() + 0x3bc)));
                        r[5].ud[0] = sx(call.sp() + 0x3b8);
                        if (call.callGuest(8, 0x2315c0, 0x1e90d0)) // GetBoardSpace
                            return;
                    L1e90d0:
                        r[1].ud[0] = 0x1d90000;
                        r[4].ud[0] = sx(shopMenu(call.ram).bagFirstRow);
                        r[17].ud[0] = sx(r[2].uw[0] - ((r[4].uw[0] << 2) + r[4].uw[0]));
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[3].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
                        if (r[3].ud[0] == 0)
                        {
                            call.ctx->pc = 0x1e90fc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[4].ud[0] = call.ctx->lo;
                        r[1].ud[0] = 0x1d90000;
                        r[3].ud[0] = shopMenu(call.ram).goodsFirstRow;
                        r[6].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
                        r[3].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
                        r[4].ud[0] = call.ctx->hi;
                        f[12] = bozo::ps2f::fromInt((((r[4].uw[0] << 2) + r[4].uw[0]) << 3) + 0x34);
                        f[0] = (((r[6].uw[0] << 2) + r[6].uw[0]) << 3) + 0x94;
                        f[13] = bozo::ps2f::fromInt(f[0]);
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ChargeShopKeyFrame, goodItem, call.ram, call.sp() + 0x3bc)));
                        r[3].ud[0] = 0x1d90000;
                        r[4].ud[0] = 0x1d90280;
                        r[5] = r[2];
                        r[6] = r[17];
                        r[8].ud[0] = sx(call.sp() + 0x190);
                        r[9] = {};
                        if (call.callGuest(8, 0x1e6930, 0x1e9180)) // ShopIconMove::IconMoveTarSet
                            return;
                    L1e9180:
                        if (sd(r[17].ud[0]) >= 0)
                        {
                            r[2].ud[0] = sd(r[17].ud[0]) < 20 ? 1 : 0;
                            if (r[2].ud[0] != 0)
                                goto L1e91f8;
                        }
                        r[5].ud[0] = static_cast<uint64_t>(w.shopNoInput);
                        r[2].ud[0] = 0x1d90000;
                        r[4].ud[0] = 0x1d90280;
                        r[6].ud[0] = 1;
                        if (call.callGuest(8, 0x1e69a0, 0x1e91ac)) // ShopIconMove::IconAutoMove
                            return;
                    L1e91ac:
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).half02 = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).destSlot = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).boardSlot = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).item = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).y = 0;
                        r[1].ud[0] = 0x1d90000;
                        shopDataMove(call.ram).x = 0;
                        r[2].ud[0] = 0x1d90000;
                        r[4].ud[0] = 0x1d90294;
                        r[5] = {};
                        r[6].ud[0] = 0xf8;
                        if (call.callGuest(8, 0x103568, 0x1e91f8)) // memset
                            return;
                    L1e91f8:
                        r[4] = {};
                        r[5] = {};
                        if (call.callGuest(8, 0x1e71d0, 0x1e9208)) // SetItemShopTalkMode
                            return;
                    L1e9208:
                        r[4].ud[0] = 1;
                        if (call.callGuest(8, 0x22cef0, 0x1e9214)) // ComMenuSePlay
                            return;
                    L1e9214:
                        goto L1e9b20;
                    }
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x20;
                    if (call.callGuest(8, 0x12b870, 0x1e9230)) // CGamePad::Down
                        return;
                L1e9230:
                    if (r[2].ud[0] == 0)
                        goto L1e9b20;
                    r[1].ud[0] = 0x1d90000;
                    shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1e924c)) // ComMenuSePlay
                        return;
                L1e924c:
                    goto L1e9b20;
                }
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).endCursor = 1;
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x60;
                if (call.callGuest(8, 0x12b870, 0x1e9274)) // CGamePad::Down
                    return;
            L1e9274:
                if (r[2].ud[0] == 0)
                    goto L1e9b20;
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).phase = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).phaseFrames = 0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).endCursor = 0;
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x1e92a4)) // ComMenuSePlay
                    return;
            L1e92a4:
            }
            else
            {
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).endCursor = 0;
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x1e92c8)) // CGamePad::Down
                    return;
            L1e92c8:
                if (r[2].ud[0] != 0)
                {
                    r[4] = {};
                    r[5] = {};
                    if (call.callGuest(8, 0x1e71d0, 0x1e92e0)) // SetItemShopTalkMode
                        return;
                L1e92e0:
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x22cef0, 0x1e92ec)) // ComMenuSePlay
                        return;
                L1e92ec:
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes3(call.ram).endCursor = 0;
                    goto L1e9b20;
                }
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x12b870, 0x1e9310)) // CGamePad::Down
                    return;
            L1e9310:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 0x19;
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x1e71d0, 0x1e9328)) // SetItemShopTalkMode
                        return;
                L1e9328:
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1e9334)) // ComMenuSePlay
                        return;
                L1e9334:
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes3(call.ram).endCursor = 0;
                    goto L1e9b20;
                L1e9344:
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).keeperState));
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).shopId));
                        r[4] = {};
                        if (call.callGuest(8, 0x1e8040, 0x1e9368)) // ShopPersonBuild
                            return;
                    L1e9368:
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).keeperState = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[1].ud[0] = 0x1d90000;
                    r[23].ud[0] = sx(shopMenu(call.ram).bagTab);
                    r[1].ud[0] = 0x1d90000;
                    r[22].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[17] = {};
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L1e97e0;
                        }
                        if (call.callGuest(8, 0x1e9ee0, 0x1e93b0)) // ChargeSelectKey
                            return;
                    L1e93b0:
                        r[17] = r[2];
                    }
                    else
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x22e9b0, 0x1e93d8)) // BoardModeChangeKey
                                return;
                        L1e93d8:
                            if (call.callGuest(8, 0x22eae0, 0x1e93e0)) // PersonalBoardLimmitCheck
                                return;
                        L1e93e0:
                            if (call.callGuest(8, 0x1e8620, 0x1e93e8)) // ChargeShopLimmitCheck
                                return;
                        }
                    L1e93e8:
                        if (call.callGuest(8, 0x22ec80, 0x1e93f0)) // PersonalBoardKeySub
                            return;
                    L1e93f0:
                        r[17] = r[2];
                        if (r[17].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x40;
                            if (call.callGuest(8, 0x12b870, 0x1e9410)) // CGamePad::Down
                                return;
                        L1e9410:
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(w.shopHaveItems);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                r[2].ud[0] = 0x1d90000;
                                r[18].ud[0] = 0x1d900d8;
                                r[3].ud[0] = sx(shopMenu(call.ram).sideColumn);
                                r[2].ud[0] = 1;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 2;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        goto L1e97e0;
                                    }
                                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 48) >> 48);
                                    r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[4] = r[2];
                                        if (call.callGuest(8, 0x22cef0, 0x1e946c)) // ComMenuSePlay
                                            return;
                                    L1e946c:
                                        goto L1e97e0;
                                    }
                                    if (call.callGuest(8, 0x2311a0, 0x1e947c)) // IsEnableTrushThrow
                                        return;
                                L1e947c:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 1;
                                        half(call, r[18].uw[0] + 0x1c) = static_cast<uint16_t>(r[2].uw[0]);
                                        word(call, r[18].uw[0] + 0x20) = 0;
                                        if (call.callGuest(8, 0x1e6fd0, 0x1e9498)) // InitAllHaveData
                                            return;
                                    }
                                L1e9498:
                                    r[4].ud[0] = 2;
                                    if (call.callGuest(8, 0x22cef0, 0x1e94a4)) // ComMenuSePlay
                                        return;
                                L1e94a4:
                                    goto L1e97e0;
                                }
                                r[1].ud[0] = 0x1d90000;
                                r[4].ud[0] = sx(shopMenu(call.ram).cursor);
                                if (call.callGuest(8, 0x22f4d0, 0x1e94bc)) // PersonalBoardItemGetorSwap
                                    return;
                            L1e94bc:
                                if (r[2].ud[0] != 0)
                                {
                                    r[3].ud[0] = sx(w.shopHaveItems);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                    r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 1;
                                        DC_FIELD(HaveItem, source, call.ram, r[3].uw[0]) = r[2].uw[0];
                                    }
                                    else
                                    {
                                        if (call.callGuest(8, 0x1e6fd0, 0x1e94f0)) // InitAllHaveData
                                            return;
                                    L1e94f0:
                                        r[2].ud[0] = sx(0xffffffff);
                                        r[1].ud[0] = 0x1d90000;
                                        shopMenu(call.ram).heldGoods = r[2].uw[0];
                                    }
                                    r[4].ud[0] = 1;
                                    if (call.callGuest(8, 0x22cef0, 0x1e9508)) // ComMenuSePlay
                                        return;
                                L1e9508:
                                    goto L1e97e0;
                                }
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1e951c)) // ComMenuSePlay
                                    return;
                            L1e951c:
                                goto L1e97e0;
                            }
                        }
                        if (r[17].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x80;
                            if (call.callGuest(8, 0x12b870, 0x1e9540)) // CGamePad::Down
                                return;
                        L1e9540:
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1d90000;
                                r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                                r[2].ud[0] = 2;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    if (r[3].ud[0] != 0)
                                    {
                                        goto L1e95a8;
                                    }
                                    r[2].ud[0] = sx(w.shopParty);
                                    r[4].ud[0] = sx(r[2].uw[0] + 0x4360);
                                    if (call.callGuest(8, 0x231a40, 0x1e957c)) // SeitonItemBoard
                                        return;
                                L1e957c:
                                    r[2].ud[0] = sx(w.shopParty);
                                    r[4].ud[0] = sx(r[2].uw[0] + 0x4360);
                                    if (call.callGuest(8, 0x22e660, 0x1e958c)) // SetMenuTrushMark
                                        return;
                                L1e958c:
                                }
                                else
                                {
                                    r[2].ud[0] = sx(w.shopParty);
                                    r[4].ud[0] = sx((r[2].uw[0] + 0x504) + 0x7ff8);
                                    if (call.callGuest(8, 0x231d90, 0x1e95a8)) // SeitonAttachBoard
                                        return;
                                }
                            L1e95a8:
                                r[4].ud[0] = 1;
                                if (call.callGuest(8, 0x22cef0, 0x1e95b4)) // ComMenuSePlay
                                    return;
                            L1e95b4:
                                goto L1e97e0;
                            }
                        }
                        if (r[17].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x10;
                            if (call.callGuest(8, 0x12b870, 0x1e95d8)) // CGamePad::Down
                                return;
                        L1e95d8:
                            if (r[2].ud[0] != 0)
                            {
                                r[18].ud[0] = 1;
                                r[1].ud[0] = 0x1d90000;
                                r[2].ud[0] = sx(shopMenu(call.ram).sideColumn);
                                r[4].ud[0] = 2;
                                if (r[2].ud[0] == r[4].ud[0])
                                {
                                    if (call.callGuest(8, 0x22cef0, 0x1e9600)) // ComMenuSePlay
                                        return;
                                L1e9600:
                                    goto L1e97e0;
                                }
                                r[2].ud[0] = sx(w.shopHaveItems);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    if (call.callGuest(8, 0x22cef0, 0x1e9624)) // ComMenuSePlay
                                        return;
                                L1e9624:
                                    goto L1e97e0;
                                }
                                r[1].ud[0] = 0x1d90000;
                                r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
                                r[1].ud[0] = 0x1d90000;
                                r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                                if (call.callGuest(8, 0x2314e0, 0x1e9644)) // SearchBoardNowPosItemExist
                                    return;
                            L1e9644:
                                r[19].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
                                r[1].ud[0] = 0x1d90000;
                                r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                                r[2] = r[18];
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 2;
                                    if (r[3].ud[0] == r[2].ud[0])
                                        goto L1e9720;
                                    if (r[3].ud[0] == 0)
                                        goto L1e9720;
                                }
                                else
                                {
                                    r[21].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 48) >> 48);
                                    r[4] = r[21];
                                    if (call.callGuest(8, 0x231e90, 0x1e9690)) // WhoIsWeaponEquip
                                        return;
                                L1e9690:
                                    r[20] = r[2];
                                    r[1].ud[0] = sd(r[21].ud[0]) < 257 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[4].ud[0] = 2;
                                        if (call.callGuest(8, 0x22cef0, 0x1e96ac)) // ComMenuSePlay
                                            return;
                                    L1e96ac:
                                        goto L1e9720;
                                    }
                                    r[4] = r[21];
                                    if (call.callGuest(8, 0x1f3dc0, 0x1e96c0)) // IsDefaultWeapon
                                        return;
                                L1e96c0:
                                    if (r[20].ud[0] == r[2].ud[0])
                                    {
                                        r[4].ud[0] = 7;
                                        r[5] = r[18];
                                        if (call.callGuest(8, 0x1e71d0, 0x1e96d8)) // SetItemShopTalkMode
                                            return;
                                    L1e96d8:
                                        r[18] = {};
                                    }
                                    r[2].ud[0] = sx(r[20].uw[0] + w.shopParty);
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340)));
                                    r[1].ud[0] = 0x1d90000;
                                    r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                                    r[2].ud[0] = 0xa;
                                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                    r[2].ud[0] = call.ctx->hi;
                                    if (r[2].ud[0] == r[4].ud[0])
                                    {
                                        r[4].ud[0] = 7;
                                        r[5].ud[0] = 1;
                                        if (call.callGuest(8, 0x1e71d0, 0x1e971c)) // SetItemShopTalkMode
                                            return;
                                    L1e971c:
                                        r[18] = {};
                                    }
                                }
                            L1e9720:
                                if (r[18].ud[0] != 0)
                                {
                                    r[4].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 48) >> 48);
                                    if (call.callGuest(8, 0x1e7840, 0x1e9738)) // IsEnableCharge
                                        return;
                                L1e9738:
                                    r[18] = r[2];
                                    if (r[18].ud[0] == 0)
                                    {
                                        r[4].ud[0] = 7;
                                        r[5].ud[0] = 1;
                                        if (call.callGuest(8, 0x1e71d0, 0x1e9754)) // SetItemShopTalkMode
                                            return;
                                    }
                                }
                            L1e9754:
                                r[4].ud[0] = sx(w.shopBag);
                                r[1].ud[0] = 0x1d90000;
                                r[5].ud[0] = sx(shopMenu(call.ram).bagTab);
                                if (call.callGuest(8, 0x23ff90, 0x1e9768)) // CStockItem::GetNowModeSpace
                                    return;
                            L1e9768:
                                if (sd(r[2].ud[0]) < 0)
                                {
                                    r[18] = {};
                                    r[4].ud[0] = 8;
                                    r[5].ud[0] = 1;
                                    if (call.callGuest(8, 0x1e71d0, 0x1e9784)) // SetItemShopTalkMode
                                        return;
                                }
                            L1e9784:
                                r[2].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0] << 48) >> 48);
                                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[4] = {};
                                    r[5] = {};
                                    if (call.callGuest(8, 0x1e71d0, 0x1e97a8)) // SetItemShopTalkMode
                                        return;
                                L1e97a8:
                                    r[18] = {};
                                }
                                if (r[18].ud[0] != 0)
                                {
                                    r[2].ud[0] = 0x11;
                                    r[1].ud[0] = 0x1d90000;
                                    shopMenu(call.ram).phase = static_cast<uint16_t>(r[2].uw[0]);
                                    r[4].ud[0] = 1;
                                    if (call.callGuest(8, 0x22cef0, 0x1e97cc)) // ComMenuSePlay
                                        return;
                                L1e97cc:
                                    goto L1e97e0;
                                }
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x1e97e0)) // ComMenuSePlay
                                    return;
                            }
                        }
                    }
                L1e97e0:
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x20;
                    if (call.callGuest(8, 0x12b870, 0x1e97f4)) // CGamePad::Down
                        return;
                L1e97f4:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 2;
                        if (call.callGuest(8, 0x22cef0, 0x1e9808)) // ComMenuSePlay
                            return;
                    L1e9808:
                        r[7].ud[0] = sx(w.shopHaveItems);
                        r[6].ud[0] = sx(r[7].uw[0] + 0x10);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[7].uw[0])));
                        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4].ud[0] = 0x18;
                            r[5].ud[0] = 1;
                            if (call.callGuest(8, 0x1e71d0, 0x1e9830)) // SetItemShopTalkMode
                                return;
                        L1e9830:
                            goto L1e9944;
                        }
                        r[3].ud[0] = sx(DC_FIELD(HaveItem, source, call.ram, r[7].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1e9944;
                            }
                            if (call.callGuest(8, 0x22f550, 0x1e9860)) // PersonalBoardItemCancel
                                return;
                        L1e9860:
                            goto L1e9944;
                        }
                        r[3].ud[0] = sx(DC_FIELD(HaveItem, kind, call.ram, r[7].uw[0]));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    goto L1e9928;
                                }
                                r[4].ud[0] = sx(w.shopBag);
                                r[5].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[7].uw[0]));
                                r[7].ud[0] = sx(r[7].uw[0] + 0x12);
                                if (call.callGuest(8, 0x23f6c0, 0x1e98a8)) // CStockItem::SetItemToPos
                                    return;
                            L1e98a8:
                                goto L1e9928;
                            }
                            r[4].ud[0] = sx(w.shopBag);
                            r[5].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[7].uw[0]));
                            r[6].ud[0] = sx(call.sp() + 0x290);
                            if (call.callGuest(8, 0x23f790, 0x1e98c4)) // CStockItem::GetWeaponInfo
                                return;
                        L1e98c4:
                            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, call.sp() + 0x290)));
                            r[2].ud[0] = sx(w.shopHaveItems);
                            r[4].ud[0] = sx(w.shopBag);
                            r[5].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]));
                            r[6].ud[0] = sx(w.shopHaveWeapons);
                            if (call.callGuest(8, 0x23f710, 0x1e98e0)) // CStockItem::SetWepToPos
                                return;
                        L1e98e0:
                            r[2].ud[0] = sx(w.shopHaveItems);
                            DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                        }
                        else
                        {
                            r[4].ud[0] = sx(w.shopBag);
                            r[5].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[7].uw[0]));
                            r[6].ud[0] = sx(call.sp() + 0x390);
                            if (call.callGuest(8, 0x23f850, 0x1e9904)) // CStockItem::GetAttachInfo
                                return;
                        L1e9904:
                            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, call.sp() + 0x390)));
                            r[2].ud[0] = sx(w.shopHaveItems);
                            r[4].ud[0] = sx(w.shopBag);
                            r[5].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]));
                            r[6].ud[0] = sx(w.shopHaveAttach);
                            if (call.callGuest(8, 0x23f7d0, 0x1e9920)) // CStockItem::SetAttachToPos
                                return;
                        L1e9920:
                            r[2].ud[0] = sx(w.shopHaveItems);
                            DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                        }
                    L1e9928:
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            if (call.callGuest(8, 0x1e6fd0, 0x1e9944)) // InitAllHaveData
                                return;
                        }
                    }
                L1e9944:
                    r[2].ud[0] = 1;
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        if (r[17].ud[0] == 0)
                            goto L1e99b4;
                    }
                    else
                    {
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).focus = static_cast<uint16_t>(0);
                        r[1].ud[0] = 0x1d90000;
                        r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[2].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x1e9980; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[3].ud[0] = call.ctx->lo;
                        r[1].ud[0] = 0x1d90000;
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                        r[3].ud[0] = sx(r[2].uw[0] + (r[3].uw[0] - shopMenu(call.ram).bagFirstRow));
                        r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) + 0x4);
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).cursor = r[2].uw[0];
                    }
                L1e99b4:
                    r[1].ud[0] = 0x1d90000;
                    r[6].ud[0] = sx(shopMenu(call.ram).cursor);
                    if (r[22].ud[0] == r[6].ud[0])
                    {
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = sx(shopMenu(call.ram).bagTab);
                        if (r[23].ud[0] == r[2].ud[0])
                            goto L1e9b20;
                    }
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = sx(call.gpRelative(-0x7800) + (shopMenu(call.ram).bagTab << 1));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                    r[1].ud[0] = 0x1d90000;
                    r[4].ud[0] = shopMenu(call.ram).goodsFirstRow;
                    r[2].ud[0] = 5;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1e9a04; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[5].ud[0] = call.ctx->lo;
                    r[2].ud[0] = sx(r[5].uw[0] - 0x4);
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[2] = {};
                    }
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x1e9a38; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[2].ud[0] = call.ctx->lo;
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[2].uw[0] - 0x3);
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                        if (sd(r[2].ud[0]) < 0)
                        {
                            r[1].ud[0] = 0x1d90000;
                            shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(0);
                        }
                        r[1].ud[0] = 0x1d90000;
                        r[3].ud[0] = shopMenu(call.ram).goodsFirstRow;
                        r[3].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
                        r[2].ud[0] = sx(0x8au - r[3].uw[0]);
                        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).goodsScrollY = f[0];
                        if (sd(r[5].ud[0]) <= 0)
                        {
                            r[5].ud[0] = 4;
                        }
                        f[1] = 0x42e40000;
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                        }
                        else
                        {
                            r[3].ud[0] = sx(r[2].uw[0] >> 1);
                            r[2].ud[0] = r[2].ud[0] & 0x1;
                            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
                            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
                        }
                        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                        f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[5].uw[0]));
                        r[2].ud[0] = 0x430e0000;
                        f[0] = bozo::fadd(call.ctx, r[2].uw[0], f[1]);
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).scrollBarPos = f[0];
                    }
                    r[4] = {};
                    if (call.callGuest(8, 0x22cef0, 0x1e9b20)) // ComMenuSePlay
                        return;
                }
            }
        L1e9b20:
            r[17] = {};
            r[18] = {};
            r[19] = {};
            r[20].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1d90000;
            r[21].ud[0] = sx(shopMenu(call.ram).cursor);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
            r[2].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[18] = r[4];
                if (call.callGuest(8, 0x1d0dd0, 0x1e9b58)) // GetCommonItemInfo
                    return;
            L1e9b58:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                    r[17].ud[0] = sx(r[2].uw[0] + 0x1f4);
                    goto L1e9b70;
                }
            L1e9b70:
                r[4].ud[0] = sx(w.shopHaveAttach);
                if (call.callGuest(8, 0x2260b0, 0x1e9b7c)) // GetAttachVolumeForMsg
                    return;
            L1e9b7c:
                r[19] = r[2];
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                r[2].ud[0] = 0x5a;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, w.shopHaveAttach)));
                    r[20].ud[0] = sx(r[2].uw[0] + 0x64);
                }
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
            r[4].ud[0] = 1;
            if (r[2].ud[0] != r[4].ud[0])
            {
                if (r[2].ud[0] != 0)
                {
                    goto L1e9dfc;
                }
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != r[4].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L1e9dfc;
                        }
                        r[3].ud[0] = sx(r[21].uw[0] << 1);
                        r[2].ud[0] = sx(w.shopBag + r[3].uw[0]);
                        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CStockItem, items, call.ram, r[2].uw[0])));
                        goto L1e9dfc;
                    }
                    r[3].ud[0] = sx(w.shopBag);
                    r[21].ud[0] = sx(((r[21].uw[0] << 5) - r[21].uw[0]) << 3);
                    r[2].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0] + 0xf0)));
                    if (call.callGuest(8, 0x1d0dd0, 0x1e9c28)) // GetCommonItemInfo
                        return;
                L1e9c28:
                    if (r[2].ud[0] != 0)
                    {
                        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                    }
                    else
                    {
                        r[18].ud[0] = sx(0xffffffff);
                    }
                    r[2].ud[0] = sd(r[18].ud[0]) < 257 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                        goto L1e9dfc;
                    r[2].ud[0] = sx(r[21].uw[0] + w.shopBag);
                    r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, level, call.ram, r[2].uw[0] + 0xf2)));
                    goto L1e9dfc;
                }
                r[21].ud[0] = sx(r[21].uw[0] << 5);
                r[3].ud[0] = sx(r[21].uw[0] + w.shopBag);
                r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[3].uw[0] + 0x1e00)));
                r[2].ud[0] = sd(r[18].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L1e9dfc;
                r[17].ud[0] = sx(r[18].uw[0] + 0x1f4);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1e00);
                if (call.callGuest(8, 0x2260b0, 0x1e9c8c)) // GetAttachVolumeForMsg
                    return;
            L1e9c8c:
                r[19] = r[2];
                r[2].ud[0] = 0x5a;
                if (r[18].ud[0] != r[2].ud[0])
                    goto L1e9dfc;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (r[21].uw[0] + w.shopBag) + 0x1e02)));
                r[20].ud[0] = sx(r[2].uw[0] + 0x64);
            }
            else
            {
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L1e9d98;
                if (r[3].ud[0] != r[4].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L1e9de4;
                    }
                    r[3].ud[0] = sx(w.shopParty + 0x4360);
                    r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, ((r[21].uw[0] << 1) + r[3].uw[0]) + 0xe)));
                    r[2].ud[0] = sd(r[18].ud[0]) < 132 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                        goto L1e9de4;
                    r[17].ud[0] = sx(r[18].uw[0] + 0x1f4);
                }
                else
                {
                    r[4].ud[0] = sx(w.shopParty);
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1e9d20; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[3].ud[0] = call.ctx->lo;
                    r[2].ud[0] = 0xaa8;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                    r[21].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[21].uw[0])));
                    if (call.callGuest(8, 0x1d0dd0, 0x1e9d68)) // GetCommonItemInfo
                        return;
                L1e9d68:
                    if (r[2].ud[0] != 0)
                    {
                        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                    }
                    else
                    {
                        r[18].ud[0] = sx(0xffffffff);
                    }
                    if (sd(r[18].ud[0]) >= 0)
                    {
                        r[17].ud[0] = sx(r[18].uw[0] + 0x1f4);
                        r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, level, call.ram, r[21].uw[0] + 0x2)));
                        goto L1e9de4;
                    L1e9d98:
                        r[3].ud[0] = sx((w.shopParty + 0x504) + 0x7ff8);
                        r[21].ud[0] = sx(r[3].uw[0] + (r[21].uw[0] << 5));
                        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[21].uw[0])));
                        r[2].ud[0] = sd(r[18].ud[0]) < 81 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[17].ud[0] = sx(r[18].uw[0] + 0x1f4);
                            r[4] = r[21];
                            if (call.callGuest(8, 0x2260b0, 0x1e9dcc)) // GetAttachVolumeForMsg
                                return;
                        L1e9dcc:
                            r[19] = r[2];
                            r[2].ud[0] = 0x5a;
                            if (r[18].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, r[21].uw[0])));
                                r[20].ud[0] = sx(r[2].uw[0] + 0x64);
                            }
                        }
                    }
                }
            L1e9de4:
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).sideColumn);
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[17].ud[0] = 0x3e8;
                }
            }
        L1e9dfc:
            if (sd(r[18].ud[0]) > 0)
            {
                r[17].ud[0] = sx(r[18].uw[0] + 0x1f4);
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
            if (r[2].ud[0] == r[17].ud[0])
            {
                if (sd(r[20].ud[0]) > 0)
                {
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes2(call.ram).textVars[0]);
                    if (r[2].ud[0] != r[20].ud[0])
                        goto L1e9e40;
                }
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(commonMenuMes2(call.ram).number);
                if (r[2].ud[0] == r[19].ud[0])
                    goto L1e9ea8;
            }
        L1e9e40:
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).numberSigned = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).number = r[19].uw[0];
            if (sd(r[20].ud[0]) > 0)
            {
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).textVars[0] = r[20].uw[0];
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 501 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[17] = {};
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d248;
            r[5] = r[17];
            if (call.callGuest(8, 0x104698, 0x1e9e88)) // printf
                return;
        L1e9e88:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).mesId = 0xffffffff;
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5] = r[17];
            if (call.callGuest(8, 0x150550, 0x1e9ea8)) // ClsMes::MakeMesWin
                return;
        }
    L1e9ea8:
        r[2] = r[16];
        call.close(0x3c0, saves);
    }
    DC_RESUMES(0x1e8910, 0x1e8954, 0x1e8964, 0x1e8978, 0x1e8b08, 0x1e8b20, 0x1e8b3c, 0x1e8b6c, 0x1e8b88, 0x1e8bb0,
               0x1e8bc8, 0x1e8bd4, 0x1e8bf8, 0x1e8c14, 0x1e8c30, 0x1e8c60, 0x1e8cac, 0x1e8cc0, 0x1e8d50, 0x1e8d98,
               0x1e8dac, 0x1e8e24, 0x1e8e38, 0x1e8ed4, 0x1e8f00, 0x1e8f4c, 0x1e8f5c, 0x1e8f68, 0x1e8f84, 0x1e8fb4,
               0x1e9000, 0x1e9018, 0x1e9068, 0x1e9090, 0x1e90b8, 0x1e90d0, 0x1e9180, 0x1e91ac, 0x1e91f8, 0x1e9208,
               0x1e9214, 0x1e9230, 0x1e924c, 0x1e9274, 0x1e92a4, 0x1e92c8, 0x1e92e0, 0x1e92ec, 0x1e9310, 0x1e9328,
               0x1e9334, 0x1e9368, 0x1e93b0, 0x1e93d8, 0x1e93e0, 0x1e93e8, 0x1e93f0, 0x1e9410, 0x1e946c, 0x1e947c,
               0x1e9498, 0x1e94a4, 0x1e94bc, 0x1e94f0, 0x1e9508, 0x1e951c, 0x1e9540, 0x1e957c, 0x1e958c, 0x1e95a8,
               0x1e95b4, 0x1e95d8, 0x1e9600, 0x1e9624, 0x1e9644, 0x1e9690, 0x1e96ac, 0x1e96c0, 0x1e96d8, 0x1e971c,
               0x1e9738, 0x1e9754, 0x1e9768, 0x1e9784, 0x1e97a8, 0x1e97cc, 0x1e97e0, 0x1e97f4, 0x1e9808, 0x1e9830,
               0x1e9860, 0x1e98a8, 0x1e98c4, 0x1e98e0, 0x1e9904, 0x1e9920, 0x1e9944, 0x1e9b20, 0x1e9b58, 0x1e9b7c,
               0x1e9c28, 0x1e9c8c, 0x1e9d68, 0x1e9dcc, 0x1e9e88, 0x1e9ea8);

    // int ChargeSelectKey(): the charge shop's selection keys.
    DC_ROUTINE(0x1e9ee0, "ChargeSelectKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e9f10: goto L1e9f10;
        case 0x1e9f20: goto L1e9f20;
        case 0x1e9f28: goto L1e9f28;
        case 0x1e9f54: goto L1e9f54;
        case 0x1e9fe0: goto L1e9fe0;
        case 0x1ea06c: goto L1ea06c;
        case 0x1ea0b8: goto L1ea0b8;
        case 0x1ea17c: goto L1ea17c;
        case 0x1ea190: goto L1ea190;
        case 0x1ea1b4: goto L1ea1b4;
        case 0x1ea1c8: goto L1ea1c8;
        case 0x1ea1d8: goto L1ea1d8;
        case 0x1ea1fc: goto L1ea1fc;
        case 0x1ea264: goto L1ea264;
        case 0x1ea284: goto L1ea284;
        case 0x1ea2b0: goto L1ea2b0;
        case 0x1ea2ec: goto L1ea2ec;
        case 0x1ea318: goto L1ea318;
        case 0x1ea358: goto L1ea358;
        case 0x1ea39c: goto L1ea39c;
        case 0x1ea3bc: goto L1ea3bc;
        case 0x1ea3cc: goto L1ea3cc;
        case 0x1ea3e8: goto L1ea3e8;
        case 0x1ea410: goto L1ea410;
        case 0x1ea468: goto L1ea468;
        case 0x1ea488: goto L1ea488;
        case 0x1ea4b0: goto L1ea4b0;
        case 0x1ea4c8: goto L1ea4c8;
        case 0x1ea4e8: goto L1ea4e8;
        case 0x1ea52c: goto L1ea52c;
        case 0x1ea568: goto L1ea568;
        case 0x1ea5ac: goto L1ea5ac;
        case 0x1ea5cc: goto L1ea5cc;
        case 0x1ea624: goto L1ea624;
        case 0x1ea6a8: goto L1ea6a8;
        case 0x1ea6cc: goto L1ea6cc;
        case 0x1ea6ec: goto L1ea6ec;
        case 0x1ea700: goto L1ea700;
        case 0x1ea71c: goto L1ea71c;
        case 0x1ea760: goto L1ea760;
        case 0x1ea774: goto L1ea774;
        case 0x1ea780: goto L1ea780;
        default: break;
        }
        call.open(0x190, saves);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (call.callGuest(8, 0x22e9b0, 0x1e9f10)) // BoardModeChangeKey
                return;
        L1e9f10:
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x22eae0, 0x1e9f20)) // PersonalBoardLimmitCheck
                    return;
            L1e9f20:
                if (call.callGuest(8, 0x1e8620, 0x1e9f28)) // ChargeShopLimmitCheck
                    return;
            }
        }
    L1e9f28:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(shopMenu(call.ram).bagTab << 1);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7800) + r[3].uw[0])));
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x1e9f54)) // CGamePad::Down
            return;
    L1e9f54:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).cursor = shopMenu(call.ram).cursor - 0x5;
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(shopMenu(call.ram).cursor);
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x5);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[2].uw[0];
            }
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x1e9fa4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[2].uw[0]);
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x1e9fe0)) // CGamePad::Down
            return;
    L1e9fe0:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = sx(r[16].uw[0] - 0x5);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] + 0x5);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[2].uw[0];
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
            r[4].ud[0] = sx(r[2].uw[0] + 0x3);
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x1ea030; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[2].uw[0]);
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x8000;
        if (call.callGuest(8, 0x12b870, 0x1ea06c)) // CGamePad::Down
            return;
    L1ea06c:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[2].uw[0];
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x1ea0b8)) // CGamePad::Down
            return;
    L1ea0b8:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[5].ud[0] = sx(shopMenu(call.ram).cursor);
            r[4].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).focus = static_cast<uint16_t>(1);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(shopMenu(call.ram).cursor);
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
                if (r[4].ud[0] == 0)
                {
                    call.ctx->pc = 0x1ea108; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).bagFirstRow + r[3].uw[0]);
                r[2].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[2].uw[0];
                goto L1ea14c;
            }
            r[2].ud[0] = sx(r[5].uw[0] + 0x1);
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).cursor = r[2].uw[0];
        }
    L1ea14c:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
        if (r[2].ud[0] != 0)
        {
        }
        else
        {
            r[16].ud[0] = 2;
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(w.shopHaveItems);
            r[6].ud[0] = 0x14;
            if (call.callGuest(8, 0x1033b0, 0x1ea17c)) // memcpy
                return;
        L1ea17c:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x1ea190)) // CGamePad::Down
                return;
        L1ea190:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                r[2].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x1e7840, 0x1ea1b4)) // IsEnableCharge
                        return;
                L1ea1b4:
                    if (r[2].ud[0] == 0)
                    {
                        r[4] = r[16];
                        if (call.callGuest(8, 0x22cef0, 0x1ea1c8)) // ComMenuSePlay
                            return;
                    L1ea1c8:
                        r[4].ud[0] = 7;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1e71d0, 0x1ea1d8)) // SetItemShopTalkMode
                            return;
                    L1ea1d8:
                        r[2] = {};
                        goto L1ea784;
                    }
                }
                r[1].ud[0] = 0x1d90000;
                r[17].ud[0] = sx(shopMenu(call.ram).bagTab);
                r[2].ud[0] = sx(w.shopHaveItems);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                if (call.callGuest(8, 0x231e20, 0x1ea1fc)) // WhatIsKindofItem
                    return;
            L1ea1fc:
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[16].ud[0] = 2;
                        goto L1ea33c;
                    }
                }
                r[2].ud[0] = 2;
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        if (r[17].ud[0] != 0)
                        {
                            goto L1ea334;
                        }
                        r[2].ud[0] = sx(w.shopHaveItems);
                        r[4].ud[0] = sx(w.shopBag);
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[6].ud[0] = sx(r[2].uw[0] + 0x10);
                        r[7].ud[0] = sx(r[2].uw[0] + 0x12);
                        if (call.callGuest(8, 0x23f6c0, 0x1ea264)) // CStockItem::SetItemToPos
                            return;
                    L1ea264:
                        goto L1ea334;
                    }
                    r[4].ud[0] = sx(w.shopBag);
                    r[1].ud[0] = 0x1d90000;
                    r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[6].ud[0] = sx(w.shopHaveWeapons);
                    if (call.callGuest(8, 0x23f710, 0x1ea284)) // CStockItem::SetWepToPos
                        return;
                L1ea284:
                    r[2].ud[0] = sx(w.shopHaveWeapons);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                    r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(0xffffffff);
                        r[2].ud[0] = sx(w.shopHaveItems);
                        DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                        r[4].ud[0] = sx(w.shopHaveWeapons);
                        if (call.callGuest(8, 0x22e470, 0x1ea2b0)) // InitHaveWep
                            return;
                    L1ea2b0:
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).heldGoods = r[2].uw[0];
                        goto L1ea334;
                    }
                    r[2].ud[0] = sx(w.shopHaveItems);
                    DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
                else
                {
                    r[4].ud[0] = sx(w.shopBag);
                    r[1].ud[0] = 0x1d90000;
                    r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[6].ud[0] = sx(w.shopHaveAttach);
                    if (call.callGuest(8, 0x23f7d0, 0x1ea2ec)) // CStockItem::SetAttachToPos
                        return;
                L1ea2ec:
                    r[2].ud[0] = sx(w.shopHaveAttach);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[2].uw[0])));
                    r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(0xffffffff);
                        r[2].ud[0] = sx(w.shopHaveItems);
                        DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                        r[4].ud[0] = sx(w.shopHaveAttach);
                        if (call.callGuest(8, 0x22e4b0, 0x1ea318)) // InitHaveAttach
                            return;
                    L1ea318:
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).heldGoods = r[2].uw[0];
                        goto L1ea334;
                    }
                    r[2].ud[0] = sx(w.shopHaveItems);
                    DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
            L1ea334:
                r[2].ud[0] = sx(w.shopHaveItems);
                DC_FIELD(HaveItem, source, call.ram, r[2].uw[0]) = 0;
            L1ea33c:
                r[3].ud[0] = sx(w.shopHaveItems);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1e6fd0, 0x1ea358)) // InitAllHaveData
                        return;
                L1ea358:
                }
                else
                {
                    DC_FIELD(HaveItem, source, call.ram, r[3].uw[0]) = 0;
                    r[1].ud[0] = 0x1d90000;
                    DC_FIELD(HaveItem, kind, call.ram, w.shopHaveItems) = shopMenu(call.ram).bagTab;
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[2].ud[0] = sx(w.shopHaveItems);
                    DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[16].ud[0] = 1;
                }
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5].ud[0] = sx(w.shopHaveItems);
                r[6].ud[0] = 0x14;
                if (call.callGuest(8, 0x103318, 0x1ea39c)) // memcmp
                    return;
            L1ea39c:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 2;
                    if (r[16].ud[0] == r[4].ud[0])
                        goto L1ea3c4;
                }
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x1ea3bc)) // ComMenuSePlay
                    return;
            L1ea3bc:
                goto L1ea780;
            L1ea3c4:
                if (call.callGuest(8, 0x22cef0, 0x1ea3cc)) // ComMenuSePlay
                    return;
            L1ea3cc:
                goto L1ea780;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x12b870, 0x1ea3e8)) // CGamePad::Down
                return;
        L1ea3e8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4] = r[16];
                    if (call.callGuest(8, 0x22cef0, 0x1ea410)) // ComMenuSePlay
                        return;
                L1ea410:
                    r[2] = {};
                    goto L1ea784;
                }
                r[16].ud[0] = 1;
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                if (r[3].ud[0] != r[16].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L1ea4b8;
                        }
                        r[4].ud[0] = sx(w.shopBag);
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[6].ud[0] = sx(call.sp() + 0x18c);
                        r[7].ud[0] = sx(call.sp() + 0x18e);
                        if (call.callGuest(8, 0x23f6f0, 0x1ea468)) // CStockItem::GetItemInfo
                            return;
                    L1ea468:
                        goto L1ea4b8;
                    }
                    r[4].ud[0] = sx(w.shopBag);
                    r[1].ud[0] = 0x1d90000;
                    r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[6].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x23f850, 0x1ea488)) // CStockItem::GetAttachInfo
                        return;
                L1ea488:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, call.sp() + 0x60)));
                    DC_MEMBER(ChargeSelectKeyFrame, goodItem, call.ram, call.sp() + 0x18c) = static_cast<uint16_t>(r[2].uw[0]);
                }
                else
                {
                    r[4].ud[0] = sx(w.shopBag);
                    r[1].ud[0] = 0x1d90000;
                    r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[6].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x23f790, 0x1ea4b0)) // CStockItem::GetWeaponInfo
                        return;
                L1ea4b0:
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, call.sp() + 0x80)));
                    DC_MEMBER(ChargeSelectKeyFrame, goodItem, call.ram, call.sp() + 0x18c) = static_cast<uint16_t>(r[2].uw[0]);
                }
            L1ea4b8:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ChargeSelectKeyFrame, goodItem, call.ram, call.sp() + 0x18c)));
                r[5].ud[0] = sx(call.sp() + 0x184);
                if (call.callGuest(8, 0x2315c0, 0x1ea4c8)) // GetBoardSpace
                    return;
            L1ea4c8:
                DC_MEMBER(ChargeSelectKeyFrame, modeMaxNum, call.ram, call.sp() + 0x188) = 0;
                r[17] = {};
                r[18] = {};
                r[1].ud[0] = 0x1d90000;
                r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
                r[5].ud[0] = sx(call.sp() + 0x188);
                if (call.callGuest(8, 0x232290, 0x1ea4e8)) // GetNowModeMaxNum
                    return;
            L1ea4e8:
                r[3].ud[0] = sx(DC_MEMBER(ChargeSelectKeyFrame, boardKind, call.ram, call.sp() + 0x184));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L1ea650;
                        }
                        r[2].ud[0] = sx(w.shopParty);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
                        r[18].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, packSize, call.ram, r[2].uw[0])));
                        r[4] = {};
                        goto L1ea550;
                        for (;;)
                        {
                        L1ea52c:
                            r[3].ud[0] = sx((r[4].uw[0] << 1) + r[5].uw[0]);
                            r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, r[3].uw[0] + 0x2)))) < 132 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotCounts, call.ram, r[3].uw[0] + 0x8)));
                                r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                            }
                            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                        L1ea550:
                            r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1ea52c))
                                return;
                        }
                        r[3] = {};
                        goto L1ea588;
                        for (;;)
                        {
                        L1ea568:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, ((r[3].uw[0] << 1) + r[5].uw[0]) + 0xe)));
                            r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                            }
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        L1ea588:
                            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1ea568))
                                return;
                        }
                        goto L1ea650;
                    }
                    r[18].ud[0] = 0xa;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ChargeSelectKeyFrame, goodItem, call.ram, call.sp() + 0x18c)));
                    if (call.callGuest(8, 0x231e90, 0x1ea5ac)) // WhoIsWeaponEquip
                        return;
                L1ea5ac:
                    r[4].ud[0] = sx(w.shopParty);
                    r[3].ud[0] = 0xaa8;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
                    r[3] = {};
                    goto L1ea5f4;
                    for (;;)
                    {
                    L1ea5cc:
                        r[2].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
                        r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0])))) < 257 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1ea5f4:
                        r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1ea5cc))
                            return;
                    }
                }
                else
                {
                    r[18].ud[0] = 0x28;
                    r[2].ud[0] = sx(w.shopParty);
                    r[4].ud[0] = sx((r[2].uw[0] + 0x504) + 0x7ff8);
                    r[3] = {};
                    goto L1ea644;
                    for (;;)
                    {
                    L1ea624:
                        r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[4].uw[0] + (r[3].uw[0] << 5))))) < 81 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1ea644:
                        r[2].ud[0] = sd(r[3].ud[0]) < 40 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1ea624))
                            return;
                    }
                }
            L1ea650:
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopDataMove(call.ram).item));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                }
                r[2].ud[0] = sd(r[17].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 1;
                    DC_MEMBER(ChargeSelectKeyFrame, modeMaxNum, call.ram, call.sp() + 0x188) = r[2].uw[0];
                }
                r[2].ud[0] = sx(DC_MEMBER(ChargeSelectKeyFrame, modeMaxNum, call.ram, call.sp() + 0x188));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ChargeSelectKeyFrame, goodItem, call.ram, call.sp() + 0x18c)))) < 81 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[16] = {};
                        r[4].ud[0] = 0xa;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1e71d0, 0x1ea6a8)) // SetItemShopTalkMode
                            return;
                    }
                }
            L1ea6a8:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ChargeSelectKeyFrame, goodItem, call.ram, call.sp() + 0x18c)));
                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16] = {};
                    r[4] = {};
                    r[5] = {};
                    if (call.callGuest(8, 0x1e71d0, 0x1ea6cc)) // SetItemShopTalkMode
                        return;
                }
            L1ea6cc:
                if (r[16].ud[0] != 0)
                {
                    r[2].ud[0] = 0x12;
                    r[1].ud[0] = 0x1d90000;
                    shopMenu(call.ram).phase = static_cast<uint16_t>(r[2].uw[0]);
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x22cef0, 0x1ea6ec)) // ComMenuSePlay
                        return;
                L1ea6ec:
                    goto L1ea780;
                }
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x1ea700)) // ComMenuSePlay
                    return;
            L1ea700:
                goto L1ea780;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x80;
            if (call.callGuest(8, 0x12b870, 0x1ea71c)) // CGamePad::Down
                return;
        L1ea71c:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                r[2] = r[16];
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto L1ea774;
                    if (r[3].ud[0] != 0)
                    {
                        goto L1ea774;
                    }
                    r[4].ud[0] = sx(w.shopBag);
                    if (call.callGuest(8, 0x23fc70, 0x1ea760)) // CStockItem::SeitonItem
                        return;
                L1ea760:
                }
                else
                {
                    r[4].ud[0] = sx(w.shopBag);
                    if (call.callGuest(8, 0x23ff10, 0x1ea774)) // CStockItem::SeitonAttach
                        return;
                }
            L1ea774:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x1ea780)) // ComMenuSePlay
                    return;
            }
        }
    L1ea780:
        r[2] = {};
    L1ea784:
        call.close(0x190, saves);
    }
    DC_RESUMES(0x1e9ee0, 0x1e9f10, 0x1e9f20, 0x1e9f28, 0x1e9f54, 0x1e9fe0, 0x1ea06c, 0x1ea0b8, 0x1ea17c, 0x1ea190,
               0x1ea1b4, 0x1ea1c8, 0x1ea1d8, 0x1ea1fc, 0x1ea264, 0x1ea284, 0x1ea2b0, 0x1ea2ec, 0x1ea318, 0x1ea358,
               0x1ea39c, 0x1ea3bc, 0x1ea3cc, 0x1ea3e8, 0x1ea410, 0x1ea468, 0x1ea488, 0x1ea4b0, 0x1ea4c8, 0x1ea4e8,
               0x1ea52c, 0x1ea568, 0x1ea5ac, 0x1ea5cc, 0x1ea624, 0x1ea6a8, 0x1ea6cc, 0x1ea6ec, 0x1ea700, 0x1ea71c,
               0x1ea760, 0x1ea774, 0x1ea780);

    // int BuyMoneyCheck2(): whether the money pays for the goods.
    DC_FUNCTION(0x1eb3a0, "BuyMoneyCheck2__Fv", int, BuyMoneyCheck2, ())
    {
        Frame<0x20> frame;
        World &w = world();
        int i = 0;
        int n = frame + 0x10;
        Float word08 = asFloat(buyMoneyCheckTable().word08);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2927a0);
        *Pointer<uint32_t>(n + 8) = word08.bits;
        Pointer<ItemPack> itemPack(w.shopParty + 17248);
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            if (*Pointer<uint32_t>(w.shopItemFlags + (i2 << 2)) == 1)
                i += CalItemMoney(int16_t(itemPack->items[i2]), 0);
        }
        Pointer<WeaponHave> weaponHave;
        int n2;
        for (int i3 = 0; turn(i3 < 6); i3++)
        {
            for (int i4 = 0; turn(i4 < 10); i4++)
            {
                if (*Pointer<uint32_t>(w.shopWeaponFlags + (((i3 << 2) + i3) << 3) + (i4 << 2)) == 1)
                {
                    weaponHave = Pointer<WeaponHave>(w.shopParty + i3 * 2728 + 17676 + (((i4 << 5) - i4) << 3));
                    n2 = i + CalItemMoney(int16_t(weaponHave->weaponId), 0);
                    i = n2 + WeaponCalMoney(weaponHave, 0);
                }
            }
        }
        int i5 = w.shopParty + 34044;
        int i6 = 0;
        for (;;)
        {
            if (i6 >= 40)
                return i;
            loopTurned();
            if (*Pointer<uint32_t>(w.shopAttachFlags + (i6 << 2)) == 1)
                i += CalItemMoney(int16_t(*Pointer<uint16_t>(i5)), 0);
            i6++;
            i5 += 32;
        }
    }

    // int SellMoneyCheck2(): the money got for the goods sold.
    DC_FUNCTION(0x1eb540, "SellMoneyCheck2__Fv", int, SellMoneyCheck2, ())
    {
        World &w = world();
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 30)
                return i;
            loopTurned();
            if (*Pointer<uint32_t>(w.shopFlags + (i2 << 2)) == 2)
            {
                int n = ((i2 << 6) - i2) << 2;
                int item = int16_t(Pointer<ShopGood>(w.shopList + n)->item);
                if (item >= 81)
                {
                    int calItemMoney = CalItemMoney(item, 1);
                    if (item >= 257)
                        calItemMoney += WeaponCalMoney(w.shopList + n + 4, 1);
                    i += calItemMoney;
                }
            }
            i2++;
        }
    }

    // void IncludeBuyItem2(): the goods bought put in the bag.
    DC_FUNCTION(0x1eb600, "IncludeBuyItem2__Fv", void, IncludeBuyItem2, ())
    {
        World &w = world();
        int buyMoneyCheck2 = BuyMoneyCheck2();
        int n = SellMoneyCheck2() - buyMoneyCheck2;
        for (int i = 0; turn(i < 30); i++)
        {
            int n2 = w.shopFlags + (i << 2);
            if (*Pointer<uint32_t>(n2) == 2)
            {
                *Pointer<uint32_t>(n2) = 0;
                at_103568(w.shopList + (((i << 6) - i) << 2), 0, 252);
            }
        }
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            int n3 = w.shopItemFlags + (i2 << 2);
            if (*Pointer<uint32_t>(n3) == 1)
                *Pointer<uint32_t>(n3) = 2;
        }
        for (int i3 = 0; turn(i3 < 60); i3++)
        {
            int n4 = w.shopWeaponFlags + (i3 << 2);
            if (*Pointer<uint32_t>(n4) == 1)
                *Pointer<uint32_t>(n4) = 2;
        }
        for (int i4 = 0; turn(i4 < 40); i4++)
        {
            int n5 = w.shopAttachFlags + (i4 << 2);
            if (*Pointer<uint32_t>(n5) == 1)
                *Pointer<uint32_t>(n5) = 2;
        }
        Pointer<CDngStatusData> shopParty(w.shopParty);
        int n6 = shopParty->money + n;
        if (n6 >= 65535)
            shopParty->money = 65535;
        else
            shopParty->money = n6;
        ItemShopGoodInitialize(int16_t(shopMenu().shopId));
        ItemPosInfoInit();
    }

    // int CheckBuyItemFunc2(): whether the goods can be bought (room in the bag).
    DC_FUNCTION(0x1eb7b0, "CheckBuyItemFunc2__Fv", int, CheckBuyItemFunc2, ())
    {
        Frame<0x20> frame;
        World &w = world();
        int n, i, i2, n2, i3, n3, i4, packSize, n4, i5;
        int i6, n5;
        Pointer<CheckBuyItemFunc2Frame> checkBuyItemFunc2Frame;
        Float attachCount, attachFlags;
        n = 1;
        i = 0;
        for (;;)
        {
            if (i >= 30)
                goto L1;
            loopTurned();
            if (*Pointer<uint32_t>(w.shopFlags + (i << 2)) == 2)
                break;
            i++;
        }
        n = 3;
    L1:
        i2 = 0;
        n2 = w.shopParty + 17248;
        for (i3 = 0; turn(i3 < 3); i3++)
        {
            n3 = (i3 << 1) + n2;
            if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n3 + 2))) >= 132)
                i2 += int16_t(Element(CDngStatusData, slotCounts, uint32_t(n3 + 8)));
        }
        i4 = 0;
        for (;;)
        {
            packSize = int8_t(Member(CDngStatusData, packSize, uint32_t(n2)));
            if (i4 >= packSize)
                break;
            loopTurned();
            if (int16_t(Element(CDngStatusData, items, uint32_t((i4 << 1) + n2 + 14))) >= 132)
                i2++;
            i4++;
        }
        checkBuyItemFunc2Frame = Pointer<CheckBuyItemFunc2Frame>(frame + 0);
        attachCount = asFloat(shopFlagCounts().attachCount);
        *Pointer<uint64_t>(checkBuyItemFunc2Frame.address) = *Pointer<uint64_t>(0x2927b0);
        checkBuyItemFunc2Frame->flagCounts[2] = attachCount.bits;
        n4 = frame + 0x10;
        attachFlags = asFloat(shopFlagLists().attachFlags);
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2927c0);
        Member(CheckBuyItemFunc2Frame, flagLists[2], uint32_t(n4 + 8)) = attachFlags.bits;
        Member(CheckBuyItemFunc2Frame, flagLists[0], frame + 0x10) = w.shopItemFlags;
        Member(CheckBuyItemFunc2Frame, flagLists[1], frame + 0x14) = w.shopWeaponFlags;
        Member(CheckBuyItemFunc2Frame, flagLists[2], frame + 0x18) = w.shopAttachFlags;
        for (i5 = 0; turn(i5 < 3); i5++)
        {
            i6 = 0;
            for (;;)
            {
                n5 = i5 << 2;
                if (i6 >= int(Pointer<CheckBuyItemFunc2Frame>(n5 + (frame + 0))->flagCounts[0]))
                    goto L2;
                loopTurned();
                if (*Pointer<uint32_t>(Pointer<CheckBuyItemFunc2Frame>(n5 + (frame + 0))->flagLists[0] + (i6 << 2)) == 1)
                    break;
                i6++;
            }
            n = n | 4;
        L2:
            if (n & 4)
                break;
        }
        if (!(n & 4))
            return n;
        if (packSize < i2)
            return 8;
        return n;
    }

    // void ShopSpecialFunc(): the shop's special goods set.
    DC_FUNCTION(0x1eba20, "ShopSpecialFunc__Fv", void, ShopSpecialFunc, ())
    {
        World &w = world();
        int n, n2, i, i2, n3;
        Pointer<ShopGood> shopGood;
        if (int16_t(shopMenu().shopId) != 1)
            return;
        n = 0;
        n2 = w.shopParty + 17676;
        i = 0;
        for (;;)
        {
            if (i >= 10)
                goto L1;
            loopTurned();
            if (int16_t(*Pointer<uint16_t>(n2 + (((i << 5) - i) << 3))) == 5)
                break;
            i++;
        }
        n = 1;
    L1:
        if (int16_t(shopDataMove().item) == 5)
            n = 1;
        if (!n)
            return;
        i2 = 0;
        for (;;)
        {
            if (i2 >= 30)
                return;
            loopTurned();
            shopGood = Pointer<ShopGood>(w.shopList + (((i2 << 6) - i2) << 2));
            if (int16_t(shopGood->item) == 5)
            {
                n3 = i2 << 2;
                if (*Pointer<uint32_t>(w.shopFlags + n3) == 1)
                {
                    at_103568(shopGood.address, 0, 252);
                    *Pointer<uint32_t>(w.shopFlags + n3) = 0;
                    return;
                }
            }
            i2++;
        }
    }

    // int CheckSideKey2(): the item shop's side keys.
    DC_FUNCTION(0x1ec170, "CheckSideKey2__Fv", int, CheckSideKey2, ())
    {
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 36864))
        {
            shopMenu().focus = 0;
            shopMenu().sideColumn = 1;
            int n = shopMenu().goodsFirstRow + 3;
            shopMenu().cursor = (n << 2) + n + 3;
        }
        if (CGamePad_Down(0x1cbc540, 64))
        {
            shopMenu().keyHandled = 1;
            int n2 = 0;
            if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) >= 81)
                n2 = 2;
            else
            {
                int buyItemFunc2 = CheckBuyItemFunc2();
                if (buyItemFunc2 & 1)
                {
                    n2 = 2;
                    SetItemShopTalkMode(23, 1);
                }
                if (buyItemFunc2 & 2 || buyItemFunc2 & 4)
                {
                    int money = Pointer<CDngStatusData>(w.shopParty)->money;
                    int buyMoneyCheck2 = BuyMoneyCheck2();
                    int n3 = money + (SellMoneyCheck2() - buyMoneyCheck2);
                    if (n3 < 0)
                    {
                        SetItemShopTalkMode(21, 1);
                        n2 = 2;
                    }
                    else if (n3 >= 0x10000)
                    {
                        SetItemShopTalkMode(22, 1);
                        n2 = 2;
                    }
                    else
                    {
                        SetItemShopTalkMode(12, 1);
                        n2 = 1;
                    }
                }
                if (buyItemFunc2 & 8)
                    SetItemShopTalkMode(10, 1);
            }
            ComMenuSePlay(n2);
        }
        if (!CGamePad_Down(0x1cbc540, 8192))
            return 0;
        shopMenu().focus = 1;
        int n4 = shopMenu().bagFirstRow + 3;
        shopMenu().cursor = (n4 << 2) + n4;
        return 0;
    }

    // void ItemPosInfoInit(): the goods' places set.
    DC_FUNCTION(0x1edd00, "ItemPosInfoInit__Fv", void, ItemPosInfoInit, ())
    {
        World &w = world();
        int n = w.shopParty + 17248;
        for (int i = 0; turn(i < 100); i++)
        {
            if (int16_t(Element(CDngStatusData, items, uint32_t((i << 1) + n + 14))) >= 132)
                *Pointer<uint32_t>(w.shopItemFlags + (i << 2)) = 2;
            else
                *Pointer<uint32_t>(w.shopItemFlags + (i << 2)) = 0;
        }
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            Pointer<WeaponHave> weaponHave(w.shopParty + i2 * 2728 + 17676);
            for (int i3 = 0; turn(i3 < 10); i3++)
            {
                if (int16_t(weaponHave[i3].weaponId) >= 257)
                    *Pointer<uint32_t>(w.shopWeaponFlags + (((i2 << 2) + i2) << 3) + (i3 << 2)) = 2;
                else
                    *Pointer<uint32_t>(w.shopWeaponFlags + (((i2 << 2) + i2) << 3) + (i3 << 2)) = 0;
            }
        }
        Pointer<AttachList> attachList(w.shopParty + 34044);
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 40)
                return;
            loopTurned();
            if (int16_t(attachList[i4].itemId) >= 81)
                *Pointer<uint32_t>(w.shopAttachFlags + (i4 << 2)) = 2;
            else
                *Pointer<uint32_t>(w.shopAttachFlags + (i4 << 2)) = 0;
            i4++;
        }
    }

    // void ItemShopGoodInitialize(int): the item shop's goods set up.
    DC_FUNCTION(0x1edea0, "ItemShopGoodInitialize__Fi", void, ItemShopGoodInitialize, (int a0))
    {
        World &w = world();
        int itemShopList = GetItemShopList(a0);
        for (int i = 0; turn(i < 20); i++)
        {
            int n = int16_t(*Pointer<uint16_t>(itemShopList + (i << 1)));
            if (n >= 81)
            {
                int whatIsKindofItem = WhatIsKindofItem(n);
                if (!whatIsKindofItem)
                {
                    int itemDataToHaveCopy = ItemDataToHaveCopy(n);
                    Pointer<ShopGood>((((i << 6) - i) << 2) + w.shopList)->count = itemDataToHaveCopy;
                }
                else if (whatIsKindofItem != 2)
                {
                    if (whatIsKindofItem != 1)
                        at_103568(w.shopList + (((i << 6) - i) << 2), 0, 252);
                    else
                        WepDataListToHaveCopy(n, w.shopList + (((i << 6) - i) << 2) + 4);
                }
                else
                {
                    int n2 = ((i << 6) - i) << 2;
                    AttachDataListToHaveCopy(n, w.shopList + n2 + 4);
                    if (n >= 91 && n < 95)
                        Pointer<AttachList>(n2 + w.shopList)->values[n - 89] = 1;
                }
                Pointer<ShopGood>(w.shopList + (((i << 6) - i) << 2))->item = n;
                *Pointer<uint32_t>(w.shopFlags + (i << 2)) = 1;
            }
            else
            {
                at_103568(w.shopList + (((i << 6) - i) << 2), 0, 252);
                *Pointer<uint32_t>(w.shopFlags + (i << 2)) = 0;
            }
        }
        int i2 = 20;
        for (;;)
        {
            if (i2 >= 30)
            {
                ShopSpecialFunc();
                InitAllHaveData();
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(w.shopFlags + (i2 << 2)) = 0;
            at_103568(w.shopList + (((i2 << 6) - i2) << 2), 0, 252);
            i2++;
        }
    }

    // void InitItemShop2(int *, int, int): the item shop set up.
    DC_FUNCTION(0x1ee0f0, "InitItemShop2__FPiii", void, InitItemShop2, (int a0, int a1, int a2))
    {
        ShopMenuInit(a0, a1, a2);
        ItemShopMemoryAlloc();
        ItemShopGoodInitialize(a1);
        ItemPosInfoInit();
        InitAllHaveData();
        Pointer<HaveItem>(world().shopHaveItems)->source = 0;
        shopMenu().cursor = 0;
        shopMenu().focus = 0;
        shopMenu().goodsFirstRow = 0;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float f;
        if (goodsFirstRow >= 0)
            f = Float(goodsFirstRow);
        else
        {
            Float f2 = Float(int((uint32_t(goodsFirstRow) >> 1) | (goodsFirstRow & 1)));
            f = f2 + f2;
        }
        shopMenu().scrollBarPos = (142.0f + 114.0f * f / 6.0f).bits;
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(126 - (((goodsFirstRow2 << 2) + goodsFirstRow2) << 3)).bits;
        shopMenu().cursorX = Float(86.0f).bits;
        shopMenu().cursorY = 0x43180000;
        int n = int(shopMenu().cursor) % 5;
        shopMenu().cursorX = Float((((n << 2) + n) << 3) + 340).bits;
        shopMenu().cursorY = 0x42f00000;
        GetMainMenuRightHelpWinLangOffset(0x2a2c98, 0x2a2c9c, 0x2a2ca4, 0x2a2ca0);
    }

    // void ItemShopSelectKey2(): the item shop's selection keys.
    DC_ROUTINE(0x1ee280, "ItemShopSelectKey2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1ee2bc: goto L1ee2bc;
        case 0x1ee348: goto L1ee348;
        case 0x1ee3e4: goto L1ee3e4;
        case 0x1ee430: goto L1ee430;
        case 0x1ee4f0: goto L1ee4f0;
        case 0x1ee564: goto L1ee564;
        case 0x1ee5c8: goto L1ee5c8;
        case 0x1ee5e0: goto L1ee5e0;
        case 0x1ee608: goto L1ee608;
        case 0x1ee658: goto L1ee658;
        case 0x1ee680: goto L1ee680;
        case 0x1ee690: goto L1ee690;
        case 0x1ee6ac: goto L1ee6ac;
        case 0x1ee6bc: goto L1ee6bc;
        case 0x1ee6ec: goto L1ee6ec;
        case 0x1ee700: goto L1ee700;
        case 0x1ee758: goto L1ee758;
        case 0x1ee774: goto L1ee774;
        case 0x1ee788: goto L1ee788;
        case 0x1ee798: goto L1ee798;
        case 0x1ee7f8: goto L1ee7f8;
        case 0x1ee814: goto L1ee814;
        case 0x1ee864: goto L1ee864;
        case 0x1ee880: goto L1ee880;
        case 0x1ee8d8: goto L1ee8d8;
        case 0x1ee8f4: goto L1ee8f4;
        case 0x1ee92c: goto L1ee92c;
        case 0x1ee954: goto L1ee954;
        case 0x1ee960: goto L1ee960;
        case 0x1ee97c: goto L1ee97c;
        case 0x1ee9b0: goto L1ee9b0;
        case 0x1eea08: goto L1eea08;
        case 0x1eea3c: goto L1eea3c;
        case 0x1eea48: goto L1eea48;
        case 0x1eea5c: goto L1eea5c;
        case 0x1eea78: goto L1eea78;
        case 0x1eea90: goto L1eea90;
        case 0x1eead8: goto L1eead8;
        case 0x1eeb14: goto L1eeb14;
        case 0x1eeb6c: goto L1eeb6c;
        case 0x1eebc4: goto L1eebc4;
        case 0x1eec3c: goto L1eec3c;
        case 0x1eec80: goto L1eec80;
        case 0x1eec10: goto L1eec10;
        case 0x1eecd4: goto L1eecd4;
        case 0x1eecf4: goto L1eecf4;
        case 0x1eed08: goto L1eed08;
        case 0x1eed1c: goto L1eed1c;
        case 0x1eed24: goto L1eed24;
        case 0x1eed34: goto L1eed34;
        case 0x1eed40: goto L1eed40;
        default: break;
        }
        call.open(0x290, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x1ee2bc)) // CGamePad::Down
            return;
    L1ee2bc:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).cursor = shopMenu(call.ram).cursor - 0x5;
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(shopMenu(call.ram).cursor);
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x5);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[2].uw[0];
            }
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x1ee30c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[2].uw[0]);
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x1ee348)) // CGamePad::Down
            return;
    L1ee348:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = sd(r[3].ud[0]) < 25 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).focus = static_cast<uint16_t>(r[2].uw[0]);
            }
            else
            {
                r[2].ud[0] = sx(r[3].uw[0] + 0x5);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[2].uw[0];
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
            r[4].ud[0] = sx(r[2].uw[0] + 0x3);
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x1ee3a8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[2].uw[0]);
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x8000;
        if (call.callGuest(8, 0x12b870, 0x1ee3e4)) // CGamePad::Down
            return;
    L1ee3e4:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[2].uw[0];
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x1ee430)) // CGamePad::Down
            return;
    L1ee430:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[6].ud[0] = sx(shopMenu(call.ram).cursor);
            r[5].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = 4;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).focus = static_cast<uint16_t>(1);
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
                if (r[5].ud[0] == 0)
                {
                    call.ctx->pc = 0x1ee480; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = shopMenu(call.ram).goodsFirstRow;
                r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[4].ud[0] = sx(shopMenu(call.ram).bagFirstRow + r[4].uw[0]);
                r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).cursor = r[3].uw[0];
                goto L1ee4c4;
            }
            r[3].ud[0] = sx(r[6].uw[0] + 0x1);
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).cursor = r[3].uw[0];
        }
    L1ee4c4:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
            r[1].ud[0] = sd(r[3].ud[0]) < 31 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                goto L1ee504;
                for (;;)
                {
                L1ee4f0:
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = sx(shopMenu(call.ram).cursor - 0x5);
                    r[1].ud[0] = 0x1d90000;
                    shopMenu(call.ram).cursor = r[3].uw[0];
                L1ee504:
                    r[1].ud[0] = 0x1d90000;
                    r[4].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[1].ud[0] = sd(r[4].ud[0]) < 31 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        break;
                    if (call.checkpoint(32, 0x1ee4f0))
                        return;
                }
                r[3].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                if (r[3].ud[0] == 0)
                {
                    call.ctx->pc = 0x1ee528; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[3].uw[0] - 0x2);
                r[3].ud[0] = 2;
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).focus = static_cast<uint16_t>(r[3].uw[0]);
                goto L1eed40;
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1ee564)) // CGamePad::Down
            return;
    L1ee564:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).keyHandled = static_cast<uint16_t>(1);
            r[1].ud[0] = 0x1d90000;
            r[16].ud[0] = sx(shopMenu(call.ram).cursor);
            r[21].ud[0] = sx(r[16].uw[0] << 2);
            r[18].ud[0] = sx(((r[16].uw[0] << 6) - r[16].uw[0]) << 2);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, item, call.ram, w.shopList + r[18].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1ee5c8)) // ComMenuSePlay
                        return;
                L1ee5c8:
                    goto L1eed40;
                }
            }
            r[2].ud[0] = sx(w.shopHaveItems);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
            if (call.callGuest(8, 0x1e7840, 0x1ee5e0)) // IsEnableCharge
                return;
        L1ee5e0:
            r[17] = r[2];
            if (r[17].ud[0] != 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                r[2].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x1d0e80, 0x1ee608)) // GetItemData
                        return;
                L1ee608:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, kind, call.ram, r[2].uw[0]))) & 0x10;
                        if (r[2].ud[0] != 0)
                        {
                            r[17] = {};
                        }
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                        r[2].ud[0] = 0xb9;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[17] = {};
                        }
                    }
                }
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                r[2].ud[0] = 0x10c;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    if (call.callGuest(8, 0x20bf80, 0x1ee658)) // GetMenuHebikiriFlag
                        return;
                L1ee658:
                    if (r[2].ud[0] == 0)
                    {
                        r[17] = {};
                    }
                }
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(shopMenu(call.ram).heldGoods);
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x1ee680)) // ComMenuSePlay
                    return;
            L1ee680:
                r[4].ud[0] = 5;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x1e71d0, 0x1ee690)) // SetItemShopTalkMode
                    return;
            L1ee690:
                goto L1eed40;
            }
            if (r[17].ud[0] == 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x1ee6ac)) // ComMenuSePlay
                    return;
            L1ee6ac:
                r[4].ud[0] = 4;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x1e71d0, 0x1ee6bc)) // SetItemShopTalkMode
                    return;
            L1ee6bc:
                goto L1eed40;
            }
            r[22].ud[0] = sx(word(call, w.shopFlags + r[21].uw[0]));
            r[2].ud[0] = sx(w.shopHaveItems);
            r[17].ud[0] = sx(DC_FIELD(HaveItem, source, call.ram, r[2].uw[0]));
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = {};
            r[6].ud[0] = 0x1f0;
            if (call.callGuest(8, 0x103568, 0x1ee6ec)) // memset
                return;
        L1ee6ec:
            r[2].ud[0] = sx(w.shopList);
            r[18].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopGood, item, call.ram, r[18].uw[0])));
            if (call.callGuest(8, 0x231e20, 0x1ee700)) // WhatIsKindofItem
                return;
        L1ee700:
            r[20] = r[2];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopGood, item, call.ram, r[18].uw[0])));
            DC_MEMBER(ItemShopSelectKey2Frame, goodItem, call.ram, call.sp() + 0x280) = r[2].uw[0];
            r[2].ud[0] = 2;
            if (r[20].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[20].ud[0] != r[2].ud[0])
                {
                    if (r[20].ud[0] != 0)
                    {
                        goto L1ee77c;
                    }
                    r[2].ud[0] = sx(DC_FIELD(ShopGood, count, call.ram, r[18].uw[0]));
                    DC_MEMBER(ItemShopSelectKey2Frame, goodCount, call.ram, call.sp() + 0x90) = r[2].uw[0];
                    goto L1ee788;
                }
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5].ud[0] = sx(r[18].uw[0] + 0x4);
                r[6].ud[0] = 0xf8;
                if (call.callGuest(8, 0x1033b0, 0x1ee758)) // memcpy
                    return;
            L1ee758:
            }
            else
            {
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5].ud[0] = sx(r[18].uw[0] + 0x4);
                r[6].ud[0] = 0x20;
                if (call.callGuest(8, 0x1033b0, 0x1ee774)) // memcpy
                    return;
            L1ee774:
                goto L1ee788;
            L1ee77c:
                r[4] = r[18];
                if (call.callGuest(8, 0x1e68f0, 0x1ee788)) // InitShopItemListData
                    return;
            }
        L1ee788:
            r[2].ud[0] = sx(w.shopHaveItems);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
            if (call.callGuest(8, 0x231e20, 0x1ee798)) // WhatIsKindofItem
                return;
        L1ee798:
            r[19] = r[2];
            r[3].ud[0] = sx(w.shopHaveItems);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
            r[23].ud[0] = sx(call.sp() + 0x284);
            DC_MEMBER(ItemShopSelectKey2Frame, heldItem, call.ram, r[23].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 2;
            if (r[19].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[19].ud[0] != r[2].ud[0])
                {
                    if (r[19].ud[0] != 0)
                    {
                        goto L1ee814;
                    }
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[3].uw[0])));
                    DC_MEMBER(ItemShopSelectKey2Frame, heldCount, call.ram, call.sp() + 0x188) = r[2].uw[0];
                    goto L1ee814;
                }
                r[4].ud[0] = sx(call.sp() + 0x188);
                r[5].ud[0] = sx(w.shopHaveWeapons);
                r[6].ud[0] = 0xf8;
                if (call.callGuest(8, 0x1033b0, 0x1ee7f8)) // memcpy
                    return;
            L1ee7f8:
            }
            else
            {
                r[4].ud[0] = sx(call.sp() + 0x188);
                r[5].ud[0] = sx(w.shopHaveAttach);
                r[6].ud[0] = 0x20;
                if (call.callGuest(8, 0x1033b0, 0x1ee814)) // memcpy
                    return;
            }
        L1ee814:
            r[2].ud[0] = 2;
            if (r[20].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[20].ud[0] != r[2].ud[0])
                {
                    if (r[20].ud[0] != 0)
                    {
                        goto L1ee880;
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(ItemShopSelectKey2Frame, goodCount, call.ram, call.sp() + 0x90))));
                    r[2].ud[0] = sx(w.shopHaveItems);
                    DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    goto L1ee880;
                }
                r[4].ud[0] = sx(w.shopHaveWeapons);
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = 0xf8;
                if (call.callGuest(8, 0x1033b0, 0x1ee864)) // memcpy
                    return;
            L1ee864:
            }
            else
            {
                r[4].ud[0] = sx(w.shopHaveAttach);
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = 0x20;
                if (call.callGuest(8, 0x1033b0, 0x1ee880)) // memcpy
                    return;
            }
        L1ee880:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(ItemShopSelectKey2Frame, goodItem, call.ram, call.sp() + 0x280))));
            DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems) = static_cast<uint16_t>(r[3].uw[0]);
            r[2].ud[0] = 2;
            if (r[19].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[19].ud[0] != r[2].ud[0])
                {
                    if (r[19].ud[0] != 0)
                    {
                        goto L1ee8f4;
                    }
                    r[2].ud[0] = sx(DC_MEMBER(ItemShopSelectKey2Frame, heldCount, call.ram, call.sp() + 0x188));
                    DC_FIELD(ShopGood, count, call.ram, r[18].uw[0]) = r[2].uw[0];
                    goto L1ee8f4;
                }
                r[4].ud[0] = sx(r[18].uw[0] + 0x4);
                r[5].ud[0] = sx(call.sp() + 0x188);
                r[6].ud[0] = 0xf8;
                if (call.callGuest(8, 0x1033b0, 0x1ee8d8)) // memcpy
                    return;
            L1ee8d8:
            }
            else
            {
                r[4].ud[0] = sx(r[18].uw[0] + 0x4);
                r[5].ud[0] = sx(call.sp() + 0x188);
                r[6].ud[0] = 0x20;
                if (call.callGuest(8, 0x1033b0, 0x1ee8f4)) // memcpy
                    return;
            }
        L1ee8f4:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(ItemShopSelectKey2Frame, heldItem, call.ram, r[23].uw[0]))));
            DC_FIELD(ShopGood, item, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            DC_FIELD(HaveItem, source, call.ram, w.shopHaveItems) = r[22].uw[0];
            word(call, w.shopFlags + r[21].uw[0]) = r[17].uw[0];
            r[3].ud[0] = sx(w.shopHaveItems);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1e6fd0, 0x1ee92c)) // InitAllHaveData
                    return;
            L1ee92c:
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).heldGoods = r[2].uw[0];
            }
            else
            {
                DC_FIELD(HaveItem, menuPart, call.ram, r[3].uw[0]) = r[16].uw[0];
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).bagTab = r[20].uw[0];
                if (call.callGuest(8, 0x22eae0, 0x1ee954)) // PersonalBoardLimmitCheck
                    return;
            }
        L1ee954:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x22cef0, 0x1ee960)) // ComMenuSePlay
                return;
        L1ee960:
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x12b870, 0x1ee97c)) // CGamePad::Down
                return;
        L1ee97c:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).keyHandled = static_cast<uint16_t>(r[4].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, w.shopHaveItems)));
                r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1ee9b0)) // ComMenuSePlay
                        return;
                L1ee9b0:
                    goto L1eed40;
                }
                r[1].ud[0] = 0x1d90000;
                r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = sx(word(call, w.shopFlags + r[3].uw[0]));
                if (r[2].ud[0] == r[4].ud[0])
                {
                    r[6].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, w.shopParty);
                    r[3].ud[0] = sx(((r[5].uw[0] << 6) - r[5].uw[0]) << 2);
                    r[2].ud[0] = sx(w.shopList + r[3].uw[0]);
                    r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopGood, item, call.ram, r[2].uw[0])));
                    r[4] = r[19];
                    r[5] = {};
                    if (call.callGuest(8, 0x1eb2d0, 0x1eea08)) // CalItemMoney
                        return;
                L1eea08:
                    r[16].ud[0] = 1;
                    r[1].ud[0] = sd(r[19].ud[0]) < 81 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[16] = {};
                    }
                    r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[16] = {};
                        r[4].ud[0] = 0x15;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1e71d0, 0x1eea3c)) // SetItemShopTalkMode
                            return;
                    }
                L1eea3c:
                    r[4] = r[19];
                    if (call.callGuest(8, 0x231e20, 0x1eea48)) // WhatIsKindofItem
                        return;
                L1eea48:
                    DC_MEMBER(ItemShopSelectKey2Frame, boardKind, call.ram, call.sp() + 0x28c) = r[2].uw[0];
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x28c);
                    if (call.callGuest(8, 0x2315c0, 0x1eea5c)) // GetBoardSpace
                        return;
                L1eea5c:
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[16] = {};
                        r[4].ud[0] = 0xb;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1e71d0, 0x1eea78)) // SetItemShopTalkMode
                            return;
                    }
                L1eea78:
                    r[23] = {};
                    r[17] = {};
                    r[18] = {};
                    r[4] = r[19];
                    if (call.callGuest(8, 0x231e90, 0x1eea90)) // WhoIsWeaponEquip
                        return;
                L1eea90:
                    r[22] = r[2];
                    r[3].ud[0] = sx(DC_MEMBER(ItemShopSelectKey2Frame, boardKind, call.ram, call.sp() + 0x28c));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            if (r[3].ud[0] != 0)
                            {
                                goto L1eebf0;
                            }
                            r[2].ud[0] = sx(w.shopParty);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, packSize, call.ram, r[2].uw[0])));
                            r[4] = {};
                            goto L1eeafc;
                            for (;;)
                            {
                            L1eead8:
                                r[3].ud[0] = sx((r[4].uw[0] << 1) + r[5].uw[0]);
                                r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, r[3].uw[0] + 0x2)))) < 132 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotCounts, call.ram, r[3].uw[0] + 0x8)));
                                    r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                                }
                                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                            L1eeafc:
                                r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1eead8))
                                    return;
                            }
                            r[3] = {};
                            goto L1eeb34;
                            for (;;)
                            {
                            L1eeb14:
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, ((r[3].uw[0] << 1) + r[5].uw[0]) + 0xe)));
                                r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                                }
                                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                            L1eeb34:
                                r[2].ud[0] = sd(r[3].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1eeb14))
                                    return;
                            }
                            goto L1eebf0;
                        }
                        r[17].ud[0] = 0xa;
                        r[3].ud[0] = sx(w.shopParty);
                        r[2].ud[0] = 0xaa8;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
                        r[3] = {};
                        goto L1eeb94;
                        for (;;)
                        {
                        L1eeb6c:
                            r[2].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 5) - r[3].uw[0]) << 3));
                            r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0])))) < 257 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                            }
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        L1eeb94:
                            r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1eeb6c))
                                return;
                        }
                    }
                    else
                    {
                        r[17].ud[0] = 0x28;
                        r[2].ud[0] = sx(w.shopParty);
                        r[4].ud[0] = sx((r[2].uw[0] + 0x504) + 0x7ff8);
                        r[3] = {};
                        goto L1eebe4;
                        for (;;)
                        {
                        L1eebc4:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[4].uw[0] + (r[3].uw[0] << 5))));
                            r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                            }
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        L1eebe4:
                            r[2].ud[0] = sd(r[3].ud[0]) < 40 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1eebc4))
                                return;
                        }
                    }
                L1eebf0:
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopDataMove(call.ram).item));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    }
                    r[19] = {};
                    goto L1eec9c;
                    for (;;)
                    {
                    L1eec10:
                        r[20].ud[0] = sx(DC_MEMBER(ItemShopSelectKey2Frame, boardKind, call.ram, call.sp() + 0x28c));
                        if (sd(r[20].ud[0]) >= 0)
                        {
                            r[21].ud[0] = sx(((r[19].uw[0] << 6) - r[19].uw[0]) << 2);
                            r[2].ud[0] = sx(w.shopList + r[21].uw[0]);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopGood, item, call.ram, r[2].uw[0])));
                            if (call.callGuest(8, 0x231e20, 0x1eec3c)) // WhatIsKindofItem
                                return;
                        L1eec3c:
                            if (r[20].ud[0] == r[2].ud[0])
                            {
                                r[3].ud[0] = sx(word(call, w.shopFlags + (r[19].uw[0] << 2)));
                                r[2].ud[0] = 2;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[2].ud[0] = 1;
                                    if (r[20].ud[0] != r[2].ud[0])
                                        goto L1eec94;
                                    r[2].ud[0] = sx(w.shopList + r[21].uw[0]);
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopGood, item, call.ram, r[2].uw[0])));
                                    if (call.callGuest(8, 0x231e90, 0x1eec80)) // WhoIsWeaponEquip
                                        return;
                                L1eec80:
                                    if (r[22].ud[0] == r[2].ud[0])
                                    {
                                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                                        goto L1eec98;
                                    L1eec94:
                                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                                    }
                                }
                            }
                        }
                    L1eec98:
                        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                    L1eec9c:
                        r[2].ud[0] = sd(r[19].ud[0]) < 30 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1eec10))
                            return;
                    }
                    r[2].ud[0] = sd(r[18].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[23].ud[0] = 1;
                    }
                    if (r[23].ud[0] != 0)
                    {
                        r[16] = {};
                        r[4].ud[0] = 0xb;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1e71d0, 0x1eecd4)) // SetItemShopTalkMode
                            return;
                    }
                L1eecd4:
                    if (r[16].ud[0] != 0)
                    {
                        r[2].ud[0] = 0xd;
                        r[1].ud[0] = 0x1d90000;
                        shopMenu(call.ram).phase = static_cast<uint16_t>(r[2].uw[0]);
                        r[4].ud[0] = 1;
                        if (call.callGuest(8, 0x22cef0, 0x1eecf4)) // ComMenuSePlay
                            return;
                    L1eecf4:
                        goto L1eed1c;
                    }
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1eed08)) // ComMenuSePlay
                        return;
                L1eed08:
                    goto L1eed1c;
                }
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x1eed1c)) // ComMenuSePlay
                    return;
            }
        }
    L1eed1c:
        if (call.callGuest(8, 0x22e9b0, 0x1eed24)) // BoardModeChangeKey
            return;
    L1eed24:
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x22eae0, 0x1eed34)) // PersonalBoardLimmitCheck
                return;
        L1eed34:
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x1eed40)) // ComMenuSePlay
                return;
        }
    L1eed40:
        call.close(0x290, saves);
    }
    DC_RESUMES(0x1ee280, 0x1ee2bc, 0x1ee348, 0x1ee3e4, 0x1ee430, 0x1ee4f0, 0x1ee564, 0x1ee5c8, 0x1ee5e0, 0x1ee608,
               0x1ee658, 0x1ee680, 0x1ee690, 0x1ee6ac, 0x1ee6bc, 0x1ee6ec, 0x1ee700, 0x1ee758, 0x1ee774, 0x1ee788,
               0x1ee798, 0x1ee7f8, 0x1ee814, 0x1ee864, 0x1ee880, 0x1ee8d8, 0x1ee8f4, 0x1ee92c, 0x1ee954, 0x1ee960,
               0x1ee97c, 0x1ee9b0, 0x1eea08, 0x1eea3c, 0x1eea48, 0x1eea5c, 0x1eea78, 0x1eea90, 0x1eead8, 0x1eeb14,
               0x1eeb6c, 0x1eebc4, 0x1eec3c, 0x1eec80, 0x1eec10, 0x1eecd4, 0x1eecf4, 0x1eed08, 0x1eed1c, 0x1eed24,
               0x1eed34, 0x1eed40);

    // int ItemShopKey2(): the item shop's keys: buy, sell, the goods.
    DC_ROUTINE(0x1eed70, "ItemShopKey2__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1eedb8: goto L1eedb8;
        case 0x1eedc8: goto L1eedc8;
        case 0x1eeddc: goto L1eeddc;
        case 0x1ef8d8: goto L1ef8d8;
        case 0x1eee14: goto L1eee14;
        case 0x1eee90: goto L1eee90;
        case 0x1ef6d8: goto L1ef6d8;
        case 0x1ef554: goto L1ef554;
        case 0x1ef4b0: goto L1ef4b0;
        case 0x1f07c8: goto L1f07c8;
        case 0x1ef70c: goto L1ef70c;
        case 0x1ef850: goto L1ef850;
        case 0x1ef0ec: goto L1ef0ec;
        case 0x1eeeec: goto L1eeeec;
        case 0x1ef7b4: goto L1ef7b4;
        case 0x1ef760: goto L1ef760;
        case 0x1eef00: goto L1eef00;
        case 0x1eefa4: goto L1eefa4;
        case 0x1ef024: goto L1ef024;
        case 0x1ef040: goto L1ef040;
        case 0x1ef058: goto L1ef058;
        case 0x1ef0ac: goto L1ef0ac;
        case 0x1ef0c8: goto L1ef0c8;
        case 0x1ef0e4: goto L1ef0e4;
        case 0x1ef110: goto L1ef110;
        case 0x1ef124: goto L1ef124;
        case 0x1ef174: goto L1ef174;
        case 0x1ef1c0: goto L1ef1c0;
        case 0x1ef1d0: goto L1ef1d0;
        case 0x1ef1dc: goto L1ef1dc;
        case 0x1ef1f0: goto L1ef1f0;
        case 0x1ef294: goto L1ef294;
        case 0x1ef2d0: goto L1ef2d0;
        case 0x1ef380: goto L1ef380;
        case 0x1ef3ac: goto L1ef3ac;
        case 0x1ef3f8: goto L1ef3f8;
        case 0x1ef410: goto L1ef410;
        case 0x1ef418: goto L1ef418;
        case 0x1ef45c: goto L1ef45c;
        case 0x1ef468: goto L1ef468;
        case 0x1ef484: goto L1ef484;
        case 0x1ef49c: goto L1ef49c;
        case 0x1ef4a8: goto L1ef4a8;
        case 0x1ef4d0: goto L1ef4d0;
        case 0x1ef4e8: goto L1ef4e8;
        case 0x1ef4f4: goto L1ef4f4;
        case 0x1ef518: goto L1ef518;
        case 0x1ef52c: goto L1ef52c;
        case 0x1ef544: goto L1ef544;
        case 0x1ef54c: goto L1ef54c;
        case 0x1ef568: goto L1ef568;
        case 0x1ef590: goto L1ef590;
        case 0x1ef5a4: goto L1ef5a4;
        case 0x1ef668: goto L1ef668;
        case 0x1ef6b8: goto L1ef6b8;
        case 0x1ef6c4: goto L1ef6c4;
        case 0x1ef6d0: goto L1ef6d0;
        case 0x1ef6ec: goto L1ef6ec;
        case 0x1ef72c: goto L1ef72c;
        case 0x1ef740: goto L1ef740;
        case 0x1ef750: goto L1ef750;
        case 0x1ef780: goto L1ef780;
        case 0x1ef7ac: goto L1ef7ac;
        case 0x1ef7d4: goto L1ef7d4;
        case 0x1ef7ec: goto L1ef7ec;
        case 0x1ef800: goto L1ef800;
        case 0x1ef81c: goto L1ef81c;
        case 0x1ef834: goto L1ef834;
        case 0x1ef848: goto L1ef848;
        case 0x1ef864: goto L1ef864;
        case 0x1ef87c: goto L1ef87c;
        case 0x1ef884: goto L1ef884;
        case 0x1ef890: goto L1ef890;
        case 0x1ef8ac: goto L1ef8ac;
        case 0x1ef8c4: goto L1ef8c4;
        case 0x1ef8d0: goto L1ef8d0;
        case 0x1ef8fc: goto L1ef8fc;
        case 0x1ef94c: goto L1ef94c;
        case 0x1ef95c: goto L1ef95c;
        case 0x1ef96c: goto L1ef96c;
        case 0x1ef98c: goto L1ef98c;
        case 0x1ef9d0: goto L1ef9d0;
        case 0x1ef9f8: goto L1ef9f8;
        case 0x1efab8: goto L1efab8;
        case 0x1efacc: goto L1efacc;
        case 0x1efae4: goto L1efae4;
        case 0x1efb14: goto L1efb14;
        case 0x1efb38: goto L1efb38;
        case 0x1efb5c: goto L1efb5c;
        case 0x1efb90: goto L1efb90;
        case 0x1efbb4: goto L1efbb4;
        case 0x1efc50: goto L1efc50;
        case 0x1efc64: goto L1efc64;
        case 0x1efc94: goto L1efc94;
        case 0x1efcd4: goto L1efcd4;
        case 0x1efd0c: goto L1efd0c;
        case 0x1efd24: goto L1efd24;
        case 0x1efd3c: goto L1efd3c;
        case 0x1efd54: goto L1efd54;
        case 0x1efdb4: goto L1efdb4;
        case 0x1efdcc: goto L1efdcc;
        case 0x1efde4: goto L1efde4;
        case 0x1efe58: goto L1efe58;
        case 0x1efe8c: goto L1efe8c;
        case 0x1efea8: goto L1efea8;
        case 0x1efed0: goto L1efed0;
        case 0x1efee4: goto L1efee4;
        case 0x1eff64: goto L1eff64;
        case 0x1eff78: goto L1eff78;
        case 0x1effc0: goto L1effc0;
        case 0x1f0060: goto L1f0060;
        case 0x1f00a8: goto L1f00a8;
        case 0x1f00d8: goto L1f00d8;
        case 0x1f00e4: goto L1f00e4;
        case 0x1f0134: goto L1f0134;
        case 0x1f0150: goto L1f0150;
        case 0x1f0160: goto L1f0160;
        case 0x1f01b4: goto L1f01b4;
        case 0x1f01d0: goto L1f01d0;
        case 0x1f0220: goto L1f0220;
        case 0x1f023c: goto L1f023c;
        case 0x1f0288: goto L1f0288;
        case 0x1f02a4: goto L1f02a4;
        case 0x1f02bc: goto L1f02bc;
        case 0x1f02d0: goto L1f02d0;
        case 0x1f02e4: goto L1f02e4;
        case 0x1f0344: goto L1f0344;
        case 0x1f0354: goto L1f0354;
        case 0x1f0374: goto L1f0374;
        case 0x1f03b4: goto L1f03b4;
        case 0x1f03cc: goto L1f03cc;
        case 0x1f0414: goto L1f0414;
        case 0x1f0454: goto L1f0454;
        case 0x1f0460: goto L1f0460;
        case 0x1f047c: goto L1f047c;
        case 0x1f0488: goto L1f0488;
        case 0x1f04b4: goto L1f04b4;
        case 0x1f04dc: goto L1f04dc;
        case 0x1f0500: goto L1f0500;
        case 0x1f0528: goto L1f0528;
        case 0x1f05c8: goto L1f05c8;
        case 0x1f05ec: goto L1f05ec;
        case 0x1f06e0: goto L1f06e0;
        case 0x1f0700: goto L1f0700;
        case 0x1f071c: goto L1f071c;
        default: break;
        }
        call.open(0x3a0, saves);
        r[22] = {};
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ee30, 0x1eedb8)) // ReadBGSync
                return;
        L1eedb8:
            if (r[2].ud[0] != 0)
                goto L1f07c8;
            if (call.callGuest(8, 0x1e7cd0, 0x1eedc8)) // ShopTextureLoadFix
                return;
        L1eedc8:
            r[1].ud[0] = 0x1d90000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).shopId));
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x1e7fa0, 0x1eeddc)) // ShopPersonReadStart
                return;
        L1eeddc:
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
            r[1].ud[0] = r[4].ud[0] < 0x1a ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29d370;
                r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
                {
                    const uint32_t target = r[2].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x1ef8d8: goto L1ef8d8;
                    case 0x1eee14: goto L1eee14;
                    case 0x1eee90: goto L1eee90;
                    case 0x1ef6d8: goto L1ef6d8;
                    case 0x1ef554: goto L1ef554;
                    case 0x1ef4b0: goto L1ef4b0;
                    case 0x1f07c8: goto L1f07c8;
                    case 0x1ef70c: goto L1ef70c;
                    case 0x1ef850: goto L1ef850;
                    case 0x1ef0ec: goto L1ef0ec;
                    case 0x1eeeec: goto L1eeeec;
                    case 0x1ef7b4: goto L1ef7b4;
                    case 0x1ef760: goto L1ef760;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L1eee14:
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(r[2].uw[0] + 0x8);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel))) < 128 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x80;
                    r[1].ud[0] = 0x1d90000;
                    shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(shopMenu(call.ram).phaseFrames);
                r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel))) < 128 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1d90000;
                            shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                            goto L1f07c8;
                        L1eee90:
                            r[1].ud[0] = 0x1d90000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                            r[1].ud[0] = 0x1d90000;
                            shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(r[2].uw[0] - 0x8);
                            r[1].ud[0] = 0x1d90000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                            if (sd(r[2].ud[0]) <= 0)
                            {
                                r[1].ud[0] = 0x1d90000;
                                shopMenu(call.ram).fadeLevel = static_cast<uint16_t>(0);
                            }
                            r[1].ud[0] = 0x1d90000;
                            r[2].ud[0] = sx(shopMenu(call.ram).phaseFrames);
                            r[1].ud[0] = sd(r[2].ud[0]) < 27 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                r[1].ud[0] = 0x1d90000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).fadeLevel));
                                if (sd(r[2].ud[0]) <= 0)
                                {
                                    r[22].ud[0] = 1;
                                    goto L1f07c8;
                                L1eeeec:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x50;
                                    if (call.callGuest(8, 0x12b870, 0x1eef00)) // CGamePad::Down
                                        return;
                                L1eef00:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1d90000;
                                        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(shopMenu(call.ram).cursor)));
                                        r[1].ud[0] = 0x1d90000;
                                        r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 2;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                if (r[3].ud[0] != 0)
                                                {
                                                    goto L1ef014;
                                                }
                                                r[2].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0] << 48) >> 48);
                                                r[3].ud[0] = sx((r[2].uw[0] << 1) + (w.shopParty + 0x4360));
                                                r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[3].uw[0] + 0xe)));
                                                r[2].ud[0] = sx(0xffffffff);
                                                DC_ELEMENT(CDngStatusData, items, call.ram, r[3].uw[0] + 0xe) = static_cast<uint16_t>(r[2].uw[0]);
                                                DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[3].uw[0] + 0xdc) = static_cast<uint16_t>(0);
                                                r[19].ud[0] = sx(w.shopItemFlags);
                                                goto L1ef014;
                                            }
                                            r[3].ud[0] = sx((w.shopParty + 0x504) + 0x7ff8);
                                            r[2].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0] << 48) >> 48);
                                            r[2].ud[0] = sx(r[2].uw[0] << 5);
                                            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[4].uw[0])));
                                            r[5] = {};
                                            r[6].ud[0] = 0x20;
                                            if (call.callGuest(8, 0x103568, 0x1eefa4)) // memset
                                                return;
                                        L1eefa4:
                                            r[19].ud[0] = sx(w.shopAttachFlags);
                                        }
                                        else
                                        {
                                            r[4].ud[0] = sx(w.shopParty);
                                            r[5].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0] << 48) >> 48);
                                            r[2].ud[0] = 0xa;
                                            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                            if (r[2].ud[0] == 0)
                                            {
                                                call.ctx->pc = 0x1eefcc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                            }
                                            r[3].ud[0] = call.ctx->lo;
                                            r[2].ud[0] = 0xaa8;
                                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                            r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                                            r[2].ud[0] = 0xa;
                                            bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                            r[3].ud[0] = call.ctx->hi;
                                            r[2].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                                            r[20].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[20].uw[0])));
                                            r[19].ud[0] = sx(w.shopWeaponFlags);
                                        }
                                    L1ef014:
                                        r[4] = r[17];
                                        r[5].ud[0] = 1;
                                        if (call.callGuest(8, 0x1eb2d0, 0x1ef024)) // CalItemMoney
                                            return;
                                    L1ef024:
                                        r[18] = r[2];
                                        r[2].ud[0] = sd(r[17].ud[0]) < 257 ? 1 : 0;
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[4] = r[20];
                                            if (call.callGuest(8, 0x1eb310, 0x1ef040)) // WeaponCalMoney
                                                return;
                                        L1ef040:
                                            r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                                            r[4] = r[20];
                                            r[5] = {};
                                            r[6].ud[0] = 0xf8;
                                            if (call.callGuest(8, 0x103568, 0x1ef058)) // memset
                                                return;
                                        }
                                    L1ef058:
                                        r[5].ud[0] = sx(w.shopParty);
                                        r[2].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]);
                                        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                                        r[3].ud[0] = 0xffff;
                                        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                        if (r[2].ud[0] == 0)
                                        {
                                            DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                        }
                                        else
                                        {
                                            DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                                        }
                                        r[2].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0] << 48) >> 48);
                                        r[2].ud[0] = sx(r[19].uw[0] + (r[2].uw[0] << 2));
                                        word(call, r[2].uw[0]) = 0;
                                        r[1].ud[0] = 0x1d90000;
                                        shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                                        r[4].ud[0] = 0x9a;
                                        if (call.callGuest(8, 0x22cef0, 0x1ef0ac)) // ComMenuSePlay
                                            return;
                                    L1ef0ac:
                                        goto L1f07c8;
                                    }
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x20;
                                    if (call.callGuest(8, 0x12b870, 0x1ef0c8)) // CGamePad::Down
                                        return;
                                L1ef0c8:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1d90000;
                                        shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                                        r[4].ud[0] = 2;
                                        if (call.callGuest(8, 0x22cef0, 0x1ef0e4)) // ComMenuSePlay
                                            return;
                                    L1ef0e4:
                                        goto L1f07c8;
                                    L1ef0ec:
                                        r[1].ud[0] = 0x1da0000;
                                        r[2].ud[0] = sx(commonMenuMes1(call.ram).mesId);
                                        r[5].ud[0] = 0x4b4;
                                        if (r[2].ud[0] != r[5].ud[0])
                                        {
                                            r[2].ud[0] = 0x1da0000;
                                            r[4].ud[0] = 0x1da0b90;
                                            if (call.callGuest(8, 0x150550, 0x1ef110)) // ClsMes::MakeMesWin
                                                return;
                                        }
                                    L1ef110:
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 0x50;
                                        if (call.callGuest(8, 0x12b870, 0x1ef124)) // CGamePad::Down
                                            return;
                                    L1ef124:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[1].ud[0] = 0x1d90000;
                                            r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                                            r[3].ud[0] = sx(((r[3].uw[0] << 6) - r[3].uw[0]) << 2);
                                            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(ShopGood, item, call.ram, w.shopList + r[3].uw[0])));
                                            r[1].ud[0] = 0x1d90000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopDataMove(call.ram).boardSlot));
                                            if (sd(r[2].ud[0]) >= 0)
                                            {
                                                r[5].ud[0] = static_cast<uint64_t>(w.shopNoInput);
                                                r[2].ud[0] = 0x1d90000;
                                                r[4].ud[0] = 0x1d90280;
                                                r[6].ud[0] = 1;
                                                if (call.callGuest(8, 0x1e69a0, 0x1ef174)) // ShopIconMove::IconAutoMove
                                                    return;
                                            L1ef174:
                                                r[2].ud[0] = sx(0xffffffff);
                                                r[1].ud[0] = 0x1d90000;
                                                shopDataMove(call.ram).half02 = static_cast<uint16_t>(r[2].uw[0]);
                                                r[1].ud[0] = 0x1d90000;
                                                shopDataMove(call.ram).destSlot = static_cast<uint16_t>(r[2].uw[0]);
                                                r[1].ud[0] = 0x1d90000;
                                                shopDataMove(call.ram).boardSlot = static_cast<uint16_t>(r[2].uw[0]);
                                                r[1].ud[0] = 0x1d90000;
                                                shopDataMove(call.ram).item = static_cast<uint16_t>(r[2].uw[0]);
                                                r[1].ud[0] = 0x1d90000;
                                                shopDataMove(call.ram).y = 0;
                                                r[1].ud[0] = 0x1d90000;
                                                shopDataMove(call.ram).x = 0;
                                                r[2].ud[0] = 0x1d90000;
                                                r[4].ud[0] = 0x1d90294;
                                                r[5] = {};
                                                r[6].ud[0] = 0xf8;
                                                if (call.callGuest(8, 0x103568, 0x1ef1c0)) // memset
                                                    return;
                                            }
                                        L1ef1c0:
                                            r[4] = r[16];
                                            r[5] = {};
                                            if (call.callGuest(8, 0x1eb2d0, 0x1ef1d0)) // CalItemMoney
                                                return;
                                        L1ef1d0:
                                            r[17] = r[2];
                                            if (call.callGuest(8, 0x231e20, 0x1ef1dc)) // WhatIsKindofItem
                                                return;
                                        L1ef1dc:
                                            DC_MEMBER(ItemShopKey2Frame, buyKind, call.ram, call.sp() + 0x394) = r[2].uw[0];
                                            r[4] = r[16];
                                            r[5].ud[0] = sx(call.sp() + 0x394);
                                            if (call.callGuest(8, 0x2315c0, 0x1ef1f0)) // GetBoardSpace
                                                return;
                                        L1ef1f0:
                                            r[18] = r[2];
                                            r[1].ud[0] = 0x1d90000;
                                            r[3].ud[0] = sx(shopMenu(call.ram).bagFirstRow);
                                            r[20].ud[0] = sx(r[18].uw[0] - ((r[3].uw[0] << 2) + r[3].uw[0]));
                                            r[3].ud[0] = sx(DC_MEMBER(ItemShopKey2Frame, buyKind, call.ram, call.sp() + 0x394));
                                            r[2].ud[0] = 2;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 1;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    if (r[3].ud[0] != 0)
                                                    {
                                                        goto L1ef2d8;
                                                    }
                                                    r[4].ud[0] = sx(w.shopList);
                                                    r[1].ud[0] = 0x1d90000;
                                                    r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                                                    r[2].ud[0] = sx((((r[3].uw[0] << 6) - r[3].uw[0]) << 2) + r[4].uw[0]);
                                                    r[2].ud[0] = sx(DC_FIELD(ShopGood, count, call.ram, r[2].uw[0]));
                                                    DC_MEMBER(ItemShopKey2Frame, iconData[0], call.ram, call.sp() + 0xa0) = r[2].uw[0];
                                                    r[19].ud[0] = sx(w.shopItemFlags);
                                                    goto L1ef2d8;
                                                }
                                                r[1].ud[0] = 0x1d90000;
                                                r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                                                r[3].ud[0] = sx(((r[3].uw[0] << 6) - r[3].uw[0]) << 2);
                                                r[2].ud[0] = sx(w.shopList + r[3].uw[0]);
                                                r[4].ud[0] = sx(call.sp() + 0xa0);
                                                r[5].ud[0] = sx(r[2].uw[0] + 0x4);
                                                r[6].ud[0] = 0xf8;
                                                if (call.callGuest(8, 0x1033b0, 0x1ef294)) // memcpy
                                                    return;
                                            L1ef294:
                                                r[19].ud[0] = sx(w.shopWeaponFlags);
                                            }
                                            else
                                            {
                                                r[1].ud[0] = 0x1d90000;
                                                r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                                                r[3].ud[0] = sx(((r[3].uw[0] << 6) - r[3].uw[0]) << 2);
                                                r[2].ud[0] = sx(w.shopList + r[3].uw[0]);
                                                r[4].ud[0] = sx(call.sp() + 0xa0);
                                                r[5].ud[0] = sx(r[2].uw[0] + 0x4);
                                                r[6].ud[0] = 0x20;
                                                if (call.callGuest(8, 0x1033b0, 0x1ef2d0)) // memcpy
                                                    return;
                                            L1ef2d0:
                                                r[19].ud[0] = sx(w.shopAttachFlags);
                                            }
                                        L1ef2d8:
                                            r[1].ud[0] = 0x1d90000;
                                            shopMenu(call.ram).bagTab = DC_MEMBER(ItemShopKey2Frame, buyKind, call.ram, call.sp() + 0x394);
                                            r[1].ud[0] = 0x1d90000;
                                            r[4].ud[0] = sx(shopMenu(call.ram).cursor);
                                            r[2].ud[0] = 5;
                                            bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                            if (r[2].ud[0] == 0)
                                            {
                                                call.ctx->pc = 0x1ef2fc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                            }
                                            r[3].ud[0] = call.ctx->lo;
                                            r[1].ud[0] = 0x1d90000;
                                            r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                                            r[5].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                            r[2].ud[0] = 5;
                                            bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                            r[3].ud[0] = call.ctx->hi;
                                            r[3].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x34);
                                            f[12] = bozo::ps2f::fromInt(r[3].uw[0]);
                                            f[0] = (((r[5].uw[0] << 2) + r[5].uw[0]) << 3) + 0x94;
                                            f[13] = bozo::ps2f::fromInt(f[0]);
                                            r[2].ud[0] = 0x1d90000;
                                            r[4].ud[0] = 0x1d90280;
                                            r[5] = r[18];
                                            r[6] = r[20];
                                            r[7] = r[16];
                                            r[8].ud[0] = sx(call.sp() + 0xa0);
                                            r[9] = {};
                                            if (call.callGuest(8, 0x1e6930, 0x1ef380)) // ShopIconMove::IconMoveTarSet
                                                return;
                                        L1ef380:
                                            if (sd(r[20].ud[0]) >= 0)
                                            {
                                                r[2].ud[0] = sd(r[20].ud[0]) < 20 ? 1 : 0;
                                                if (r[2].ud[0] != 0)
                                                    goto L1ef3f8;
                                            }
                                            r[5].ud[0] = static_cast<uint64_t>(w.shopNoInput);
                                            r[2].ud[0] = 0x1d90000;
                                            r[4].ud[0] = 0x1d90280;
                                            r[6].ud[0] = 1;
                                            if (call.callGuest(8, 0x1e69a0, 0x1ef3ac)) // ShopIconMove::IconAutoMove
                                                return;
                                        L1ef3ac:
                                            r[2].ud[0] = sx(0xffffffff);
                                            r[1].ud[0] = 0x1d90000;
                                            shopDataMove(call.ram).half02 = static_cast<uint16_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1d90000;
                                            shopDataMove(call.ram).destSlot = static_cast<uint16_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1d90000;
                                            shopDataMove(call.ram).boardSlot = static_cast<uint16_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1d90000;
                                            shopDataMove(call.ram).item = static_cast<uint16_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1d90000;
                                            shopDataMove(call.ram).y = 0;
                                            r[1].ud[0] = 0x1d90000;
                                            shopDataMove(call.ram).x = 0;
                                            r[2].ud[0] = 0x1d90000;
                                            r[4].ud[0] = 0x1d90294;
                                            r[5] = {};
                                            r[6].ud[0] = 0xf8;
                                            if (call.callGuest(8, 0x103568, 0x1ef3f8)) // memset
                                                return;
                                        L1ef3f8:
                                            r[3].ud[0] = 2;
                                            r[2].ud[0] = sx(r[19].uw[0] + (r[18].uw[0] << 2));
                                            word(call, r[2].uw[0]) = r[3].uw[0];
                                            if (call.callGuest(8, 0x22eae0, 0x1ef410)) // PersonalBoardLimmitCheck
                                                return;
                                        L1ef410:
                                            if (call.callGuest(8, 0x1eba20, 0x1ef418)) // ShopSpecialFunc
                                                return;
                                        L1ef418:
                                            r[5].ud[0] = sx(w.shopParty);
                                            r[4].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]);
                                            r[3].ud[0] = 0xffff;
                                            r[2].ud[0] = sd(sx(r[4].uw[0] - r[17].uw[0])) < sd(r[3].ud[0]) ? 1 : 0;
                                            if (r[2].ud[0] == 0)
                                            {
                                                DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                            }
                                            else
                                            {
                                                r[2].ud[0] = sx(r[4].uw[0] + (0 - r[17].uw[0]));
                                                DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                            }
                                            r[4] = {};
                                            r[5] = {};
                                            if (call.callGuest(8, 0x1e71d0, 0x1ef45c)) // SetItemShopTalkMode
                                                return;
                                        L1ef45c:
                                            r[4].ud[0] = 0x9a;
                                            if (call.callGuest(8, 0x22cef0, 0x1ef468)) // ComMenuSePlay
                                                return;
                                        L1ef468:
                                            goto L1f07c8;
                                        }
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 0x20;
                                        if (call.callGuest(8, 0x12b870, 0x1ef484)) // CGamePad::Down
                                            return;
                                    L1ef484:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[4] = {};
                                            r[5] = {};
                                            if (call.callGuest(8, 0x1e71d0, 0x1ef49c)) // SetItemShopTalkMode
                                                return;
                                        L1ef49c:
                                            r[4].ud[0] = 2;
                                            if (call.callGuest(8, 0x22cef0, 0x1ef4a8)) // ComMenuSePlay
                                                return;
                                        L1ef4a8:
                                            goto L1f07c8;
                                        L1ef4b0:
                                            r[1].ud[0] = 0x1da0000;
                                            commonMenuMes3(call.ram).endCursor = 1;
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x40;
                                            if (call.callGuest(8, 0x12b870, 0x1ef4d0)) // CGamePad::Down
                                                return;
                                        L1ef4d0:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[4] = {};
                                                r[5] = {};
                                                if (call.callGuest(8, 0x1e71d0, 0x1ef4e8)) // SetItemShopTalkMode
                                                    return;
                                            L1ef4e8:
                                                r[4].ud[0] = 1;
                                                if (call.callGuest(8, 0x22cef0, 0x1ef4f4)) // ComMenuSePlay
                                                    return;
                                            L1ef4f4:
                                                r[1].ud[0] = 0x1da0000;
                                                commonMenuMes3(call.ram).endCursor = 0;
                                                goto L1f07c8;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x20;
                                            if (call.callGuest(8, 0x12b870, 0x1ef518)) // CGamePad::Down
                                                return;
                                        L1ef518:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[4].ud[0] = 2;
                                                if (call.callGuest(8, 0x22cef0, 0x1ef52c)) // ComMenuSePlay
                                                    return;
                                            L1ef52c:
                                                r[1].ud[0] = 0x1da0000;
                                                commonMenuMes3(call.ram).endCursor = 0;
                                                r[4] = {};
                                                r[5] = {};
                                                if (call.callGuest(8, 0x1e71d0, 0x1ef544)) // SetItemShopTalkMode
                                                    return;
                                            L1ef544:
                                                if (call.callGuest(8, 0x1ecf90, 0x1ef54c)) // ShopCancelGoodReturn2
                                                    return;
                                            L1ef54c:
                                                goto L1f07c8;
                                            L1ef554:
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = 0x60;
                                                if (call.callGuest(8, 0x12b870, 0x1ef568)) // CGamePad::Down
                                                    return;
                                            L1ef568:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1d90000;
                                                    shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                                                    r[2].ud[0] = sx(w.shopHaveItems);
                                                    r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                    r[4] = r[16];
                                                    r[5].ud[0] = sx(call.sp() + 0x398);
                                                    if (call.callGuest(8, 0x2315c0, 0x1ef590)) // GetBoardSpace
                                                        return;
                                                L1ef590:
                                                    if (sd(r[2].ud[0]) < 0)
                                                    {
                                                        r[4].ud[0] = 2;
                                                        if (call.callGuest(8, 0x22cef0, 0x1ef5a4)) // ComMenuSePlay
                                                            return;
                                                    L1ef5a4:
                                                        goto L1f07c8;
                                                    }
                                                    r[7].ud[0] = sx(w.shopParty);
                                                    r[5].ud[0] = sx(r[7].uw[0] + 0x4360);
                                                    r[6].ud[0] = sx((r[7].uw[0] + 0x504) + 0x7ff8);
                                                    r[4].ud[0] = sx(DC_MEMBER(ItemShopKey2Frame, sellKind, call.ram, call.sp() + 0x398));
                                                    r[3].ud[0] = 2;
                                                    if (r[4].ud[0] == r[3].ud[0])
                                                        goto L1ef69c;
                                                    r[3].ud[0] = 1;
                                                    if (r[4].ud[0] != r[3].ud[0])
                                                    {
                                                        if (r[4].ud[0] != 0)
                                                        {
                                                            goto L1ef6bc;
                                                        }
                                                        r[3].ud[0] = sx((r[2].uw[0] << 1) + r[5].uw[0]);
                                                        DC_ELEMENT(CDngStatusData, items, call.ram, r[3].uw[0] + 0xe) = static_cast<uint16_t>(r[16].uw[0]);
                                                        r[2].ud[0] = sx(w.shopHaveItems);
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                        DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[3].uw[0] + 0xdc) = static_cast<uint16_t>(r[2].uw[0]);
                                                    }
                                                    else
                                                    {
                                                        r[3].ud[0] = 0xa;
                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                                        if (r[3].ud[0] == 0)
                                                        {
                                                            call.ctx->pc = 0x1ef618; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                        }
                                                        r[17].ud[0] = call.ctx->lo;
                                                        r[3].ud[0] = 0xa;
                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                                        r[18].ud[0] = call.ctx->hi;
                                                        r[2].ud[0] = 0xaa8;
                                                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                                        r[3].ud[0] = sx((r[7].uw[0] + r[2].uw[0]) + 0x450c);
                                                        r[2].ud[0] = sx(((r[18].uw[0] << 5) - r[18].uw[0]) << 3);
                                                        r[19].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                        r[4] = r[19];
                                                        r[5].ud[0] = sx(w.shopHaveWeapons);
                                                        r[6].ud[0] = 0xf8;
                                                        if (call.callGuest(8, 0x1033b0, 0x1ef668)) // memcpy
                                                            return;
                                                    L1ef668:
                                                        DC_MEMBER(WeaponHave, weaponId, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                                                        r[1].ud[0] = 0x1d90000;
                                                        r[2].ud[0] = sx(shopMenu(call.ram).heldGoods);
                                                        if (sd(r[2].ud[0]) >= 0)
                                                        {
                                                            r[2].ud[0] = sx(r[17].uw[0] + w.shopParty);
                                                            DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[18].uw[0]);
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            r[1].ud[0] = 0x1d90000;
                                                            shopMenu(call.ram).heldGoods = r[2].uw[0];
                                                            goto L1ef6bc;
                                                        L1ef69c:
                                                            r[2].ud[0] = sx(r[2].uw[0] << 5);
                                                            r[17].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                                                            r[4] = r[17];
                                                            r[5].ud[0] = sx(w.shopHaveAttach);
                                                            r[6].ud[0] = 0x20;
                                                            if (call.callGuest(8, 0x1033b0, 0x1ef6b8)) // memcpy
                                                                return;
                                                        L1ef6b8:
                                                            DC_MEMBER(AttachList, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                                                        }
                                                    }
                                                L1ef6bc:
                                                    if (call.callGuest(8, 0x1e6fd0, 0x1ef6c4)) // InitAllHaveData
                                                        return;
                                                L1ef6c4:
                                                    r[4].ud[0] = 2;
                                                    if (call.callGuest(8, 0x22cef0, 0x1ef6d0)) // ComMenuSePlay
                                                        return;
                                                L1ef6d0:
                                                    goto L1f07c8;
                                                L1ef6d8:
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0xf060;
                                                    if (call.callGuest(8, 0x12b870, 0x1ef6ec)) // CGamePad::Down
                                                        return;
                                                L1ef6ec:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = 0x1d90000;
                                                        shopMenu(call.ram).phase = static_cast<uint16_t>(0);
                                                        r[1].ud[0] = 0x1da0000;
                                                        commonMenuMes3(call.ram).endCursor = 0;
                                                        goto L1f07c8;
                                                    L1ef70c:
                                                        r[1].ud[0] = 0x1da0000;
                                                        commonMenuMes3(call.ram).endCursor = 1;
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x60;
                                                        if (call.callGuest(8, 0x12b870, 0x1ef72c)) // CGamePad::Down
                                                            return;
                                                    L1ef72c:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x1ef740)) // ComMenuSePlay
                                                                return;
                                                        L1ef740:
                                                            r[4] = {};
                                                            r[5] = {};
                                                            if (call.callGuest(8, 0x1e71d0, 0x1ef750)) // SetItemShopTalkMode
                                                                return;
                                                        L1ef750:
                                                            r[1].ud[0] = 0x1da0000;
                                                            commonMenuMes3(call.ram).endCursor = 0;
                                                            goto L1f07c8;
                                                        L1ef760:
                                                            r[1].ud[0] = 0x1da0000;
                                                            commonMenuMes3(call.ram).endCursor = 1;
                                                            r[2].ud[0] = 0x1cc0000;
                                                            r[4].ud[0] = 0x1cbc540;
                                                            r[5].ud[0] = 0x60;
                                                            if (call.callGuest(8, 0x12b870, 0x1ef780)) // CGamePad::Down
                                                                return;
                                                        L1ef780:
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                r[1].ud[0] = 0x1d90000;
                                                                shopMenu(call.ram).phase = static_cast<uint16_t>(r[4].uw[0]);
                                                                r[1].ud[0] = 0x1d90000;
                                                                shopMenu(call.ram).phaseFrames = 0;
                                                                r[1].ud[0] = 0x1da0000;
                                                                commonMenuMes3(call.ram).endCursor = 0;
                                                                if (call.callGuest(8, 0x22cef0, 0x1ef7ac)) // ComMenuSePlay
                                                                    return;
                                                            L1ef7ac:
                                                                goto L1f07c8;
                                                            L1ef7b4:
                                                                r[1].ud[0] = 0x1da0000;
                                                                commonMenuMes3(call.ram).endCursor = 1;
                                                                r[2].ud[0] = 0x1cc0000;
                                                                r[4].ud[0] = 0x1cbc540;
                                                                r[5].ud[0] = 0x40;
                                                                if (call.callGuest(8, 0x12b870, 0x1ef7d4)) // CGamePad::Down
                                                                    return;
                                                            L1ef7d4:
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4] = {};
                                                                    r[5] = {};
                                                                    if (call.callGuest(8, 0x1e71d0, 0x1ef7ec)) // SetItemShopTalkMode
                                                                        return;
                                                                L1ef7ec:
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    commonMenuMes3(call.ram).endCursor = 0;
                                                                    r[4].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x22cef0, 0x1ef800)) // ComMenuSePlay
                                                                        return;
                                                                L1ef800:
                                                                    goto L1f07c8;
                                                                }
                                                                r[2].ud[0] = 0x1cc0000;
                                                                r[4].ud[0] = 0x1cbc540;
                                                                r[5].ud[0] = 0x20;
                                                                if (call.callGuest(8, 0x12b870, 0x1ef81c)) // CGamePad::Down
                                                                    return;
                                                            L1ef81c:
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 0x19;
                                                                    r[5].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x1e71d0, 0x1ef834)) // SetItemShopTalkMode
                                                                        return;
                                                                L1ef834:
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    commonMenuMes3(call.ram).endCursor = 0;
                                                                    r[4] = r[5];
                                                                    if (call.callGuest(8, 0x22cef0, 0x1ef848)) // ComMenuSePlay
                                                                        return;
                                                                L1ef848:
                                                                    goto L1f07c8;
                                                                L1ef850:
                                                                    r[2].ud[0] = 0x1cc0000;
                                                                    r[4].ud[0] = 0x1cbc540;
                                                                    r[5].ud[0] = 0x40;
                                                                    if (call.callGuest(8, 0x12b870, 0x1ef864)) // CGamePad::Down
                                                                        return;
                                                                L1ef864:
                                                                    if (r[2].ud[0] != 0)
                                                                    {
                                                                        r[4].ud[0] = 0x14;
                                                                        r[5].ud[0] = 1;
                                                                        if (call.callGuest(8, 0x1e71d0, 0x1ef87c)) // SetItemShopTalkMode
                                                                            return;
                                                                    L1ef87c:
                                                                        if (call.callGuest(8, 0x1eb600, 0x1ef884)) // IncludeBuyItem2
                                                                            return;
                                                                    L1ef884:
                                                                        r[4].ud[0] = 0x9a;
                                                                        if (call.callGuest(8, 0x22cef0, 0x1ef890)) // ComMenuSePlay
                                                                            return;
                                                                    L1ef890:
                                                                        goto L1f07c8;
                                                                    }
                                                                    r[2].ud[0] = 0x1cc0000;
                                                                    r[4].ud[0] = 0x1cbc540;
                                                                    r[5].ud[0] = 0x20;
                                                                    if (call.callGuest(8, 0x12b870, 0x1ef8ac)) // CGamePad::Down
                                                                        return;
                                                                L1ef8ac:
                                                                    if (r[2].ud[0] != 0)
                                                                    {
                                                                        r[4] = {};
                                                                        r[5] = {};
                                                                        if (call.callGuest(8, 0x1e71d0, 0x1ef8c4)) // SetItemShopTalkMode
                                                                            return;
                                                                    L1ef8c4:
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x1ef8d0)) // ComMenuSePlay
                                                                            return;
                                                                    L1ef8d0:
                                                                        goto L1f07c8;
                                                                    L1ef8d8:
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).keeperState));
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            r[1].ud[0] = 0x1d90000;
                                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).shopId));
                                                                            r[4].ud[0] = 1;
                                                                            if (call.callGuest(8, 0x1e8040, 0x1ef8fc)) // ShopPersonBuild
                                                                                return;
                                                                        L1ef8fc:
                                                                            r[1].ud[0] = 0x1d90000;
                                                                            shopMenu(call.ram).keeperState = static_cast<uint16_t>(r[2].uw[0]);
                                                                        }
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[30].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[23].ud[0] = sx(shopMenu(call.ram).bagTab);
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
                                                                        r[2].ud[0] = 1;
                                                                        if (r[3].ud[0] != r[2].ud[0])
                                                                        {
                                                                            if (r[3].ud[0] != 0)
                                                                            {
                                                                                r[2].ud[0] = 2;
                                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                                {
                                                                                    goto L1eff40;
                                                                                }
                                                                                if (call.callGuest(8, 0x1ec170, 0x1ef94c)) // CheckSideKey2
                                                                                    return;
                                                                            L1ef94c:
                                                                                goto L1eff40;
                                                                            }
                                                                            if (call.callGuest(8, 0x1ee280, 0x1ef95c)) // ItemShopSelectKey2
                                                                                return;
                                                                        L1ef95c:
                                                                        }
                                                                        else
                                                                        {
                                                                            if (call.callGuest(8, 0x22ef60, 0x1ef96c)) // PersonalBoardKey
                                                                                return;
                                                                        L1ef96c:
                                                                            r[16] = r[2];
                                                                            if (r[16].ud[0] == 0)
                                                                            {
                                                                                r[2].ud[0] = 0x1cc0000;
                                                                                r[4].ud[0] = 0x1cbc540;
                                                                                r[5].ud[0] = 0x40;
                                                                                if (call.callGuest(8, 0x12b870, 0x1ef98c)) // CGamePad::Down
                                                                                    return;
                                                                            L1ef98c:
                                                                                if (r[2].ud[0] != 0)
                                                                                {
                                                                                    r[2].ud[0] = 0x1d90000;
                                                                                    r[17].ud[0] = 0x1d900d8;
                                                                                    r[5].ud[0] = sx(w.shopHaveItems);
                                                                                    r[20].ud[0] = sx(DC_FIELD(HaveItem, source, call.ram, r[5].uw[0]));
                                                                                    r[2].ud[0] = sx(shopMenu(call.ram).sideColumn);
                                                                                    r[3].ud[0] = 1;
                                                                                    if (r[2].ud[0] != r[3].ud[0])
                                                                                    {
                                                                                        r[4].ud[0] = 2;
                                                                                        if (r[2].ud[0] != r[4].ud[0])
                                                                                        {
                                                                                            goto L1efee4;
                                                                                        }
                                                                                        if (call.callGuest(8, 0x22cef0, 0x1ef9d0)) // ComMenuSePlay
                                                                                            return;
                                                                                    L1ef9d0:
                                                                                        r[2].ud[0] = sx(w.shopHaveItems);
                                                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                                        r[2].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                                                                                        if (r[2].ud[0] != 0)
                                                                                            goto L1efee4;
                                                                                        r[2].ud[0] = 1;
                                                                                        if (r[20].ud[0] == r[2].ud[0])
                                                                                            goto L1efee4;
                                                                                        if (call.callGuest(8, 0x2311a0, 0x1ef9f8)) // IsEnableTrushThrow
                                                                                            return;
                                                                                    L1ef9f8:
                                                                                        if (r[2].ud[0] == 0)
                                                                                            goto L1efee4;
                                                                                        r[2].ud[0] = 1;
                                                                                        half(call, r[17].uw[0] + 0x1c) = static_cast<uint16_t>(r[2].uw[0]);
                                                                                        word(call, r[17].uw[0] + 0x20) = 0;
                                                                                        r[2].ud[0] = sx(w.shopHaveItems);
                                                                                        DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(0);
                                                                                        goto L1efee4;
                                                                                    }
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    r[17].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
                                                                                    r[2].ud[0] = 2;
                                                                                    if (r[4].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        if (r[4].ud[0] != r[3].ud[0])
                                                                                        {
                                                                                            if (r[4].ud[0] != 0)
                                                                                            {
                                                                                                goto L1efa70;
                                                                                            }
                                                                                            r[18].ud[0] = sx(w.shopItemFlags);
                                                                                            goto L1efa70;
                                                                                        }
                                                                                        r[18].ud[0] = sx(w.shopWeaponFlags);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        r[18].ud[0] = sx(w.shopAttachFlags);
                                                                                    }
                                                                                L1efa70:
                                                                                    r[21].ud[0] = sx(r[18].uw[0] + (r[17].uw[0] << 2));
                                                                                    r[18].ud[0] = sx(word(call, r[21].uw[0]));
                                                                                    r[2].ud[0] = 1;
                                                                                    if (r[4].ud[0] == r[2].ud[0])
                                                                                    {
                                                                                        if (r[20].ud[0] == r[2].ud[0])
                                                                                        {
                                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[5].uw[0])));
                                                                                            r[2].ud[0] = 0xb1;
                                                                                            if (r[3].ud[0] != r[2].ud[0])
                                                                                            {
                                                                                                r[2].ud[0] = 0xb2;
                                                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                                                    goto L1efac0;
                                                                                            }
                                                                                            r[4].ud[0] = 2;
                                                                                            if (call.callGuest(8, 0x22cef0, 0x1efab8)) // ComMenuSePlay
                                                                                                return;
                                                                                        L1efab8:
                                                                                            goto L1efee4;
                                                                                        }
                                                                                    }
                                                                                L1efac0:
                                                                                    r[4] = r[17];
                                                                                    if (call.callGuest(8, 0x22f4d0, 0x1efacc)) // PersonalBoardItemGetorSwap
                                                                                        return;
                                                                                L1efacc:
                                                                                    r[3].ud[0] = 1;
                                                                                    if (r[2].ud[0] != r[3].ud[0])
                                                                                    {
                                                                                        r[4].ud[0] = 2;
                                                                                        if (call.callGuest(8, 0x22cef0, 0x1efae4)) // ComMenuSePlay
                                                                                            return;
                                                                                    L1efae4:
                                                                                        goto L1efee4;
                                                                                    }
                                                                                    r[2].ud[0] = sx(w.shopHaveItems);
                                                                                    DC_FIELD(HaveItem, source, call.ram, r[2].uw[0]) = r[18].uw[0];
                                                                                    word(call, r[21].uw[0]) = r[20].uw[0];
                                                                                    r[3].ud[0] = sx(w.shopHaveItems);
                                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                                                    r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                                                    if (r[1].ud[0] != 0)
                                                                                    {
                                                                                        if (call.callGuest(8, 0x1e6fd0, 0x1efb14)) // InitAllHaveData
                                                                                            return;
                                                                                    L1efb14:
                                                                                        r[2].ud[0] = sx(0xffffffff);
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        shopMenu(call.ram).heldGoods = r[2].uw[0];
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        DC_FIELD(HaveItem, menuPart, call.ram, r[3].uw[0]) = r[17].uw[0];
                                                                                    }
                                                                                    r[4].ud[0] = 1;
                                                                                    if (call.callGuest(8, 0x22cef0, 0x1efb38)) // ComMenuSePlay
                                                                                        return;
                                                                                L1efb38:
                                                                                    goto L1efee4;
                                                                                }
                                                                            }
                                                                            if (r[16].ud[0] == 0)
                                                                            {
                                                                                r[2].ud[0] = 0x1cc0000;
                                                                                r[4].ud[0] = 0x1cbc540;
                                                                                r[5].ud[0] = 0x10;
                                                                                if (call.callGuest(8, 0x12b870, 0x1efb5c)) // CGamePad::Down
                                                                                    return;
                                                                            L1efb5c:
                                                                                if (r[2].ud[0] != 0)
                                                                                {
                                                                                    r[2].ud[0] = 1;
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    shopMenu(call.ram).keyHandled = static_cast<uint16_t>(r[2].uw[0]);
                                                                                    r[2].ud[0] = sx(w.shopHaveItems);
                                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                                                    if (r[2].ud[0] == 0)
                                                                                    {
                                                                                        r[4].ud[0] = 2;
                                                                                        if (call.callGuest(8, 0x22cef0, 0x1efb90)) // ComMenuSePlay
                                                                                            return;
                                                                                    L1efb90:
                                                                                        r[2] = {};
                                                                                        goto L1f07cc;
                                                                                    }
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                                    if (call.callGuest(8, 0x2314e0, 0x1efbb4)) // SearchBoardNowPosItemExist
                                                                                        return;
                                                                                L1efbb4:
                                                                                    r[17] = r[2];
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                                                                                    r[2].ud[0] = 1;
                                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        r[2].ud[0] = 2;
                                                                                        if (r[3].ud[0] != r[2].ud[0])
                                                                                        {
                                                                                            if (r[3].ud[0] != 0)
                                                                                            {
                                                                                                goto L1efc34;
                                                                                            }
                                                                                            r[1].ud[0] = 0x1d90000;
                                                                                            r[3].ud[0] = sx(shopMenu(call.ram).cursor << 2);
                                                                                            r[2].ud[0] = sx(w.shopItemFlags);
                                                                                            r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                            goto L1efc34;
                                                                                        }
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        r[3].ud[0] = sx(shopMenu(call.ram).cursor << 2);
                                                                                        r[2].ud[0] = sx(w.shopAttachFlags);
                                                                                        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        r[3].ud[0] = sx(shopMenu(call.ram).cursor << 2);
                                                                                        r[2].ud[0] = sx(w.shopWeaponFlags);
                                                                                        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                    }
                                                                                L1efc34:
                                                                                    r[3].ud[0] = sx(word(call, r[18].uw[0]));
                                                                                    r[2].ud[0] = 1;
                                                                                    if (r[3].ud[0] == r[2].ud[0])
                                                                                    {
                                                                                        r[4].ud[0] = 2;
                                                                                        if (call.callGuest(8, 0x22cef0, 0x1efc50)) // ComMenuSePlay
                                                                                            return;
                                                                                    L1efc50:
                                                                                        goto L1efee4;
                                                                                    }
                                                                                    r[4] = r[17];
                                                                                    if (call.callGuest(8, 0x1e7840, 0x1efc64)) // IsEnableCharge
                                                                                        return;
                                                                                L1efc64:
                                                                                    r[18] = r[2];
                                                                                    if (r[18].ud[0] == 0)
                                                                                        goto L1efdbc;
                                                                                    r[1].ud[0] = sd(r[17].ud[0]) < 258 ? 1 : 0;
                                                                                    if (r[1].ud[0] != 0)
                                                                                    {
                                                                                        r[2].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
                                                                                        if (r[2].ud[0] == 0)
                                                                                        {
                                                                                            r[4] = r[17];
                                                                                            if (call.callGuest(8, 0x1d0e80, 0x1efc94)) // GetItemData
                                                                                                return;
                                                                                        L1efc94:
                                                                                            if (r[2].ud[0] != 0)
                                                                                            {
                                                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, kind, call.ram, r[2].uw[0])));
                                                                                                r[2].ud[0] = r[2].ud[0] & 0x10;
                                                                                                if (r[2].ud[0] == 0)
                                                                                                {
                                                                                                    r[2].ud[0] = sx(w.shopHaveItems);
                                                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                                                    r[2].ud[0] = 0xb9;
                                                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                                                        goto L1efcd4;
                                                                                                }
                                                                                                r[18] = {};
                                                                                                r[4].ud[0] = 4;
                                                                                                r[5].ud[0] = 1;
                                                                                                if (call.callGuest(8, 0x1e71d0, 0x1efcd4)) // SetItemShopTalkMode
                                                                                                    return;
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                L1efcd4:
                                                                                    r[2].ud[0] = sd(r[17].ud[0]) < 257 ? 1 : 0;
                                                                                    if (r[2].ud[0] == 0)
                                                                                    {
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                                        r[2].ud[0] = 0xa;
                                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                                        if (r[2].ud[0] == 0)
                                                                                        {
                                                                                            call.ctx->pc = 0x1efcf8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                                        }
                                                                                        r[20].ud[0] = call.ctx->lo;
                                                                                        r[4] = r[17];
                                                                                        if (call.callGuest(8, 0x1f3dc0, 0x1efd0c)) // IsDefaultWeapon
                                                                                            return;
                                                                                    L1efd0c:
                                                                                        if (r[20].ud[0] == r[2].ud[0])
                                                                                        {
                                                                                            r[4].ud[0] = 4;
                                                                                            r[5].ud[0] = 1;
                                                                                            if (call.callGuest(8, 0x1e71d0, 0x1efd24)) // SetItemShopTalkMode
                                                                                                return;
                                                                                        L1efd24:
                                                                                            r[18] = {};
                                                                                        }
                                                                                        r[2].ud[0] = 0x10c;
                                                                                        if (r[17].ud[0] == r[2].ud[0])
                                                                                        {
                                                                                            if (call.callGuest(8, 0x20bf80, 0x1efd3c)) // GetMenuHebikiriFlag
                                                                                                return;
                                                                                        L1efd3c:
                                                                                            if (r[2].ud[0] == 0)
                                                                                            {
                                                                                                r[4].ud[0] = 4;
                                                                                                r[5].ud[0] = 1;
                                                                                                if (call.callGuest(8, 0x1e71d0, 0x1efd54)) // SetItemShopTalkMode
                                                                                                    return;
                                                                                            L1efd54:
                                                                                                r[18] = {};
                                                                                            }
                                                                                        }
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        r[4].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                                        r[2].ud[0] = 0xa;
                                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                                                                        if (r[2].ud[0] == 0)
                                                                                        {
                                                                                            call.ctx->pc = 0x1efd70; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                                        }
                                                                                        r[2].ud[0] = call.ctx->lo;
                                                                                        r[2].ud[0] = sx(r[2].uw[0] + w.shopParty);
                                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340)));
                                                                                        r[2].ud[0] = 0xa;
                                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                                                                        r[2].ud[0] = call.ctx->hi;
                                                                                        if (r[2].ud[0] == r[3].ud[0])
                                                                                        {
                                                                                            r[18] = {};
                                                                                            r[4].ud[0] = 5;
                                                                                            r[5].ud[0] = 1;
                                                                                            if (call.callGuest(8, 0x1e71d0, 0x1efdb4)) // SetItemShopTalkMode
                                                                                                return;
                                                                                        L1efdb4:
                                                                                            goto L1efdcc;
                                                                                        L1efdbc:
                                                                                            r[4].ud[0] = 4;
                                                                                            r[5].ud[0] = 1;
                                                                                            if (call.callGuest(8, 0x1e71d0, 0x1efdcc)) // SetItemShopTalkMode
                                                                                                return;
                                                                                        }
                                                                                    }
                                                                                L1efdcc:
                                                                                    r[2].ud[0] = sx(w.shopParty);
                                                                                    r[10].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[2].uw[0]);
                                                                                    r[4] = r[17];
                                                                                    r[5].ud[0] = 1;
                                                                                    if (call.callGuest(8, 0x1eb2d0, 0x1efde4)) // CalItemMoney
                                                                                        return;
                                                                                L1efde4:
                                                                                    r[9] = r[2];
                                                                                    r[2].ud[0] = sd(r[17].ud[0]) < 257 ? 1 : 0;
                                                                                    if (r[2].ud[0] == 0)
                                                                                    {
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                                        r[2].ud[0] = 0xa;
                                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                                                                        if (r[2].ud[0] == 0)
                                                                                        {
                                                                                            call.ctx->pc = 0x1efe0c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                                        }
                                                                                        r[3].ud[0] = call.ctx->lo;
                                                                                        r[4].ud[0] = sx(w.shopParty);
                                                                                        r[2].ud[0] = 0xaa8;
                                                                                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                                        r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                                                                                        r[2].ud[0] = 0xa;
                                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                                                                        r[3].ud[0] = call.ctx->hi;
                                                                                        r[2].ud[0] = sx((r[3].uw[0] << 5) - r[3].uw[0]);
                                                                                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                                                                                        r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                                                        r[5].ud[0] = 1;
                                                                                        if (call.callGuest(8, 0x1eb310, 0x1efe58)) // WeaponCalMoney
                                                                                            return;
                                                                                    L1efe58:
                                                                                        r[9].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
                                                                                    }
                                                                                    if (sd(r[9].ud[0]) <= 0)
                                                                                    {
                                                                                        r[9].ud[0] = 1;
                                                                                    }
                                                                                    r[2].ud[0] = sx(r[10].uw[0] + r[9].uw[0]);
                                                                                    r[1].ud[0] = 0x10000;
                                                                                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
                                                                                    if (r[1].ud[0] == 0)
                                                                                    {
                                                                                        r[4].ud[0] = 0x16;
                                                                                        r[5].ud[0] = 1;
                                                                                        if (call.callGuest(8, 0x1e71d0, 0x1efe8c)) // SetItemShopTalkMode
                                                                                            return;
                                                                                    L1efe8c:
                                                                                        r[18] = {};
                                                                                    }
                                                                                    r[1].ud[0] = sd(r[17].ud[0]) < 81 ? 1 : 0;
                                                                                    if (r[1].ud[0] != 0)
                                                                                    {
                                                                                        r[4].ud[0] = 2;
                                                                                        if (call.callGuest(8, 0x22cef0, 0x1efea8)) // ComMenuSePlay
                                                                                            return;
                                                                                    L1efea8:
                                                                                        goto L1efee4;
                                                                                    }
                                                                                    if (r[18].ud[0] != 0)
                                                                                    {
                                                                                        r[2].ud[0] = 0xe;
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        shopMenu(call.ram).phase = static_cast<uint16_t>(r[2].uw[0]);
                                                                                        r[4].ud[0] = 1;
                                                                                        if (call.callGuest(8, 0x22cef0, 0x1efed0)) // ComMenuSePlay
                                                                                            return;
                                                                                    L1efed0:
                                                                                        goto L1efee4;
                                                                                    }
                                                                                    r[4].ud[0] = 2;
                                                                                    if (call.callGuest(8, 0x22cef0, 0x1efee4)) // ComMenuSePlay
                                                                                        return;
                                                                                }
                                                                            }
                                                                        L1efee4:
                                                                            if (r[16].ud[0] != 0)
                                                                            {
                                                                                r[1].ud[0] = 0x1d90000;
                                                                                shopMenu(call.ram).focus = static_cast<uint16_t>(0);
                                                                                r[1].ud[0] = 0x1d90000;
                                                                                r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                                r[2].ud[0] = 5;
                                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                                if (r[2].ud[0] == 0)
                                                                                {
                                                                                    call.ctx->pc = 0x1eff0c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                                }
                                                                                r[3].ud[0] = call.ctx->lo;
                                                                                r[1].ud[0] = 0x1d90000;
                                                                                r[2].ud[0] = sx(shopMenu(call.ram).bagFirstRow);
                                                                                r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                                                                r[1].ud[0] = 0x1d90000;
                                                                                r[2].ud[0] = shopMenu(call.ram).goodsFirstRow;
                                                                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) + 0x4);
                                                                                r[1].ud[0] = 0x1d90000;
                                                                                shopMenu(call.ram).cursor = r[2].uw[0];
                                                                            }
                                                                        }
                                                                    L1eff40:
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).keyHandled));
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            r[2].ud[0] = 0x1cc0000;
                                                                            r[4].ud[0] = 0x1cbc540;
                                                                            r[5].ud[0] = 0x20;
                                                                            if (call.callGuest(8, 0x12b870, 0x1eff64)) // CGamePad::Down
                                                                                return;
                                                                        L1eff64:
                                                                            if (r[2].ud[0] != 0)
                                                                            {
                                                                                r[4].ud[0] = 2;
                                                                                if (call.callGuest(8, 0x22cef0, 0x1eff78)) // ComMenuSePlay
                                                                                    return;
                                                                            L1eff78:
                                                                                r[2].ud[0] = sx(w.shopHaveItems);
                                                                                r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                                r[1].ud[0] = sd(r[17].ud[0]) < 81 ? 1 : 0;
                                                                                if (r[1].ud[0] != 0)
                                                                                {
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
                                                                                    r[2].ud[0] = 2;
                                                                                    if (r[3].ud[0] == r[2].ud[0])
                                                                                    {
                                                                                        r[1].ud[0] = 0x1da0000;
                                                                                        commonMenuMes3(call.ram).mesId = 0xffffffff;
                                                                                        r[2].ud[0] = 1;
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        shopMenu(call.ram).talkPhase = static_cast<uint16_t>(r[2].uw[0]);
                                                                                        if (call.callGuest(8, 0x1eb7b0, 0x1effc0)) // CheckBuyItemFunc2
                                                                                            return;
                                                                                    L1effc0:
                                                                                        r[3].ud[0] = r[2].ud[0] & 0x1;
                                                                                        if (r[3].ud[0] != 0)
                                                                                        {
                                                                                            r[3].ud[0] = 0x18;
                                                                                            r[1].ud[0] = 0x1d90000;
                                                                                            shopMenu(call.ram).phase = static_cast<uint16_t>(r[3].uw[0]);
                                                                                        }
                                                                                        r[3].ud[0] = r[2].ud[0] & 0x6;
                                                                                        if (r[3].ud[0] != 0)
                                                                                        {
                                                                                            r[3].ud[0] = 6;
                                                                                            r[1].ud[0] = 0x1d90000;
                                                                                            shopMenu(call.ram).phase = static_cast<uint16_t>(r[3].uw[0]);
                                                                                            r[3].ud[0] = 2;
                                                                                            r[1].ud[0] = 0x1d90000;
                                                                                            shopMenu(call.ram).focus = static_cast<uint16_t>(r[3].uw[0]);
                                                                                        }
                                                                                        r[2].ud[0] = r[2].ud[0] & 0x8;
                                                                                        if (r[2].ud[0] == 0)
                                                                                            goto L1f0488;
                                                                                        r[2].ud[0] = 0xa;
                                                                                        r[1].ud[0] = 0x1d90000;
                                                                                        shopMenu(call.ram).phase = static_cast<uint16_t>(r[2].uw[0]);
                                                                                        goto L1f0488;
                                                                                    }
                                                                                    r[1].ud[0] = 0x1d90000;
                                                                                    shopMenu(call.ram).focus = static_cast<uint16_t>(r[2].uw[0]);
                                                                                    goto L1f0488;
                                                                                }
                                                                                r[16].ud[0] = sx(DC_FIELD(HaveItem, source, call.ram, r[2].uw[0]));
                                                                                r[2].ud[0] = 2;
                                                                                if (r[16].ud[0] != r[2].ud[0])
                                                                                {
                                                                                    r[2].ud[0] = 1;
                                                                                    if (r[16].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        goto L1f0488;
                                                                                    }
                                                                                    r[16].ud[0] = sx(0xffffffff);
                                                                                    r[4] = {};
                                                                                    goto L1f0088;
                                                                                L1f0060:
                                                                                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                                                                                    r[2].ud[0] = sx(word(call, w.shopFlags + r[3].uw[0]));
                                                                                    if (r[2].ud[0] == 0)
                                                                                    {
                                                                                        r[16] = r[4];
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                                                                                    L1f0088:
                                                                                        r[2].ud[0] = sd(r[4].ud[0]) < 30 ? 1 : 0;
                                                                                        if (r[2].ud[0] != 0)
                                                                                        {
                                                                                            if (call.checkpoint(32, 0x1f0060))
                                                                                                return;
                                                                                            goto L1f0060;
                                                                                        }
                                                                                    }
                                                                                    if (sd(r[16].ud[0]) < 0)
                                                                                    {
                                                                                        r[4].ud[0] = 2;
                                                                                        if (call.callGuest(8, 0x22cef0, 0x1f00a8)) // ComMenuSePlay
                                                                                            return;
                                                                                    L1f00a8:
                                                                                        goto L1f0488;
                                                                                    }
                                                                                    r[2].ud[0] = sx((r[16].uw[0] << 6) - r[16].uw[0]);
                                                                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                                                                    r[2].ud[0] = sx(w.shopList);
                                                                                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                    r[4].ud[0] = sx(call.sp() + 0x1a0);
                                                                                    r[5] = {};
                                                                                    r[6].ud[0] = 0x1f0;
                                                                                    if (call.callGuest(8, 0x103568, 0x1f00d8)) // memset
                                                                                        return;
                                                                                L1f00d8:
                                                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopGood, item, call.ram, r[17].uw[0])));
                                                                                    if (call.callGuest(8, 0x231e20, 0x1f00e4)) // WhatIsKindofItem
                                                                                        return;
                                                                                L1f00e4:
                                                                                    r[18] = r[2];
                                                                                    r[2].ud[0] = 2;
                                                                                    if (r[18].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        r[2].ud[0] = 1;
                                                                                        if (r[18].ud[0] != r[2].ud[0])
                                                                                        {
                                                                                            if (r[18].ud[0] != 0)
                                                                                            {
                                                                                                goto L1f0150;
                                                                                            }
                                                                                            r[2].ud[0] = sx(DC_FIELD(ShopGood, count, call.ram, r[17].uw[0]));
                                                                                            DC_MEMBER(ItemShopKey2Frame, shopData[0], call.ram, call.sp() + 0x1a0) = r[2].uw[0];
                                                                                            goto L1f0150;
                                                                                        }
                                                                                        r[4].ud[0] = sx(call.sp() + 0x1a0);
                                                                                        r[5].ud[0] = sx(r[17].uw[0] + 0x4);
                                                                                        r[6].ud[0] = 0xf8;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f0134)) // memcpy
                                                                                            return;
                                                                                    L1f0134:
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        r[4].ud[0] = sx(call.sp() + 0x1a0);
                                                                                        r[5].ud[0] = sx(r[17].uw[0] + 0x4);
                                                                                        r[6].ud[0] = 0x20;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f0150)) // memcpy
                                                                                            return;
                                                                                    }
                                                                                L1f0150:
                                                                                    r[2].ud[0] = sx(w.shopHaveItems);
                                                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                                    if (call.callGuest(8, 0x231e20, 0x1f0160)) // WhatIsKindofItem
                                                                                        return;
                                                                                L1f0160:
                                                                                    r[19] = r[2];
                                                                                    r[2].ud[0] = 2;
                                                                                    if (r[19].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        r[2].ud[0] = 1;
                                                                                        if (r[19].ud[0] != r[2].ud[0])
                                                                                        {
                                                                                            if (r[19].ud[0] != 0)
                                                                                            {
                                                                                                goto L1f01d0;
                                                                                            }
                                                                                            r[2].ud[0] = sx(w.shopHaveItems);
                                                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                                                            DC_MEMBER(ItemShopKey2Frame, bagData[0], call.ram, call.sp() + 0x298) = r[2].uw[0];
                                                                                            goto L1f01d0;
                                                                                        }
                                                                                        r[4].ud[0] = sx(call.sp() + 0x298);
                                                                                        r[5].ud[0] = sx(w.shopHaveWeapons);
                                                                                        r[6].ud[0] = 0xf8;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f01b4)) // memcpy
                                                                                            return;
                                                                                    L1f01b4:
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        r[4].ud[0] = sx(call.sp() + 0x298);
                                                                                        r[5].ud[0] = sx(w.shopHaveAttach);
                                                                                        r[6].ud[0] = 0x20;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f01d0)) // memcpy
                                                                                            return;
                                                                                    }
                                                                                L1f01d0:
                                                                                    r[2].ud[0] = 2;
                                                                                    if (r[18].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        r[2].ud[0] = 1;
                                                                                        if (r[18].ud[0] != r[2].ud[0])
                                                                                        {
                                                                                            if (r[18].ud[0] != 0)
                                                                                            {
                                                                                                goto L1f023c;
                                                                                            }
                                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_MEMBER(ItemShopKey2Frame, shopData[0], call.ram, call.sp() + 0x1a0))));
                                                                                            r[2].ud[0] = sx(w.shopHaveItems);
                                                                                            DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                            goto L1f023c;
                                                                                        }
                                                                                        r[4].ud[0] = sx(w.shopHaveWeapons);
                                                                                        r[5].ud[0] = sx(call.sp() + 0x1a0);
                                                                                        r[6].ud[0] = 0xf8;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f0220)) // memcpy
                                                                                            return;
                                                                                    L1f0220:
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        r[4].ud[0] = sx(w.shopHaveAttach);
                                                                                        r[5].ud[0] = sx(call.sp() + 0x1a0);
                                                                                        r[6].ud[0] = 0x20;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f023c)) // memcpy
                                                                                            return;
                                                                                    }
                                                                                L1f023c:
                                                                                    r[2].ud[0] = 2;
                                                                                    if (r[19].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        r[2].ud[0] = 1;
                                                                                        if (r[19].ud[0] != r[2].ud[0])
                                                                                        {
                                                                                            if (r[19].ud[0] != 0)
                                                                                            {
                                                                                                goto L1f02a4;
                                                                                            }
                                                                                            r[2].ud[0] = sx(DC_MEMBER(ItemShopKey2Frame, bagData[0], call.ram, call.sp() + 0x298));
                                                                                            DC_FIELD(ShopGood, count, call.ram, r[17].uw[0]) = r[2].uw[0];
                                                                                            goto L1f02a4;
                                                                                        }
                                                                                        r[4].ud[0] = sx(r[17].uw[0] + 0x4);
                                                                                        r[5].ud[0] = sx(call.sp() + 0x298);
                                                                                        r[6].ud[0] = 0xf8;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f0288)) // memcpy
                                                                                            return;
                                                                                    L1f0288:
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        r[4].ud[0] = sx(r[17].uw[0] + 0x4);
                                                                                        r[5].ud[0] = sx(call.sp() + 0x298);
                                                                                        r[6].ud[0] = 0x20;
                                                                                        if (call.callGuest(8, 0x1033b0, 0x1f02a4)) // memcpy
                                                                                            return;
                                                                                    }
                                                                                L1f02a4:
                                                                                    r[3].ud[0] = sx(r[16].uw[0] << 2);
                                                                                    r[2].ud[0] = sx(w.shopFlags);
                                                                                    r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                    r[4].ud[0] = sx(w.shopHaveItems);
                                                                                    if (call.callGuest(8, 0x22e510, 0x1f02bc)) // MenuDataSwap
                                                                                        return;
                                                                                L1f02bc:
                                                                                    r[2].ud[0] = sx(w.shopHaveItems);
                                                                                    r[4].ud[0] = sx(r[2].uw[0] + 0x10);
                                                                                    r[5] = r[17];
                                                                                    if (call.callGuest(8, 0x22e4e0, 0x1f02d0)) // MenuDataSwap
                                                                                        return;
                                                                                L1f02d0:
                                                                                    goto L1f0488;
                                                                                }
                                                                                r[4] = r[17];
                                                                                if (call.callGuest(8, 0x231e20, 0x1f02e4)) // WhatIsKindofItem
                                                                                    return;
                                                                            L1f02e4:
                                                                                DC_MEMBER(ItemShopKey2Frame, swapKind, call.ram, call.sp() + 0x39c) = r[2].uw[0];
                                                                                r[3].ud[0] = sx(DC_MEMBER(ItemShopKey2Frame, swapKind, call.ram, call.sp() + 0x39c));
                                                                                r[2].ud[0] = 2;
                                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                                {
                                                                                    r[2].ud[0] = 1;
                                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                                    {
                                                                                        if (r[3].ud[0] != 0)
                                                                                        {
                                                                                            goto L1f0334;
                                                                                        }
                                                                                        r[19].ud[0] = sx(w.shopItemFlags);
                                                                                        goto L1f0334;
                                                                                    }
                                                                                    r[19].ud[0] = sx(w.shopWeaponFlags);
                                                                                }
                                                                                else
                                                                                {
                                                                                    r[19].ud[0] = sx(w.shopAttachFlags);
                                                                                }
                                                                            L1f0334:
                                                                                r[4] = r[17];
                                                                                r[5].ud[0] = sx(call.sp() + 0x39c);
                                                                                if (call.callGuest(8, 0x2315c0, 0x1f0344)) // GetBoardSpace
                                                                                    return;
                                                                            L1f0344:
                                                                                r[18] = r[2];
                                                                                r[4].ud[0] = sx(DC_MEMBER(ItemShopKey2Frame, swapKind, call.ram, call.sp() + 0x39c));
                                                                                if (call.callGuest(8, 0x22f760, 0x1f0354)) // PersonalRetMax
                                                                                    return;
                                                                            L1f0354:
                                                                                if (sd(r[18].ud[0]) >= 0)
                                                                                {
                                                                                    r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                                                                    if (r[1].ud[0] != 0)
                                                                                        goto L1f037c;
                                                                                }
                                                                                r[4].ud[0] = 2;
                                                                                if (call.callGuest(8, 0x22cef0, 0x1f0374)) // ComMenuSePlay
                                                                                    return;
                                                                            L1f0374:
                                                                                goto L1f0488;
                                                                            L1f037c:
                                                                                r[17].ud[0] = sx(r[19].uw[0] + (r[18].uw[0] << 2));
                                                                                r[19].ud[0] = sx(word(call, r[17].uw[0]));
                                                                                r[3].ud[0] = sx(DC_MEMBER(ItemShopKey2Frame, swapKind, call.ram, call.sp() + 0x39c));
                                                                                r[2].ud[0] = sx(w.shopHaveItems);
                                                                                DC_FIELD(HaveItem, kind, call.ram, r[2].uw[0]) = r[3].uw[0];
                                                                                r[2].ud[0] = sx(w.shopHaveItems);
                                                                                DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[18].uw[0];
                                                                                r[1].ud[0] = 0x1d90000;
                                                                                r[20].ud[0] = sx(shopMenu(call.ram).heldGoods);
                                                                                r[2].ud[0] = sx(w.shopHaveItems);
                                                                                r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                                if (call.callGuest(8, 0x22f550, 0x1f03b4)) // PersonalBoardItemCancel
                                                                                    return;
                                                                            L1f03b4:
                                                                                r[1].ud[0] = sd(r[20].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                                                                                if (r[1].ud[0] == 0)
                                                                                {
                                                                                    r[4] = r[21];
                                                                                    if (call.callGuest(8, 0x231e90, 0x1f03cc)) // WhoIsWeaponEquip
                                                                                        return;
                                                                                L1f03cc:
                                                                                    r[3].ud[0] = 0xa;
                                                                                    bozo::div(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[3].uw[0]);
                                                                                    r[4].ud[0] = call.ctx->hi;
                                                                                    r[3].ud[0] = sx(w.shopParty);
                                                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                    DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[4].uw[0]);
                                                                                }
                                                                                r[2].ud[0] = sx(w.shopHaveItems);
                                                                                DC_FIELD(HaveItem, source, call.ram, r[2].uw[0]) = r[19].uw[0];
                                                                                word(call, r[17].uw[0]) = r[16].uw[0];
                                                                                goto L1f0488;
                                                                            }
                                                                        }
                                                                        r[2].ud[0] = 0x1cc0000;
                                                                        r[4].ud[0] = 0x1cbc540;
                                                                        r[5].ud[0] = 0x80;
                                                                        if (call.callGuest(8, 0x12b870, 0x1f0414)) // CGamePad::Down
                                                                            return;
                                                                    L1f0414:
                                                                        if (r[2].ud[0] != 0)
                                                                        {
                                                                            r[1].ud[0] = 0x1d90000;
                                                                            r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                                                                            r[2].ud[0] = 2;
                                                                            if (r[3].ud[0] != r[2].ud[0])
                                                                            {
                                                                                if (r[3].ud[0] != 0)
                                                                                {
                                                                                    goto L1f047c;
                                                                                }
                                                                                r[2].ud[0] = sx(w.shopParty);
                                                                                r[16].ud[0] = sx(r[2].uw[0] + 0x4360);
                                                                                r[4] = r[16];
                                                                                if (call.callGuest(8, 0x1ebdb0, 0x1f0454)) // SeitonShopItemBoard
                                                                                    return;
                                                                            L1f0454:
                                                                                r[4] = r[16];
                                                                                if (call.callGuest(8, 0x22e660, 0x1f0460)) // SetMenuTrushMark
                                                                                    return;
                                                                            L1f0460:
                                                                            }
                                                                            else
                                                                            {
                                                                                r[2].ud[0] = sx(w.shopParty);
                                                                                r[4].ud[0] = sx((r[2].uw[0] + 0x504) + 0x7ff8);
                                                                                if (call.callGuest(8, 0x1ec080, 0x1f047c)) // SeitonShopAttachBoard
                                                                                    return;
                                                                            }
                                                                        L1f047c:
                                                                            r[4].ud[0] = 1;
                                                                            if (call.callGuest(8, 0x22cef0, 0x1f0488)) // ComMenuSePlay
                                                                                return;
                                                                        }
                                                                    L1f0488:
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[2].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                        if (r[30].ud[0] == r[2].ud[0])
                                                                        {
                                                                            r[1].ud[0] = 0x1d90000;
                                                                            r[2].ud[0] = sx(shopMenu(call.ram).bagTab);
                                                                            if (r[23].ud[0] == r[2].ud[0])
                                                                                goto L1f04b4;
                                                                        }
                                                                        r[4] = {};
                                                                        if (call.callGuest(8, 0x22cef0, 0x1f04b4)) // ComMenuSePlay
                                                                            return;
                                                                    L1f04b4:
                                                                        r[16] = {};
                                                                        r[17] = {};
                                                                        r[18].ud[0] = sx(0xffffffff);
                                                                        r[2].ud[0] = sx(w.shopHaveItems);
                                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                        r[2].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            if (call.callGuest(8, 0x1d0dd0, 0x1f04dc)) // GetCommonItemInfo
                                                                                return;
                                                                        L1f04dc:
                                                                            if (r[2].ud[0] != 0)
                                                                            {
                                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                                                                                r[16].ud[0] = sx(r[2].uw[0] + 0x1f4);
                                                                                goto L1f04f4;
                                                                            }
                                                                        L1f04f4:
                                                                            r[4].ud[0] = sx(w.shopHaveAttach);
                                                                            if (call.callGuest(8, 0x2260b0, 0x1f0500)) // GetAttachVolumeForMsg
                                                                                return;
                                                                        L1f0500:
                                                                            r[17] = r[2];
                                                                            r[2].ud[0] = sx(w.shopHaveItems);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                            r[2].ud[0] = 0x5a;
                                                                            if (r[3].ud[0] == r[2].ud[0])
                                                                            {
                                                                                r[2].ud[0] = sx(w.shopHaveAttach);
                                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, r[2].uw[0])));
                                                                                if (call.callGuest(8, 0x22a840, 0x1f0528)) // GetWeaponMsgNo2
                                                                                    return;
                                                                            L1f0528:
                                                                                r[18] = r[2];
                                                                            }
                                                                        }
                                                                        r[19].ud[0] = sx(0xffffffff);
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                                                                        r[1].ud[0] = 0x1d90000;
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
                                                                        r[4].ud[0] = 1;
                                                                        if (r[3].ud[0] != r[4].ud[0])
                                                                        {
                                                                            if (r[3].ud[0] != 0)
                                                                            {
                                                                                r[2].ud[0] = 2;
                                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                                {
                                                                                    goto L1f0704;
                                                                                }
                                                                                r[16].ud[0] = 0x4b3;
                                                                                goto L1f0704;
                                                                            }
                                                                            r[21].ud[0] = sx(((r[5].uw[0] << 6) - r[5].uw[0]) << 2);
                                                                            r[3].ud[0] = sx(w.shopList + r[21].uw[0]);
                                                                            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ShopGood, item, call.ram, r[3].uw[0])));
                                                                            r[2].ud[0] = sd(r[19].ud[0]) < 257 ? 1 : 0;
                                                                            if (r[2].ud[0] == 0)
                                                                            {
                                                                                r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[3].uw[0] + 0x4)));
                                                                            }
                                                                            r[2].ud[0] = sd(r[19].ud[0]) < 91 ? 1 : 0;
                                                                            if (r[2].ud[0] == 0)
                                                                            {
                                                                                r[1].ud[0] = sd(r[19].ud[0]) < 95 ? 1 : 0;
                                                                                if (r[1].ud[0] != 0)
                                                                                {
                                                                                    r[20].ud[0] = sx(r[3].uw[0] + 0x4);
                                                                                    r[4] = r[20];
                                                                                    if (call.callGuest(8, 0x2260b0, 0x1f05c8)) // GetAttachVolumeForMsg
                                                                                        return;
                                                                                L1f05c8:
                                                                                    r[17] = r[2];
                                                                                }
                                                                            }
                                                                            r[2].ud[0] = 0x5a;
                                                                            if (r[19].ud[0] != r[2].ud[0])
                                                                                goto L1f0704;
                                                                            r[2].ud[0] = sx(r[21].uw[0] + w.shopList);
                                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, r[2].uw[0] + 0x4)));
                                                                            if (call.callGuest(8, 0x22a840, 0x1f05ec)) // GetWeaponMsgNo2
                                                                                return;
                                                                        L1f05ec:
                                                                            r[18] = r[2];
                                                                            r[2].ud[0] = sx(r[21].uw[0] + w.shopList);
                                                                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(AttachList, weaponLevel, call.ram, r[2].uw[0] + 0x4)));
                                                                        }
                                                                        else
                                                                        {
                                                                            r[1].ud[0] = 0x1d90000;
                                                                            r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
                                                                            r[2].ud[0] = 2;
                                                                            if (r[3].ud[0] != r[2].ud[0])
                                                                            {
                                                                                if (r[3].ud[0] != r[4].ud[0])
                                                                                {
                                                                                    if (r[3].ud[0] != 0)
                                                                                    {
                                                                                        goto L1f0704;
                                                                                    }
                                                                                    r[3].ud[0] = sx(w.shopParty + 0x4360);
                                                                                    r[2].ud[0] = sx((r[5].uw[0] << 1) + r[3].uw[0]);
                                                                                    r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[2].uw[0] + 0xe)));
                                                                                    goto L1f0704;
                                                                                }
                                                                                r[4].ud[0] = sx(w.shopParty);
                                                                                r[2].ud[0] = 0xa;
                                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                                                                if (r[2].ud[0] == 0)
                                                                                {
                                                                                    call.ctx->pc = 0x1f0660; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                                }
                                                                                r[3].ud[0] = call.ctx->lo;
                                                                                r[2].ud[0] = 0xaa8;
                                                                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                                r[4].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x450c);
                                                                                r[2].ud[0] = 0xa;
                                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                                                                r[3].ud[0] = call.ctx->hi;
                                                                                r[2].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
                                                                                r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                                                r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                                                r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, level, call.ram, r[2].uw[0] + 0x2)));
                                                                                goto L1f0704;
                                                                            }
                                                                            r[3].ud[0] = sx((w.shopParty + 0x504) + 0x7ff8);
                                                                            r[2].ud[0] = sx(r[5].uw[0] << 5);
                                                                            r[20].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                            if (r[20].ud[0] != 0)
                                                                            {
                                                                                r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[20].uw[0])));
                                                                                if (sd(r[19].ud[0]) > 0)
                                                                                {
                                                                                    r[4] = r[20];
                                                                                    if (call.callGuest(8, 0x2260b0, 0x1f06e0)) // GetAttachVolumeForMsg
                                                                                        return;
                                                                                L1f06e0:
                                                                                    r[17] = r[2];
                                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[20].uw[0])));
                                                                                    r[2].ud[0] = 0x5a;
                                                                                    if (r[3].ud[0] == r[2].ud[0])
                                                                                    {
                                                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, r[20].uw[0])));
                                                                                        if (call.callGuest(8, 0x22a840, 0x1f0700)) // GetWeaponMsgNo2
                                                                                            return;
                                                                                    L1f0700:
                                                                                        r[18] = r[2];
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    L1f0704:
                                                                        r[2].ud[0] = sd(r[19].ud[0]) < 81 ? 1 : 0;
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            r[4] = r[19];
                                                                            if (call.callGuest(8, 0x1d0dd0, 0x1f071c)) // GetCommonItemInfo
                                                                                return;
                                                                        L1f071c:
                                                                            if (r[2].ud[0] != 0)
                                                                            {
                                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, message, call.ram, r[2].uw[0])));
                                                                                r[16].ud[0] = sx(r[2].uw[0] + 0x1f4);
                                                                            }
                                                                        }
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
                                                                        if (r[2].ud[0] == r[16].ud[0])
                                                                        {
                                                                            if (sd(r[18].ud[0]) > 0)
                                                                            {
                                                                                r[1].ud[0] = 0x1da0000;
                                                                                r[3].ud[0] = sx(commonMenuMes2(call.ram).textVars[0]);
                                                                                r[2].ud[0] = sx(r[18].uw[0] + 0x64);
                                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                                    goto L1f0768;
                                                                            }
                                                                            r[1].ud[0] = 0x1da0000;
                                                                            r[2].ud[0] = sx(commonMenuMes2(call.ram).number);
                                                                            if (r[2].ud[0] == r[17].ud[0])
                                                                                goto L1f07c8;
                                                                        }
                                                                    L1f0768:
                                                                        r[2].ud[0] = 1;
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        commonMenuMes2(call.ram).numberSigned = r[2].uw[0];
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        commonMenuMes2(call.ram).numberZero = 0;
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        commonMenuMes2(call.ram).number = r[17].uw[0];
                                                                        if (sd(r[18].ud[0]) > 0)
                                                                        {
                                                                            r[2].ud[0] = sx(r[18].uw[0] + 0x64);
                                                                            r[1].ud[0] = 0x1da0000;
                                                                            commonMenuMes2(call.ram).textVars[0] = r[2].uw[0];
                                                                        }
                                                                        r[1].ud[0] = sd(r[16].ud[0]) < 501 ? 1 : 0;
                                                                        if (r[1].ud[0] != 0)
                                                                        {
                                                                            r[16] = {};
                                                                        }
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        commonMenuMes2(call.ram).mesId = 0xffffffff;
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[4].ud[0] = 0x1da2350;
                                                                        r[5] = r[16];
                                                                        if (call.callGuest(8, 0x150550, 0x1f07c8)) // ClsMes::MakeMesWin
                                                                            return;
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
        }
    L1f07c8:
        r[2] = r[22];
    L1f07cc:
        call.close(0x3a0, saves);
    }
    DC_RESUMES(0x1eed70, 0x1eedb8, 0x1eedc8, 0x1eeddc, 0x1ef8d8, 0x1eee14, 0x1eee90, 0x1ef6d8, 0x1ef554, 0x1ef4b0,
               0x1f07c8, 0x1ef70c, 0x1ef850, 0x1ef0ec, 0x1eeeec, 0x1ef7b4, 0x1ef760, 0x1eef00, 0x1eefa4, 0x1ef024,
               0x1ef040, 0x1ef058, 0x1ef0ac, 0x1ef0c8, 0x1ef0e4, 0x1ef110, 0x1ef124, 0x1ef174, 0x1ef1c0, 0x1ef1d0,
               0x1ef1dc, 0x1ef1f0, 0x1ef294, 0x1ef2d0, 0x1ef380, 0x1ef3ac, 0x1ef3f8, 0x1ef410, 0x1ef418, 0x1ef45c,
               0x1ef468, 0x1ef484, 0x1ef49c, 0x1ef4a8, 0x1ef4d0, 0x1ef4e8, 0x1ef4f4, 0x1ef518, 0x1ef52c, 0x1ef544,
               0x1ef54c, 0x1ef568, 0x1ef590, 0x1ef5a4, 0x1ef668, 0x1ef6b8, 0x1ef6c4, 0x1ef6d0, 0x1ef6ec, 0x1ef72c,
               0x1ef740, 0x1ef750, 0x1ef780, 0x1ef7ac, 0x1ef7d4, 0x1ef7ec, 0x1ef800, 0x1ef81c, 0x1ef834, 0x1ef848,
               0x1ef864, 0x1ef87c, 0x1ef884, 0x1ef890, 0x1ef8ac, 0x1ef8c4, 0x1ef8d0, 0x1ef8fc, 0x1ef94c, 0x1ef95c,
               0x1ef96c, 0x1ef98c, 0x1ef9d0, 0x1ef9f8, 0x1efab8, 0x1efacc, 0x1efae4, 0x1efb14, 0x1efb38, 0x1efb5c,
               0x1efb90, 0x1efbb4, 0x1efc50, 0x1efc64, 0x1efc94, 0x1efcd4, 0x1efd0c, 0x1efd24, 0x1efd3c, 0x1efd54,
               0x1efdb4, 0x1efdcc, 0x1efde4, 0x1efe58, 0x1efe8c, 0x1efea8, 0x1efed0, 0x1efee4, 0x1eff64, 0x1eff78,
               0x1effc0, 0x1f0060, 0x1f00a8, 0x1f00d8, 0x1f00e4, 0x1f0134, 0x1f0150, 0x1f0160, 0x1f01b4, 0x1f01d0,
               0x1f0220, 0x1f023c, 0x1f0288, 0x1f02a4, 0x1f02bc, 0x1f02d0, 0x1f02e4, 0x1f0344, 0x1f0354, 0x1f0374,
               0x1f03b4, 0x1f03cc, 0x1f0414, 0x1f0454, 0x1f0460, 0x1f047c, 0x1f0488, 0x1f04b4, 0x1f04dc, 0x1f0500,
               0x1f0528, 0x1f05c8, 0x1f05ec, 0x1f06e0, 0x1f0700, 0x1f071c);

    // GetItemShopList(int): a leaf (no calls).
    DC_FUNCTION(0x1e68d0, "GetItemShopList__Fi", int, GetItemShopList, (int a0))
    {
        return (((a0 << 2) + a0) << 3) + 0x292020;
    }

    // InitShopItemListData(SHOP_ITEMLIST *): it calls memset.
    DC_FUNCTION(0x1e68f0, "InitShopItemListData__FP13SHOP_ITEMLIST", void, InitShopItemListData, (Pointer<ShopListItem> a0))
    {
        if (!a0)
            return;
        a0->itemId = 0;
        at_103568(a0.address + 4, 0, 248);
    }

    // ShopIconMove::IconMoveTarSet(int, int, int, MENU_ITEMDATA *, float, float, int): it calls memcpy.
    DC_FUNCTION(0x1e6930, "IconMoveTarSet__12ShopIconMoveFiiiP13MENU_ITEMDATAffi", int, ShopIconMove_IconMoveTarSet, (Pointer<ShopIconMove> self, int a1, int a2, int a3, int a4, Float a5, Float a6, int a7))
    {
        self->toBag = a7;
        self->item = a3;
        self->slot = a1;
        self->cell = a2;
        int at_1033b02 = at_1033b0(self.address + 20, a4, 248);
        self->x = a5.bits;
        self->y = a6.bits;
        return at_1033b02;
    }

    // ShopIconMove::IconAutoMoveDraw(): it calls WhatIsKindofItem, fptosi, DrawIconParts.
    DC_FUNCTION(0x1e6e00, "IconAutoMoveDraw__12ShopIconMoveFv", void, ShopIconMove_IconAutoMoveDraw, (Pointer<ShopIconMove> self))
    {
        int item = int16_t(self->item);
        if (item < 81)
            return;
        int whatIsKindofItem = WhatIsKindofItem(item);
        if (shopMenu().bagTab != whatIsKindofItem)
            return;
        int level = 0;
        int item2 = int16_t(self->item);
        if (item2 == 90)
            level = int16_t(self->data.level);
        if (item2 >= 91 && item2 < 95)
            level = int16_t(Pointer<AttachList>(self.address)->values[item2 - 81]);
        int fptosi2 = fptosi(asFloat(self->x));
        DrawIconParts(item2, fptosi2, fptosi(asFloat(self->y)), 0, 640, 128, level);
    }

    // GetItemMoney(int, int): a leaf (no calls).
    DC_FUNCTION(0x1e6ef0, "GetItemMoney__Fii", int, GetItemMoney, (int a0, int a1))
    {
        if (a1)
            return int16_t(*Pointer<uint16_t>((a0 << 2) + 0x291a3e));
        return int16_t(*Pointer<uint16_t>((a0 << 2) + 0x291a3c));
    }

    // ShopPolySetInit(int, int): it calls CCharacter::SetPosition, CCharacter::SetScale, CCharacter::SetRotation.
    DC_FUNCTION(0x1e7080, "ShopPolySetInit__Fii", int, ShopPolySetInit, (int a0, int a1))
    {
        Frame<0x430> frame;
        int i = 0x2922f0;
        int i2 = frame + 0x10;
        int i3 = 27;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int i4 = 0x2924a0;
        int i5 = frame + 0x1c0;
        int i6 = 18;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            Quad quad3 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            *Pointer<Quad>(i5 + 16) = quad3;
            i5 += 32;
        } while (turn(i6 > 0));
        int n = (a0 << 3) + a0;
        int n2 = ((n << 2) - n) << 3;
        int n3 = ((a1 << 1) + a1) << 2;
        int n4 = n3 + (n2 + (frame + 0));
        Pointer<FVector>(frame + 0x400)->x = *Pointer<uint32_t>(n4 + 16);
        Member(FVector, y, frame + 0x404) = *Pointer<uint32_t>(n4 + 20);
        Member(FVector, z, frame + 0x408) = Float(1.0f).bits;
        Member(FVector, w, frame + 0x40c) = 0;
        int i7 = 0;
        for (;;)
        {
            if (i7 >= 4)
            {
                CCharacter_SetPosition(0x1d90480, frame + 0x400);
                CCharacter_SetScale(0x1d90480, frame + 0x410);
                CCharacter_SetRotation(0x1d90480, frame + 0x420);
                return 0x1d90000;
            }
            loopTurned();
            int n5 = i7 << 2;
            int n6 = n5 + (frame + 0);
            *Pointer<uint32_t>(n6 + 1040) = *Pointer<uint32_t>(n3 + (n2 + (frame + 0)) + 24);
            *Pointer<uint32_t>(n6 + 1056) = *Pointer<uint32_t>(n5 + ((a1 << 4) + ((((a0 << 3) + a0) << 5) + (frame + 0))) + 448);
            i7++;
        }
    }

    // SetItemShopTalkMode(int, int): a leaf (no calls).
    DC_FUNCTION(0x1e71d0, "SetItemShopTalkMode__Fii", void, SetItemShopTalkMode, (int a0, int a1))
    {
        if (a0 >= 0)
            shopMenu().phase = a0;
        if (a1 >= 0)
            shopMenu().talkPhase = a1;
        if (int16_t(shopMenu().talkPhase) != 1)
            return;
        commonMenuMes3().mesId = -1;
        shopMenu().messageNo = 65535;
    }

    // ShopIconDraw(short *, unsigned char *, int, int, int, int, int, int): it calls DrawIconParts.
    DC_FUNCTION(0x1e7220, "ShopIconDraw__FPsPUciiiiii", void, ShopIconDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        uint32_t n = a7;
        int i = a3;
        int i2 = a4;
        int i3 = 0;
        for (;;)
        {
            if (i3 >= a2)
                return;
            loopTurned();
            DrawIconParts(int16_t(*Pointer<uint16_t>(a0 + (i3 << 1))), i, i2, a5, a6, n, *Pointer<uint8_t>(a1 + i3));
            i += 40;
            if (i3 % 5 == 4)
            {
                i = a3;
                i2 += 40;
            }
            i3++;
        }
    }

    // ShopCurDraw(int, int, int, int, int, int, int): it calls fptosi, DrawMenuWaku, DrawMenuVibeItem,
    // DrawMenuObjectVibe.
    DC_ROUTINE(0x1e74d0, "ShopCurDraw__Fiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e75ec: goto L1e75ec;
        case 0x1e75fc: goto L1e75fc;
        case 0x1e7634: goto L1e7634;
        case 0x1e7644: goto L1e7644;
        case 0x1e7680: goto L1e7680;
        case 0x1e7708: goto L1e7708;
        case 0x1e771c: goto L1e771c;
        case 0x1e7738: goto L1e7738;
        case 0x1e7748: goto L1e7748;
        case 0x1e775c: goto L1e775c;
        case 0x1e7774: goto L1e7774;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[9];
        r[20] = r[10];
        r[17].ud[0] = sx((r[9].uw[0] << 5) + 0x40);
        r[18].ud[0] = 0x26;
        r[19] = r[18];
        r[2].ud[0] = 1;
        if (r[8].ud[0] != r[2].ud[0])
        {
            if (r[8].ud[0] != 0)
            {
                goto L1e764c;
            }
            r[8].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[8].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(r[4].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 3));
            f[0] = r[2].uw[0];
            f[20] = bozo::ps2f::fromInt(f[0]);
            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[8].uw[0]);
            if (r[8].ud[0] == 0)
            {
                call.ctx->pc = 0x1e7568; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->lo;
            r[3].ud[0] = sx(r[2].uw[0] - r[7].uw[0]);
            if (sd(r[3].ud[0]) < 0)
            {
                r[3] = {};
            }
            r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = 3;
            }
            f[0] = r[5].uw[0] + (((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
            f[21] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).sideColumn);
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[20] = bozo::ps2f::fromInt(r[4].uw[0] + 0xd2);
                r[2].ud[0] = sx(r[5].uw[0] + 0x8c);
                f[0] = r[2].uw[0];
                f[21] = bozo::ps2f::fromInt(f[0]);
            }
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1e75ec)) // fptosi
                return;
        L1e75ec:
            r[16].ud[0] = sx(r[2].uw[0] + 0x1e);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1e75fc)) // fptosi
                return;
        L1e75fc:
            r[3].ud[0] = sx(r[2].uw[0] - 0xa);
        }
        else
        {
            f[20] = bozo::ps2f::fromInt(r[4].uw[0] + 0x90);
            r[2].ud[0] = sx(r[5].uw[0] + 0x9e);
            f[0] = r[2].uw[0];
            f[21] = bozo::ps2f::fromInt(f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1e7634)) // fptosi
                return;
        L1e7634:
            r[16].ud[0] = sx(r[2].uw[0] + 0x1e);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1e7644)) // fptosi
                return;
        L1e7644:
            r[3].ud[0] = sx(r[2].uw[0] - 0xa);
            r[18].ud[0] = 0x64;
        }
    L1e764c:
        f[12] = bozo::ps2f::fromInt(r[16].uw[0]);
        f[0] = r[3].uw[0];
        f[13] = bozo::ps2f::fromInt(f[0]);
        r[4] = r[18];
        r[5] = r[19];
        r[6] = {};
        r[7].ud[0] = sx(world().stayTexture);
        r[8] = r[20];
        if (call.callGuest(8, 0x217b00, 0x1e7680)) // DrawMenuWaku
            return;
    L1e7680:
        if (r[21].ud[0] != 0)
        {
            f[20] = bozo::fadd(call.ctx, f[20], 0x42080000u);
            r[2].ud[0] = 0x41a00000;
            f[0] = r[2].uw[0];
            f[21] = bozo::fadd(call.ctx, f[21], f[0]);
        }
        r[1].ud[0] = 0x1d90000;
        f[1] = shopMenu(call.ram).cursorX;
        f[2] = 0x40800000;
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).cursorX = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[20], f[1]), f[2]));
        r[1].ud[0] = 0x1d90000;
        f[1] = shopMenu(call.ram).cursorY;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[21], f[1]), f[2]));
        r[1].ud[0] = 0x1d90000;
        shopMenu(call.ram).cursorY = f[0];
        r[2].ud[0] = 2;
        if (r[21].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1d90000;
            f[12] = shopMenu(call.ram).cursorX;
            if (call.callGuest(8, 0x1110b0, 0x1e7708)) // fptosi
                return;
        L1e7708:
            r[16] = r[2];
            r[1].ud[0] = 0x1d90000;
            f[12] = shopMenu(call.ram).cursorY;
            if (call.callGuest(8, 0x1110b0, 0x1e771c)) // fptosi
                return;
        L1e771c:
            r[4] = r[16];
            r[5] = r[2];
            r[6] = {};
            r[7].ud[0] = sx(0xfffffff2);
            r[8] = r[20];
            if (call.callGuest(8, 0x22e180, 0x1e7738)) // DrawMenuVibeItem
                return;
        }
    L1e7738:
        r[1].ud[0] = 0x1d90000;
        f[12] = shopMenu(call.ram).cursorX;
        if (call.callGuest(8, 0x1110b0, 0x1e7748)) // fptosi
            return;
    L1e7748:
        r[16] = r[2];
        r[1].ud[0] = 0x1d90000;
        f[12] = shopMenu(call.ram).cursorY;
        if (call.callGuest(8, 0x1110b0, 0x1e775c)) // fptosi
            return;
    L1e775c:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = 1;
        r[7] = r[17];
        if (call.callGuest(8, 0x216f40, 0x1e7774)) // DrawMenuObjectVibe
            return;
    L1e7774:
        world().cursorVibeCnt = world().cursorVibeCnt + 0x1;
        r[4].ud[0] = sx(world().cursorVibeCnt);
        r[3].ud[0] = 0x202f0000;
        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0] | 0xbf00) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            world().cursorVibeCnt = 0;
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1e74d0, 0x1e75ec, 0x1e75fc, 0x1e7634, 0x1e7644, 0x1e7680, 0x1e7708, 0x1e771c, 0x1e7738, 0x1e7748,
               0x1e775c, 0x1e7774);

    // ShopFadeoutDraw(): it calls FrameImageDraw.
    DC_FUNCTION(0x1e7ea0, "ShopFadeoutDraw__Fv", int, ShopFadeoutDraw, ())
    {
        int n = 0;
        int phase = int16_t(shopMenu().phase);
        if (phase != 2)
        {
            if (phase == 1)
            {
                int phaseFrames = shopMenu().phaseFrames;
                n = 128 - ((phaseFrames << 1) + phaseFrames);
            }
        }
        else
        {
            int phaseFrames2 = shopMenu().phaseFrames;
            n = (phaseFrames2 << 1) + phaseFrames2 + 64;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        int frameImageDraw = FrameImageDraw(64, n);
        int phase2 = int16_t(shopMenu().phase);
        if (phase2 == 25 || !phase2)
        {
            shopMenu().phaseFrames = 0;
            return frameImageDraw;
        }
        if (!shopMenu().texturesLoaded)
            return frameImageDraw;
        shopMenu().phaseFrames++;
        return frameImageDraw;
    }

    // ShopPersonReadStart(int, int): it calls ItemShopGetPacFileName, MenuCalcBufAlignment, StartReadBG, LoadFileBG,
    // ReadBG.
    DC_FUNCTION(0x1e7fa0, "ShopPersonReadStart__Fii", int, ShopPersonReadStart, (int a0, int a1))
    {
        Frame<0x70> frame;
        ItemShopGetPacFileName(a0, a1, frame + 0x20);
        int menuCalcBufAlignment = MenuCalcBufAlignment(shopCashBuffer().base + (shopCashBuffer().used << 4));
        StartReadBG();
        if (!LoadFileBG(frame + 0x20, menuCalcBufAlignment, frame + 0x6c))
            return 0;
        ReadBG();
        shopMenu().keeperState = 0;
        return 1;
    }

    // ShopPersonBuild(int, int): it calls ReadBGSync, ItemShopGetImgFileName, GetReadBGFile, GetPackFile,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX, CCharacter::Initialize,
    // CCharacter::LoadPackData and others.
    DC_FUNCTION(0x1e8040, "ShopPersonBuild__Fii", int, ShopPersonBuild, (int a0, int a1))
    {
        Frame<0xe0> frame;
        if (!shopMenu().keeperState && ReadBGSync())
            return 0;
        ItemShopGetImgFileName(a0, a1, frame + 0x50);
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int data = readBGFile->data;
        int n = data + (((int(readBGFile->size) >> 4) + 1) << 4);
        int i = 0x292710;
        int i2 = frame + 0x90;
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
        int keeperBlock = int16_t(shopMenu().keeperBlock);
        Member(TextureFileEntry, slot, frame + 0x94) = keeperBlock;
        Member(TextureFileEntry, slot, frame + 0xa0) = keeperBlock;
        Pointer<TextureFileEntry>(frame + 0x9c)->name = GetPackFile2(data, frame + 0x50, frame + 0xdc);
        CTextureManager_DeleteTextureBlock(0x1c75870, int16_t(shopMenu().keeperBlock));
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x90);
        Member(ShopPersonBuildFrame, buffer2Size, frame + 0xdc) = edMenuBuffer().size - shopCashBuffer().size;
        int buffer2Size = Member(ShopPersonBuildFrame, buffer2Size, frame + 0xdc);
        shopCashBuffer2().base = n;
        shopCashBuffer2().size = buffer2Size;
        shopCashBuffer2().used = 0;
        CCharacter_Initialize(0x1d90480);
        CCharacter_LoadPackData2(0x1d90480, data, 0x29d210, 0x1d900c0, 0x1d900c0, 0);
        int n2 = frame + 0xc0;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x292740);
        CCharacter_SetPosition(0x1d90480, n2);
        ShopPolySetInit(a0, a1);
        if (!menuCharaFrame().rootFrame)
        {
            at_104698(0x29d220);
            return 0;
        }
        shopMenu().keeperMotion = 3;
        menuCharaFrame().motionNo = int16_t(shopMenu().keeperMotion);
        menuCharaFrame().motionFlags = 0;
        menuCharaFrame().motionOverride = Float(-1.0f).bits;
        SetItemShopTalkMode(3, 1);
        shopMenu().idleFrames = 0;
        shopMenu().messageNo = 0;
        ShopMasterVectorSet(0);
        shopMenu().keeperFrames = 0;
        return 2;
    }

    // LocalShopPersonDraw(): it calls CCamera::SetRef, CCamera::SetPos, ShopMasterVectorSet, CCharacter::Step,
    // CCharacter::Draw.
    DC_FUNCTION(0x1e82b0, "LocalShopPersonDraw__Fv", void, LocalShopPersonDraw, ())
    {
        Frame<0x30> frame;
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x292750);
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x292760);
        CCamera_SetRef(0x1da08d0, n);
        CCamera_SetPos(0x1da08d0, frame + 0x20);
        ShopMasterVectorSet(0);
        CCharacter_Step(0x1d90480);
        int keeperFrames = shopMenu().keeperFrames;
        if (keeperFrames < 4)
        {
            shopMenu().keeperFrames = keeperFrames + 1;
            return;
        }
        CCharacter_Draw(0x1d90480);
    }

    // ShopPersonDraw(int): it calls MenuTextureReload, MenuPolygonDraw.
    DC_FUNCTION(0x1e8370, "ShopPersonDraw__Fi", void, ShopPersonDraw, (int a0))
    {
        MenuTextureReload(int16_t(shopMenu().keeperBlock));
        MenuPolygonDraw(128, 0x1e82b0);
    }

    // ShopMasterVectorSet(int): it calls CCamera::GetPos, sceVu0CopyVector, CObject::GetRotation, sceVu0SubVector,
    // atan2f, AngleInterpolate, CCharacter::SetRotation.
    DC_FUNCTION(0x1e83b0, "ShopMasterVectorSet__Fi", int, ShopMasterVectorSet, (int a0))
    {
        Frame<0x60> frame;
        if (a0 != 1 && !a0)
            CCamera_GetPos(0x1da08d0, frame + 0x20);
        sceVu0CopyVector(frame + 0x30, 0x1d90490);
        CObject_GetRotation2(0x1d90480, frame + 0x40);
        sceVu0SubVector(frame + 0x50, frame + 0x30, frame + 0x20);
        Float atan2f2 = atan2f(-asFloat(Pointer<FVector>(frame + 0x50)->x), -asFloat(Member(FVector, z, frame + 0x58)));
        int n = frame + 0x44;
        *Pointer<uint32_t>(n) = AngleInterpolate(asFloat(*Pointer<uint32_t>(n)), atan2f2, asFloat(*Pointer<uint32_t>(0x2a1870)), 0).bits;
        CCharacter_SetRotation(0x1d90480, frame + 0x40);
        return 0x1d90000;
    }

    // ChargeShopLimmitCheck(): a leaf (no calls).
    DC_ROUTINE(0x1e8620, "ChargeShopLimmitCheck__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1e8698: goto L1e8698;
        case 0x1e87c8: goto L1e87c8;
        default: break;
        }
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(shopMenu(call.ram).bagTab << 1);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7800) + r[4].uw[0])));
        r[1].ud[0] = 0x1d90000;
        r[6].ud[0] = shopMenu(call.ram).goodsFirstRow;
        r[3].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x1e8650; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[7].ud[0] = sx(r[3].uw[0] - 0x4);
        if (sd(r[7].ud[0]) < 0)
        {
            r[7] = {};
        }
        r[1].ud[0] = 0x1d90000;
        r[8].ud[0] = sx(shopMenu(call.ram).cursor);
        r[4].ud[0] = sx(r[5].uw[0] - 0x1);
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
            if (r[4].ud[0] == 0)
            {
                goto L1e86ac;
                for (;;)
                {
                L1e8698:
                    r[1].ud[0] = 0x1d90000;
                    r[4].ud[0] = sx(shopMenu(call.ram).cursor - 0x5);
                    r[1].ud[0] = 0x1d90000;
                    shopMenu(call.ram).cursor = r[4].uw[0];
                L1e86ac:
                    r[1].ud[0] = 0x1d90000;
                    r[6].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[1].ud[0] = sd(r[6].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        break;
                    if (call.checkpoint(32, 0x1e8698))
                        return;
                }
                r[4].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[4].uw[0]);
                if (r[4].ud[0] == 0)
                {
                    call.ctx->pc = 0x1e86d0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[4].uw[0] - 0x3);
                r[1].ud[0] = 0x1d90000;
                r[4].ud[0] = shopMenu(call.ram).goodsFirstRow;
                if (sd(r[4].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(0);
                }
                r[1].ud[0] = 0x1d90000;
                r[5].ud[0] = shopMenu(call.ram).goodsFirstRow;
                r[5].ud[0] = sx(((r[5].uw[0] << 2) + r[5].uw[0]) << 3);
                r[4].ud[0] = sx(0x8au - r[5].uw[0]);
                f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsScrollY = f[0];
                if (sd(r[3].ud[0]) <= 0)
                {
                    r[3].ud[0] = 4;
                }
                f[1] = 0x42e40000;
                r[1].ud[0] = 0x1d90000;
                r[4].ud[0] = shopMenu(call.ram).goodsFirstRow;
                if (sd(r[4].ud[0]) >= 0)
                {
                    f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
                }
                else
                {
                    r[5].ud[0] = sx(r[4].uw[0] >> 1);
                    r[4].ud[0] = r[4].ud[0] & 0x1;
                    r[5].ud[0] = r[5].ud[0] | r[4].ud[0];
                    f[0] = bozo::ps2f::fromInt(r[5].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[0], f[0]);
                }
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
                r[3].ud[0] = 0x430e0000;
                f[0] = bozo::fadd(call.ctx, r[3].uw[0], f[1]);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).scrollBarPos = f[0];
                goto L1e888c;
            }
        }
        r[1].ud[0] = sd(r[7].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            goto L1e87dc;
            for (;;)
            {
            L1e87c8:
                r[1].ud[0] = 0x1d90000;
                r[4].ud[0] = shopMenu(call.ram).goodsFirstRow;
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).goodsFirstRow = static_cast<uint8_t>(r[4].uw[0]);
            L1e87dc:
                r[1].ud[0] = 0x1d90000;
                r[6].ud[0] = shopMenu(call.ram).goodsFirstRow;
                r[4].ud[0] = sd(r[7].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                if (r[4].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1e87c8))
                    return;
            }
            r[5].ud[0] = 0x8a;
            f[0] = bozo::ps2f::fromInt(r[5].uw[0] - (((r[6].uw[0] << 2) + r[6].uw[0]) << 3));
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).goodsScrollY = f[0];
            f[1] = 0x42e40000;
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = shopMenu(call.ram).goodsFirstRow;
            if (sd(r[4].ud[0]) >= 0)
            {
                f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
            }
            else
            {
                r[5].ud[0] = sx(r[4].uw[0] >> 1);
                r[4].ud[0] = r[4].ud[0] & 0x1;
                r[5].ud[0] = r[5].ud[0] | r[4].ud[0];
                f[0] = bozo::ps2f::fromInt(r[5].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[0]);
            }
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
            r[3].ud[0] = 0x430e0000;
            f[0] = bozo::fadd(call.ctx, r[3].uw[0], f[1]);
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).scrollBarPos = f[0];
        }
    L1e888c:
        return;
    }
    DC_RESUMES(0x1e8620, 0x1e8698, 0x1e87c8);

    // ExitChargeShop(): it calls ShopMenuExit.
    DC_FUNCTION(0x1e88a0, "ExitChargeShop__Fv", void, ExitChargeShop, ())
    {
        ShopMenuExit();
    }

    // ChargeShopLoop(): it calls ReadBG, ChargeShopKey, DrawChargeShop, ExitChargeShop.
    DC_FUNCTION(0x1e88c0, "ChargeShopLoop__Fv", int, ChargeShopLoop, ())
    {
        ReadBG();
        int chargeShopKey = ChargeShopKey();
        DrawChargeShop();
        if (!chargeShopKey)
            return chargeShopKey;
        ExitChargeShop();
        return chargeShopKey;
    }

    // CalItemMoney(int, int): it calls GetItemMoney.
    DC_FUNCTION(0x1eb2d0, "CalItemMoney__Fii", int, CalItemMoney, (int a0, int a1))
    {
        if (a0 < 81)
            return 0;
        return int16_t(GetItemMoney(a0, a1));
    }

    // WeaponCalMoney(WEAPON_HAVE *, int): it calls CalItemMoney.
    DC_FUNCTION(0x1eb310, "WeaponCalMoney__FP11WEAPON_HAVEi", int, WeaponCalMoney, (int a0, int a1))
    {
        if (!a0)
            return 0;
        int i = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return i;
            loopTurned();
            int n = a0 + (i2 << 5) + 40;
            if (n)
            {
                int itemId = int16_t(Member(WeaponHave, attach[0].itemId, uint32_t(n)));
                if (itemId >= 81)
                    i += CalItemMoney(itemId, a1);
            }
            i2++;
        }
    }

    // ItemShopLoop2(): it calls ReadBG, ItemShopKey2, ItemShopDraw2, ExitItemShop2.
    DC_FUNCTION(0x1ec120, "ItemShopLoop2__Fv", int, ItemShopLoop2, ())
    {
        ReadBG();
        int itemShopKey2 = ItemShopKey2();
        ItemShopDraw2();
        if (!itemShopKey2)
            return itemShopKey2;
        ExitItemShop2();
        return itemShopKey2;
    }

    // GetNowMasterMsgNo2(int, int): it calls CheckBuyItemFunc2.
    DC_FUNCTION(0x1ed470, "GetNowMasterMsgNo2__Fii", int, GetNowMasterMsgNo2, (int a0, int a1))
    {
        int n = ((((a0 << 5) - a0) << 2) + a0) << 4;
        int n2 = (a1 << 2) + a1;
        int n3 = (n2 + (n2 << 2)) << 2;
        int n4 = n + 2000 + n3;
        int phase = int16_t(shopMenu().phase);
        if (!phase)
        {
            int focus = int16_t(shopMenu().focus);
            if (focus == 2)
                return n4 + 60;
            if (focus != 1)
            {
                if (focus)
                    return n4;
                return n4 + 20;
            }
            if (shopMenu().sideColumn == 2)
                return n4 + 40;
            return n4 + 30;
        }
        if (phase == 2 || phase == 25)
            return n4 + 91;
        if (phase == 24)
            return n4 + 90;
        if (phase == 20)
            return n4 + 75;
        if (phase == 12)
        {
            int buyItemFunc2 = CheckBuyItemFunc2();
            if (buyItemFunc2 & 2)
                n4 = n + 2070 + n3;
            if (buyItemFunc2 & 4)
                n4 = n + 2071 + n3;
            if (buyItemFunc2 & 6)
                return n + 2072 + n3;
            return n4;
        }
        if (phase == 6)
            return n4 + 65;
        if (phase == 10 || phase == 11)
            return n4 + 55;
        if (phase == 8)
            return n4 + 58;
        if (phase == 5)
            return n4 + 53;
        if (phase == 4)
            return n4 + 54;
        if (phase == 23)
            return n4 + 51;
        if (phase == 22)
            return n4 + 56;
        if (phase == 21)
            return n4 + 52;
        if (phase != 7)
            return n4;
        return n4 + 50;
    }

    // ShopModelMsgFunc(int): it calls CGamePad::AllOn, GetNowMasterMsgNo2, CGamePad::Down, ClsMes::MakeMesWin,
    // SetShopTalkMsgPos, ClsMes::Step, ClsMes::DrawMesWin, setbilinear and others.
    DC_FUNCTION(0x1ed6e0, "ShopModelMsgFunc__Fi", void, ShopModelMsgFunc, (int a0))
    {
        if (int16_t(shopMenu().keeperState) != 2)
            return;
        int keeperMotion = int16_t(shopMenu().keeperMotion);
        int talkPhase = int16_t(shopMenu().talkPhase);
        if (talkPhase == 1)
        {
            if (shopMenu().phase)
                keeperMotion = 3;
            else if (CGamePad_AllOn(0x1cbc540))
            {
                shopMenu().talkPhase = 0;
                shopMenu().idleFrames = 0;
                keeperMotion = 0;
            }
        }
        else if (!talkPhase)
        {
            keeperMotion = 0;
            if (CGamePad_AllOn(0x1cbc540))
                shopMenu().idleFrames = 0;
            else
            {
                shopMenu().idleFrames++;
                if (int(shopMenu().idleFrames) >= 320)
                {
                    shopMenu().talkPhase = 1;
                    keeperMotion = 3;
                }
            }
        }
        if (int16_t(shopMenu().talkPhase) == 1)
        {
            int nowMasterMsgNo2 = GetNowMasterMsgNo2(a0, int16_t(shopMenu().shopId));
            if (int16_t(shopMenu().messageNo) != nowMasterMsgNo2 || CGamePad_Down(0x1cbc540, 96))
            {
                shopMenu().messageNo = nowMasterMsgNo2;
                commonMenuMes3().mesId = -1;
                ClsMes_MakeMesWin(0x1da3b10, int16_t(shopMenu().messageNo));
                keeperMotion = 3;
            }
            int phase = int16_t(shopMenu().phase);
            if (phase != 1 && phase != 2 && shopMenu().keeperState)
            {
                SetShopTalkMsgPos();
                commonMenuMes3().tailOn = 1;
                commonMenuMes3().anchorMode = 8;
                ClsMes_Step(0x1da3b10);
                if (int(shopMenu().keeperFrames) >= 4)
                    ClsMes_DrawMesWin(0x1da3b10);
                setbilinear(0);
            }
        }
        int state = ClsMes_State(0x1da3b10);
        if (state != 2 && state != 1)
        {
            if (state == 4 || !state)
                keeperMotion = 0;
        }
        else
            keeperMotion = 3;
        if (int16_t(shopMenu().keeperMotion) == keeperMotion)
            return;
        shopMenu().keeperMotion = keeperMotion;
        menuCharaFrame().motionNo = int16_t(shopMenu().keeperMotion);
        menuCharaFrame().motionFlags = 0;
        menuCharaFrame().motionOverride = Float(-1.0f).bits;
    }

    // SetShopTalkMsgPos(): it calls sceVu0CopyVector, CObject::GetScale, MGRotTransPers2D, ClsMes::AutoSet.
    DC_FUNCTION(0x1ed9c0, "SetShopTalkMsgPos__Fv", int, SetShopTalkMsgPos, ())
    {
        Frame<0x50> frame;
        sceVu0CopyVector(frame + 0x10, 0x1d90490);
        CObject_GetScale(0x1d90480, frame + 0x40);
        Pointer<FVector>(frame + 0x10)->x = (asFloat(Pointer<FVector>(frame + 0x10)->x) - 2.0f).bits;
        Member(FVector, y, frame + 0x14) = (asFloat(Member(FVector, y, frame + 0x14)) + asFloat(*Pointer<uint32_t>(0x2a1960)) * asFloat(menuCharaFrame().shopTalkScale)).bits;
        Member(FVector, w, frame + 0x1c) = Float(1.0f).bits;
        MGRotTransPers2D(frame + 0x20, frame + 0x10, 0);
        Pointer<IntPoint>(frame + 0x38)->x = Pointer<IntPoint>(frame + 0x20)->x;
        Member(IntPoint, y, frame + 0x3c) = Member(IntPoint, y, frame + 0x24);
        return ClsMes_AutoSet(0x1da3b10, frame + 0x38);
    }

    // ItemShopGetPacFileName(int, int, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x1eda80, "ItemShopGetPacFileName__FiiPc", int, ItemShopGetPacFileName, (int a0, int a1, int a2))
    {
        Frame<0x110> frame;
        int i = 0x292850;
        int i2 = frame + 0x20;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        at_105568(frame + 0xb0);
        strcat(frame + 0xb0, 0x29d2d8);
        int i4 = 0x2928e0;
        int i5 = frame + 0xd0;
        int i6 = 4;
        while (turn(true))
        {
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
            if (i6 <= 0)
            {
                strcat(frame + 0xd0, frame + 0xb0);
                return at_105568(a2);
            }
        }
    }

    // ItemShopGetImgFileName(int, int, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x1edb60, "ItemShopGetImgFileName__FiiPc", int, ItemShopGetImgFileName, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        int i = 0x292920;
        int i2 = frame + 0x20;
        int i3 = 9;
        while (turn(true))
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
            if (i3 <= 0)
            {
                at_105568(a2);
                return strcat(a2, 0x29d368);
            }
        }
    }
}
