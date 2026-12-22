// The menus' "sort" (seiton) commands: the items, attachments, Atla tips, the shop's lists and the stock's, each sorted
// by one of several orders that the command steps through. Each list's current order (a word, .sdata = 1) left guest
// RAM for the native world (world.h: seiton...); its board (the command) and its sub (one sort) are its only readers
// and writers. A sub fills its order table (the orders from the current one, the table's first word their count),
// then bubble-sorts the list by comparing pairs, swapping the ones out of order (and the shop's price table with
// them); it answers whether anything moved. The board tries the orders in turn until one moves something.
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

    DC_ROUTINE(0x1ebc70, "SeitonShopItemBoardSub__FP9ITEM_PACK", calls, v0) { sub(call, kShopItemSub); }
    DC_RESUMES(0x1ebc70, 0x1ebc9c, 0x1ebcf0, 0x1ebcfc, 0x1ebd1c, 0x1ebd38, 0x1ebd54);
    DC_ROUTINE(0x231920, "SeitonItemBoardSub__FP9ITEM_PACK", calls, v0) { sub(call, kItemSub); }
    DC_RESUMES(0x231920, 0x23194c, 0x2319a0, 0x2319ac, 0x2319cc, 0x2319e8);
    DC_ROUTINE(0x1ebf40, "SeitonShopAttachBoardSub__FP11ATTACH_LIST", calls, v0) { sub(call, kShopAttachSub); }
    DC_RESUMES(0x1ebf40, 0x1ebf74, 0x1ebfc8, 0x1ebfd4, 0x1ebff4, 0x1ec00c, 0x1ec028);
    DC_ROUTINE(0x231c70, "SeitonAttachBoardSub__FP11ATTACH_LIST", calls, v0) { sub(call, kAttachSub); }
    DC_RESUMES(0x231c70, 0x231ca4, 0x231cf8, 0x231d04, 0x231d24, 0x231d3c);
    DC_ROUTINE(0x23fb40, "SeitonChargeItemBoardSub__10CStockItemFv", calls, v0) { sub(call, kChargeItemSub); }
    DC_RESUMES(0x23fb40, 0x23fb74, 0x23fbc8, 0x23fbd4, 0x23fbf4, 0x23fc0c, 0x23fc1c);
    DC_ROUTINE(0x23fdf0, "SeitonAttachBoardSub__FP11ATTACH_LIST", calls, v0) { sub(call, kChargeAttachSub); }
    DC_RESUMES(0x23fdf0, 0x23fe24, 0x23fe78, 0x23fe84, 0x23fea4, 0x23febc);
    DC_ROUTINE(0x21c160, "SeitonAtoraTipBoardSub__Fv", calls, v0) { sub(call, kTipSub); }
    DC_RESUMES(0x21c160, 0x21c184, 0x21c1e0, 0x21c1ec, 0x21c20c, 0x21c224);

    DC_ROUTINE(0x1ebdb0, "SeitonShopItemBoard__FP9ITEM_PACK", calls, none)
    {
        board(call, {Check::item, false, &World::seitonShopItem, 0x1ebc70, 0x1ebde4, 0x1ebdd8, 9, 1, 3, 0});
    }
    DC_RESUMES(0x1ebdb0, 0x1ebdd8, 0x1ebde4);
    DC_ROUTINE(0x231a40, "SeitonItemBoard__FP9ITEM_PACK", calls, none)
    {
        board(call, {Check::item, false, &World::seitonItem, 0x231920, 0x231a74, 0x231a68, 9, 1, 3, 0});
    }
    DC_RESUMES(0x231a40, 0x231a68, 0x231a74);
    DC_ROUTINE(0x1ec080, "SeitonShopAttachBoard__FP11ATTACH_LIST", calls, v0)
    {
        board(call, {Check::attach, false, &World::seitonShopAttach, 0x1ebf40, 0x1ec0c0, 0x1ec0b4, 5, 0, 2, 0});
    }
    DC_RESUMES(0x1ec080, 0x1ec0b4, 0x1ec0c0);
    DC_ROUTINE(0x231d90, "SeitonAttachBoard__FP11ATTACH_LIST", calls, v0)
    {
        board(call, {Check::attach, false, &World::seitonAttach, 0x231c70, 0x231dd0, 0x231dc4, 5, 0, 2, 0});
    }
    DC_RESUMES(0x231d90, 0x231dc4, 0x231dd0);
    DC_ROUTINE(0x23fc70, "SeitonItem__10CStockItemFv", calls, none)
    {
        board(call, {Check::none, false, &World::seitonChargeItem, 0x23fb40, 0x23fc9c, 0x23fc90, 9, 1, 3, 0});
    }
    DC_RESUMES(0x23fc70, 0x23fc90, 0x23fc9c);
    DC_ROUTINE(0x23ff10, "SeitonAttach__10CStockItemFv", calls, none)
    {
        board(call, {Check::none, false, &World::seitonChargeAttach, 0x23fdf0, 0x23ff3c, 0x23ff30, 5, 0, 3, 0x1e00});
    }
    DC_RESUMES(0x23ff10, 0x23ff30, 0x23ff3c);
    DC_ROUTINE(0x21c270, "SeitonAtoraTipBoard__Fv", calls, none)
    {
        board(call, {Check::none, true, &World::seitonAtoraTip, 0x21c160, 0x21c290, 0x21c288, 3, 1, 3, 0});
    }
    DC_RESUMES(0x21c270, 0x21c288, 0x21c290);

    // CompItem1(int, int): it calls GetItemData.
    DC_ROUTINE(0x1ebb50, "CompItem1__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ebb74: goto L1ebb74;
        case 0x1ebb84: goto L1ebb84;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1d0e80, 0x1ebb74)) // GetItemData
            return;
    L1ebb74:
        r[18] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x1d0e80, 0x1ebb84)) // GetItemData
            return;
    L1ebb84:
        r[4] = {};
        r[5] = {};
        if (r[18].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, type, call.ram, r[18].uw[0])));
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x290000;
            r[3].ud[0] = sx(0x2927d0u + r[4].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[3].uw[0]));
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, type, call.ram, r[2].uw[0])));
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x2927d0u + r[3].uw[0]);
            r[5].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        }
        r[1].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 9;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5].ud[0] = 9;
        }
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1ebc50;
            }
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L1ebc50;
            }
            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(0xffffffff);
            if (r[1].ud[0] == 0) r[2].ud[0] = 0;
            goto L1ebc50;
        }
    L1ebc50:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1ebb50, 0x1ebb74, 0x1ebb84);

    // CompAttach1(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_ROUTINE(0x1ebe40, "CompAttach1__FP11ATTACH_LISTP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ebe68: goto L1ebe68;
        case 0x1ebe88: goto L1ebe88;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x231ad0, 0x1ebe68)) // GetAttachKind
            return;
    L1ebe68:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292800u + r[3].uw[0]);
        r[18].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
        if (call.callGuest(8, 0x231ad0, 0x1ebe88)) // GetAttachKind
            return;
    L1ebe88:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292800u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0])));
        r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[18].ud[0] = 5;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 5;
        }
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L1ebf20;
            }
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L1ebf20;
            }
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(0xffffffff);
            if (r[1].ud[0] == 0) r[2].ud[0] = 0;
            goto L1ebf20;
        }
    L1ebf20:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1ebe40, 0x1ebe68, 0x1ebe88);

    // GetTipKind(int): a leaf (no calls).
    DC_ROUTINE(0x21c020, "GetTipKind__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[4].ud[0]) < 100 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L21c040;
        }
        r[2] = {};
        goto L21c07c;
    L21c040:
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L21c07c;
            }
        }
        r[3].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 2;
            goto L21c07c;
        }
    L21c07c:
        return;
    }

    // CompTip(int, int): it calls GetTipKind.
    DC_ROUTINE(0x21c090, "CompTip__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x21c0a4: goto L21c0a4;
        case 0x21c0c4: goto L21c0c4;
        default: break;
        }
        call.open(0x10, saves);
        r[7] = r[4];
        if (call.callGuest(8, 0x21c020, 0x21c0a4)) // GetTipKind
            return;
    L21c0a4:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x293eb0u + r[3].uw[0]);
        r[6].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        r[4] = r[5];
        if (call.callGuest(8, 0x21c020, 0x21c0c4)) // GetTipKind
            return;
    L21c0c4:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x293eb0u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        if (sd(r[7].ud[0]) < 0)
        {
            r[6].ud[0] = 3;
        }
        if (sd(r[5].ud[0]) < 0)
        {
            r[2].ud[0] = 3;
        }
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L21c14c;
            }
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L21c14c;
            }
            r[1].ud[0] = sd(r[7].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(0xffffffff);
            if (r[1].ud[0] == 0) r[2].ud[0] = 0;
            goto L21c14c;
        }
    L21c14c:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x21c090, 0x21c0a4, 0x21c0c4);

    // SwapItem(ITEM_PACK *, int, int): a leaf (no calls).
    DC_ROUTINE(0x2317c0, "SwapItem__FP9ITEM_PACKii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[8].ud[0] = sx((r[5].uw[0] << 1) + r[4].uw[0]);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[8].uw[0] + 0xe)));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, counts, call.ram, r[8].uw[0] + 0xdc)));
        r[4].ud[0] = sx((r[6].uw[0] << 1) + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, r[4].uw[0] + 0xe)));
        DC_ELEMENT(ItemPack, items, call.ram, r[8].uw[0] + 0xe) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, counts, call.ram, r[4].uw[0] + 0xdc)));
        DC_ELEMENT(ItemPack, counts, call.ram, r[8].uw[0] + 0xdc) = static_cast<uint16_t>(r[3].uw[0]);
        DC_ELEMENT(ItemPack, items, call.ram, r[4].uw[0] + 0xe) = static_cast<uint16_t>(r[7].uw[0]);
        DC_ELEMENT(ItemPack, counts, call.ram, r[4].uw[0] + 0xdc) = static_cast<uint16_t>(r[5].uw[0]);
        return;
    }

    // CompItem(int, int): it calls GetItemData.
    DC_ROUTINE(0x231800, "CompItem__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x231824: goto L231824;
        case 0x231834: goto L231834;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1d0e80, 0x231824)) // GetItemData
            return;
    L231824:
        r[18] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x1d0e80, 0x231834)) // GetItemData
            return;
    L231834:
        r[4] = {};
        r[5] = {};
        if (r[18].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, type, call.ram, r[18].uw[0])));
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x290000;
            r[3].ud[0] = sx(0x2955f0u + r[4].uw[0]);
            r[4].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[3].uw[0]));
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, type, call.ram, r[2].uw[0])));
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x2955f0u + r[3].uw[0]);
            r[5].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        }
        r[1].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 9;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5].ud[0] = 9;
        }
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L231900;
            }
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L231900;
            }
            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(0xffffffff);
            if (r[1].ud[0] == 0) r[2].ud[0] = 0;
            goto L231900;
        }
    L231900:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x231800, 0x231824, 0x231834);

    // GetAttachKind(int): a leaf (no calls).
    DC_ROUTINE(0x231ad0, "GetAttachKind__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 91 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L231b64;
            }
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 91 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 96 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                goto L231b64;
            }
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 96 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 110 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 3;
                goto L231b64;
            }
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 111 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 122 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 4;
                goto L231b64;
            }
        }
        r[2].ud[0] = 5;
    L231b64:
        return;
    }

    // CompAttach(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_ROUTINE(0x231b70, "CompAttach__FP11ATTACH_LISTP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x231b98: goto L231b98;
        case 0x231bb8: goto L231bb8;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x231ad0, 0x231b98)) // GetAttachKind
            return;
    L231b98:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295620u + r[3].uw[0]);
        r[18].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
        if (call.callGuest(8, 0x231ad0, 0x231bb8)) // GetAttachKind
            return;
    L231bb8:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x295620u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_MEMBER(SortRank, rank, call.ram, r[2].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0])));
        r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[18].ud[0] = 5;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 5;
        }
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L231c50;
            }
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L231c50;
            }
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(0xffffffff);
            if (r[1].ud[0] == 0) r[2].ud[0] = 0;
            goto L231c50;
        }
    L231c50:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x231b70, 0x231b98, 0x231bb8);

    // WhatIsKindofItem(int): it calls GetCommonItemInfo.
    DC_ROUTINE(0x231e20, "WhatIsKindofItem__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x231e30: goto L231e30;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x1d0dd0, 0x231e30)) // GetCommonItemInfo
            return;
    L231e30:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[3].ud[0] = 0x290000;
            r[5].ud[0] = 0x295638;
            r[4].ud[0] = sx(call.sp() + 0x10);
            r[3].ud[0] = dword(call, r[5].uw[0]);
            f[0] = itemKindTable(call.ram).kind2;
            dword(call, r[4].uw[0]) = r[3].ud[0];
            DC_MEMBER(WhatIsKindofItemFrame, kinds[2], call.ram, r[4].uw[0] + 0x8) = f[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemInfo, kind, call.ram, r[2].uw[0])));
            r[2].ud[0] = sx(DC_ELEMENT(WhatIsKindofItemFrame, kinds, call.ram, ((r[2].uw[0] << 2) + call.sp()) + 0x10));
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x231e20, 0x231e30);

    // WhoIsWeaponEquip(int): it calls GetCommonItemInfo, GetWeaponDataInfo.
    DC_ROUTINE(0x231e90, "WhoIsWeaponEquip__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x231ea0: goto L231ea0;
        case 0x231edc: goto L231edc;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1d0dd0, 0x231ea0)) // GetCommonItemInfo
            return;
    L231ea0:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemInfo, kind, call.ram, r[2].uw[0])));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L231ef4;
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(ItemInfo, index, call.ram, r[2].uw[0])));
            if (call.callGuest(8, 0x1d0d90, 0x231edc)) // GetWeaponDataInfo
                return;
        L231edc:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponData, owner, call.ram, r[2].uw[0])));
                goto L231ef4;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
    L231ef4:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x231e90, 0x231ea0, 0x231edc);

    // CompChargeItem(int, int): it calls GetItemData.
    DC_ROUTINE(0x23fa20, "CompChargeItem__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23fa44: goto L23fa44;
        case 0x23fa54: goto L23fa54;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1d0e80, 0x23fa44)) // GetItemData
            return;
    L23fa44:
        r[18] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x1d0e80, 0x23fa54)) // GetItemData
            return;
    L23fa54:
        r[4] = {};
        r[5] = {};
        if (r[18].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, type, call.ram, r[18].uw[0])));
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x290000;
            r[3].ud[0] = sx(0x295ff0u + r[4].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(ItemTypeSortOrder, ranks, call.ram, r[3].uw[0]));
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, type, call.ram, r[2].uw[0])));
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x295ff0u + r[3].uw[0]);
            r[5].ud[0] = sx(DC_ELEMENT(ItemTypeSortOrder, ranks, call.ram, r[2].uw[0]));
        }
        r[1].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 9;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[5].ud[0] = 9;
        }
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L23fb20;
            }
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L23fb20;
            }
            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(0xffffffff);
            if (r[1].ud[0] == 0) r[2].ud[0] = 0;
            goto L23fb20;
        }
    L23fb20:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x23fa20, 0x23fa44, 0x23fa54);

    // CompChargeAttach(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_ROUTINE(0x23fcf0, "CompChargeAttach__FP11ATTACH_LISTP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23fd18: goto L23fd18;
        case 0x23fd38: goto L23fd38;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x231ad0, 0x23fd18)) // GetAttachKind
            return;
    L23fd18:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x296020u + r[3].uw[0]);
        r[18].ud[0] = sx(word(call, r[2].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
        if (call.callGuest(8, 0x231ad0, 0x23fd38)) // GetAttachKind
            return;
    L23fd38:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x296020u + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0])));
        r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[18].ud[0] = 5;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 5;
        }
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L23fdd0;
            }
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L23fdd0;
            }
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            r[2].ud[0] = sx(0xffffffff);
            if (r[1].ud[0] == 0) r[2].ud[0] = 0;
            goto L23fdd0;
        }
    L23fdd0:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x23fcf0, 0x23fd18, 0x23fd38);
}
