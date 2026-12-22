// The shops' boards: the item shop's (DrawItemShopBoard2: its 30 goods, the sell ticket, the title, the frame, the
// scroll bar and the check button) and the charge shop's (ChargeShopBoardDraw: the bag's items, weapons or
// attachments by the tab, their icons, the tabs, the frame, the scroll bar and the count of goods past a kind's
// first (ChargeShopMaxDraw)); the money board (DrawMoneyCheckBoard2: the buys' and sells' difference with its sign),
// the shop's icon (DrawShopIcon), the check button (DrawCheckButton, its blink), the sell tickets (DrawSmallSellTicket
// clipped to the list, DrawBigSellTicket with a number). The shop's texture ("shop") left guest RAM for the native
// world (world.h: shopTexture). The boards' scroll eases a quarter of the way to the row each frame (0x1D9023C).
// GS use, reported plainly: none here; the sprites go through DrawMenu2DSprite (the port's 2D sprites).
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }

        constexpr uint32_t kSprite = 0x22cf20, kNumber = 0x217dc0, kFptosi = 0x1110b0, kWaku = 0x22ffc0,
                           kScrollBar = 0x230720, kPerBoard = 0x230dc0;

        uint32_t &local(const Call &call, uint32_t off) { return word(call, call.sp() + off); }

        // A rectangle of four words on the stack.
        void rect(const Call &call, uint32_t off, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
        {
            local(call, off) = x;
            local(call, off + 4) = y;
            local(call, off + 8) = w;
            local(call, off + 0xc) = h;
        }

        // The shop texture's sprite from the rectangles at sp + dst and sp + src.
        bool sprite(const Call &call, uint32_t dst, uint32_t src, uint32_t ret)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = sx(world().shopTexture);
            r[5].ud[0] = sx(call.sp() + dst);
            r[6].ud[0] = sx(call.sp() + src);
            return call.callGuest(8, kSprite, ret); // DrawMenu2DSprite
        }

        // The board's scroll (r6 the top): the row's y (+ 0x246's byte x 40 up) eased a quarter of the way from
        // 0x1D9023C, kept there and in f12 for fptosi; s0 the row's y.
        void scroll(const Call &call)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = shopMenu(call.ram).goodsFirstRow;
            r[16].ud[0] = sx(r[6].uw[0] - (((r[3].uw[0] << 2) + r[3].uw[0]) << 3));
            r[1].ud[0] = 0x1d90000;
            f[2] = shopMenu(call.ram).goodsScrollY;
            f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[16].uw[0]), f[2]);
            r[2].ud[0] = 0x40800000;
            f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
            f[12] = bozo::fadd(call.ctx, f[2], f[0]);
            r[1].ud[0] = 0x1d90000;
            shopMenu(call.ram).goodsScrollY = f[12];
        }

        // The scroll bar's arguments after a0..a2: the scroll (0x1D90240), the row byte, the texture.
        void scrollBar(const Call &call)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1d90000;
            r[7].ud[0] = sx(0x1d90240);
            r[1].ud[0] = 0x1d90000;
            r[8].ud[0] = shopMenu(call.ram).goodsFirstRow;
            r[9].ud[0] = sx(world().shopTexture);
        }
    }

    // void DrawShopIcon(int x, int y, int second, int alpha): the shop's icon (40 high; the second one lower, wider).
    DC_FUNCTION(0x1e77d0, "DrawShopIcon__Fiiii", void, DrawShopIcon, (int x, int y, int second, int alpha))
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
        *Pointer<uint32_t>(frame + 0x10) = x;
        *Pointer<uint32_t>(frame + 0x14) = y;
        *Pointer<uint32_t>(frame + 0x18) = n2;
        *Pointer<uint32_t>(frame + 0x1c) = 40;
        DrawMenu2DSprite(world().shopTexture, frame + 0x10, frame + 0x20, alpha);
    }

    // void DrawMoneyCheckBoard2(int x, int y, int alpha): the money board, the buys' less the sells' total
    // (BuyMoneyCheck2 - SellMoneyCheck2) as a number (0x292820's digits: lower ones for a loss, lower still for a
    // gain) and its sign. s5 x, s4 y, s3 alpha, s0 the difference, s1 / s2 the sign's u / v.
    DC_FUNCTION(0x1ec640, "DrawMoneyCheckBoard2__Fiii", void, DrawMoneyCheckBoard2, (int x, int y, int alpha))
    {
        Frame<0xc0> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0x90) = 208;
        *Pointer<uint32_t>(frame + 0x94) = 192;
        *Pointer<uint32_t>(frame + 0x98) = 96;
        *Pointer<uint32_t>(frame + 0x9c) = 28;
        *Pointer<uint32_t>(frame + 0x80) = x;
        *Pointer<uint32_t>(frame + 0x84) = y + 1;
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
        int n4 = y + 7;
        int abs2 = abs(n);
        int drawMenuNumber = DrawMenuNumber(abs2, x + 84, n4, w.shopTexture, frame + 0x70, 1, alpha);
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
    DC_FUNCTION(0x1ec7d0, "DrawCheckButton__Fiii", void, DrawCheckButton, (int x, int y, int alpha))
    {
        Frame<0x30> frame;
        int n = 304;
        if (int16_t(shopMenu().phase) == 26)
        {
            n = 400;
            if (int(shopMenu().phaseFrames) >= 9)
                shopMenu().phase = 0;
        }
        *Pointer<uint32_t>(frame + 0x20) = n;
        *Pointer<uint32_t>(frame + 0x24) = 144;
        *Pointer<uint32_t>(frame + 0x28) = 96;
        *Pointer<uint32_t>(frame + 0x2c) = 32;
        *Pointer<uint32_t>(frame + 0x10) = x;
        *Pointer<uint32_t>(frame + 0x14) = y;
        *Pointer<uint32_t>(frame + 0x18) = 96;
        *Pointer<uint32_t>(frame + 0x1c) = 32;
        DrawMenu2DSprite(world().shopTexture, frame + 0x10, frame + 0x20, alpha);
    }

    // void DrawSmallSellTicket(int sold, int x, int y, int top, int bottom, int alpha): a row's small ticket (v 176,
    // 188 sold), clipped to the list's top and bottom (MenuTextureClip), none outside it.
    DC_FUNCTION(0x1ec870, "DrawSmallSellTicket__Fiiiiii", void, DrawSmallSellTicket, (int sold, int x, int y, int top, int bottom, int alpha))
    {
        Frame<0x60> frame;
        int n = x + 22;
        *Pointer<uint32_t>(frame + 0x54) = y + 24;
        *Pointer<uint32_t>(frame + 0x58) = 176;
        *Pointer<uint32_t>(frame + 0x5c) = 12;
        if (sold)
            *Pointer<uint32_t>(frame + 0x58) = 188;
        int n2 = *Pointer<uint32_t>(frame + 0x54);
        if (top >= n2 + 12)
            return;
        if (n2 >= bottom)
            return;
        MenuTextureClip(frame + 0x54, frame + 0x58, frame + 0x5c, top, bottom);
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
    DC_FUNCTION(0x1ec950, "DrawBigSellTicket__Fiiiii", void, DrawBigSellTicket, (int sold, int number, int x, int y, int alpha))
    {
        Frame<0x80> frame;
        World &w = world();
        int n = x + 18;
        int n2 = y + 20;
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
    DC_FUNCTION(0x1ead50, "ChargeShopMaxDraw__Fiiii", void, ChargeShopMaxDraw, (int number, int x, int y, int alpha))
    {
        Frame<0x80> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0x70) = 256;
        *Pointer<uint32_t>(frame + 0x74) = 144;
        *Pointer<uint32_t>(frame + 0x78) = 48;
        *Pointer<uint32_t>(frame + 0x7c) = 48;
        *Pointer<uint32_t>(frame + 0x60) = x + 210;
        *Pointer<uint32_t>(frame + 0x64) = y - 39;
        *Pointer<uint32_t>(frame + 0x68) = 48;
        *Pointer<uint32_t>(frame + 0x6c) = 47;
        DrawMenu2DSprite(w.shopTexture, frame + 0x60, frame + 0x70, alpha);
        int n = frame + 0x50;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x292790);
        DrawMenuNumber(number, x + 247, y - 14, w.shopTexture, n, 1, alpha);
        int n2 = x + 242;
        int n3 = y - 34;
        int i = 0;
        int bagTab = shopMenu().bagTab;
        if (bagTab == 2)
        {
            for (int i2 = 0; turn(i2 < 30); i2++)
            {
                if (int16_t(Pointer<AttachList>((i2 << 5) + w.shopBag + 7680)->itemId) >= 81)
                    i++;
            }
        }
        else if (bagTab != 1)
        {
            if (!bagTab)
            {
                for (int i3 = 0; turn(i3 < 60); i3++)
                {
                    if (int16_t(*Pointer<uint16_t>(w.shopBag + (i3 << 1))) >= 132)
                        i++;
                }
            }
        }
        else
        {
            for (int i4 = 0; turn(i4 < 30); i4++)
            {
                if (int16_t(Pointer<WeaponHave>((((i4 << 5) - i4) << 3) + w.shopBag + 240)->weaponId) >= 257)
                    i++;
            }
        }
        DrawMenuNumber(i, n2, n3, w.shopTexture, frame + 0x50, 1, alpha);
    }

    // void ChargeShopBoardDraw(int x, int y, int alpha): the charge shop's board: the scroll eased, the board, the
    // tab's goods (sp + 0xA0: 60 numbers, -1 past them; sp + 0x190: their kinds' bytes: the attachments' 91..94 and
    // 90 their own) drawn by ShopIconDraw, the tabs (PersonalBoardTagDraw: kind 12, 10 or 1), the frame, the scroll
    // bar by the tab's count (gp - 0x7800's halves) and the count box. s5 x, s4 y, s3 alpha, s1 the tab, s2 the
    // slot, s0 the row's y (then the count's half).
    DC_FUNCTION(0x1eaf40, "ChargeShopBoardDraw__Fiii", void, ChargeShopBoardDraw, (int x, int y, int alpha))
    {
        Frame<0x210> frame;
        World &w = world();
        int n = y + 9;
        int n2 = y + 169;
        int n3 = x + 20;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float goodsScrollY = asFloat(shopMenu().goodsScrollY);
        Float f = goodsScrollY + (Float(y + 6 - (((goodsFirstRow << 2) + goodsFirstRow) << 3)) - goodsScrollY) / 4.0f;
        shopMenu().goodsScrollY = f.bits;
        int fptosi2 = fptosi(f);
        DrawPerBoardDraw(0, 100, n3, fptosi2, n, n2, w.shopTexture, alpha);
        int bagTab = shopMenu().bagTab;
        int i = 0;
        if (bagTab == 2)
        {
            for (i = 0; turn(i < 30); i++)
            {
                int shopBag = w.shopBag;
                int n4 = i << 5;
                int n5 = n4 + shopBag;
                int n6 = (i << 1) + (frame + 0) + 160;
                *Pointer<uint16_t>(n6) = Pointer<AttachList>(n5 + 7680)->itemId;
                int n7 = int16_t(*Pointer<uint16_t>(n6));
                if (n7 >= 91 && n7 < 95)
                    Pointer<ChargeShopBoardFrame>(i + (frame + 0))->kinds[0] = *Pointer<uint8_t>((n7 << 1) + n5 + 7506);
                else if (n7 == 90)
                    Pointer<ChargeShopBoardFrame>(i + (frame + 0))->kinds[0] = Member(AttachList, weaponId, uint32_t(n4 + shopBag + 7682));
                else
                    Pointer<ChargeShopBoardFrame>(i + (frame + 0))->kinds[0] = 0;
            }
        }
        else if (bagTab)
        {
            if (bagTab == 1)
            {
                for (i = 0; turn(i < 30); i++)
                {
                    Pointer<ChargeShopBoardFrame>(frame + 0)->numbers[i] = Pointer<CStockItem>(w.shopBag)->weapons[i].weaponId;
                    Pointer<ChargeShopBoardFrame>(i + (frame + 0))->kinds[0] = 0;
                }
            }
        }
        else
        {
            for (i = 0; turn(i < 60); i++)
            {
                int n8 = i << 1;
                Pointer<ChargeShopBoardFrame>(n8 + (frame + 0))->numbers[0] = Pointer<CStockItem>(w.shopBag + n8)->items[0];
                Pointer<ChargeShopBoardFrame>(i + (frame + 0))->kinds[0] = 0;
            }
        }
        while (turn(i < 60))
        {
            Pointer<ChargeShopBoardFrame>(frame + 0)->numbers[i] = 65535;
            Pointer<ChargeShopBoardFrame>(i + (frame + 0))->kinds[0] = 0;
            i++;
        }
        ShopIconDraw(frame + 0xa0, frame + 0x190, 128, n3 + 4, fptosi2 + 6, n, n2, 128);
        int n9 = 0;
        if (bagTab == 2)
            n9 = 1;
        else if (bagTab == 1)
            n9 = 10;
        else if (!bagTab)
            n9 = 12;
        PersonalBoardTagDraw(bagTab, x, y, w.shopTexture, n9, alpha);
        PersonalBoardDrawWaku(x, y, w.shopTexture, alpha);
        int n10 = (bagTab << 1) + 0x2a1ff0;
        PersonalBoardScrlBarDraw(int16_t(*Pointer<uint16_t>(n10)), x, y, 0x1d90240, shopMenu().goodsFirstRow, w.shopTexture, alpha);
        ChargeShopMaxDraw(int16_t(*Pointer<uint16_t>(n10)), x, y, alpha);
    }

    // void DrawItemShopBoard2(int x, int y, int alpha): the item shop's board: the scroll eased, the board, the
    // shop's 30 goods (shopList's list, 0xFC bytes each) as icons five to a row (an attachment 91..94 or 90 its
    // own), the sell ticket, the title (two halves), the frame, the scroll bar (30) and the check button. s5 x, s4 y,
    // s6 alpha, s1 the board's x, s0 the row's y, s2 / s7 an icon's x / y, s3 the good, sp + 0xA0 y + 9.
    DC_FUNCTION(0x1ec370, "DrawItemShopBoard2__Fiii", void, DrawItemShopBoard2, (int x, int y, int alpha))
    {
        Frame<0xd0> frame;
        World &w = world();
        uint32_t n = y + 9;
        int n2 = y + 169;
        int n3 = x + 20;
        int goodsFirstRow = shopMenu().goodsFirstRow;
        Float goodsScrollY = asFloat(shopMenu().goodsScrollY);
        Float f = goodsScrollY + (Float(y + 6 - (((goodsFirstRow << 2) + goodsFirstRow) << 3)) - goodsScrollY) / 4.0f;
        shopMenu().goodsScrollY = f.bits;
        int fptosi2 = fptosi(f);
        DrawPerBoardDraw(0, 30, n3, fptosi2, n, n2, w.shopTexture, 128);
        int i = n3 + 2;
        int i2 = fptosi2 + 6;
        for (int i3 = 0; turn(i3 < 30); i3++)
        {
            int shopList = w.shopList;
            int n4 = ((i3 << 6) - i3) << 2;
            Pointer<ShopGood> shopGood(shopList + n4);
            int item = int16_t(shopGood->item);
            int values = 0;
            if (item >= 91 && item < 95)
                values = int16_t(Pointer<AttachList>(shopGood.address)->values[item - 89]);
            if (item == 90)
                values = int16_t(*Pointer<uint16_t>(n4 + shopList + 6));
            DrawIconParts(item, i, i2, n, n2, alpha, values);
            i += 40;
            if (i3 % 5 == 4)
            {
                i = n3 + 2;
                i2 += 40;
            }
        }
        DrawSellTicket_2(n3 + 2, fptosi2 + 6, n, n2, 128);
        *Pointer<uint32_t>(frame + 0xb0) = x;
        *Pointer<uint32_t>(frame + 0xb4) = y - 19;
        *Pointer<uint32_t>(frame + 0xb8) = 128;
        *Pointer<uint32_t>(frame + 0xbc) = 20;
        *Pointer<uint32_t>(frame + 0xc0) = 256;
        int n5 = frame + 0xc4;
        *Pointer<uint32_t>(n5) = 124;
        *Pointer<uint32_t>(frame + 0xc8) = 128;
        *Pointer<uint32_t>(frame + 0xcc) = 20;
        DrawMenu2DSprite(w.shopTexture, frame + 0xb0, frame + 0xc0, alpha);
        *Pointer<uint32_t>(frame + 0xb0) += 128;
        *Pointer<uint32_t>(frame + 0xc0) += 128;
        *Pointer<uint32_t>(n5) = 28;
        DrawMenu2DSprite(w.shopTexture, frame + 0xb0, frame + 0xc0, alpha);
        PersonalBoardDrawWaku(x, y, w.shopTexture, 128);
        PersonalBoardScrlBarDraw(30, x, y, 0x1d90240, shopMenu().goodsFirstRow, w.shopTexture, 128);
        DrawCheckButton(x + 168, y + 170, 128);
    }

    // void DrawChargeShop(): the charge shop drawn.
    DC_FUNCTION(0x1ea7a0, "DrawChargeShop__Fv", void, DrawChargeShop, ())
    {
        Frame<0x70> frame;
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
                n = 128 - ((phaseFrames << 1) + phaseFrames);
            }
        }
        else
        {
            int phaseFrames2 = shopMenu().phaseFrames;
            n = (phaseFrames2 << 1) + phaseFrames2 + 64;
        }
        if (n < 64)
            n = 64;
        if (n >= 129)
            n = 128;
        FrameImageDraw(n, 128);
        if (shopMenu().texturesLoaded)
        {
            MenuTextureReload(int16_t(shopMenu().townBlock));
            DrawPersonalBoard(340, 132, shopMenu().bagTab, 128, 0);
            CommonTrushDraw(562, 280, 128);
            CommonMoneyBoardDraw(355, 300, Pointer<CDngStatusData>(w.shopParty)->money, 128);
            ChargeShopBoardDraw(50, 132, 128);
            if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) < 81)
                ChargeShopLRDraw(128);
            int phase2 = int16_t(shopMenu().phase);
            if (phase2 != 24 && phase2 != 25)
            {
                int focus = int16_t(shopMenu().focus);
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
                if (int16_t(Pointer<HaveItem>(w.shopHaveItems)->itemId) >= 81)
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
            ShopIconMove_IconAutoMoveDraw(0x1d90280);
            ShopIconMove_IconAutoMove(0x1d90280, w.shopNoInput, 0);
            int phase3 = int16_t(shopMenu().phase);
            if (phase3 != 17 && phase3 != 18)
                commonMenuMes1().fitToText = 0;
            else
            {
                *Pointer<uint64_t>(frame + 0x60) = *Pointer<uint64_t>(0x2a1ff8);
                int n3 = *Pointer<uint32_t>((phase3 << 2) + (frame + 0) + 28);
                if (commonMenuMes1().mesId != n3)
                    ClsMes_MakeMesWin(0x1da0b90, n3);
                commonMenuMes1().x = 330;
                commonMenuMes1().y = 190;
                if (int16_t(shopMenu().phase) == 17)
                    commonMenuMes1().x = 150;
                commonMenuMes1().fitToText = 1;
                ClsMes_Step(0x1da0b90);
                ClsMes_DrawMesWin(0x1da0b90);
            }
            int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c98)));
            int fptosi3 = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c9c)));
            MenuHelpWinDraw(fptosi2, fptosi3, asFloat(*Pointer<uint32_t>(0x2a2ca4)), asFloat(*Pointer<uint32_t>(0x2a2ca0)), 128);
            GetMainMenuRightHelpMsgLangOffset(frame + 0x68, frame + 0x6c);
            commonMenuMes2().x = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c98)) + Float(int(*Pointer<uint32_t>(frame + 0x68))));
            commonMenuMes2().y = fptosi(asFloat(*Pointer<uint32_t>(0x2a2c9c)) + Float(int(*Pointer<uint32_t>(frame + 0x6c))));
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
                int n4 = 1305;
                int n5 = frame + 0x40;
                uint64_t lang4And5X = chargeShopMesX().lang4And5X;
                Float lang6X = asFloat(chargeShopMesX().lang6X);
                *Pointer<Quad>(n5) = *Pointer<Quad>(0x292770);
                *Pointer<uint64_t>(n5 + 16) = lang4And5X;
                *Pointer<uint32_t>(n5 + 24) = lang6X.bits;
                int n6 = (int16_t(shopMenu().language) << 2) + (frame + 0);
                atoraNameMes().x = int16_t(*Pointer<uint16_t>(n6 + 64));
                if (int16_t(shopMenu().focus) == 1)
                {
                    n4 = 1304;
                    atoraNameMes().x = int16_t(*Pointer<uint16_t>(n6 + 66));
                }
                if (atoraNameMes().mesId != n4)
                    ClsMes_MakeMesWin(0x1da52d0, n4);
                atoraNameMes().fitToText = 1;
                atoraNameMes().y = 354;
                ClsMes_Step(0x1da52d0);
                ClsMes_DrawMesWin(0x1da52d0);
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
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 30)
                return;
            loopTurned();
            int n = *Pointer<uint32_t>(w.shopFlags + (i3 << 2));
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
                if (int16_t(Pointer<ShopGood>(w.shopList + (((i3 << 6) - i3) << 2))->item) < 81)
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
            i3++;
        }
    }

    // void DrawSellTicket22(int, int, int, int, int): the buy ticket drawn.
    DC_FUNCTION(0x1ecd10, "DrawSellTicket22__Fiiiii", void, DrawSellTicket22, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xa0> frame;
        World &w = world();
        int bagTab = shopMenu().bagTab;
        int n = frame + 0x90;
        Float word08 = asFloat(sellTicketTable().word08);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x292840);
        *Pointer<uint32_t>(n + 8) = word08.bits;
        int shopParty = w.shopParty;
        int n2 = shopParty + 17248;
        Pointer<AttachList> attachList(shopParty + 34044);
        if (bagTab == 2)
        {
            int i = 0;
            for (;;)
            {
                if (i >= 40)
                    return;
                loopTurned();
                if (*Pointer<uint32_t>(w.shopAttachFlags + (i << 2)) == 1)
                {
                    int itemId = int16_t(attachList[i].itemId);
                    if (itemId >= 81)
                        DrawLocalTicket(a0, a1, a2, a3, i, itemId, 128);
                }
                i++;
            }
        }
        if (bagTab != 1)
        {
            if (bagTab)
                return;
            int i2 = 0;
            for (;;)
            {
                if (i2 >= 100)
                    return;
                loopTurned();
                if (*Pointer<uint32_t>(w.shopItemFlags + (i2 << 2)) == 1)
                {
                    int items = int16_t(Element(CDngStatusData, items, uint32_t((i2 << 1) + n2 + 14)));
                    if (items >= 132)
                        DrawLocalTicket(a0, a1, a2, a3, i2, items, a4);
                }
                i2++;
            }
        }
        int i3 = 0;
        int n3;
        int weaponId;
        for (;;)
        {
            if (i3 >= 6)
                return;
            loopTurned();
            Pointer<WeaponHave> weaponHave(w.shopParty + i3 * 2728 + 17676);
            for (int i4 = 0; turn(i4 < 10); i4++)
            {
                n3 = (i3 << 2) + i3;
                if (*Pointer<uint32_t>(w.shopWeaponFlags + (n3 << 3) + (i4 << 2)) == 1)
                {
                    weaponId = int16_t(weaponHave[i4].weaponId);
                    if (weaponId >= 257)
                        DrawLocalTicket(a0, a1, a2, a3, i4 + (n3 << 1), weaponId, 128);
                }
            }
            i3++;
        }
    }

    // DrawLocalTicket(int, int, int, int, int, int, int): it calls CalItemMoney, DrawBigSellTicket,
    // DrawSmallSellTicket.
    DC_ROUTINE(0x1ecbc0, "DrawLocalTicket__Fiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1ecc0c: goto L1ecc0c;
        case 0x1ecc8c: goto L1ecc8c;
        case 0x1eccfc: goto L1eccfc;
        default: break;
        }
        call.open(0x10, saves);
        r[14] = r[4];
        r[13] = r[5];
        r[12] = r[6];
        r[11] = r[7];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(shopMenu(call.ram).cursor);
        if (r[8].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4] = r[9];
                r[5] = {};
                if (call.callGuest(8, 0x1eb2d0, 0x1ecc0c)) // CalItemMoney
                    return;
            L1ecc0c:
                r[5] = r[2];
                if (sd(r[5].ud[0]) < 0)
                {
                    r[5].ud[0] = 1;
                }
                r[7].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[7].uw[0]);
                r[4].ud[0] = call.ctx->hi;
                r[3].ud[0] = sx(((r[4].uw[0] << 2) + r[4].uw[0]) << 3);
                r[6].ud[0] = sx(r[14].uw[0] + r[3].uw[0]);
                bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[7].uw[0]);
                if (r[7].ud[0] == 0)
                {
                    call.ctx->pc = 0x1ecc4c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(((r[4].uw[0] << 2) + r[4].uw[0]) << 3);
                r[7].ud[0] = sx(r[13].uw[0] + r[3].uw[0]);
                r[1].ud[0] = sd(r[7].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[1].ud[0] = sd(r[7].ud[0]) < sd(r[11].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L1eccfc;
                }
                r[4] = {};
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x1ec950, 0x1ecc8c)) // DrawBigSellTicket
                    return;
            L1ecc8c:
                goto L1eccfc;
            }
        }
        r[4].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
        r[6].ud[0] = sx(r[14].uw[0] + r[2].uw[0]);
        bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[4].uw[0]);
        if (r[4].ud[0] == 0)
        {
            call.ctx->pc = 0x1eccc4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
        r[7].ud[0] = sx(r[13].uw[0] + r[2].uw[0]);
        r[4] = {};
        r[5] = r[6];
        r[6] = r[7];
        r[7] = r[12];
        r[8] = r[11];
        r[9] = r[10];
        if (call.callGuest(8, 0x1ec870, 0x1eccfc)) // DrawSmallSellTicket
            return;
    L1eccfc:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1ecbc0, 0x1ecc0c, 0x1ecc8c, 0x1eccfc);
}
