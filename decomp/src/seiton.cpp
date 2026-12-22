// The menus' "sort" (seiton) commands: the items, attachments, Atla tips, the shop's lists and the stock's, each sorted
// by one of several orders that the command steps through. Each list's current order (a word, .sdata = 1) left guest
// RAM for the native world (world.h: seiton...); its board (the command) and its sub (one sort) are its only readers
// and writers. A sub fills its order table (the orders from the current one, the table's first word their count),
// then bubble-sorts the list by comparing pairs, swapping the ones out of order (and the shop's price table with
// them); it answers whether anything moved. The board tries the orders in turn until one moves something.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(int16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(v)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        constexpr std::initializer_list<Call::Save> kSaves5 = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr std::initializer_list<Call::Save> kSaves7 = {
            {31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr std::initializer_list<Call::Save> kSaves4 = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr std::initializer_list<Call::Save> kSaves3 = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr std::initializer_list<Call::Save> kSaves2 = {{31, 0x10}, {16, 0}};

        // What a sub sorts: an item pack's ids (halfwords from + 0xE, its count the pack's first byte; SwapItem(pack,
        // i, j)); attachments (32 bytes each; swapped whole); halfword ids (the stock's charge items: swapped with
        // their second table, + 0x78; the Atla tips, the list at 0x1DA8110).
        enum class Kind
        {
            item,
            attach,
            charge,
            tip
        };

        struct Sub
        {
            Kind kind;
            int32_t World::*order;
            uint32_t frame;
            const std::initializer_list<Call::Save> *saves;
            uint32_t table, count, fillHead;
            int base, result, outer, inner; // registers
            int32_t outerCount, innerCount; // 0: the pack's
            uint32_t outerHead, innerHead;
            uint32_t compare, compared, swap, swapped;
            uint32_t extra, extraDone; // the shop's price swap, the charge items' second swap: 0 none
            uint32_t World::*prices;   // the shop's price table (world.h), or none
        };

        constexpr uint32_t kSwapItem = 0x2317c0, kSwapInts = 0x22e510, kSwapAttach = 0x22e5d0, kSwapShorts = 0x22e4e0;

        constexpr Sub kShopItemSub = {Kind::item, &World::seitonShopItem, 0x50, &kSaves5, 0x2927d0, 9, 0x1ebc9c, 19, 18,
            16, 17, 0, 0, 0x1ebcf0, 0x1ebcfc, 0x1ebb50, 0x1ebd1c, kSwapItem, 0x1ebd38, kSwapInts, 0x1ebd54,
            &World::shopItemFlags};
        constexpr Sub kItemSub = {Kind::item, &World::seitonItem, 0x50, &kSaves5, 0x2955f0, 9, 0x23194c, 19, 18, 16,
            17, 0, 0, 0x2319a0, 0x2319ac, 0x231800, 0x2319cc, kSwapItem, 0x2319e8, 0, 0, nullptr};
        constexpr Sub kShopAttachSub = {Kind::attach, &World::seitonShopAttach, 0x70, &kSaves7, 0x292800, 5, 0x1ebf74,
            19, 18, 16, 17, 39, 40, 0x1ebfc8, 0x1ebfd4, 0x1ebe40, 0x1ebff4, kSwapAttach, 0x1ec00c, kSwapInts, 0x1ec028,
            &World::shopAttachFlags};
        constexpr Sub kAttachSub = {Kind::attach, &World::seitonAttach, 0x70, &kSaves7, 0x295620, 5, 0x231ca4, 17, 19,
            16, 18, 39, 40, 0x231cf8, 0x231d04, 0x231b70, 0x231d24, kSwapAttach, 0x231d3c, 0, 0, nullptr};
        constexpr Sub kChargeItemSub = {Kind::charge, &World::seitonChargeItem, 0x70, &kSaves7, 0x295ff0, 9, 0x23fb74,
            17, 19, 16, 18, 59, 60, 0x23fbc8, 0x23fbd4, 0x23fa20, 0x23fbf4, kSwapShorts, 0x23fc0c, kSwapShorts,
            0x23fc1c, nullptr};
        constexpr Sub kChargeAttachSub = {Kind::attach, &World::seitonChargeAttach, 0x70, &kSaves7, 0x296020, 5,
            0x23fe24, 17, 19, 16, 18, 29, 30, 0x23fe78, 0x23fe84, 0x23fcf0, 0x23fea4, kSwapAttach, 0x23febc, 0, 0,
            nullptr};
        constexpr Sub kTipSub = {Kind::tip, &World::seitonAtoraTip, 0x40, &kSaves4, 0x293eb0, 3, 0x21c184, 16, 8, 17,
            18, 119, 120, 0x21c1e0, 0x21c1ec, 0x21c090, 0x21c20c, kSwapShorts, 0x21c224, 0, 0, nullptr};

        // A sub: 1 when the sort moved something, else 0.
        void sub(const Call &call, const Sub &s)
        {
            auto &r = call.ctx->r;
            World &w = world();
            const bool tip = s.kind == Kind::tip;
            const int order = tip ? 5 : 4, index = tip ? 4 : 16;
            const int a = tip ? 10 : 21, b = tip ? 9 : 20; // the pair's elements (attach, charge, tip)
            const uint32_t from = call.from;
            if (from == s.fillHead)
                goto fill;
            if (from == s.outerHead)
                goto outerBody;
            if (from == s.innerHead)
                goto innerBody;
            if (from == s.compared)
                goto compared;
            if (from == s.swapped)
                goto swapped;
            if (s.extra != 0 && from == s.extraDone)
                goto extraDone;
            call.open(s.frame, *s.saves);
            if (!tip)
                r[s.base] = r[4];
            r[order].ud[0] = sx(static_cast<uint32_t>(w.*s.order));
            r[index] = r[0];
            for (;;)
            {
                r[2].ud[0] = sd(r[index].ud[0]) < s.count ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, s.fillHead))
                    return;
            fill:
                r[3].ud[0] = sx(r[order].uw[0] << 2);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(s.table);
                word(call, r[2].uw[0] + r[3].uw[0]) = r[index].uw[0];
                r[order].ud[0] = sx(r[order].uw[0] + 1);
                r[2].ud[0] = sd(r[order].ud[0]) < s.count ? 1 : 0;
                if (r[2].ud[0] == 0)
                    r[order] = r[0];
                r[index].ud[0] = sx(r[index].uw[0] + 1);
            }
            r[2].ud[0] = s.count;
            r[1].ud[0] = 0x290000;
            word(call, s.table) = s.count;
            r[s.result] = r[0];
            if (tip)
            {
                r[1].ud[0] = 0x1db0000;
                r[16].ud[0] = sx(menuAtoraSel(call.ram).tipList);
            }
            r[s.outer] = r[0];
            for (;;)
            {
                if (s.kind == Kind::item)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[s.base].uw[0]}));
                    r[2].ud[0] = sd(r[s.outer].ud[0]) < sd(sx(r[2].uw[0] - 1)) ? 1 : 0;
                }
                else
                    r[2].ud[0] = sd(r[s.outer].ud[0]) < s.outerCount ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, s.outerHead))
                    return;
            outerBody:
                r[s.inner].ud[0] = sx(r[s.outer].uw[0] + 1);
                for (;;)
                {
                    if (s.kind == Kind::item)
                    {
                        r[2].ud[0] =
                            static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[s.base].uw[0]}));
                        r[2].ud[0] = sd(r[s.inner].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    }
                    else
                        r[2].ud[0] = sd(r[s.inner].ud[0]) < s.innerCount ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, s.innerHead))
                        return;
                innerBody:
                    switch (s.kind)
                    {
                    case Kind::item:
                        r[2].ud[0] = sx(r[s.outer].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[s.base].uw[0]);
                        r[4].ud[0] = sh(DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0] + 0xe));
                        r[2].ud[0] = sx(r[s.inner].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[s.base].uw[0]);
                        r[5].ud[0] = sh(DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0] + 0xe));
                        break;
                    case Kind::attach:
                        r[2].ud[0] = sx(r[s.outer].uw[0] << 5);
                        r[a].ud[0] = sx(r[s.base].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[s.inner].uw[0] << 5);
                        r[b].ud[0] = sx(r[s.base].uw[0] + r[2].uw[0]);
                        r[4] = r[a], r[5] = r[b];
                        break;
                    case Kind::charge:
                    case Kind::tip:
                        r[2].ud[0] = sx(r[s.outer].uw[0] << 1);
                        r[a].ud[0] = sx(r[s.base].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sh(half(call, r[a].uw[0]));
                        r[2].ud[0] = sx(r[s.inner].uw[0] << 1);
                        r[b].ud[0] = sx(r[s.base].uw[0] + r[2].uw[0]);
                        r[5].ud[0] = sh(half(call, r[b].uw[0]));
                        break;
                    }
                    if (call.callGuest(8, s.compare, s.compared))
                        return;
                compared:
                    if (sd(r[2].ud[0]) > 0)
                    {
                        if (s.kind == Kind::item)
                            r[4] = r[s.base], r[5] = r[s.outer], r[6] = r[s.inner];
                        else
                            r[4] = r[a], r[5] = r[b];
                        if (call.callGuest(8, s.swap, s.swapped))
                            return;
                    swapped:
                        if (s.extra != 0)
                        {
                            if (s.kind == Kind::charge)
                            {
                                r[4].ud[0] = sx(r[a].uw[0] + 0x78);
                                r[5].ud[0] = sx(r[b].uw[0] + 0x78);
                            }
                            else
                            {
                                r[3].ud[0] = sx(world().*s.prices);
                                r[2].ud[0] = sx(r[s.outer].uw[0] << 2);
                                r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[s.inner].uw[0] << 2);
                                r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            }
                            if (call.callGuest(8, s.extra, s.extraDone))
                                return;
                        }
                    extraDone:
                        r[s.result].ud[0] = 1;
                    }
                    r[s.inner].ud[0] = sx(r[s.inner].uw[0] + 1);
                }
                r[s.outer].ud[0] = sx(r[s.outer].uw[0] + 1);
            }
            r[2] = r[s.result];
            call.close(s.frame, *s.saves);
        }

        // A board: no list (when it takes one), nothing; else up to `count` orders tried from the current one, each
        // that moved nothing passing to the next (after the last, `wrap`), until one moves something. The attachment
        // boards answer 1 (0 for no list).
        enum class Check
        {
            none,
            item,
            attach
        };

        struct Board
        {
            Check check;
            bool tip; // no list: the Atla tips
            int32_t World::*order;
            uint32_t sub, returned, head;
            int32_t count, wrap;
            int temp;          // the register the loop's test and the order's step use
            uint32_t argument; // added to the list: the stock's attachments at + 0x1E00
        };

        void board(const Call &call, const Board &b)
        {
            auto &r = call.ctx->r;
            World &w = world();
            const auto &saves = b.tip ? kSaves2 : kSaves3;
            const uint32_t frame = b.tip ? 0x20 : 0x30;
            const int t = b.temp;
            if (call.from == b.head)
                goto body;
            if (call.from == b.returned)
                goto returned;
            call.open(frame, saves);
            if (!b.tip)
            {
                r[17] = r[4];
                if (b.check == Check::item && r[17].ud[0] == 0)
                    goto out;
                if (b.check == Check::attach && r[17].ud[0] == 0)
                {
                    r[2] = r[0];
                    goto out;
                }
            }
            r[16] = r[0];
            for (;;)
            {
                r[t].ud[0] = sd(r[16].ud[0]) < b.count ? 1 : 0;
                if (r[t].ud[0] == 0)
                    break;
                if (call.checkpoint(32, b.head))
                    return;
            body:
                if (!b.tip)
                {
                    if (b.argument != 0)
                        r[4].ud[0] = sx(r[17].uw[0] + b.argument);
                    else
                        r[4] = r[17];
                }
                if (call.callGuest(8, b.sub, b.returned))
                    return;
            returned:
                if (r[2].ud[0] != 0)
                    goto moved;
                r[t].ud[0] = sx(static_cast<uint32_t>(w.*b.order));
                r[t].ud[0] = sx(r[t].uw[0] + 1);
                w.*b.order = static_cast<int32_t>(r[t].uw[0]);
                r[t].ud[0] = sx(static_cast<uint32_t>(w.*b.order));
                r[t].ud[0] = sd(r[t].ud[0]) < b.count ? 1 : 0;
                if (r[t].ud[0] == 0)
                {
                    if (b.wrap != 0)
                        r[t].ud[0] = static_cast<uint32_t>(b.wrap);
                    w.*b.order = b.wrap;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            }
        moved:
            if (b.check == Check::attach)
                r[2].ud[0] = 1;
        out:
            call.close(frame, saves);
        }
    }

    DC_FUNCTION(0x1ebc70, "SeitonShopItemBoardSub__FP9ITEM_PACK", int, SeitonShopItemBoardSub, (Pointer<ItemPack> a0))
    {
        World &w = world();
        int seitonShopItem = w.seitonShopItem;
        for (int i = 0; turn(i < 9); i++)
        {
            *Pointer<uint32_t>((seitonShopItem << 2) + 0x2927d0) = i;
            seitonShopItem++;
            if (seitonShopItem >= 9)
                seitonShopItem = 0;
        }
        *Pointer<uint32_t>(0x2927d0) = 9;
        int n = 0;
        int i2 = 0;
        int shopItemFlags;
        for (;;)
        {
            if (i2 >= *Pointer<int8_t>(a0.address) - 1)
                return n;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < *Pointer<int8_t>(a0.address)); i3++)
            {
                if (CompItem1(int16_t(a0->items[i2]), int16_t(a0->items[i3])) > 0)
                {
                    SwapItem(a0, i2, i3);
                    shopItemFlags = w.shopItemFlags;
                    MenuDataSwap3(shopItemFlags + (i2 << 2), shopItemFlags + (i3 << 2));
                    n = 1;
                }
            }
            i2++;
        }
    }
    DC_FUNCTION(0x231920, "SeitonItemBoardSub__FP9ITEM_PACK", int, SeitonItemBoardSub, (Pointer<ItemPack> a0))
    {
        int seitonItem = world().seitonItem;
        for (int i = 0; turn(i < 9); i++)
        {
            *Pointer<uint32_t>((seitonItem << 2) + 0x2955f0) = i;
            seitonItem++;
            if (seitonItem >= 9)
                seitonItem = 0;
        }
        *Pointer<uint32_t>(0x2955f0) = 9;
        int n = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= *Pointer<int8_t>(a0.address) - 1)
                return n;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < *Pointer<int8_t>(a0.address)); i3++)
            {
                if (CompItem(int16_t(a0->items[i2]), int16_t(a0->items[i3])) > 0)
                {
                    SwapItem(a0, i2, i3);
                    n = 1;
                }
            }
            i2++;
        }
    }
    DC_FUNCTION(0x1ebf40, "SeitonShopAttachBoardSub__FP11ATTACH_LIST", int, SeitonShopAttachBoardSub, (int a0))
    {
        World &w = world();
        int seitonShopAttach = w.seitonShopAttach;
        for (int i = 0; turn(i < 5); i++)
        {
            *Pointer<uint32_t>((seitonShopAttach << 2) + 0x292800) = i;
            seitonShopAttach++;
            if (seitonShopAttach >= 5)
                seitonShopAttach = 0;
        }
        *Pointer<uint32_t>(0x292800) = 5;
        int n = 0;
        int i2 = 0;
        int n2;
        int n3;
        int shopAttachFlags;
        for (;;)
        {
            if (i2 >= 39)
                return n;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < 40); i3++)
            {
                n2 = a0 + (i2 << 5);
                n3 = a0 + (i3 << 5);
                if (CompAttach1(n2, n3) > 0)
                {
                    MenuDataSwap5(n2, n3);
                    shopAttachFlags = w.shopAttachFlags;
                    MenuDataSwap3(shopAttachFlags + (i2 << 2), shopAttachFlags + (i3 << 2));
                    n = 1;
                }
            }
            i2++;
        }
    }
    DC_FUNCTION(0x231c70, "SeitonAttachBoardSub__FP11ATTACH_LIST", int, SeitonAttachBoardSub, (int a0))
    {
        int seitonAttach = world().seitonAttach;
        for (int i = 0; turn(i < 5); i++)
        {
            *Pointer<uint32_t>((seitonAttach << 2) + 0x295620) = i;
            seitonAttach++;
            if (seitonAttach >= 5)
                seitonAttach = 0;
        }
        *Pointer<uint32_t>(0x295620) = 5;
        int n = 0;
        int i2 = 0;
        int n2;
        int n3;
        for (;;)
        {
            if (i2 >= 39)
                return n;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < 40); i3++)
            {
                n2 = a0 + (i2 << 5);
                n3 = a0 + (i3 << 5);
                if (CompAttach(n2, n3) > 0)
                {
                    MenuDataSwap5(n2, n3);
                    n = 1;
                }
            }
            i2++;
        }
    }
    DC_FUNCTION(0x23fb40, "SeitonChargeItemBoardSub__10CStockItemFv", int, CStockItem_SeitonChargeItemBoardSub, (int self))
    {
        int seitonChargeItem = world().seitonChargeItem;
        for (int i = 0; turn(i < 9); i++)
        {
            *Pointer<uint32_t>((seitonChargeItem << 2) + 0x295ff0) = i;
            seitonChargeItem++;
            if (seitonChargeItem >= 9)
                seitonChargeItem = 0;
        }
        *Pointer<uint32_t>(0x295ff0) = 9;
        int n = 0;
        int i2 = 0;
        int n2;
        int n3;
        for (;;)
        {
            if (i2 >= 59)
                return n;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < 60); i3++)
            {
                n2 = self + (i2 << 1);
                n3 = self + (i3 << 1);
                if (CompChargeItem(int16_t(*Pointer<uint16_t>(n2)), int16_t(*Pointer<uint16_t>(n3))) > 0)
                {
                    MenuDataSwap2(n2, n3);
                    MenuDataSwap2(n2 + 120, n3 + 120);
                    n = 1;
                }
            }
            i2++;
        }
    }
    DC_FUNCTION(0x23fdf0, "SeitonAttachBoardSub__FP11ATTACH_LIST", int, SeitonAttachBoardSub2, (int a0))
    {
        int seitonChargeAttach = world().seitonChargeAttach;
        for (int i = 0; turn(i < 5); i++)
        {
            *Pointer<uint32_t>((seitonChargeAttach << 2) + 0x296020) = i;
            seitonChargeAttach++;
            if (seitonChargeAttach >= 5)
                seitonChargeAttach = 0;
        }
        *Pointer<uint32_t>(0x296020) = 5;
        int n = 0;
        int i2 = 0;
        int n2;
        int n3;
        for (;;)
        {
            if (i2 >= 29)
                return n;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < 30); i3++)
            {
                n2 = a0 + (i2 << 5);
                n3 = a0 + (i3 << 5);
                if (CompChargeAttach(n2, n3) > 0)
                {
                    MenuDataSwap5(n2, n3);
                    n = 1;
                }
            }
            i2++;
        }
    }
    DC_FUNCTION(0x21c160, "SeitonAtoraTipBoardSub__Fv", int, SeitonAtoraTipBoardSub, ())
    {
        int seitonAtoraTip = world().seitonAtoraTip;
        for (int i = 0; turn(i < 3); i++)
        {
            *Pointer<uint32_t>((seitonAtoraTip << 2) + 0x293eb0) = i;
            seitonAtoraTip++;
            if (seitonAtoraTip >= 3)
                seitonAtoraTip = 0;
        }
        *Pointer<uint32_t>(0x293eb0) = 3;
        int n = 0;
        int tipList = menuAtoraSel().tipList;
        int i2 = 0;
        int n2;
        int n3;
        for (;;)
        {
            if (i2 >= 119)
                return n;
            loopTurned();
            for (int i3 = i2 + 1; turn(i3 < 120); i3++)
            {
                n2 = tipList + (i2 << 1);
                n3 = tipList + (i3 << 1);
                if (CompTip(int16_t(*Pointer<uint16_t>(n2)), int16_t(*Pointer<uint16_t>(n3))) > 0)
                {
                    MenuDataSwap2(n2, n3);
                    n = 1;
                }
            }
            i2++;
        }
    }

    DC_FUNCTION(0x1ebdb0, "SeitonShopItemBoard__FP9ITEM_PACK", void, SeitonShopItemBoard, (int a0))
    {
        World &w = world();
        if (!a0)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 9)
                return;
            loopTurned();
            if (SeitonShopItemBoardSub(a0))
                return;
            w.seitonShopItem++;
            if (w.seitonShopItem >= 9)
                w.seitonShopItem = 1;
            i++;
        }
    }
    DC_FUNCTION(0x231a40, "SeitonItemBoard__FP9ITEM_PACK", void, SeitonItemBoard, (int a0))
    {
        World &w = world();
        if (!a0)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 9)
                return;
            loopTurned();
            if (SeitonItemBoardSub(a0))
                return;
            w.seitonItem++;
            if (w.seitonItem >= 9)
                w.seitonItem = 1;
            i++;
        }
    }
    DC_FUNCTION(0x1ec080, "SeitonShopAttachBoard__FP11ATTACH_LIST", void, SeitonShopAttachBoard, (int a0))
    {
        World &w = world();
        if (!a0)
            return;
        for (int i = 0; turn(i < 5); i++)
        {
            if (SeitonShopAttachBoardSub(a0))
                break;
            w.seitonShopAttach++;
            if (w.seitonShopAttach >= 5)
                w.seitonShopAttach = 0;
        }
    }
    DC_FUNCTION(0x231d90, "SeitonAttachBoard__FP11ATTACH_LIST", void, SeitonAttachBoard, (int a0))
    {
        World &w = world();
        if (!a0)
            return;
        for (int i = 0; turn(i < 5); i++)
        {
            if (SeitonAttachBoardSub(a0))
                break;
            w.seitonAttach++;
            if (w.seitonAttach >= 5)
                w.seitonAttach = 0;
        }
    }
    DC_FUNCTION(0x23fc70, "SeitonItem__10CStockItemFv", void, CStockItem_SeitonItem, (int self))
    {
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 9)
                return;
            loopTurned();
            if (CStockItem_SeitonChargeItemBoardSub(self))
                return;
            w.seitonChargeItem++;
            if (w.seitonChargeItem >= 9)
                w.seitonChargeItem = 1;
            i++;
        }
    }
    DC_FUNCTION(0x23ff10, "SeitonAttach__10CStockItemFv", void, CStockItem_SeitonAttach, (int self))
    {
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 5)
                return;
            loopTurned();
            if (SeitonAttachBoardSub2(self + 7680))
                return;
            w.seitonChargeAttach++;
            if (w.seitonChargeAttach >= 5)
                w.seitonChargeAttach = 0;
            i++;
        }
    }
    DC_FUNCTION(0x21c270, "SeitonAtoraTipBoard__Fv", void, SeitonAtoraTipBoard, ())
    {
        World &w = world();
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            if (SeitonAtoraTipBoardSub())
                return;
            w.seitonAtoraTip++;
            if (w.seitonAtoraTip >= 3)
                w.seitonAtoraTip = 1;
            i++;
        }
    }

    // CompItem1(int, int): it calls GetItemData.
    DC_FUNCTION(0x1ebb50, "CompItem1__Fii", int, CompItem1, (int a0, int a1))
    {
        Pointer<UseItemData> itemData(GetItemData(a0));
        Pointer<UseItemData> itemData2(GetItemData(a1));
        int rank = 0;
        int rank2 = 0;
        if (itemData)
            rank = Pointer<SortRank>((int16_t(itemData->type) << 2) + 0x2927d0)->rank;
        if (itemData2)
            rank2 = Pointer<SortRank>((int16_t(itemData2->type) << 2) + 0x2927d0)->rank;
        if (a0 < 132)
            rank = 9;
        if (a1 < 132)
            rank2 = 9;
        if (rank2 < rank)
            return 1;
        if (rank < rank2)
            return -1;
        if (a1 < a0)
            return 1;
        if (a0 >= a1)
            return 0;
        return -1;
    }

    // CompAttach1(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_FUNCTION(0x1ebe40, "CompAttach1__FP11ATTACH_LISTP11ATTACH_LIST", int, CompAttach1, (Pointer<AttachList> a0, Pointer<AttachList> a1))
    {
        Pointer<SortRank> sortRank((GetAttachKind(int16_t(a0->itemId)) << 2) + 0x292800);
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2((GetAttachKind(int16_t(a1->itemId)) << 2) + 0x292800);
        int rank2 = sortRank2->rank;
        int itemId = int16_t(a0->itemId);
        if (itemId < 81)
            rank = 5;
        int itemId2 = int16_t(a1->itemId);
        if (itemId2 < 81)
            rank2 = 5;
        if (rank2 < rank)
            return 1;
        if (rank < rank2)
            return -1;
        if (itemId2 < itemId)
            return 1;
        if (itemId >= itemId2)
            return 0;
        return -1;
    }

    // GetTipKind(int): a leaf (no calls).
    DC_FUNCTION(0x21c020, "GetTipKind__Fi", int, GetTipKind, (int a0))
    {
        if (a0 < 0 || a0 >= 100)
            return 0;
        if (a0 >= 0 && a0 < 40)
            return 1;
        if (a0 >= 40)
            return 2;
        return 0;
    }

    // CompTip(int, int): it calls GetTipKind.
    DC_FUNCTION(0x21c090, "CompTip__Fii", int, CompTip, (int a0, int a1))
    {
        Pointer<SortRank> sortRank((GetTipKind(a0) << 2) + 0x293eb0);
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2((GetTipKind(a1) << 2) + 0x293eb0);
        int rank2 = sortRank2->rank;
        if (a0 < 0)
            rank = 3;
        if (a1 < 0)
            rank2 = 3;
        if (rank2 < rank)
            return 1;
        if (rank < rank2)
            return -1;
        if (a1 < a0)
            return 1;
        if (a0 >= a1)
            return 0;
        return -1;
    }

    // SwapItem(ITEM_PACK *, int, int): a leaf (no calls).
    DC_FUNCTION(0x2317c0, "SwapItem__FP9ITEM_PACKii", void, SwapItem, (int a0, int a1, int a2))
    {
        Pointer<ItemPack> itemPack((a1 << 1) + a0);
        int items = int16_t(itemPack->items[0]);
        int counts = int16_t(itemPack->counts[0]);
        Pointer<ItemPack> itemPack2((a2 << 1) + a0);
        itemPack->items[0] = itemPack2->items[0];
        itemPack->counts[0] = itemPack2->counts[0];
        itemPack2->items[0] = items;
        itemPack2->counts[0] = counts;
    }

    // CompItem(int, int): it calls GetItemData.
    DC_FUNCTION(0x231800, "CompItem__Fii", int, CompItem, (int a0, int a1))
    {
        Pointer<UseItemData> itemData(GetItemData(a0));
        Pointer<UseItemData> itemData2(GetItemData(a1));
        int rank = 0;
        int rank2 = 0;
        if (itemData)
            rank = Pointer<SortRank>((int16_t(itemData->type) << 2) + 0x2955f0)->rank;
        if (itemData2)
            rank2 = Pointer<SortRank>((int16_t(itemData2->type) << 2) + 0x2955f0)->rank;
        if (a0 < 132)
            rank = 9;
        if (a1 < 132)
            rank2 = 9;
        if (rank2 < rank)
            return 1;
        if (rank < rank2)
            return -1;
        if (a1 < a0)
            return 1;
        if (a0 >= a1)
            return 0;
        return -1;
    }

    // GetAttachKind(int): a leaf (no calls).
    DC_FUNCTION(0x231ad0, "GetAttachKind__Fi", int, GetAttachKind, (int a0))
    {
        if (a0 >= 81 && a0 < 91)
            return 1;
        if (a0 >= 91 && a0 < 96)
            return 2;
        if (a0 >= 96 && a0 < 110)
            return 3;
        if (a0 >= 111 && a0 < 122)
            return 4;
        return 5;
    }

    // CompAttach(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_FUNCTION(0x231b70, "CompAttach__FP11ATTACH_LISTP11ATTACH_LIST", int, CompAttach, (Pointer<AttachList> a0, Pointer<AttachList> a1))
    {
        Pointer<SortRank> sortRank((GetAttachKind(int16_t(a0->itemId)) << 2) + 0x295620);
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2((GetAttachKind(int16_t(a1->itemId)) << 2) + 0x295620);
        int rank2 = sortRank2->rank;
        int itemId = int16_t(a0->itemId);
        if (itemId < 81)
            rank = 5;
        int itemId2 = int16_t(a1->itemId);
        if (itemId2 < 81)
            rank2 = 5;
        if (rank2 < rank)
            return 1;
        if (rank < rank2)
            return -1;
        if (itemId2 < itemId)
            return 1;
        if (itemId >= itemId2)
            return 0;
        return -1;
    }

    // WhatIsKindofItem(int): it calls GetCommonItemInfo.
    DC_FUNCTION(0x231e20, "WhatIsKindofItem__Fi", int, WhatIsKindofItem, (int a0))
    {
        Frame<0x20> frame;
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return -1;
        int n = frame + 0x10;
        Float kind2 = asFloat(itemKindTable().kind2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x295638);
        Member(WhatIsKindofItemFrame, kinds[2], uint32_t(n + 8)) = kind2.bits;
        return Pointer<WhatIsKindofItemFrame>(frame + 0)->kinds[int8_t(commonItemInfo->kind)];
    }

    // WhoIsWeaponEquip(int): it calls GetCommonItemInfo, GetWeaponDataInfo.
    DC_FUNCTION(0x231e90, "WhoIsWeaponEquip__Fi", int, WhoIsWeaponEquip, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return -1;
        if (int8_t(commonItemInfo->kind) != 2)
            return -1;
        Pointer<WeaponData> weaponDataInfo(GetWeaponDataInfo(int16_t(commonItemInfo->index)));
        if (weaponDataInfo)
            return int8_t(weaponDataInfo->owner);
        return -1;
    }

    // CompChargeItem(int, int): it calls GetItemData.
    DC_FUNCTION(0x23fa20, "CompChargeItem__Fii", int, CompChargeItem, (int a0, int a1))
    {
        Pointer<UseItemData> itemData(GetItemData(a0));
        Pointer<UseItemData> itemData2(GetItemData(a1));
        int ranks = 0;
        int ranks2 = 0;
        if (itemData)
            ranks = Element(ItemTypeSortOrder, ranks, uint32_t((int16_t(itemData->type) << 2) + 0x295ff0));
        if (itemData2)
            ranks2 = Element(ItemTypeSortOrder, ranks, uint32_t((int16_t(itemData2->type) << 2) + 0x295ff0));
        if (a0 < 132)
            ranks = 9;
        if (a1 < 132)
            ranks2 = 9;
        if (ranks2 < ranks)
            return 1;
        if (ranks < ranks2)
            return -1;
        if (a1 < a0)
            return 1;
        if (a0 >= a1)
            return 0;
        return -1;
    }

    // CompChargeAttach(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_FUNCTION(0x23fcf0, "CompChargeAttach__FP11ATTACH_LISTP11ATTACH_LIST", int, CompChargeAttach, (Pointer<AttachList> a0, Pointer<AttachList> a1))
    {
        int n = (GetAttachKind(int16_t(a0->itemId)) << 2) + 0x296020;
        int n2 = *Pointer<uint32_t>(n);
        int n3 = (GetAttachKind(int16_t(a1->itemId)) << 2) + 0x296020;
        int n4 = *Pointer<uint32_t>(n3);
        int itemId = int16_t(a0->itemId);
        if (itemId < 81)
            n2 = 5;
        int itemId2 = int16_t(a1->itemId);
        if (itemId2 < 81)
            n4 = 5;
        if (n4 < n2)
            return 1;
        if (n2 < n4)
            return -1;
        if (itemId2 < itemId)
            return 1;
        if (itemId >= itemId2)
            return 0;
        return -1;
    }
}
