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
    DC_FUNCTION(0x1e77d0, "DrawShopIcon__Fiiii", void, DrawShopIcon, (int x4, int y4, int second, int alpha))
    {
        Frame<0x30> frame;
        int n = 80;
        int n2 = 162;
        if (second)
        {
            n = 120;
            n2 = 200;
        }
        *Pointer<uint32_t>(frame + 0x20) = 20;
        *Pointer<uint32_t>(frame + 0x24) = n;
        *Pointer<uint32_t>(frame + 0x28) = n2;
        *Pointer<uint32_t>(frame + 0x2c) = 40;
        *Pointer<uint32_t>(frame + 0x10) = x4;
        *Pointer<uint32_t>(frame + 0x14) = y4;
        *Pointer<uint32_t>(frame + 0x18) = n2;
        *Pointer<uint32_t>(frame + 0x1c) = 40;
        DrawMenu2DSprite(world().shopTexture, frame + 0x10, frame + 0x20, alpha);
    }

    // void DrawMoneyCheckBoard2(int x, int y, int alpha): the money board, the buys' less the sells' total
    // (BuyMoneyCheck2 - SellMoneyCheck2) as a number (0x292820's digits: lower ones for a loss, lower still for a
    // gain) and its sign. s5 x, s4 y, s3 alpha, s0 the difference, s1 / s2 the sign's u / v.
    DC_FUNCTION(0x1ec640, "DrawMoneyCheckBoard2__Fiii", void, DrawMoneyCheckBoard2, (int x4, int y4, int alpha))
    {
        Frame<0xc0> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0x90) = 208;
        *Pointer<uint32_t>(frame + 0x94) = 192;
        *Pointer<uint32_t>(frame + 0x98) = 96;
        *Pointer<uint32_t>(frame + 0x9c) = 28;
        *Pointer<uint32_t>(frame + 0x80) = x4;
        *Pointer<uint32_t>(frame + 0x84) = y4 + 1;
        *Pointer<uint32_t>(frame + 0x88) = 96;
        *Pointer<uint32_t>(frame + 0x8c) = 27;
        DrawMenu2DSprite(w.shopTexture, frame + 0x80, frame + 0x90, alpha);
        int buyMoneyCheck2 = BuyMoneyCheck2();
        int n = SellMoneyCheck2() - buyMoneyCheck2;
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x292820);
        int n2 = 0;
        int n3 = 0;
        if (n < 0)
        {
            *Pointer<uint32_t>(frame + 0x74) += 12;
            n2 = 132;
            n3 = 232;
        }
        if (n > 0)
        {
            *Pointer<uint32_t>(frame + 0x74) += 24;
            n2 = 120;
            n3 = 244;
        }
        int n4 = y4 + 7;
        int abs2 = abs(n);
        int drawMenuNumber = DrawMenuNumber(abs2, x4 + 84, n4, w.shopTexture, frame + 0x70, 1, alpha);
        if (!n)
            return;
        *Pointer<uint32_t>(frame + 0xb0) = n2;
        *Pointer<uint32_t>(frame + 0xb4) = n3;
        *Pointer<uint32_t>(frame + 0xb8) = 12;
        *Pointer<uint32_t>(frame + 0xbc) = 12;
        *Pointer<uint32_t>(frame + 0xa0) = drawMenuNumber - 12;
        *Pointer<uint32_t>(frame + 0xa4) = n4;
        *Pointer<uint32_t>(frame + 0xa8) = 12;
        *Pointer<uint32_t>(frame + 0xac) = 12;
        DrawMenu2DSprite(w.shopTexture, frame + 0xa0, frame + 0xb0, alpha);
    }

    // void DrawCheckButton(int x, int y, int alpha): the check button; lit (u 400) while 0x1D90250 is 26, which ends
    // once 0x1D90254 reaches 9.
    DC_FUNCTION(0x1ec7d0, "DrawCheckButton__Fiii", void, DrawCheckButton, (int x4, int y4, int alpha))
    {
        Frame<0x30> frame;
        int n = 304;
        if (shopMenu().phase == 26)
        {
            n = 400;
            if (shopMenu().phaseFrames >= 9)
                shopMenu().phase = 0;
        }
        *Pointer<uint32_t>(frame + 0x20) = n;
        *Pointer<uint32_t>(frame + 0x24) = 144;
        *Pointer<uint32_t>(frame + 0x28) = 96;
        *Pointer<uint32_t>(frame + 0x2c) = 32;
        *Pointer<uint32_t>(frame + 0x10) = x4;
        *Pointer<uint32_t>(frame + 0x14) = y4;
        *Pointer<uint32_t>(frame + 0x18) = 96;
        *Pointer<uint32_t>(frame + 0x1c) = 32;
        DrawMenu2DSprite(world().shopTexture, frame + 0x10, frame + 0x20, alpha);
    }

    // void DrawSmallSellTicket(int sold, int x, int y, int top, int bottom, int alpha): a row's small ticket (v 176,
    // 188 sold), clipped to the list's top and bottom (MenuTextureClip), none outside it.
    DC_FUNCTION(0x1ec870, "DrawSmallSellTicket__Fiiiiii", void, DrawSmallSellTicket, (int sold, int x4, int y4, int top2, int bottom, int alpha))
    {
        Frame<0x60> frame;
        int n = x4 + 22;
        *Pointer<uint32_t>(frame + 0x54) = y4 + 24;
        *Pointer<uint32_t>(frame + 0x58) = 176;
        *Pointer<uint32_t>(frame + 0x5c) = 12;
        if (sold)
            *Pointer<uint32_t>(frame + 0x58) = 188;
        int n2 = *Pointer<uint32_t>(frame + 0x54);
        if (top2 >= n2 + 12)
            return;
        if (n2 >= bottom)
            return;
        MenuTextureClip(frame + 0x54, frame + 0x58, frame + 0x5c, top2, bottom);
        int n3 = *Pointer<uint32_t>(frame + 0x5c);
        *Pointer<uint32_t>(frame + 0x40) = 304;
        *Pointer<uint32_t>(frame + 0x44) = *Pointer<uint32_t>(frame + 0x58);
        *Pointer<uint32_t>(frame + 0x48) = 16;
        *Pointer<uint32_t>(frame + 0x4c) = n3;
        *Pointer<uint32_t>(frame + 0x30) = n;
        *Pointer<uint32_t>(frame + 0x34) = *Pointer<uint32_t>(frame + 0x54);
        *Pointer<uint32_t>(frame + 0x38) = 16;
        *Pointer<uint32_t>(frame + 0x3c) = n3;
        DrawMenu2DSprite(world().shopTexture, frame + 0x30, frame + 0x40, alpha);
    }

    // void DrawBigSellTicket(int sold, int number, int x, int y, int alpha): the big ticket (u 416, 460 sold, with
    // 0x292830's digits lower) and its number.
    DC_FUNCTION(0x1ec950, "DrawBigSellTicket__Fiiiii", void, DrawBigSellTicket, (int sold, int number, int x4, int y4, int alpha))
    {
        Frame<0x80> frame;
        World &w = world();
        int n = x4 + 18;
        int n2 = y4 + 20;
        int n3 = 416;
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x292830);
        if (sold)
        {
            n3 = 460;
            *Pointer<uint32_t>(frame + 0x54) += 12;
        }
        *Pointer<uint32_t>(frame + 0x70) = n3;
        *Pointer<uint32_t>(frame + 0x74) = 176;
        *Pointer<uint32_t>(frame + 0x78) = 44;
        *Pointer<uint32_t>(frame + 0x7c) = 32;
        *Pointer<uint32_t>(frame + 0x60) = n;
        *Pointer<uint32_t>(frame + 0x64) = n2;
        *Pointer<uint32_t>(frame + 0x68) = 44;
        *Pointer<uint32_t>(frame + 0x6c) = 32;
        DrawMenu2DSprite(w.shopTexture, frame + 0x60, frame + 0x70, alpha);
        DrawMenuNumber(number, n + 36, n2 + 14, w.shopTexture, frame + 0x50, 0, alpha);
    }

    // void ChargeShopMaxDraw(int number, int x, int y, int alpha): the charge shop's count box: the number given and
    // the bag's goods of the tab's kind (0x1D900DC: 0 the 60 items from 132, 1 the 30 weapons from 257, 2 the 30
    // attachments from 81), 0x292790's digits.
    DC_FUNCTION(0x1ead50, "ChargeShopMaxDraw__Fiiii", void, ChargeShopMaxDraw, (int number, int x4, int y4, int alpha))
    {
        Frame<0x80> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0x70) = 256;
        *Pointer<uint32_t>(frame + 0x74) = 144;
        *Pointer<uint32_t>(frame + 0x78) = 48;
        *Pointer<uint32_t>(frame + 0x7c) = 48;
        *Pointer<uint32_t>(frame + 0x60) = x4 + 210;
        *Pointer<uint32_t>(frame + 0x64) = y4 - 39;
        *Pointer<uint32_t>(frame + 0x68) = 48;
        *Pointer<uint32_t>(frame + 0x6c) = 47;
        DrawMenu2DSprite(w.shopTexture, frame + 0x60, frame + 0x70, alpha);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x292790);
        DrawMenuNumber(number, x4 + 247, y4 - 14, w.shopTexture, frame + 0x50, 1, alpha);
        int n = x4 + 242;
        int n2 = y4 - 34;
        int i = 0;
        int bagTab = shopMenu().bagTab;
        if (bagTab == 2)
        {
            for (int i2 = 0; turn(i2 < 30); i2++)
            {
                if (w.shopBag->attachments[i2].itemId >= 81)
                    i++;
            }
        }
        else if (bagTab != 1)
        {
            if (!bagTab)
            {
                for (int i2 = 0; turn(i2 < 60); i2++)
                {
                    if (w.shopBag->items[i2] >= 132)
                        i++;
                }
            }
        }
        else
        {
            for (int i2 = 0; turn(i2 < 30); i2++)
            {
                if (w.shopBag->weapons[i2].weaponId >= 257)
                    i++;
            }
        }
        DrawMenuNumber(i, n, n2, w.shopTexture, frame + 0x50, 1, alpha);
    }

    // void ChargeShopBoardDraw(int x, int y, int alpha): the charge shop's board: the scroll eased, the board, the
    // tab's goods (sp + 0xA0: 60 numbers, -1 past them; sp + 0x190: their kinds' bytes: the attachments' 91..94 and
    // 90 their own) drawn by ShopIconDraw, the tabs (PersonalBoardTagDraw: kind 12, 10 or 1), the frame, the scroll
    // bar by the tab's count (gp - 0x7800's halves) and the count box. s5 x, s4 y, s3 alpha, s1 the tab, s2 the
    // slot, s0 the row's y (then the count's half).
    DC_FUNCTION(0x1eaf40, "ChargeShopBoardDraw__Fiii", void, ChargeShopBoardDraw, (int x4, int y4, int alpha))
    {
        Frame<0x210> frame;
        Pointer<ChargeShopBoardFrame> chargeShopBoardFrame(frame + 0x0);
        World &w = world();
        int n = y4 + 9;
        int n2 = y4 + 169;
        int n3 = x4 + 20;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float goodsScrollY = shopMenu().goodsScrollY;
        Float f2 = goodsScrollY + (Float(y4 + 6 - goodsFirstRow * 40) - goodsScrollY) / 4.0f;
        shopMenu().goodsScrollY = f2;
        int fptosi2 = fptosi(f2);
        DrawPerBoardDraw(0, 100, n3, fptosi2, n, n2, w.shopTexture, alpha);
        int bagTab = shopMenu().bagTab;
        int i = 0;
        if (bagTab == 2)
        {
            for (i = 0; turn(i < 30); i++)
            {
                int shopBag = w.shopBag.address;
                *Pointer<uint16_t>(i * 2 + chargeShopBoardFrame.address + 160) = uint16_t(Pointer<AttachList>(i * 32 + shopBag + 7680)->itemId);
                int n4 = int16_t(*Pointer<uint16_t>(i * 2 + chargeShopBoardFrame.address + 160));
                if (n4 >= 91 && n4 < 95)
                    Pointer<ChargeShopBoardFrame>(i + chargeShopBoardFrame.address)->kinds[0] = *Pointer<uint8_t>(n4 * 2 + (i * 32 + shopBag) + 7506);
                else if (n4 == 90)
                    Pointer<ChargeShopBoardFrame>(i + chargeShopBoardFrame.address)->kinds[0] = uint16_t(Member(AttachList, weaponId, uint32_t(i * 32 + shopBag + 7682)));
                else
                    Pointer<ChargeShopBoardFrame>(i + chargeShopBoardFrame.address)->kinds[0] = 0;
            }
        }
        else if (bagTab)
        {
            if (bagTab == 1)
            {
                for (i = 0; turn(i < 30); i++)
                {
                    chargeShopBoardFrame->numbers[i] = uint16_t(w.shopBag->weapons[i].weaponId);
                    Pointer<ChargeShopBoardFrame>(i + chargeShopBoardFrame.address)->kinds[0] = 0;
                }
            }
        }
        else
        {
            for (i = 0; turn(i < 60); i++)
            {
                chargeShopBoardFrame->numbers[i] = uint16_t(w.shopBag->items[i]);
                Pointer<ChargeShopBoardFrame>(i + chargeShopBoardFrame.address)->kinds[0] = 0;
            }
        }
        while (turn(i < 60))
        {
            chargeShopBoardFrame->numbers[i] = -1;
            Pointer<ChargeShopBoardFrame>(i + chargeShopBoardFrame.address)->kinds[0] = 0;
            i++;
        }
        ShopIconDraw(frame + 0xa0, frame + 0x190, 128, n3 + 4, fptosi2 + 6, n, n2, 128);
        int n4 = 0;
        if (bagTab == 2)
            n4 = 1;
        else if (bagTab == 1)
            n4 = 10;
        else if (!bagTab)
            n4 = 12;
        PersonalBoardTagDraw(bagTab, x4, y4, w.shopTexture, n4, alpha);
        PersonalBoardDrawWaku(x4, y4, w.shopTexture, alpha);
        PersonalBoardScrlBarDraw(int16_t(ChargeShopMax[bagTab]), x4, y4, AddressOf(g_ShopMenu, scrollBarPos), shopMenu().goodsFirstRow, w.shopTexture, alpha);
        ChargeShopMaxDraw(int16_t(ChargeShopMax[bagTab]), x4, y4, alpha);
    }

    // void DrawItemShopBoard2(int x, int y, int alpha): the item shop's board: the scroll eased, the board, the
    // shop's 30 goods (shopList's list, 0xFC bytes each) as icons five to a row (an attachment 91..94 or 90 its
    // own), the sell ticket, the title (two halves), the frame, the scroll bar (30) and the check button. s5 x, s4 y,
    // s6 alpha, s1 the board's x, s0 the row's y, s2 / s7 an icon's x / y, s3 the good, sp + 0xA0 y + 9.
    DC_FUNCTION(0x1ec370, "DrawItemShopBoard2__Fiii", void, DrawItemShopBoard2, (int x4, int y4, int alpha))
    {
        Frame<0xd0> frame;
        World &w = world();
        uint32_t n = y4 + 9;
        int n2 = y4 + 169;
        int n3 = x4 + 20;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float goodsScrollY = shopMenu().goodsScrollY;
        Float f2 = goodsScrollY + (Float(y4 + 6 - goodsFirstRow * 40) - goodsScrollY) / 4.0f;
        shopMenu().goodsScrollY = f2;
        int fptosi2 = fptosi(f2);
        DrawPerBoardDraw(0, 30, n3, fptosi2, n, n2, w.shopTexture, 128);
        int i = n3 + 2;
        int i2 = fptosi2 + 6;
        for (int i3 = 0; turn(i3 < 30); i3++)
        {
            Pointer<ShopGood> shopList = w.shopList;
            int item = shopList[i3].item;
            int values = 0;
            if (item >= 91 && item < 95)
                values = Element(AttachList, values, item * 2 + (shopList.address + i3 * 252) - 170);
            if (item == 90)
                values = int16_t(*Pointer<uint16_t>(i3 * 252 + shopList.address + 6));
            DrawIconParts(item, i, i2, n, n2, alpha, values);
            i += 40;
            if (i3 % 5 == 4)
            {
                i = n3 + 2;
                i2 += 40;
            }
        }
        DrawSellTicket_2(n3 + 2, fptosi2 + 6, n, n2, 128);
        *Pointer<uint32_t>(frame + 0xb0) = x4;
        *Pointer<uint32_t>(frame + 0xb4) = y4 - 19;
        *Pointer<uint32_t>(frame + 0xb8) = 128;
        *Pointer<uint32_t>(frame + 0xbc) = 20;
        *Pointer<uint32_t>(frame + 0xc0) = 256;
        *Pointer<uint32_t>(frame + 0xc4) = 124;
        *Pointer<uint32_t>(frame + 0xc8) = 128;
        *Pointer<uint32_t>(frame + 0xcc) = 20;
        DrawMenu2DSprite(w.shopTexture, frame + 0xb0, frame + 0xc0, alpha);
        *Pointer<uint32_t>(frame + 0xb0) += 128;
        *Pointer<uint32_t>(frame + 0xc0) += 128;
        *Pointer<uint32_t>(frame + 0xc4) = 28;
        DrawMenu2DSprite(w.shopTexture, frame + 0xb0, frame + 0xc0, alpha);
        PersonalBoardDrawWaku(x4, y4, w.shopTexture, 128);
        PersonalBoardScrlBarDraw(30, x4, y4, AddressOf(g_ShopMenu, scrollBarPos), shopMenu().goodsFirstRow, w.shopTexture, 128);
        DrawCheckButton(x4 + 168, y4 + 170, 128);
    }

    // void DrawChargeShop(): the charge shop drawn.
    DC_FUNCTION(0x1ea7a0, "DrawChargeShop__Fv", void, DrawChargeShop, ())
    {
        Frame<0x70> frame;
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
                *Pointer<uint64_t>(frame + 0x60) = *Pointer<uint64_t>(0x2a1ff8);
                int n2 = *Pointer<uint32_t>(phase3 * 4 + (frame + 0) + 28);
                if (commonMenuMes1().mesId != n2)
                    ClsMes_MakeMesWin(CommonMenuMes1, n2);
                commonMenuMes1().x = 330;
                commonMenuMes1().y = 190;
                if (shopMenu().phase == 17)
                    commonMenuMes1().x = 150;
                commonMenuMes1().fitToText = 1;
                ClsMes_Step(CommonMenuMes1);
                ClsMes_DrawMesWin(CommonMenuMes1);
            }
            int fptosi2 = fptosi(asFloat(*ShopHelpWinPos));
            int fptosi3 = fptosi(asFloat(ShopHelpWinPos[1]));
            MenuHelpWinDraw(fptosi2, fptosi3, asFloat(*ShopHelpWinW), asFloat(*ShopHelpWinH), 128);
            GetMainMenuRightHelpMsgLangOffset(frame + 0x68, frame + 0x6c);
            commonMenuMes2().x = fptosi(asFloat(*ShopHelpWinPos) + Float(int(*Pointer<uint32_t>(frame + 0x68))));
            commonMenuMes2().y = fptosi(asFloat(ShopHelpWinPos[1]) + Float(int(*Pointer<uint32_t>(frame + 0x6c))));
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
                int n2 = 1305;
                uint64_t lang4And5X = chargeShopMesX().lang4And5X;
                Float lang6X = asFloat(chargeShopMesX().lang6X);
                *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x292770);
                *Pointer<uint64_t>(frame + 0x40 + 16) = lang4And5X;
                *Pointer<uint32_t>(frame + 0x40 + 24) = lang6X.bits;
                int n3 = (shopMenu().language << 2) + (frame + 0);
                atoraNameMes().x = int16_t(*Pointer<uint16_t>(n3 + 64));
                if (shopMenu().focus == 1)
                {
                    n2 = 1304;
                    atoraNameMes().x = int16_t(*Pointer<uint16_t>(n3 + 66));
                }
                if (atoraNameMes().mesId != n2)
                    ClsMes_MakeMesWin(AtoraNameMes, n2);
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
    DC_FUNCTION(0x1eca30, "DrawSellTicket_2__Fiiiii", void, DrawSellTicket_2, (int a0, int a1, int a2, int a3, int a4))
    {
        World &w = world();
        int i = a0;
        int i2 = a1;
        for (int i3 = 0; turn(i3 < 30); i3++)
        {
            int n = *Pointer<uint32_t>(w.shopFlags + i3 * 4);
            if (!n)
            {
                i += 40;
                if (i3 % 5 == 4)
                {
                    i = a0;
                    i2 += 40;
                }
            }
            else
            {
                int n2 = 1;
                if (Pointer<ShopGood>(w.shopList.address + i3 * 252)->item < 81)
                    n2 = 0;
                if (!shopMenu().focus && i3 == shopMenu().cursor)
                    n2 = 0;
                int n3 = 0;
                if (n == 2)
                    n3 = 1;
                if (n2)
                    DrawSmallSellTicket(n3, i, i2, a2, a3, a4);
                i += 40;
                if (i3 % 5 == 4)
                {
                    i = a0;
                    i2 += 40;
                }
            }
        }
    }

    // void DrawSellTicket22(int, int, int, int, int): the buy ticket drawn.
    DC_FUNCTION(0x1ecd10, "DrawSellTicket22__Fiiiii", void, DrawSellTicket22, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        World &w = world();
        int bagTab = shopMenu().bagTab;
        Float word08 = asFloat(sellTicketTable().word08);
        *Pointer<uint64_t>(frame + 0x90) = *Pointer<uint64_t>(0x292840 /* "d" */);
        *Pointer<uint32_t>(frame + 0x90 + 8) = word08.bits;
        Pointer<CDngStatusData> shopParty = w.shopParty;
        if (bagTab == 2)
        {
            for (int i = 0; turn(i < 40); i++)
            {
                if (*Pointer<uint32_t>(w.shopAttachFlags + i * 4) == 1)
                {
                    int itemId = shopParty->attachStock[i].itemId;
                    if (itemId >= 81)
                        DrawLocalTicket(a0, a1, a2, a3, i, itemId, 128);
                }
            }
            return;
        }
        if (bagTab != 1)
        {
            if (bagTab)
                return;
            for (int i = 0; turn(i < 100); i++)
            {
                if (*Pointer<uint32_t>(w.shopItemFlags + i * 4) == 1)
                {
                    int items = shopParty->items[i];
                    if (items >= 132)
                        DrawLocalTicket(a0, a1, a2, a3, i, items, a4);
                }
            }
            return;
        }
        for (int i = 0; turn(i < 6); i++)
        {
            Pointer<WeaponHave> weaponHave = AddressOf(w.shopParty, charaWeapons[i].weapons[0]);
            for (int i2 = 0; turn(i2 < 10); i2++)
            {
                if (*Pointer<uint32_t>(w.shopWeaponFlags + i * 40 + i2 * 4) == 1)
                {
                    int weaponId = weaponHave[i2].weaponId;
                    if (weaponId >= 257)
                        DrawLocalTicket(a0, a1, a2, a3, i2 + i * 10, weaponId, 128);
                }
            }
        }
    }

    // DrawLocalTicket(int, int, int, int, int, int, int): it calls CalItemMoney, DrawBigSellTicket,
    // DrawSmallSellTicket.
    DC_FUNCTION(0x1ecbc0, "DrawLocalTicket__Fiiiiiii", void, DrawLocalTicket, (int a0, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        if (a4 != shopMenu().cursor || shopMenu().focus != 1)
        {
            int n = a4 % 5;
            int n2 = a4 / 5;
            DrawSmallSellTicket(0, a0 + n * 40, a1 + n2 * 40, a2, a3, a6);
            return;
        }
        int calItemMoney = CalItemMoney(a5, 0);
        if (calItemMoney < 0)
            calItemMoney = 1;
        int n = a4 % 5;
        int n2 = a0 + n * 40;
        int n3 = a4 / 5;
        int n4 = a1 + n3 * 40;
        if (n4 < a2 && n4 >= a3)
            return;
        DrawBigSellTicket(0, calItemMoney, n2, n4, 128);
    }
}
