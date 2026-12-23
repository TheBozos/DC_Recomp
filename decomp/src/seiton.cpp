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

    DC_FUNCTION(0x1ebc70, "SeitonShopItemBoardSub__FP9ITEM_PACK", int, SeitonShopItemBoardSub, (Pointer<ItemPack> itemPack))
    {
        World &w = world();
        int seitonShopItem = w.seitonShopItem;
        for (int rank = 0; turn(rank < 9); rank++)
        {
            sort_table[seitonShopItem].rank = rank;
            seitonShopItem++;
            if (seitonShopItem >= 9)
                seitonShopItem = 0;
        }
        sort_table->rank = 9;
        int flag = 0;
        for (int count2 = 0; turn(count2 < itemPack->size - 1); count2++)
        {
            for (int count3 = count2 + 1; turn(count3 < itemPack->size); count3++)
            {
                if (CompItem1(itemPack->items[count2], itemPack->items[count3]) > 0)
                {
                    SwapItem(itemPack, count2, count3);
                    int shopItemFlags = w.shopItemFlags;
                    MenuDataSwap3(shopItemFlags + (count2 << 2), shopItemFlags + (count3 << 2));
                    flag = 1;
                }
            }
        }
        return flag;
    }
    DC_FUNCTION(0x231920, "SeitonItemBoardSub__FP9ITEM_PACK", int, SeitonItemBoardSub, (Pointer<ItemPack> itemPack))
    {
        int seitonItem = world().seitonItem;
        for (int rank = 0; turn(rank < 9); rank++)
        {
            sort_table_2[seitonItem].rank = rank;
            seitonItem++;
            if (seitonItem >= 9)
                seitonItem = 0;
        }
        sort_table_2->rank = 9;
        int flag = 0;
        for (int count2 = 0; turn(count2 < itemPack->size - 1); count2++)
        {
            for (int count3 = count2 + 1; turn(count3 < itemPack->size); count3++)
            {
                if (CompItem(itemPack->items[count2], itemPack->items[count3]) > 0)
                {
                    SwapItem(itemPack, count2, count3);
                    flag = 1;
                }
            }
        }
        return flag;
    }
    DC_FUNCTION(0x1ebf40, "SeitonShopAttachBoardSub__FP11ATTACH_LIST", int, SeitonShopAttachBoardSub, (Pointer<AttachList> attachList))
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
        int flag = 0;
        for (int i = 0; turn(i < 39); i++)
        {
            for (int i2 = i + 1; turn(i2 < 40); i2++)
            {
                Pointer<AttachList> attachList2 = attachList + i;
                Pointer<AttachList> attachList3 = attachList + i2;
                if (CompAttach1(attachList2, attachList3) > 0)
                {
                    MenuDataSwap5(attachList2, attachList3);
                    int shopAttachFlags = w.shopAttachFlags.address;
                    MenuDataSwap3(shopAttachFlags + (i << 2), shopAttachFlags + (i2 << 2));
                    flag = 1;
                }
            }
        }
        return flag;
    }
    DC_FUNCTION(0x231c70, "SeitonAttachBoardSub__FP11ATTACH_LIST", int, SeitonAttachBoardSub, (Pointer<AttachList> attachList))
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
        int flag = 0;
        for (int i = 0; turn(i < 39); i++)
        {
            for (int i2 = i + 1; turn(i2 < 40); i2++)
            {
                Pointer<AttachList> attachList2 = attachList + i;
                Pointer<AttachList> attachList3 = attachList + i2;
                if (CompAttach(attachList2, attachList3) > 0)
                {
                    MenuDataSwap5(attachList2, attachList3);
                    flag = 1;
                }
            }
        }
        return flag;
    }
    DC_FUNCTION(0x23fb40, "SeitonChargeItemBoardSub__10CStockItemFv", int, CStockItem_SeitonChargeItemBoardSub, (Pointer<CStockItem> self))
    {
        int rank = world().seitonChargeItem;
        for (int ranks = 0; turn(ranks < 9); ranks++)
        {
            sort_table_3->ranks[rank] = ranks;
            rank++;
            if (rank >= 9)
                rank = 0;
        }
        sort_table_3->ranks[0] = 9;
        int flag = 0;
        for (int item = 0; turn(item < 59); item++)
        {
            for (int item2 = item + 1; turn(item2 < 60); item2++)
            {
                if (CompChargeItem(self->items[item], self->items[item2]) > 0)
                {
                    MenuDataSwap2(AddressOf(self, items[item]), AddressOf(self, items[item2]));
                    MenuDataSwap2(AddressOf(self, counts[item]), AddressOf(self, counts[item2]));
                    flag = 1;
                }
            }
        }
        return flag;
    }
    DC_FUNCTION(0x23fdf0, "SeitonAttachBoardSub__FP11ATTACH_LIST", int, SeitonAttachBoardSub2, (Pointer<AttachList> attachList))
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
        int flag = 0;
        for (int i = 0; turn(i < 29); i++)
        {
            for (int i2 = i + 1; turn(i2 < 30); i2++)
            {
                Pointer<AttachList> attachList2 = attachList + i;
                Pointer<AttachList> attachList3 = attachList + i2;
                if (CompChargeAttach(attachList2, attachList3) > 0)
                {
                    MenuDataSwap5(attachList2, attachList3);
                    flag = 1;
                }
            }
        }
        return flag;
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
        int flag = 0;
        Pointer<uint16_t> tipList = menuAtoraSel().board.atoraParts;
        for (int i = 0; turn(i < 119); i++)
        {
            for (int i2 = i + 1; turn(i2 < 120); i2++)
            {
                if (CompTip(int16_t(tipList[i]), int16_t(tipList[i2])) > 0)
                {
                    MenuDataSwap2(tipList + i, tipList + i2);
                    flag = 1;
                }
            }
        }
        return flag;
    }

    DC_FUNCTION(0x1ebdb0, "SeitonShopItemBoard__FP9ITEM_PACK", void, SeitonShopItemBoard, (Pointer<ItemPack> itemPack))
    {
        World &w = world();
        if (!itemPack)
            return;
        for (int i = 0; turn(i < 9); i++)
        {
            if (SeitonShopItemBoardSub(itemPack))
                return;
            w.seitonShopItem++;
            if (w.seitonShopItem >= 9)
                w.seitonShopItem = 1;
        }
    }
    DC_FUNCTION(0x231a40, "SeitonItemBoard__FP9ITEM_PACK", void, SeitonItemBoard, (Pointer<ItemPack> itemPack))
    {
        World &w = world();
        if (!itemPack)
            return;
        for (int i = 0; turn(i < 9); i++)
        {
            if (SeitonItemBoardSub(itemPack))
                return;
            w.seitonItem++;
            if (w.seitonItem >= 9)
                w.seitonItem = 1;
        }
    }
    DC_FUNCTION(0x1ec080, "SeitonShopAttachBoard__FP11ATTACH_LIST", void, SeitonShopAttachBoard, (Pointer<AttachList> attachList))
    {
        World &w = world();
        if (!attachList)
            return;
        for (int i = 0; turn(i < 5); i++)
        {
            if (SeitonShopAttachBoardSub(attachList))
                break;
            w.seitonShopAttach++;
            if (w.seitonShopAttach >= 5)
                w.seitonShopAttach = 0;
        }
    }
    DC_FUNCTION(0x231d90, "SeitonAttachBoard__FP11ATTACH_LIST", void, SeitonAttachBoard, (Pointer<AttachList> attachList))
    {
        World &w = world();
        if (!attachList)
            return;
        for (int i = 0; turn(i < 5); i++)
        {
            if (SeitonAttachBoardSub(attachList))
                break;
            w.seitonAttach++;
            if (w.seitonAttach >= 5)
                w.seitonAttach = 0;
        }
    }
    DC_FUNCTION(0x23fc70, "SeitonItem__10CStockItemFv", void, CStockItem_SeitonItem, (Pointer<CStockItem> self))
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
    DC_FUNCTION(0x23ff10, "SeitonAttach__10CStockItemFv", void, CStockItem_SeitonAttach, (Pointer<CStockItem> self))
    {
        World &w = world();
        for (int i = 0; turn(i < 5); i++)
        {
            if (SeitonAttachBoardSub2(AddressOf(self, attachments[0])))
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
    DC_FUNCTION(0x1ebb50, "CompItem1__Fii", int, CompItem1, (int item, int item2))
    {
        Pointer<UseItemData> itemData = GetItemData(item);
        Pointer<UseItemData> itemData2 = GetItemData(item2);
        int rank = 0;
        int rank2 = 0;
        if (itemData)
            rank = sort_table[itemData->type].rank;
        if (itemData2)
            rank2 = sort_table[itemData2->type].rank;
        if (item < 132)
            rank = 9;
        if (item2 < 132)
            rank2 = 9;
        if (rank2 < rank)
            return 1;
        if (rank < rank2)
            return -1;
        if (item2 < item)
            return 1;
        if (item >= item2)
            return 0;
        return -1;
    }

    // CompAttach1(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_FUNCTION(0x1ebe40, "CompAttach1__FP11ATTACH_LISTP11ATTACH_LIST", int, CompAttach1, (Pointer<AttachList> attachList, Pointer<AttachList> attachList2))
    {
        Pointer<SortRank> sortRank = (asort_table + GetAttachKind(attachList->itemId)).as<SortRank>();
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2 = (asort_table + GetAttachKind(attachList2->itemId)).as<SortRank>();
        int rank2 = sortRank2->rank;
        int itemId = attachList->itemId;
        if (itemId < 81)
            rank = 5;
        int itemId2 = attachList2->itemId;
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
    DC_FUNCTION(0x2317c0, "SwapItem__FP9ITEM_PACKii", void, SwapItem, (Pointer<ItemPack> itemPack, int count2, int count3))
    {
        int items = itemPack->items[count2];
        int counts = itemPack->counts[count2];
        itemPack->items[count2] = uint16_t(itemPack->items[count3]);
        itemPack->counts[count2] = uint16_t(itemPack->counts[count3]);
        itemPack->items[count3] = items;
        itemPack->counts[count3] = counts;
    }

    // CompItem(int, int): it calls GetItemData.
    DC_FUNCTION(0x231800, "CompItem__Fii", int, CompItem, (int item, int item2))
    {
        Pointer<UseItemData> itemData = GetItemData(item);
        Pointer<UseItemData> itemData2 = GetItemData(item2);
        int rank = 0;
        int rank2 = 0;
        if (itemData)
            rank = sort_table_2[itemData->type].rank;
        if (itemData2)
            rank2 = sort_table_2[itemData2->type].rank;
        if (item < 132)
            rank = 9;
        if (item2 < 132)
            rank2 = 9;
        if (rank2 < rank)
            return 1;
        if (rank < rank2)
            return -1;
        if (item2 < item)
            return 1;
        if (item >= item2)
            return 0;
        return -1;
    }

    // GetAttachKind(int): a leaf (no calls).
    DC_FUNCTION(0x231ad0, "GetAttachKind__Fi", int, GetAttachKind, (int itemId))
    {
        if (itemId >= 81 && itemId < 91)
            return 1;
        if (itemId >= 91 && itemId < 96)
            return 2;
        if (itemId >= 96 && itemId < 110)
            return 3;
        if (itemId >= 111 && itemId < 122)
            return 4;
        return 5;
    }

    // CompAttach(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_FUNCTION(0x231b70, "CompAttach__FP11ATTACH_LISTP11ATTACH_LIST", int, CompAttach, (Pointer<AttachList> attachList, Pointer<AttachList> attachList2))
    {
        Pointer<SortRank> sortRank = (asort_table_2 + GetAttachKind(attachList->itemId)).as<SortRank>();
        int rank = sortRank->rank;
        Pointer<SortRank> sortRank2 = (asort_table_2 + GetAttachKind(attachList2->itemId)).as<SortRank>();
        int rank2 = sortRank2->rank;
        int itemId = attachList->itemId;
        if (itemId < 81)
            rank = 5;
        int itemId2 = attachList2->itemId;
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
    DC_FUNCTION(0x231e20, "WhatIsKindofItem__Fi", int, WhatIsKindofItem, (int item))
    {
        Frame<0x20> frame;
        Pointer<WhatIsKindofItemFrame> whatIsKindofItemFrame(frame + 0x0);
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        if (!commonItemInfo)
            return -1;
        Float kind2 = asFloat(itemKindTable().kind2);
        copyBytes(AddressOf(whatIsKindofItemFrame, kinds[0]), 0x295638, 8);
        whatIsKindofItemFrame->kinds[2] = kind2.bits;
        return whatIsKindofItemFrame->kinds[commonItemInfo->kind];
    }

    // WhoIsWeaponEquip(int): it calls GetCommonItemInfo, GetWeaponDataInfo.
    DC_FUNCTION(0x231e90, "WhoIsWeaponEquip__Fi", int, WhoIsWeaponEquip, (int item))
    {
        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
        if (!commonItemInfo)
            return -1;
        if (commonItemInfo->kind != 2)
            return -1;
        Pointer<WeaponData> weaponDataInfo = GetWeaponDataInfo(commonItemInfo->index);
        if (weaponDataInfo)
            return weaponDataInfo->owner;
        return -1;
    }

    // CompChargeItem(int, int): it calls GetItemData.
    DC_FUNCTION(0x23fa20, "CompChargeItem__Fii", int, CompChargeItem, (int item, int item2))
    {
        Pointer<UseItemData> itemData = GetItemData(item);
        Pointer<UseItemData> itemData2 = GetItemData(item2);
        int ranks = 0;
        int ranks2 = 0;
        if (itemData)
            ranks = sort_table_3->ranks[itemData->type];
        if (itemData2)
            ranks2 = sort_table_3->ranks[itemData2->type];
        if (item < 132)
            ranks = 9;
        if (item2 < 132)
            ranks2 = 9;
        if (ranks2 < ranks)
            return 1;
        if (ranks < ranks2)
            return -1;
        if (item2 < item)
            return 1;
        if (item >= item2)
            return 0;
        return -1;
    }

    // CompChargeAttach(ATTACH_LIST *, ATTACH_LIST *): it calls GetAttachKind.
    DC_FUNCTION(0x23fcf0, "CompChargeAttach__FP11ATTACH_LISTP11ATTACH_LIST", int, CompChargeAttach, (Pointer<AttachList> attachList, Pointer<AttachList> attachList2))
    {
        Pointer<int> words = (asort_table_3 + GetAttachKind(attachList->itemId)).as<int>();
        int n = *words;
        Pointer<int> words2 = (asort_table_3 + GetAttachKind(attachList2->itemId)).as<int>();
        int n2 = *words2;
        int itemId = attachList->itemId;
        if (itemId < 81)
            n = 5;
        int itemId2 = attachList2->itemId;
        if (itemId2 < 81)
            n2 = 5;
        if (n2 < n)
            return 1;
        if (n < n2)
            return -1;
        if (itemId2 < itemId)
            return 1;
        if (itemId >= itemId2)
            return 0;
        return -1;
    }
}
