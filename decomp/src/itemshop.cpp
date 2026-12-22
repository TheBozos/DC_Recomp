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
        w.shopFlags = Pointer<int>(CDataAlloc2_1_Alloc(ShopCashBuffer, 120));
        w.shopItemFlags = CDataAlloc2_1_Alloc(ShopCashBuffer, 400);
        w.shopWeaponFlags = Pointer<int>(CDataAlloc2_1_Alloc(ShopCashBuffer, 240));
        w.shopAttachFlags = Pointer<int>(CDataAlloc2_1_Alloc(ShopCashBuffer, 160));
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
        Pointer<CDngStatusData> shopParty = w.shopParty;
        for (int count2 = 0; turn(count2 < 100); count2++)
        {
            if (*Pointer<uint32_t>(w.shopItemFlags + count2 * 4) == 1)
            {
                i++;
                w.itemShopHeld[i].item = uint16_t(AddressOf(shopParty, packSize).as<ItemPack>()->items[count2]);
                w.itemShopHeld[i].count = AddressOf(shopParty, packSize).as<ItemPack>()->counts[count2];
                AddressOf(shopParty, packSize).as<ItemPack>()->items[count2] = 0;
                AddressOf(shopParty, packSize).as<ItemPack>()->counts[count2] = 0;
                *Pointer<uint32_t>(w.shopItemFlags + count2 * 4) = 0;
            }
        }
        for (int i2 = 0; turn(i2 < 60); i2++)
        {
            if (w.shopWeaponFlags[i2] == 1)
            {
                Pointer<CDngStatusData> shopParty2 = w.shopParty;
                int charaWeapon = i2 / 10;
                int weapon = i2 % 10;
                int weaponId = shopParty2->charaWeapons[charaWeapon].weapons[weapon].weaponId;
                if (weaponId >= 257)
                {
                    i++;
                    Pointer<ShopGood> itemShopHeld = w.itemShopHeld;
                    itemShopHeld[i].item = weaponId;
                    memcpy(AddressOf(itemShopHeld + i, count), AddressOf(shopParty2, charaWeapons[charaWeapon].weapons[weapon]), 248);
                    InitHaveWep(AddressOf(shopParty2, charaWeapons[charaWeapon].weapons[weapon]));
                    w.shopWeaponFlags[i2] = 0;
                }
            }
        }
        for (int i2 = 0; turn(i2 < 40); i2++)
        {
            if (w.shopAttachFlags[i2] == 1 && int(AddressOf(shopParty, attachStock[0]).address))
            {
                i++;
                Pointer<ShopGood> itemShopHeld = w.itemShopHeld;
                itemShopHeld[i].item = uint16_t(shopParty->attachStock[i2].itemId);
                memcpy(AddressOf(itemShopHeld + i, count), AddressOf(shopParty, attachStock[i2]), 32);
                InitHaveAttach(AddressOf(shopParty, attachStock[i2]));
                w.shopAttachFlags[i2] = 0;
            }
        }
        Pointer<int> shopItemFlags;
        for (int i2 = 0; turn(i2 < 30); i2++)
        {
            if (w.shopFlags[i2] == 2)
            {
                int item = w.shopList[i2].item;
                if (item >= 81)
                {
                    int boardSpace = GetBoardSpace(item, AddressOf(shopCancelGoodReturn2Frame, boardKind));
                    if (boardSpace >= 0)
                    {
                        switch (shopCancelGoodReturn2Frame->boardKind)
                        {
                        case 0:
                            AddressOf(shopParty, packSize).as<ItemPack>()->items[boardSpace] = item;
                            AddressOf(shopParty, packSize).as<ItemPack>()->counts[boardSpace] = w.shopList[i2].count;
                            shopItemFlags = Pointer<int>(w.shopItemFlags);
                            break;
                        case 1:
                        {
                            Pointer<CDngStatusData> shopParty2 = w.shopParty;
                            int charaWeapon = boardSpace / 10;
                            int weapon = boardSpace % 10;
                            memcpy(AddressOf(shopParty2, charaWeapons[charaWeapon].weapons[weapon]), AddressOf(w.shopList + i2, count), 248);
                            shopParty2->charaWeapons[charaWeapon].weapons[weapon].weaponId = item;
                            shopItemFlags = w.shopWeaponFlags;
                            break;
                        }
                        case 2:
                            memcpy(AddressOf(shopParty, attachStock[boardSpace]), AddressOf(w.shopList + i2, count), 32);
                            shopParty->attachStock[boardSpace].itemId = item;
                            shopItemFlags = w.shopAttachFlags;
                            break;
                        }
                        shopItemFlags[boardSpace] = 2;
                        memset(w.shopList + i2, 0, 252);
                        w.shopFlags[i2] = 0;
                    }
                }
            }
        }
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 30); i3++)
        {
            if (w.shopList[i3].item < 81)
            {
                if (i < i2)
                    return;
                w.shopFlags[i3] = 1;
                memcpy(w.shopList + i3, w.itemShopHeld + i2, 252);
                w.shopList[i3].item = uint16_t(w.itemShopHeld[i2].item);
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
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        values[3] = GetPackFile2(readBGFile->data, 0x29d190 /* "itemshop.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, shopMenu().townBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        w.shopTexture = CTextureManager_GetTexture2(TexManager, 0x29d1a0 /* "shopbrd" */, shopMenu().townBlock).address;
        w.perBrdTexture = CTextureManager_GetTexture2(TexManager, 0x29d1a8 /* "perbrd" */, shopMenu().townBlock);
        w.weaponIconTexture = CTextureManager_GetTexture2(TexManager, 0x29d1b0 /* "wepicon" */, shopMenu().townBlock);
        w.itemIconTexture = CTextureManager_GetTexture2(TexManager, 0x29d1b8 /* "itemicon" */, shopMenu().townBlock);
        shopMenu().texturesLoaded = 1;
        int packFile = GetPackFile2(readBGFile->data, 0x29d1c8 /* "itemshop.bin" */, 0);
        int packFile2 = GetPackFile2(readBGFile->data, 0x29d1d8 /* "shopman.bin" */, 0);
        InitMenuMesSet(2, packFile);
        ClsMes_SetBuff(CommonMenuMes3, packFile2);
    }

    // void ChargeShopLRDraw(int): the charge shop's L / R marks drawn.
    DC_FUNCTION(0x1e7320, "ChargeShopLRDraw__Fi", void, ChargeShopLRDraw, (int a0))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        World &w = world();
        int x = -1;
        int n = -1;
        int focus = shopMenu().focus;
        if (focus != 1)
        {
            if (!focus)
            {
                x = 56;
                n = 216;
            }
        }
        else
        {
            x = 326;
            n = 230;
        }
        if (x <= 0)
            return;
        *intRect = {98, 20, 26, 24};
        int y = fptosi(66.0f + 4.0f * sinf(3.1415927f * Float(w.cursorVibeCnt % 79 - 40) / 40.0f));
        DrawMenu2DSprite(w.perBrdTexture, Rect(x, y, intRect->w, intRect->h), intRect, a0);
        intRect->x += intRect->w;
        DrawMenu2DSprite(w.perBrdTexture, Rect(x + n, y, intRect->w, intRect->h), intRect, a0);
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
        int phaseFrames = 64;
        int phase = shopMenu().phase;
        if (phase != 2)
        {
            if (phase == 1)
            {
                int phaseFrames2 = shopMenu().phaseFrames;
                phaseFrames = 128 - phaseFrames2 * 3;
            }
        }
        else
            phaseFrames = (shopMenu().phaseFrames << 2) + 64;
        if (phaseFrames < 64)
            phaseFrames = 64;
        if (phaseFrames >= 129)
            phaseFrames = 128;
        FrameImageDraw(phaseFrames, 128);
        if (shopMenu().texturesLoaded)
        {
            MenuTextureReload(shopMenu().townBlock);
            int personalRetMax = PersonalRetMax(shopMenu().bagTab);
            int bagFirstRow = shopMenu().bagFirstRow;
            Float bagScrollY = shopMenu().bagScrollY;
            shopMenu().bagScrollY = bagScrollY + (Float(127 - bagFirstRow * 40) - bagScrollY) / 4.0f;
            int n = 360;
            int bagScrollY2 = fptosi(shopMenu().bagScrollY);
            int n2 = 0;
            if (shopMenu().bagTab == 1)
                n2 = 2;
            DrawPerBoardDraw(n2, personalRetMax, 360, bagScrollY2, 129, 289, w.perBrdTexture, 128);
            CommonIconDraw(shopMenu().bagTab, personalRetMax, 362, bagScrollY2 + 6, 129, 289, 128);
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
                    n = 34;
                    goodsFirstRow = shopMenu().goodsFirstRow;
                }
            }
            else
            {
                n = 324;
                goodsFirstRow = shopMenu().bagFirstRow;
            }
            int space = 0;
            if (w.shopHaveItems->itemId >= 81)
                space = 2;
            else if (focus != 2)
            {
                if (focus)
                {
                    if (focus == 1)
                    {
                        int n3 = SearchBoardNowPosItemExist(shopMenu().bagTab, shopMenu().cursor) < 81;
                        space = 1;
                        if (n3)
                            space = 0;
                    }
                }
                else if (w.shopList[shopMenu().cursor].item >= 82)
                    space = 1;
            }
            int flag = 0;
            if (shopMenu().focus == 2)
                flag = 1;
            ShopCurDraw(n, 132, shopMenu().cursor, goodsFirstRow, flag, space, 128);
            DrawShopIcon(76, 42, 0, 128);
            int focus2 = shopMenu().focus;
            if (focus2 != 1)
            {
                if (!focus2)
                {
                    int cursor = shopMenu().cursor;
                    int item = w.shopList[cursor].item;
                    if (item >= 81)
                    {
                        int sold = 0;
                        if (w.shopFlags[cursor] == 2)
                            sold = 1;
                        int number = CalItemMoney(item, sold);
                        if (item >= 257)
                            number += WeaponCalMoney(AddressOf(w.shopList + cursor, count), sold);
                        if (number < 0)
                            number = 1;
                        int n3 = cursor % 5;
                        int n4 = cursor / 5;
                        DrawBigSellTicket(sold, number, n3 * 40 + 74, fptosi(6.0f + shopMenu().goodsScrollY + Float(n4 * 40)), 128);
                    }
                }
            }
            else if (shopMenu().phase == 14)
            {
                int items = 0;
                switch (int(shopMenu().bagTab))
                {
                case 0:
                    items = AddressOf(w.shopParty, packSize).as<ItemPack>()->items[shopMenu().cursor];
                    break;
                case 1:
                {
                    int cursor = shopMenu().cursor;
                    items = w.shopParty->charaWeapons[cursor / 10].weapons[cursor % 10].weaponId;
                    break;
                }
                case 2:
                    items = w.shopParty->attachStock[shopMenu().cursor].itemId;
                    break;
                }
                int bagScrollY3 = fptosi(6.0f + shopMenu().bagScrollY);
                int number = CalItemMoney(items, 1);
                if (items >= 257)
                {
                    int cursor = shopMenu().cursor;
                    int n3 = cursor % 10;
                    number += WeaponCalMoney(AddressOf(w.shopParty, charaWeapons[cursor / 10].weapons[n3]), 1);
                }
                if (number <= 0)
                    number = 1;
                int cursor = shopMenu().cursor;
                int n3 = cursor % 5;
                int n4 = cursor / 5;
                DrawBigSellTicket(1, number, n3 * 40 + 362, bagScrollY3 + n4 * 40, 128);
            }
            DrawSellTicket22(362, fptosi(6.0f + shopMenu().bagScrollY), 129, 289, 128);
            int x = fptosi(asFloat(*ShopHelpWinPos));
            int y = fptosi(asFloat(ShopHelpWinPos[1]));
            MenuHelpWinDraw(x, y, asFloat(*ShopHelpWinW), asFloat(*ShopHelpWinH), 128);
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
                int mesId = int16_t(*AddressOf(itemShopDraw2Frame, mesOffsets[phase2 * 2 + 2]).as<uint16_t>());
                if (commonMenuMes1().mesId != mesId)
                    ClsMes_MakeMesWin(CommonMenuMes1, mesId);
                Float lang4And5 = asFloat(itemShopMesOffsets().lang4And5);
                int lang6 = itemShopMesOffsets().lang6;
                copyBytes(AddressOf(itemShopDraw2Frame, mesOffsets[0]), 0x2929c0, 8);
                *AddressOf(itemShopDraw2Frame, mesOffsets[8]).as<uint32_t>() = lang4And5.bits;
                *AddressOf(itemShopDraw2Frame, mesOffsets[12]).as<uint16_t>() = lang6;
                int language = shopMenu().language;
                commonMenuMes1().x = Pointer<ItemShopDraw2Frame>(language * 2 + bytes.address)->mesOffsets[0] + 300;
                commonMenuMes1().y = 190;
                if (shopMenu().phase == 14)
                    commonMenuMes1().x = Pointer<ItemShopDraw2Frame>(language * 2 + bytes.address)->mesOffsets[1] + 100;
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
    DC_FUNCTION(0x1e69a0, "IconAutoMove__12ShopIconMoveFii", void, ShopIconMove_IconAutoMove, (Pointer<ShopIconMove> self, int shopNoInput, int a2))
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
        if (shopNoInput)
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
        Float x = Float(n5 - fptosi(self->x)) / 4.0f;
        self->x += x;
        Float y = Float(n6 - fptosi(self->y)) / 4.0f;
        self->y += y;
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
            Pointer<int> words;
            switch (whatIsKindofItem)
            {
            case 0:
                if (self->toBag)
                {
                    *value = uint16_t(self->item);
                    *value2 = uint16_t(self->data.weaponId);
                    CStockItem_SetItemToPos(w.shopBag, self->slot, value, value2);
                }
                else
                {
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    shopParty->items[self->slot] = uint16_t(self->item);
                    shopParty->itemCounts[self->slot] = uint16_t(self->data.weaponId);
                    words = Pointer<int>(w.shopItemFlags + (self->slot << 2));
                }
                break;
            case 1:
                if (self->toBag)
                    CStockItem_SetWepToPos(w.shopBag, self->slot, AddressOf(self, data));
                else
                {
                    int slot = self->slot;
                    int weapon = slot % 10;
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    int charaWeapon = slot / 10;
                    memcpy(AddressOf(shopParty, charaWeapons[charaWeapon].weapons[weapon]), AddressOf(self, data), 248);
                    shopParty->charaWeapons[charaWeapon].weapons[weapon].weaponId = uint16_t(self->item);
                    words = w.shopWeaponFlags + self->slot;
                }
                break;
            case 2:
                if (self->toBag)
                    CStockItem_SetAttachToPos(w.shopBag, self->slot, AddressOf(self, data));
                else
                {
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    memcpy(AddressOf(shopParty, attachStock[self->slot]), AddressOf(self, data), 32);
                    shopParty->attachStock[self->slot].itemId = uint16_t(self->item);
                    words = w.shopAttachFlags + self->slot;
                }
                break;
            }
            if (w.shopNoInput)
                *words = 2;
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
    DC_FUNCTION(0x1e6f40, "ShopNoInput__FPiii", void, ShopNoInput, (Pointer<int> a0, int edMenuShop, int a2))
    {
        World &w = world();
        if (edMenuShop < 0 || edMenuShop >= 201)
            edMenuShop = 0;
        if (edMenuShop < 100)
        {
            if (edMenuShop >= 21)
                edMenuShop = 0;
            InitItemShop2(a0, edMenuShop, a2);
            w.shopNoInput = 1;
            return;
        }
        int n = edMenuShop - 100;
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
    DC_FUNCTION(0x1e7840, "IsEnableCharge__Fi", int, IsEnableCharge, (int item))
    {
        World &w = world();
        int flag = 0;
        if (item < 257)
        {
            if (item == 242)
                return 0;
            return 1;
        }
        int whoIsWeaponEquip = WhoIsWeaponEquip(item);
        Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[whoIsWeaponEquip].weapons[0]);
        int defaultWeaponNo = GetDefaultWeaponNo(whoIsWeaponEquip);
        for (int i = 0; turn(i < 10); i++)
        {
            int weaponId = weaponHave[i].weaponId;
            if (weaponId == defaultWeaponNo || weaponId == defaultWeaponNo + 1)
            {
                flag = 1;
                break;
            }
        }
        if (w.shopParty->partySize - 1 < whoIsWeaponEquip)
            flag = 1;
        if (shopMenu().heldGoods >= 0)
            return 0;
        return flag;
    }

    // void ShopMenuInit(int *, int, int): the shop opened: its had data (shopHaveItems, shopHaveWeapons,
    // shopHaveAttach), the pad's repeat and menu mode.
    DC_FUNCTION(0x1e7950, "ShopMenuInit__FPiii", void, ShopMenuInit, (Pointer<uint16_t> a0, int shopId, int initArg))
    {
        World &w = world();
        int menuCalcBufAlignment = MenuCalcBufAlignment(BtlMenuBufferSet(initArg));
        shopCashBuffer().base = menuCalcBufAlignment;
        shopCashBuffer().size = edMenuBuffer().size >> 1;
        shopCashBuffer().used = 0;
        w.shopParty = CSaveData_GetDngStatus(w.saveDataPtr);
        shopMenu().language = GetMenuLangFlag();
        StartReadBG();
        CDataAlloc2_1_Alloc(ShopCashBuffer, (LoadFileBGMenuData(0x29d150 /* "itemshop.pak" */, menuCalcBufAlignment) >> 4) + 258);
        shopMenu().shopId = shopId;
        shopMenu().initArg = initArg;
        shopMenu().townBlock = *a0;
        shopMenu().texturesLoaded = 0;
        shopMenu().keeperBlock = a0[2];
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
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29d160 /* "stayframe" */, -1).address;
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
        for (int slotCount = 0; turn(slotCount < 3); slotCount++)
        {
            if (shopParty->slotItems[slotCount] >= 132)
                shopParty->byte4361 += int8_t(uint8_t(uint16_t(shopParty->slotCounts[slotCount])));
        }
        for (int item = 0; turn(item < shopParty->packSize); item++)
        {
            if (shopParty->items[item] >= 132)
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
    DC_FUNCTION(0x1e8490, "InitChargeShop__FPiii", void, InitChargeShop, (Pointer<int> a0, int a1, int a2))
    {
        World &w = world();
        if (a1 >= 100)
            a1 -= 100;
        ShopMenuInit(a0, a1, a2);
        shopMenu().cursor = 0;
        shopMenu().focus = 1;
        int cursor = shopMenu().cursor % 5;
        shopMenu().cursorX = Float(cursor * 40 + 340);
        shopMenu().cursorY = 120.0f;
        w.shopBag = CSaveData_GetStockItem(w.saveDataPtr);
        int n = int16_t(*ChargeShopMax) / 5;
        shopMenu().goodsFirstRow = 0;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(138 - goodsFirstRow * 40);
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        Float f;
        if (goodsFirstRow2 >= 0)
            f = Float(goodsFirstRow2);
        else
        {
            Float f2 = Float(int((uint32_t(goodsFirstRow2) >> 1) | (goodsFirstRow2 & 1)));
            f = f2 + f2;
        }
        shopMenu().scrollBarPos = 142.0f + 114.0f * f / Float(n);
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
        int flag = 0;
        if (!shopMenu().texturesLoaded)
        {
            if (ReadBGSync())
                return 0;
            ShopTextureLoadFix();
            ShopPersonReadStart(0, shopMenu().shopId);
            return 0;
        }
        int phase = shopMenu().phase;
        switch (phase)
        {
        case 0:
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
                            int n = int16_t(itemId);
                            if (n < 81)
                                ComMenuSePlay(2);
                            else
                            {
                                if (IsEnableTrushThrow(n))
                                {
                                    *AddressOf(g_ShopMenu, gap024[0]).as<uint16_t>() = 1;
                                    *AddressOf(g_ShopMenu, gap024[4]).as<uint32_t>() = 0;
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
                            int item = int16_t(boardNowPosItemExist);
                            int whoIsWeaponEquip = WhoIsWeaponEquip(item);
                            if (item < 257)
                                ComMenuSePlay(2);
                            else
                            {
                                if (whoIsWeaponEquip == IsDefaultWeapon(item))
                                {
                                    SetItemShopTalkMode(7, 1);
                                    isEnableCharge = 0;
                                }
                                if (shopMenu().cursor % 10 == w.shopParty->weaponSlots[whoIsWeaponEquip])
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
                            ComMenuSePlay(2);
                        }
                        else if (isEnableCharge)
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
                int n = int(AddressOf(shopHaveItems, itemId).address);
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
                        switch (int(shopHaveItems->kind))
                        {
                        case 0:
                            CStockItem_SetItemToPos(w.shopBag, shopHaveItems->fromSlot, n, AddressOf(shopHaveItems, count));
                            break;
                        case 1:
                        {
                            CStockItem_GetWeaponInfo(w.shopBag, shopHaveItems->fromSlot, weaponHave2);
                            int weaponId = weaponHave2->weaponId;
                            CStockItem_SetWepToPos(w.shopBag, w.shopHaveItems->fromSlot, w.shopHaveWeapons);
                            w.shopHaveItems->itemId = weaponId;
                            break;
                        }
                        case 2:
                        {
                            CStockItem_GetAttachInfo(w.shopBag, shopHaveItems->fromSlot, attachList);
                            int itemId = attachList->itemId;
                            CStockItem_SetAttachToPos(w.shopBag, w.shopHaveItems->fromSlot, w.shopHaveAttach);
                            w.shopHaveItems->itemId = itemId;
                            break;
                        }
                        }
                        if (w.shopHaveItems->itemId < 81)
                            InitAllHaveData();
                    }
                }
            }
            if (chargeSelectKey == 1)
            {
                shopMenu().focus = 0;
                int n = shopMenu().goodsFirstRow + (shopMenu().cursor / 5 - shopMenu().bagFirstRow);
                shopMenu().cursor = n * 5 + 4;
            }
            int cursor2 = shopMenu().cursor;
            if (cursor != cursor2 || bagTab != shopMenu().bagTab)
            {
                int goodsFirstRow = shopMenu().goodsFirstRow;
                int bagTab2 = int16_t(ChargeShopMax[int(shopMenu().bagTab)]) / 5;
                int n = bagTab2 - 4;
                if (n < 0)
                    n = 0;
                if (n < goodsFirstRow)
                {
                    shopMenu().goodsFirstRow = cursor2 / 5 - 3;
                    if (shopMenu().goodsFirstRow < 0)
                        shopMenu().goodsFirstRow = 0;
                    int goodsFirstRow2 = shopMenu().goodsFirstRow;
                    shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40);
                    if (bagTab2 <= 0)
                        bagTab2 = 4;
                    int goodsFirstRow3 = shopMenu().goodsFirstRow;
                    Float f;
                    if (goodsFirstRow3 >= 0)
                        f = Float(goodsFirstRow3);
                    else
                    {
                        Float f2 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
                        f = f2 + f2;
                    }
                    shopMenu().scrollBarPos = 142.0f + 114.0f * f / Float(bagTab2);
                }
                ComMenuSePlay(0);
            }
            break;
        }
        case 17:
            if (CGamePad_Down(GamePad, 32))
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
                int cell = nowModeSpace - goodsFirstRow * 5;
                int cursor = int16_t(uint16_t(shopMenu().cursor));
                int items = 0;
                switch (int(shopMenu().bagTab))
                {
                case 0:
                {
                    int item = int16_t(cursor);
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    items = shopParty->items[item];
                    chargeShopKeyFrame->iconData[0] = shopParty->itemCounts[item];
                    printf(0x29d230 /* "charge vol = %d\n" */, chargeShopKeyFrame->iconData[0]);
                    shopParty->items[item] = -1;
                    shopParty->itemCounts[item] = 0;
                    break;
                }
                case 1:
                {
                    int n = int16_t(cursor);
                    int weapon = n % 10;
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    int charaWeapon = n / 10;
                    items = shopParty->charaWeapons[charaWeapon].weapons[weapon].weaponId;
                    memcpy(AddressOf(chargeShopKeyFrame, iconData[0]), AddressOf(shopParty, charaWeapons[charaWeapon].weapons[weapon]), 248);
                    memset(AddressOf(shopParty, charaWeapons[charaWeapon].weapons[weapon]), 0, 248);
                    break;
                }
                case 2:
                {
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    int n = int16_t(cursor);
                    items = shopParty->attachStock[n].itemId;
                    memcpy(AddressOf(chargeShopKeyFrame, iconData[0]), AddressOf(shopParty, attachStock[n]), 32);
                    memset(AddressOf(shopParty, attachStock[n]), 0, 32);
                    break;
                }
                }
                int cursor2 = shopMenu().cursor;
                int bagFirstRow = cursor2 / 5 - shopMenu().bagFirstRow;
                int n = cursor2 % 5;
                ShopIconMove_IconMoveTarSet(g_ShopDataMove, nowModeSpace, cell, items, AddressOf(chargeShopKeyFrame, iconData[0]), Float(n * 40 + 342), Float(bagFirstRow * 40 + 148), 1);
                if (cell < 0 || cell >= 20)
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
            break;
        case 18:
            if (CGamePad_Down(GamePad, 80))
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
                switch (int(shopMenu().bagTab))
                {
                case 0:
                    chargeShopKeyFrame->goodCount = 0;
                    CStockItem_SetItemToPos(w.shopBag, shopMenu().cursor, AddressOf(chargeShopKeyFrame, goodItem), AddressOf(chargeShopKeyFrame, goodCount));
                    chargeShopKeyFrame->bagData[0] = chargeShopKeyFrame->goodCount;
                    break;
                case 1:
                    CStockItem_SetWepToPos(w.shopBag, shopMenu().cursor, weaponHave);
                    chargeShopKeyFrame->goodItem = chargeShopKeyFrame->bagData[0];
                    break;
                case 2:
                    CStockItem_SetAttachToPos(w.shopBag, shopMenu().cursor, weaponHave);
                    chargeShopKeyFrame->goodItem = chargeShopKeyFrame->bagData[0];
                    break;
                }
                int boardSpace = GetBoardSpace(chargeShopKeyFrame->goodItem, AddressOf(chargeShopKeyFrame, boardKind));
                int bagFirstRow = shopMenu().bagFirstRow;
                int cell = boardSpace - bagFirstRow * 5;
                int cursor = shopMenu().cursor;
                int goodsFirstRow = cursor / 5 - shopMenu().goodsFirstRow;
                int n = cursor % 5;
                ShopIconMove_IconMoveTarSet(g_ShopDataMove, boardSpace, cell, chargeShopKeyFrame->goodItem, weaponHave, Float(n * 40 + 52), Float(goodsFirstRow * 40 + 148), 0);
                if (cell < 0 || cell >= 20)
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
            break;
        case 24:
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
            break;
        case 25:
            commonMenuMes3().endCursor = 1;
            if (CGamePad_Down(GamePad, 96))
            {
                shopMenu().phase = 2;
                shopMenu().phaseFrames = 0;
                commonMenuMes3().endCursor = 0;
                ComMenuSePlay(1);
            }
            break;
        default:
            switch (phase)
            {
            case 1:
                shopMenu().fadeLevel += 8;
                if (shopMenu().fadeLevel >= 128)
                    shopMenu().fadeLevel = 128;
                if (shopMenu().phaseFrames < 21 || !shopMenu().texturesLoaded || shopMenu().fadeLevel < 128)
                    break;
                shopMenu().phase = 0;
                break;
            case 2:
                shopMenu().fadeLevel -= 8;
                if (shopMenu().fadeLevel <= 0)
                    shopMenu().fadeLevel = 0;
                if (shopMenu().phaseFrames < 27 || shopMenu().fadeLevel > 0)
                    break;
                flag = 1;
                break;
            case 3:
                commonMenuMes3().endCursor = 1;
                if (!CGamePad_Down(GamePad, 61440) && !CGamePad_AllOn(GamePad))
                    break;
                shopMenu().phase = 0;
                ComMenuSePlay(2);
                commonMenuMes3().endCursor = 0;
                break;
            case 8:
                commonMenuMes3().endCursor = 1;
                if (CGamePad_Down(GamePad, 61440))
                {
                    shopMenu().phase = 0;
                    ComMenuSePlay(2);
                    commonMenuMes3().endCursor = 0;
                }
                [[fallthrough]];
            case 7:
            case 10:
                commonMenuMes3().endCursor = 1;
                if (CGamePad_Down(GamePad, 96))
                {
                    SetItemShopTalkMode(0, 0);
                    ComMenuSePlay(2);
                    commonMenuMes3().endCursor = 0;
                }
                break;
            }
            break;
        }
        int mesId = 0;
        int items = 0;
        int attachVolumeForMsg = 0;
        int textVars = -1;
        int cursor = shopMenu().cursor;
        int itemId = w.shopHaveItems->itemId;
        if (itemId >= 81)
        {
            items = itemId;
            Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(itemId);
            if (commonItemInfo)
                mesId = commonItemInfo->message + 500;
            attachVolumeForMsg = GetAttachVolumeForMsg(w.shopHaveAttach);
            if (w.shopHaveItems->itemId == 90)
                textVars = w.shopHaveAttach->weaponId + 100;
        }
        int focus = shopMenu().focus;
        if (focus != 1)
        {
            if (!focus)
            {
                switch (int(shopMenu().bagTab))
                {
                case 0:
                    items = w.shopBag->items[cursor];
                    break;
                case 1:
                {
                    Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(w.shopBag->weapons[cursor].weaponId);
                    if (commonItemInfo)
                        items = commonItemInfo->message;
                    else
                        items = -1;
                    if (items >= 257)
                        attachVolumeForMsg = w.shopBag->weapons[cursor].level;
                    break;
                }
                case 2:
                {
                    Pointer<CStockItem> shopBag = w.shopBag;
                    items = shopBag->attachments[cursor].itemId;
                    if (items >= 81)
                    {
                        mesId = items + 500;
                        attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(shopBag, attachments[cursor]));
                        if (items == 90)
                            textVars = w.shopBag->attachments[cursor].weaponId + 100;
                    }
                    break;
                }
                }
            }
        }
        else
        {
            switch (int(shopMenu().bagTab))
            {
            case 0:
                items = w.shopParty->items[cursor];
                if (items >= 132)
                    mesId = items + 500;
                break;
            case 1:
            {
                int weapon = cursor % 10;
                Pointer<CDngStatusData> shopParty = w.shopParty;
                int charaWeapon = cursor / 10;
                Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(shopParty->charaWeapons[charaWeapon].weapons[weapon].weaponId);
                if (commonItemInfo)
                    items = commonItemInfo->message;
                else
                    items = -1;
                if (items >= 0)
                {
                    mesId = items + 500;
                    attachVolumeForMsg = shopParty->charaWeapons[charaWeapon].weapons[weapon].level;
                }
                break;
            }
            case 2:
            {
                Pointer<CDngStatusData> shopParty = w.shopParty;
                items = shopParty->attachStock[cursor].itemId;
                if (items >= 81)
                {
                    mesId = items + 500;
                    attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(shopParty, attachStock[cursor]));
                    if (items == 90)
                        textVars = shopParty->attachStock[cursor].weaponId + 100;
                }
                break;
            }
            }
            if (shopMenu().sideColumn == 2)
                mesId = 1000;
        }
        if (items > 0)
            mesId = items + 500;
        if (commonMenuMes2().mesId == mesId && (textVars <= 0 || commonMenuMes2().textVars[0] == textVars) && commonMenuMes2().number == attachVolumeForMsg)
            return flag;
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().number = attachVolumeForMsg;
        if (textVars > 0)
            commonMenuMes2().textVars[0] = textVars;
        if (mesId < 501)
            mesId = 0;
        printf(0x29d248 /* "msgno = %d\n" */, mesId);
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(CommonMenuMes2, mesId);
        return flag;
    }

    // int ChargeSelectKey(): the charge shop's selection keys.
    DC_FUNCTION(0x1e9ee0, "ChargeSelectKey__Fv", int, ChargeSelectKey, ())
    {
        Frame<0x190> frame;
        Pointer<ChargeSelectKeyFrame> chargeSelectKeyFrame(frame + 0x0);
        Pointer<AttachList> attachList(frame + 0x60);
        Pointer<WeaponHave> weaponHave2(frame + 0x80);
        World &w = world();
        if (w.shopHaveItems->itemId < 81 && BoardModeChangeKey())
        {
            PersonalBoardLimmitCheck();
            ChargeShopLimmitCheck();
        }
        int bagTab = int16_t(ChargeShopMax[int(shopMenu().bagTab)]);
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
            if (cursor < bagTab - 5)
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
        if (!shopMenu().focus)
        {
            int n = 2;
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
                int bagTab2 = shopMenu().bagTab;
                int whatIsKindofItem = WhatIsKindofItem(w.shopHaveItems->itemId);
                if (bagTab2 != whatIsKindofItem && whatIsKindofItem != -1)
                    n = 2;
                else
                {
                    switch (bagTab2)
                    {
                    case 0:
                    {
                        Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
                        CStockItem_SetItemToPos(w.shopBag, shopMenu().cursor, AddressOf(shopHaveItems, itemId), AddressOf(shopHaveItems, count));
                        break;
                    }
                    case 1:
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
                        break;
                    }
                    case 2:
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
                        break;
                    }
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
                    n = 1;
                }
                if (!memcmp(AddressOf(chargeSelectKeyFrame, keptItems[0]), w.shopHaveItems, 20) && n == 2)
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
                int flag = 1;
                switch (int(shopMenu().bagTab))
                {
                case 0:
                    CStockItem_GetItemInfo(w.shopBag, shopMenu().cursor, AddressOf(chargeSelectKeyFrame, goodItem), AddressOf(chargeSelectKeyFrame, goodCount));
                    break;
                case 1:
                    CStockItem_GetWeaponInfo(w.shopBag, shopMenu().cursor, weaponHave2);
                    chargeSelectKeyFrame->goodItem = uint16_t(weaponHave2->weaponId);
                    break;
                case 2:
                    CStockItem_GetAttachInfo(w.shopBag, shopMenu().cursor, attachList);
                    chargeSelectKeyFrame->goodItem = uint16_t(attachList->itemId);
                    break;
                }
                GetBoardSpace(chargeSelectKeyFrame->goodItem, AddressOf(chargeSelectKeyFrame, boardKind));
                chargeSelectKeyFrame->modeMaxNum = 0;
                int i = 0;
                int packSize = 0;
                GetNowModeMaxNum(shopMenu().bagTab, AddressOf(chargeSelectKeyFrame, modeMaxNum));
                switch (int(chargeSelectKeyFrame->boardKind))
                {
                case 0:
                {
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    packSize = shopParty->packSize;
                    for (int slotCount = 0; turn(slotCount < 3); slotCount++)
                    {
                        if (shopParty->slotItems[slotCount] >= 132)
                            i += shopParty->slotCounts[slotCount];
                    }
                    for (int item = 0; turn(item < packSize); item++)
                    {
                        if (shopParty->items[item] >= 132)
                            i++;
                    }
                    break;
                }
                case 1:
                {
                    packSize = 10;
                    int n2 = WhoIsWeaponEquip(chargeSelectKeyFrame->goodItem) * 2728;
                    Pointer<WeaponHave> weaponHave(w.shopParty.address + n2 + 17676);
                    for (int i2 = 0; turn(i2 < 10); i2++)
                    {
                        if (weaponHave[i2].weaponId >= 257)
                            i++;
                    }
                    break;
                }
                case 2:
                {
                    packSize = 40;
                    Pointer<AttachList> shopParty = AddressOf(w.shopParty, attachStock[0]);
                    for (int i2 = 0; turn(i2 < 40); i2++)
                    {
                        if (shopParty[i2].itemId >= 81)
                            i++;
                    }
                    break;
                }
                }
                if (shopDataMove().item > 0)
                    i++;
                if (i >= packSize)
                    chargeSelectKeyFrame->modeMaxNum = 1;
                if (chargeSelectKeyFrame->modeMaxNum && chargeSelectKeyFrame->goodItem >= 81)
                {
                    flag = 0;
                    SetItemShopTalkMode(10, 1);
                }
                if (chargeSelectKeyFrame->goodItem < 81)
                {
                    flag = 0;
                    SetItemShopTalkMode(0, 0);
                }
                if (flag)
                {
                    shopMenu().phase = 18;
                    ComMenuSePlay(1);
                }
                else
                    ComMenuSePlay(2);
            }
            else if (CGamePad_Down(GamePad, 128))
            {
                int bagTab2 = shopMenu().bagTab;
                if (bagTab2 != 2)
                {
                    if (bagTab2 != 1 && !bagTab2)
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
        Pointer<ItemPack> shopParty = AddressOf(w.shopParty, packSize).as<ItemPack>();
        for (int item = 0; turn(item < 100); item++)
        {
            if (*Pointer<uint32_t>(w.shopItemFlags + item * 4) == 1)
                i += CalItemMoney(shopParty->items[item], 0);
        }
        for (int charaWeapon = 0; turn(charaWeapon < 6); charaWeapon++)
        {
            for (int weapon = 0; turn(weapon < 10); weapon++)
            {
                if (w.shopWeaponFlags[charaWeapon * 10 + weapon] == 1)
                {
                    Pointer<CDngStatusData> shopParty2 = w.shopParty;
                    int n = i + CalItemMoney(shopParty2->charaWeapons[charaWeapon].weapons[weapon].weaponId, 0);
                    i = n + WeaponCalMoney(AddressOf(shopParty2, charaWeapons[charaWeapon].weapons[weapon]), 0);
                }
            }
        }
        Pointer<AttachList> attachList = AddressOf(w.shopParty, attachStock[0]);
        int i2 = 0;
        while (turn(i2 < 40))
        {
            if (w.shopAttachFlags[i2] == 1)
                i += CalItemMoney(attachList->itemId, 0);
            i2++;
            attachList++;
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
            if (w.shopFlags[i2] == 2)
            {
                int item = w.shopList[i2].item;
                if (item >= 81)
                {
                    int calItemMoney = CalItemMoney(item, 1);
                    if (item >= 257)
                        calItemMoney += WeaponCalMoney(AddressOf(w.shopList + i2, count), 1);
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
        int buyMoneyCheck = BuyMoneyCheck2();
        int sellMoneyCheck = SellMoneyCheck2() - buyMoneyCheck;
        for (int i = 0; turn(i < 30); i++)
        {
            Pointer<int> shopFlags = w.shopFlags;
            if (shopFlags[i] == 2)
            {
                shopFlags[i] = 0;
                memset(w.shopList + i, 0, 252);
            }
        }
        for (int i = 0; turn(i < 100); i++)
        {
            Pointer<int> shopItemFlags(w.shopItemFlags);
            if (shopItemFlags[i] == 1)
                shopItemFlags[i] = 2;
        }
        for (int i = 0; turn(i < 60); i++)
        {
            Pointer<int> shopWeaponFlags = w.shopWeaponFlags;
            if (shopWeaponFlags[i] == 1)
                shopWeaponFlags[i] = 2;
        }
        for (int i = 0; turn(i < 40); i++)
        {
            Pointer<int> shopAttachFlags = w.shopAttachFlags;
            if (shopAttachFlags[i] == 1)
                shopAttachFlags[i] = 2;
        }
        Pointer<CDngStatusData> shopParty = w.shopParty;
        int money = shopParty->money + sellMoneyCheck;
        if (money >= 65535)
            shopParty->money = 65535;
        else
            shopParty->money = money;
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
            if (w.shopFlags[i] == 2)
            {
                n = 3;
                break;
            }
        }
        int i = 0;
        Pointer<CDngStatusData> shopParty = w.shopParty;
        for (int slotCount = 0; turn(slotCount < 3); slotCount++)
        {
            if (shopParty->slotItems[slotCount] >= 132)
                i += shopParty->slotCounts[slotCount];
        }
        int item = 0;
        int packSize;
        for (;;)
        {
            packSize = shopParty->packSize;
            if (item >= packSize)
                break;
            loopTurned();
            if (shopParty->items[item] >= 132)
                i++;
            item++;
        }
        Float attachCount = asFloat(shopFlagCounts().attachCount);
        copyBytes(AddressOf(checkBuyItemFunc2Frame, flagCounts[0]), 0x2927b0 /* "d" */, 8);
        checkBuyItemFunc2Frame->flagCounts[2] = attachCount.bits;
        Float attachFlags = asFloat(shopFlagLists().attachFlags);
        copyBytes(AddressOf(checkBuyItemFunc2Frame, flagLists[0]), 0x2927c0, 8);
        checkBuyItemFunc2Frame->flagLists[2] = Pointer<int>(attachFlags.bits);
        checkBuyItemFunc2Frame->flagLists[0] = Pointer<int>(w.shopItemFlags);
        checkBuyItemFunc2Frame->flagLists[1] = w.shopWeaponFlags;
        checkBuyItemFunc2Frame->flagLists[2] = w.shopAttachFlags;
        for (int flagCount = 0; turn(flagCount < 3); flagCount++)
        {
            for (int flagCounts = 0; turn(flagCounts < checkBuyItemFunc2Frame->flagCounts[flagCount]); flagCounts++)
            {
                if (checkBuyItemFunc2Frame->flagLists[flagCount][flagCounts] == 1)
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
        int flag = 0;
        Pointer<CharaWeapons> shopParty = AddressOf(w.shopParty, charaWeapons[0]);
        for (int weapon = 0; turn(weapon < 10); weapon++)
        {
            if (shopParty->weapons[weapon].weaponId == 5)
            {
                flag = 1;
                break;
            }
        }
        if (shopDataMove().item != 5 && !flag)
            return;
        for (int i = 0; turn(i < 30); i++)
        {
            Pointer<ShopGood> shopList = w.shopList;
            if (shopList[i].item == 5 && w.shopFlags[i] == 1)
            {
                memset(shopList + i, 0, 252);
                w.shopFlags[i] = 0;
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
            int goodsFirstRow = shopMenu().goodsFirstRow + 3;
            shopMenu().cursor = goodsFirstRow * 5 + 3;
        }
        if (CGamePad_Down(GamePad, 64))
        {
            shopMenu().keyHandled = 1;
            int se = 0;
            if (w.shopHaveItems->itemId >= 81)
                se = 2;
            else
            {
                int buyItemFunc = CheckBuyItemFunc2();
                if (buyItemFunc & 1)
                {
                    se = 2;
                    SetItemShopTalkMode(23, 1);
                }
                if (buyItemFunc & 2 || buyItemFunc & 4)
                {
                    int money = w.shopParty->money;
                    int buyMoneyCheck = BuyMoneyCheck2();
                    int sellMoneyCheck = money + (SellMoneyCheck2() - buyMoneyCheck);
                    if (sellMoneyCheck < 0)
                    {
                        SetItemShopTalkMode(21, 1);
                        se = 2;
                    }
                    else if (sellMoneyCheck >= 0x10000)
                    {
                        SetItemShopTalkMode(22, 1);
                        se = 2;
                    }
                    else
                    {
                        SetItemShopTalkMode(12, 1);
                        se = 1;
                    }
                }
                if (buyItemFunc & 8)
                    SetItemShopTalkMode(10, 1);
            }
            ComMenuSePlay(se);
        }
        if (!CGamePad_Down(GamePad, 8192))
            return;
        shopMenu().focus = 1;
        int bagFirstRow = shopMenu().bagFirstRow + 3;
        shopMenu().cursor = bagFirstRow * 5;
    }

    // void ItemPosInfoInit(): the goods' places set.
    DC_FUNCTION(0x1edd00, "ItemPosInfoInit__Fv", void, ItemPosInfoInit, ())
    {
        World &w = world();
        int shopParty = int(AddressOf(w.shopParty, packSize).address);
        for (int i = 0; turn(i < 100); i++)
        {
            if (Element(CDngStatusData, items, uint32_t(i * 2 + shopParty + 14)) >= 132)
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
                    w.shopWeaponFlags[i * 10 + i2] = 2;
                else
                    w.shopWeaponFlags[i * 10 + i2] = 0;
            }
        }
        Pointer<AttachList> shopParty2 = AddressOf(w.shopParty, attachStock[0]);
        for (int i = 0; turn(i < 40); i++)
        {
            if (shopParty2[i].itemId >= 81)
                w.shopAttachFlags[i] = 2;
            else
                w.shopAttachFlags[i] = 0;
        }
    }

    // void ItemShopGoodInitialize(int): the item shop's goods set up.
    DC_FUNCTION(0x1edea0, "ItemShopGoodInitialize__Fi", void, ItemShopGoodInitialize, (int shopId))
    {
        World &w = world();
        Pointer<uint16_t> itemShopList = GetItemShopList(shopId);
        for (int i = 0; turn(i < 20); i++)
        {
            int item = int16_t(itemShopList[i]);
            if (item >= 81)
            {
                int whatIsKindofItem = WhatIsKindofItem(item);
                switch (whatIsKindofItem)
                {
                case 0:
                {
                    int itemDataToHaveCopy = ItemDataToHaveCopy(item);
                    w.shopList[i].count = itemDataToHaveCopy;
                    break;
                }
                case 1:
                    WepDataListToHaveCopy(item, AddressOf(w.shopList + i, count));
                    break;
                case 2:
                    AttachDataListToHaveCopy(item, AddressOf(w.shopList + i, count));
                    if (item >= 91 && item < 95)
                        Element(AttachList, values, item * 2 + (i * 252 + w.shopList.address) - 170) = 1;
                    break;
                default:
                    memset(w.shopList + i, 0, 252);
                    break;
                }
                w.shopList[i].item = item;
                w.shopFlags[i] = 1;
            }
            else
            {
                memset(w.shopList + i, 0, 252);
                w.shopFlags[i] = 0;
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
            w.shopFlags[i] = 0;
            memset(w.shopList + i, 0, 252);
            i++;
        }
    }

    // void InitItemShop2(int *, int, int): the item shop set up.
    DC_FUNCTION(0x1ee0f0, "InitItemShop2__FPiii", void, InitItemShop2, (Pointer<int> a0, int edMenuShop, int a2))
    {
        ShopMenuInit(a0, edMenuShop, a2);
        ItemShopMemoryAlloc();
        ItemShopGoodInitialize(edMenuShop);
        ItemPosInfoInit();
        InitAllHaveData();
        world().shopHaveItems->source = 0;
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
        shopMenu().scrollBarPos = 142.0f + 114.0f * f / 6.0f;
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(126 - goodsFirstRow2 * 40);
        shopMenu().cursorX = 86.0f;
        shopMenu().cursorY = 152.0f;
        int cursor = shopMenu().cursor % 5;
        shopMenu().cursorX = Float(cursor * 40 + 340);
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
            if (w.shopList[cursor].item < 81 && w.shopHaveItems->itemId < 81)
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
                    Pointer<UseItemData> itemData = GetItemData(itemId);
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
            int source = w.shopFlags[cursor];
            int source2 = w.shopHaveItems->source;
            memset(AddressOf(itemShopSelectKey2Frame, goodCount), 0, 496);
            Pointer<ShopGood> shopList = w.shopList;
            int whatIsKindofItem = WhatIsKindofItem(shopList[cursor].item);
            itemShopSelectKey2Frame->goodItem = shopList[cursor].item;
            switch (whatIsKindofItem)
            {
            case 0:
                itemShopSelectKey2Frame->goodCount = shopList[cursor].count;
                break;
            case 1:
                memcpy(AddressOf(itemShopSelectKey2Frame, goodCount), AddressOf(shopList + cursor, count), 248);
                break;
            case 2:
                memcpy(AddressOf(itemShopSelectKey2Frame, goodCount), AddressOf(shopList + cursor, count), 32);
                break;
            default:
                InitShopItemListData(shopList + cursor);
                break;
            }
            int whatIsKindofItem2 = WhatIsKindofItem(w.shopHaveItems->itemId);
            Pointer<HaveItem> shopHaveItems = w.shopHaveItems;
            itemShopSelectKey2Frame->heldItem = shopHaveItems->itemId;
            switch (whatIsKindofItem2)
            {
            case 0:
                itemShopSelectKey2Frame->heldCount = shopHaveItems->count;
                break;
            case 1:
                memcpy(AddressOf(itemShopSelectKey2Frame, heldCount), w.shopHaveWeapons, 248);
                break;
            case 2:
                memcpy(AddressOf(itemShopSelectKey2Frame, heldCount), w.shopHaveAttach, 32);
                break;
            }
            switch (whatIsKindofItem)
            {
            case 0:
                w.shopHaveItems->count = itemShopSelectKey2Frame->goodCount;
                break;
            case 1:
                memcpy(w.shopHaveWeapons, AddressOf(itemShopSelectKey2Frame, goodCount), 248);
                break;
            case 2:
                memcpy(w.shopHaveAttach, AddressOf(itemShopSelectKey2Frame, goodCount), 32);
                break;
            }
            w.shopHaveItems->itemId = itemShopSelectKey2Frame->goodItem;
            switch (whatIsKindofItem2)
            {
            case 0:
                shopList[cursor].count = itemShopSelectKey2Frame->heldCount;
                break;
            case 1:
                memcpy(AddressOf(shopList + cursor, count), AddressOf(itemShopSelectKey2Frame, heldCount), 248);
                break;
            case 2:
                memcpy(AddressOf(shopList + cursor, count), AddressOf(itemShopSelectKey2Frame, heldCount), 32);
                break;
            }
            shopList[cursor].item = itemShopSelectKey2Frame->heldItem;
            w.shopHaveItems->source = source;
            w.shopFlags[cursor] = source2;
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
            if (w.shopFlags[cursor] == 1)
            {
                int money = w.shopParty->money;
                int item = w.shopList[cursor].item;
                int calItemMoney = CalItemMoney(item, 0);
                int flag = 1;
                if (item < 81)
                    flag = 0;
                if (money < calItemMoney)
                {
                    flag = 0;
                    SetItemShopTalkMode(21, 1);
                }
                itemShopSelectKey2Frame->boardKind = WhatIsKindofItem(item);
                if (GetBoardSpace(item, AddressOf(itemShopSelectKey2Frame, boardKind)) < 0)
                {
                    flag = 0;
                    SetItemShopTalkMode(11, 1);
                }
                int packSize = 0;
                int i = 0;
                int whoIsWeaponEquip = WhoIsWeaponEquip(item);
                switch (int(itemShopSelectKey2Frame->boardKind))
                {
                case 0:
                {
                    Pointer<CDngStatusData> shopParty = w.shopParty;
                    packSize = shopParty->packSize;
                    for (int slotCount = 0; turn(slotCount < 3); slotCount++)
                    {
                        if (shopParty->slotItems[slotCount] >= 132)
                            i += shopParty->slotCounts[slotCount];
                    }
                    for (int item2 = 0; turn(item2 < packSize); item2++)
                    {
                        if (shopParty->items[item2] >= 132)
                            i++;
                    }
                    break;
                }
                case 1:
                {
                    packSize = 10;
                    Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[whoIsWeaponEquip].weapons[0]);
                    for (int i2 = 0; turn(i2 < 10); i2++)
                    {
                        if (weaponHave[i2].weaponId >= 257)
                            i++;
                    }
                    break;
                }
                case 2:
                {
                    packSize = 40;
                    Pointer<AttachList> shopParty = AddressOf(w.shopParty, attachStock[0]);
                    for (int i2 = 0; turn(i2 < 40); i2++)
                    {
                        if (shopParty[i2].itemId >= 81)
                            i++;
                    }
                    break;
                }
                }
                if (shopDataMove().item > 0)
                    i++;
                for (int i2 = 0; turn(i2 < 30); i2++)
                {
                    int boardKind = itemShopSelectKey2Frame->boardKind;
                    if (boardKind >= 0 && boardKind == WhatIsKindofItem(w.shopList[i2].item) && w.shopFlags[i2] == 2)
                    {
                        if (boardKind != 1)
                            i++;
                        else if (whoIsWeaponEquip == WhoIsWeaponEquip(w.shopList[i2].item))
                            i++;
                    }
                }
                if (i >= packSize)
                {
                    flag = 0;
                    SetItemShopTalkMode(11, 1);
                }
                if (flag)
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
        int flag = 0;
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
                Pointer<int> shopItemFlags;
                switch (phase)
                {
                case 0:
                {
                    if (!shopMenu().keeperState)
                        shopMenu().keeperState = ShopPersonBuild(1, shopMenu().shopId);
                    int cursor = shopMenu().cursor;
                    int bagTab = shopMenu().bagTab;
                    switch (shopMenu().focus)
                    {
                    case 0:
                        ItemShopSelectKey2();
                        break;
                    case 1:
                    {
                        int personalBoardKey = PersonalBoardKey();
                        Pointer<int> shopItemFlags2;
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
                                        *AddressOf(g_ShopMenu, gap024[0]).as<uint16_t>() = 1;
                                        *AddressOf(g_ShopMenu, gap024[4]).as<uint32_t>() = 0;
                                        w.shopHaveItems->itemId = 0;
                                    }
                                }
                            }
                            else
                            {
                                int cursor2 = shopMenu().cursor;
                                int bagTab2 = shopMenu().bagTab;
                                switch (bagTab2)
                                {
                                case 0:
                                    shopItemFlags2 = Pointer<int>(w.shopItemFlags);
                                    break;
                                case 1:
                                    shopItemFlags2 = w.shopWeaponFlags;
                                    break;
                                case 2:
                                    shopItemFlags2 = w.shopAttachFlags;
                                    break;
                                }
                                int source2 = shopItemFlags2[cursor2];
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
                                    w.shopHaveItems->source = source2;
                                    shopItemFlags2[cursor2] = source;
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
                            switch (int(shopMenu().bagTab))
                            {
                            case 0:
                                shopItemFlags2 = Pointer<int>(w.shopItemFlags + (shopMenu().cursor << 2));
                                break;
                            case 1:
                                shopItemFlags2 = w.shopWeaponFlags + shopMenu().cursor;
                                break;
                            case 2:
                                shopItemFlags2 = w.shopAttachFlags + shopMenu().cursor;
                                break;
                            }
                            if (*shopItemFlags2 == 1)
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
                                        Pointer<UseItemData> itemData = GetItemData(boardNowPosItemExist);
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
                                        if (cursor2 % 10 == w.shopParty->weaponSlots[cursor2 / 10])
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
                                    int n = cursor2 % 10;
                                    calItemMoney += WeaponCalMoney(AddressOf(w.shopParty, charaWeapons[cursor2 / 10].weapons[n]), 1);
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
                            int n = shopMenu().goodsFirstRow + (shopMenu().cursor / 5 - shopMenu().bagFirstRow);
                            shopMenu().cursor = n * 5 + 4;
                        }
                        break;
                    }
                    case 2:
                        CheckSideKey2();
                        break;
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
                                int buyItemFunc = CheckBuyItemFunc2();
                                if (buyItemFunc & 1)
                                    shopMenu().phase = 24;
                                if (buyItemFunc & 6)
                                {
                                    shopMenu().phase = 6;
                                    shopMenu().focus = 2;
                                }
                                if (buyItemFunc & 8)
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
                                    int n = -1;
                                    for (int i = 0; turn(i < 30); i++)
                                    {
                                        if (!w.shopFlags[i])
                                        {
                                            n = i;
                                            break;
                                        }
                                    }
                                    if (n < 0)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        Pointer<ShopGood> shopList = w.shopList;
                                        memset(AddressOf(itemShopKey2Frame, shopData[0]), 0, 496);
                                        int whatIsKindofItem = WhatIsKindofItem(shopList[n].item);
                                        switch (whatIsKindofItem)
                                        {
                                        case 0:
                                            itemShopKey2Frame->shopData[0] = shopList[n].count;
                                            break;
                                        case 1:
                                            memcpy(AddressOf(itemShopKey2Frame, shopData[0]), AddressOf(shopList + n, count), 248);
                                            break;
                                        case 2:
                                            memcpy(AddressOf(itemShopKey2Frame, shopData[0]), AddressOf(shopList + n, count), 32);
                                            break;
                                        }
                                        int whatIsKindofItem2 = WhatIsKindofItem(w.shopHaveItems->itemId);
                                        switch (whatIsKindofItem2)
                                        {
                                        case 0:
                                            itemShopKey2Frame->bagData[0] = w.shopHaveItems->count;
                                            break;
                                        case 1:
                                            memcpy(AddressOf(itemShopKey2Frame, bagData[0]), w.shopHaveWeapons, 248);
                                            break;
                                        case 2:
                                            memcpy(AddressOf(itemShopKey2Frame, bagData[0]), w.shopHaveAttach, 32);
                                            break;
                                        }
                                        switch (whatIsKindofItem)
                                        {
                                        case 0:
                                            w.shopHaveItems->count = itemShopKey2Frame->shopData[0];
                                            break;
                                        case 1:
                                            memcpy(w.shopHaveWeapons, AddressOf(itemShopKey2Frame, shopData[0]), 248);
                                            break;
                                        case 2:
                                            memcpy(w.shopHaveAttach, AddressOf(itemShopKey2Frame, shopData[0]), 32);
                                            break;
                                        }
                                        switch (whatIsKindofItem2)
                                        {
                                        case 0:
                                            shopList[n].count = itemShopKey2Frame->bagData[0];
                                            break;
                                        case 1:
                                            memcpy(AddressOf(shopList + n, count), AddressOf(itemShopKey2Frame, bagData[0]), 248);
                                            break;
                                        case 2:
                                            memcpy(AddressOf(shopList + n, count), AddressOf(itemShopKey2Frame, bagData[0]), 32);
                                            break;
                                        }
                                        MenuDataSwap3(w.shopHaveItems, w.shopFlags + n);
                                        MenuDataSwap2(AddressOf(w.shopHaveItems, itemId), shopList + n);
                                    }
                                }
                            }
                            else
                            {
                                itemShopKey2Frame->swapKind = WhatIsKindofItem(itemId);
                                switch (int(itemShopKey2Frame->swapKind))
                                {
                                case 0:
                                    shopItemFlags = Pointer<int>(w.shopItemFlags);
                                    break;
                                case 1:
                                    shopItemFlags = w.shopWeaponFlags;
                                    break;
                                case 2:
                                    shopItemFlags = w.shopAttachFlags;
                                    break;
                                }
                                int boardSpace = GetBoardSpace(itemId, AddressOf(itemShopKey2Frame, swapKind));
                                int personalRetMax = PersonalRetMax(itemShopKey2Frame->swapKind);
                                if (boardSpace >= 0 && boardSpace < personalRetMax)
                                {
                                    int source2 = shopItemFlags[boardSpace];
                                    w.shopHaveItems->kind = itemShopKey2Frame->swapKind;
                                    w.shopHaveItems->fromSlot = boardSpace;
                                    int heldGoods = shopMenu().heldGoods;
                                    int itemId2 = w.shopHaveItems->itemId;
                                    PersonalBoardItemCancel();
                                    if (heldGoods >= 0)
                                    {
                                        int whoIsWeaponEquip = WhoIsWeaponEquip(itemId2);
                                        w.shopParty->weaponSlots[whoIsWeaponEquip] = boardSpace % 10;
                                    }
                                    w.shopHaveItems->source = source2;
                                    shopItemFlags[boardSpace] = source;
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
                                Pointer<ItemPack> itemPack = AddressOf(w.shopParty, packSize).as<ItemPack>();
                                SeitonShopItemBoard(itemPack);
                                SetMenuTrushMark(itemPack);
                            }
                        }
                        else
                            SeitonShopAttachBoard(AddressOf(w.shopParty, attachStock[0]));
                        ComMenuSePlay(1);
                    }
                    if (cursor != shopMenu().cursor || bagTab != shopMenu().bagTab)
                        ComMenuSePlay(0);
                    int mesId = 0;
                    int attachVolumeForMsg = 0;
                    int weaponMsgNo = -1;
                    int itemId = w.shopHaveItems->itemId;
                    if (itemId >= 81)
                    {
                        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(itemId);
                        if (commonItemInfo)
                            mesId = commonItemInfo->message + 500;
                        attachVolumeForMsg = GetAttachVolumeForMsg(w.shopHaveAttach);
                        if (w.shopHaveItems->itemId == 90)
                            weaponMsgNo = GetWeaponMsgNo2(w.shopHaveAttach->weaponId);
                    }
                    int item = -1;
                    int cursor2 = shopMenu().cursor;
                    switch (shopMenu().focus)
                    {
                    case 0:
                    {
                        Pointer<ShopGood> shopList = w.shopList;
                        item = shopList[cursor2].item;
                        if (item >= 257)
                            attachVolumeForMsg = AddressOf(shopList + cursor2, count).as<WeaponHave>()->level;
                        if (item >= 91 && item < 95)
                            attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(shopList + cursor2, count));
                        if (item == 90)
                        {
                            weaponMsgNo = GetWeaponMsgNo2(AddressOf(w.shopList + cursor2, count).as<AttachList>()->weaponId);
                            attachVolumeForMsg = AddressOf(w.shopList + cursor2, count).as<AttachList>()->weaponLevel;
                        }
                        break;
                    }
                    case 1:
                        switch (int(shopMenu().bagTab))
                        {
                        case 0:
                            item = w.shopParty->items[cursor2];
                            break;
                        case 1:
                        {
                            int weapon = cursor2 % 10;
                            Pointer<CDngStatusData> shopParty = w.shopParty;
                            int charaWeapon = cursor2 / 10;
                            item = shopParty->charaWeapons[charaWeapon].weapons[weapon].weaponId;
                            attachVolumeForMsg = shopParty->charaWeapons[charaWeapon].weapons[weapon].level;
                            break;
                        }
                        case 2:
                        {
                            Pointer<CDngStatusData> shopParty = w.shopParty;
                            if (int(AddressOf(shopParty, attachStock[cursor2]).address))
                            {
                                item = shopParty->attachStock[cursor2].itemId;
                                if (item > 0)
                                {
                                    attachVolumeForMsg = GetAttachVolumeForMsg(AddressOf(shopParty, attachStock[cursor2]));
                                    if (shopParty->attachStock[cursor2].itemId == 90)
                                        weaponMsgNo = GetWeaponMsgNo2(shopParty->attachStock[cursor2].weaponId);
                                }
                            }
                            break;
                        }
                        }
                        break;
                    case 2:
                        mesId = 1203;
                        break;
                    }
                    if (item >= 81)
                    {
                        Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
                        if (commonItemInfo)
                            mesId = commonItemInfo->message + 500;
                    }
                    if (commonMenuMes2().mesId != mesId || (weaponMsgNo > 0 && commonMenuMes2().textVars[0] != weaponMsgNo + 100) || commonMenuMes2().number != attachVolumeForMsg)
                    {
                        commonMenuMes2().numberSigned = 1;
                        commonMenuMes2().numberZero = 0;
                        commonMenuMes2().number = attachVolumeForMsg;
                        if (weaponMsgNo > 0)
                            commonMenuMes2().textVars[0] = weaponMsgNo + 100;
                        if (mesId < 501)
                            mesId = 0;
                        commonMenuMes2().mesId = -1;
                        ClsMes_MakeMesWin(CommonMenuMes2, mesId);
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
                        flag = 1;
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
                            switch (int(itemShopKey2Frame->sellKind))
                            {
                            case 0:
                                shopParty->items[boardSpace] = itemId;
                                shopParty->itemCounts[boardSpace] = uint16_t(w.shopHaveItems->count);
                                break;
                            case 1:
                            {
                                int charaWeapon = boardSpace / 10;
                                int weaponSlots = boardSpace % 10;
                                memcpy(AddressOf(shopParty, charaWeapons[charaWeapon].weapons[weaponSlots]), w.shopHaveWeapons, 248);
                                shopParty->charaWeapons[charaWeapon].weapons[weaponSlots].weaponId = itemId;
                                if (shopMenu().heldGoods >= 0)
                                {
                                    w.shopParty->weaponSlots[charaWeapon] = weaponSlots;
                                    shopMenu().heldGoods = -1;
                                }
                                break;
                            }
                            case 2:
                                memcpy(AddressOf(shopParty, attachStock[boardSpace]), w.shopHaveAttach, 32);
                                shopParty->attachStock[boardSpace].itemId = itemId;
                                break;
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
                        int item = w.shopList[shopMenu().cursor].item;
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
                        int cell = boardSpace - bagFirstRow * 5;
                        switch (int(itemShopKey2Frame->buyKind))
                        {
                        case 0:
                            itemShopKey2Frame->iconData[0] = w.shopList[shopMenu().cursor].count;
                            shopItemFlags = Pointer<int>(w.shopItemFlags);
                            break;
                        case 1:
                        {
                            int cursor = shopMenu().cursor;
                            memcpy(AddressOf(itemShopKey2Frame, iconData[0]), AddressOf(w.shopList + cursor, count), 248);
                            shopItemFlags = w.shopWeaponFlags;
                            break;
                        }
                        case 2:
                        {
                            int cursor = shopMenu().cursor;
                            memcpy(AddressOf(itemShopKey2Frame, iconData[0]), AddressOf(w.shopList + cursor, count), 32);
                            shopItemFlags = w.shopAttachFlags;
                            break;
                        }
                        }
                        shopMenu().bagTab = itemShopKey2Frame->buyKind;
                        int cursor = shopMenu().cursor;
                        int goodsFirstRow = cursor / 5 - shopMenu().goodsFirstRow;
                        int n = cursor % 5;
                        ShopIconMove_IconMoveTarSet(g_ShopDataMove, boardSpace, cell, item, AddressOf(itemShopKey2Frame, iconData[0]), Float(n * 40 + 52), Float(goodsFirstRow * 40 + 148), 0);
                        if (cell < 0 || cell >= 20)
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
                        shopItemFlags[boardSpace] = 2;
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
                        int items = 0;
                        Pointer<WeaponHave> weaponHave;
                        switch (int(shopMenu().bagTab))
                        {
                        case 0:
                        {
                            int item = int16_t(cursor);
                            Pointer<CDngStatusData> shopParty = w.shopParty;
                            items = shopParty->items[item];
                            shopParty->items[item] = -1;
                            shopParty->itemCounts[item] = 0;
                            shopItemFlags = Pointer<int>(w.shopItemFlags);
                            break;
                        }
                        case 1:
                        {
                            int n = int16_t(cursor);
                            int n2 = n % 10;
                            weaponHave = AddressOf(w.shopParty, charaWeapons[n / 10].weapons[n2]);
                            items = weaponHave->weaponId;
                            shopItemFlags = w.shopWeaponFlags;
                            break;
                        }
                        case 2:
                        {
                            Pointer<CDngStatusData> shopParty = w.shopParty;
                            int n = int16_t(cursor);
                            items = shopParty->attachStock[n].itemId;
                            memset(AddressOf(shopParty, attachStock[n]), 0, 32);
                            shopItemFlags = w.shopAttachFlags;
                            break;
                        }
                        }
                        int calItemMoney = CalItemMoney(items, 1);
                        if (items >= 257)
                        {
                            calItemMoney += WeaponCalMoney(weaponHave, 1);
                            memset(weaponHave, 0, 248);
                        }
                        Pointer<CDngStatusData> shopParty = w.shopParty;
                        int money = shopParty->money + calItemMoney;
                        if (money >= 65535)
                            shopParty->money = 65535;
                        else
                            shopParty->money = money;
                        shopItemFlags[int16_t(cursor)] = 0;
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
        return flag;
    }

    // GetItemShopList(int): a leaf (no calls).
    DC_FUNCTION(0x1e68d0, "GetItemShopList__Fi", Pointer<uint16_t>, GetItemShopList, (int shopId))
    {
        return (ItemShopList2 + shopId * 40).as<uint16_t>();
    }

    // InitShopItemListData(SHOP_ITEMLIST *): it calls memset.
    DC_FUNCTION(0x1e68f0, "InitShopItemListData__FP13SHOP_ITEMLIST", void, InitShopItemListData, (Pointer<ShopListItem> shopListItem))
    {
        if (!shopListItem)
            return;
        shopListItem->itemId = 0;
        memset(AddressOf(shopListItem, gap002[2]), 0, 248);
    }

    // ShopIconMove::IconMoveTarSet(int, int, int, MENU_ITEMDATA *, float, float, int): it calls memcpy.
    DC_FUNCTION(0x1e6930, "IconMoveTarSet__12ShopIconMoveFiiiP13MENU_ITEMDATAffi", void, ShopIconMove_IconMoveTarSet, (Pointer<ShopIconMove> self, int slot, int cell, int item, int a4, Float x, Float y, int toBag))
    {
        self->toBag = toBag;
        self->item = item;
        self->slot = slot;
        self->cell = cell;
        memcpy(AddressOf(self, data), a4, 248);
        self->x = x;
        self->y = y;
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
        int x = fptosi(self->x);
        DrawIconParts(item2, x, fptosi(self->y), 0, 640, 128, level);
    }

    // GetItemMoney(int, int): a leaf (no calls).
    DC_FUNCTION(0x1e6ef0, "GetItemMoney__Fii", int, GetItemMoney, (int item, int sold))
    {
        if (sold)
            return int16_t(*Pointer<uint16_t>(item * 4 + 0x291a3e));
        return int16_t(*Pointer<uint16_t>(item * 4 + AddressOf(ext_func_info_3 + 51, no).address));
    }

    // ShopPolySetInit(int, int): it calls CCharacter::SetPosition, CCharacter::SetScale, CCharacter::SetRotation.
    DC_FUNCTION(0x1e7080, "ShopPolySetInit__Fii", void, ShopPolySetInit, (int a0, int shopId))
    {
        Frame<0x430> frame;
        Pointer<uint32_t> values(frame + 0x10);
        Pointer<uint32_t> values2(frame + 0x1c0);
        Pointer<FVector> position(frame + 0x400);
        Pointer<FVector> scale(frame + 0x410);
        Pointer<FVector> rotation(frame + 0x420);
        copyBlock(values, 0x2922f0, 432, 16);
        copyBlock(values2, 0x2924a0, 576, 32);
        position->x.bits = *Pointer<uint32_t>(shopId * 12 + (a0 * 216 + (frame + 0)) + 16);
        position->y.bits = *Pointer<uint32_t>(shopId * 12 + (a0 * 216 + (frame + 0)) + 20);
        position->z = 1.0f;
        position->w = 0.0f;
        int i = 0;
        for (;;)
        {
            if (i >= 4)
            {
                CCharacter_SetPosition(MenuCharaFrame, position);
                CCharacter_SetScale(MenuCharaFrame, scale);
                CCharacter_SetRotation(MenuCharaFrame, rotation);
                return;
            }
            loopTurned();
            values2[i + 148] = *Pointer<uint32_t>(shopId * 12 + (a0 * 216 + (frame + 0)) + 24);
            values2[i + 152] = *Pointer<uint32_t>(i * 4 + (shopId * 16 + (a0 * 288 + (frame + 0))) + 448);
            i++;
        }
    }

    // SetItemShopTalkMode(int, int): a leaf (no calls).
    DC_FUNCTION(0x1e71d0, "SetItemShopTalkMode__Fii", void, SetItemShopTalkMode, (int phase, int talkPhase))
    {
        if (phase >= 0)
            shopMenu().phase = phase;
        if (talkPhase >= 0)
            shopMenu().talkPhase = talkPhase;
        if (shopMenu().talkPhase != 1)
            return;
        commonMenuMes3().mesId = -1;
        shopMenu().messageNo = -1;
    }

    // ShopIconDraw(short *, unsigned char *, int, int, int, int, int, int): it calls DrawIconParts.
    DC_FUNCTION(0x1e7220, "ShopIconDraw__FPsPUciiiiii", void, ShopIconDraw, (Pointer<int16_t> a0, Pointer<char> a1, int a2, int a3, int a4, int z, int alpha, int a7))
    {
        uint32_t alpha2 = a7;
        int x = a3;
        int y = a4;
        for (int i = 0; turn(i < a2); i++)
        {
            DrawIconParts(a0[i], x, y, z, alpha, alpha2, uint8_t(a1[i]));
            x += 40;
            if (i % 5 == 4)
            {
                x = a3;
                y += 40;
            }
        }
    }

    // ShopCurDraw(int, int, int, int, int, int, int): it calls fptosi, DrawMenuWaku, DrawMenuVibeItem,
    // DrawMenuObjectVibe.
    DC_FUNCTION(0x1e74d0, "ShopCurDraw__Fiiiiiii", void, ShopCurDraw, (int a0, int a1, int cursor, int goodsFirstRow, int a4, int space, int alpha))
    {
        int x = (space << 5) + 64;
        int w = 38;
        Float f = 0;
        Float f2 = 0;
        int n = 0;
        int n2 = 0;
        if (a4 != 1)
        {
            if (!a4)
            {
                int n3 = cursor % 5;
                f = Float(a0 + n3 * 40);
                int n4 = cursor / 5 - goodsFirstRow;
                if (n4 < 0)
                    n4 = 0;
                if (n4 >= 4)
                    n4 = 3;
                f2 = Float(a1 + n4 * 40);
                if (shopMenu().sideColumn == 2)
                {
                    f = Float(a0 + 210);
                    f2 = Float(a1 + 140);
                }
                n = fptosi(f) + 30;
                n2 = fptosi(f2) - 10;
            }
        }
        else
        {
            f = Float(a0 + 144);
            f2 = Float(a1 + 158);
            n = fptosi(f) + 30;
            n2 = fptosi(f2) - 10;
            w = 100;
        }
        DrawMenuWaku(Float(n), Float(n2), w, 38, 0, world().stayTexture, alpha);
        if (space)
        {
            f += 34.0f;
            f2 += 20.0f;
        }
        Float cursorX = shopMenu().cursorX;
        shopMenu().cursorX = cursorX + (f - cursorX) / 4.0f;
        Float cursorY = shopMenu().cursorY;
        shopMenu().cursorY = cursorY + (f2 - cursorY) / 4.0f;
        if (space == 2)
        {
            int cursorX2 = fptosi(shopMenu().cursorX);
            DrawMenuVibeItem(cursorX2, fptosi(shopMenu().cursorY), 0, -14, alpha);
        }
        int x2 = fptosi(shopMenu().cursorX);
        DrawMenuObjectVibe(x2, fptosi(shopMenu().cursorY), 1, x);
        world().cursorVibeCnt++;
        if (world().cursorVibeCnt < 0x202fbf00)
            return;
        world().cursorVibeCnt = 0;
    }

    // ShopFadeoutDraw(): it calls FrameImageDraw.
    DC_FUNCTION(0x1e7ea0, "ShopFadeoutDraw__Fv", void, ShopFadeoutDraw, ())
    {
        int stepFrames = 0;
        int phase = shopMenu().phase;
        if (phase != 2)
        {
            if (phase == 1)
            {
                int phaseFrames = shopMenu().phaseFrames;
                stepFrames = 128 - phaseFrames * 3;
            }
        }
        else
        {
            int phaseFrames = shopMenu().phaseFrames;
            stepFrames = phaseFrames * 3 + 64;
        }
        if (stepFrames < 0)
            stepFrames = 0;
        if (stepFrames >= 129)
            stepFrames = 128;
        FrameImageDraw(64, stepFrames);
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
    DC_FUNCTION(0x1e7fa0, "ShopPersonReadStart__Fii", void, ShopPersonReadStart, (int a0, int shopId))
    {
        Frame<0x70> frame;
        Pointer<char> path(frame + 0x20);
        Pointer<uint8_t> size(frame + 0x6c);
        ItemShopGetPacFileName(a0, shopId, path);
        int menuCalcBufAlignment = MenuCalcBufAlignment(shopCashBuffer().base + (shopCashBuffer().used << 4));
        StartReadBG();
        if (!LoadFileBG(path, menuCalcBufAlignment, size))
            return;
        ReadBG();
        shopMenu().keeperState = 0;
    }

    // ShopPersonBuild(int, int): it calls ReadBGSync, ItemShopGetImgFileName, GetReadBGFile, GetPackFile,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX, CCharacter::Initialize,
    // CCharacter::LoadPackData and others.
    DC_FUNCTION(0x1e8040, "ShopPersonBuild__Fii", int, ShopPersonBuild, (int a0, int shopId))
    {
        Frame<0xe0> frame;
        Pointer<ShopPersonBuildFrame> shopPersonBuildFrame(frame + 0x0);
        Pointer<char> packFile(frame + 0x50);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x90);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x9c);
        Pointer<FVector> position(frame + 0xc0);
        if (!shopMenu().keeperState && ReadBGSync())
            return 0;
        ItemShopGetImgFileName(a0, shopId, packFile);
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        int data = readBGFile->data;
        int base = data + (((readBGFile->size >> 4) + 1) << 4);
        copyBlock(textureFileEntry, 0x292710, 36, 16);
        int keeperBlock = shopMenu().keeperBlock;
        textureFileEntry->slot = keeperBlock;
        textureFileEntry2->slot = keeperBlock;
        textureFileEntry2->name = GetPackFile2(data, packFile, AddressOf(shopPersonBuildFrame, buffer2Size));
        CTextureManager_DeleteTextureBlock(TexManager, shopMenu().keeperBlock);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        shopPersonBuildFrame->buffer2Size = edMenuBuffer().size - shopCashBuffer().size;
        int buffer2Size = shopPersonBuildFrame->buffer2Size;
        shopCashBuffer2().base = base;
        shopCashBuffer2().size = buffer2Size;
        shopCashBuffer2().used = 0;
        CCharacter_Initialize(MenuCharaFrame);
        CCharacter_LoadPackData2(MenuCharaFrame, data, 0x29d210 /* "info.cfg" */, ShopCashBuffer2, ShopCashBuffer2, 0);
        copyBytes(position, 0x292740, 16);
        CCharacter_SetPosition(MenuCharaFrame, position);
        ShopPolySetInit(a0, shopId);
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
        Pointer<FVector> ref(frame + 0x10);
        Pointer<FVector> pos(frame + 0x20);
        copyBytes(ref, 0x292750, 32);
        CCamera_SetRef(MenuCamera, ref);
        CCamera_SetPos(MenuCamera, pos);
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
    DC_FUNCTION(0x1e8370, "ShopPersonDraw__Fi", void, ShopPersonDraw, (int shopId))
    {
        MenuTextureReload(shopMenu().keeperBlock);
        MenuPolygonDraw(128, 0x1e82b0);
    }

    // ShopMasterVectorSet(int): it calls CCamera::GetPos, sceVu0CopyVector, CObject::GetRotation, sceVu0SubVector,
    // atan2f, AngleInterpolate, CCharacter::SetRotation.
    DC_FUNCTION(0x1e83b0, "ShopMasterVectorSet__Fi", void, ShopMasterVectorSet, (int a0))
    {
        Frame<0x60> frame;
        Pointer<FVector> pos(frame + 0x20);
        Pointer<FVector> vector(frame + 0x30);
        Pointer<FVector> rotation(frame + 0x40);
        Pointer<FVector> delta(frame + 0x50);
        if (a0 != 1 && !a0)
            CCamera_GetPos(MenuCamera, pos);
        sceVu0CopyVector(vector, AddressOf(MenuCharaFrame, posX));
        CObject_GetRotation2(MenuCharaFrame, rotation);
        sceVu0SubVector(delta, vector, pos);
        Float atan2f2 = atan2f(-delta->x, -delta->z);
        rotation->y = AngleInterpolate(rotation->y, atan2f2, 0.1f, 0);
        CCharacter_SetRotation(MenuCharaFrame, rotation);
    }

    // ChargeShopLimmitCheck(): a leaf (no calls).
    DC_FUNCTION(0x1e8620, "ChargeShopLimmitCheck__Fv", void, ChargeShopLimmitCheck, ())
    {
        int bagTab = int16_t(ChargeShopMax[int(shopMenu().bagTab)]);
        int goodsFirstRow = shopMenu().goodsFirstRow;
        int n = bagTab / 5;
        int n2 = n - 4;
        if (n2 < 0)
            n2 = 0;
        if (bagTab - 1 >= shopMenu().cursor || shopMenu().focus)
        {
            if (n2 >= goodsFirstRow)
                return;
            int goodsFirstRow2;
            for (;;)
            {
                goodsFirstRow2 = shopMenu().goodsFirstRow;
                if (n2 >= goodsFirstRow2)
                    break;
                loopTurned();
                shopMenu().goodsFirstRow--;
            }
            shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40);
            int goodsFirstRow3 = shopMenu().goodsFirstRow;
            Float f;
            if (goodsFirstRow3 >= 0)
                f = Float(goodsFirstRow3);
            else
            {
                Float f2 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
                f = f2 + f2;
            }
            shopMenu().scrollBarPos = 142.0f + 114.0f * f / Float(n);
            return;
        }
        int cursor;
        for (;;)
        {
            cursor = shopMenu().cursor;
            if (cursor < bagTab)
                break;
            loopTurned();
            shopMenu().cursor -= 5;
        }
        shopMenu().goodsFirstRow = cursor / 5 - 3;
        if (shopMenu().goodsFirstRow < 0)
            shopMenu().goodsFirstRow = 0;
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40);
        if (n <= 0)
            n = 4;
        int goodsFirstRow3 = shopMenu().goodsFirstRow;
        Float f;
        if (goodsFirstRow3 >= 0)
            f = Float(goodsFirstRow3);
        else
        {
            Float f2 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
            f = f2 + f2;
        }
        shopMenu().scrollBarPos = 142.0f + 114.0f * f / Float(n);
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
    DC_FUNCTION(0x1eb2d0, "CalItemMoney__Fii", int, CalItemMoney, (int item, int sold))
    {
        if (item < 81)
            return 0;
        return int16_t(GetItemMoney(item, sold));
    }

    // WeaponCalMoney(WEAPON_HAVE *, int): it calls CalItemMoney.
    DC_FUNCTION(0x1eb310, "WeaponCalMoney__FP11WEAPON_HAVEi", int, WeaponCalMoney, (Pointer<WeaponHave> weaponHave, int sold))
    {
        if (!weaponHave)
            return 0;
        int i = 0;
        for (int i2 = 0; turn(i2 < 6); i2++)
        {
            if (int(AddressOf(weaponHave, attach[i2]).address))
            {
                int itemId = weaponHave->attach[i2].itemId;
                if (itemId >= 81)
                    i += CalItemMoney(itemId, sold);
            }
        }
        return i;
    }

    // ItemShopLoop2(): it calls ReadBG, ItemShopKey2, ItemShopDraw2, ExitItemShop2.
    DC_FUNCTION(0x1ec120, "ItemShopLoop2__Fv", int, ItemShopLoop2, ())
    {
        ReadBG();
        int itemShopKey = ItemShopKey2();
        ItemShopDraw2();
        if (!itemShopKey)
            return itemShopKey;
        ExitItemShop2();
        return itemShopKey;
    }

    // GetNowMasterMsgNo2(int, int): it calls CheckBuyItemFunc2.
    DC_FUNCTION(0x1ed470, "GetNowMasterMsgNo2__Fii", int, GetNowMasterMsgNo2, (int a0, int shopId))
    {
        int n = a0 * 2000;
        int n2 = shopId * 5;
        int n3 = n2 * 20;
        int n4 = n + 2000 + n3;
        int phase = shopMenu().phase;
        switch (phase)
        {
        case 0:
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
        case 2:
        case 25:
            return n4 + 91;
        case 4:
            return n4 + 54;
        case 5:
            return n4 + 53;
        case 6:
            return n4 + 65;
        case 8:
            return n4 + 58;
        case 10:
        case 11:
            return n4 + 55;
        case 12:
        {
            int buyItemFunc = CheckBuyItemFunc2();
            if (buyItemFunc & 2)
                n4 = n + 2070 + n3;
            if (buyItemFunc & 4)
                n4 = n + 2071 + n3;
            if (buyItemFunc & 6)
                return n + 2072 + n3;
            return n4;
        }
        case 20:
            return n4 + 75;
        case 21:
            return n4 + 52;
        case 22:
            return n4 + 56;
        case 23:
            return n4 + 51;
        case 24:
            return n4 + 90;
        }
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
            int nowMasterMsgNo = GetNowMasterMsgNo2(a0, shopMenu().shopId);
            if (shopMenu().messageNo != nowMasterMsgNo || CGamePad_Down(GamePad, 96))
            {
                shopMenu().messageNo = nowMasterMsgNo;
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
        Pointer<FVector> scale(frame + 0x40);
        sceVu0CopyVector(vector, AddressOf(MenuCharaFrame, posX));
        CObject_GetScale(MenuCharaFrame, scale);
        vector->x -= 2.0f;
        vector->y += 0.85f * menuCharaFrame().shopTalkScale;
        vector->w = 1.0f;
        MGRotTransPers2D(intPoint, vector, 0);
        *intPoint2 = {intPoint->x, intPoint->y};
        ClsMes_AutoSet(CommonMenuMes3, intPoint2);
    }

    // ItemShopGetPacFileName(int, int, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x1eda80, "ItemShopGetPacFileName__FiiPc", void, ItemShopGetPacFileName, (int a0, int shopId, Pointer<char> a2))
    {
        Frame<0x110> frame;
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<uint8_t> bytes(frame + 0xb0);
        Pointer<uint8_t> bytes2(frame + 0xd0);
        copyBlock(values, 0x292850, 144, 16);
        strcpy(bytes, *Pointer<uint32_t>(shopId * 4 + (a0 * 72 + (frame + 0)) + 32));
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
    DC_FUNCTION(0x1edb60, "ItemShopGetImgFileName__FiiPc", void, ItemShopGetImgFileName, (int a0, int shopId, Pointer<char> a2))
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
                strcpy(a2, *Pointer<uint32_t>(shopId * 4 + (a0 * 72 + (frame + 0)) + 32));
                strcat(a2, 0x29d368 /* "01.img" */);
                return;
            }
        } while (turn(true));
    }
}
