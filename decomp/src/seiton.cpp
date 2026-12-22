// The menus' "sort" (seiton) commands: the items, attachments, Atla tips, the shop's lists and the stock's, each sorted
// by one of several orders that the command steps through. Each list's current order (a word, .sdata = 1) left guest
// RAM for the native world (world.h: seiton...); its board (the command) and its sub (one sort) are its only readers
// and writers. A sub fills its order table (the orders from the current one, the table's first word their count),
// then bubble-sorts the list by comparing pairs, swapping the ones out of order (and the shop's price table with
// them); it answers whether anything moved. The board tries the orders in turn until one moves something.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    DC_FUNCTION(0x1ebc70, "SeitonShopItemBoardSub__FP9ITEM_PACK", int, SeitonShopItemBoardSub, (Pointer<ItemPack> a0))
    {
        World &w = world();
        int seitonShopItem = w.seitonShopItem;
        for (int i = 0; turn(i < 9); i++)
        {
            sort_table[seitonShopItem].rank = i;
            seitonShopItem++;
            if (seitonShopItem >= 9)
                seitonShopItem = 0;
        }
        sort_table->rank = 9;
        int n = 0;
        for (int i = 0; turn(i < *Pointer<int8_t>(a0.address) - 1); i++)
        {
            for (int i2 = i + 1; turn(i2 < *Pointer<int8_t>(a0.address)); i2++)
            {
                if (CompItem1(a0->items[i], a0->items[i2]) > 0)
                {
                    SwapItem(a0, i, i2);
                    int shopItemFlags = w.shopItemFlags;
                    MenuDataSwap3(shopItemFlags + (i << 2), shopItemFlags + (i2 << 2));
                    n = 1;
                }
            }
        }
        return n;
    }
    DC_FUNCTION(0x231920, "SeitonItemBoardSub__FP9ITEM_PACK", int, SeitonItemBoardSub, (Pointer<ItemPack> a0))
    {
        int seitonItem = world().seitonItem;
        for (int i = 0; turn(i < 9); i++)
        {
            sort_table_2[seitonItem].rank = i;
            seitonItem++;
            if (seitonItem >= 9)
                seitonItem = 0;
        }
        sort_table_2->rank = 9;
        int n = 0;
        for (int i = 0; turn(i < *Pointer<int8_t>(a0.address) - 1); i++)
        {
            for (int i2 = i + 1; turn(i2 < *Pointer<int8_t>(a0.address)); i2++)
            {
                if (CompItem(a0->items[i], a0->items[i2]) > 0)
                {
                    SwapItem(a0, i, i2);
                    n = 1;
                }
            }
        }
        return n;
    }
    DC_FUNCTION(0x1ebf40, "SeitonShopAttachBoardSub__FP11ATTACH_LIST", int, SeitonShopAttachBoardSub, (int a0))
    {
        World &w = world();
        int seitonShopAttach = w.seitonShopAttach;
        for (int i = 0; turn(i < 5); i++)
        {
            asort_table[seitonShopAttach] = i;
            seitonShopAttach++;
            if (seitonShopAttach >= 5)
                seitonShopAttach = 0;
        }
        *asort_table = 5;
        int n = 0;
        for (int i = 0; turn(i < 39); i++)
        {
            for (int i2 = i + 1; turn(i2 < 40); i2++)
            {
                int n2 = a0 + (i << 5);
                int n3 = a0 + (i2 << 5);
                if (CompAttach1(n2, n3) > 0)
                {
                    MenuDataSwap5(n2, n3);
                    int shopAttachFlags = w.shopAttachFlags;
                    MenuDataSwap3(shopAttachFlags + (i << 2), shopAttachFlags + (i2 << 2));
                    n = 1;
                }
            }
        }
        return n;
    }
    DC_FUNCTION(0x231c70, "SeitonAttachBoardSub__FP11ATTACH_LIST", int, SeitonAttachBoardSub, (int a0))
    {
        int seitonAttach = world().seitonAttach;
        for (int i = 0; turn(i < 5); i++)
        {
            asort_table_2[seitonAttach] = i;
            seitonAttach++;
            if (seitonAttach >= 5)
                seitonAttach = 0;
        }
        *asort_table_2 = 5;
        int n = 0;
        for (int i = 0; turn(i < 39); i++)
        {
            for (int i2 = i + 1; turn(i2 < 40); i2++)
            {
                int n2 = a0 + (i << 5);
                int n3 = a0 + (i2 << 5);
                if (CompAttach(n2, n3) > 0)
                {
                    MenuDataSwap5(n2, n3);
                    n = 1;
                }
            }
        }
        return n;
    }
    DC_FUNCTION(0x23fb40, "SeitonChargeItemBoardSub__10CStockItemFv", int, CStockItem_SeitonChargeItemBoardSub, (int self))
    {
        int seitonChargeItem = world().seitonChargeItem;
        for (int i = 0; turn(i < 9); i++)
        {
            sort_table_3->ranks[seitonChargeItem] = i;
            seitonChargeItem++;
            if (seitonChargeItem >= 9)
                seitonChargeItem = 0;
        }
        sort_table_3->ranks[0] = 9;
        int n = 0;
        for (int i = 0; turn(i < 59); i++)
        {
            for (int i2 = i + 1; turn(i2 < 60); i2++)
            {
                if (CompChargeItem(int16_t(*Pointer<uint16_t>(self + i * 2)), int16_t(*Pointer<uint16_t>(self + i2 * 2))) > 0)
                {
                    MenuDataSwap2(self + i * 2, self + i2 * 2);
                    MenuDataSwap2(self + i * 2 + 120, self + i2 * 2 + 120);
                    n = 1;
                }
            }
        }
        return n;
    }
    DC_FUNCTION(0x23fdf0, "SeitonAttachBoardSub__FP11ATTACH_LIST", int, SeitonAttachBoardSub2, (int a0))
    {
        int seitonChargeAttach = world().seitonChargeAttach;
        for (int i = 0; turn(i < 5); i++)
        {
            asort_table_3[seitonChargeAttach] = i;
            seitonChargeAttach++;
            if (seitonChargeAttach >= 5)
                seitonChargeAttach = 0;
        }
        *asort_table_3 = 5;
        int n = 0;
        for (int i = 0; turn(i < 29); i++)
        {
            for (int i2 = i + 1; turn(i2 < 30); i2++)
            {
                int n2 = a0 + (i << 5);
                int n3 = a0 + (i2 << 5);
                if (CompChargeAttach(n2, n3) > 0)
                {
                    MenuDataSwap5(n2, n3);
                    n = 1;
                }
            }
        }
        return n;
    }
    DC_FUNCTION(0x21c160, "SeitonAtoraTipBoardSub__Fv", int, SeitonAtoraTipBoardSub, ())
    {
        int seitonAtoraTip = world().seitonAtoraTip;
        for (int i = 0; turn(i < 3); i++)
        {
            tip_table[seitonAtoraTip] = i;
            seitonAtoraTip++;
            if (seitonAtoraTip >= 3)
                seitonAtoraTip = 0;
        }
        *tip_table = 3;
        int n = 0;
        int tipList = menuAtoraSel().tipList;
        for (int i = 0; turn(i < 119); i++)
        {
            for (int i2 = i + 1; turn(i2 < 120); i2++)
            {
                if (CompTip(int16_t(*Pointer<uint16_t>(tipList + i * 2)), int16_t(*Pointer<uint16_t>(tipList + i2 * 2))) > 0)
                {
                    MenuDataSwap2(tipList + i * 2, tipList + i2 * 2);
                    n = 1;
                }
            }
        }
        return n;
    }

    DC_FUNCTION(0x1ebdb0, "SeitonShopItemBoard__FP9ITEM_PACK", void, SeitonShopItemBoard, (int a0))
    {
        World &w = world();
        if (!a0)
            return;
        for (int i = 0; turn(i < 9); i++)
        {
            if (SeitonShopItemBoardSub(a0))
                return;
            w.seitonShopItem++;
            if (w.seitonShopItem >= 9)
                w.seitonShopItem = 1;
        }
    }
    DC_FUNCTION(0x231a40, "SeitonItemBoard__FP9ITEM_PACK", void, SeitonItemBoard, (int a0))
    {
        World &w = world();
        if (!a0)
            return;
        for (int i = 0; turn(i < 9); i++)
        {
            if (SeitonItemBoardSub(a0))
                return;
            w.seitonItem++;
            if (w.seitonItem >= 9)
                w.seitonItem = 1;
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
        for (int i = 0; turn(i < 9); i++)
        {
            if (CStockItem_SeitonChargeItemBoardSub(self))
                return;
            w.seitonChargeItem++;
            if (w.seitonChargeItem >= 9)
                w.seitonChargeItem = 1;
        }
    }
    DC_FUNCTION(0x23ff10, "SeitonAttach__10CStockItemFv", void, CStockItem_SeitonAttach, (int self))
    {
        World &w = world();
        for (int i = 0; turn(i < 5); i++)
        {
            if (SeitonAttachBoardSub2(self + 7680))
                return;
            w.seitonChargeAttach++;
            if (w.seitonChargeAttach >= 5)
                w.seitonChargeAttach = 0;
        }
    }
    DC_FUNCTION(0x21c270, "SeitonAtoraTipBoard__Fv", void, SeitonAtoraTipBoard, ())
    {
        World &w = world();
        for (int i = 0; turn(i < 3); i++)
        {
            if (SeitonAtoraTipBoardSub())
                return;
            w.seitonAtoraTip++;
            if (w.seitonAtoraTip >= 3)
                w.seitonAtoraTip = 1;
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
            rank = sort_table[itemData->type].rank;
        if (itemData2)
            rank2 = sort_table[itemData2->type].rank;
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
        Pointer<SortRank> sortRank = (asort_table + GetAttachKind(a0->itemId)).as<SortRank>();
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2 = (asort_table + GetAttachKind(a1->itemId)).as<SortRank>();
        int rank2 = sortRank2->rank;
        int itemId = a0->itemId;
        if (itemId < 81)
            rank = 5;
        int itemId2 = a1->itemId;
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
        Pointer<SortRank> sortRank = (tip_table + GetTipKind(a0)).as<SortRank>();
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2 = (tip_table + GetTipKind(a1)).as<SortRank>();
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
    DC_FUNCTION(0x2317c0, "SwapItem__FP9ITEM_PACKii", void, SwapItem, (Pointer<ItemPack> a0, int a1, int a2))
    {
        int items = a0->items[a1];
        int counts = a0->counts[a1];
        a0->items[a1] = uint16_t(a0->items[a2]);
        a0->counts[a1] = uint16_t(a0->counts[a2]);
        a0->items[a2] = items;
        a0->counts[a2] = counts;
    }

    // CompItem(int, int): it calls GetItemData.
    DC_FUNCTION(0x231800, "CompItem__Fii", int, CompItem, (int a0, int a1))
    {
        Pointer<UseItemData> itemData(GetItemData(a0));
        Pointer<UseItemData> itemData2(GetItemData(a1));
        int rank = 0;
        int rank2 = 0;
        if (itemData)
            rank = sort_table_2[itemData->type].rank;
        if (itemData2)
            rank2 = sort_table_2[itemData2->type].rank;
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
        Pointer<SortRank> sortRank = (asort_table_2 + GetAttachKind(a0->itemId)).as<SortRank>();
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2 = (asort_table_2 + GetAttachKind(a1->itemId)).as<SortRank>();
        int rank2 = sortRank2->rank;
        int itemId = a0->itemId;
        if (itemId < 81)
            rank = 5;
        int itemId2 = a1->itemId;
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
        Pointer<WhatIsKindofItemFrame> whatIsKindofItemFrame(frame + 0x0);
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return -1;
        Float kind2 = asFloat(itemKindTable().kind2);
        *Pointer<uint64_t>(frame + 0x10) = *Pointer<uint64_t>(0x295638);
        whatIsKindofItemFrame->kinds[2] = kind2.bits;
        return whatIsKindofItemFrame->kinds[commonItemInfo->kind];
    }

    // WhoIsWeaponEquip(int): it calls GetCommonItemInfo, GetWeaponDataInfo.
    DC_FUNCTION(0x231e90, "WhoIsWeaponEquip__Fi", int, WhoIsWeaponEquip, (int a0))
    {
        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
        if (!commonItemInfo)
            return -1;
        if (commonItemInfo->kind != 2)
            return -1;
        Pointer<WeaponData> weaponDataInfo(GetWeaponDataInfo(commonItemInfo->index));
        if (weaponDataInfo)
            return weaponDataInfo->owner;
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
            ranks = sort_table_3->ranks[itemData->type];
        if (itemData2)
            ranks2 = sort_table_3->ranks[itemData2->type];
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
        int n = (asort_table_3 + GetAttachKind(a0->itemId)).address;
        int n2 = *Pointer<uint32_t>(n);
        int n3 = (asort_table_3 + GetAttachKind(a1->itemId)).address;
        int n4 = *Pointer<uint32_t>(n3);
        int itemId = a0->itemId;
        if (itemId < 81)
            n2 = 5;
        int itemId2 = a1->itemId;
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
