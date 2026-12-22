// The item shop's work lists (ItemShopMemoryAlloc): from the shop's allocator (0x1D900B0) the flags of the shop's
// 30 goods (shopFlags) and of the bag's 100 items, 60 weapons (ten per character) and 40 attachments (shopItemFlags,
// - 0x6B68, - 0x6B64), all cleared, then two lists of 30 goods of 0xFC bytes each (a kind, then the item's data):
// the shop's (shopList, cleared) and a holding list. ShopCancelGoodReturn2 undoes a deal: the bag's goods marked
// to sell (1) move into the holding list and leave the bag, the shop's goods marked bought (2) go back into the bag
// where GetBoardSpace finds room (their kind's flag set to 2), and the held goods fill the shop's free slots (marked
// 1). The holding list's pointer left guest RAM for the native world (world.h: itemShopHeld).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void ItemShopMemoryAlloc().
    DC_FUNCTION(0x1edbf0, "ItemShopMemoryAlloc__Fv", void, ItemShopMemoryAlloc, ())
    {
        World &w = world();
        w.shopFlags = CDataAlloc2_1_Alloc(ShopCashBuffer, 120);
        w.shopItemFlags = CDataAlloc2_1_Alloc(ShopCashBuffer, 400);
        w.shopWeaponFlags = CDataAlloc2_1_Alloc(ShopCashBuffer, 240);
        w.shopAttachFlags = CDataAlloc2_1_Alloc(ShopCashBuffer, 160);
        memset(w.shopFlags, 0, 120);
        memset(w.shopItemFlags, 0, 400);
        memset(w.shopWeaponFlags, 0, 240);
        memset(w.shopAttachFlags, 0, 160);
        w.shopList = Pointer<ShopGood>(CDataAlloc2_1_Alloc(ShopCashBuffer, 7560));
        memset(w.shopList, 0, 7560);
        w.itemShopHeld = Pointer<ShopGood>(CDataAlloc2_1_Alloc(ShopCashBuffer, 7560));
    }

    // void ShopCancelGoodReturn2(): s0 the held goods (from -1), s6 the bag's attachments (party + 0x84FC), sp + 0xA0
    // the bag's items (party + 0x4360, ids at + 0xE and counts at + 0xDC, halves), sp + 0xBC GetBoardSpace's kind.
    DC_FUNCTION(0x1ecf90, "ShopCancelGoodReturn2__Fv", void, ShopCancelGoodReturn2, ())
    {
        Frame<0xc0> frame;
        Pointer<ShopCancelGoodReturn2Frame> shopCancelGoodReturn2Frame(frame + 0x0);
        World &w = world();
        int i = -1;
        shopCancelGoodReturn2Frame->boardKind = -1;
        int shopParty = w.shopParty.address;
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            if (*Pointer<uint32_t>(w.shopItemFlags + i2 * 4) == 1)
            {
                i++;
                Pointer<ShopGood>(w.itemShopHeld.address + i * 252)->item = uint16_t(Pointer<ItemPack>(shopParty + 17248)->items[i2]);
                Pointer<ShopGood>(i * 252 + w.itemShopHeld.address)->count = Pointer<ItemPack>(shopParty + 17248)->counts[i2];
                Pointer<ItemPack>(shopParty + 17248)->items[i2] = 0;
                Pointer<ItemPack>(shopParty + 17248)->counts[i2] = 0;
                *Pointer<uint32_t>(w.shopItemFlags + i2 * 4) = 0;
            }
        }
        for (int i2 = 0; turn(i2 < 60); i2++)
        {
            if (*Pointer<uint32_t>(w.shopWeaponFlags + i2 * 4) == 1)
            {
                Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[i2 / 10].weapons[i2 % 10]);
                int weaponId = weaponHave->weaponId;
                if (weaponId >= 257)
                {
                    i++;
                    Pointer<ShopGood> shopGood(w.itemShopHeld.address + i * 252);
                    shopGood->item = weaponId;
                    memcpy(AddressOf(shopGood, count), weaponHave, 248);
                    InitHaveWep(weaponHave);
                    *Pointer<uint32_t>(w.shopWeaponFlags + i2 * 4) = 0;
                }
            }
        }
        for (int i2 = 0; turn(i2 < 40); i2++)
        {
            if (*Pointer<uint32_t>(w.shopAttachFlags + i2 * 4) == 1 && shopParty + 34044)
            {
                i++;
                Pointer<ShopGood> shopGood(w.itemShopHeld.address + i * 252);
                shopGood->item = uint16_t(Pointer<AttachList>(shopParty + 34044 + i2 * 32)->itemId);
                memcpy(AddressOf(shopGood, count), shopParty + 34044 + i2 * 32, 32);
                InitHaveAttach(shopParty + 34044 + i2 * 32);
                *Pointer<uint32_t>(w.shopAttachFlags + i2 * 4) = 0;
            }
        }
        int shopItemFlags = 0;
        for (int i2 = 0; turn(i2 < 30); i2++)
        {
            if (*Pointer<uint32_t>(w.shopFlags + i2 * 4) == 2)
            {
                int item = Pointer<ShopGood>(w.shopList.address + i2 * 252)->item;
                if (item >= 81)
                {
                    int boardSpace = GetBoardSpace(item, AddressOf(shopCancelGoodReturn2Frame, boardKind));
                    if (boardSpace >= 0)
                    {
                        int boardKind = shopCancelGoodReturn2Frame->boardKind;
                        if (boardKind != 2)
                        {
                            if (boardKind != 1)
                            {
                                if (!boardKind)
                                {
                                    Pointer<ItemPack>(shopParty + 17248)->items[boardSpace] = item;
                                    Pointer<ItemPack>(shopParty + 17248)->counts[boardSpace] = Pointer<ShopGood>(i2 * 252 + w.shopList.address)->count;
                                    shopItemFlags = w.shopItemFlags;
                                }
                            }
                            else
                            {
                                Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[boardSpace / 10].weapons[boardSpace % 10]);
                                memcpy(weaponHave, w.shopList.address + i2 * 252 + 4, 248);
                                weaponHave->weaponId = item;
                                shopItemFlags = w.shopWeaponFlags;
                            }
                        }
                        else
                        {
                            memcpy(shopParty + 34044 + boardSpace * 32, w.shopList.address + i2 * 252 + 4, 32);
                            Pointer<AttachList>(shopParty + 34044 + boardSpace * 32)->itemId = item;
                            shopItemFlags = w.shopAttachFlags;
                        }
                        *Pointer<uint32_t>(shopItemFlags + boardSpace * 4) = 2;
                        memset(w.shopList.address + i2 * 252, 0, 252);
                        *Pointer<uint32_t>(w.shopFlags + i2 * 4) = 0;
                    }
                }
            }
        }
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 30); i3++)
        {
            if (Pointer<ShopGood>(w.shopList.address + i3 * 252)->item < 81)
            {
                if (i < i2)
                    return;
                *Pointer<uint32_t>(w.shopFlags + i3 * 4) = 1;
                memcpy(w.shopList.address + i3 * 252, w.itemShopHeld.address + i2 * 252, 252);
                Pointer<ShopGood>(w.shopList.address + i3 * 252)->item = uint16_t(Pointer<ShopGood>(w.itemShopHeld.address + i2 * 252)->item);
                i2++;
            }
        }
    }

    // void ShopTextureLoadFix(): the shop's textures again: its texture entries (0x2926E0, the town's block at
    // 0x1D9025A) with "shop"'s file from the background pack (GetReadBGFile(0) + 0x8C) loaded after the block is
    // deleted and the list cleaned; four textures by name kept (the shop's, the board's, the weapon and the item icons,
    // world.h: shopTexture, perBrdTexture, weaponIconTexture, itemIconTexture); 0x1D90258 set; two message files from
    // the pack: the menu's messages (2) and the help window's (0x1DA3B10).
    DC_FUNCTION(0x1e7cd0, "ShopTextureLoadFix__Fv", void, ShopTextureLoadFix, ())
    {
        Frame<0x60> frame;
        Pointer<uint32_t> values(frame + 0x30);
        World &w = world();
        copyBlock(values, 0x2926e0, 36, 16);
        int townBlock = shopMenu().townBlock;
        values[1] = townBlock;
        values[4] = townBlock;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        values[3] = GetPackFile2(readBGFile->data, 0x29d190 /* "itemshop.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, shopMenu().townBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        w.shopTexture = CTextureManager_GetTexture2(TexManager, 0x29d1a0 /* "shopbrd" */, shopMenu().townBlock);
        w.perBrdTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29d1a8 /* "perbrd" */, shopMenu().townBlock));
        w.weaponIconTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29d1b0 /* "wepicon" */, shopMenu().townBlock));
        w.itemIconTexture = CTextureManager_GetTexture2(TexManager, 0x29d1b8 /* "itemicon" */, shopMenu().townBlock);
        shopMenu().texturesLoaded = 1;
        int packFile2 = GetPackFile2(readBGFile->data, 0x29d1c8 /* "itemshop.bin" */, 0);
        int packFile22 = GetPackFile2(readBGFile->data, 0x29d1d8 /* "shopman.bin" */, 0);
        InitMenuMesSet(2, packFile2);
        ClsMes_SetBuff(CommonMenuMes3, packFile22);
    }

    // void ChargeShopLRDraw(int): the charge shop's L / R marks drawn.
    DC_FUNCTION(0x1e7320, "ChargeShopLRDraw__Fi", void, ChargeShopLRDraw, (int a0))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        World &w = world();
        int n = -1;
        int n2 = -1;
        int focus = shopMenu().focus;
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
        *intRect = {98, 20, 26, 24};
        int fptosi2 = fptosi(66.0f + 4.0f * sinf(3.1415927f * Float(w.cursorVibeCnt % 79 - 40) / 40.0f));
        DrawMenu2DSprite(w.perBrdTexture, Rect(n, fptosi2, intRect->w, intRect->h), intRect, a0);
        intRect->x += intRect->w;
        DrawMenu2DSprite(w.perBrdTexture, Rect(n + n2, fptosi2, intRect->w, intRect->h), intRect, a0);
    }

    // void ItemShopDraw2(): the item shop drawn.
    DC_FUNCTION(0x1f0800, "ItemShopDraw2__Fv", void, ItemShopDraw2, ())
    {
        Frame<0x90> frame;
        Pointer<ItemShopDraw2Frame> itemShopDraw2Frame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> value(frame + 0x8c);
        World &w = world();
        setbilinear(0);
        MenuWorldTrans(MenuCamera);
        int n = 64;
        int phase = shopMenu().phase;
        if (phase != 2)
        {
            if (phase == 1)
            {
                int phaseFrames = shopMenu().phaseFrames;
                n = 128 - phaseFrames * 3;
            }
        }
        else
            n = (shopMenu().phaseFrames << 2) + 64;
        if (n < 64)
            n = 64;
        if (n >= 129)
            n = 128;
        FrameImageDraw(n, 128);
        if (shopMenu().texturesLoaded)
        {
            MenuTextureReload(shopMenu().townBlock);
            int personalRetMax = PersonalRetMax(shopMenu().bagTab);
            int bagFirstRow = shopMenu().bagFirstRow;
            Float bagScrollY = shopMenu().bagScrollY;
            shopMenu().bagScrollY = bagScrollY + (Float(127 - bagFirstRow * 40) - bagScrollY) / 4.0f;
            int n2 = 360;
            int fptosi2 = fptosi(shopMenu().bagScrollY);
            int n3 = 0;
            if (shopMenu().bagTab == 1)
                n3 = 2;
            DrawPerBoardDraw(n3, personalRetMax, 360, fptosi2, 129, 289, w.perBrdTexture, 128);
            CommonIconDraw(shopMenu().bagTab, personalRetMax, 362, fptosi2 + 6, 129, 289, 128);
            PersonalBoardOptionDraw(shopMenu().bagTab, personalRetMax, 340, 120, w.perBrdTexture, 128);
            CommonTrushDraw(562, 268, 128);
            CommonMoneyBoardDraw(355, 288, w.shopParty->money, 128);
            DrawMoneyCheckBoard2(456, 288, 128);
            DrawItemShopBoard2(50, 120, 128);
            ChargeShopLRDraw(128);
            ShopIconMove_IconAutoMoveDraw(g_ShopDataMove);
            ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 0);
            int focus = shopMenu().focus;
            int goodsFirstRow = 0;
            if (focus != 1)
            {
                if (!focus || focus == 2)
                {
                    n2 = 34;
                    goodsFirstRow = shopMenu().goodsFirstRow;
                }
            }
            else
            {
                n2 = 324;
                goodsFirstRow = shopMenu().bagFirstRow;
            }
            int n4 = 0;
            if (w.shopHaveItems->itemId >= 81)
                n4 = 2;
            else if (focus != 2)
            {
                if (focus)
                {
                    if (focus == 1)
                    {
                        int n5 = SearchBoardNowPosItemExist(shopMenu().bagTab, shopMenu().cursor) < 81;
                        n4 = 1;
                        if (n5)
                            n4 = 0;
                    }
                }
                else if (Pointer<ShopGood>(w.shopList.address + shopMenu().cursor * 252)->item >= 82)
                    n4 = 1;
            }
            int n5 = 0;
            if (shopMenu().focus == 2)
                n5 = 1;
            ShopCurDraw(n2, 132, shopMenu().cursor, goodsFirstRow, n5, n4, 128);
            DrawShopIcon(76, 42, 0, 128);
            int focus2 = shopMenu().focus;
            if (focus2 != 1)
            {
                if (!focus2)
                {
                    int cursor = shopMenu().cursor;
                    int item = Pointer<ShopGood>(w.shopList.address + cursor * 252)->item;
                    if (item >= 81)
                    {
                        int n6 = 0;
                        if (*Pointer<uint32_t>(w.shopFlags + cursor * 4) == 2)
                            n6 = 1;
                        int n7 = n6;
                        int calItemMoney = CalItemMoney(item, n7);
                        if (item >= 257)
                            calItemMoney += WeaponCalMoney(w.shopList.address + cursor * 252 + 4, n7);
                        if (calItemMoney < 0)
                            calItemMoney = 1;
                        int n8 = cursor % 5;
                        int n9 = cursor / 5;
                        DrawBigSellTicket(n6, calItemMoney, n8 * 40 + 74, fptosi(6.0f + shopMenu().goodsScrollY + Float(n9 * 40)), 128);
                    }
                }
            }
            else if (shopMenu().phase == 14)
            {
                int bagTab = shopMenu().bagTab;
                int items = 0;
                if (bagTab != 1)
                {
                    if (bagTab != 2)
                    {
                        if (!bagTab)
                            items = Pointer<ItemPack>(AddressOf(w.shopParty, packSize).address)->items[shopMenu().cursor];
                    }
                    else
                        items = w.shopParty->attachStock[shopMenu().cursor].itemId;
                }
                else
                {
                    int cursor = shopMenu().cursor;
                    items = w.shopParty->charaWeapons[cursor / 10].weapons[cursor % 10].weaponId;
                }
                int fptosi3 = fptosi(6.0f + shopMenu().bagScrollY);
                int calItemMoney = CalItemMoney(items, 1);
                if (items >= 257)
                {
                    int cursor = shopMenu().cursor;
                    int n6 = cursor % 10;
                    calItemMoney += WeaponCalMoney(AddressOf(w.shopParty, charaWeapons[cursor / 10].weapons[n6]), 1);
                }
                if (calItemMoney <= 0)
                    calItemMoney = 1;
                int cursor = shopMenu().cursor;
                int n6 = cursor % 5;
                int n7 = cursor / 5;
                DrawBigSellTicket(1, calItemMoney, n6 * 40 + 362, fptosi3 + n7 * 40, 128);
            }
            DrawSellTicket22(362, fptosi(6.0f + shopMenu().bagScrollY), 129, 289, 128);
            int fptosi3 = fptosi(asFloat(*ShopHelpWinPos));
            int fptosi4 = fptosi(asFloat(ShopHelpWinPos[1]));
            MenuHelpWinDraw(fptosi3, fptosi4, asFloat(*ShopHelpWinW), asFloat(*ShopHelpWinH), 128);
            GetMainMenuRightHelpMsgLangOffset(AddressOf(itemShopDraw2Frame, helpMsgX), AddressOf(itemShopDraw2Frame, helpMsgY));
            commonMenuMes2().x = fptosi(asFloat(*ShopHelpWinPos) + Float(itemShopDraw2Frame->helpMsgX));
            commonMenuMes2().y = fptosi(asFloat(ShopHelpWinPos[1]) + Float(itemShopDraw2Frame->helpMsgY));
        }
        if (shopMenu().keeperState == 2)
            ShopPersonDraw(shopMenu().shopId);
        if (shopMenu().texturesLoaded)
        {
            MenuTextureReload(commonMenuMes2().fontTexture);
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
            if (w.shopHaveItems->itemId < 81)
            {
                Float focus2Mes = asFloat(itemShopFocusMes().focus2Mes);
                copyBytes(AddressOf(itemShopDraw2Frame, focusMes[0]), 0x2929b0, 8);
                itemShopDraw2Frame->focusMes[2] = focus2Mes.bits;
                int focusMes = itemShopDraw2Frame->focusMes[shopMenu().focus];
                if (atoraNameMes().mesId != focusMes)
                    ClsMes_MakeMesWin(AtoraNameMes, focusMes);
                atoraNameMes().fitToText = 1;
                atoraNameMes().x = 180;
                atoraNameMes().y = 360;
                ClsMes_Step(AtoraNameMes);
                ClsMes_DrawMesWin(AtoraNameMes);
            }
            int phase2 = shopMenu().phase;
            if (phase2 != 14 && phase2 != 13)
                commonMenuMes1().fitToText = 0;
            else
            {
                *value = *Pointer<uint32_t>(0x2a2008);
                int n2 = int16_t(*Pointer<uint16_t>(int(AddressOf(itemShopDraw2Frame, mesOffsets[phase2 * 2 + 2]).address)));
                if (commonMenuMes1().mesId != n2)
                    ClsMes_MakeMesWin(CommonMenuMes1, n2);
                Float lang4And5 = asFloat(itemShopMesOffsets().lang4And5);
                int lang6 = itemShopMesOffsets().lang6;
                copyBytes(AddressOf(itemShopDraw2Frame, mesOffsets[0]), 0x2929c0, 8);
                *Pointer<uint32_t>(int(AddressOf(itemShopDraw2Frame, mesOffsets[8]).address)) = lang4And5.bits;
                *Pointer<uint16_t>(int(AddressOf(itemShopDraw2Frame, mesOffsets[12]).address)) = lang6;
                Pointer<ItemShopDraw2Frame> itemShopDraw2Frame2((shopMenu().language << 1) + bytes.address);
                commonMenuMes1().x = itemShopDraw2Frame2->mesOffsets[0] + 300;
                commonMenuMes1().y = 190;
                if (shopMenu().phase == 14)
                    commonMenuMes1().x = itemShopDraw2Frame2->mesOffsets[1] + 100;
                commonMenuMes1().fitToText = 1;
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
            }
        }
        ShopModelMsgFunc(1);
        ShopFadeoutDraw();
        setbilinear(1);
    }

    // int ShopIconMove::IconAutoMove(int, int): a shop icon moved toward its place; whether it arrived.
    DC_FUNCTION(0x1e69a0, "IconAutoMove__12ShopIconMoveFii", void, ShopIconMove_IconAutoMove, (Pointer<ShopIconMove> self, int a1, int a2))
    {
        Frame<0x80> frame;
        Pointer<int16_t> value(frame + 0x7c);
        Pointer<int16_t> value2(frame + 0x7e);
        World &w = world();
        if (self->item < 81)
            return;
        int cell = self->cell;
        int n = cell % 5;
        int n2 = n * 40;
        int n3 = cell / 5;
        int n4 = n3 * 40;
        int n5;
        int n6;
        if (a1)
        {
            n5 = n2 + 362;
            n6 = n4 + 134;
        }
        else
        {
            n5 = n2 + 362;
            n6 = n4 + 144;
        }
        if (self->toBag)
        {
            n5 = n2 + 62;
            n6 = n4 + 144;
        }
        Float f2 = Float(n5 - fptosi(self->x)) / 4.0f;
        self->x += f2;
        Float f3 = Float(n6 - fptosi(self->y)) / 4.0f;
        self->y += f3;
        int i = 0;
        if (a2 || Float(abs(fptosi(self->x - Float(n5)))) < 4.0f)
        {
            self->x = Float(n5);
            i = 1;
        }
        if (a2 || Float(abs(fptosi(self->y - Float(n6)))) < 4.0f)
        {
            self->y = Float(n6);
            i++;
        }
        if (i >= 2)
        {
            int whatIsKindofItem = WhatIsKindofItem(self->item);
            int n7 = 0;
            if (whatIsKindofItem != 1)
            {
                if (whatIsKindofItem != 2)
                {
                    if (!whatIsKindofItem)
                    {
                        if (self->toBag)
                        {
                            *value = uint16_t(self->item);
                            *value2 = uint16_t(self->data.weaponId);
                            CStockItem_SetItemToPos(w.shopBag, self->slot, value, value2);
                        }
                        else
                        {
                            int n8 = AddressOf(w.shopParty, packSize).address;
                            Element(CDngStatusData, items, uint32_t((self->slot << 1) + n8 + 14)) = uint16_t(self->item);
                            Element(CDngStatusData, itemCounts, uint32_t((self->slot << 1) + n8 + 220)) = uint16_t(self->data.weaponId);
                            n7 = w.shopItemFlags + (self->slot << 2);
                        }
                    }
                }
                else if (self->toBag)
                    CStockItem_SetAttachToPos(w.shopBag, self->slot, AddressOf(self, data));
                else
                {
                    Pointer<AttachList> attachList = AddressOf(w.shopParty, attachStock[0]);
                    memcpy(attachList.address + (self->slot << 5), AddressOf(self, data), 32);
                    attachList[self->slot].itemId = uint16_t(self->item);
                    n7 = w.shopAttachFlags + (self->slot << 2);
                }
            }
            else if (self->toBag)
                CStockItem_SetWepToPos(w.shopBag, self->slot, AddressOf(self, data));
            else
            {
                int slot = self->slot;
                int n8 = slot % 10;
                Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[slot / 10].weapons[n8]);
                memcpy(weaponHave, AddressOf(self, data), 248);
                weaponHave->weaponId = uint16_t(self->item);
                n7 = w.shopWeaponFlags + (self->slot << 2);
            }
            if (w.shopNoInput)
                *Pointer<uint32_t>(n7) = 2;
            self->half02 = -1;
            self->slot = -1;
            self->cell = -1;
            self->item = -1;
            self->y = 0.0f;
            self->x = 0.0f;
            memset(AddressOf(self, data), 0, 248);
        }
    }

    // int ShopNoInput(int *, int, int): whether the shop takes no input this frame (shopNoInput).
    DC_FUNCTION(0x1e6f40, "ShopNoInput__FPiii", void, ShopNoInput, (int a0, int a1, int a2))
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
            return;
        }
        int n = a1 - 100;
        if (n >= 6)
            n = 0;
        InitChargeShop(a0, n, a2);
        w.shopNoInput = 0;
    }

    // void InitAllHaveData(): the had data cleared.
    DC_FUNCTION(0x1e6fd0, "InitAllHaveData__Fv", void, InitAllHaveData, ())
    {
        World &w = world();
        InitHaveData(w.shopHaveItems);
        InitHaveWep(w.shopHaveWeapons);
        InitHaveAttach(w.shopHaveAttach);
        w.shopHaveItems->source = 0;
    }

    // void CommonShopLoop(): the shop's frame by its kind (the charge shop or the item shop).
    DC_FUNCTION(0x1e7020, "CommonShopLoop__Fv", int, CommonShopLoop, ())
    {
        shopMenu().keyHandled = 0;
        int shopNoInput = world().shopNoInput;
        if (shopNoInput == 1)
            return ItemShopLoop2();
        if (shopNoInput)
            return 0;
        return ChargeShopLoop();
    }

    // int IsEnableCharge(int): whether a weapon can be charged.
    DC_FUNCTION(0x1e7840, "IsEnableCharge__Fi", int, IsEnableCharge, (int a0))
    {
        World &w = world();
        int n = 0;
        if (a0 < 257)
        {
            if (a0 == 242)
                return 0;
            return 1;
        }
        int whoIsWeaponEquip = WhoIsWeaponEquip(a0);
        Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[whoIsWeaponEquip].weapons[0]);
        int defaultWeaponNo = GetDefaultWeaponNo(whoIsWeaponEquip);
        for (int i = 0; turn(i < 10); i++)
        {
            int weaponId = weaponHave[i].weaponId;
            if (weaponId == defaultWeaponNo || weaponId == defaultWeaponNo + 1)
            {
                n = 1;
                break;
            }
        }
        if (w.shopParty->partySize - 1 < whoIsWeaponEquip)
            n = 1;
        if (shopMenu().heldGoods >= 0)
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
        shopCashBuffer().size = edMenuBuffer().size >> 1;
        shopCashBuffer().used = 0;
        w.shopParty = Pointer<CDngStatusData>(CSaveData_GetDngStatus(w.saveDataPtr));
        shopMenu().language = GetMenuLangFlag();
        StartReadBG();
        CDataAlloc2_1_Alloc(ShopCashBuffer, (LoadFileBGMenuData(0x29d150 /* "itemshop.pak" */, menuCalcBufAlignment) >> 4) + 258);
        shopMenu().shopId = a1;
        shopMenu().initArg = a2;
        shopMenu().townBlock = *Pointer<uint16_t>(a0);
        shopMenu().texturesLoaded = 0;
        shopMenu().keeperBlock = *Pointer<uint16_t>(a0 + 4);
        shopMenu().keeperState = 1;
        shopMenu().fadeLevel = 0;
        shopMenu().focus = 1;
        InitPersonalBoardMode(w.shopParty, AddressOf(g_ShopMenu, gap008[0]), 0, 0);
        w.shopHaveItems = AddressOf(g_ShopMenu, gap024[20]).as<HaveItem>();
        w.shopHaveWeapons = AddressOf(g_ShopMenu, gap024[40]).as<WeaponHave>();
        w.shopHaveAttach = AddressOf(g_ShopMenu, gap024[288]).as<AttachList>();
        shopMenu().goodsFirstRow = 0;
        shopMenu().half174 = 0;
        shopMenu().phaseFrames = 0;
        shopMenu().phase = 1;
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d160 /* "stayframe" */, -1);
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        shopDataMove().half02 = -1;
        shopDataMove().destSlot = -1;
        shopDataMove().boardSlot = -1;
        shopDataMove().item = -1;
        shopDataMove().y = 0.0f;
        shopDataMove().x = 0.0f;
        memset(AddressOf(g_ShopDataMove, gap012[2]), 0, 248);
        SetMenuTrushMark(AddressOf(w.shopParty, packSize));
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // void ShopMenuExit(): the shop closed: the pad's menu mode off.
    DC_FUNCTION(0x1e7ba0, "ShopMenuExit__Fv", void, ShopMenuExit, ())
    {
        Pointer<CDngStatusData> shopParty = world().shopParty;
        shopParty->byte4361 = 0;
        for (int i = 0; turn(i < 3); i++)
        {
            if (shopParty->slotItems[i] >= 132)
                shopParty->byte4361 += int8_t(uint8_t(uint16_t(shopParty->slotCounts[i])));
        }
        for (int i = 0; turn(i < shopParty->packSize); i++)
        {
            if (shopParty->items[i] >= 132)
                shopParty->byte4361++;
        }
        DeleteMenuTrushMark();
        commonMenuMes3().anchorMode = -1;
        atoraNameMes().maxRows = 4;
        CTextureManager_DeleteTextureBlock(TexManager, shopMenu().townBlock);
        CTextureManager_DeleteTextureBlock(TexManager, shopMenu().keeperBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
    }

    // void InitChargeShop(int *, int, int): the charge shop set up.
    DC_FUNCTION(0x1e8490, "InitChargeShop__FPiii", void, InitChargeShop, (int a0, int a1, int a2))
    {
        World &w = world();
        if (a1 >= 100)
            a1 -= 100;
        ShopMenuInit(a0, a1, a2);
        shopMenu().cursor = 0;
        shopMenu().focus = 1;
        int n = shopMenu().cursor % 5;
        shopMenu().cursorX = Float(n * 40 + 340);
        shopMenu().cursorY = 120.0f;
        w.shopBag = Pointer<CStockItem>(CSaveData_GetStockItem(w.saveDataPtr));
        int n2 = int16_t(*ChargeShopMax) / 5;
        shopMenu().goodsFirstRow = 0;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(138 - goodsFirstRow * 40);
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        Float f2;
        if (goodsFirstRow2 >= 0)
            f2 = Float(goodsFirstRow2);
        else
        {
            Float f3 = Float(int((uint32_t(goodsFirstRow2) >> 1) | (goodsFirstRow2 & 1)));
            f2 = f3 + f3;
        }
        shopMenu().scrollBarPos = 142.0f + 114.0f * f2 / Float(n2);
        shopMenu().half174 = 0;
        GetMainMenuRightHelpWinLangOffset(ShopHelpWinPos, ShopHelpWinPos + 1, ShopHelpWinW, ShopHelpWinH);
    }

    // int ChargeShopKey(): the charge shop's keys.
    DC_FUNCTION(0x1e8910, "ChargeShopKey__Fv", int, ChargeShopKey, ())
    {
        Frame<0x3c0> frame;
        Pointer<ChargeShopKeyFrame> chargeShopKeyFrame(frame + 0x0);
        Pointer<WeaponHave> weaponHave(frame + 0x190);
        Pointer<WeaponHave> weaponHave2(frame + 0x290);
        Pointer<AttachList> attachList(frame + 0x390);
        World &w = world();
        int n = 0;
        if (!shopMenu().texturesLoaded)
        {
            if (ReadBGSync())
                return 0;
            ShopTextureLoadFix();
            ShopPersonReadStart(0, shopMenu().shopId);
            return 0;
        }
        int phase = shopMenu().phase;
        if (!phase)
        {
            if (!shopMenu().keeperState)
                shopMenu().keeperState = ShopPersonBuild(0, shopMenu().shopId);
            int bagTab = shopMenu().bagTab;
            int cursor = shopMenu().cursor;
            int chargeSelectKey = 0;
            int focus = shopMenu().focus;
            if (focus != 1)
            {
                if (!focus)
                    chargeSelectKey = ChargeSelectKey();
            }
            else
            {
                if (w.shopHaveItems->itemId < 81)
                {
                    BoardModeChangeKey();
                    PersonalBoardLimmitCheck();
                    ChargeShopLimmitCheck();
                }
                chargeSelectKey = PersonalBoardKeySub();
                if (!chargeSelectKey && CGamePad_Down(GamePad, 64))
                {
                    int itemId = w.shopHaveItems->itemId;
                    int sideColumn = shopMenu().sideColumn;
                    if (sideColumn != 1)
                    {
                        if (sideColumn == 2)
                        {
                            int n2 = int16_t(itemId);
                            if (n2 < 81)
                                ComMenuSePlay(2);
                            else
                            {
                                if (IsEnableTrushThrow(n2))
                                {
                                    *Pointer<uint16_t>(AddressOf(g_ShopMenu, gap024[0]).address) = 1;
                                    *Pointer<uint32_t>(AddressOf(g_ShopMenu, gap024[4]).address) = 0;
                                    InitAllHaveData();
                                }
                                ComMenuSePlay(2);
                            }
                        }
                    }
                    else if (PersonalBoardItemGetorSwap(shopMenu().cursor))
                    {
                        Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
                        if (shopHaveItems->itemId >= 81)
                            shopHaveItems->source = 1;
                        else
                        {
                            InitAllHaveData();
                            shopMenu().heldGoods = -1;
                        }
                        ComMenuSePlay(1);
                    }
                    else
                        ComMenuSePlay(2);
                }
                else if (!chargeSelectKey && CGamePad_Down(GamePad, 128))
                {
                    int bagTab2 = shopMenu().bagTab;
                    if (bagTab2 != 2)
                    {
                        if (!bagTab2)
                        {
                            SeitonItemBoard(AddressOf(w.shopParty, packSize));
                            SetMenuTrushMark(AddressOf(w.shopParty, packSize));
                        }
                    }
                    else
                        SeitonAttachBoard(AddressOf(w.shopParty, attachStock[0]));
                    ComMenuSePlay(1);
                }
                else if (!chargeSelectKey && CGamePad_Down(GamePad, 16))
                {
                    int isEnableCharge = 1;
                    if (shopMenu().sideColumn == 2)
                        ComMenuSePlay(2);
                    else if (w.shopHaveItems->itemId >= 81)
                        ComMenuSePlay(2);
                    else
                    {
                        int boardNowPosItemExist = int16_t(SearchBoardNowPosItemExist(shopMenu().bagTab, shopMenu().cursor));
                        if (shopMenu().bagTab == 1)
                        {
                            int n2 = int16_t(boardNowPosItemExist);
                            int whoIsWeaponEquip = WhoIsWeaponEquip(n2);
                            if (n2 < 257)
                                ComMenuSePlay(2);
                            else
                            {
                                if (whoIsWeaponEquip == IsDefaultWeapon(n2))
                                {
                                    SetItemShopTalkMode(7, 1);
                                    isEnableCharge = 0;
                                }
                                if (shopMenu().cursor % 10 == Pointer<CDngStatusData>(whoIsWeaponEquip + w.shopParty.address)->weaponSlots[0])
                                {
                                    SetItemShopTalkMode(7, 1);
                                    isEnableCharge = 0;
                                }
                            }
                        }
                        if (isEnableCharge)
                        {
                            isEnableCharge = IsEnableCharge(int16_t(boardNowPosItemExist));
                            if (!isEnableCharge)
                                SetItemShopTalkMode(7, 1);
                        }
                        if (CStockItem_GetNowModeSpace(w.shopBag, shopMenu().bagTab) < 0)
                        {
                            isEnableCharge = 0;
                            SetItemShopTalkMode(8, 1);
                        }
                        if (int16_t(boardNowPosItemExist) < 81)
                        {
                            SetItemShopTalkMode(0, 0);
                            isEnableCharge = 0;
                        }
                        if (isEnableCharge)
                        {
                            shopMenu().phase = 17;
                            ComMenuSePlay(1);
                        }
                        else
                            ComMenuSePlay(2);
                    }
                }
            }
            if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
                int n2 = int(AddressOf(shopHaveItems, itemId).address);
                if (shopHaveItems->itemId < 81)
                    SetItemShopTalkMode(24, 1);
                else
                {
                    int source = shopHaveItems->source;
                    if (source)
                    {
                        if (source == 1)
                            PersonalBoardItemCancel();
                    }
                    else
                    {
                        int kind = shopHaveItems->kind;
                        if (kind != 2)
                        {
                            if (kind != 1)
                            {
                                if (!kind)
                                    CStockItem_SetItemToPos(w.shopBag, shopHaveItems->fromSlot, n2, AddressOf(shopHaveItems, count));
                            }
                            else
                            {
                                CStockItem_GetWeaponInfo(w.shopBag, shopHaveItems->fromSlot, weaponHave2);
                                int weaponId = weaponHave2->weaponId;
                                CStockItem_SetWepToPos(w.shopBag, w.shopHaveItems->fromSlot, w.shopHaveWeapons);
                                w.shopHaveItems->itemId = weaponId;
                            }
                        }
                        else
                        {
                            CStockItem_GetAttachInfo(w.shopBag, shopHaveItems->fromSlot, attachList);
                            int itemId = attachList->itemId;
                            CStockItem_SetAttachToPos(w.shopBag, w.shopHaveItems->fromSlot, w.shopHaveAttach);
                            w.shopHaveItems->itemId = itemId;
                        }
                        if (w.shopHaveItems->itemId < 81)
                            InitAllHaveData();
                    }
                }
            }
            if (chargeSelectKey == 1)
            {
                shopMenu().focus = 0;
                int n2 = shopMenu().goodsFirstRow + (shopMenu().cursor / 5 - shopMenu().bagFirstRow);
                shopMenu().cursor = n2 * 5 + 4;
            }
            int cursor2 = shopMenu().cursor;
            if (cursor != cursor2 || bagTab != shopMenu().bagTab)
            {
                int goodsFirstRow = shopMenu().goodsFirstRow;
                int n2 = int16_t(ChargeShopMax[int(shopMenu().bagTab)]) / 5;
                int n3 = n2 - 4;
                if (n3 < 0)
                    n3 = 0;
                if (n3 < goodsFirstRow)
                {
                    shopMenu().goodsFirstRow = cursor2 / 5 - 3;
                    if (shopMenu().goodsFirstRow < 0)
                        shopMenu().goodsFirstRow = 0;
                    int goodsFirstRow2 = shopMenu().goodsFirstRow;
                    shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40);
                    if (n2 <= 0)
                        n2 = 4;
                    int goodsFirstRow3 = shopMenu().goodsFirstRow;
                    Float f2;
                    if (goodsFirstRow3 >= 0)
                        f2 = Float(goodsFirstRow3);
                    else
                    {
                        Float f3 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
                        f2 = f3 + f3;
                    }
                    shopMenu().scrollBarPos = 142.0f + 114.0f * f2 / Float(n2);
                }
                ComMenuSePlay(0);
            }
        }
        else if (phase != 24)
        {
            if (phase != 25)
            {
                if (phase != 18)
                {
                    if (phase != 17)
                    {
                        if (phase != 10 && phase != 7)
                        {
                            if (phase != 8)
                            {
                                if (phase == 3)
                                {
                                    commonMenuMes3().endCursor = 1;
                                    if (!CGamePad_Down(GamePad, 61440) && !CGamePad_AllOn(GamePad))
                                        goto L1;
                                    shopMenu().phase = 0;
                                    ComMenuSePlay(2);
                                    commonMenuMes3().endCursor = 0;
                                    goto L1;
                                }
                                if (phase == 2)
                                {
                                    shopMenu().fadeLevel -= 8;
                                    if (shopMenu().fadeLevel <= 0)
                                        shopMenu().fadeLevel = 0;
                                    if (shopMenu().phaseFrames < 27 || shopMenu().fadeLevel > 0)
                                        goto L1;
                                    n = 1;
                                    goto L1;
                                }
                                if (phase != 1)
                                    goto L1;
                                shopMenu().fadeLevel += 8;
                                if (shopMenu().fadeLevel >= 128)
                                    shopMenu().fadeLevel = 128;
                                if (shopMenu().phaseFrames < 21 || !shopMenu().texturesLoaded || shopMenu().fadeLevel < 128)
                                    goto L1;
                                shopMenu().phase = 0;
                                goto L1;
                            }
                            commonMenuMes3().endCursor = 1;
                            if (CGamePad_Down(GamePad, 61440))
                            {
                                shopMenu().phase = 0;
                                ComMenuSePlay(2);
                                commonMenuMes3().endCursor = 0;
                            }
                        }
                        commonMenuMes3().endCursor = 1;
                        if (CGamePad_Down(GamePad, 96))
                        {
                            SetItemShopTalkMode(0, 0);
                            ComMenuSePlay(2);
                            commonMenuMes3().endCursor = 0;
                        }
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        shopMenu().phase = 0;
                        ComMenuSePlay(2);
                    }
                    else if (CGamePad_Down(GamePad, 80))
                    {
                        if (shopDataMove().boardSlot >= 0)
                        {
                            ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 1);
                            shopDataMove().half02 = -1;
                            shopDataMove().destSlot = -1;
                            shopDataMove().boardSlot = -1;
                            shopDataMove().item = -1;
                            shopDataMove().y = 0.0f;
                            shopDataMove().x = 0.0f;
                            memset(AddressOf(g_ShopDataMove, gap012[2]), 0, 248);
                        }
                        int nowModeSpace = CStockItem_GetNowModeSpace(w.shopBag, shopMenu().bagTab);
                        int goodsFirstRow = shopMenu().goodsFirstRow;
                        int n2 = nowModeSpace - goodsFirstRow * 5;
                        int cursor = int16_t(uint16_t(shopMenu().cursor));
                        int bagTab = shopMenu().bagTab;
                        int items = 0;
                        if (bagTab != 1)
                        {
                            if (bagTab != 2)
                            {
                                if (!bagTab)
                                {
                                    int n3 = (int16_t(cursor) << 1) + (w.shopParty.address + 17248);
                                    items = Element(CDngStatusData, items, uint32_t(n3 + 14));
                                    chargeShopKeyFrame->iconData[0] = Element(CDngStatusData, itemCounts, uint32_t(n3 + 220));
                                    printf(0x29d230 /* "charge vol = %d\n" */, chargeShopKeyFrame->iconData[0]);
                                    Element(CDngStatusData, items, uint32_t(n3 + 14)) = -1;
                                    Element(CDngStatusData, itemCounts, uint32_t(n3 + 220)) = 0;
                                }
                            }
                            else
                            {
                                Pointer<AttachList> attachList2 = AddressOf(w.shopParty, attachStock[int16_t(cursor)]);
                                items = attachList2->itemId;
                                memcpy(AddressOf(chargeShopKeyFrame, iconData[0]), attachList2, 32);
                                memset(attachList2, 0, 32);
                            }
                        }
                        else
                        {
                            int n3 = int16_t(cursor);
                            int n4 = n3 % 10;
                            Pointer<WeaponHave> weaponHave3 = AddressOf(w.shopParty, charaWeapons[n3 / 10].weapons[n4]);
                            items = weaponHave3->weaponId;
                            memcpy(AddressOf(chargeShopKeyFrame, iconData[0]), weaponHave3, 248);
                            memset(weaponHave3, 0, 248);
                        }
                        int cursor2 = shopMenu().cursor;
                        int n3 = cursor2 / 5 - shopMenu().bagFirstRow;
                        int n4 = cursor2 % 5;
                        ShopIconMove_IconMoveTarSet(g_ShopDataMove, nowModeSpace, n2, items, AddressOf(chargeShopKeyFrame, iconData[0]), Float(n4 * 40 + 342), Float(n3 * 40 + 148), 1);
                        if (n2 < 0 || n2 >= 20)
                        {
                            ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 1);
                            shopDataMove().half02 = -1;
                            shopDataMove().destSlot = -1;
                            shopDataMove().boardSlot = -1;
                            shopDataMove().item = -1;
                            shopDataMove().y = 0.0f;
                            shopDataMove().x = 0.0f;
                            memset(AddressOf(g_ShopDataMove, gap012[2]), 0, 248);
                        }
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(1);
                    }
                }
                else if (CGamePad_Down(GamePad, 80))
                {
                    if (shopDataMove().boardSlot >= 0)
                    {
                        ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 1);
                        shopDataMove().half02 = -1;
                        shopDataMove().destSlot = -1;
                        shopDataMove().boardSlot = -1;
                        shopDataMove().item = -1;
                        shopDataMove().y = 0.0f;
                        shopDataMove().x = 0.0f;
                        memset(AddressOf(g_ShopDataMove, gap012[2]), 0, 248);
                    }
                    chargeShopKeyFrame->goodItem = 0;
                    memset(weaponHave, 0, 248);
                    int bagTab = shopMenu().bagTab;
                    if (bagTab != 1)
                    {
                        if (bagTab != 2)
                        {
                            if (!bagTab)
                            {
                                chargeShopKeyFrame->goodCount = 0;
                                CStockItem_SetItemToPos(w.shopBag, shopMenu().cursor, AddressOf(chargeShopKeyFrame, goodItem), AddressOf(chargeShopKeyFrame, goodCount));
                                chargeShopKeyFrame->bagData[0] = chargeShopKeyFrame->goodCount;
                            }
                        }
                        else
                        {
                            CStockItem_SetAttachToPos(w.shopBag, shopMenu().cursor, weaponHave);
                            chargeShopKeyFrame->goodItem = chargeShopKeyFrame->bagData[0];
                        }
                    }
                    else
                    {
                        CStockItem_SetWepToPos(w.shopBag, shopMenu().cursor, weaponHave);
                        chargeShopKeyFrame->goodItem = chargeShopKeyFrame->bagData[0];
                    }
                    int boardSpace = GetBoardSpace(chargeShopKeyFrame->goodItem, AddressOf(chargeShopKeyFrame, boardKind));
                    int bagFirstRow = shopMenu().bagFirstRow;
                    int n2 = boardSpace - bagFirstRow * 5;
                    int cursor = shopMenu().cursor;
                    int n3 = cursor / 5 - shopMenu().goodsFirstRow;
                    int n4 = cursor % 5;
                    ShopIconMove_IconMoveTarSet(g_ShopDataMove, boardSpace, n2, chargeShopKeyFrame->goodItem, weaponHave, Float(n4 * 40 + 52), Float(n3 * 40 + 148), 0);
                    if (n2 < 0 || n2 >= 20)
                    {
                        ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 1);
                        shopDataMove().half02 = -1;
                        shopDataMove().destSlot = -1;
                        shopDataMove().boardSlot = -1;
                        shopDataMove().item = -1;
                        shopDataMove().y = 0.0f;
                        shopDataMove().x = 0.0f;
                        memset(AddressOf(g_ShopDataMove, gap012[2]), 0, 248);
                    }
                    SetItemShopTalkMode(0, 0);
                    ComMenuSePlay(1);
                }
                else if (CGamePad_Down(GamePad, 32))
                {
                    shopMenu().phase = 0;
                    ComMenuSePlay(2);
                }
            }
            else
            {
                commonMenuMes3().endCursor = 1;
                if (CGamePad_Down(GamePad, 96))
                {
                    shopMenu().phase = 2;
                    shopMenu().phaseFrames = 0;
                    commonMenuMes3().endCursor = 0;
                    ComMenuSePlay(1);
                }
            }
        }
        else
        {
            commonMenuMes3().endCursor = 0;
            if (CGamePad_Down(GamePad, 64))
            {
                SetItemShopTalkMode(0, 0);
                ComMenuSePlay(1);
                commonMenuMes3().endCursor = 0;
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                SetItemShopTalkMode(25, 1);
                ComMenuSePlay(2);
                commonMenuMes3().endCursor = 0;
            }
        }
    L1:
        int n2 = 0;
        int items = 0;
        int attachVolumeForMsg = 0;
        int n3 = -1;
        int cursor = shopMenu().cursor;
        int itemId = w.shopHaveItems->itemId;
        if (itemId >= 81)
        {
            items = itemId;
            Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(itemId));
            if (commonItemInfo)
                n2 = commonItemInfo->message + 500;
            attachVolumeForMsg = GetAttachVolumeForMsg(w.shopHaveAttach);
            if (w.shopHaveItems->itemId == 90)
                n3 = w.shopHaveAttach->weaponId + 100;
        }
        int focus = shopMenu().focus;
        if (focus != 1)
        {
            if (!focus)
            {
                int bagTab = shopMenu().bagTab;
                if (bagTab != 2)
                {
                    if (bagTab != 1)
                    {
                        if (!bagTab)
                            items = w.shopBag->items[cursor];
                    }
                    else
                    {
                        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(w.shopBag->weapons[cursor].weaponId));
                        if (commonItemInfo)
                            items = commonItemInfo->message;
                        else
                            items = -1;
                        if (items >= 257)
                            attachVolumeForMsg = w.shopBag->weapons[cursor].level;
                    }
                }
                else
                {
                    int n4 = cursor * 32 + w.shopBag.address;
                    items = Pointer<AttachList>(n4 + 7680)->itemId;
                    if (items >= 81)
                    {
                        n2 = items + 500;
                        attachVolumeForMsg = GetAttachVolumeForMsg(n4 + 7680);
                        if (items == 90)
                            n3 = w.shopBag->attachments[cursor].weaponId + 100;
                    }
                }
            }
        }
        else
        {
            int bagTab = shopMenu().bagTab;
            if (bagTab == 2)
            {
                Pointer<AttachList> attachList2 = AddressOf(w.shopParty, attachStock[cursor]);
                items = attachList2->itemId;
                if (items >= 81)
                {
                    n2 = items + 500;
                    attachVolumeForMsg = GetAttachVolumeForMsg(attachList2);
                    if (items == 90)
                        n3 = attachList2->weaponId + 100;
                }
            }
            else if (bagTab != 1)
            {
                if (!bagTab)
                {
                    items = w.shopParty->items[cursor];
                    if (items >= 132)
                        n2 = items + 500;
                }
            }
            else
            {
                int n4 = cursor % 10;
                Pointer<WeaponHave> weaponHave3 = AddressOf(w.shopParty, charaWeapons[cursor / 10].weapons[n4]);
                Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(weaponHave3->weaponId));
                if (commonItemInfo)
                    items = commonItemInfo->message;
                else
                    items = -1;
                if (items >= 0)
                {
                    n2 = items + 500;
                    attachVolumeForMsg = weaponHave3->level;
                }
            }
            if (shopMenu().sideColumn == 2)
                n2 = 1000;
        }
        if (items > 0)
            n2 = items + 500;
        if (commonMenuMes2().mesId == n2 && (n3 <= 0 || commonMenuMes2().textVars[0] == n3) && commonMenuMes2().number == attachVolumeForMsg)
            return n;
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().number = attachVolumeForMsg;
        if (n3 > 0)
            commonMenuMes2().textVars[0] = n3;
        if (n2 < 501)
            n2 = 0;
        printf(0x29d248 /* "msgno = %d\n" */, n2);
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes2, n2);
        return n;
    }

    // int ChargeSelectKey(): the charge shop's selection keys.
    DC_FUNCTION(0x1e9ee0, "ChargeSelectKey__Fv", int, ChargeSelectKey, ())
    {
        Frame<0x190> frame;
        Pointer<ChargeSelectKeyFrame> chargeSelectKeyFrame(frame + 0x0);
        Pointer<AttachList> attachList(frame + 0x60);
        Pointer<WeaponHave> weaponHave(frame + 0x80);
        World &w = world();
        if (w.shopHaveItems->itemId < 81 && BoardModeChangeKey())
        {
            PersonalBoardLimmitCheck();
            ChargeShopLimmitCheck();
        }
        int n = int16_t(ChargeShopMax[int(shopMenu().bagTab)]);
        if (CGamePad_Down(GamePad, 4096))
        {
            shopMenu().cursor -= 5;
            int cursor = shopMenu().cursor;
            if (cursor < 0)
                shopMenu().cursor = cursor + 5;
            int goodsFirstRow = shopMenu().goodsFirstRow;
            if (shopMenu().cursor / 5 < goodsFirstRow)
                shopMenu().goodsFirstRow = goodsFirstRow - 1;
        }
        if (CGamePad_Down(GamePad, 16384))
        {
            int cursor = shopMenu().cursor;
            if (cursor < n - 5)
                shopMenu().cursor = cursor + 5;
            if (shopMenu().goodsFirstRow + 3 < shopMenu().cursor / 5)
                shopMenu().goodsFirstRow++;
        }
        if (CGamePad_Down(GamePad, 32768))
        {
            int cursor = shopMenu().cursor;
            if (cursor % 5)
                shopMenu().cursor = cursor - 1;
        }
        if (CGamePad_Down(GamePad, 8192))
        {
            int cursor = shopMenu().cursor;
            if (cursor % 5 == 4)
            {
                shopMenu().focus = 1;
                int n2 = shopMenu().bagFirstRow + (shopMenu().cursor / 5 - shopMenu().goodsFirstRow);
                shopMenu().cursor = n2 * 5;
            }
            else
                shopMenu().cursor = cursor + 1;
        }
        if (!shopMenu().focus)
        {
            int n2 = 2;
            memcpy(AddressOf(chargeSelectKeyFrame, keptItems[0]), w.shopHaveItems, 20);
            if (CGamePad_Down(GamePad, 64))
            {
                int itemId = w.shopHaveItems->itemId;
                if (itemId >= 81 && !IsEnableCharge(itemId))
                {
                    ComMenuSePlay(2);
                    SetItemShopTalkMode(7, 1);
                    return 0;
                }
                int bagTab = shopMenu().bagTab;
                int whatIsKindofItem = WhatIsKindofItem(w.shopHaveItems->itemId);
                if (bagTab != whatIsKindofItem && whatIsKindofItem != -1)
                    n2 = 2;
                else
                {
                    if (bagTab != 2)
                    {
                        if (bagTab != 1)
                        {
                            if (!bagTab)
                            {
                                int shopHaveItems = w.shopHaveItems.address;
                                CStockItem_SetItemToPos(w.shopBag, shopMenu().cursor, shopHaveItems + 16, shopHaveItems + 18);
                            }
                        }
                        else
                        {
                            CStockItem_SetWepToPos(w.shopBag, shopMenu().cursor, w.shopHaveWeapons);
                            int weaponId = w.shopHaveWeapons->weaponId;
                            if (weaponId < 81)
                            {
                                w.shopHaveItems->itemId = -1;
                                InitHaveWep(w.shopHaveWeapons);
                                shopMenu().heldGoods = -1;
                            }
                            else
                                w.shopHaveItems->itemId = weaponId;
                        }
                    }
                    else
                    {
                        CStockItem_SetAttachToPos(w.shopBag, shopMenu().cursor, w.shopHaveAttach);
                        int itemId2 = w.shopHaveAttach->itemId;
                        if (itemId2 < 81)
                        {
                            w.shopHaveItems->itemId = -1;
                            InitHaveAttach(w.shopHaveAttach);
                            shopMenu().heldGoods = -1;
                        }
                        else
                            w.shopHaveItems->itemId = itemId2;
                    }
                    w.shopHaveItems->source = 0;
                }
                Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
                if (shopHaveItems->itemId < 81)
                    InitAllHaveData();
                else
                {
                    shopHaveItems->source = 0;
                    w.shopHaveItems->kind = shopMenu().bagTab;
                    w.shopHaveItems->fromSlot = shopMenu().cursor;
                    n2 = 1;
                }
                if (!memcmp(AddressOf(chargeSelectKeyFrame, keptItems[0]), w.shopHaveItems, 20) && n2 == 2)
                    ComMenuSePlay(2);
                else
                    ComMenuSePlay(1);
            }
            else if (CGamePad_Down(GamePad, 16))
            {
                if (w.shopHaveItems->itemId >= 81)
                {
                    ComMenuSePlay(2);
                    return 0;
                }
                int n3 = 1;
                int bagTab = shopMenu().bagTab;
                if (bagTab != 1)
                {
                    if (bagTab != 2)
                    {
                        if (!bagTab)
                            CStockItem_GetItemInfo(w.shopBag, shopMenu().cursor, AddressOf(chargeSelectKeyFrame, goodItem), AddressOf(chargeSelectKeyFrame, goodCount));
                    }
                    else
                    {
                        CStockItem_GetAttachInfo(w.shopBag, shopMenu().cursor, attachList);
                        chargeSelectKeyFrame->goodItem = uint16_t(attachList->itemId);
                    }
                }
                else
                {
                    CStockItem_GetWeaponInfo(w.shopBag, shopMenu().cursor, weaponHave);
                    chargeSelectKeyFrame->goodItem = uint16_t(weaponHave->weaponId);
                }
                GetBoardSpace(chargeSelectKeyFrame->goodItem, AddressOf(chargeSelectKeyFrame, boardKind));
                chargeSelectKeyFrame->modeMaxNum = 0;
                int i = 0;
                int packSize = 0;
                GetNowModeMaxNum(shopMenu().bagTab, AddressOf(chargeSelectKeyFrame, modeMaxNum));
                int boardKind = chargeSelectKeyFrame->boardKind;
                if (boardKind != 2)
                {
                    if (boardKind != 1)
                    {
                        if (!boardKind)
                        {
                            Pointer<CDngStatusData> shopParty = w.shopParty;
                            packSize = shopParty->packSize;
                            for (int i2 = 0; turn(i2 < 3); i2++)
                            {
                                if (shopParty->slotItems[i2] >= 132)
                                    i += shopParty->slotCounts[i2];
                            }
                            for (int i2 = 0; turn(i2 < packSize); i2++)
                            {
                                if (shopParty->items[i2] >= 132)
                                    i++;
                            }
                        }
                    }
                    else
                    {
                        packSize = 10;
                        int n4 = WhoIsWeaponEquip(chargeSelectKeyFrame->goodItem) * 2728;
                        Pointer<WeaponHave> weaponHave2(w.shopParty.address + n4 + 17676);
                        for (int i2 = 0; turn(i2 < 10); i2++)
                        {
                            if (weaponHave2[i2].weaponId >= 257)
                                i++;
                        }
                    }
                }
                else
                {
                    packSize = 40;
                    Pointer<AttachList> attachList2 = AddressOf(w.shopParty, attachStock[0]);
                    for (int i2 = 0; turn(i2 < 40); i2++)
                    {
                        if (attachList2[i2].itemId >= 81)
                            i++;
                    }
                }
                if (shopDataMove().item > 0)
                    i++;
                if (i >= packSize)
                    chargeSelectKeyFrame->modeMaxNum = 1;
                if (chargeSelectKeyFrame->modeMaxNum && chargeSelectKeyFrame->goodItem >= 81)
                {
                    n3 = 0;
                    SetItemShopTalkMode(10, 1);
                }
                if (chargeSelectKeyFrame->goodItem < 81)
                {
                    n3 = 0;
                    SetItemShopTalkMode(0, 0);
                }
                if (n3)
                {
                    shopMenu().phase = 18;
                    ComMenuSePlay(1);
                }
                else
                    ComMenuSePlay(2);
            }
            else if (CGamePad_Down(GamePad, 128))
            {
                int bagTab = shopMenu().bagTab;
                if (bagTab != 2)
                {
                    if (bagTab != 1 && !bagTab)
                        CStockItem_SeitonItem(w.shopBag);
                }
                else
                    CStockItem_SeitonAttach(w.shopBag);
                ComMenuSePlay(1);
            }
        }
        return 0;
    }

    // int BuyMoneyCheck2(): whether the money pays for the goods.
    DC_FUNCTION(0x1eb3a0, "BuyMoneyCheck2__Fv", int, BuyMoneyCheck2, ())
    {
        Frame<0x20> frame;
        Pointer<uint32_t> values(frame + 0x10);
        World &w = world();
        int i = 0;
        Float word08 = asFloat(buyMoneyCheckTable().word08);
        copyBytes(values, 0x2927a0 /* "d" */, 8);
        values[2] = word08.bits;
        Pointer<ItemPack> itemPack = AddressOf(w.shopParty, packSize).as<ItemPack>();
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            if (*Pointer<uint32_t>(w.shopItemFlags + i2 * 4) == 1)
                i += CalItemMoney(itemPack->items[i2], 0);
        }
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            for (int i3 = 0; turn(i3 < 10); i3++)
            {
                if (*Pointer<uint32_t>(w.shopWeaponFlags + i2 * 40 + i3 * 4) == 1)
                {
                    Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[i2].weapons[i3]);
                    int n = i + CalItemMoney(weaponHave->weaponId, 0);
                    i = n + WeaponCalMoney(weaponHave, 0);
                }
            }
        }
        int i2 = int(AddressOf(w.shopParty, attachStock[0]).address);
        int i3 = 0;
        while (turn(i3 < 40))
        {
            if (*Pointer<uint32_t>(w.shopAttachFlags + i3 * 4) == 1)
                i += CalItemMoney(int16_t(*Pointer<uint16_t>(i2)), 0);
            i3++;
            i2 += 32;
        }
        return i;
    }

    // int SellMoneyCheck2(): the money got for the goods sold.
    DC_FUNCTION(0x1eb540, "SellMoneyCheck2__Fv", int, SellMoneyCheck2, ())
    {
        World &w = world();
        int i = 0;
        for (int i2 = 0; turn(i2 < 30); i2++)
        {
            if (*Pointer<uint32_t>(w.shopFlags + i2 * 4) == 2)
            {
                int item = Pointer<ShopGood>(w.shopList.address + i2 * 252)->item;
                if (item >= 81)
                {
                    int calItemMoney = CalItemMoney(item, 1);
                    if (item >= 257)
                        calItemMoney += WeaponCalMoney(w.shopList.address + i2 * 252 + 4, 1);
                    i += calItemMoney;
                }
            }
        }
        return i;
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
                memset(w.shopList.address + i * 252, 0, 252);
            }
        }
        for (int i = 0; turn(i < 100); i++)
        {
            int n2 = w.shopItemFlags + (i << 2);
            if (*Pointer<uint32_t>(n2) == 1)
                *Pointer<uint32_t>(n2) = 2;
        }
        for (int i = 0; turn(i < 60); i++)
        {
            int n2 = w.shopWeaponFlags + (i << 2);
            if (*Pointer<uint32_t>(n2) == 1)
                *Pointer<uint32_t>(n2) = 2;
        }
        for (int i = 0; turn(i < 40); i++)
        {
            int n2 = w.shopAttachFlags + (i << 2);
            if (*Pointer<uint32_t>(n2) == 1)
                *Pointer<uint32_t>(n2) = 2;
        }
        Pointer<CDngStatusData> shopParty = w.shopParty;
        int n2 = shopParty->money + n;
        if (n2 >= 65535)
            shopParty->money = 65535;
        else
            shopParty->money = n2;
        ItemShopGoodInitialize(shopMenu().shopId);
        ItemPosInfoInit();
    }

    // int CheckBuyItemFunc2(): whether the goods can be bought (room in the bag).
    DC_FUNCTION(0x1eb7b0, "CheckBuyItemFunc2__Fv", int, CheckBuyItemFunc2, ())
    {
        Frame<0x20> frame;
        Pointer<CheckBuyItemFunc2Frame> checkBuyItemFunc2Frame(frame + 0x0);
        World &w = world();
        int n = 1;
        for (int i = 0; turn(i < 30); i++)
        {
            if (*Pointer<uint32_t>(w.shopFlags + i * 4) == 2)
            {
                n = 3;
                break;
            }
        }
        int i = 0;
        int n2 = int(AddressOf(w.shopParty, packSize).address);
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            if (Element(CDngStatusData, slotItems, uint32_t(i2 * 2 + n2 + 2)) >= 132)
                i += Element(CDngStatusData, slotCounts, uint32_t(i2 * 2 + n2 + 8));
        }
        int i2 = 0;
        int packSize;
        for (;;)
        {
            packSize = Member(CDngStatusData, packSize, uint32_t(n2));
            if (i2 >= packSize)
                break;
            loopTurned();
            if (Element(CDngStatusData, items, uint32_t(i2 * 2 + n2 + 14)) >= 132)
                i++;
            i2++;
        }
        Float attachCount = asFloat(shopFlagCounts().attachCount);
        copyBytes(AddressOf(checkBuyItemFunc2Frame, flagCounts[0]), 0x2927b0 /* "d" */, 8);
        checkBuyItemFunc2Frame->flagCounts[2] = attachCount.bits;
        Float attachFlags = asFloat(shopFlagLists().attachFlags);
        copyBytes(AddressOf(checkBuyItemFunc2Frame, flagLists[0]), 0x2927c0, 8);
        checkBuyItemFunc2Frame->flagLists[2] = attachFlags.bits;
        checkBuyItemFunc2Frame->flagLists[0] = w.shopItemFlags;
        checkBuyItemFunc2Frame->flagLists[1] = w.shopWeaponFlags;
        checkBuyItemFunc2Frame->flagLists[2] = w.shopAttachFlags;
        for (int i3 = 0; turn(i3 < 3); i3++)
        {
            for (int i4 = 0; turn(i4 < checkBuyItemFunc2Frame->flagCounts[i3]); i4++)
            {
                if (*Pointer<uint32_t>(checkBuyItemFunc2Frame->flagLists[i3] + i4 * 4) == 1)
                {
                    n = n | 4;
                    break;
                }
            }
            if (n & 4)
                break;
        }
        if (!(n & 4))
            return n;
        if (packSize < i)
            return 8;
        return n;
    }

    // void ShopSpecialFunc(): the shop's special goods set.
    DC_FUNCTION(0x1eba20, "ShopSpecialFunc__Fv", void, ShopSpecialFunc, ())
    {
        World &w = world();
        if (shopMenu().shopId != 1)
            return;
        int n = 0;
        int n2 = int(AddressOf(w.shopParty, charaWeapons[0]).address);
        for (int i = 0; turn(i < 10); i++)
        {
            if (int16_t(*Pointer<uint16_t>(n2 + i * 248)) == 5)
            {
                n = 1;
                break;
            }
        }
        if (shopDataMove().item == 5)
            n = 1;
        if (!n)
            return;
        for (int i = 0; turn(i < 30); i++)
        {
            Pointer<ShopGood> shopGood(w.shopList.address + i * 252);
            if (shopGood->item == 5 && *Pointer<uint32_t>(w.shopFlags + i * 4) == 1)
            {
                memset(shopGood, 0, 252);
                *Pointer<uint32_t>(w.shopFlags + i * 4) = 0;
                return;
            }
        }
    }

    // int CheckSideKey2(): the item shop's side keys.
    DC_FUNCTION(0x1ec170, "CheckSideKey2__Fv", void, CheckSideKey2, ())
    {
        World &w = world();
        if (CGamePad_Down(GamePad, 36864))
        {
            shopMenu().focus = 0;
            shopMenu().sideColumn = 1;
            int n = shopMenu().goodsFirstRow + 3;
            shopMenu().cursor = n * 5 + 3;
        }
        if (CGamePad_Down(GamePad, 64))
        {
            shopMenu().keyHandled = 1;
            int n = 0;
            if (w.shopHaveItems->itemId >= 81)
                n = 2;
            else
            {
                int buyItemFunc2 = CheckBuyItemFunc2();
                if (buyItemFunc2 & 1)
                {
                    n = 2;
                    SetItemShopTalkMode(23, 1);
                }
                if (buyItemFunc2 & 2 || buyItemFunc2 & 4)
                {
                    int money = w.shopParty->money;
                    int buyMoneyCheck2 = BuyMoneyCheck2();
                    int n2 = money + (SellMoneyCheck2() - buyMoneyCheck2);
                    if (n2 < 0)
                    {
                        SetItemShopTalkMode(21, 1);
                        n = 2;
                    }
                    else if (n2 >= 0x10000)
                    {
                        SetItemShopTalkMode(22, 1);
                        n = 2;
                    }
                    else
                    {
                        SetItemShopTalkMode(12, 1);
                        n = 1;
                    }
                }
                if (buyItemFunc2 & 8)
                    SetItemShopTalkMode(10, 1);
            }
            ComMenuSePlay(n);
        }
        if (!CGamePad_Down(GamePad, 8192))
            return;
        shopMenu().focus = 1;
        int n = shopMenu().bagFirstRow + 3;
        shopMenu().cursor = n * 5;
    }

    // void ItemPosInfoInit(): the goods' places set.
    DC_FUNCTION(0x1edd00, "ItemPosInfoInit__Fv", void, ItemPosInfoInit, ())
    {
        World &w = world();
        int n = int(AddressOf(w.shopParty, packSize).address);
        for (int i = 0; turn(i < 100); i++)
        {
            if (Element(CDngStatusData, items, uint32_t(i * 2 + n + 14)) >= 132)
                *Pointer<uint32_t>(w.shopItemFlags + i * 4) = 2;
            else
                *Pointer<uint32_t>(w.shopItemFlags + i * 4) = 0;
        }
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[i].weapons[0]);
            for (int i2 = 0; turn(i2 < 10); i2++)
            {
                if (weaponHave[i2].weaponId >= 257)
                    *Pointer<uint32_t>(w.shopWeaponFlags + i * 40 + i2 * 4) = 2;
                else
                    *Pointer<uint32_t>(w.shopWeaponFlags + i * 40 + i2 * 4) = 0;
            }
        }
        Pointer<AttachList> attachList = AddressOf(w.shopParty, attachStock[0]);
        for (int i = 0; turn(i < 40); i++)
        {
            if (attachList[i].itemId >= 81)
                *Pointer<uint32_t>(w.shopAttachFlags + i * 4) = 2;
            else
                *Pointer<uint32_t>(w.shopAttachFlags + i * 4) = 0;
        }
    }

    // void ItemShopGoodInitialize(int): the item shop's goods set up.
    DC_FUNCTION(0x1edea0, "ItemShopGoodInitialize__Fi", void, ItemShopGoodInitialize, (int a0))
    {
        World &w = world();
        int itemShopList = GetItemShopList(a0);
        for (int i = 0; turn(i < 20); i++)
        {
            int n = int16_t(*Pointer<uint16_t>(itemShopList + i * 2));
            if (n >= 81)
            {
                int whatIsKindofItem = WhatIsKindofItem(n);
                if (!whatIsKindofItem)
                {
                    int itemDataToHaveCopy = ItemDataToHaveCopy(n);
                    Pointer<ShopGood>(i * 252 + w.shopList.address)->count = itemDataToHaveCopy;
                }
                else if (whatIsKindofItem != 2)
                {
                    if (whatIsKindofItem != 1)
                        memset(w.shopList.address + i * 252, 0, 252);
                    else
                        WepDataListToHaveCopy(n, w.shopList.address + i * 252 + 4);
                }
                else
                {
                    AttachDataListToHaveCopy(n, w.shopList.address + i * 252 + 4);
                    if (n >= 91 && n < 95)
                        Element(AttachList, values, n * 2 + (i * 252 + w.shopList.address) - 170) = 1;
                }
                Pointer<ShopGood>(w.shopList.address + i * 252)->item = n;
                *Pointer<uint32_t>(w.shopFlags + i * 4) = 1;
            }
            else
            {
                memset(w.shopList.address + i * 252, 0, 252);
                *Pointer<uint32_t>(w.shopFlags + i * 4) = 0;
            }
        }
        int i = 20;
        for (;;)
        {
            if (i >= 30)
            {
                ShopSpecialFunc();
                InitAllHaveData();
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(w.shopFlags + i * 4) = 0;
            memset(w.shopList.address + i * 252, 0, 252);
            i++;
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
        world().shopHaveItems->source = 0;
        shopMenu().cursor = 0;
        shopMenu().focus = 0;
        shopMenu().goodsFirstRow = 0;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float f2;
        if (goodsFirstRow >= 0)
            f2 = Float(goodsFirstRow);
        else
        {
            Float f3 = Float(int((uint32_t(goodsFirstRow) >> 1) | (goodsFirstRow & 1)));
            f2 = f3 + f3;
        }
        shopMenu().scrollBarPos = 142.0f + 114.0f * f2 / 6.0f;
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(126 - goodsFirstRow2 * 40);
        shopMenu().cursorX = 86.0f;
        shopMenu().cursorY = 152.0f;
        int n = shopMenu().cursor % 5;
        shopMenu().cursorX = Float(n * 40 + 340);
        shopMenu().cursorY = 120.0f;
        GetMainMenuRightHelpWinLangOffset(ShopHelpWinPos, ShopHelpWinPos + 1, ShopHelpWinW, ShopHelpWinH);
    }

    // void ItemShopSelectKey2(): the item shop's selection keys.
    DC_FUNCTION(0x1ee280, "ItemShopSelectKey2__Fv", void, ItemShopSelectKey2, ())
    {
        Frame<0x290> frame;
        Pointer<ItemShopSelectKey2Frame> itemShopSelectKey2Frame(frame + 0x0);
        World &w = world();
        if (CGamePad_Down(GamePad, 4096))
        {
            shopMenu().cursor -= 5;
            int cursor = shopMenu().cursor;
            if (cursor < 0)
                shopMenu().cursor = cursor + 5;
            int goodsFirstRow = shopMenu().goodsFirstRow;
            if (shopMenu().cursor / 5 < goodsFirstRow)
                shopMenu().goodsFirstRow = goodsFirstRow - 1;
        }
        if (CGamePad_Down(GamePad, 16384))
        {
            int cursor = shopMenu().cursor;
            if (cursor >= 25)
                shopMenu().focus = 2;
            else
                shopMenu().cursor = cursor + 5;
            if (shopMenu().goodsFirstRow + 3 < shopMenu().cursor / 5)
                shopMenu().goodsFirstRow++;
        }
        if (CGamePad_Down(GamePad, 32768))
        {
            int cursor = shopMenu().cursor;
            if (cursor % 5)
                shopMenu().cursor = cursor - 1;
        }
        if (CGamePad_Down(GamePad, 8192))
        {
            int cursor = shopMenu().cursor;
            if (cursor % 5 == 4)
            {
                shopMenu().focus = 1;
                int n = shopMenu().bagFirstRow + (shopMenu().cursor / 5 - shopMenu().goodsFirstRow);
                shopMenu().cursor = n * 5;
            }
            else
                shopMenu().cursor = cursor + 1;
        }
        if (!shopMenu().focus && shopMenu().cursor >= 31)
        {
            for (;;)
            {
                int cursor = shopMenu().cursor;
                if (cursor < 31)
                {
                    shopMenu().goodsFirstRow = cursor / 5 - 2;
                    shopMenu().focus = 2;
                    return;
                }
                loopTurned();
                shopMenu().cursor -= 5;
            }
        }
        if (CGamePad_Down(GamePad, 64))
        {
            shopMenu().keyHandled = 1;
            int cursor = shopMenu().cursor;
            if (Pointer<ShopGood>(w.shopList.address + cursor * 252)->item < 81 && w.shopHaveItems->itemId < 81)
            {
                ComMenuSePlay(2);
                return;
            }
            int isEnableCharge = IsEnableCharge(w.shopHaveItems->itemId);
            if (isEnableCharge)
            {
                int itemId = w.shopHaveItems->itemId;
                if (itemId >= 132)
                {
                    Pointer<UseItemData> itemData(GetItemData(itemId));
                    if (itemData)
                    {
                        if (itemData->kind & 16)
                            isEnableCharge = 0;
                        if (w.shopHaveItems->itemId == 185)
                            isEnableCharge = 0;
                    }
                }
                if (w.shopHaveItems->itemId == 268 && !GetMenuHebikiriFlag())
                    isEnableCharge = 0;
            }
            if (shopMenu().heldGoods >= 0)
            {
                ComMenuSePlay(2);
                SetItemShopTalkMode(5, 1);
                return;
            }
            if (!isEnableCharge)
            {
                ComMenuSePlay(2);
                SetItemShopTalkMode(4, 1);
                return;
            }
            int n = *Pointer<uint32_t>(w.shopFlags + cursor * 4);
            int source = w.shopHaveItems->source;
            memset(AddressOf(itemShopSelectKey2Frame, goodCount), 0, 496);
            Pointer<ShopGood> shopGood(w.shopList.address + cursor * 252);
            int whatIsKindofItem = WhatIsKindofItem(shopGood->item);
            itemShopSelectKey2Frame->goodItem = shopGood->item;
            if (whatIsKindofItem != 2)
            {
                if (whatIsKindofItem != 1)
                {
                    if (whatIsKindofItem)
                        InitShopItemListData(shopGood);
                    else
                        itemShopSelectKey2Frame->goodCount = shopGood->count;
                }
                else
                    memcpy(AddressOf(itemShopSelectKey2Frame, goodCount), AddressOf(shopGood, count), 248);
            }
            else
                memcpy(AddressOf(itemShopSelectKey2Frame, goodCount), AddressOf(shopGood, count), 32);
            int whatIsKindofItem2 = WhatIsKindofItem(w.shopHaveItems->itemId);
            Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
            itemShopSelectKey2Frame->heldItem = shopHaveItems->itemId;
            if (whatIsKindofItem2 != 2)
            {
                if (whatIsKindofItem2 != 1)
                {
                    if (!whatIsKindofItem2)
                        itemShopSelectKey2Frame->heldCount = shopHaveItems->count;
                }
                else
                    memcpy(AddressOf(itemShopSelectKey2Frame, heldCount), w.shopHaveWeapons, 248);
            }
            else
                memcpy(AddressOf(itemShopSelectKey2Frame, heldCount), w.shopHaveAttach, 32);
            if (whatIsKindofItem != 2)
            {
                if (whatIsKindofItem != 1)
                {
                    if (!whatIsKindofItem)
                        w.shopHaveItems->count = itemShopSelectKey2Frame->goodCount;
                }
                else
                    memcpy(w.shopHaveWeapons, AddressOf(itemShopSelectKey2Frame, goodCount), 248);
            }
            else
                memcpy(w.shopHaveAttach, AddressOf(itemShopSelectKey2Frame, goodCount), 32);
            w.shopHaveItems->itemId = itemShopSelectKey2Frame->goodItem;
            if (whatIsKindofItem2 != 2)
            {
                if (whatIsKindofItem2 != 1)
                {
                    if (!whatIsKindofItem2)
                        shopGood->count = itemShopSelectKey2Frame->heldCount;
                }
                else
                    memcpy(AddressOf(shopGood, count), AddressOf(itemShopSelectKey2Frame, heldCount), 248);
            }
            else
                memcpy(AddressOf(shopGood, count), AddressOf(itemShopSelectKey2Frame, heldCount), 32);
            shopGood->item = itemShopSelectKey2Frame->heldItem;
            w.shopHaveItems->source = n;
            *Pointer<uint32_t>(w.shopFlags + cursor * 4) = source;
            Pointer<HaveItem> shopHaveItems2 = w.shopHaveItems;
            if (shopHaveItems2->itemId < 81)
            {
                InitAllHaveData();
                shopMenu().heldGoods = -1;
            }
            else
            {
                shopHaveItems2->menuPart = cursor;
                shopMenu().bagTab = whatIsKindofItem;
                PersonalBoardLimmitCheck();
            }
            ComMenuSePlay(1);
        }
        else if (CGamePad_Down(GamePad, 16))
        {
            shopMenu().keyHandled = 1;
            if (w.shopHaveItems->itemId >= 81)
            {
                ComMenuSePlay(2);
                return;
            }
            int cursor = shopMenu().cursor;
            if (*Pointer<uint32_t>(w.shopFlags + cursor * 4) == 1)
            {
                int money = w.shopParty->money;
                int item = Pointer<ShopGood>(w.shopList.address + cursor * 252)->item;
                int calItemMoney = CalItemMoney(item, 0);
                int n = 1;
                if (item < 81)
                    n = 0;
                if (money < calItemMoney)
                {
                    n = 0;
                    SetItemShopTalkMode(21, 1);
                }
                itemShopSelectKey2Frame->boardKind = WhatIsKindofItem(item);
                if (GetBoardSpace(item, AddressOf(itemShopSelectKey2Frame, boardKind)) < 0)
                {
                    n = 0;
                    SetItemShopTalkMode(11, 1);
                }
                int n2 = 0;
                int packSize = 0;
                int i = 0;
                int whoIsWeaponEquip = WhoIsWeaponEquip(item);
                int boardKind = itemShopSelectKey2Frame->boardKind;
                if (boardKind != 2)
                {
                    if (boardKind != 1)
                    {
                        if (!boardKind)
                        {
                            Pointer<CDngStatusData> shopParty = w.shopParty;
                            packSize = shopParty->packSize;
                            for (int i2 = 0; turn(i2 < 3); i2++)
                            {
                                if (shopParty->slotItems[i2] >= 132)
                                    i += shopParty->slotCounts[i2];
                            }
                            for (int i2 = 0; turn(i2 < packSize); i2++)
                            {
                                if (shopParty->items[i2] >= 132)
                                    i++;
                            }
                        }
                    }
                    else
                    {
                        packSize = 10;
                        Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[whoIsWeaponEquip].weapons[0]);
                        for (int i2 = 0; turn(i2 < 10); i2++)
                        {
                            if (weaponHave[i2].weaponId >= 257)
                                i++;
                        }
                    }
                }
                else
                {
                    packSize = 40;
                    Pointer<AttachList> attachList = AddressOf(w.shopParty, attachStock[0]);
                    for (int i2 = 0; turn(i2 < 40); i2++)
                    {
                        if (attachList[i2].itemId >= 81)
                            i++;
                    }
                }
                if (shopDataMove().item > 0)
                    i++;
                for (int i2 = 0; turn(i2 < 30); i2++)
                {
                    int boardKind2 = itemShopSelectKey2Frame->boardKind;
                    if (boardKind2 >= 0 && boardKind2 == WhatIsKindofItem(Pointer<ShopGood>(w.shopList.address + i2 * 252)->item) && *Pointer<uint32_t>(w.shopFlags + i2 * 4) == 2)
                    {
                        if (boardKind2 != 1)
                            i++;
                        else if (whoIsWeaponEquip == WhoIsWeaponEquip(Pointer<ShopGood>(w.shopList.address + i2 * 252)->item))
                            i++;
                    }
                }
                if (i >= packSize)
                    n2 = 1;
                if (n2)
                {
                    n = 0;
                    SetItemShopTalkMode(11, 1);
                }
                if (n)
                {
                    shopMenu().phase = 13;
                    ComMenuSePlay(1);
                }
                else
                    ComMenuSePlay(2);
            }
            else
                ComMenuSePlay(2);
        }
        if (!BoardModeChangeKey())
            return;
        PersonalBoardLimmitCheck();
        ComMenuSePlay(0);
    }

    // int ItemShopKey2(): the item shop's keys: buy, sell, the goods.
    DC_FUNCTION(0x1eed70, "ItemShopKey2__Fv", int, ItemShopKey2, ())
    {
        Frame<0x3a0> frame;
        Pointer<ItemShopKey2Frame> itemShopKey2Frame(frame + 0x0);
        World &w = world();
        int n = 0;
        if (!shopMenu().texturesLoaded)
        {
            if (!ReadBGSync())
            {
                ShopTextureLoadFix();
                ShopPersonReadStart(1, shopMenu().shopId);
            }
        }
        else
        {
            int phase = shopMenu().phase;
            if (uint32_t(phase) < 26)
            {
                jumpTable();
                int shopItemFlags = 0;
                switch (phase)
                {
                case 0:
                {
                    if (!shopMenu().keeperState)
                        shopMenu().keeperState = ShopPersonBuild(1, shopMenu().shopId);
                    int cursor = shopMenu().cursor;
                    int bagTab = shopMenu().bagTab;
                    int focus = shopMenu().focus;
                    if (focus != 1)
                    {
                        if (focus)
                        {
                            if (focus == 2)
                                CheckSideKey2();
                        }
                        else
                            ItemShopSelectKey2();
                    }
                    else
                    {
                        int personalBoardKey = PersonalBoardKey();
                        int shopItemFlags2 = 0;
                        if (!personalBoardKey && CGamePad_Down(GamePad, 64))
                        {
                            Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
                            int source = shopHaveItems->source;
                            int sideColumn = shopMenu().sideColumn;
                            if (sideColumn != 1)
                            {
                                if (sideColumn == 2)
                                {
                                    ComMenuSePlay(2);
                                    int itemId = w.shopHaveItems->itemId;
                                    if (itemId >= 81 && source != 1 && IsEnableTrushThrow(itemId))
                                    {
                                        *Pointer<uint16_t>(AddressOf(g_ShopMenu, gap024[0]).address) = 1;
                                        *Pointer<uint32_t>(AddressOf(g_ShopMenu, gap024[4]).address) = 0;
                                        w.shopHaveItems->itemId = 0;
                                    }
                                }
                            }
                            else
                            {
                                int cursor2 = shopMenu().cursor;
                                int bagTab2 = shopMenu().bagTab;
                                if (bagTab2 != 2)
                                {
                                    if (bagTab2 != 1)
                                    {
                                        if (!bagTab2)
                                            shopItemFlags2 = w.shopItemFlags;
                                    }
                                    else
                                        shopItemFlags2 = w.shopWeaponFlags;
                                }
                                else
                                    shopItemFlags2 = w.shopAttachFlags;
                                int n2 = *Pointer<uint32_t>(shopItemFlags2 + cursor2 * 4);
                                if (bagTab2 == 1 && source == 1)
                                {
                                    int itemId = shopHaveItems->itemId;
                                    if (itemId == 177 || itemId == 178)
                                    {
                                        ComMenuSePlay(2);
                                        goto L1;
                                    }
                                }
                                if (PersonalBoardItemGetorSwap(cursor2) != 1)
                                    ComMenuSePlay(2);
                                else
                                {
                                    w.shopHaveItems->source = n2;
                                    *Pointer<uint32_t>(shopItemFlags2 + cursor2 * 4) = source;
                                    Pointer<HaveItem> shopHaveItems2 = w.shopHaveItems;
                                    if (shopHaveItems2->itemId < 81)
                                    {
                                        InitAllHaveData();
                                        shopMenu().heldGoods = -1;
                                    }
                                    else
                                        shopHaveItems2->menuPart = cursor2;
                                    ComMenuSePlay(1);
                                }
                            }
                        }
                        else if (!personalBoardKey && CGamePad_Down(GamePad, 16))
                        {
                            shopMenu().keyHandled = 1;
                            if (w.shopHaveItems->itemId >= 81)
                            {
                                ComMenuSePlay(2);
                                return 0;
                            }
                            int boardNowPosItemExist = SearchBoardNowPosItemExist(shopMenu().bagTab, shopMenu().cursor);
                            int bagTab2 = shopMenu().bagTab;
                            if (bagTab2 != 1)
                            {
                                if (bagTab2 != 2)
                                {
                                    if (!bagTab2)
                                        shopItemFlags2 = w.shopItemFlags + (shopMenu().cursor << 2);
                                }
                                else
                                    shopItemFlags2 = w.shopAttachFlags + (shopMenu().cursor << 2);
                            }
                            else
                                shopItemFlags2 = w.shopWeaponFlags + (shopMenu().cursor << 2);
                            if (*Pointer<uint32_t>(shopItemFlags2) == 1)
                                ComMenuSePlay(2);
                            else
                            {
                                int isEnableCharge = IsEnableCharge(boardNowPosItemExist);
                                if (!isEnableCharge)
                                    SetItemShopTalkMode(4, 1);
                                else
                                {
                                    if (boardNowPosItemExist < 258 && boardNowPosItemExist >= 132)
                                    {
                                        Pointer<UseItemData> itemData(GetItemData(boardNowPosItemExist));
                                        if (itemData && (itemData->kind & 16 || w.shopHaveItems->itemId == 185))
                                        {
                                            isEnableCharge = 0;
                                            SetItemShopTalkMode(4, 1);
                                        }
                                    }
                                    if (boardNowPosItemExist >= 257)
                                    {
                                        if (shopMenu().cursor / 10 == IsDefaultWeapon(boardNowPosItemExist))
                                        {
                                            SetItemShopTalkMode(4, 1);
                                            isEnableCharge = 0;
                                        }
                                        if (boardNowPosItemExist == 268 && !GetMenuHebikiriFlag())
                                        {
                                            SetItemShopTalkMode(4, 1);
                                            isEnableCharge = 0;
                                        }
                                        int cursor2 = shopMenu().cursor;
                                        if (cursor2 % 10 == Pointer<CDngStatusData>(cursor2 / 10 + w.shopParty.address)->weaponSlots[0])
                                        {
                                            isEnableCharge = 0;
                                            SetItemShopTalkMode(5, 1);
                                        }
                                    }
                                }
                                int money = w.shopParty->money;
                                int calItemMoney = CalItemMoney(boardNowPosItemExist, 1);
                                if (boardNowPosItemExist >= 257)
                                {
                                    int cursor2 = shopMenu().cursor;
                                    int n2 = cursor2 % 10;
                                    calItemMoney += WeaponCalMoney(AddressOf(w.shopParty, charaWeapons[cursor2 / 10].weapons[n2]), 1);
                                }
                                if (calItemMoney <= 0)
                                    calItemMoney = 1;
                                if (money + calItemMoney >= 0x10000)
                                {
                                    SetItemShopTalkMode(22, 1);
                                    isEnableCharge = 0;
                                }
                                if (boardNowPosItemExist < 81)
                                    ComMenuSePlay(2);
                                else if (isEnableCharge)
                                {
                                    shopMenu().phase = 14;
                                    ComMenuSePlay(1);
                                }
                                else
                                    ComMenuSePlay(2);
                            }
                        }
                    L1:
                        if (personalBoardKey)
                        {
                            shopMenu().focus = 0;
                            int n2 = shopMenu().goodsFirstRow + (shopMenu().cursor / 5 - shopMenu().bagFirstRow);
                            shopMenu().cursor = n2 * 5 + 4;
                        }
                    }
                    if (!shopMenu().keyHandled && CGamePad_Down(GamePad, 32))
                    {
                        ComMenuSePlay(2);
                        Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
                        int itemId = shopHaveItems->itemId;
                        if (itemId < 81)
                        {
                            if (shopMenu().focus == 2)
                            {
                                commonMenuMes3().mesId = -1;
                                shopMenu().talkPhase = 1;
                                int buyItemFunc2 = CheckBuyItemFunc2();
                                if (buyItemFunc2 & 1)
                                    shopMenu().phase = 24;
                                if (buyItemFunc2 & 6)
                                {
                                    shopMenu().phase = 6;
                                    shopMenu().focus = 2;
                                }
                                if (buyItemFunc2 & 8)
                                    shopMenu().phase = 10;
                            }
                            else
                                shopMenu().focus = 2;
                        }
                        else
                        {
                            int source = shopHaveItems->source;
                            if (source != 2)
                            {
                                if (source == 1)
                                {
                                    int n2 = -1;
                                    for (int i = 0; turn(i < 30); i++)
                                    {
                                        if (!*Pointer<uint32_t>(w.shopFlags + i * 4))
                                        {
                                            n2 = i;
                                            break;
                                        }
                                    }
                                    if (n2 < 0)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        Pointer<ShopGood> shopGood(w.shopList.address + n2 * 252);
                                        memset(AddressOf(itemShopKey2Frame, shopData[0]), 0, 496);
                                        int whatIsKindofItem = WhatIsKindofItem(shopGood->item);
                                        if (whatIsKindofItem != 2)
                                        {
                                            if (whatIsKindofItem != 1)
                                            {
                                                if (!whatIsKindofItem)
                                                    itemShopKey2Frame->shopData[0] = shopGood->count;
                                            }
                                            else
                                                memcpy(AddressOf(itemShopKey2Frame, shopData[0]), AddressOf(shopGood, count), 248);
                                        }
                                        else
                                            memcpy(AddressOf(itemShopKey2Frame, shopData[0]), AddressOf(shopGood, count), 32);
                                        int whatIsKindofItem2 = WhatIsKindofItem(w.shopHaveItems->itemId);
                                        if (whatIsKindofItem2 != 2)
                                        {
                                            if (whatIsKindofItem2 != 1)
                                            {
                                                if (!whatIsKindofItem2)
                                                    itemShopKey2Frame->bagData[0] = w.shopHaveItems->count;
                                            }
                                            else
                                                memcpy(AddressOf(itemShopKey2Frame, bagData[0]), w.shopHaveWeapons, 248);
                                        }
                                        else
                                            memcpy(AddressOf(itemShopKey2Frame, bagData[0]), w.shopHaveAttach, 32);
                                        if (whatIsKindofItem != 2)
                                        {
                                            if (whatIsKindofItem != 1)
                                            {
                                                if (!whatIsKindofItem)
                                                    w.shopHaveItems->count = itemShopKey2Frame->shopData[0];
                                            }
                                            else
                                                memcpy(w.shopHaveWeapons, AddressOf(itemShopKey2Frame, shopData[0]), 248);
                                        }
                                        else
                                            memcpy(w.shopHaveAttach, AddressOf(itemShopKey2Frame, shopData[0]), 32);
                                        if (whatIsKindofItem2 != 2)
                                        {
                                            if (whatIsKindofItem2 != 1)
                                            {
                                                if (!whatIsKindofItem2)
                                                    shopGood->count = itemShopKey2Frame->bagData[0];
                                            }
                                            else
                                                memcpy(AddressOf(shopGood, count), AddressOf(itemShopKey2Frame, bagData[0]), 248);
                                        }
                                        else
                                            memcpy(AddressOf(shopGood, count), AddressOf(itemShopKey2Frame, bagData[0]), 32);
                                        MenuDataSwap3(w.shopHaveItems, w.shopFlags + (n2 << 2));
                                        MenuDataSwap2(AddressOf(w.shopHaveItems, itemId), shopGood);
                                    }
                                }
                            }
                            else
                            {
                                itemShopKey2Frame->swapKind = WhatIsKindofItem(itemId);
                                int swapKind = itemShopKey2Frame->swapKind;
                                if (swapKind != 2)
                                {
                                    if (swapKind != 1)
                                    {
                                        if (!swapKind)
                                            shopItemFlags = w.shopItemFlags;
                                    }
                                    else
                                        shopItemFlags = w.shopWeaponFlags;
                                }
                                else
                                    shopItemFlags = w.shopAttachFlags;
                                int boardSpace = GetBoardSpace(itemId, AddressOf(itemShopKey2Frame, swapKind));
                                int personalRetMax = PersonalRetMax(itemShopKey2Frame->swapKind);
                                if (boardSpace >= 0 && boardSpace < personalRetMax)
                                {
                                    int n2 = *Pointer<uint32_t>(shopItemFlags + boardSpace * 4);
                                    w.shopHaveItems->kind = itemShopKey2Frame->swapKind;
                                    w.shopHaveItems->fromSlot = boardSpace;
                                    int heldGoods = shopMenu().heldGoods;
                                    int itemId2 = w.shopHaveItems->itemId;
                                    PersonalBoardItemCancel();
                                    if (heldGoods >= 0)
                                    {
                                        int whoIsWeaponEquip = WhoIsWeaponEquip(itemId2);
                                        Pointer<CDngStatusData>(whoIsWeaponEquip + w.shopParty.address)->weaponSlots[0] = boardSpace % 10;
                                    }
                                    w.shopHaveItems->source = n2;
                                    *Pointer<uint32_t>(shopItemFlags + boardSpace * 4) = source;
                                }
                                else
                                    ComMenuSePlay(2);
                            }
                        }
                    }
                    else if (CGamePad_Down(GamePad, 128))
                    {
                        int bagTab2 = shopMenu().bagTab;
                        if (bagTab2 != 2)
                        {
                            if (!bagTab2)
                            {
                                int n2 = int(AddressOf(w.shopParty, packSize).address);
                                SeitonShopItemBoard(n2);
                                SetMenuTrushMark(n2);
                            }
                        }
                        else
                            SeitonShopAttachBoard(AddressOf(w.shopParty, attachStock[0]));
                        ComMenuSePlay(1);
                    }
                    if (cursor != shopMenu().cursor || bagTab != shopMenu().bagTab)
                        ComMenuSePlay(0);
                    int n2 = 0;
                    int attachVolumeForMsg = 0;
                    int weaponMsgNo2 = -1;
                    int itemId = w.shopHaveItems->itemId;
                    if (itemId >= 81)
                    {
                        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(itemId));
                        if (commonItemInfo)
                            n2 = commonItemInfo->message + 500;
                        attachVolumeForMsg = GetAttachVolumeForMsg(w.shopHaveAttach);
                        if (w.shopHaveItems->itemId == 90)
                            weaponMsgNo2 = GetWeaponMsgNo2(w.shopHaveAttach->weaponId);
                    }
                    int item = -1;
                    int cursor2 = shopMenu().cursor;
                    int focus2 = shopMenu().focus;
                    if (focus2 != 1)
                    {
                        if (focus2)
                        {
                            if (focus2 == 2)
                                n2 = 1203;
                        }
                        else
                        {
                            Pointer<ShopGood> shopGood(w.shopList.address + cursor2 * 252);
                            item = shopGood->item;
                            if (item >= 257)
                                attachVolumeForMsg = Pointer<WeaponHave>(int(AddressOf(shopGood, count).address))->level;
                            if (item >= 91 && item < 95)
                                attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(shopGood, count));
                            if (item == 90)
                            {
                                weaponMsgNo2 = GetWeaponMsgNo2(Pointer<AttachList>(cursor2 * 252 + w.shopList.address + 4)->weaponId);
                                attachVolumeForMsg = Pointer<AttachList>(cursor2 * 252 + w.shopList.address + 4)->weaponLevel;
                            }
                        }
                    }
                    else
                    {
                        int bagTab2 = shopMenu().bagTab;
                        if (bagTab2 != 2)
                        {
                            if (bagTab2 != 1)
                            {
                                if (!bagTab2)
                                    item = w.shopParty->items[cursor2];
                            }
                            else
                            {
                                int n3 = cursor2 % 10;
                                Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[cursor2 / 10].weapons[n3]);
                                item = weaponHave->weaponId;
                                attachVolumeForMsg = weaponHave->level;
                            }
                        }
                        else
                        {
                            Pointer<AttachList> attachList = AddressOf(w.shopParty, attachStock[cursor2]);
                            if (attachList)
                            {
                                item = attachList->itemId;
                                if (item > 0)
                                {
                                    attachVolumeForMsg = GetAttachVolumeForMsg(attachList);
                                    if (attachList->itemId == 90)
                                        weaponMsgNo2 = GetWeaponMsgNo2(attachList->weaponId);
                                }
                            }
                        }
                    }
                    if (item >= 81)
                    {
                        Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(item));
                        if (commonItemInfo)
                            n2 = commonItemInfo->message + 500;
                    }
                    if (commonMenuMes2().mesId != n2 || (weaponMsgNo2 > 0 && commonMenuMes2().textVars[0] != weaponMsgNo2 + 100) || commonMenuMes2().number != attachVolumeForMsg)
                    {
                        commonMenuMes2().numberSigned = 1;
                        commonMenuMes2().numberZero = 0;
                        commonMenuMes2().number = attachVolumeForMsg;
                        if (weaponMsgNo2 > 0)
                            commonMenuMes2().textVars[0] = weaponMsgNo2 + 100;
                        if (n2 < 501)
                            n2 = 0;
                        commonMenuMes2().mesId = -1;
                        ClsMes_MakeMesWin(CommonMenuMes2, n2);
                    }
                    break;
                }
                case 1:
                    shopMenu().fadeLevel += 8;
                    if (shopMenu().fadeLevel >= 128)
                        shopMenu().fadeLevel = 128;
                    if (shopMenu().phaseFrames >= 21 && shopMenu().texturesLoaded && shopMenu().fadeLevel >= 128)
                        shopMenu().phase = 0;
                    break;
                case 2:
                    shopMenu().fadeLevel -= 8;
                    if (shopMenu().fadeLevel <= 0)
                        shopMenu().fadeLevel = 0;
                    if (shopMenu().phaseFrames >= 27 && shopMenu().fadeLevel <= 0)
                        n = 1;
                    break;
                case 3:
                    if (CGamePad_Down(GamePad, 61536))
                    {
                        shopMenu().phase = 0;
                        commonMenuMes3().endCursor = 0;
                    }
                    break;
                case 4:
                case 5:
                    if (CGamePad_Down(GamePad, 96))
                    {
                        shopMenu().phase = 0;
                        int itemId = w.shopHaveItems->itemId;
                        int boardSpace = GetBoardSpace(itemId, AddressOf(itemShopKey2Frame, sellKind));
                        if (boardSpace < 0)
                            ComMenuSePlay(2);
                        else
                        {
                            Pointer<CDngStatusData> shopParty = w.shopParty;
                            int sellKind = itemShopKey2Frame->sellKind;
                            if (sellKind == 2)
                            {
                                memcpy(AddressOf(shopParty, attachStock[boardSpace]), w.shopHaveAttach, 32);
                                shopParty->attachStock[boardSpace].itemId = itemId;
                            }
                            else if (sellKind != 1)
                            {
                                if (!sellKind)
                                {
                                    shopParty->items[boardSpace] = itemId;
                                    shopParty->itemCounts[boardSpace] = uint16_t(w.shopHaveItems->count);
                                }
                            }
                            else
                            {
                                int n2 = boardSpace / 10;
                                int n3 = boardSpace % 10;
                                memcpy(AddressOf(shopParty, charaWeapons[n2].weapons[n3]), w.shopHaveWeapons, 248);
                                shopParty->charaWeapons[n2].weapons[n3].weaponId = itemId;
                                if (shopMenu().heldGoods >= 0)
                                {
                                    Pointer<CDngStatusData>(n2 + w.shopParty.address)->weaponSlots[0] = n3;
                                    shopMenu().heldGoods = -1;
                                }
                            }
                            InitAllHaveData();
                            ComMenuSePlay(2);
                        }
                    }
                    break;
                case 6:
                case 10:
                    commonMenuMes3().endCursor = 1;
                    if (CGamePad_Down(GamePad, 64))
                    {
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(1);
                        commonMenuMes3().endCursor = 0;
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        ComMenuSePlay(2);
                        commonMenuMes3().endCursor = 0;
                        SetItemShopTalkMode(0, 0);
                        ShopCancelGoodReturn2();
                    }
                    break;
                case 7:
                case 8:
                case 15:
                case 17:
                case 18:
                case 19:
                    break;
                case 9:
                case 11:
                case 16:
                case 20:
                case 21:
                case 22:
                case 23:
                    commonMenuMes3().endCursor = 1;
                    if (CGamePad_Down(GamePad, 96))
                    {
                        ComMenuSePlay(2);
                        SetItemShopTalkMode(0, 0);
                        commonMenuMes3().endCursor = 0;
                    }
                    break;
                case 12:
                    if (CGamePad_Down(GamePad, 64))
                    {
                        SetItemShopTalkMode(20, 1);
                        IncludeBuyItem2();
                        ComMenuSePlay(154);
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(2);
                    }
                    break;
                case 13:
                    if (commonMenuMes1().mesId != 1204)
                        ClsMes_MakeMesWin(CommonMenuMes1, 1204);
                    if (CGamePad_Down(GamePad, 80))
                    {
                        int item = Pointer<ShopGood>(w.shopList.address + shopMenu().cursor * 252)->item;
                        if (shopDataMove().boardSlot >= 0)
                        {
                            ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 1);
                            shopDataMove().half02 = -1;
                            shopDataMove().destSlot = -1;
                            shopDataMove().boardSlot = -1;
                            shopDataMove().item = -1;
                            shopDataMove().y = 0.0f;
                            shopDataMove().x = 0.0f;
                            memset(AddressOf(g_ShopDataMove, gap012[2]), 0, 248);
                        }
                        int calItemMoney = CalItemMoney(item, 0);
                        itemShopKey2Frame->buyKind = WhatIsKindofItem(item);
                        int boardSpace = GetBoardSpace(item, AddressOf(itemShopKey2Frame, buyKind));
                        int bagFirstRow = shopMenu().bagFirstRow;
                        int n2 = boardSpace - bagFirstRow * 5;
                        int buyKind = itemShopKey2Frame->buyKind;
                        if (buyKind != 2)
                        {
                            if (buyKind != 1)
                            {
                                if (!buyKind)
                                {
                                    itemShopKey2Frame->iconData[0] = Pointer<ShopGood>(shopMenu().cursor * 252 + w.shopList.address)->count;
                                    shopItemFlags = w.shopItemFlags;
                                }
                            }
                            else
                            {
                                int cursor = shopMenu().cursor;
                                memcpy(AddressOf(itemShopKey2Frame, iconData[0]), w.shopList.address + cursor * 252 + 4, 248);
                                shopItemFlags = w.shopWeaponFlags;
                            }
                        }
                        else
                        {
                            int cursor = shopMenu().cursor;
                            memcpy(AddressOf(itemShopKey2Frame, iconData[0]), w.shopList.address + cursor * 252 + 4, 32);
                            shopItemFlags = w.shopAttachFlags;
                        }
                        shopMenu().bagTab = itemShopKey2Frame->buyKind;
                        int cursor = shopMenu().cursor;
                        int n3 = cursor / 5 - shopMenu().goodsFirstRow;
                        int n4 = cursor % 5;
                        ShopIconMove_IconMoveTarSet(g_ShopDataMove, boardSpace, n2, item, AddressOf(itemShopKey2Frame, iconData[0]), Float(n4 * 40 + 52), Float(n3 * 40 + 148), 0);
                        if (n2 < 0 || n2 >= 20)
                        {
                            ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 1);
                            shopDataMove().half02 = -1;
                            shopDataMove().destSlot = -1;
                            shopDataMove().boardSlot = -1;
                            shopDataMove().item = -1;
                            shopDataMove().y = 0.0f;
                            shopDataMove().x = 0.0f;
                            memset(AddressOf(g_ShopDataMove, gap012[2]), 0, 248);
                        }
                        *Pointer<uint32_t>(shopItemFlags + boardSpace * 4) = 2;
                        PersonalBoardLimmitCheck();
                        ShopSpecialFunc();
                        Pointer<CDngStatusData> shopParty = w.shopParty;
                        int money = shopParty->money;
                        if (money - calItemMoney >= 65535)
                            shopParty->money = 65535;
                        else
                            shopParty->money = money + (0 - calItemMoney);
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(154);
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(2);
                    }
                    break;
                case 14:
                    if (CGamePad_Down(GamePad, 80))
                    {
                        int cursor = int16_t(uint16_t(shopMenu().cursor));
                        int bagTab = shopMenu().bagTab;
                        int items = 0;
                        Pointer<WeaponHave> weaponHave;
                        if (bagTab != 1)
                        {
                            if (bagTab != 2)
                            {
                                if (!bagTab)
                                {
                                    int n2 = (int16_t(cursor) << 1) + (w.shopParty.address + 17248);
                                    items = Element(CDngStatusData, items, uint32_t(n2 + 14));
                                    Element(CDngStatusData, items, uint32_t(n2 + 14)) = -1;
                                    Element(CDngStatusData, itemCounts, uint32_t(n2 + 220)) = 0;
                                    shopItemFlags = w.shopItemFlags;
                                }
                            }
                            else
                            {
                                Pointer<AttachList> attachList = AddressOf(w.shopParty, attachStock[int16_t(cursor)]);
                                items = attachList->itemId;
                                memset(attachList, 0, 32);
                                shopItemFlags = w.shopAttachFlags;
                            }
                        }
                        else
                        {
                            int n2 = int16_t(cursor);
                            int n3 = n2 % 10;
                            weaponHave = AddressOf(w.shopParty, charaWeapons[n2 / 10].weapons[n3]);
                            items = weaponHave->weaponId;
                            shopItemFlags = w.shopWeaponFlags;
                        }
                        int calItemMoney = CalItemMoney(items, 1);
                        if (items >= 257)
                        {
                            calItemMoney += WeaponCalMoney(weaponHave, 1);
                            memset(weaponHave, 0, 248);
                        }
                        Pointer<CDngStatusData> shopParty = w.shopParty;
                        int n2 = shopParty->money + calItemMoney;
                        if (n2 >= 65535)
                            shopParty->money = 65535;
                        else
                            shopParty->money = n2;
                        *Pointer<uint32_t>(shopItemFlags + (int16_t(cursor) << 2)) = 0;
                        shopMenu().phase = 0;
                        ComMenuSePlay(154);
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        shopMenu().phase = 0;
                        ComMenuSePlay(2);
                    }
                    break;
                case 24:
                    commonMenuMes3().endCursor = 1;
                    if (CGamePad_Down(GamePad, 64))
                    {
                        SetItemShopTalkMode(0, 0);
                        commonMenuMes3().endCursor = 0;
                        ComMenuSePlay(1);
                    }
                    else if (CGamePad_Down(GamePad, 32))
                    {
                        SetItemShopTalkMode(25, 1);
                        commonMenuMes3().endCursor = 0;
                        ComMenuSePlay(1);
                    }
                    break;
                default:
                    commonMenuMes3().endCursor = 1;
                    if (CGamePad_Down(GamePad, 96))
                    {
                        shopMenu().phase = 2;
                        shopMenu().phaseFrames = 0;
                        commonMenuMes3().endCursor = 0;
                        ComMenuSePlay(2);
                    }
                    break;
                }
            }
        }
        return n;
    }

    // GetItemShopList(int): a leaf (no calls).
    DC_FUNCTION(0x1e68d0, "GetItemShopList__Fi", int, GetItemShopList, (int a0))
    {
        return (ItemShopList2 + a0 * 40).address;
    }

    // InitShopItemListData(SHOP_ITEMLIST *): it calls memset.
    DC_FUNCTION(0x1e68f0, "InitShopItemListData__FP13SHOP_ITEMLIST", void, InitShopItemListData, (Pointer<ShopListItem> a0))
    {
        if (!a0)
            return;
        a0->itemId = 0;
        memset(AddressOf(a0, gap002[2]), 0, 248);
    }

    // ShopIconMove::IconMoveTarSet(int, int, int, MENU_ITEMDATA *, float, float, int): it calls memcpy.
    DC_FUNCTION(0x1e6930, "IconMoveTarSet__12ShopIconMoveFiiiP13MENU_ITEMDATAffi", void, ShopIconMove_IconMoveTarSet, (Pointer<ShopIconMove> self, int a1, int a2, int a3, int a4, Float a5, Float a6, int a7))
    {
        self->toBag = a7;
        self->item = a3;
        self->slot = a1;
        self->cell = a2;
        memcpy(AddressOf(self, data), a4, 248);
        self->x = a5;
        self->y = a6;
    }

    // ShopIconMove::IconAutoMoveDraw(): it calls WhatIsKindofItem, fptosi, DrawIconParts.
    DC_FUNCTION(0x1e6e00, "IconAutoMoveDraw__12ShopIconMoveFv", void, ShopIconMove_IconAutoMoveDraw, (Pointer<ShopIconMove> self))
    {
        int item = self->item;
        if (item < 81)
            return;
        int whatIsKindofItem = WhatIsKindofItem(item);
        if (shopMenu().bagTab != whatIsKindofItem)
            return;
        int level = 0;
        int item2 = self->item;
        if (item2 == 90)
            level = self->data.level;
        if (item2 >= 91 && item2 < 95)
            level = Element(AttachList, values, item2 * 2 + self.address - 154);
        int fptosi2 = fptosi(self->x);
        DrawIconParts(item2, fptosi2, fptosi(self->y), 0, 640, 128, level);
    }

    // GetItemMoney(int, int): a leaf (no calls).
    DC_FUNCTION(0x1e6ef0, "GetItemMoney__Fii", int, GetItemMoney, (int a0, int a1))
    {
        if (a1)
            return int16_t(*Pointer<uint16_t>(a0 * 4 + 0x291a3e));
        return int16_t(*Pointer<uint16_t>(a0 * 4 + AddressOf(ext_func_info_3 + 51, no).address));
    }

    // ShopPolySetInit(int, int): it calls CCharacter::SetPosition, CCharacter::SetScale, CCharacter::SetRotation.
    DC_FUNCTION(0x1e7080, "ShopPolySetInit__Fii", void, ShopPolySetInit, (int a0, int a1))
    {
        Frame<0x430> frame;
        Pointer<uint32_t> values(frame + 0x10);
        Pointer<uint32_t> values2(frame + 0x1c0);
        Pointer<FVector> vector(frame + 0x400);
        Pointer<FVector> vector2(frame + 0x410);
        Pointer<FVector> vector3(frame + 0x420);
        copyBlock(values, 0x2922f0, 432, 16);
        copyBlock(values2, 0x2924a0, 576, 32);
        vector->x.bits = *Pointer<uint32_t>(a1 * 12 + (a0 * 216 + (frame + 0)) + 16);
        vector->y.bits = *Pointer<uint32_t>(a1 * 12 + (a0 * 216 + (frame + 0)) + 20);
        vector->z = 1.0f;
        vector->w = 0.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                CCharacter_SetPosition(MenuCharaFrame, vector);
                CCharacter_SetScale(MenuCharaFrame, vector2);
                CCharacter_SetRotation(MenuCharaFrame, vector3);
                return;
            }
            loopTurned();
            values2[i + 148] = *Pointer<uint32_t>(a1 * 12 + (a0 * 216 + (frame + 0)) + 24);
            values2[i + 152] = *Pointer<uint32_t>(i * 4 + (a1 * 16 + (a0 * 288 + (frame + 0))) + 448);
            i++;
        }
    }

    // SetItemShopTalkMode(int, int): a leaf (no calls).
    DC_FUNCTION(0x1e71d0, "SetItemShopTalkMode__Fii", void, SetItemShopTalkMode, (int a0, int a1))
    {
        if (a0 >= 0)
            shopMenu().phase = a0;
        if (a1 >= 0)
            shopMenu().talkPhase = a1;
        if (shopMenu().talkPhase != 1)
            return;
        commonMenuMes3().mesId = -1;
        shopMenu().messageNo = -1;
    }

    // ShopIconDraw(short *, unsigned char *, int, int, int, int, int, int): it calls DrawIconParts.
    DC_FUNCTION(0x1e7220, "ShopIconDraw__FPsPUciiiiii", void, ShopIconDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        uint32_t n = a7;
        int i = a3;
        int i2 = a4;
        for (int i3 = 0; turn(i3 < a2); i3++)
        {
            DrawIconParts(int16_t(*Pointer<uint16_t>(a0 + i3 * 2)), i, i2, a5, a6, n, *Pointer<uint8_t>(a1 + i3));
            i += 40;
            if (i3 % 5 == 4)
            {
                i = a3;
                i2 += 40;
            }
        }
    }

    // ShopCurDraw(int, int, int, int, int, int, int): it calls fptosi, DrawMenuWaku, DrawMenuVibeItem,
    // DrawMenuObjectVibe.
    DC_FUNCTION(0x1e74d0, "ShopCurDraw__Fiiiiiii", void, ShopCurDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        World &w = world();
        int n = (a5 << 5) + 64;
        int n2 = 38;
        Float f2 = 0;
        Float f3 = 0;
        int n3 = 0;
        int n4 = 0;
        if (a4 != 1)
        {
            if (!a4)
            {
                int n5 = a2 % 5;
                f2 = Float(a0 + n5 * 40);
                int n6 = a2 / 5 - a3;
                if (n6 < 0)
                    n6 = 0;
                if (n6 >= 4)
                    n6 = 3;
                f3 = Float(a1 + n6 * 40);
                if (shopMenu().sideColumn == 2)
                {
                    f2 = Float(a0 + 210);
                    f3 = Float(a1 + 140);
                }
                n3 = fptosi(f2) + 30;
                n4 = fptosi(f3) - 10;
            }
        }
        else
        {
            f2 = Float(a0 + 144);
            f3 = Float(a1 + 158);
            n3 = fptosi(f2) + 30;
            n4 = fptosi(f3) - 10;
            n2 = 100;
        }
        DrawMenuWaku(Float(n3), Float(n4), n2, 38, 0, w.stayTexture, a6);
        if (a5)
        {
            f2 += 34.0f;
            f3 += 20.0f;
        }
        Float cursorX = shopMenu().cursorX;
        shopMenu().cursorX = cursorX + (f2 - cursorX) / 4.0f;
        Float cursorY = shopMenu().cursorY;
        shopMenu().cursorY = cursorY + (f3 - cursorY) / 4.0f;
        if (a5 == 2)
        {
            int fptosi2 = fptosi(shopMenu().cursorX);
            DrawMenuVibeItem(fptosi2, fptosi(shopMenu().cursorY), 0, -14, a6);
        }
        int fptosi2 = fptosi(shopMenu().cursorX);
        DrawMenuObjectVibe(fptosi2, fptosi(shopMenu().cursorY), 1, n);
        w.cursorVibeCnt++;
        if (w.cursorVibeCnt < 0x202fbf00)
            return;
        w.cursorVibeCnt = 0;
    }

    // ShopFadeoutDraw(): it calls FrameImageDraw.
    DC_FUNCTION(0x1e7ea0, "ShopFadeoutDraw__Fv", void, ShopFadeoutDraw, ())
    {
        int n = 0;
        int phase = shopMenu().phase;
        if (phase != 2)
        {
            if (phase == 1)
            {
                int phaseFrames = shopMenu().phaseFrames;
                n = 128 - phaseFrames * 3;
            }
        }
        else
        {
            int phaseFrames = shopMenu().phaseFrames;
            n = phaseFrames * 3 + 64;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        FrameImageDraw(64, n);
        int phase2 = shopMenu().phase;
        if (phase2 == 25 || !phase2)
        {
            shopMenu().phaseFrames = 0;
            return;
        }
        if (!shopMenu().texturesLoaded)
            return;
        shopMenu().phaseFrames++;
    }

    // ShopPersonReadStart(int, int): it calls ItemShopGetPacFileName, MenuCalcBufAlignment, StartReadBG, LoadFileBG,
    // ReadBG.
    DC_FUNCTION(0x1e7fa0, "ShopPersonReadStart__Fii", void, ShopPersonReadStart, (int a0, int a1))
    {
        Frame<0x70> frame;
        Pointer<char> text(frame + 0x20);
        Pointer<uint8_t> bytes(frame + 0x6c);
        ItemShopGetPacFileName(a0, a1, text);
        int menuCalcBufAlignment = MenuCalcBufAlignment(shopCashBuffer().base + (shopCashBuffer().used << 4));
        StartReadBG();
        if (!LoadFileBG(text, menuCalcBufAlignment, bytes))
            return;
        ReadBG();
        shopMenu().keeperState = 0;
    }

    // ShopPersonBuild(int, int): it calls ReadBGSync, ItemShopGetImgFileName, GetReadBGFile, GetPackFile,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX, CCharacter::Initialize,
    // CCharacter::LoadPackData and others.
    DC_FUNCTION(0x1e8040, "ShopPersonBuild__Fii", int, ShopPersonBuild, (int a0, int a1))
    {
        Frame<0xe0> frame;
        Pointer<ShopPersonBuildFrame> shopPersonBuildFrame(frame + 0x0);
        Pointer<char> text(frame + 0x50);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x90);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x9c);
        Pointer<FVector> vector(frame + 0xc0);
        if (!shopMenu().keeperState && ReadBGSync())
            return 0;
        ItemShopGetImgFileName(a0, a1, text);
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int data = readBGFile->data;
        int n = data + (((readBGFile->size >> 4) + 1) << 4);
        copyBlock(textureFileEntry, 0x292710, 36, 16);
        int keeperBlock = shopMenu().keeperBlock;
        textureFileEntry->slot = keeperBlock;
        textureFileEntry2->slot = keeperBlock;
        textureFileEntry2->name = GetPackFile2(data, text, AddressOf(shopPersonBuildFrame, buffer2Size));
        CTextureManager_DeleteTextureBlock(TexManager, shopMenu().keeperBlock);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        shopPersonBuildFrame->buffer2Size = edMenuBuffer().size - shopCashBuffer().size;
        int buffer2Size = shopPersonBuildFrame->buffer2Size;
        shopCashBuffer2().base = n;
        shopCashBuffer2().size = buffer2Size;
        shopCashBuffer2().used = 0;
        CCharacter_Initialize(MenuCharaFrame);
        CCharacter_LoadPackData2(MenuCharaFrame, data, 0x29d210 /* "info.cfg" */, ShopCashBuffer2, ShopCashBuffer2, 0);
        copyBytes(vector, 0x292740, 16);
        CCharacter_SetPosition(MenuCharaFrame, vector);
        ShopPolySetInit(a0, a1);
        if (!menuCharaFrame().rootFrame)
        {
            printf(0x29d220 /* "Frame is NULL\n" */);
            return 0;
        }
        shopMenu().keeperMotion = 3;
        menuCharaFrame().motionNo = shopMenu().keeperMotion;
        menuCharaFrame().motionFlags = 0;
        menuCharaFrame().motionOverride = -1.0f;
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
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        copyBytes(vector, 0x292750, 32);
        CCamera_SetRef(MenuCamera, vector);
        CCamera_SetPos(MenuCamera, vector2);
        ShopMasterVectorSet(0);
        CCharacter_Step(MenuCharaFrame);
        int keeperFrames = shopMenu().keeperFrames;
        if (keeperFrames < 4)
        {
            shopMenu().keeperFrames = keeperFrames + 1;
            return;
        }
        CCharacter_Draw(MenuCharaFrame);
    }

    // ShopPersonDraw(int): it calls MenuTextureReload, MenuPolygonDraw.
    DC_FUNCTION(0x1e8370, "ShopPersonDraw__Fi", void, ShopPersonDraw, (int a0))
    {
        MenuTextureReload(shopMenu().keeperBlock);
        MenuPolygonDraw(128, 0x1e82b0);
    }

    // ShopMasterVectorSet(int): it calls CCamera::GetPos, sceVu0CopyVector, CObject::GetRotation, sceVu0SubVector,
    // atan2f, AngleInterpolate, CCharacter::SetRotation.
    DC_FUNCTION(0x1e83b0, "ShopMasterVectorSet__Fi", void, ShopMasterVectorSet, (int a0))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x20);
        Pointer<FVector> vector2(frame + 0x30);
        Pointer<FVector> vector3(frame + 0x40);
        Pointer<FVector> vector4(frame + 0x50);
        if (a0 != 1 && !a0)
            CCamera_GetPos(MenuCamera, vector);
        sceVu0CopyVector(vector2, AddressOf(MenuCharaFrame, posX));
        CObject_GetRotation2(MenuCharaFrame, vector3);
        sceVu0SubVector(vector4, vector2, vector);
        Float atan2f2 = atan2f(-vector4->x, -vector4->z);
        vector3->y = AngleInterpolate(vector3->y, atan2f2, 0.1f, 0);
        CCharacter_SetRotation(MenuCharaFrame, vector3);
    }

    // ChargeShopLimmitCheck(): a leaf (no calls).
    DC_FUNCTION(0x1e8620, "ChargeShopLimmitCheck__Fv", void, ChargeShopLimmitCheck, ())
    {
        int n = int16_t(ChargeShopMax[int(shopMenu().bagTab)]);
        int goodsFirstRow = shopMenu().goodsFirstRow;
        int n2 = n / 5;
        int n3 = n2 - 4;
        if (n3 < 0)
            n3 = 0;
        if (n - 1 >= shopMenu().cursor || shopMenu().focus)
        {
            if (n3 >= goodsFirstRow)
                return;
            int goodsFirstRow2;
            for (;;)
            {
                goodsFirstRow2 = shopMenu().goodsFirstRow;
                if (n3 >= goodsFirstRow2)
                    break;
                loopTurned();
                shopMenu().goodsFirstRow--;
            }
            shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40);
            int goodsFirstRow3 = shopMenu().goodsFirstRow;
            Float f2;
            if (goodsFirstRow3 >= 0)
                f2 = Float(goodsFirstRow3);
            else
            {
                Float f3 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
                f2 = f3 + f3;
            }
            shopMenu().scrollBarPos = 142.0f + 114.0f * f2 / Float(n2);
            return;
        }
        int cursor;
        for (;;)
        {
            cursor = shopMenu().cursor;
            if (cursor < n)
                break;
            loopTurned();
            shopMenu().cursor -= 5;
        }
        shopMenu().goodsFirstRow = cursor / 5 - 3;
        if (shopMenu().goodsFirstRow < 0)
            shopMenu().goodsFirstRow = 0;
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40);
        if (n2 <= 0)
            n2 = 4;
        int goodsFirstRow3 = shopMenu().goodsFirstRow;
        Float f2;
        if (goodsFirstRow3 >= 0)
            f2 = Float(goodsFirstRow3);
        else
        {
            Float f3 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
            f2 = f3 + f3;
        }
        shopMenu().scrollBarPos = 142.0f + 114.0f * f2 / Float(n2);
    }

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
    DC_FUNCTION(0x1eb310, "WeaponCalMoney__FP11WEAPON_HAVEi", int, WeaponCalMoney, (Pointer<WeaponHave> a0, int a1))
    {
        if (!a0)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            if (int(AddressOf(a0, attach[i2]).address))
            {
                int itemId = a0->attach[i2].itemId;
                if (itemId >= 81)
                    i += CalItemMoney(itemId, a1);
            }
        }
        return i;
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
        int n = a0 * 2000;
        int n2 = a1 * 5;
        int n3 = n2 * 20;
        int n4 = n + 2000 + n3;
        int phase = shopMenu().phase;
        if (!phase)
        {
            int focus = shopMenu().focus;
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
        if (shopMenu().keeperState != 2)
            return;
        int keeperMotion = shopMenu().keeperMotion;
        int talkPhase = shopMenu().talkPhase;
        if (talkPhase == 1)
        {
            if (shopMenu().phase)
                keeperMotion = 3;
            else if (CGamePad_AllOn(GamePad))
            {
                shopMenu().talkPhase = 0;
                shopMenu().idleFrames = 0;
                keeperMotion = 0;
            }
        }
        else if (!talkPhase)
        {
            keeperMotion = 0;
            if (CGamePad_AllOn(GamePad))
                shopMenu().idleFrames = 0;
            else
            {
                shopMenu().idleFrames++;
                if (shopMenu().idleFrames >= 320)
                {
                    shopMenu().talkPhase = 1;
                    keeperMotion = 3;
                }
            }
        }
        if (shopMenu().talkPhase == 1)
        {
            int nowMasterMsgNo2 = GetNowMasterMsgNo2(a0, shopMenu().shopId);
            if (shopMenu().messageNo != nowMasterMsgNo2 || CGamePad_Down(GamePad, 96))
            {
                shopMenu().messageNo = nowMasterMsgNo2;
                commonMenuMes3().mesId = -1;
                ClsMes_MakeMesWin(CommonMenuMes3, shopMenu().messageNo);
                keeperMotion = 3;
            }
            int phase = shopMenu().phase;
            if (phase != 1 && phase != 2 && shopMenu().keeperState)
            {
                SetShopTalkMsgPos();
                commonMenuMes3().tailOn = 1;
                commonMenuMes3().anchorMode = 8;
                ClsMes_Step(CommonMenuMes3);
                if (shopMenu().keeperFrames >= 4)
                    ClsMes_DrawMesWin(CommonMenuMes3);
                setbilinear(0);
            }
        }
        int state = ClsMes_State(CommonMenuMes3);
        if (state != 2 && state != 1)
        {
            if (state == 4 || !state)
                keeperMotion = 0;
        }
        else
            keeperMotion = 3;
        if (shopMenu().keeperMotion == keeperMotion)
            return;
        shopMenu().keeperMotion = keeperMotion;
        menuCharaFrame().motionNo = shopMenu().keeperMotion;
        menuCharaFrame().motionFlags = 0;
        menuCharaFrame().motionOverride = -1.0f;
    }

    // SetShopTalkMsgPos(): it calls sceVu0CopyVector, CObject::GetScale, MGRotTransPers2D, ClsMes::AutoSet.
    DC_FUNCTION(0x1ed9c0, "SetShopTalkMsgPos__Fv", void, SetShopTalkMsgPos, ())
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<IntPoint> intPoint(frame + 0x20);
        Pointer<IntPoint> intPoint2(frame + 0x38);
        Pointer<FVector> vector2(frame + 0x40);
        sceVu0CopyVector(vector, AddressOf(MenuCharaFrame, posX));
        CObject_GetScale(MenuCharaFrame, vector2);
        vector->x -= 2.0f;
        vector->y += 0.85f * menuCharaFrame().shopTalkScale;
        vector->w = 1.0f;
        MGRotTransPers2D(intPoint, vector, 0);
        *intPoint2 = {intPoint->x, intPoint->y};
        ClsMes_AutoSet(CommonMenuMes3, intPoint2);
    }

    // ItemShopGetPacFileName(int, int, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x1eda80, "ItemShopGetPacFileName__FiiPc", void, ItemShopGetPacFileName, (int a0, int a1, int a2))
    {
        Frame<0x110> frame;
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<uint8_t> bytes(frame + 0xb0);
        Pointer<uint8_t> bytes2(frame + 0xd0);
        copyBlock(values, 0x292850, 144, 16);
        strcpy(bytes, *Pointer<uint32_t>(a1 * 4 + (a0 * 72 + (frame + 0)) + 32));
        strcat(bytes, 0x29d2d8 /* "a.pac" */);
        int i = 0x2928e0 /* "commenu/shopchara/" */;
        int i2 = bytes2.address;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
            if (i3 <= 0)
            {
                strcat(bytes2, bytes);
                strcpy(a2, bytes2);
                return;
            }
        } while (turn(true));
    }

    // ItemShopGetImgFileName(int, int, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x1edb60, "ItemShopGetImgFileName__FiiPc", void, ItemShopGetImgFileName, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        Pointer<uint32_t> values(frame + 0x20);
        int i = 0x292920;
        int i2 = values.address;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
            if (i3 <= 0)
            {
                strcpy(a2, *Pointer<uint32_t>(a1 * 4 + (a0 * 72 + (frame + 0)) + 32));
                strcat(a2, 0x29d368 /* "01.img" */);
                return;
            }
        } while (turn(true));
    }
}
