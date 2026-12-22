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
        memset(w.shopFlags, 0, 120);
        memset(w.shopItemFlags, 0, 400);
        memset(w.shopWeaponFlags, 0, 240);
        memset(w.shopAttachFlags, 0, 160);
        w.shopList = CDataAlloc2_1_Alloc(0x1d900b0, 7560);
        memset(w.shopList, 0, 7560);
        w.itemShopHeld = CDataAlloc2_1_Alloc(0x1d900b0, 7560);
    }

    // void ShopCancelGoodReturn2(): s0 the held goods (from -1), s6 the bag's attachments (party + 0x84FC), sp + 0xA0
    // the bag's items (party + 0x4360, ids at + 0xE and counts at + 0xDC, halves), sp + 0xBC GetBoardSpace's kind.
    DC_FUNCTION(0x1ecf90, "ShopCancelGoodReturn2__Fv", void, ShopCancelGoodReturn2, ())
    {
        Frame<0xc0> frame;
        World &w = world();
        int i = -1;
        Member(ShopCancelGoodReturn2Frame, boardKind, frame + 0xbc) = -1;
        int shopParty = w.shopParty;
        int n = shopParty + 34044;
        uint32_t n2 = shopParty + 17248;
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            int n3 = i2 << 2;
            if (*Pointer<uint32_t>(w.shopItemFlags + n3) == 1)
            {
                i++;
                Pointer<ItemPack> itemPack((i2 << 1) + n2);
                int n4 = i * 252;
                Pointer<ShopGood>(w.itemShopHeld + n4)->item = itemPack->items[0];
                Pointer<ShopGood>(n4 + w.itemShopHeld)->count = int16_t(itemPack->counts[0]);
                itemPack->items[0] = 0;
                itemPack->counts[0] = 0;
                *Pointer<uint32_t>(w.shopItemFlags + n3) = 0;
            }
        }
        for (int i3 = 0; turn(i3 < 60); i3++)
        {
            int n5 = i3 << 2;
            if (*Pointer<uint32_t>(w.shopWeaponFlags + n5) == 1)
            {
                Pointer<WeaponHave> weaponHave(w.shopParty + i3 / 10 * 2728 + 17676 + i3 % 10 * 248);
                int weaponId = int16_t(weaponHave->weaponId);
                if (weaponId >= 257)
                {
                    i++;
                    Pointer<ShopGood> shopGood(w.itemShopHeld + i * 252);
                    shopGood->item = weaponId;
                    memcpy(shopGood.address + 4, weaponHave.address, 248);
                    InitHaveWep(weaponHave);
                    *Pointer<uint32_t>(w.shopWeaponFlags + n5) = 0;
                }
            }
        }
        for (int i4 = 0; turn(i4 < 40); i4++)
        {
            int n6 = i4 << 2;
            if (*Pointer<uint32_t>(w.shopAttachFlags + n6) == 1 && n)
            {
                i++;
                Pointer<AttachList> attachList(n + (i4 << 5));
                Pointer<ShopGood> shopGood2(w.itemShopHeld + i * 252);
                shopGood2->item = attachList->itemId;
                memcpy(shopGood2.address + 4, attachList.address, 32);
                InitHaveAttach(attachList);
                *Pointer<uint32_t>(w.shopAttachFlags + n6) = 0;
            }
        }
        int shopItemFlags = 0;
        for (int i5 = 0; turn(i5 < 30); i5++)
        {
            int n7 = i5 << 2;
            if (*Pointer<uint32_t>(w.shopFlags + n7) == 2)
            {
                int n8 = i5 * 252;
                int item = int16_t(Pointer<ShopGood>(w.shopList + n8)->item);
                if (item >= 81)
                {
                    int boardSpace = GetBoardSpace(item, frame + 0xbc);
                    if (boardSpace >= 0)
                    {
                        int boardKind = Member(ShopCancelGoodReturn2Frame, boardKind, frame + 0xbc);
                        if (boardKind != 2)
                        {
                            if (boardKind != 1)
                            {
                                if (!boardKind)
                                {
                                    Pointer<ItemPack> itemPack2((boardSpace << 1) + n2);
                                    itemPack2->items[0] = item;
                                    itemPack2->counts[0] = Pointer<ShopGood>(n8 + w.shopList)->count;
                                    shopItemFlags = w.shopItemFlags;
                                }
                            }
                            else
                            {
                                Pointer<WeaponHave> weaponHave2(w.shopParty + boardSpace / 10 * 2728 + 17676 + boardSpace % 10 * 248);
                                memcpy(weaponHave2.address, w.shopList + n8 + 4, 248);
                                weaponHave2->weaponId = item;
                                shopItemFlags = w.shopWeaponFlags;
                            }
                        }
                        else
                        {
                            Pointer<AttachList> attachList2(n + (boardSpace << 5));
                            memcpy(attachList2.address, w.shopList + n8 + 4, 32);
                            attachList2->itemId = item;
                            shopItemFlags = w.shopAttachFlags;
                        }
                        *Pointer<uint32_t>(shopItemFlags + (boardSpace << 2)) = 2;
                        memset(w.shopList + n8, 0, 252);
                        *Pointer<uint32_t>(w.shopFlags + n7) = 0;
                    }
                }
            }
        }
        int i6 = 0;
        int i7 = 0;
        for (;;)
        {
            if (i7 >= 30)
                return;
            loopTurned();
            int n9 = i7 * 252;
            if (int16_t(Pointer<ShopGood>(w.shopList + n9)->item) < 81)
            {
                if (i < i6)
                    return;
                *Pointer<uint32_t>(w.shopFlags + (i7 << 2)) = 1;
                int n10 = i6 * 252;
                memcpy(w.shopList + n9, w.itemShopHeld + n10, 252);
                Pointer<ShopGood>(w.shopList + n9)->item = Pointer<ShopGood>(w.itemShopHeld + n10)->item;
                i6++;
            }
            i7++;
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
        World &w = world();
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
        Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x62)).bits;
        Member(IntRect, y, frame + 0x74) = Float(Float::raw(0x14)).bits;
        int n3 = frame + 0x78;
        Member(IntRect, w, uint32_t(n3)) = Float(Float::raw(0x1a)).bits;
        int n4 = frame + 0x7c;
        Member(IntRect, h, uint32_t(n4)) = Float(Float::raw(0x18)).bits;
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
    DC_FUNCTION(0x1f0800, "ItemShopDraw2__Fv", void, ItemShopDraw2, ())
    {
        Frame<0x90> frame;
        World &w = world();
        setbilinear(0);
        MenuWorldTrans(0x1da08d0);
        int n = 64;
        int phase = int16_t(shopMenu().phase);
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
            MenuTextureReload(int16_t(shopMenu().townBlock));
            int personalRetMax = PersonalRetMax(shopMenu().bagTab);
            int bagFirstRow = shopMenu().bagFirstRow;
            Float bagScrollY = asFloat(shopMenu().bagScrollY);
            shopMenu().bagScrollY = (bagScrollY + (Float(127 - bagFirstRow * 40) - bagScrollY) / 4.0f).bits;
            int n2 = 360;
            int fptosi2 = fptosi(asFloat(shopMenu().bagScrollY));
            int n3 = 0;
            if (shopMenu().bagTab == 1)
                n3 = 2;
            DrawPerBoardDraw(n3, personalRetMax, 360, fptosi2, 129, 289, w.perBrdTexture, 128);
            CommonIconDraw(shopMenu().bagTab, personalRetMax, 362, fptosi2 + 6, 129, 289, 128);
            PersonalBoardOptionDraw(shopMenu().bagTab, personalRetMax, 340, 120, w.perBrdTexture, 128);
            CommonTrushDraw(562, 268, 128);
            CommonMoneyBoardDraw(355, 288, Pointer<CDngStatusData>(w.shopParty)->money, 128);
            DrawMoneyCheckBoard2(456, 288, 128);
            DrawItemShopBoard2(50, 120, 128);
            ChargeShopLRDraw(128);
            ShopIconMove_IconAutoMoveDraw(0x1d90280);
            ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 0);
            int focus = int16_t(shopMenu().focus);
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
            if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) >= 81)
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
                else
                {
                    int cursor = shopMenu().cursor;
                    if (int16_t(Pointer<ShopGood>(w.shopList + cursor * 252)->item) >= 82)
                        n4 = 1;
                }
            }
            int n6 = 0;
            if (int16_t(shopMenu().focus) == 2)
                n6 = 1;
            ShopCurDraw(n2, 132, shopMenu().cursor, goodsFirstRow, n6, n4, 128);
            DrawShopIcon(76, 42, 0, 128);
            int focus2 = int16_t(shopMenu().focus);
            if (focus2 != 1)
            {
                if (!focus2)
                {
                    int cursor2 = shopMenu().cursor;
                    int n7 = cursor2 * 252;
                    int item = int16_t(Pointer<ShopGood>(w.shopList + n7)->item);
                    if (item >= 81)
                    {
                        int n8 = 0;
                        if (*Pointer<uint32_t>(w.shopFlags + (cursor2 << 2)) == 2)
                            n8 = 1;
                        int n9 = n8;
                        int calItemMoney = CalItemMoney(item, n9);
                        if (item >= 257)
                            calItemMoney += WeaponCalMoney(w.shopList + n7 + 4, n9);
                        if (calItemMoney < 0)
                            calItemMoney = 1;
                        int n10 = cursor2 % 5;
                        int n11 = cursor2 / 5;
                        DrawBigSellTicket(n8, calItemMoney, n10 * 40 + 74, fptosi(6.0f + asFloat(shopMenu().goodsScrollY) + Float(n11 * 40)), 128);
                    }
                }
            }
            else if (int16_t(shopMenu().phase) == 14)
            {
                int bagTab = shopMenu().bagTab;
                int items = 0;
                if (bagTab != 1)
                {
                    if (bagTab != 2)
                    {
                        if (!bagTab)
                            items = int16_t(Pointer<ItemPack>(w.shopParty + 17248)->items[int(shopMenu().cursor)]);
                    }
                    else
                        items = int16_t(*Pointer<uint16_t>(w.shopParty + 34044 + (shopMenu().cursor << 5)));
                }
                else
                {
                    int cursor3 = shopMenu().cursor;
                    int n12 = cursor3 % 10;
                    items = int16_t(Pointer<WeaponHave>(w.shopParty + cursor3 / 10 * 2728 + 17676 + n12 * 248)->weaponId);
                }
                int fptosi3 = fptosi(6.0f + asFloat(shopMenu().bagScrollY));
                int calItemMoney2 = CalItemMoney(items, 1);
                if (items >= 257)
                {
                    int cursor4 = shopMenu().cursor;
                    int n13 = cursor4 % 10;
                    calItemMoney2 += WeaponCalMoney(w.shopParty + cursor4 / 10 * 2728 + 17676 + n13 * 248, 1);
                }
                if (calItemMoney2 <= 0)
                    calItemMoney2 = 1;
                int cursor5 = shopMenu().cursor;
                int n14 = cursor5 % 5;
                int n15 = cursor5 / 5;
                DrawBigSellTicket(1, calItemMoney2, n14 * 40 + 362, fptosi3 + n15 * 40, 128);
            }
            DrawSellTicket22(362, fptosi(6.0f + asFloat(shopMenu().bagScrollY)), 129, 289, 128);
            int fptosi4 = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c98)));
            int fptosi5 = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c9c)));
            MenuHelpWinDraw(fptosi4, fptosi5, asFloat(*Pointer<uint32_t>(0x2a2ca4)), asFloat(*Pointer<uint32_t>(0x2a2ca0)), 128);
            GetMainMenuRightHelpMsgLangOffset(frame + 0x84, frame + 0x88);
            commonMenuMes2().x = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c98)) + Float(int(Member(ItemShopDraw2Frame, helpMsgX, frame + 0x84))));
            commonMenuMes2().y = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c9c)) + Float(int(Member(ItemShopDraw2Frame, helpMsgY, frame + 0x88))));
        }
        if (int16_t(shopMenu().keeperState) == 2)
            ShopPersonDraw(int16_t(shopMenu().shopId));
        if (shopMenu().texturesLoaded)
        {
            MenuTextureReload(commonMenuMes2().fontTexture);
            ClsMes_Step(0x1da2350);
            ClsMes_DrawMesWin(0x1da2350);
            if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) < 81)
            {
                int n16 = frame + 0x60;
                Float focus2Mes = asFloat(itemShopFocusMes().focus2Mes);
                *Pointer<uint64_t>(n16) = *Pointer<uint64_t>(0x2929b0);
                Member(ItemShopDraw2Frame, focusMes[2], uint32_t(n16 + 8)) = focus2Mes.bits;
                int focusMes = Pointer<ItemShopDraw2Frame>(frame + 0)->focusMes[int16_t(shopMenu().focus)];
                if (atoraNameMes().mesId != focusMes)
                    ClsMes_MakeMesWin(0x1da52d0, focusMes);
                atoraNameMes().fitToText = 1;
                atoraNameMes().x = 180;
                atoraNameMes().y = 360;
                ClsMes_Step(0x1da52d0);
                ClsMes_DrawMesWin(0x1da52d0);
            }
            int phase2 = int16_t(shopMenu().phase);
            if (phase2 != 14 && phase2 != 13)
                commonMenuMes1().fitToText = 0;
            else
            {
                *Pointer<uint32_t>(frame + 0x8c) = *Pointer<uint32_t>(0x2a2008);
                int n17 = int16_t(*Pointer<uint16_t>((phase2 << 1) + (frame + 0) + 114));
                if (commonMenuMes1().mesId != n17)
                    ClsMes_MakeMesWin(0x1da0b90, n17);
                int n18 = frame + 0x70;
                Float lang4And5 = asFloat(itemShopMesOffsets().lang4And5);
                int lang6 = int16_t(itemShopMesOffsets().lang6);
                *Pointer<uint64_t>(n18) = *Pointer<uint64_t>(0x2929c0);
                *Pointer<uint32_t>(n18 + 8) = lang4And5.bits;
                *Pointer<uint16_t>(n18 + 12) = lang6;
                Pointer<ItemShopDraw2Frame> itemShopDraw2Frame((int16_t(shopMenu().language) << 1) + (frame + 0));
                commonMenuMes1().x = int8_t(itemShopDraw2Frame->mesOffsets[0]) + 300;
                commonMenuMes1().y = 190;
                if (int16_t(shopMenu().phase) == 14)
                    commonMenuMes1().x = int8_t(itemShopDraw2Frame->mesOffsets[1]) + 100;
                commonMenuMes1().fitToText = 1;
                ClsMes_Step(0x1da0b90);
                ClsMes_DrawMesWin(0x1da0b90);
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
        World &w = world();
        if (int16_t(self->item) < 81)
            return;
        int cell = int16_t(self->cell);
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
        Float f = Float(n5 - fptosi(asFloat(self->x))) / 4.0f;
        self->x = (asFloat(self->x) + f).bits;
        Float f2 = Float(n6 - fptosi(asFloat(self->y))) / 4.0f;
        self->y = (asFloat(self->y) + f2).bits;
        int i = 0;
        if (a2 || Float(abs(fptosi(asFloat(self->x) - Float(n5)))) < 4.0f)
        {
            self->x = Float(n5).bits;
            i = 1;
        }
        if (a2 || Float(abs(fptosi(asFloat(self->y) - Float(n6)))) < 4.0f)
        {
            self->y = Float(n6).bits;
            i++;
        }
        if (i >= 2)
        {
            int whatIsKindofItem = WhatIsKindofItem(int16_t(self->item));
            int n8 = 0;
            if (whatIsKindofItem != 1)
            {
                if (whatIsKindofItem != 2)
                {
                    if (!whatIsKindofItem)
                    {
                        if (self->toBag)
                        {
                            *Pointer<uint16_t>(frame + 0x7c) = self->item;
                            *Pointer<uint16_t>(frame + 0x7e) = self->data.weaponId;
                            CStockItem_SetItemToPos(w.shopBag, int16_t(self->slot), frame + 0x7c, frame + 0x7e);
                        }
                        else
                        {
                            int n7 = w.shopParty + 17248;
                            Element(CDngStatusData, items, uint32_t((int16_t(self->slot) << 1) + n7 + 14)) = self->item;
                            Element(CDngStatusData, itemCounts, uint32_t((int16_t(self->slot) << 1) + n7 + 220)) = self->data.weaponId;
                            n8 = w.shopItemFlags + (int16_t(self->slot) << 2);
                        }
                    }
                }
                else if (self->toBag)
                    CStockItem_SetAttachToPos(w.shopBag, int16_t(self->slot), self.address + 20);
                else
                {
                    Pointer<AttachList> attachList(w.shopParty + 34044);
                    memcpy(attachList.address + (int16_t(self->slot) << 5), self.address + 20, 32);
                    attachList[int16_t(self->slot)].itemId = self->item;
                    n8 = w.shopAttachFlags + (int16_t(self->slot) << 2);
                }
            }
            else if (self->toBag)
                CStockItem_SetWepToPos(w.shopBag, int16_t(self->slot), self.address + 20);
            else
            {
                int slot = int16_t(self->slot);
                int n9 = slot % 10;
                Pointer<WeaponHave> weaponHave(w.shopParty + slot / 10 * 2728 + 17676 + n9 * 248);
                memcpy(weaponHave.address, self.address + 20, 248);
                weaponHave->weaponId = self->item;
                n8 = w.shopWeaponFlags + (int16_t(self->slot) << 2);
            }
            if (w.shopNoInput)
                *Pointer<uint32_t>(n8) = 2;
            self->half02 = 65535;
            self->slot = 65535;
            self->cell = 65535;
            self->item = 65535;
            self->y = 0;
            self->x = 0;
            memset(self.address + 20, 0, 248);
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
        Pointer<HaveItem>(w.shopHaveItems)->source = 0;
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
        memset(0x1d90294, 0, 248);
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
    DC_FUNCTION(0x1e8490, "InitChargeShop__FPiii", void, InitChargeShop, (int a0, int a1, int a2))
    {
        World &w = world();
        if (a1 >= 100)
            a1 -= 100;
        ShopMenuInit(a0, a1, a2);
        shopMenu().cursor = 0;
        shopMenu().focus = 1;
        int n = int(shopMenu().cursor) % 5;
        shopMenu().cursorX = Float(n * 40 + 340).bits;
        shopMenu().cursorY = Float(120.0f).bits;
        w.shopBag = CSaveData_GetStockItem(w.saveDataPtr);
        int n2 = int16_t(*Pointer<uint16_t>(0x2a1ff0)) / 5;
        shopMenu().goodsFirstRow = 0;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(138 - goodsFirstRow * 40).bits;
        int goodsFirstRow2 = shopMenu().goodsFirstRow;
        Float f;
        if (goodsFirstRow2 >= 0)
            f = Float(goodsFirstRow2);
        else
        {
            Float f2 = Float(int((uint32_t(goodsFirstRow2) >> 1) | (goodsFirstRow2 & 1)));
            f = f2 + f2;
        }
        shopMenu().scrollBarPos = (142.0f + 114.0f * f / Float(n2)).bits;
        shopMenu().half174 = 0;
        GetMainMenuRightHelpWinLangOffset(0x2a2c98, 0x2a2c9c, 0x2a2ca4, 0x2a2ca0);
    }

    // int ChargeShopKey(): the charge shop's keys.
    DC_FUNCTION(0x1e8910, "ChargeShopKey__Fv", int, ChargeShopKey, ())
    {
        Frame<0x3c0> frame;
        World &w = world();
        int n, phase, bagTab, cursor, chargeSelectKey, focus, itemId, sideColumn, n2, bagTab2;
        int isEnableCharge, boardNowPosItemExist, n3, whoIsWeaponEquip, n4, source, kind, weaponId, itemId2, n5;
        int cursor2, goodsFirstRow, n6, n7, goodsFirstRow2, goodsFirstRow3, nowModeSpace, goodsFirstRow4, n8, cursor3;
        int bagTab3, n9, items = 0, n10, n11, cursor4, n12, n13, bagTab4, boardSpace;
        int bagFirstRow, n14, cursor5, n15, n16, n17, items2, attachVolumeForMsg, n18, cursor6;
        int itemId3, focus2, bagTab5, n19, n20, n21, bagTab6, n22;
        Pointer<HaveItem> shopHaveItems, shopHaveItems2;
        Float f, f2;
        Pointer<AttachList> attachList, attachList2;
        Pointer<WeaponHave> weaponHave, weaponHave2;
        Pointer<ItemInfo> commonItemInfo, commonItemInfo2, commonItemInfo3;
        n = 0;
        if (!shopMenu().texturesLoaded)
        {
            if (ReadBGSync())
                return 0;
            ShopTextureLoadFix();
            ShopPersonReadStart(0, int16_t(shopMenu().shopId));
            return 0;
        }
        phase = int16_t(shopMenu().phase);
        if (!phase)
        {
            if (!shopMenu().keeperState)
                shopMenu().keeperState = ShopPersonBuild(0, int16_t(shopMenu().shopId));
            bagTab = shopMenu().bagTab;
            cursor = shopMenu().cursor;
            chargeSelectKey = 0;
            focus = int16_t(shopMenu().focus);
            if (focus != 1)
            {
                if (!focus)
                    chargeSelectKey = ChargeSelectKey();
            }
            else
            {
                if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) < 81)
                {
                    BoardModeChangeKey();
                    PersonalBoardLimmitCheck();
                    ChargeShopLimmitCheck();
                }
                chargeSelectKey = PersonalBoardKeySub();
                if (!chargeSelectKey && CGamePad_Down(0x1cbc540, 64))
                {
                    itemId = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
                    sideColumn = shopMenu().sideColumn;
                    if (sideColumn != 1)
                    {
                        if (sideColumn == 2)
                        {
                            n2 = int16_t(itemId);
                            if (n2 < 81)
                                ComMenuSePlay(2);
                            else
                            {
                                if (IsEnableTrushThrow(n2))
                                {
                                    *Pointer<uint16_t>(0x1d900f4) = 1;
                                    *Pointer<uint32_t>(0x1d900f8) = 0;
                                    InitAllHaveData();
                                }
                                ComMenuSePlay(2);
                            }
                        }
                    }
                    else if (PersonalBoardItemGetorSwap(shopMenu().cursor))
                    {
                        shopHaveItems = Pointer<HaveItem>(w.shopHaveItems);
                        if (int16_t(shopHaveItems->itemId) >= 81)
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
                else if (!chargeSelectKey && CGamePad_Down(0x1cbc540, 128))
                {
                    bagTab2 = shopMenu().bagTab;
                    if (bagTab2 != 2)
                    {
                        if (!bagTab2)
                        {
                            SeitonItemBoard(w.shopParty + 17248);
                            SetMenuTrushMark(w.shopParty + 17248);
                        }
                    }
                    else
                        SeitonAttachBoard(w.shopParty + 34044);
                    ComMenuSePlay(1);
                }
                else if (!chargeSelectKey && CGamePad_Down(0x1cbc540, 16))
                {
                    isEnableCharge = 1;
                    if (shopMenu().sideColumn == 2)
                        ComMenuSePlay(2);
                    else if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) >= 81)
                        ComMenuSePlay(2);
                    else
                    {
                        boardNowPosItemExist = int16_t(SearchBoardNowPosItemExist(shopMenu().bagTab, shopMenu().cursor));
                        if (shopMenu().bagTab == 1)
                        {
                            n3 = int16_t(boardNowPosItemExist);
                            whoIsWeaponEquip = WhoIsWeaponEquip(n3);
                            if (n3 < 257)
                                ComMenuSePlay(2);
                            else
                            {
                                if (whoIsWeaponEquip == IsDefaultWeapon(n3))
                                {
                                    SetItemShopTalkMode(7, 1);
                                    isEnableCharge = 0;
                                }
                                if (int(shopMenu().cursor) % 10 == int8_t(Pointer<CDngStatusData>(whoIsWeaponEquip + w.shopParty)->weaponSlots[0]))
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
            if (CGamePad_Down(0x1cbc540, 32))
            {
                ComMenuSePlay(2);
                shopHaveItems2 = Pointer<HaveItem>(w.shopHaveItems);
                n4 = shopHaveItems2.address + 16;
                if (int16_t(shopHaveItems2->itemId) < 81)
                    SetItemShopTalkMode(24, 1);
                else
                {
                    source = shopHaveItems2->source;
                    if (source)
                    {
                        if (source == 1)
                            PersonalBoardItemCancel();
                    }
                    else
                    {
                        kind = shopHaveItems2->kind;
                        if (kind != 2)
                        {
                            if (kind != 1)
                            {
                                if (!kind)
                                    CStockItem_SetItemToPos(w.shopBag, shopHaveItems2->fromSlot, n4, shopHaveItems2.address + 18);
                            }
                            else
                            {
                                CStockItem_GetWeaponInfo(w.shopBag, shopHaveItems2->fromSlot, frame + 0x290);
                                weaponId = int16_t(Pointer<WeaponHave>(frame + 0x290)->weaponId);
                                CStockItem_SetWepToPos(w.shopBag, Pointer<HaveItem>(w.shopHaveItems)->fromSlot, w.shopHaveWeapons);
                                Pointer<HaveItem>(w.shopHaveItems)->itemId = weaponId;
                            }
                        }
                        else
                        {
                            CStockItem_GetAttachInfo(w.shopBag, shopHaveItems2->fromSlot, frame + 0x390);
                            itemId2 = int16_t(Pointer<AttachList>(frame + 0x390)->itemId);
                            CStockItem_SetAttachToPos(w.shopBag, Pointer<HaveItem>(w.shopHaveItems)->fromSlot, w.shopHaveAttach);
                            Pointer<HaveItem>(w.shopHaveItems)->itemId = itemId2;
                        }
                        if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) < 81)
                            InitAllHaveData();
                    }
                }
            }
            if (chargeSelectKey == 1)
            {
                shopMenu().focus = 0;
                n5 = shopMenu().goodsFirstRow + (int(shopMenu().cursor) / 5 - shopMenu().bagFirstRow);
                shopMenu().cursor = n5 * 5 + 4;
            }
            cursor2 = shopMenu().cursor;
            if (cursor != cursor2 || bagTab != shopMenu().bagTab)
            {
                goodsFirstRow = shopMenu().goodsFirstRow;
                n6 = int16_t(*Pointer<uint16_t>((shopMenu().bagTab << 1) + 0x2a1ff0)) / 5;
                n7 = n6 - 4;
                if (n7 < 0)
                    n7 = 0;
                if (n7 < goodsFirstRow)
                {
                    shopMenu().goodsFirstRow = cursor2 / 5 - 3;
                    if (shopMenu().goodsFirstRow < 0)
                        shopMenu().goodsFirstRow = 0;
                    goodsFirstRow2 = shopMenu().goodsFirstRow;
                    shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40).bits;
                    if (n6 <= 0)
                        n6 = 4;
                    goodsFirstRow3 = shopMenu().goodsFirstRow;
                    if (goodsFirstRow3 >= 0)
                        f = Float(goodsFirstRow3);
                    else
                    {
                        f2 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
                        f = f2 + f2;
                    }
                    shopMenu().scrollBarPos = (142.0f + 114.0f * f / Float(n6)).bits;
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
                                    if (!CGamePad_Down(0x1cbc540, 61440) && !CGamePad_AllOn(0x1cbc540))
                                        goto L1;
                                    shopMenu().phase = 0;
                                    ComMenuSePlay(2);
                                    commonMenuMes3().endCursor = 0;
                                    goto L1;
                                }
                                if (phase == 2)
                                {
                                    shopMenu().fadeLevel -= 8;
                                    if (int16_t(shopMenu().fadeLevel) <= 0)
                                        shopMenu().fadeLevel = 0;
                                    if (int(shopMenu().phaseFrames) < 27 || int16_t(shopMenu().fadeLevel) > 0)
                                        goto L1;
                                    n = 1;
                                    goto L1;
                                }
                                if (phase != 1)
                                    goto L1;
                                shopMenu().fadeLevel += 8;
                                if (int16_t(shopMenu().fadeLevel) >= 128)
                                    shopMenu().fadeLevel = 128;
                                if (int(shopMenu().phaseFrames) < 21 || !shopMenu().texturesLoaded || int16_t(shopMenu().fadeLevel) < 128)
                                    goto L1;
                                shopMenu().phase = 0;
                                goto L1;
                            }
                            commonMenuMes3().endCursor = 1;
                            if (CGamePad_Down(0x1cbc540, 61440))
                            {
                                shopMenu().phase = 0;
                                ComMenuSePlay(2);
                                commonMenuMes3().endCursor = 0;
                            }
                        }
                        commonMenuMes3().endCursor = 1;
                        if (CGamePad_Down(0x1cbc540, 96))
                        {
                            SetItemShopTalkMode(0, 0);
                            ComMenuSePlay(2);
                            commonMenuMes3().endCursor = 0;
                        }
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
                    {
                        shopMenu().phase = 0;
                        ComMenuSePlay(2);
                    }
                    else if (CGamePad_Down(0x1cbc540, 80))
                    {
                        if (int16_t(shopDataMove().boardSlot) >= 0)
                        {
                            ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 1);
                            shopDataMove().half02 = 65535;
                            shopDataMove().destSlot = 65535;
                            shopDataMove().boardSlot = 65535;
                            shopDataMove().item = 65535;
                            shopDataMove().y = 0;
                            shopDataMove().x = 0;
                            memset(0x1d90294, 0, 248);
                        }
                        nowModeSpace = CStockItem_GetNowModeSpace(w.shopBag, shopMenu().bagTab);
                        goodsFirstRow4 = shopMenu().goodsFirstRow;
                        n8 = nowModeSpace - goodsFirstRow4 * 5;
                        cursor3 = int16_t(uint16_t(shopMenu().cursor));
                        bagTab3 = shopMenu().bagTab;
                        if (bagTab3 != 1)
                        {
                            if (bagTab3 != 2)
                            {
                                if (!bagTab3)
                                {
                                    n9 = (int16_t(cursor3) << 1) + (w.shopParty + 17248);
                                    items = int16_t(Element(CDngStatusData, items, uint32_t(n9 + 14)));
                                    Member(ChargeShopKeyFrame, iconData[0], frame + 0x90) = int16_t(Element(CDngStatusData, itemCounts, uint32_t(n9 + 220)));
                                    printf(int(0x29d230), int(Member(ChargeShopKeyFrame, iconData[0], frame + 0x90)));
                                    Element(CDngStatusData, items, uint32_t(n9 + 14)) = 65535;
                                    Element(CDngStatusData, itemCounts, uint32_t(n9 + 220)) = 0;
                                }
                            }
                            else
                            {
                                attachList = Pointer<AttachList>(w.shopParty + 34044 + (int16_t(cursor3) << 5));
                                items = int16_t(attachList->itemId);
                                memcpy(frame + 0x90, attachList.address, 32);
                                memset(attachList.address, 0, 32);
                            }
                        }
                        else
                        {
                            n10 = int16_t(cursor3);
                            n11 = n10 % 10;
                            weaponHave = Pointer<WeaponHave>(w.shopParty + n10 / 10 * 2728 + 17676 + n11 * 248);
                            items = int16_t(weaponHave->weaponId);
                            memcpy(frame + 0x90, weaponHave.address, 248);
                            memset(weaponHave.address, 0, 248);
                        }
                        cursor4 = shopMenu().cursor;
                        n12 = cursor4 / 5 - shopMenu().bagFirstRow;
                        n13 = cursor4 % 5;
                        ShopIconMove_IconMoveTarSet(0x1d90280, nowModeSpace, n8, items, frame + 0x90, Float(n13 * 40 + 342), Float(n12 * 40 + 148), 1);
                        if (n8 < 0 || n8 >= 20)
                        {
                            ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 1);
                            shopDataMove().half02 = 65535;
                            shopDataMove().destSlot = 65535;
                            shopDataMove().boardSlot = 65535;
                            shopDataMove().item = 65535;
                            shopDataMove().y = 0;
                            shopDataMove().x = 0;
                            memset(0x1d90294, 0, 248);
                        }
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(1);
                    }
                }
                else if (CGamePad_Down(0x1cbc540, 80))
                {
                    if (int16_t(shopDataMove().boardSlot) >= 0)
                    {
                        ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 1);
                        shopDataMove().half02 = 65535;
                        shopDataMove().destSlot = 65535;
                        shopDataMove().boardSlot = 65535;
                        shopDataMove().item = 65535;
                        shopDataMove().y = 0;
                        shopDataMove().x = 0;
                        memset(0x1d90294, 0, 248);
                    }
                    Member(ChargeShopKeyFrame, goodItem, frame + 0x3bc) = 0;
                    memset(frame + 0x190, 0, 248);
                    bagTab4 = shopMenu().bagTab;
                    if (bagTab4 != 1)
                    {
                        if (bagTab4 != 2)
                        {
                            if (!bagTab4)
                            {
                                Member(ChargeShopKeyFrame, goodCount, frame + 0x3be) = 0;
                                CStockItem_SetItemToPos(w.shopBag, shopMenu().cursor, frame + 0x3bc, frame + 0x3be);
                                Member(ChargeShopKeyFrame, bagData[0], frame + 0x190) = int16_t(Member(ChargeShopKeyFrame, goodCount, frame + 0x3be));
                            }
                        }
                        else
                        {
                            CStockItem_SetAttachToPos(w.shopBag, shopMenu().cursor, frame + 0x190);
                            Member(ChargeShopKeyFrame, goodItem, frame + 0x3bc) = Member(ChargeShopKeyFrame, bagData[0], frame + 0x190);
                        }
                    }
                    else
                    {
                        CStockItem_SetWepToPos(w.shopBag, shopMenu().cursor, frame + 0x190);
                        Member(ChargeShopKeyFrame, goodItem, frame + 0x3bc) = Member(ChargeShopKeyFrame, bagData[0], frame + 0x190);
                    }
                    boardSpace = GetBoardSpace(int16_t(Member(ChargeShopKeyFrame, goodItem, frame + 0x3bc)), frame + 0x3b8);
                    bagFirstRow = shopMenu().bagFirstRow;
                    n14 = boardSpace - bagFirstRow * 5;
                    cursor5 = shopMenu().cursor;
                    n15 = cursor5 / 5 - shopMenu().goodsFirstRow;
                    n16 = cursor5 % 5;
                    ShopIconMove_IconMoveTarSet(0x1d90280, boardSpace, n14, int16_t(Member(ChargeShopKeyFrame, goodItem, frame + 0x3bc)), frame + 0x190, Float(n16 * 40 + 52), Float(n15 * 40 + 148), 0);
                    if (n14 < 0 || n14 >= 20)
                    {
                        ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 1);
                        shopDataMove().half02 = 65535;
                        shopDataMove().destSlot = 65535;
                        shopDataMove().boardSlot = 65535;
                        shopDataMove().item = 65535;
                        shopDataMove().y = 0;
                        shopDataMove().x = 0;
                        memset(0x1d90294, 0, 248);
                    }
                    SetItemShopTalkMode(0, 0);
                    ComMenuSePlay(1);
                }
                else if (CGamePad_Down(0x1cbc540, 32))
                {
                    shopMenu().phase = 0;
                    ComMenuSePlay(2);
                }
            }
            else
            {
                commonMenuMes3().endCursor = 1;
                if (CGamePad_Down(0x1cbc540, 96))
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
            if (CGamePad_Down(0x1cbc540, 64))
            {
                SetItemShopTalkMode(0, 0);
                ComMenuSePlay(1);
                commonMenuMes3().endCursor = 0;
            }
            else if (CGamePad_Down(0x1cbc540, 32))
            {
                SetItemShopTalkMode(25, 1);
                ComMenuSePlay(2);
                commonMenuMes3().endCursor = 0;
            }
        }
    L1:
        n17 = 0;
        items2 = 0;
        attachVolumeForMsg = 0;
        n18 = -1;
        cursor6 = shopMenu().cursor;
        itemId3 = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
        if (itemId3 >= 81)
        {
            items2 = itemId3;
            commonItemInfo = Pointer<ItemInfo>(GetCommonItemInfo(itemId3));
            if (commonItemInfo)
                n17 = int16_t(commonItemInfo->message) + 500;
            attachVolumeForMsg = GetAttachVolumeForMsg(w.shopHaveAttach);
            if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) == 90)
                n18 = int16_t(Pointer<AttachList>(w.shopHaveAttach)->weaponId) + 100;
        }
        focus2 = int16_t(shopMenu().focus);
        if (focus2 != 1)
        {
            if (!focus2)
            {
                bagTab5 = shopMenu().bagTab;
                if (bagTab5 != 2)
                {
                    if (bagTab5 != 1)
                    {
                        if (!bagTab5)
                            items2 = int16_t(Pointer<CStockItem>(w.shopBag)->items[cursor6]);
                    }
                    else
                    {
                        n19 = cursor6 * 248;
                        commonItemInfo2 = Pointer<ItemInfo>(GetCommonItemInfo(int16_t(Pointer<WeaponHave>(n19 + w.shopBag + 240)->weaponId)));
                        if (commonItemInfo2)
                            items2 = int16_t(commonItemInfo2->message);
                        else
                            items2 = -1;
                        if (items2 >= 257)
                            attachVolumeForMsg = int16_t(Member(WeaponHave, level, uint32_t(n19 + w.shopBag + 242)));
                    }
                }
                else
                {
                    n20 = cursor6 << 5;
                    n21 = n20 + w.shopBag;
                    items2 = int16_t(Pointer<AttachList>(n21 + 7680)->itemId);
                    if (items2 >= 81)
                    {
                        n17 = items2 + 500;
                        attachVolumeForMsg = GetAttachVolumeForMsg(n21 + 7680);
                        if (items2 == 90)
                            n18 = int16_t(*Pointer<uint16_t>(n20 + w.shopBag + 7682)) + 100;
                    }
                }
            }
        }
        else
        {
            bagTab6 = shopMenu().bagTab;
            if (bagTab6 == 2)
            {
                attachList2 = Pointer<AttachList>(w.shopParty + 34044 + (cursor6 << 5));
                items2 = int16_t(attachList2->itemId);
                if (items2 >= 81)
                {
                    n17 = items2 + 500;
                    attachVolumeForMsg = GetAttachVolumeForMsg(attachList2);
                    if (items2 == 90)
                        n18 = int16_t(attachList2->weaponId) + 100;
                }
            }
            else if (bagTab6 != 1)
            {
                if (!bagTab6)
                {
                    items2 = int16_t(Pointer<CDngStatusData>(w.shopParty)->items[cursor6]);
                    if (items2 >= 132)
                        n17 = items2 + 500;
                }
            }
            else
            {
                n22 = cursor6 % 10;
                weaponHave2 = Pointer<WeaponHave>(w.shopParty + cursor6 / 10 * 2728 + 17676 + n22 * 248);
                commonItemInfo3 = Pointer<ItemInfo>(GetCommonItemInfo(int16_t(weaponHave2->weaponId)));
                if (commonItemInfo3)
                    items2 = int16_t(commonItemInfo3->message);
                else
                    items2 = -1;
                if (items2 >= 0)
                {
                    n17 = items2 + 500;
                    attachVolumeForMsg = int16_t(weaponHave2->level);
                }
            }
            if (shopMenu().sideColumn == 2)
                n17 = 1000;
        }
        if (items2 > 0)
            n17 = items2 + 500;
        if (commonMenuMes2().mesId == n17 && (n18 <= 0 || commonMenuMes2().textVars[0] == n18) && commonMenuMes2().number == attachVolumeForMsg)
            return n;
        commonMenuMes2().numberSigned = 1;
        commonMenuMes2().number = attachVolumeForMsg;
        if (n18 > 0)
            commonMenuMes2().textVars[0] = n18;
        if (n17 < 501)
            n17 = 0;
        printf(int(0x29d248), n17);
        commonMenuMes2().mesId = -1;
        ClsMes_MakeMesWin(0x1da2350, n17);
        return n;
    }

    // int ChargeSelectKey(): the charge shop's selection keys.
    DC_FUNCTION(0x1e9ee0, "ChargeSelectKey__Fv", int, ChargeSelectKey, ())
    {
        Frame<0x190> frame;
        World &w = world();
        if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) < 81 && BoardModeChangeKey())
        {
            PersonalBoardLimmitCheck();
            ChargeShopLimmitCheck();
        }
        int n = int16_t(*Pointer<uint16_t>((shopMenu().bagTab << 1) + 0x2a1ff0));
        if (CGamePad_Down(0x1cbc540, 4096))
        {
            shopMenu().cursor -= 5;
            int cursor = shopMenu().cursor;
            if (cursor < 0)
                shopMenu().cursor = cursor + 5;
            int goodsFirstRow = shopMenu().goodsFirstRow;
            if (int(shopMenu().cursor) / 5 < goodsFirstRow)
                shopMenu().goodsFirstRow = goodsFirstRow - 1;
        }
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            int cursor2 = shopMenu().cursor;
            if (cursor2 < n - 5)
                shopMenu().cursor = cursor2 + 5;
            if (shopMenu().goodsFirstRow + 3 < int(shopMenu().cursor) / 5)
                shopMenu().goodsFirstRow++;
        }
        if (CGamePad_Down(0x1cbc540, 32768))
        {
            int cursor3 = shopMenu().cursor;
            if (cursor3 % 5)
                shopMenu().cursor = cursor3 - 1;
        }
        if (CGamePad_Down(0x1cbc540, 8192))
        {
            int cursor4 = shopMenu().cursor;
            if (cursor4 % 5 == 4)
            {
                shopMenu().focus = 1;
                int n2 = shopMenu().bagFirstRow + (int(shopMenu().cursor) / 5 - shopMenu().goodsFirstRow);
                shopMenu().cursor = n2 * 5;
            }
            else
                shopMenu().cursor = cursor4 + 1;
        }
        if (!shopMenu().focus)
        {
            int n3 = 2;
            memcpy(frame + 0x40, w.shopHaveItems, 20);
            if (CGamePad_Down(0x1cbc540, 64))
            {
                int itemId = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
                if (itemId >= 81 && !IsEnableCharge(itemId))
                {
                    ComMenuSePlay(2);
                    SetItemShopTalkMode(7, 1);
                    return 0;
                }
                int bagTab = shopMenu().bagTab;
                int whatIsKindofItem = WhatIsKindofItem(int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId));
                if (bagTab != whatIsKindofItem && whatIsKindofItem != -1)
                    n3 = 2;
                else
                {
                    if (bagTab != 2)
                    {
                        if (bagTab != 1)
                        {
                            if (!bagTab)
                            {
                                int shopHaveItems = w.shopHaveItems;
                                CStockItem_SetItemToPos(w.shopBag, shopMenu().cursor, shopHaveItems + 16, shopHaveItems + 18);
                            }
                        }
                        else
                        {
                            CStockItem_SetWepToPos(w.shopBag, shopMenu().cursor, w.shopHaveWeapons);
                            int weaponId = int16_t(Pointer<WeaponHave>(w.shopHaveWeapons)->weaponId);
                            if (weaponId < 81)
                            {
                                Pointer<HaveItem>(w.shopHaveItems)->itemId = 65535;
                                InitHaveWep(w.shopHaveWeapons);
                                shopMenu().heldGoods = -1;
                            }
                            else
                                Pointer<HaveItem>(w.shopHaveItems)->itemId = weaponId;
                        }
                    }
                    else
                    {
                        CStockItem_SetAttachToPos(w.shopBag, shopMenu().cursor, w.shopHaveAttach);
                        int itemId2 = int16_t(Pointer<AttachList>(w.shopHaveAttach)->itemId);
                        if (itemId2 < 81)
                        {
                            Pointer<HaveItem>(w.shopHaveItems)->itemId = 65535;
                            InitHaveAttach(w.shopHaveAttach);
                            shopMenu().heldGoods = -1;
                        }
                        else
                            Pointer<HaveItem>(w.shopHaveItems)->itemId = itemId2;
                    }
                    Pointer<HaveItem>(w.shopHaveItems)->source = 0;
                }
                Pointer<HaveItem> shopHaveItems2(w.shopHaveItems);
                if (int16_t(shopHaveItems2->itemId) < 81)
                    InitAllHaveData();
                else
                {
                    shopHaveItems2->source = 0;
                    Pointer<HaveItem>(w.shopHaveItems)->kind = shopMenu().bagTab;
                    Pointer<HaveItem>(w.shopHaveItems)->fromSlot = shopMenu().cursor;
                    n3 = 1;
                }
                if (!memcmp(frame + 0x40, w.shopHaveItems, 20) && n3 == 2)
                    ComMenuSePlay(2);
                else
                    ComMenuSePlay(1);
            }
            else if (CGamePad_Down(0x1cbc540, 16))
            {
                if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) >= 81)
                {
                    ComMenuSePlay(2);
                    return 0;
                }
                int n4 = 1;
                int bagTab2 = shopMenu().bagTab;
                if (bagTab2 != 1)
                {
                    if (bagTab2 != 2)
                    {
                        if (!bagTab2)
                            CStockItem_GetItemInfo(w.shopBag, shopMenu().cursor, frame + 0x18c, frame + 0x18e);
                    }
                    else
                    {
                        CStockItem_GetAttachInfo(w.shopBag, shopMenu().cursor, frame + 0x60);
                        Member(ChargeSelectKeyFrame, goodItem, frame + 0x18c) = Pointer<AttachList>(frame + 0x60)->itemId;
                    }
                }
                else
                {
                    CStockItem_GetWeaponInfo(w.shopBag, shopMenu().cursor, frame + 0x80);
                    Member(ChargeSelectKeyFrame, goodItem, frame + 0x18c) = Pointer<WeaponHave>(frame + 0x80)->weaponId;
                }
                GetBoardSpace(int16_t(Member(ChargeSelectKeyFrame, goodItem, frame + 0x18c)), frame + 0x184);
                Member(ChargeSelectKeyFrame, modeMaxNum, frame + 0x188) = 0;
                int i = 0;
                int packSize = 0;
                GetNowModeMaxNum(shopMenu().bagTab, frame + 0x188);
                int boardKind = Member(ChargeSelectKeyFrame, boardKind, frame + 0x184);
                if (boardKind != 2)
                {
                    if (boardKind != 1)
                    {
                        if (!boardKind)
                        {
                            Pointer<CDngStatusData> shopParty(w.shopParty);
                            int n5 = shopParty.address + 17248;
                            packSize = int8_t(shopParty->packSize);
                            for (int i2 = 0; turn(i2 < 3); i2++)
                            {
                                int n6 = (i2 << 1) + n5;
                                if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n6 + 2))) >= 132)
                                    i += int16_t(Element(CDngStatusData, slotCounts, uint32_t(n6 + 8)));
                            }
                            for (int i3 = 0; turn(i3 < packSize); i3++)
                            {
                                if (int16_t(Element(CDngStatusData, items, uint32_t((i3 << 1) + n5 + 14))) >= 132)
                                    i++;
                            }
                        }
                    }
                    else
                    {
                        packSize = 10;
                        int n7 = WhoIsWeaponEquip(int16_t(Member(ChargeSelectKeyFrame, goodItem, frame + 0x18c))) * 2728;
                        Pointer<WeaponHave> weaponHave(w.shopParty + n7 + 17676);
                        for (int i4 = 0; turn(i4 < 10); i4++)
                        {
                            if (int16_t(weaponHave[i4].weaponId) >= 257)
                                i++;
                        }
                    }
                }
                else
                {
                    packSize = 40;
                    Pointer<AttachList> attachList(w.shopParty + 34044);
                    for (int i5 = 0; turn(i5 < 40); i5++)
                    {
                        if (int16_t(attachList[i5].itemId) >= 81)
                            i++;
                    }
                }
                if (int16_t(shopDataMove().item) > 0)
                    i++;
                if (i >= packSize)
                    Member(ChargeSelectKeyFrame, modeMaxNum, frame + 0x188) = 1;
                if (Member(ChargeSelectKeyFrame, modeMaxNum, frame + 0x188) && int16_t(Member(ChargeSelectKeyFrame, goodItem, frame + 0x18c)) >= 81)
                {
                    n4 = 0;
                    SetItemShopTalkMode(10, 1);
                }
                if (int16_t(Member(ChargeSelectKeyFrame, goodItem, frame + 0x18c)) < 81)
                {
                    n4 = 0;
                    SetItemShopTalkMode(0, 0);
                }
                if (n4)
                {
                    shopMenu().phase = 18;
                    ComMenuSePlay(1);
                }
                else
                    ComMenuSePlay(2);
            }
            else if (CGamePad_Down(0x1cbc540, 128))
            {
                int bagTab3 = shopMenu().bagTab;
                if (bagTab3 != 2)
                {
                    if (bagTab3 != 1 && !bagTab3)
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
                if (*Pointer<uint32_t>(w.shopWeaponFlags + i3 * 40 + (i4 << 2)) == 1)
                {
                    weaponHave = Pointer<WeaponHave>(w.shopParty + i3 * 2728 + 17676 + i4 * 248);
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
                int n = i2 * 252;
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
                memset(w.shopList + i * 252, 0, 252);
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
            if (int16_t(*Pointer<uint16_t>(n2 + i * 248)) == 5)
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
            shopGood = Pointer<ShopGood>(w.shopList + i2 * 252);
            if (int16_t(shopGood->item) == 5)
            {
                n3 = i2 << 2;
                if (*Pointer<uint32_t>(w.shopFlags + n3) == 1)
                {
                    memset(shopGood.address, 0, 252);
                    *Pointer<uint32_t>(w.shopFlags + n3) = 0;
                    return;
                }
            }
            i2++;
        }
    }

    // int CheckSideKey2(): the item shop's side keys.
    DC_FUNCTION(0x1ec170, "CheckSideKey2__Fv", void, CheckSideKey2, ())
    {
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 36864))
        {
            shopMenu().focus = 0;
            shopMenu().sideColumn = 1;
            int n = shopMenu().goodsFirstRow + 3;
            shopMenu().cursor = n * 5 + 3;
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
            return;
        shopMenu().focus = 1;
        int n4 = shopMenu().bagFirstRow + 3;
        shopMenu().cursor = n4 * 5;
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
                    *Pointer<uint32_t>(w.shopWeaponFlags + i2 * 40 + (i3 << 2)) = 2;
                else
                    *Pointer<uint32_t>(w.shopWeaponFlags + i2 * 40 + (i3 << 2)) = 0;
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
                    Pointer<ShopGood>(i * 252 + w.shopList)->count = itemDataToHaveCopy;
                }
                else if (whatIsKindofItem != 2)
                {
                    if (whatIsKindofItem != 1)
                        memset(w.shopList + i * 252, 0, 252);
                    else
                        WepDataListToHaveCopy(n, w.shopList + i * 252 + 4);
                }
                else
                {
                    int n2 = i * 252;
                    AttachDataListToHaveCopy(n, w.shopList + n2 + 4);
                    if (n >= 91 && n < 95)
                        Pointer<AttachList>(n2 + w.shopList)->values[n - 89] = 1;
                }
                Pointer<ShopGood>(w.shopList + i * 252)->item = n;
                *Pointer<uint32_t>(w.shopFlags + (i << 2)) = 1;
            }
            else
            {
                memset(w.shopList + i * 252, 0, 252);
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
            memset(w.shopList + i2 * 252, 0, 252);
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
        shopMenu().goodsScrollY = Float(126 - goodsFirstRow2 * 40).bits;
        shopMenu().cursorX = Float(86.0f).bits;
        shopMenu().cursorY = Float(152.0f).bits;
        int n = int(shopMenu().cursor) % 5;
        shopMenu().cursorX = Float(n * 40 + 340).bits;
        shopMenu().cursorY = Float(120.0f).bits;
        GetMainMenuRightHelpWinLangOffset(0x2a2c98, 0x2a2c9c, 0x2a2ca4, 0x2a2ca0);
    }

    // void ItemShopSelectKey2(): the item shop's selection keys.
    DC_FUNCTION(0x1ee280, "ItemShopSelectKey2__Fv", void, ItemShopSelectKey2, ())
    {
        Frame<0x290> frame;
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 4096))
        {
            shopMenu().cursor -= 5;
            int cursor = shopMenu().cursor;
            if (cursor < 0)
                shopMenu().cursor = cursor + 5;
            int goodsFirstRow = shopMenu().goodsFirstRow;
            if (int(shopMenu().cursor) / 5 < goodsFirstRow)
                shopMenu().goodsFirstRow = goodsFirstRow - 1;
        }
        if (CGamePad_Down(0x1cbc540, 16384))
        {
            int cursor2 = shopMenu().cursor;
            if (cursor2 >= 25)
                shopMenu().focus = 2;
            else
                shopMenu().cursor = cursor2 + 5;
            if (shopMenu().goodsFirstRow + 3 < int(shopMenu().cursor) / 5)
                shopMenu().goodsFirstRow++;
        }
        if (CGamePad_Down(0x1cbc540, 32768))
        {
            int cursor3 = shopMenu().cursor;
            if (cursor3 % 5)
                shopMenu().cursor = cursor3 - 1;
        }
        if (CGamePad_Down(0x1cbc540, 8192))
        {
            int cursor4 = shopMenu().cursor;
            if (cursor4 % 5 == 4)
            {
                shopMenu().focus = 1;
                int n = shopMenu().bagFirstRow + (int(shopMenu().cursor) / 5 - shopMenu().goodsFirstRow);
                shopMenu().cursor = n * 5;
            }
            else
                shopMenu().cursor = cursor4 + 1;
        }
        if (!shopMenu().focus && int(shopMenu().cursor) >= 31)
        {
            for (;;)
            {
                int cursor5 = shopMenu().cursor;
                if (cursor5 < 31)
                {
                    shopMenu().goodsFirstRow = cursor5 / 5 - 2;
                    shopMenu().focus = 2;
                    return;
                }
                loopTurned();
                shopMenu().cursor -= 5;
            }
        }
        if (CGamePad_Down(0x1cbc540, 64))
        {
            shopMenu().keyHandled = 1;
            int cursor6 = shopMenu().cursor;
            int n2 = cursor6 << 2;
            int n3 = cursor6 * 252;
            if (int16_t(Pointer<ShopGood>(w.shopList + n3)->item) < 81 && int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) < 81)
            {
                ComMenuSePlay(2);
                return;
            }
            int isEnableCharge = IsEnableCharge(int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId));
            if (isEnableCharge)
            {
                int itemId = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
                if (itemId >= 132)
                {
                    Pointer<UseItemData> itemData(GetItemData(itemId));
                    if (itemData)
                    {
                        if (int16_t(itemData->kind) & 16)
                            isEnableCharge = 0;
                        if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) == 185)
                            isEnableCharge = 0;
                    }
                }
                if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) == 268 && !GetMenuHebikiriFlag())
                    isEnableCharge = 0;
            }
            if (int(shopMenu().heldGoods) >= 0)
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
            int n4 = *Pointer<uint32_t>(w.shopFlags + n2);
            int source = Pointer<HaveItem>(w.shopHaveItems)->source;
            memset(frame + 0x90, 0, 496);
            Pointer<ShopGood> shopGood(w.shopList + n3);
            int whatIsKindofItem = WhatIsKindofItem(int16_t(shopGood->item));
            Member(ItemShopSelectKey2Frame, goodItem, frame + 0x280) = int16_t(shopGood->item);
            if (whatIsKindofItem != 2)
            {
                if (whatIsKindofItem != 1)
                {
                    if (whatIsKindofItem)
                        InitShopItemListData(shopGood);
                    else
                        Member(ItemShopSelectKey2Frame, goodCount, frame + 0x90) = shopGood->count;
                }
                else
                    memcpy(frame + 0x90, shopGood.address + 4, 248);
            }
            else
                memcpy(frame + 0x90, shopGood.address + 4, 32);
            int whatIsKindofItem2 = WhatIsKindofItem(int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId));
            Pointer<HaveItem> shopHaveItems(w.shopHaveItems);
            int n5 = frame + 0x284;
            Member(ItemShopSelectKey2Frame, heldItem, uint32_t(n5)) = int16_t(shopHaveItems->itemId);
            if (whatIsKindofItem2 != 2)
            {
                if (whatIsKindofItem2 != 1)
                {
                    if (!whatIsKindofItem2)
                        Member(ItemShopSelectKey2Frame, heldCount, frame + 0x188) = int16_t(shopHaveItems->count);
                }
                else
                    memcpy(frame + 0x188, w.shopHaveWeapons, 248);
            }
            else
                memcpy(frame + 0x188, w.shopHaveAttach, 32);
            if (whatIsKindofItem != 2)
            {
                if (whatIsKindofItem != 1)
                {
                    if (!whatIsKindofItem)
                        Pointer<HaveItem>(w.shopHaveItems)->count = Member(ItemShopSelectKey2Frame, goodCount, frame + 0x90);
                }
                else
                    memcpy(w.shopHaveWeapons, frame + 0x90, 248);
            }
            else
                memcpy(w.shopHaveAttach, frame + 0x90, 32);
            Pointer<HaveItem>(w.shopHaveItems)->itemId = Member(ItemShopSelectKey2Frame, goodItem, frame + 0x280);
            if (whatIsKindofItem2 != 2)
            {
                if (whatIsKindofItem2 != 1)
                {
                    if (!whatIsKindofItem2)
                        shopGood->count = Member(ItemShopSelectKey2Frame, heldCount, frame + 0x188);
                }
                else
                    memcpy(shopGood.address + 4, frame + 0x188, 248);
            }
            else
                memcpy(shopGood.address + 4, frame + 0x188, 32);
            shopGood->item = Member(ItemShopSelectKey2Frame, heldItem, uint32_t(n5));
            Pointer<HaveItem>(w.shopHaveItems)->source = n4;
            *Pointer<uint32_t>(w.shopFlags + n2) = source;
            Pointer<HaveItem> shopHaveItems2(w.shopHaveItems);
            if (int16_t(shopHaveItems2->itemId) < 81)
            {
                InitAllHaveData();
                shopMenu().heldGoods = -1;
            }
            else
            {
                shopHaveItems2->menuPart = cursor6;
                shopMenu().bagTab = whatIsKindofItem;
                PersonalBoardLimmitCheck();
            }
            ComMenuSePlay(1);
        }
        else if (CGamePad_Down(0x1cbc540, 16))
        {
            shopMenu().keyHandled = 1;
            if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) >= 81)
            {
                ComMenuSePlay(2);
                return;
            }
            int cursor7 = shopMenu().cursor;
            if (*Pointer<uint32_t>(w.shopFlags + (cursor7 << 2)) == 1)
            {
                int money = Pointer<CDngStatusData>(w.shopParty)->money;
                int item = int16_t(Pointer<ShopGood>(w.shopList + cursor7 * 252)->item);
                int calItemMoney = CalItemMoney(item, 0);
                int n6 = 1;
                if (item < 81)
                    n6 = 0;
                if (money < calItemMoney)
                {
                    n6 = 0;
                    SetItemShopTalkMode(21, 1);
                }
                Member(ItemShopSelectKey2Frame, boardKind, frame + 0x28c) = WhatIsKindofItem(item);
                if (GetBoardSpace(item, frame + 0x28c) < 0)
                {
                    n6 = 0;
                    SetItemShopTalkMode(11, 1);
                }
                int n7 = 0;
                int packSize = 0;
                int i = 0;
                int whoIsWeaponEquip = WhoIsWeaponEquip(item);
                int boardKind = Member(ItemShopSelectKey2Frame, boardKind, frame + 0x28c);
                if (boardKind != 2)
                {
                    if (boardKind != 1)
                    {
                        if (!boardKind)
                        {
                            Pointer<CDngStatusData> shopParty(w.shopParty);
                            int n8 = shopParty.address + 17248;
                            packSize = int8_t(shopParty->packSize);
                            for (int i2 = 0; turn(i2 < 3); i2++)
                            {
                                int n9 = (i2 << 1) + n8;
                                if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n9 + 2))) >= 132)
                                    i += int16_t(Element(CDngStatusData, slotCounts, uint32_t(n9 + 8)));
                            }
                            for (int i3 = 0; turn(i3 < packSize); i3++)
                            {
                                if (int16_t(Element(CDngStatusData, items, uint32_t((i3 << 1) + n8 + 14))) >= 132)
                                    i++;
                            }
                        }
                    }
                    else
                    {
                        packSize = 10;
                        Pointer<WeaponHave> weaponHave(w.shopParty + whoIsWeaponEquip * 2728 + 17676);
                        for (int i4 = 0; turn(i4 < 10); i4++)
                        {
                            if (int16_t(weaponHave[i4].weaponId) >= 257)
                                i++;
                        }
                    }
                }
                else
                {
                    packSize = 40;
                    Pointer<AttachList> attachList(w.shopParty + 34044);
                    for (int i5 = 0; turn(i5 < 40); i5++)
                    {
                        if (int16_t(attachList[i5].itemId) >= 81)
                            i++;
                    }
                }
                if (int16_t(shopDataMove().item) > 0)
                    i++;
                for (int i6 = 0; turn(i6 < 30); i6++)
                {
                    int boardKind2 = Member(ItemShopSelectKey2Frame, boardKind, frame + 0x28c);
                    if (boardKind2 >= 0)
                    {
                        int n10 = i6 * 252;
                        if (boardKind2 == WhatIsKindofItem(int16_t(Pointer<ShopGood>(w.shopList + n10)->item)) && *Pointer<uint32_t>(w.shopFlags + (i6 << 2)) == 2)
                        {
                            if (boardKind2 != 1)
                                i++;
                            else if (whoIsWeaponEquip == WhoIsWeaponEquip(int16_t(Pointer<ShopGood>(w.shopList + n10)->item)))
                                i++;
                        }
                    }
                }
                if (i >= packSize)
                    n7 = 1;
                if (n7)
                {
                    n6 = 0;
                    SetItemShopTalkMode(11, 1);
                }
                if (n6)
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
        World &w = world();
        int n, phase, cursor, bagTab, focus, personalBoardKey, source, sideColumn, itemId, cursor2;
        int bagTab2, shopItemFlags = 0, n2, n3, itemId2, boardNowPosItemExist, bagTab3, isEnableCharge, cursor3, money;
        int calItemMoney, cursor4, n4, n5, itemId3, buyItemFunc2, source2, n6, i, whatIsKindofItem;
        int whatIsKindofItem2, swapKind, shopItemFlags2 = 0, boardSpace, personalRetMax, n7, n8, heldGoods, itemId4, whoIsWeaponEquip;
        int bagTab4, n9, n10, attachVolumeForMsg, weaponMsgNo2, itemId5, item, cursor5, focus2, n11;
        int bagTab5, n12, itemId6, boardSpace2, shopParty, n13, n14, sellKind, n15, n16;
        int n17, cursor6, item2, calItemMoney2, boardSpace3, bagFirstRow, n18, buyKind, cursor7, cursor8;
        int cursor9, cursor10, n19, n20, money2, cursor11, bagTab6, n21, items = 0, n22;
        int n23, calItemMoney3, n24;
        Pointer<HaveItem> shopHaveItems, shopHaveItems2, shopHaveItems3;
        Pointer<UseItemData> itemData;
        Pointer<ShopGood> shopGood, shopGood2;
        Pointer<ItemInfo> commonItemInfo, commonItemInfo2;
        Pointer<WeaponHave> weaponHave, weaponHave2, weaponHave3;
        Pointer<AttachList> attachList, attachList2, attachList3;
        Pointer<CDngStatusData> shopParty2, shopParty3;
        n = 0;
        if (!shopMenu().texturesLoaded)
        {
            if (!ReadBGSync())
            {
                ShopTextureLoadFix();
                ShopPersonReadStart(1, int16_t(shopMenu().shopId));
            }
        }
        else
        {
            phase = int16_t(shopMenu().phase);
            if (uint32_t(phase) < 26)
            {
                jumpTable();
                switch (phase)
                {
                case 0:
                    if (!shopMenu().keeperState)
                        shopMenu().keeperState = ShopPersonBuild(1, int16_t(shopMenu().shopId));
                    cursor = shopMenu().cursor;
                    bagTab = shopMenu().bagTab;
                    focus = int16_t(shopMenu().focus);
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
                        personalBoardKey = PersonalBoardKey();
                        if (!personalBoardKey && CGamePad_Down(0x1cbc540, 64))
                        {
                            shopHaveItems = Pointer<HaveItem>(w.shopHaveItems);
                            source = shopHaveItems->source;
                            sideColumn = shopMenu().sideColumn;
                            if (sideColumn != 1)
                            {
                                if (sideColumn == 2)
                                {
                                    ComMenuSePlay(2);
                                    itemId = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
                                    if (itemId >= 81 && source != 1 && IsEnableTrushThrow(itemId))
                                    {
                                        *Pointer<uint16_t>(0x1d900f4) = 1;
                                        *Pointer<uint32_t>(0x1d900f8) = 0;
                                        Pointer<HaveItem>(w.shopHaveItems)->itemId = 0;
                                    }
                                }
                            }
                            else
                            {
                                cursor2 = shopMenu().cursor;
                                bagTab2 = shopMenu().bagTab;
                                if (bagTab2 != 2)
                                {
                                    if (bagTab2 != 1)
                                    {
                                        if (!bagTab2)
                                            shopItemFlags = w.shopItemFlags;
                                    }
                                    else
                                        shopItemFlags = w.shopWeaponFlags;
                                }
                                else
                                    shopItemFlags = w.shopAttachFlags;
                                n2 = shopItemFlags + (cursor2 << 2);
                                n3 = *Pointer<uint32_t>(n2);
                                if (bagTab2 == 1 && source == 1)
                                {
                                    itemId2 = int16_t(shopHaveItems->itemId);
                                    if (itemId2 == 177 || itemId2 == 178)
                                    {
                                        ComMenuSePlay(2);
                                        goto L1;
                                    }
                                }
                                if (PersonalBoardItemGetorSwap(cursor2) != 1)
                                    ComMenuSePlay(2);
                                else
                                {
                                    Pointer<HaveItem>(w.shopHaveItems)->source = n3;
                                    *Pointer<uint32_t>(n2) = source;
                                    shopHaveItems2 = Pointer<HaveItem>(w.shopHaveItems);
                                    if (int16_t(shopHaveItems2->itemId) < 81)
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
                        else if (!personalBoardKey && CGamePad_Down(0x1cbc540, 16))
                        {
                            shopMenu().keyHandled = 1;
                            if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) >= 81)
                            {
                                ComMenuSePlay(2);
                                return 0;
                            }
                            boardNowPosItemExist = SearchBoardNowPosItemExist(shopMenu().bagTab, shopMenu().cursor);
                            bagTab3 = shopMenu().bagTab;
                            if (bagTab3 != 1)
                            {
                                if (bagTab3 != 2)
                                {
                                    if (!bagTab3)
                                        shopItemFlags = w.shopItemFlags + (shopMenu().cursor << 2);
                                }
                                else
                                    shopItemFlags = w.shopAttachFlags + (shopMenu().cursor << 2);
                            }
                            else
                                shopItemFlags = w.shopWeaponFlags + (shopMenu().cursor << 2);
                            if (*Pointer<uint32_t>(shopItemFlags) == 1)
                                ComMenuSePlay(2);
                            else
                            {
                                isEnableCharge = IsEnableCharge(boardNowPosItemExist);
                                if (!isEnableCharge)
                                    SetItemShopTalkMode(4, 1);
                                else
                                {
                                    if (boardNowPosItemExist < 258 && boardNowPosItemExist >= 132)
                                    {
                                        itemData = Pointer<UseItemData>(GetItemData(boardNowPosItemExist));
                                        if (itemData && (int16_t(itemData->kind) & 16 || int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) == 185))
                                        {
                                            isEnableCharge = 0;
                                            SetItemShopTalkMode(4, 1);
                                        }
                                    }
                                    if (boardNowPosItemExist >= 257)
                                    {
                                        if (int(shopMenu().cursor) / 10 == IsDefaultWeapon(boardNowPosItemExist))
                                        {
                                            SetItemShopTalkMode(4, 1);
                                            isEnableCharge = 0;
                                        }
                                        if (boardNowPosItemExist == 268 && !GetMenuHebikiriFlag())
                                        {
                                            SetItemShopTalkMode(4, 1);
                                            isEnableCharge = 0;
                                        }
                                        cursor3 = shopMenu().cursor;
                                        if (cursor3 % 10 == int8_t(Pointer<CDngStatusData>(cursor3 / 10 + w.shopParty)->weaponSlots[0]))
                                        {
                                            isEnableCharge = 0;
                                            SetItemShopTalkMode(5, 1);
                                        }
                                    }
                                }
                                money = Pointer<CDngStatusData>(w.shopParty)->money;
                                calItemMoney = CalItemMoney(boardNowPosItemExist, 1);
                                if (boardNowPosItemExist >= 257)
                                {
                                    cursor4 = shopMenu().cursor;
                                    n4 = cursor4 % 10;
                                    calItemMoney += WeaponCalMoney(w.shopParty + cursor4 / 10 * 2728 + 17676 + n4 * 248, 1);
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
                            n5 = shopMenu().goodsFirstRow + (int(shopMenu().cursor) / 5 - shopMenu().bagFirstRow);
                            shopMenu().cursor = n5 * 5 + 4;
                        }
                    }
                    if (!shopMenu().keyHandled && CGamePad_Down(0x1cbc540, 32))
                    {
                        ComMenuSePlay(2);
                        shopHaveItems3 = Pointer<HaveItem>(w.shopHaveItems);
                        itemId3 = int16_t(shopHaveItems3->itemId);
                        if (itemId3 < 81)
                        {
                            if (int16_t(shopMenu().focus) == 2)
                            {
                                commonMenuMes3().mesId = -1;
                                shopMenu().talkPhase = 1;
                                buyItemFunc2 = CheckBuyItemFunc2();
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
                            source2 = shopHaveItems3->source;
                            if (source2 != 2)
                            {
                                if (source2 == 1)
                                {
                                    n6 = -1;
                                    i = 0;
                                    for (;;)
                                    {
                                        if (i >= 30)
                                            goto L2;
                                        loopTurned();
                                        if (!*Pointer<uint32_t>(w.shopFlags + (i << 2)))
                                            break;
                                        i++;
                                    }
                                    n6 = i;
                                L2:
                                    if (n6 < 0)
                                        ComMenuSePlay(2);
                                    else
                                    {
                                        shopGood = Pointer<ShopGood>(w.shopList + n6 * 252);
                                        memset(frame + 0x1a0, 0, 496);
                                        whatIsKindofItem = WhatIsKindofItem(int16_t(shopGood->item));
                                        if (whatIsKindofItem != 2)
                                        {
                                            if (whatIsKindofItem != 1)
                                            {
                                                if (!whatIsKindofItem)
                                                    Member(ItemShopKey2Frame, shopData[0], frame + 0x1a0) = shopGood->count;
                                            }
                                            else
                                                memcpy(frame + 0x1a0, shopGood.address + 4, 248);
                                        }
                                        else
                                            memcpy(frame + 0x1a0, shopGood.address + 4, 32);
                                        whatIsKindofItem2 = WhatIsKindofItem(int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId));
                                        if (whatIsKindofItem2 != 2)
                                        {
                                            if (whatIsKindofItem2 != 1)
                                            {
                                                if (!whatIsKindofItem2)
                                                    Member(ItemShopKey2Frame, bagData[0], frame + 0x298) = int16_t(Pointer<HaveItem>(w.shopHaveItems)->count);
                                            }
                                            else
                                                memcpy(frame + 0x298, w.shopHaveWeapons, 248);
                                        }
                                        else
                                            memcpy(frame + 0x298, w.shopHaveAttach, 32);
                                        if (whatIsKindofItem != 2)
                                        {
                                            if (whatIsKindofItem != 1)
                                            {
                                                if (!whatIsKindofItem)
                                                    Pointer<HaveItem>(w.shopHaveItems)->count = Member(ItemShopKey2Frame, shopData[0], frame + 0x1a0);
                                            }
                                            else
                                                memcpy(w.shopHaveWeapons, frame + 0x1a0, 248);
                                        }
                                        else
                                            memcpy(w.shopHaveAttach, frame + 0x1a0, 32);
                                        if (whatIsKindofItem2 != 2)
                                        {
                                            if (whatIsKindofItem2 != 1)
                                            {
                                                if (!whatIsKindofItem2)
                                                    shopGood->count = Member(ItemShopKey2Frame, bagData[0], frame + 0x298);
                                            }
                                            else
                                                memcpy(shopGood.address + 4, frame + 0x298, 248);
                                        }
                                        else
                                            memcpy(shopGood.address + 4, frame + 0x298, 32);
                                        MenuDataSwap3(w.shopHaveItems, w.shopFlags + (n6 << 2));
                                        MenuDataSwap2(w.shopHaveItems + 16, shopGood);
                                    }
                                }
                            }
                            else
                            {
                                Member(ItemShopKey2Frame, swapKind, frame + 0x39c) = WhatIsKindofItem(itemId3);
                                swapKind = Member(ItemShopKey2Frame, swapKind, frame + 0x39c);
                                if (swapKind != 2)
                                {
                                    if (swapKind != 1)
                                    {
                                        if (!swapKind)
                                            shopItemFlags2 = w.shopItemFlags;
                                    }
                                    else
                                        shopItemFlags2 = w.shopWeaponFlags;
                                }
                                else
                                    shopItemFlags2 = w.shopAttachFlags;
                                boardSpace = GetBoardSpace(itemId3, frame + 0x39c);
                                personalRetMax = PersonalRetMax(Member(ItemShopKey2Frame, swapKind, frame + 0x39c));
                                if (boardSpace >= 0 && boardSpace < personalRetMax)
                                {
                                    n7 = shopItemFlags2 + (boardSpace << 2);
                                    n8 = *Pointer<uint32_t>(n7);
                                    Pointer<HaveItem>(w.shopHaveItems)->kind = Member(ItemShopKey2Frame, swapKind, frame + 0x39c);
                                    Pointer<HaveItem>(w.shopHaveItems)->fromSlot = boardSpace;
                                    heldGoods = shopMenu().heldGoods;
                                    itemId4 = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
                                    PersonalBoardItemCancel();
                                    if (heldGoods >= 0)
                                    {
                                        whoIsWeaponEquip = WhoIsWeaponEquip(itemId4);
                                        Pointer<CDngStatusData>(whoIsWeaponEquip + w.shopParty)->weaponSlots[0] = boardSpace % 10;
                                    }
                                    Pointer<HaveItem>(w.shopHaveItems)->source = n8;
                                    *Pointer<uint32_t>(n7) = source2;
                                }
                                else
                                    ComMenuSePlay(2);
                            }
                        }
                    }
                    else if (CGamePad_Down(0x1cbc540, 128))
                    {
                        bagTab4 = shopMenu().bagTab;
                        if (bagTab4 != 2)
                        {
                            if (!bagTab4)
                            {
                                n9 = w.shopParty + 17248;
                                SeitonShopItemBoard(n9);
                                SetMenuTrushMark(n9);
                            }
                        }
                        else
                            SeitonShopAttachBoard(w.shopParty + 34044);
                        ComMenuSePlay(1);
                    }
                    if (cursor != shopMenu().cursor || bagTab != shopMenu().bagTab)
                        ComMenuSePlay(0);
                    n10 = 0;
                    attachVolumeForMsg = 0;
                    weaponMsgNo2 = -1;
                    itemId5 = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
                    if (itemId5 >= 81)
                    {
                        commonItemInfo = Pointer<ItemInfo>(GetCommonItemInfo(itemId5));
                        if (commonItemInfo)
                            n10 = int16_t(commonItemInfo->message) + 500;
                        attachVolumeForMsg = GetAttachVolumeForMsg(w.shopHaveAttach);
                        if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) == 90)
                            weaponMsgNo2 = GetWeaponMsgNo2(int16_t(Pointer<AttachList>(w.shopHaveAttach)->weaponId));
                    }
                    item = -1;
                    cursor5 = shopMenu().cursor;
                    focus2 = int16_t(shopMenu().focus);
                    if (focus2 != 1)
                    {
                        if (focus2)
                        {
                            if (focus2 == 2)
                                n10 = 1203;
                        }
                        else
                        {
                            n11 = cursor5 * 252;
                            shopGood2 = Pointer<ShopGood>(w.shopList + n11);
                            item = int16_t(shopGood2->item);
                            if (item >= 257)
                                attachVolumeForMsg = int16_t(Pointer<WeaponHave>(shopGood2.address + 4)->level);
                            if (item >= 91 && item < 95)
                                attachVolumeForMsg = GetAttachVolumeForMsg(shopGood2.address + 4);
                            if (item == 90)
                            {
                                weaponMsgNo2 = GetWeaponMsgNo2(int16_t(Pointer<AttachList>(n11 + w.shopList + 4)->weaponId));
                                attachVolumeForMsg = int8_t(Pointer<AttachList>(n11 + w.shopList + 4)->weaponLevel);
                            }
                        }
                    }
                    else
                    {
                        bagTab5 = shopMenu().bagTab;
                        if (bagTab5 != 2)
                        {
                            if (bagTab5 != 1)
                            {
                                if (!bagTab5)
                                    item = int16_t(Pointer<CDngStatusData>(w.shopParty)->items[cursor5]);
                            }
                            else
                            {
                                n12 = cursor5 % 10;
                                weaponHave = Pointer<WeaponHave>(w.shopParty + cursor5 / 10 * 2728 + 17676 + n12 * 248);
                                item = int16_t(weaponHave->weaponId);
                                attachVolumeForMsg = int16_t(weaponHave->level);
                            }
                        }
                        else
                        {
                            attachList = Pointer<AttachList>(w.shopParty + 34044 + (cursor5 << 5));
                            if (attachList)
                            {
                                item = int16_t(attachList->itemId);
                                if (item > 0)
                                {
                                    attachVolumeForMsg = GetAttachVolumeForMsg(attachList);
                                    if (int16_t(attachList->itemId) == 90)
                                        weaponMsgNo2 = GetWeaponMsgNo2(int16_t(attachList->weaponId));
                                }
                            }
                        }
                    }
                    if (item >= 81)
                    {
                        commonItemInfo2 = Pointer<ItemInfo>(GetCommonItemInfo(item));
                        if (commonItemInfo2)
                            n10 = int16_t(commonItemInfo2->message) + 500;
                    }
                    if (commonMenuMes2().mesId != n10 || (weaponMsgNo2 > 0 && commonMenuMes2().textVars[0] != weaponMsgNo2 + 100) || commonMenuMes2().number != attachVolumeForMsg)
                    {
                        commonMenuMes2().numberSigned = 1;
                        commonMenuMes2().numberZero = 0;
                        commonMenuMes2().number = attachVolumeForMsg;
                        if (weaponMsgNo2 > 0)
                            commonMenuMes2().textVars[0] = weaponMsgNo2 + 100;
                        if (n10 < 501)
                            n10 = 0;
                        commonMenuMes2().mesId = -1;
                        ClsMes_MakeMesWin(0x1da2350, n10);
                    }
                    break;
                case 1:
                    shopMenu().fadeLevel += 8;
                    if (int16_t(shopMenu().fadeLevel) >= 128)
                        shopMenu().fadeLevel = 128;
                    if (int(shopMenu().phaseFrames) >= 21 && shopMenu().texturesLoaded && int16_t(shopMenu().fadeLevel) >= 128)
                        shopMenu().phase = 0;
                    break;
                case 2:
                    shopMenu().fadeLevel -= 8;
                    if (int16_t(shopMenu().fadeLevel) <= 0)
                        shopMenu().fadeLevel = 0;
                    if (int(shopMenu().phaseFrames) >= 27 && int16_t(shopMenu().fadeLevel) <= 0)
                        n = 1;
                    break;
                case 3:
                    if (CGamePad_Down(0x1cbc540, 61536))
                    {
                        shopMenu().phase = 0;
                        commonMenuMes3().endCursor = 0;
                    }
                    break;
                case 4:
                case 5:
                    if (CGamePad_Down(0x1cbc540, 96))
                    {
                        shopMenu().phase = 0;
                        itemId6 = int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId);
                        boardSpace2 = GetBoardSpace(itemId6, frame + 0x398);
                        if (boardSpace2 < 0)
                            ComMenuSePlay(2);
                        else
                        {
                            shopParty = w.shopParty;
                            n13 = shopParty + 17248;
                            n14 = shopParty + 34044;
                            sellKind = Member(ItemShopKey2Frame, sellKind, frame + 0x398);
                            if (sellKind == 2)
                            {
                                attachList2 = Pointer<AttachList>(n14 + (boardSpace2 << 5));
                                memcpy(attachList2.address, w.shopHaveAttach, 32);
                                attachList2->itemId = itemId6;
                            }
                            else if (sellKind != 1)
                            {
                                if (!sellKind)
                                {
                                    n15 = (boardSpace2 << 1) + n13;
                                    Element(CDngStatusData, items, uint32_t(n15 + 14)) = itemId6;
                                    Element(CDngStatusData, itemCounts, uint32_t(n15 + 220)) = Pointer<HaveItem>(w.shopHaveItems)->count;
                                }
                            }
                            else
                            {
                                n16 = boardSpace2 / 10;
                                n17 = boardSpace2 % 10;
                                weaponHave2 = Pointer<WeaponHave>(shopParty + n16 * 2728 + 17676 + n17 * 248);
                                memcpy(weaponHave2.address, w.shopHaveWeapons, 248);
                                weaponHave2->weaponId = itemId6;
                                if (int(shopMenu().heldGoods) >= 0)
                                {
                                    Pointer<CDngStatusData>(n16 + w.shopParty)->weaponSlots[0] = n17;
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
                    if (CGamePad_Down(0x1cbc540, 64))
                    {
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(1);
                        commonMenuMes3().endCursor = 0;
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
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
                    if (CGamePad_Down(0x1cbc540, 96))
                    {
                        ComMenuSePlay(2);
                        SetItemShopTalkMode(0, 0);
                        commonMenuMes3().endCursor = 0;
                    }
                    break;
                case 12:
                    if (CGamePad_Down(0x1cbc540, 64))
                    {
                        SetItemShopTalkMode(20, 1);
                        IncludeBuyItem2();
                        ComMenuSePlay(154);
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
                    {
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(2);
                    }
                    break;
                case 13:
                    if (commonMenuMes1().mesId != 1204)
                        ClsMes_MakeMesWin(0x1da0b90, 1204);
                    if (CGamePad_Down(0x1cbc540, 80))
                    {
                        cursor6 = shopMenu().cursor;
                        item2 = int16_t(Pointer<ShopGood>(w.shopList + cursor6 * 252)->item);
                        if (int16_t(shopDataMove().boardSlot) >= 0)
                        {
                            ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 1);
                            shopDataMove().half02 = 65535;
                            shopDataMove().destSlot = 65535;
                            shopDataMove().boardSlot = 65535;
                            shopDataMove().item = 65535;
                            shopDataMove().y = 0;
                            shopDataMove().x = 0;
                            memset(0x1d90294, 0, 248);
                        }
                        calItemMoney2 = CalItemMoney(item2, 0);
                        Member(ItemShopKey2Frame, buyKind, frame + 0x394) = WhatIsKindofItem(item2);
                        boardSpace3 = GetBoardSpace(item2, frame + 0x394);
                        bagFirstRow = shopMenu().bagFirstRow;
                        n18 = boardSpace3 - bagFirstRow * 5;
                        buyKind = Member(ItemShopKey2Frame, buyKind, frame + 0x394);
                        if (buyKind != 2)
                        {
                            if (buyKind != 1)
                            {
                                if (!buyKind)
                                {
                                    cursor7 = shopMenu().cursor;
                                    Member(ItemShopKey2Frame, iconData[0], frame + 0xa0) = Pointer<ShopGood>(cursor7 * 252 + w.shopList)->count;
                                    shopItemFlags2 = w.shopItemFlags;
                                }
                            }
                            else
                            {
                                cursor8 = shopMenu().cursor;
                                memcpy(frame + 0xa0, w.shopList + cursor8 * 252 + 4, 248);
                                shopItemFlags2 = w.shopWeaponFlags;
                            }
                        }
                        else
                        {
                            cursor9 = shopMenu().cursor;
                            memcpy(frame + 0xa0, w.shopList + cursor9 * 252 + 4, 32);
                            shopItemFlags2 = w.shopAttachFlags;
                        }
                        shopMenu().bagTab = Member(ItemShopKey2Frame, buyKind, frame + 0x394);
                        cursor10 = shopMenu().cursor;
                        n19 = cursor10 / 5 - shopMenu().goodsFirstRow;
                        n20 = cursor10 % 5;
                        ShopIconMove_IconMoveTarSet(0x1d90280, boardSpace3, n18, item2, frame + 0xa0, Float(n20 * 40 + 52), Float(n19 * 40 + 148), 0);
                        if (n18 < 0 || n18 >= 20)
                        {
                            ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 1);
                            shopDataMove().half02 = 65535;
                            shopDataMove().destSlot = 65535;
                            shopDataMove().boardSlot = 65535;
                            shopDataMove().item = 65535;
                            shopDataMove().y = 0;
                            shopDataMove().x = 0;
                            memset(0x1d90294, 0, 248);
                        }
                        *Pointer<uint32_t>(shopItemFlags2 + (boardSpace3 << 2)) = 2;
                        PersonalBoardLimmitCheck();
                        ShopSpecialFunc();
                        shopParty2 = Pointer<CDngStatusData>(w.shopParty);
                        money2 = shopParty2->money;
                        if (money2 - calItemMoney2 >= 65535)
                            shopParty2->money = 65535;
                        else
                            shopParty2->money = money2 + (0 - calItemMoney2);
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(154);
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
                    {
                        SetItemShopTalkMode(0, 0);
                        ComMenuSePlay(2);
                    }
                    break;
                case 14:
                    if (CGamePad_Down(0x1cbc540, 80))
                    {
                        cursor11 = int16_t(uint16_t(shopMenu().cursor));
                        bagTab6 = shopMenu().bagTab;
                        if (bagTab6 != 1)
                        {
                            if (bagTab6 != 2)
                            {
                                if (!bagTab6)
                                {
                                    n21 = (int16_t(cursor11) << 1) + (w.shopParty + 17248);
                                    items = int16_t(Element(CDngStatusData, items, uint32_t(n21 + 14)));
                                    Element(CDngStatusData, items, uint32_t(n21 + 14)) = 65535;
                                    Element(CDngStatusData, itemCounts, uint32_t(n21 + 220)) = 0;
                                    shopItemFlags2 = w.shopItemFlags;
                                }
                            }
                            else
                            {
                                attachList3 = Pointer<AttachList>(w.shopParty + 34044 + (int16_t(cursor11) << 5));
                                items = int16_t(attachList3->itemId);
                                memset(attachList3.address, 0, 32);
                                shopItemFlags2 = w.shopAttachFlags;
                            }
                        }
                        else
                        {
                            n22 = int16_t(cursor11);
                            n23 = n22 % 10;
                            weaponHave3 = Pointer<WeaponHave>(w.shopParty + n22 / 10 * 2728 + 17676 + n23 * 248);
                            items = int16_t(weaponHave3->weaponId);
                            shopItemFlags2 = w.shopWeaponFlags;
                        }
                        calItemMoney3 = CalItemMoney(items, 1);
                        if (items >= 257)
                        {
                            calItemMoney3 += WeaponCalMoney(weaponHave3, 1);
                            memset(weaponHave3.address, 0, 248);
                        }
                        shopParty3 = Pointer<CDngStatusData>(w.shopParty);
                        n24 = shopParty3->money + calItemMoney3;
                        if (n24 >= 65535)
                            shopParty3->money = 65535;
                        else
                            shopParty3->money = n24;
                        *Pointer<uint32_t>(shopItemFlags2 + (int16_t(cursor11) << 2)) = 0;
                        shopMenu().phase = 0;
                        ComMenuSePlay(154);
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
                    {
                        shopMenu().phase = 0;
                        ComMenuSePlay(2);
                    }
                    break;
                case 24:
                    commonMenuMes3().endCursor = 1;
                    if (CGamePad_Down(0x1cbc540, 64))
                    {
                        SetItemShopTalkMode(0, 0);
                        commonMenuMes3().endCursor = 0;
                        ComMenuSePlay(1);
                    }
                    else if (CGamePad_Down(0x1cbc540, 32))
                    {
                        SetItemShopTalkMode(25, 1);
                        commonMenuMes3().endCursor = 0;
                        ComMenuSePlay(1);
                    }
                    break;
                default:
                    commonMenuMes3().endCursor = 1;
                    if (CGamePad_Down(0x1cbc540, 96))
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
        return a0 * 40 + 0x292020;
    }

    // InitShopItemListData(SHOP_ITEMLIST *): it calls memset.
    DC_FUNCTION(0x1e68f0, "InitShopItemListData__FP13SHOP_ITEMLIST", void, InitShopItemListData, (Pointer<ShopListItem> a0))
    {
        if (!a0)
            return;
        a0->itemId = 0;
        memset(a0.address + 4, 0, 248);
    }

    // ShopIconMove::IconMoveTarSet(int, int, int, MENU_ITEMDATA *, float, float, int): it calls memcpy.
    DC_FUNCTION(0x1e6930, "IconMoveTarSet__12ShopIconMoveFiiiP13MENU_ITEMDATAffi", void, ShopIconMove_IconMoveTarSet, (Pointer<ShopIconMove> self, int a1, int a2, int a3, int a4, Float a5, Float a6, int a7))
    {
        self->toBag = a7;
        self->item = a3;
        self->slot = a1;
        self->cell = a2;
        memcpy(self.address + 20, a4, 248);
        self->x = a5.bits;
        self->y = a6.bits;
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
    DC_FUNCTION(0x1e7080, "ShopPolySetInit__Fii", void, ShopPolySetInit, (int a0, int a1))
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
        int n = a0 * 9;
        int n2 = n * 24;
        int n3 = a1 * 12;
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
                return;
            }
            loopTurned();
            int n5 = i7 << 2;
            int n6 = n5 + (frame + 0);
            *Pointer<uint32_t>(n6 + 1040) = *Pointer<uint32_t>(n3 + (n2 + (frame + 0)) + 24);
            *Pointer<uint32_t>(n6 + 1056) = *Pointer<uint32_t>(n5 + ((a1 << 4) + (a0 * 288 + (frame + 0))) + 448);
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
    DC_FUNCTION(0x1e74d0, "ShopCurDraw__Fiiiiiii", void, ShopCurDraw, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        World &w = world();
        int n = (a5 << 5) + 64;
        int n2 = 38;
        Float f = 0;
        Float f2 = 0;
        int n5 = 0;
        int n6 = 0;
        if (a4 != 1)
        {
            if (!a4)
            {
                int n3 = a2 % 5;
                f = Float(a0 + n3 * 40);
                int n4 = a2 / 5 - a3;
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
                n5 = fptosi(f) + 30;
                n6 = fptosi(f2) - 10;
            }
        }
        else
        {
            f = Float(a0 + 144);
            f2 = Float(a1 + 158);
            n5 = fptosi(f) + 30;
            n6 = fptosi(f2) - 10;
            n2 = 100;
        }
        DrawMenuWaku(Float(n5), Float(n6), n2, 38, 0, w.stayTexture, a6);
        if (a5)
        {
            f += 34.0f;
            f2 += 20.0f;
        }
        Float cursorX = asFloat(shopMenu().cursorX);
        shopMenu().cursorX = (cursorX + (f - cursorX) / 4.0f).bits;
        Float cursorY = asFloat(shopMenu().cursorY);
        shopMenu().cursorY = (cursorY + (f2 - cursorY) / 4.0f).bits;
        if (a5 == 2)
        {
            int fptosi2 = fptosi(asFloat(shopMenu().cursorX));
            DrawMenuVibeItem(fptosi2, fptosi(asFloat(shopMenu().cursorY)), 0, -14, a6);
        }
        int fptosi3 = fptosi(asFloat(shopMenu().cursorX));
        DrawMenuObjectVibe(fptosi3, fptosi(asFloat(shopMenu().cursorY)), 1, n);
        w.cursorVibeCnt++;
        if (int(w.cursorVibeCnt) < 0x202fbf00)
            return;
        w.cursorVibeCnt = 0;
    }

    // ShopFadeoutDraw(): it calls FrameImageDraw.
    DC_FUNCTION(0x1e7ea0, "ShopFadeoutDraw__Fv", void, ShopFadeoutDraw, ())
    {
        int n = 0;
        int phase = int16_t(shopMenu().phase);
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
            int phaseFrames2 = shopMenu().phaseFrames;
            n = phaseFrames2 * 3 + 64;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        FrameImageDraw(64, n);
        int phase2 = int16_t(shopMenu().phase);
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
        ItemShopGetPacFileName(a0, a1, frame + 0x20);
        int menuCalcBufAlignment = MenuCalcBufAlignment(shopCashBuffer().base + (shopCashBuffer().used << 4));
        StartReadBG();
        if (!LoadFileBG(frame + 0x20, menuCalcBufAlignment, frame + 0x6c))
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
            printf(int(0x29d220));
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
    DC_FUNCTION(0x1e83b0, "ShopMasterVectorSet__Fi", void, ShopMasterVectorSet, (int a0))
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
    }

    // ChargeShopLimmitCheck(): a leaf (no calls).
    DC_FUNCTION(0x1e8620, "ChargeShopLimmitCheck__Fv", void, ChargeShopLimmitCheck, ())
    {
        int n = int16_t(*Pointer<uint16_t>((shopMenu().bagTab << 1) + 0x2a1ff0));
        int goodsFirstRow = shopMenu().goodsFirstRow;
        int n2 = n / 5;
        int n3 = n2 - 4;
        if (n3 < 0)
            n3 = 0;
        if (n - 1 >= int(shopMenu().cursor) || shopMenu().focus)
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
            shopMenu().goodsScrollY = Float(138 - goodsFirstRow2 * 40).bits;
            int goodsFirstRow3 = shopMenu().goodsFirstRow;
            Float f;
            if (goodsFirstRow3 >= 0)
                f = Float(goodsFirstRow3);
            else
            {
                Float f2 = Float(int((uint32_t(goodsFirstRow3) >> 1) | (goodsFirstRow3 & 1)));
                f = f2 + f2;
            }
            shopMenu().scrollBarPos = (142.0f + 114.0f * f / Float(n2)).bits;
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
        int goodsFirstRow4 = shopMenu().goodsFirstRow;
        shopMenu().goodsScrollY = Float(138 - goodsFirstRow4 * 40).bits;
        if (n2 <= 0)
            n2 = 4;
        int goodsFirstRow5 = shopMenu().goodsFirstRow;
        Float f3;
        if (goodsFirstRow5 >= 0)
            f3 = Float(goodsFirstRow5);
        else
        {
            Float f4 = Float(int((uint32_t(goodsFirstRow5) >> 1) | (goodsFirstRow5 & 1)));
            f3 = f4 + f4;
        }
        shopMenu().scrollBarPos = (142.0f + 114.0f * f3 / Float(n2)).bits;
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
        int n = a0 * 2000;
        int n2 = a1 * 5;
        int n3 = n2 * 20;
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
    DC_FUNCTION(0x1ed9c0, "SetShopTalkMsgPos__Fv", void, SetShopTalkMsgPos, ())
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
        ClsMes_AutoSet(0x1da3b10, frame + 0x38);
    }

    // ItemShopGetPacFileName(int, int, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x1eda80, "ItemShopGetPacFileName__FiiPc", void, ItemShopGetPacFileName, (int a0, int a1, int a2))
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
        strcpy(frame + 0xb0, *Pointer<uint32_t>((a1 << 2) + (a0 * 72 + (frame + 0)) + 32));
        strcat(frame + 0xb0, 0x29d2d8);
        int i4 = 0x2928e0;
        int i5 = frame + 0xd0;
        int i6 = 4;
        do
        {
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
            if (i6 <= 0)
            {
                strcat(frame + 0xd0, frame + 0xb0);
                strcpy(a2, frame + 0xd0);
                return;
            }
        } while (turn(true));
    }

    // ItemShopGetImgFileName(int, int, char *): it calls strcpy, strcat.
    DC_FUNCTION(0x1edb60, "ItemShopGetImgFileName__FiiPc", void, ItemShopGetImgFileName, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        int i = 0x292920;
        int i2 = frame + 0x20;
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
                strcpy(a2, *Pointer<uint32_t>((a1 << 2) + (a0 * 72 + (frame + 0)) + 32));
                strcat(a2, 0x29d368);
                return;
            }
        } while (turn(true));
    }
}
