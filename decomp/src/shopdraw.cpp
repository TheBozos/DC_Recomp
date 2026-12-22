// The shops' boards: the item shop's (DrawItemShopBoard2: its 30 goods, the sell ticket, the title, the frame, the
// scroll bar and the check button) and the charge shop's (ChargeShopBoardDraw: the bag's items, weapons or
// attachments by the tab, their icons, the tabs, the frame, the scroll bar and the count of goods past a kind's
// first (ChargeShopMaxDraw)); the money board (DrawMoneyCheckBoard2: the buys' and sells' difference with its sign),
// the shop's icon (DrawShopIcon), the check button (DrawCheckButton, its blink), the sell tickets (DrawSmallSellTicket
// clipped to the list, DrawBigSellTicket with a number). The shop's texture ("shop") left guest RAM for the native
// world (world.h: shopTexture). The boards' scroll eases a quarter of the way to the row each frame (0x1D9023C).
// GS use, reported plainly: none here; the sprites go through DrawMenu2DSprite (the port's 2D sprites).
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

    // void DrawShopIcon(int x, int y, int second, int alpha): the shop's icon (40 high; the second one lower, wider).
    DC_FUNCTION(0x1e77d0, "DrawShopIcon__Fiiii", void, DrawShopIcon, (int x, int y, int second, int alpha))
    {
        int y2 = 80;
        int w = 162;
        if (second)
        {
            y2 = 120;
            w = 200;
        }
        DrawMenu2DSprite(world().shopTexture, Rect(x, y, w, 40), Rect(20, y2, w, 40), alpha);
    }

    // void DrawMoneyCheckBoard2(int x, int y, int alpha): the money board, the buys' less the sells' total
    // (BuyMoneyCheck2 - SellMoneyCheck2) as a number (0x292820's digits: lower ones for a loss, lower still for a
    // gain) and its sign. s5 x, s4 y, s3 alpha, s0 the difference, s1 / s2 the sign's u / v.
    DC_FUNCTION(0x1ec640, "DrawMoneyCheckBoard2__Fiii", void, DrawMoneyCheckBoard2, (int x, int y, int alpha))
    {
        Frame<0xc0> frame;
        Pointer<ScreenRect> screenRect(frame + 0x70);
        World &w = world();
        DrawMenu2DSprite(w.shopTexture, Rect(x, y + 1, 96, 27), Rect(208, 192, 96, 28), alpha);
        int buyMoneyCheck = BuyMoneyCheck2();
        int sellMoneyCheck = SellMoneyCheck2() - buyMoneyCheck;
        copyBytes(screenRect, 0x292820, 16);
        int x2 = 0;
        int y2 = 0;
        if (sellMoneyCheck < 0)
        {
            screenRect->y += 12;
            x2 = 132;
            y2 = 232;
        }
        if (sellMoneyCheck > 0)
        {
            screenRect->y += 24;
            x2 = 120;
            y2 = 244;
        }
        int y3 = y + 7;
        int n = abs(sellMoneyCheck);
        int drawMenuNumber = DrawMenuNumber(n, x + 84, y3, w.shopTexture, screenRect, 1, alpha);
        if (!sellMoneyCheck)
            return;
        DrawMenu2DSprite(w.shopTexture, Rect(drawMenuNumber - 12, y3, 12, 12), Rect(x2, y2, 12, 12), alpha);
    }

    // void DrawCheckButton(int x, int y, int alpha): the check button; lit (u 400) while 0x1D90250 is 26, which ends
    // once 0x1D90254 reaches 9.
    DC_FUNCTION(0x1ec7d0, "DrawCheckButton__Fiii", void, DrawCheckButton, (int x, int y, int alpha))
    {
        int x2 = 304;
        if (shopMenu().phase == 26)
        {
            x2 = 400;
            if (shopMenu().phaseFrames >= 9)
                shopMenu().phase = 0;
        }
        DrawMenu2DSprite(world().shopTexture, Rect(x, y, 96, 32), Rect(x2, 144, 96, 32), alpha);
    }

    // void DrawSmallSellTicket(int sold, int x, int y, int top, int bottom, int alpha): a row's small ticket (v 176,
    // 188 sold), clipped to the list's top and bottom (MenuTextureClip), none outside it.
    DC_FUNCTION(0x1ec870, "DrawSmallSellTicket__Fiiiiii", void, DrawSmallSellTicket, (int sold, int x, int y, int top, int bottom, int alpha))
    {
        Frame<0x60> frame;
        Pointer<int> value(frame + 0x54);
        Pointer<int> value2(frame + 0x58);
        Pointer<int> value3(frame + 0x5c);
        int x2 = x + 22;
        *value = y + 24;
        *value2 = 176;
        *value3 = 12;
        if (sold)
            *value2 = 188;
        int n = *value;
        if (top >= n + 12)
            return;
        if (n >= bottom)
            return;
        MenuTextureClip(value, value2, value3, top, bottom);
        int h = *value3;
        DrawMenu2DSprite(world().shopTexture, Rect(x2, *value, 16, h), Rect(304, *value2, 16, h), alpha);
    }

    // void DrawBigSellTicket(int sold, int number, int x, int y, int alpha): the big ticket (u 416, 460 sold, with
    // 0x292830's digits lower) and its number.
    DC_FUNCTION(0x1ec950, "DrawBigSellTicket__Fiiiii", void, DrawBigSellTicket, (int sold, int number, int x, int y, int alpha))
    {
        Frame<0x80> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        World &w = world();
        int x2 = x + 18;
        int y2 = y + 20;
        int x3 = 416;
        copyBytes(screenRect, 0x292830, 16);
        if (sold)
        {
            x3 = 460;
            screenRect->y += 12;
        }
        DrawMenu2DSprite(w.shopTexture, Rect(x2, y2, 44, 32), Rect(x3, 176, 44, 32), alpha);
        DrawMenuNumber(number, x2 + 36, y2 + 14, w.shopTexture, screenRect, 0, alpha);
    }

    // void ChargeShopMaxDraw(int number, int x, int y, int alpha): the charge shop's count box: the number given and
    // the bag's goods of the tab's kind (0x1D900DC: 0 the 60 items from 132, 1 the 30 weapons from 257, 2 the 30
    // attachments from 81), 0x292790's digits.
    DC_FUNCTION(0x1ead50, "ChargeShopMaxDraw__Fiiii", void, ChargeShopMaxDraw, (int number, int x, int y, int alpha))
    {
        Frame<0x80> frame;
        Pointer<ScreenRect> screenRect(frame + 0x50);
        World &w = world();
        DrawMenu2DSprite(w.shopTexture, Rect(x + 210, y - 39, 48, 47), Rect(256, 144, 48, 48), alpha);
        copyBytes(screenRect, 0x292790, 16);
        DrawMenuNumber(number, x + 247, y - 14, w.shopTexture, screenRect, 1, alpha);
        int penX = x + 242;
        int y2 = y - 34;
        int i = 0;
        switch (int(shopMenu().bagTab))
        {
        case 0:
            for (int item = 0; turn(item < 60); item++)
            {
                if (w.shopBag->items[item] >= 132)
                    i++;
            }
            break;
        case 1:
            for (int weapon = 0; turn(weapon < 30); weapon++)
            {
                if (w.shopBag->weapons[weapon].weaponId >= 257)
                    i++;
            }
            break;
        case 2:
            for (int attachment = 0; turn(attachment < 30); attachment++)
            {
                if (w.shopBag->attachments[attachment].itemId >= 81)
                    i++;
            }
            break;
        }
        DrawMenuNumber(i, penX, y2, w.shopTexture, screenRect, 1, alpha);
    }

    // void ChargeShopBoardDraw(int x, int y, int alpha): the charge shop's board: the scroll eased, the board, the
    // tab's goods (sp + 0xA0: 60 numbers, -1 past them; sp + 0x190: their kinds' bytes: the attachments' 91..94 and
    // 90 their own) drawn by ShopIconDraw, the tabs (PersonalBoardTagDraw: kind 12, 10 or 1), the frame, the scroll
    // bar by the tab's count (gp - 0x7800's halves) and the count box. s5 x, s4 y, s3 alpha, s1 the tab, s2 the
    // slot, s0 the row's y (then the count's half).
    DC_FUNCTION(0x1eaf40, "ChargeShopBoardDraw__Fiii", void, ChargeShopBoardDraw, (int x, int y, int alpha))
    {
        Frame<0x210> frame;
        Pointer<ChargeShopBoardFrame> chargeShopBoardFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        World &w = world();
        int z = y + 9;
        int alpha2 = y + 169;
        int n = x + 20;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float goodsScrollY = shopMenu().goodsScrollY;
        Float goodsScrollY2 = goodsScrollY + (Float(y + 6 - goodsFirstRow * 40) - goodsScrollY) / 4.0f;
        shopMenu().goodsScrollY = goodsScrollY2;
        int bagScrollY = fptosi(goodsScrollY2);
        DrawPerBoardDraw(0, 100, n, bagScrollY, z, alpha2, w.shopTexture, alpha);
        int bagTab = shopMenu().bagTab;
        int number = 0;
        switch (bagTab)
        {
        case 0:
            for (number = 0; turn(number < 60); number++)
            {
                chargeShopBoardFrame->numbers[number] = uint16_t(w.shopBag->items[number]);
                Pointer<ChargeShopBoardFrame>(number + bytes.address)->kinds[0] = 0;
            }
            break;
        case 1:
            for (number = 0; turn(number < 30); number++)
            {
                chargeShopBoardFrame->numbers[number] = uint16_t(w.shopBag->weapons[number].weaponId);
                Pointer<ChargeShopBoardFrame>(number + bytes.address)->kinds[0] = 0;
            }
            break;
        case 2:
            for (number = 0; turn(number < 30); number++)
            {
                Pointer<CStockItem> shopBag = w.shopBag;
                chargeShopBoardFrame->numbers[number] = uint16_t(shopBag->attachments[number].itemId);
                int number2 = chargeShopBoardFrame->numbers[number];
                if (number2 >= 91 && number2 < 95)
                    Pointer<ChargeShopBoardFrame>(number + bytes.address)->kinds[0] = *Pointer<uint8_t>(number2 * 2 + (number * 32 + shopBag.address) + 7506);
                else if (number2 == 90)
                    Pointer<ChargeShopBoardFrame>(number + bytes.address)->kinds[0] = uint16_t(shopBag->attachments[number].weaponId);
                else
                    Pointer<ChargeShopBoardFrame>(number + bytes.address)->kinds[0] = 0;
            }
            break;
        }
        while (turn(number < 60))
        {
            chargeShopBoardFrame->numbers[number] = -1;
            Pointer<ChargeShopBoardFrame>(number + bytes.address)->kinds[0] = 0;
            number++;
        }
        ShopIconDraw(AddressOf(chargeShopBoardFrame, numbers[0]), AddressOf(chargeShopBoardFrame, kinds[0]), 128, n + 4, bagScrollY + 6, z, alpha2, 128);
        int offset2 = 0;
        switch (bagTab)
        {
        case 0:
            offset2 = 12;
            break;
        case 1:
            offset2 = 10;
            break;
        case 2:
            offset2 = 1;
            break;
        }
        PersonalBoardTagDraw(bagTab, x, y, w.shopTexture, offset2, alpha);
        PersonalBoardDrawWaku(x, y, w.shopTexture, alpha);
        PersonalBoardScrlBarDraw(int16_t(ChargeShopMax[bagTab]), x, y, AddressOf(g_ShopMenu, scrollBarPos), shopMenu().goodsFirstRow, w.shopTexture, alpha);
        ChargeShopMaxDraw(int16_t(ChargeShopMax[bagTab]), x, y, alpha);
    }

    // void DrawItemShopBoard2(int x, int y, int alpha): the item shop's board: the scroll eased, the board, the
    // shop's 30 goods (shopList's list, 0xFC bytes each) as icons five to a row (an attachment 91..94 or 90 its
    // own), the sell ticket, the title (two halves), the frame, the scroll bar (30) and the check button. s5 x, s4 y,
    // s6 alpha, s1 the board's x, s0 the row's y, s2 / s7 an icon's x / y, s3 the good, sp + 0xA0 y + 9.
    DC_FUNCTION(0x1ec370, "DrawItemShopBoard2__Fiii", void, DrawItemShopBoard2, (int x, int y, int alpha))
    {
        Frame<0xd0> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        World &w = world();
        uint32_t z = y + 9;
        int alpha2 = y + 169;
        int n = x + 20;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float goodsScrollY = shopMenu().goodsScrollY;
        Float goodsScrollY2 = goodsScrollY + (Float(y + 6 - goodsFirstRow * 40) - goodsScrollY) / 4.0f;
        shopMenu().goodsScrollY = goodsScrollY2;
        int bagScrollY = fptosi(goodsScrollY2);
        DrawPerBoardDraw(0, 30, n, bagScrollY, z, alpha2, w.shopTexture, 128);
        int x2 = n + 2;
        int y2 = bagScrollY + 6;
        for (int i = 0; turn(i < 30); i++)
        {
            Pointer<ShopGood> shopList = w.shopList;
            int item = shopList[i].item;
            int values = 0;
            if (item >= 91 && item < 95)
                values = Element(AttachList, values, item * 2 + (shopList.address + i * 252) - 170);
            if (item == 90)
                values = int16_t(*Pointer<uint16_t>(i * 252 + shopList.address + 6));
            DrawIconParts(item, x2, y2, z, alpha2, alpha, values);
            x2 += 40;
            if (i % 5 == 4)
            {
                x2 = n + 2;
                y2 += 40;
            }
        }
        DrawSellTicket_2(n + 2, bagScrollY + 6, z, alpha2, 128);
        *intRect = {x, y - 19, 128, 20};
        *intRect2 = {256, 124, 128, 20};
        DrawMenu2DSprite(w.shopTexture, intRect, intRect2, alpha);
        intRect->x += 128;
        intRect2->x += 128;
        intRect2->y = 28;
        DrawMenu2DSprite(w.shopTexture, intRect, intRect2, alpha);
        PersonalBoardDrawWaku(x, y, w.shopTexture, 128);
        PersonalBoardScrlBarDraw(30, x, y, AddressOf(g_ShopMenu, scrollBarPos), shopMenu().goodsFirstRow, w.shopTexture, 128);
        DrawCheckButton(x + 168, y + 170, 128);
    }

    // void DrawChargeShop(): the charge shop drawn.
    DC_FUNCTION(0x1ea7a0, "DrawChargeShop__Fv", void, DrawChargeShop, ())
    {
        Frame<0x70> frame;
        Pointer<uint32_t> values(frame + 0x1c);
        Pointer<uint16_t> values2(frame + 0x40);
        Pointer<uint32_t> values3(frame + 0x42);
        Pointer<uint32_t> values4(frame + 0x60);
        Pointer<int> mainMenuRightHelpMsgLangOffset(frame + 0x68);
        Pointer<int> mainMenuRightHelpMsgLangOffset2(frame + 0x6c);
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
        {
            int phaseFrames = shopMenu().phaseFrames;
            n = phaseFrames * 3 + 64;
        }
        if (n < 64)
            n = 64;
        if (n >= 129)
            n = 128;
        FrameImageDraw(n, 128);
        if (shopMenu().texturesLoaded)
        {
            MenuTextureReload(shopMenu().townBlock);
            DrawPersonalBoard(340, 132, shopMenu().bagTab, 128, 0);
            CommonTrushDraw(562, 280, 128);
            CommonMoneyBoardDraw(355, 300, w.shopParty->money, 128);
            ChargeShopBoardDraw(50, 132, 128);
            if (w.shopHaveItems->itemId < 81)
                ChargeShopLRDraw(128);
            int phase2 = shopMenu().phase;
            if (phase2 != 24 && phase2 != 25)
            {
                int focus = shopMenu().focus;
                int n2 = 0;
                int goodsFirstRow = 0;
                if (focus != 1)
                {
                    if (!focus)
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
                int space = 0;
                if (w.shopHaveItems->itemId >= 81)
                    space = 2;
                else if (focus)
                {
                    if (focus == 1)
                    {
                        if (SearchBoardNowPosItemExist(shopMenu().bagTab, shopMenu().cursor) <= 0)
                            space = 0;
                        else
                            space = 1;
                    }
                }
                else
                {
                    space = CStockItem_SearchSpace(w.shopBag, shopMenu().cursor, shopMenu().bagTab);
                    if (space > 0)
                        space = 1;
                }
                ShopCurDraw(n2, 144, shopMenu().cursor, goodsFirstRow, 0, space, 128);
            }
            DrawShopIcon(76, 42, 1, 128);
            ShopIconMove_IconAutoMoveDraw(g_ShopDataMove);
            ShopIconMove_IconAutoMove(g_ShopDataMove, w.shopNoInput, 0);
            int phase3 = shopMenu().phase;
            if (phase3 != 17 && phase3 != 18)
                commonMenuMes1().fitToText = 0;
            else
            {
                copyBytes(values4, 0x2a1ff8, 8);
                int mesId = values[phase3];
                if (commonMenuMes1().mesId != mesId)
                    ClsMes_MakeMesWin(CommonMenuMes1, mesId);
                commonMenuMes1().x = 330;
                commonMenuMes1().y = 190;
                if (shopMenu().phase == 17)
                    commonMenuMes1().x = 150;
                commonMenuMes1().fitToText = 1;
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
            }
            int x = fptosi(asFloat(*ShopHelpWinPos));
            int y = fptosi(asFloat(ShopHelpWinPos[1]));
            MenuHelpWinDraw(x, y, asFloat(*ShopHelpWinW), asFloat(*ShopHelpWinH), 128);
            GetMainMenuRightHelpMsgLangOffset(mainMenuRightHelpMsgLangOffset, mainMenuRightHelpMsgLangOffset2);
            commonMenuMes2().x = fptosi(asFloat(*ShopHelpWinPos) + Float(*mainMenuRightHelpMsgLangOffset));
            commonMenuMes2().y = fptosi(asFloat(ShopHelpWinPos[1]) + Float(*mainMenuRightHelpMsgLangOffset2));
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
                int mesId = 1305;
                uint64_t lang4And5X = chargeShopMesX().lang4And5X;
                Float lang6X = asFloat(chargeShopMesX().lang6X);
                copyBytes(values2, 0x292770, 16);
                *Pointer<uint64_t>(values2.address + 16) = lang4And5X;
                *Pointer<uint32_t>(values2.address + 24) = lang6X.bits;
                int language = shopMenu().language;
                atoraNameMes().x = int16_t(*Pointer<uint16_t>(language * 4 + (frame + 0) + 64));
                if (shopMenu().focus == 1)
                {
                    mesId = 1304;
                    atoraNameMes().x = int16_t(uint16_t(values3[language]));
                }
                if (atoraNameMes().mesId != mesId)
                    ClsMes_MakeMesWin(AtoraNameMes, mesId);
                atoraNameMes().fitToText = 1;
                atoraNameMes().y = 354;
                ClsMes_Step(AtoraNameMes);
                ClsMes_DrawMesWin(AtoraNameMes);
            }
        }
        ShopModelMsgFunc(0);
        ShopFadeoutDraw();
        setbilinear(1);
    }

    // void DrawSellTicket_2(int, int, int, int, int): the sell ticket drawn.
    DC_FUNCTION(0x1eca30, "DrawSellTicket_2__Fiiiii", void, DrawSellTicket_2, (int a0, int a1, int top, int bottom, int alpha))
    {
        World &w = world();
        int x = a0;
        int y = a1;
        for (int cursor = 0; turn(cursor < 30); cursor++)
        {
            int shopFlags = w.shopFlags[cursor];
            if (!shopFlags)
            {
                x += 40;
                if (cursor % 5 == 4)
                {
                    x = a0;
                    y += 40;
                }
            }
            else
            {
                int flag = 1;
                if (w.shopList[cursor].item < 81)
                    flag = 0;
                if (!shopMenu().focus && cursor == shopMenu().cursor)
                    flag = 0;
                int sold = 0;
                if (shopFlags == 2)
                    sold = 1;
                if (flag)
                    DrawSmallSellTicket(sold, x, y, top, bottom, alpha);
                x += 40;
                if (cursor % 5 == 4)
                {
                    x = a0;
                    y += 40;
                }
            }
        }
    }

    // void DrawSellTicket22(int, int, int, int, int): the buy ticket drawn.
    DC_FUNCTION(0x1ecd10, "DrawSellTicket22__Fiiiii", void, DrawSellTicket22, (int a0, int a1, int top, int bottom, int alpha))
    {
        Frame<0xa0> frame;
        Pointer<uint32_t> values(frame + 0x90);
        World &w = world();
        int bagTab = shopMenu().bagTab;
        Float word08 = asFloat(sellTicketTable().word08);
        copyBytes(values, 0x292840 /* "d" */, 8);
        values[2] = word08.bits;
        Pointer<CDngStatusData> shopParty = w.shopParty;
        if (bagTab == 2)
        {
            for (int cursor = 0; turn(cursor < 40); cursor++)
            {
                if (w.shopAttachFlags[cursor] == 1)
                {
                    int itemId = shopParty->attachStock[cursor].itemId;
                    if (itemId >= 81)
                        DrawLocalTicket(a0, a1, top, bottom, cursor, itemId, 128);
                }
            }
            return;
        }
        if (bagTab != 1)
        {
            if (bagTab)
                return;
            for (int cursor = 0; turn(cursor < 100); cursor++)
            {
                if (*Pointer<uint32_t>(w.shopItemFlags + cursor * 4) == 1)
                {
                    int items = shopParty->items[cursor];
                    if (items >= 132)
                        DrawLocalTicket(a0, a1, top, bottom, cursor, items, alpha);
                }
            }
            return;
        }
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[i].weapons[0]);
            for (int i2 = 0; turn(i2 < 10); i2++)
            {
                if (w.shopWeaponFlags[i * 10 + i2] == 1)
                {
                    int weaponId = weaponHave[i2].weaponId;
                    if (weaponId >= 257)
                        DrawLocalTicket(a0, a1, top, bottom, i2 + i * 10, weaponId, 128);
                }
            }
        }
    }

    // DrawLocalTicket(int, int, int, int, int, int, int): it calls CalItemMoney, DrawBigSellTicket,
    // DrawSmallSellTicket.
    DC_FUNCTION(0x1ecbc0, "DrawLocalTicket__Fiiiiiii", void, DrawLocalTicket, (int a0, int a1, int top, int bottom, int cursor, int item, int alpha))
    {
        if (cursor != shopMenu().cursor || shopMenu().focus != 1)
        {
            int n = cursor % 5;
            int n2 = cursor / 5;
            DrawSmallSellTicket(0, a0 + n * 40, a1 + n2 * 40, top, bottom, alpha);
            return;
        }
        int calItemMoney = CalItemMoney(item, 0);
        if (calItemMoney < 0)
            calItemMoney = 1;
        int n = cursor % 5;
        int x = a0 + n * 40;
        int n2 = cursor / 5;
        int y = a1 + n2 * 40;
        if (y < top && y >= bottom)
            return;
        DrawBigSellTicket(0, calItemMoney, x, y, 128);
    }
}
