// The shops' boards: the item shop's (DrawItemShopBoard2: its 30 goods, the sell ticket, the title, the frame, the
// scroll bar and the check button) and the charge shop's (ChargeShopBoardDraw: the bag's items, weapons or
// attachments by the tab, their icons, the tabs, the frame, the scroll bar and the count of goods past a kind's
// first (ChargeShopMaxDraw)); the money board (DrawMoneyCheckBoard2: the buys' and sells' difference with its sign),
// the shop's icon (DrawShopIcon), the check button (DrawCheckButton, its blink), the sell tickets (DrawSmallSellTicket
// clipped to the list, DrawBigSellTicket with a number). The shop's texture ("shop") left guest RAM for the native
// world (world.h: shopTexture). The boards' scroll eases a quarter of the way to the row each frame (0x1D9023C).
// GS use, reported plainly: none here; the sprites go through DrawMenu2DSprite (the port's 2D sprites).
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
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, a))));
        }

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
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[16].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
            f[0] = r[16].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1d90000;
            f[2] = shopMenu(call.ram).goodsScrollY;
            f[1] = bozo::fsub(call.ctx, f[0], f[2]);
            r[2].ud[0] = 0x40800000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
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
    DC_ROUTINE(0x1e77d0, "DrawShopIcon__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1e782c)
            goto out;
        call.open(0x30, saves);
        r[3].ud[0] = 0x50;
        r[8].ud[0] = 0xa2;
        if (r[6].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x28);
            r[8].ud[0] = 0xc8;
        }
        r[2].ud[0] = 0x14;
        local(call, 0x20) = r[2].uw[0];
        local(call, 0x24) = r[3].uw[0];
        local(call, 0x28) = r[8].uw[0];
        r[2].ud[0] = 0x28;
        local(call, 0x2c) = r[2].uw[0];
        rect(call, 0x10, r[4].uw[0], r[5].uw[0], r[8].uw[0], r[2].uw[0]);
        if (sprite(call, 0x10, 0x20, 0x1e782c))
            return;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e77d0, 0x1e782c);

    // void DrawMoneyCheckBoard2(int x, int y, int alpha): the money board, the buys' less the sells' total
    // (BuyMoneyCheck2 - SellMoneyCheck2) as a number (0x292820's digits: lower ones for a loss, lower still for a
    // gain) and its sign. s5 x, s4 y, s3 alpha, s0 the difference, s1 / s2 the sign's u / v.
    DC_ROUTINE(0x1ec640, "DrawMoneyCheckBoard2__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ec6bc: goto board;
        case 0x1ec6c4: goto bought;
        case 0x1ec6d0: goto sold;
        case 0x1ec734: goto absolute;
        case 0x1ec758: goto number;
        case 0x1ec7a4: goto out;
        default: break;
        }
        call.open(0xc0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[2].ud[0] = 0xd0;
        local(call, 0x90) = r[2].uw[0];
        r[2].ud[0] = 0xc0;
        local(call, 0x94) = r[2].uw[0];
        r[3].ud[0] = 0x60;
        local(call, 0x98) = r[3].uw[0];
        r[2].ud[0] = 0x1c;
        local(call, 0x9c) = r[2].uw[0];
        local(call, 0x80) = r[21].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 1);
        local(call, 0x84) = r[2].uw[0];
        local(call, 0x88) = r[3].uw[0];
        r[2].ud[0] = 0x1b;
        local(call, 0x8c) = r[2].uw[0];
        r[7] = r[19];
        if (sprite(call, 0x80, 0x90, 0x1ec6bc))
            return;
    board:
        if (call.callGuest(8, 0x1eb3a0, 0x1ec6c4)) // BuyMoneyCheck2
            return;
    bought:
        r[12] = r[2];
        if (call.callGuest(8, 0x1eb540, 0x1ec6d0)) // SellMoneyCheck2
            return;
    sold:
        r[16].ud[0] = sx(r[2].uw[0] - r[12].uw[0]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292820);
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        if (sd(r[16].ud[0]) < 0)
        {
            r[2].ud[0] = sx(local(call, 0x74));
            r[2].ud[0] = sx(r[2].uw[0] + 0xc);
            local(call, 0x74) = r[2].uw[0];
            r[17].ud[0] = 0x84;
            r[18].ud[0] = 0xe8;
        }
        if (sd(r[16].ud[0]) > 0)
        {
            r[2].ud[0] = sx(local(call, 0x74));
            r[2].ud[0] = sx(r[2].uw[0] + 0x18);
            local(call, 0x74) = r[2].uw[0];
            r[17].ud[0] = 0x78;
            r[18].ud[0] = 0xf4;
        }
        r[21].ud[0] = sx(r[21].uw[0] + 0x54);
        r[20].ud[0] = sx(r[20].uw[0] + 7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1001c8, 0x1ec734)) // abs
            return;
    absolute:
        r[4] = r[2];
        r[5] = r[21];
        r[6] = r[20];
        r[7].ud[0] = sx(world().shopTexture);
        r[8].ud[0] = sx(call.sp() + 0x70);
        r[9].ud[0] = 1;
        r[10] = r[19];
        if (call.callGuest(8, kNumber, 0x1ec758)) // DrawMenuNumber
            return;
    number:
        r[21] = r[2];
        if (r[16].ud[0] == 0)
            goto out;
        local(call, 0xb0) = r[17].uw[0];
        local(call, 0xb4) = r[18].uw[0];
        r[3].ud[0] = 0xc;
        local(call, 0xb8) = r[3].uw[0];
        local(call, 0xbc) = r[3].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] - 0xc);
        rect(call, 0xa0, r[2].uw[0], r[20].uw[0], r[3].uw[0], r[3].uw[0]);
        r[7] = r[19];
        if (sprite(call, 0xa0, 0xb0, 0x1ec7a4))
            return;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1ec640, 0x1ec6bc, 0x1ec6c4, 0x1ec6d0, 0x1ec734, 0x1ec758, 0x1ec7a4);

    // void DrawCheckButton(int x, int y, int alpha): the check button; lit (u 400) while 0x1D90250 is 26, which ends
    // once 0x1D90254 reaches 9.
    DC_ROUTINE(0x1ec7d0, "DrawCheckButton__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1ec85c)
            goto out;
        call.open(0x30, saves);
        r[7] = r[6];
        r[6].ud[0] = 0x130;
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(shopMenu(call.ram).phase)));
        r[2].ud[0] = 0x1a;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[6].ud[0] = 0x190;
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(shopMenu(call.ram).phaseFrames);
            r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = 0x1d90000;
                shopMenu(call.ram).phase = 0;
            }
        }
        local(call, 0x20) = r[6].uw[0];
        r[2].ud[0] = 0x90;
        local(call, 0x24) = r[2].uw[0];
        r[3].ud[0] = 0x60;
        local(call, 0x28) = r[3].uw[0];
        r[2].ud[0] = 0x20;
        local(call, 0x2c) = r[2].uw[0];
        rect(call, 0x10, r[4].uw[0], r[5].uw[0], r[3].uw[0], r[2].uw[0]);
        if (sprite(call, 0x10, 0x20, 0x1ec85c))
            return;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1ec7d0, 0x1ec85c);

    // void DrawSmallSellTicket(int sold, int x, int y, int top, int bottom, int alpha): a row's small ticket (v 176,
    // 188 sold), clipped to the list's top and bottom (MenuTextureClip), none outside it.
    DC_ROUTINE(0x1ec870, "DrawSmallSellTicket__Fiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ec8ec: goto clipped;
        case 0x1ec938: goto out;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[9];
        r[16].ud[0] = sx(r[5].uw[0] + 0x16);
        r[3].ud[0] = sx(r[6].uw[0] + 0x18);
        local(call, 0x54) = r[3].uw[0];
        r[3].ud[0] = 0xb0;
        local(call, 0x58) = r[3].uw[0];
        r[3].ud[0] = 0xc;
        local(call, 0x5c) = r[3].uw[0];
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = 0xbc;
            local(call, 0x58) = r[3].uw[0];
        }
        r[4].ud[0] = sx(local(call, 0x54));
        r[3].ud[0] = sx(r[4].uw[0] + 0xc);
        r[1].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(call.sp() + 0x54);
        r[5].ud[0] = sx(call.sp() + 0x58);
        r[6].ud[0] = sx(call.sp() + 0x5c);
        if (call.callGuest(8, 0x22de80, 0x1ec8ec)) // MenuTextureClip
            return;
    clipped:
        r[4].ud[0] = sx(local(call, 0x5c));
        r[3].ud[0] = sx(local(call, 0x58));
        r[2].ud[0] = 0x130;
        local(call, 0x40) = r[2].uw[0];
        local(call, 0x44) = r[3].uw[0];
        r[2].ud[0] = 0x10;
        local(call, 0x48) = r[2].uw[0];
        local(call, 0x4c) = r[4].uw[0];
        r[3].ud[0] = sx(local(call, 0x54));
        rect(call, 0x30, r[16].uw[0], r[3].uw[0], r[2].uw[0], r[4].uw[0]);
        r[7] = r[17];
        if (sprite(call, 0x30, 0x40, 0x1ec938))
            return;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1ec870, 0x1ec8ec, 0x1ec938);

    // void DrawBigSellTicket(int sold, int number, int x, int y, int alpha): the big ticket (u 416, 460 sold, with
    // 0x292830's digits lower) and its number.
    DC_ROUTINE(0x1ec950, "DrawBigSellTicket__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1ec9ec: goto ticket;
        case 0x1eca10: goto out;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[5];
        r[18] = r[8];
        r[16].ud[0] = sx(r[6].uw[0] + 0x12);
        r[17].ud[0] = sx(r[7].uw[0] + 0x14);
        r[5].ud[0] = 0x1a0;
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292830);
        r[3].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = 0x1cc;
            r[2].ud[0] = sx(local(call, 0x54));
            r[2].ud[0] = sx(r[2].uw[0] + 0xc);
            local(call, 0x54) = r[2].uw[0];
        }
        local(call, 0x70) = r[5].uw[0];
        r[2].ud[0] = 0xb0;
        local(call, 0x74) = r[2].uw[0];
        r[3].ud[0] = 0x2c;
        local(call, 0x78) = r[3].uw[0];
        r[2].ud[0] = 0x20;
        local(call, 0x7c) = r[2].uw[0];
        rect(call, 0x60, r[16].uw[0], r[17].uw[0], r[3].uw[0], r[2].uw[0]);
        r[7] = r[18];
        if (sprite(call, 0x60, 0x70, 0x1ec9ec))
            return;
    ticket:
        r[5].ud[0] = sx(r[16].uw[0] + 0x24);
        r[6].ud[0] = sx(r[17].uw[0] + 0xe);
        r[4] = r[19];
        r[7].ud[0] = sx(world().shopTexture);
        r[8].ud[0] = sx(call.sp() + 0x50);
        r[9] = {};
        r[10] = r[18];
        if (call.callGuest(8, kNumber, 0x1eca10))
            return;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1ec950, 0x1ec9ec, 0x1eca10);

    // void ChargeShopMaxDraw(int number, int x, int y, int alpha): the charge shop's count box: the number given and
    // the bag's goods of the tab's kind (0x1D900DC: 0 the 60 items from 132, 1 the 30 weapons from 257, 2 the 30
    // attachments from 81), 0x292790's digits.
    DC_ROUTINE(0x1ead50, "ChargeShopMaxDraw__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1eadc8: goto box;
        case 0x1eadfc: goto number;
        case 0x1eae44: goto item;
        case 0x1eae88: goto weapon;
        case 0x1eaed4: goto attach;
        case 0x1eaf1c: goto out;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[5].ud[0] = sx(r[18].uw[0] + 0xd2);
        r[6].ud[0] = sx(r[17].uw[0] - 0x28);
        r[2].ud[0] = 0x100;
        local(call, 0x70) = r[2].uw[0];
        r[2].ud[0] = 0x90;
        local(call, 0x74) = r[2].uw[0];
        r[3].ud[0] = 0x30;
        local(call, 0x78) = r[3].uw[0];
        local(call, 0x7c) = r[3].uw[0];
        local(call, 0x60) = r[5].uw[0];
        r[2].ud[0] = sx(r[6].uw[0] + 1);
        local(call, 0x64) = r[2].uw[0];
        local(call, 0x68) = r[3].uw[0];
        r[2].ud[0] = 0x2f;
        local(call, 0x6c) = r[2].uw[0];
        if (sprite(call, 0x60, 0x70, 0x1eadc8))
            return;
    box:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x292790);
        r[8].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[5].ud[0] = sx(r[18].uw[0] + 0xf7);
        r[6].ud[0] = sx(r[17].uw[0] - 0xe);
        r[4] = r[19];
        r[7].ud[0] = sx(world().shopTexture);
        r[9].ud[0] = 1;
        r[10] = r[16];
        if (call.callGuest(8, kNumber, 0x1eadfc)) // DrawMenuNumber
            return;
    number:
        r[5].ud[0] = sx(r[18].uw[0] + 0xf2);
        r[6].ud[0] = sx(r[17].uw[0] - 0x22);
        r[4] = {};
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = sx(shopMenu(call.ram).bagTab);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto attachments;
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
                goto count;
            r[2] = {};
            goto itemTest;
        item:
            r[7].ud[0] = sx(r[2].uw[0] << 1);
            r[3].ud[0] = sx(world().shopBag);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = shalf(call, r[3].uw[0]);
            r[3].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
            if (r[3].ud[0] == 0)
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
        itemTest:
            r[3].ud[0] = sd(r[2].ud[0]) < 60 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1eae44))
                    return;
                goto item;
            }
        }
        else
        {
            r[2] = {};
            goto weaponTest;
        weapon:
            r[7].ud[0] = sx(world().shopBag);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = shalf(call, r[3].uw[0] + 0xf0);
            r[3].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
            if (r[3].ud[0] == 0)
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
        weaponTest:
            r[3].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1eae88))
                    return;
                goto weapon;
            }
            goto count;
        attachments:
            r[2] = {};
            goto attachTest;
        attach:
            r[7].ud[0] = sx(world().shopBag);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = shalf(call, r[3].uw[0] + 0x1e00);
            r[3].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
            if (r[3].ud[0] == 0)
                r[4].ud[0] = sx(r[4].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
        attachTest:
            r[3].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1eaed4))
                    return;
                goto attach;
            }
        }
    count:
        r[7].ud[0] = sx(world().shopTexture);
        r[8].ud[0] = sx(call.sp() + 0x50);
        r[9].ud[0] = 1;
        r[10] = r[16];
        if (call.callGuest(8, kNumber, 0x1eaf1c))
            return;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1ead50, 0x1eadc8, 0x1eadfc, 0x1eae44, 0x1eae88, 0x1eaed4, 0x1eaf1c);

    // void ChargeShopBoardDraw(int x, int y, int alpha): the charge shop's board: the scroll eased, the board, the
    // tab's goods (sp + 0xA0: 60 numbers, -1 past them; sp + 0x190: their kinds' bytes: the attachments' 91..94 and
    // 90 their own) drawn by ShopIconDraw, the tabs (PersonalBoardTagDraw: kind 12, 10 or 1), the frame, the scroll
    // bar by the tab's count (gp - 0x7800's halves) and the count box. s5 x, s4 y, s3 alpha, s1 the tab, s2 the
    // slot, s0 the row's y (then the count's half).
    DC_ROUTINE(0x1eaf40, "ChargeShopBoardDraw__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
            {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        // A slot's number and kind byte.
        const auto slot = [&](uint32_t number, uint8_t kind) {
            r[2].ud[0] = sx(r[18].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            half(call, r[2].uw[0] + 0xa0) = static_cast<uint16_t>(number);
            r[2].ud[0] = sx(r[18].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0x190) = kind;
        };
        switch (call.from)
        {
        case 0x1eafdc: goto scrolled;
        case 0x1eb008: goto board;
        case 0x1eb044: goto weapon;
        case 0x1eb094: goto item;
        case 0x1eb0d8: goto attach;
        case 0x1eb174: goto empty;
        case 0x1eb1c4: goto icons;
        case 0x1eb228: goto tabs;
        case 0x1eb240: goto frame;
        case 0x1eb278: goto bar;
        case 0x1eb290: goto out;
        default: break;
        }
        call.open(0x210, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[30].ud[0] = sx(r[20].uw[0] + 9);
        r[23].ud[0] = sx(r[20].uw[0] + 0xa9);
        r[22].ud[0] = sx(r[21].uw[0] + 0x14);
        r[6].ud[0] = sx(r[20].uw[0] + 6);
        scroll(call);
        if (call.callGuest(8, kFptosi, 0x1eafdc))
            return;
    scrolled:
        r[16] = r[2];
        r[4] = {};
        r[5].ud[0] = 0x64;
        r[6] = r[22];
        r[7] = r[16];
        r[8] = r[30];
        r[9] = r[23];
        r[10].ud[0] = sx(world().shopTexture);
        r[11] = r[19];
        if (call.callGuest(8, kPerBoard, 0x1eb008)) // DrawPerBoardDraw
            return;
    board:
        r[1].ud[0] = 0x1d90000;
        r[17].ud[0] = sx(shopMenu(call.ram).bagTab);
        r[2].ud[0] = 2;
        if (r[17].ud[0] == r[2].ud[0])
            goto attachments;
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            if (r[17].ud[0] != r[2].ud[0])
                goto emptyTest;
            r[18] = {};
            goto weaponTest;
        weapon:
            r[3].ud[0] = sx(world().shopBag);
            r[2].ud[0] = sx(r[18].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = shalf(call, r[2].uw[0] + 0xf0);
            slot(r[3].uw[0], 0);
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        weaponTest:
            r[2].ud[0] = sd(r[18].ud[0]) < 30 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1eb044))
                    return;
                goto weapon;
            }
        }
        else
        {
            r[18] = {};
            goto itemTest;
        item:
            r[4].ud[0] = sx(r[18].uw[0] << 1);
            r[2].ud[0] = sx(world().shopBag);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[3].ud[0] = shalf(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] + call.sp());
            half(call, r[2].uw[0] + 0xa0) = static_cast<uint16_t>(r[3].uw[0]);
            r[2].ud[0] = sx(r[18].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0x190) = 0;
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        itemTest:
            r[2].ud[0] = sd(r[18].ud[0]) < 60 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1eb094))
                    return;
                goto item;
            }
            goto emptyTest;
        attachments:
            r[18] = {};
            goto attachTest;
        attach:
            r[6].ud[0] = sx(world().shopBag);
            r[5].ud[0] = sx(r[18].uw[0] << 5);
            r[4].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[3].ud[0] = shalf(call, r[4].uw[0] + 0x1e00);
            r[2].ud[0] = sx(r[18].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(r[2].uw[0] + 0xa0);
            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = shalf(call, r[2].uw[0]);
            r[2].ud[0] = sd(r[3].ud[0]) < 91 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 95 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = byte(call, r[2].uw[0] + 0x1d52);
                    r[2].ud[0] = sx(r[18].uw[0] + call.sp());
                    byte(call, r[2].uw[0] + 0x190) = static_cast<uint8_t>(r[3].uw[0]);
                    goto attachNext;
                }
            }
            r[2].ud[0] = 0x5a;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                r[3].ud[0] = byte(call, r[2].uw[0] + 0x1e02);
                r[2].ud[0] = sx(r[18].uw[0] + call.sp());
                byte(call, r[2].uw[0] + 0x190) = static_cast<uint8_t>(r[3].uw[0]);
            }
            else
            {
                r[2].ud[0] = sx(r[18].uw[0] + call.sp());
                byte(call, r[2].uw[0] + 0x190) = 0;
            }
        attachNext:
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        attachTest:
            r[2].ud[0] = sd(r[18].ud[0]) < 30 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1eb0d8))
                    return;
                goto attach;
            }
            goto emptyTest;
        empty:
            r[3].ud[0] = sx(0xffffffff);
            slot(r[3].uw[0], 0);
            r[18].ud[0] = sx(r[18].uw[0] + 1);
        }
    emptyTest:
        r[2].ud[0] = sd(r[18].ud[0]) < 60 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1eb174))
                return;
            goto empty;
        }
        r[7].ud[0] = sx(r[22].uw[0] + 4);
        r[8].ud[0] = sx(r[16].uw[0] + 6);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[6].ud[0] = 0x80;
        r[9] = r[30];
        r[10] = r[23];
        r[11] = r[6];
        if (call.callGuest(8, 0x1e7220, 0x1eb1c4)) // ShopIconDraw
            return;
    icons:
        r[8] = {};
        r[2].ud[0] = 2;
        if (r[17].ud[0] == r[2].ud[0])
            r[8].ud[0] = 1;
        else
        {
            r[2].ud[0] = 1;
            if (r[17].ud[0] == r[2].ud[0])
                r[8].ud[0] = sx(r[8].uw[0] + 0xa);
            else if (r[17].ud[0] == 0)
                r[8].ud[0] = sx(r[8].uw[0] + 0xc);
        }
        r[4] = r[17];
        r[5] = r[21];
        r[6] = r[20];
        r[7].ud[0] = sx(world().shopTexture);
        r[9] = r[19];
        if (call.callGuest(8, 0x230210, 0x1eb228)) // PersonalBoardTagDraw
            return;
    tabs:
        r[4] = r[21];
        r[5] = r[20];
        r[6].ud[0] = sx(world().shopTexture);
        r[7] = r[19];
        if (call.callGuest(8, kWaku, 0x1eb240)) // PersonalBoardDrawWaku
            return;
    frame:
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(call.gpRelative(-0x7800));
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = shalf(call, r[16].uw[0]);
        r[5] = r[21];
        r[6] = r[20];
        scrollBar(call);
        r[10] = r[19];
        if (call.callGuest(8, kScrollBar, 0x1eb278)) // PersonalBoardScrlBarDraw
            return;
    bar:
        r[4].ud[0] = shalf(call, r[16].uw[0]);
        r[5] = r[21];
        r[6] = r[20];
        r[7] = r[19];
        if (call.callGuest(8, 0x1ead50, 0x1eb290)) // ChargeShopMaxDraw
            return;
    out:
        call.close(0x210, saves);
    }
    DC_RESUMES(0x1eaf40, 0x1eafdc, 0x1eb008, 0x1eb044, 0x1eb094, 0x1eb0d8, 0x1eb174, 0x1eb1c4, 0x1eb228, 0x1eb240,
               0x1eb278, 0x1eb290);

    // void DrawItemShopBoard2(int x, int y, int alpha): the item shop's board: the scroll eased, the board, the
    // shop's 30 goods (shopList's list, 0xFC bytes each) as icons five to a row (an attachment 91..94 or 90 its
    // own), the sell ticket, the title (two halves), the frame, the scroll bar (30) and the check button. s5 x, s4 y,
    // s6 alpha, s1 the board's x, s0 the row's y, s2 / s7 an icon's x / y, s3 the good, sp + 0xA0 y + 9.
    DC_ROUTINE(0x1ec370, "DrawItemShopBoard2__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
            {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ec410: goto scrolled;
        case 0x1ec43c: goto board;
        case 0x1ec450: goto good;
        case 0x1ec4c8: goto drawn;
        case 0x1ec520: goto ticket;
        case 0x1ec570: goto title;
        case 0x1ec5a8: goto titled;
        case 0x1ec5c0: goto frame;
        case 0x1ec5ec: goto bar;
        case 0x1ec600: goto out;
        default: break;
        }
        call.open(0xd0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[22] = r[6];
        r[2].ud[0] = sx(r[20].uw[0] + 9);
        local(call, 0xa0) = r[2].uw[0];
        r[30].ud[0] = sx(r[20].uw[0] + 0xa9);
        r[17].ud[0] = sx(r[21].uw[0] + 0x14);
        r[6].ud[0] = sx(r[20].uw[0] + 6);
        scroll(call);
        if (call.callGuest(8, kFptosi, 0x1ec410))
            return;
    scrolled:
        r[16] = r[2];
        r[4] = {};
        r[5].ud[0] = 0x1e;
        r[6] = r[17];
        r[7] = r[16];
        r[8].ud[0] = sx(local(call, 0xa0));
        r[9] = r[30];
        r[10].ud[0] = sx(world().shopTexture);
        r[11].ud[0] = 0x80;
        if (call.callGuest(8, kPerBoard, 0x1ec43c)) // DrawPerBoardDraw
            return;
    board:
        r[18].ud[0] = sx(r[17].uw[0] + 2);
        r[23].ud[0] = sx(r[16].uw[0] + 6);
        r[19] = {};
        goto goodTest;
    good:
        r[6].ud[0] = sx(world().shopList);
        r[2].ud[0] = sx(r[19].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        r[4].ud[0] = shalf(call, r[3].uw[0]);
        r[10] = {};
        r[2].ud[0] = sd(r[4].ud[0]) < 91 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 95 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[10].ud[0] = shalf(call, r[2].uw[0] - 0xaa);
            }
        }
        r[2].ud[0] = 0x5a;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[10].ud[0] = shalf(call, r[2].uw[0] + 6);
        }
        r[5] = r[18];
        r[6] = r[23];
        r[7].ud[0] = sx(local(call, 0xa0));
        r[8] = r[30];
        r[9] = r[22];
        if (call.callGuest(8, 0x22d5a0, 0x1ec4c8)) // DrawIconParts
            return;
    drawn:
        r[18].ud[0] = sx(r[18].uw[0] + 0x28);
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], 5);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[18].ud[0] = sx(r[17].uw[0] + 2);
            r[23].ud[0] = sx(r[23].uw[0] + 0x28);
        }
        r[19].ud[0] = sx(r[19].uw[0] + 1);
    goodTest:
        r[2].ud[0] = sd(r[19].ud[0]) < 30 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ec450))
                return;
            goto good;
        }
        r[4].ud[0] = sx(r[17].uw[0] + 2);
        r[5].ud[0] = sx(r[16].uw[0] + 6);
        r[6].ud[0] = sx(local(call, 0xa0));
        r[7] = r[30];
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x1eca30, 0x1ec520)) // DrawSellTicket_2
            return;
    ticket:
        // The title in two halves of 128: v 124 then 28.
        local(call, 0xb0) = r[21].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] - 0x13);
        local(call, 0xb4) = r[2].uw[0];
        r[4].ud[0] = 0x80;
        local(call, 0xb8) = r[4].uw[0];
        r[3].ud[0] = 0x14;
        local(call, 0xbc) = r[3].uw[0];
        r[2].ud[0] = 0x100;
        local(call, 0xc0) = r[2].uw[0];
        r[2].ud[0] = 0x7c;
        r[16].ud[0] = sx(call.sp() + 0xc4);
        word(call, r[16].uw[0]) = r[2].uw[0];
        local(call, 0xc8) = r[4].uw[0];
        local(call, 0xcc) = r[3].uw[0];
        r[7] = r[22];
        if (sprite(call, 0xb0, 0xc0, 0x1ec570))
            return;
    title:
        r[2].ud[0] = sx(local(call, 0xb0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x80);
        local(call, 0xb0) = r[2].uw[0];
        r[2].ud[0] = sx(local(call, 0xc0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x80);
        local(call, 0xc0) = r[2].uw[0];
        r[2].ud[0] = 0x1c;
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[7] = r[22];
        if (sprite(call, 0xb0, 0xc0, 0x1ec5a8))
            return;
    titled:
        r[4] = r[21];
        r[5] = r[20];
        r[6].ud[0] = sx(world().shopTexture);
        r[7].ud[0] = 0x80;
        if (call.callGuest(8, kWaku, 0x1ec5c0)) // PersonalBoardDrawWaku
            return;
    frame:
        r[4].ud[0] = 0x1e;
        r[5] = r[21];
        r[6] = r[20];
        scrollBar(call);
        r[10].ud[0] = 0x80;
        if (call.callGuest(8, kScrollBar, 0x1ec5ec)) // PersonalBoardScrlBarDraw
            return;
    bar:
        r[4].ud[0] = sx(r[21].uw[0] + 0xa8);
        r[5].ud[0] = sx(r[20].uw[0] + 0xaa);
        r[6].ud[0] = 0x80;
        if (call.callGuest(8, 0x1ec7d0, 0x1ec600)) // DrawCheckButton
            return;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1ec370, 0x1ec410, 0x1ec43c, 0x1ec450, 0x1ec4c8, 0x1ec520, 0x1ec570, 0x1ec5a8, 0x1ec5c0, 0x1ec5ec,
               0x1ec600);

    // void DrawChargeShop(): the charge shop drawn.
    DC_ROUTINE(0x1ea7a0, "DrawChargeShop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ea7c0: goto L1ea7c0;
        case 0x1ea7d0: goto L1ea7d0;
        case 0x1ea85c: goto L1ea85c;
        case 0x1ea87c: goto L1ea87c;
        case 0x1ea89c: goto L1ea89c;
        case 0x1ea8b0: goto L1ea8b0;
        case 0x1ea8cc: goto L1ea8cc;
        case 0x1ea8e0: goto L1ea8e0;
        case 0x1ea900: goto L1ea900;
        case 0x1ea9c4: goto L1ea9c4;
        case 0x1eaa04: goto L1eaa04;
        case 0x1eaa3c: goto L1eaa3c;
        case 0x1eaa54: goto L1eaa54;
        case 0x1eaa64: goto L1eaa64;
        case 0x1eaa7c: goto L1eaa7c;
        case 0x1eaad4: goto L1eaad4;
        case 0x1eab28: goto L1eab28;
        case 0x1eab38: goto L1eab38;
        case 0x1eab54: goto L1eab54;
        case 0x1eab64: goto L1eab64;
        case 0x1eab80: goto L1eab80;
        case 0x1eab90: goto L1eab90;
        case 0x1eaba8: goto L1eaba8;
        case 0x1eabc8: goto L1eabc8;
        case 0x1eabf4: goto L1eabf4;
        case 0x1eac14: goto L1eac14;
        case 0x1eac24: goto L1eac24;
        case 0x1eac34: goto L1eac34;
        case 0x1eacd0: goto L1eacd0;
        case 0x1eacf8: goto L1eacf8;
        case 0x1ead08: goto L1ead08;
        case 0x1ead14: goto L1ead14;
        case 0x1ead1c: goto L1ead1c;
        case 0x1ead28: goto L1ead28;
        default: break;
        }
        call.open(0x70, saves);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1ea7c0)) // setbilinear
            return;
    L1ea7c0:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x22bdf0, 0x1ea7d0)) // MenuWorldTrans
            return;
    L1ea7d0:
        r[4].ud[0] = 0x40;
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L1ea830;
            }
            r[4].ud[0] = 0x80;
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).phaseFrames);
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(shopMenu(call.ram).phaseFrames);
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x40);
        }
    L1ea830:
        r[1].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 0x40;
        }
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0x80;
        }
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x1ea85c)) // FrameImageDraw
            return;
    L1ea85c:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).townBlock));
            if (call.callGuest(8, 0x22d0e0, 0x1ea87c)) // MenuTextureReload
                return;
        L1ea87c:
            r[4].ud[0] = 0x154;
            r[5].ud[0] = 0x84;
            r[1].ud[0] = 0x1d90000;
            r[6].ud[0] = sx(shopMenu(call.ram).bagTab);
            r[7].ud[0] = 0x80;
            r[8] = {};
            if (call.callGuest(8, 0x22f7d0, 0x1ea89c)) // DrawPersonalBoard
                return;
        L1ea89c:
            r[4].ud[0] = 0x232;
            r[5].ud[0] = 0x118;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x231060, 0x1ea8b0)) // CommonTrushDraw
                return;
        L1ea8b0:
            r[2].ud[0] = sx(w.shopParty);
            r[6].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[2].uw[0]);
            r[4].ud[0] = 0x163;
            r[5].ud[0] = 0x12c;
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x231360, 0x1ea8cc)) // CommonMoneyBoardDraw
                return;
        L1ea8cc:
            r[4].ud[0] = 0x32;
            r[5].ud[0] = 0x84;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x1eaf40, 0x1ea8e0)) // ChargeShopBoardDraw
                return;
        L1ea8e0:
            r[2].ud[0] = sx(w.shopHaveItems);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = 0x80;
                if (call.callGuest(8, 0x1e7320, 0x1ea900)) // ChargeShopLRDraw
                    return;
            }
        L1ea900:
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
            r[2].ud[0] = 0x18;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x19;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L1ea928;
                L1ea928:
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L1ea970;
                        }
                        r[16].ud[0] = 0x22;
                        r[1].ud[0] = 0x1d90000;
                        r[17].ud[0] = shopMenu(call.ram).goodsFirstRow;
                    }
                    else
                    {
                        r[16].ud[0] = 0x144;
                        r[1].ud[0] = 0x1d90000;
                        r[17].ud[0] = sx(shopMenu(call.ram).bagFirstRow);
                    }
                L1ea970:
                    r[2].ud[0] = sx(w.shopHaveItems);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                    r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[18].ud[0] = 2;
                    }
                    else
                    {
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1eaa14;
                            }
                            r[1].ud[0] = 0x1d90000;
                            r[4].ud[0] = sx(shopMenu(call.ram).bagTab);
                            r[1].ud[0] = 0x1d90000;
                            r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                            if (call.callGuest(8, 0x2314e0, 0x1ea9c4)) // SearchBoardNowPosItemExist
                                return;
                        L1ea9c4:
                            r[18] = r[2];
                            if (sd(r[18].ud[0]) <= 0)
                            {
                                r[18] = {};
                                goto L1eaa14;
                            }
                            r[18].ud[0] = 1;
                            goto L1eaa14;
                        }
                        r[4].ud[0] = sx(w.shopBag);
                        r[1].ud[0] = 0x1d90000;
                        r[5].ud[0] = sx(shopMenu(call.ram).cursor);
                        r[1].ud[0] = 0x1d90000;
                        r[6].ud[0] = sx(shopMenu(call.ram).bagTab);
                        if (call.callGuest(8, 0x23f600, 0x1eaa04)) // CStockItem::SearchSpace
                            return;
                    L1eaa04:
                        r[18] = r[2];
                        if (sd(r[18].ud[0]) > 0)
                        {
                            r[18].ud[0] = 1;
                        }
                    }
                L1eaa14:
                    r[4] = r[16];
                    r[5].ud[0] = 0x90;
                    r[1].ud[0] = 0x1d90000;
                    r[6].ud[0] = sx(shopMenu(call.ram).cursor);
                    r[7] = r[17];
                    r[8] = {};
                    r[9] = r[18];
                    r[10].ud[0] = 0x80;
                    if (call.callGuest(8, 0x1e74d0, 0x1eaa3c)) // ShopCurDraw
                        return;
                }
            }
        L1eaa3c:
            r[4].ud[0] = 0x4c;
            r[5].ud[0] = 0x2a;
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x1e77d0, 0x1eaa54)) // DrawShopIcon
                return;
        L1eaa54:
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90280;
            if (call.callGuest(8, 0x1e6e00, 0x1eaa64)) // ShopIconMove::IconAutoMoveDraw
                return;
        L1eaa64:
            r[5].ud[0] = static_cast<uint64_t>(w.shopNoInput);
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90280;
            r[6] = {};
            if (call.callGuest(8, 0x1e69a0, 0x1eaa7c)) // ShopIconMove::IconAutoMove
                return;
        L1eaa7c:
            r[1].ud[0] = 0x1d90000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
            r[2].ud[0] = 0x11;
            if (r[6].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x12;
                if (r[6].ud[0] != r[2].ud[0])
                    goto L1eab40;
            }
            r[3].ud[0] = sx(call.sp() + 0x60);
            r[2].ud[0] = dword(call, call.gpRelative(-0x77f8));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(commonMenuMes1(call.ram).mesId);
            r[2].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x1c));
            if (r[3].ud[0] != r[5].ud[0])
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                if (call.callGuest(8, 0x150550, 0x1eaad4)) // ClsMes::MakeMesWin
                    return;
            }
        L1eaad4:
            r[2].ud[0] = 0x14a;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).x = r[2].uw[0];
            r[2].ud[0] = 0xbe;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).y = r[2].uw[0];
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).phase));
            r[2].ud[0] = 0x11;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x96;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).x = r[2].uw[0];
            }
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = r[2].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x14dd90, 0x1eab28)) // ClsMes::Step
                return;
        L1eab28:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x153310, 0x1eab38)) // ClsMes::DrawMesWin
                return;
        L1eab38:
            goto L1eab48;
        L1eab40:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 0;
        L1eab48:
            f[12] = gpWord(call, -0x6b58);
            if (call.callGuest(8, 0x1110b0, 0x1eab54)) // fptosi
                return;
        L1eab54:
            r[16] = r[2];
            f[12] = gpWord(call, -0x6b54);
            if (call.callGuest(8, 0x1110b0, 0x1eab64)) // fptosi
                return;
        L1eab64:
            r[4] = r[16];
            r[5] = r[2];
            f[12] = gpWord(call, -0x6b4c);
            f[13] = gpWord(call, -0x6b50);
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x217a60, 0x1eab80)) // MenuHelpWinDraw
                return;
        L1eab80:
            r[4].ud[0] = sx(call.sp() + 0x68);
            r[5].ud[0] = sx(call.sp() + 0x6c);
            if (call.callGuest(8, 0x22e3c0, 0x1eab90)) // GetMainMenuRightHelpMsgLangOffset
                return;
        L1eab90:
            f[1] = gpWord(call, -0x6b58);
            f[0] = word(call, call.sp() + 0x68);
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1eaba8)) // fptosi
                return;
        L1eaba8:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).x = r[2].uw[0];
            f[1] = gpWord(call, -0x6b54);
            f[0] = word(call, call.sp() + 0x6c);
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1eabc8)) // fptosi
                return;
        L1eabc8:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).y = r[2].uw[0];
        }
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).keeperState));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).shopId));
            if (call.callGuest(8, 0x1e8370, 0x1eabf4)) // ShopPersonDraw
                return;
        }
    L1eabf4:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).texturesLoaded));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x1eac14)) // MenuTextureReload
                return;
        L1eac14:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x14dd90, 0x1eac24)) // ClsMes::Step
                return;
        L1eac24:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x153310, 0x1eac34)) // ClsMes::DrawMesWin
                return;
        L1eac34:
            r[2].ud[0] = sx(w.shopHaveItems);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5].ud[0] = 0x519;
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x292770;
                r[6].ud[0] = sx(call.sp() + 0x40);
                lq(call.ram, r[2].uw[0], &r[4]);
                r[3].ud[0] = chargeShopMesX(call.ram).lang4And5X;
                f[2] = chargeShopMesX(call.ram).lang6X;
                sq(call.ram, r[6].uw[0], &r[4]);
                dword(call, r[6].uw[0] + 0x10) = r[3].ud[0];
                word(call, r[6].uw[0] + 0x18) = f[2];
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).language));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x40)));
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).x = r[2].uw[0];
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = 0x518;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x42)));
                    r[1].ud[0] = 0x1da0000;
                    atoraNameMes(call.ram).x = r[2].uw[0];
                }
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(atoraNameMes(call.ram).mesId);
                if (r[2].ud[0] != r[5].ud[0])
                {
                    r[2].ud[0] = 0x1da0000;
                    r[4].ud[0] = 0x1da52d0;
                    if (call.callGuest(8, 0x150550, 0x1eacd0)) // ClsMes::MakeMesWin
                        return;
                }
            L1eacd0:
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).fitToText = r[2].uw[0];
                r[2].ud[0] = 0x162;
                r[1].ud[0] = 0x1da0000;
                atoraNameMes(call.ram).y = r[2].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da52d0;
                if (call.callGuest(8, 0x14dd90, 0x1eacf8)) // ClsMes::Step
                    return;
            L1eacf8:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da52d0;
                if (call.callGuest(8, 0x153310, 0x1ead08)) // ClsMes::DrawMesWin
                    return;
            }
        }
    L1ead08:
        r[4] = {};
        if (call.callGuest(8, 0x1ed6e0, 0x1ead14)) // ShopModelMsgFunc
            return;
    L1ead14:
        if (call.callGuest(8, 0x1e7ea0, 0x1ead1c)) // ShopFadeoutDraw
            return;
    L1ead1c:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x1ead28)) // setbilinear
            return;
    L1ead28:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1ea7a0, 0x1ea7c0, 0x1ea7d0, 0x1ea85c, 0x1ea87c, 0x1ea89c, 0x1ea8b0, 0x1ea8cc, 0x1ea8e0, 0x1ea900,
               0x1ea9c4, 0x1eaa04, 0x1eaa3c, 0x1eaa54, 0x1eaa64, 0x1eaa7c, 0x1eaad4, 0x1eab28, 0x1eab38, 0x1eab54,
               0x1eab64, 0x1eab80, 0x1eab90, 0x1eaba8, 0x1eabc8, 0x1eabf4, 0x1eac14, 0x1eac24, 0x1eac34, 0x1eacd0,
               0x1eacf8, 0x1ead08, 0x1ead14, 0x1ead1c, 0x1ead28);

    // void DrawSellTicket_2(int, int, int, int, int): the sell ticket drawn.
    DC_ROUTINE(0x1eca30, "DrawSellTicket_2__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ecb4c: goto L1ecb4c;
        case 0x1eca78: goto L1eca78;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[16] = r[22];
        r[17] = r[5];
        r[18] = {};
        goto L1ecb7c;
    L1eca78:
        r[4].ud[0] = sx(r[18].uw[0] << 2);
        r[3].ud[0] = sx(w.shopFlags);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[6].ud[0] == 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x28);
            r[3].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[3].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = 4;
            if (r[4].ud[0] != r[3].ud[0])
                goto L1ecb78;
            r[16] = r[22];
            r[17].ud[0] = sx(r[17].uw[0] + 0x28);
        }
        else
        {
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(r[18].uw[0] << 6);
            r[3].ud[0] = sx(r[3].uw[0] - r[18].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(w.shopList);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5] = {};
            }
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).focus));
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(shopMenu(call.ram).cursor);
                if (r[18].ud[0] == r[3].ud[0])
                {
                    r[5] = {};
                }
            }
            r[4] = {};
            r[3].ud[0] = 2;
            if (r[6].ud[0] == r[3].ud[0])
            {
                r[4].ud[0] = 1;
            }
            if (r[5].ud[0] != 0)
            {
                r[5] = r[16];
                r[6] = r[17];
                r[7] = r[21];
                r[8] = r[20];
                r[9] = r[19];
                if (call.callGuest(8, 0x1ec870, 0x1ecb4c)) // DrawSmallSellTicket
                    return;
            }
        L1ecb4c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x28);
            r[3].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[3].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = 4;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[16] = r[22];
                r[17].ud[0] = sx(r[17].uw[0] + 0x28);
            }
        }
    L1ecb78:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1ecb7c:
        r[3].ud[0] = sd(r[18].ud[0]) < 30 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1eca78))
                return;
            goto L1eca78;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1eca30, 0x1ecb4c, 0x1eca78);

    // void DrawSellTicket22(int, int, int, int, int): the buy ticket drawn.
    DC_ROUTINE(0x1ecd10, "DrawSellTicket22__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1ece08: goto L1ece08;
        case 0x1ecdb4: goto L1ecdb4;
        case 0x1ecebc: goto L1ecebc;
        case 0x1ece4c: goto L1ece4c;
        case 0x1ece2c: goto L1ece2c;
        case 0x1ecf44: goto L1ecf44;
        case 0x1ecef0: goto L1ecef0;
        default: break;
        }
        call.open(0xa0, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[23] = r[8];
        r[1].ud[0] = 0x1d90000;
        r[6].ud[0] = sx(shopMenu(call.ram).bagTab);
        r[3].ud[0] = 0x290000;
        r[5].ud[0] = 0x292840;
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[0] = sellTicketTable(call.ram).word08;
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        r[3].ud[0] = sx(w.shopParty);
        r[21].ud[0] = sx(r[3].uw[0] + 0x4360);
        r[22].ud[0] = sx(r[3].uw[0] + 0x504);
        r[22].ud[0] = sx(r[22].uw[0] + 0x7ff8);
        r[3].ud[0] = 2;
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
            {
                if (r[6].ud[0] != 0)
                {
                    goto L1ecf54;
                }
                r[20] = {};
                goto L1ece0c;
            L1ecdb4:
                r[4].ud[0] = sx(r[20].uw[0] << 2);
                r[3].ud[0] = sx(w.shopItemFlags);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(word(call, r[3].uw[0]));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(r[20].uw[0] << 1);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xe)));
                    r[3].ud[0] = sd(r[9].ud[0]) < 132 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[4] = r[19];
                        r[5] = r[18];
                        r[6] = r[17];
                        r[7] = r[16];
                        r[8] = r[20];
                        r[10] = r[23];
                        if (call.callGuest(8, 0x1ecbc0, 0x1ece08)) // DrawLocalTicket
                            return;
                    }
                }
            L1ece08:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1ece0c:
                r[3].ud[0] = sd(r[20].ud[0]) < 100 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1ecdb4))
                        return;
                    goto L1ecdb4;
                }
                goto L1ecf54;
            }
            r[20] = {};
            goto L1eced0;
        L1ece2c:
            r[4].ud[0] = sx(w.shopParty);
            r[3].ud[0] = 0xaa8;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[3].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[22].ud[0] = sx(r[3].uw[0] + 0x450c);
            r[21] = {};
            goto L1ecec0;
        L1ece4c:
            r[3].ud[0] = sx(r[20].uw[0] << 2);
            r[5].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
            r[4].ud[0] = sx(r[5].uw[0] << 3);
            r[3].ud[0] = sx(w.shopWeaponFlags);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[21].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(r[21].uw[0] << 5);
                r[3].ud[0] = sx(r[3].uw[0] - r[21].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                r[3].ud[0] = sd(r[9].ud[0]) < 257 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[5].uw[0] << 1);
                    r[8].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[4] = r[19];
                    r[5] = r[18];
                    r[6] = r[17];
                    r[7] = r[16];
                    r[10].ud[0] = 0x80;
                    if (call.callGuest(8, 0x1ecbc0, 0x1ecebc)) // DrawLocalTicket
                        return;
                }
            }
        L1ecebc:
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L1ecec0:
            r[3].ud[0] = sd(r[21].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ece4c))
                    return;
                goto L1ece4c;
            }
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L1eced0:
            r[3].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ece2c))
                    return;
                goto L1ece2c;
            }
        }
        else
        {
            r[20] = {};
            goto L1ecf48;
        L1ecef0:
            r[4].ud[0] = sx(r[20].uw[0] << 2);
            r[3].ud[0] = sx(w.shopAttachFlags);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(r[20].uw[0] << 5);
                r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                r[3].ud[0] = sd(r[9].ud[0]) < 81 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[4] = r[19];
                    r[5] = r[18];
                    r[6] = r[17];
                    r[7] = r[16];
                    r[8] = r[20];
                    r[10].ud[0] = 0x80;
                    if (call.callGuest(8, 0x1ecbc0, 0x1ecf44)) // DrawLocalTicket
                        return;
                }
            }
        L1ecf44:
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L1ecf48:
            r[3].ud[0] = sd(r[20].ud[0]) < 40 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ecef0))
                    return;
                goto L1ecef0;
            }
        }
    L1ecf54:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1ecd10, 0x1ece08, 0x1ecdb4, 0x1ecebc, 0x1ece4c, 0x1ece2c, 0x1ecf44, 0x1ecef0);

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
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[6].ud[0] = sx(r[14].uw[0] + r[3].uw[0]);
                bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[7].uw[0]);
                if (r[7].ud[0] == 0)
                {
                    call.ctx->pc = 0x1ecc4c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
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
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[6].ud[0] = sx(r[14].uw[0] + r[2].uw[0]);
        bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[4].uw[0]);
        if (r[4].ud[0] == 0)
        {
            call.ctx->pc = 0x1eccc4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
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
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1ecbc0, 0x1ecc0c, 0x1ecc8c, 0x1eccfc);
}
