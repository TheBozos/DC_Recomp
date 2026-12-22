// Two of the menus' small animations: a character's status icon (CharaStatusMsgDraw: the worst of its status flags
// picks one of six icons from a 3 x 2 sheet, bobbing four pixels on a sine whose phase runs from -pi to pi, a step
// of pi / 50, or pi / (50 x the menu's speed) when asked) and an item's navigation arrows (ItemNaviCursor: up to
// three pairs of arrows blinking on a 60-frame cycle, by the item's kind). Their phase, cycle and first-call bytes
// left guest RAM for the native world (world.h: charaStatus..., itemNavi...).
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void ItemNaviCursor(int item): which of three arrow pairs to show (the flags from gp - 0x7740, 3 bytes, at sp
    // + 0x9C), by GetItemData's kind: 1 (a weapon) the first, the second for 145 to 155 and 170; 3 the third for 177
    // and 178, the second for 176, and the first too when the character (0x1D9EBF2, a half) has no HP left; 2 the
    // second, and the first for 166 to 170 but 168 unless menuMode is set; else the second for 235. Each shown pair
    // (its place from 0x293590's three, at sp + 0x90) drawn for the first 30 frames of every 60: two 40 x 20 arrows
    // from (216, 0), the second 20 higher and 40 left in the sheet, from btStatus2Texture, alpha 128.
    DC_ROUTINE(0x2078e0, "ItemNaviCursor__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto flag = [&](uint32_t off, uint32_t v) {
            *Ptr<uint8_t>{call.ram, call.sp() + off} = static_cast<uint8_t>(v);
        };
        switch (call.from)
        {
        case 0x207920: goto item;
        case 0x207aa8: goto pair;
        case 0x207b1c: goto arrow;
        case 0x207b4c: goto drawn;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x9c);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, call.gpRelative(-0x7740)}));
        r[2].ud[0] = *Ptr<uint8_t>{call.ram, call.gpRelative(-0x773e)};
        *Ptr<uint16_t>{call.ram, r[5].uw[0]} = static_cast<uint16_t>(r[3].uw[0]);
        flag(0x9e, r[2].uw[0]);
        if (call.callGuest(8, 0x1d0e80, 0x207920)) // GetItemData
            return;
    item:
        if (r[2].ud[0] != 0)
        {
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(UseItemData, type, call.ram, r[2].uw[0]))));
            r[3].ud[0] = 2;
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[4].ud[0] = 1;
                flag(0x9d, 1);
                r[3].ud[0] = sx(world().menuMode);
                if (r[3].ud[0] != 0 || sd(r[16].ud[0]) < 166 || !(sd(r[16].ud[0]) < 171) || r[16].ud[0] == 0xa8)
                    goto shown;
                flag(0x9c, 1);
            }
            else
            {
                r[3].ud[0] = 3;
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(r[16].uw[0] - 177);
                    r[1].ud[0] = r[3].ud[0] < 2 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = 1;
                        flag(0x9e, 1);
                    }
                    r[3].ud[0] = 0xb0;
                    if (r[16].ud[0] != r[3].ud[0])
                        goto shown;
                    r[4].ud[0] = 1;
                    flag(0x9d, 1);
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara)));
                    r[5].ud[0] = sx(world().menuUserStatus);
                    r[3].ud[0] = sx((r[3].uw[0] << 1) + r[5].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12))));
                    f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                    f[0] = 0;
                    call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
                    if (bozo::ps2f::le(f[1], f[0]))
                        flag(0x9c, 1);
                    goto shown;
                }
                r[4].ud[0] = 1;
                if (r[5].ud[0] == r[4].ud[0])
                {
                    flag(0x9c, 1);
                    r[3].ud[0] = sd(r[16].ud[0]) < 145 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[16].ud[0]) < 156 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                            flag(0x9d, 1);
                    }
                    r[3].ud[0] = 0xaa;
                    if (r[16].ud[0] != r[3].ud[0])
                        goto shown;
                    r[3].ud[0] = 1;
                    flag(0x9d, 1);
                    goto shown;
                }
                r[3].ud[0] = 0xeb;
                if (r[16].ud[0] == r[3].ud[0])
                    flag(0x9d, 1);
            }
        shown:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.itemNaviStarted)));
            if (r[3].ud[0] == 0)
            {
                w.itemNaviFrame = 0;
                r[3].ud[0] = 1;
                w.itemNaviStarted = 1;
            }
            r[3].ud[0] = 0x290000;
            r[5].ud[0] = sx(0x293590);
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[5].uw[0]};
            f[0] = word(call, r[5].uw[0] + 8);
            *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[3].ud[0];
            word(call, r[4].uw[0] + 8) = f[0];
            r[3].ud[0] = sx(w.itemNaviFrame + 1);
            w.itemNaviFrame = r[3].uw[0];
            r[16] = {};
            goto pairTest;
            for (;;)
            {
            pair:
                r[3].ud[0] = sx(r[16].uw[0] + call.sp());
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[3].uw[0] + 0x9c}));
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(w.itemNaviFrame);
                    r[3].ud[0] = 0x3c;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[1].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
                        r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0] + 0x90}));
                        r[18].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0] + 0x92}));
                        r[3].ud[0] = 0xd8;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = 0xd8;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = 0;
                        r[3].ud[0] = 0x28;
                        r[21].ud[0] = sx(call.sp() + 0x78);
                        DC_MEMBER(IntRect, w, call.ram, r[21].uw[0]) = 0x28;
                        r[3].ud[0] = 0x14;
                        r[20].ud[0] = sx(call.sp() + 0x7c);
                        DC_MEMBER(IntRect, h, call.ram, r[20].uw[0]) = 0x14;
                        r[19] = {};
                        goto arrowTest;
                        for (;;)
                        {
                        arrow:
                            r[3].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[20].uw[0]));
                            r[2].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, r[21].uw[0]));
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[17].uw[0];
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[18].uw[0];
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[2].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[3].uw[0];
                            r[4].ud[0] = sx(world().btStatus2Texture);
                            r[5].ud[0] = sx(call.sp() + 0x80);
                            r[6].ud[0] = sx(call.sp() + 0x70);
                            r[7].ud[0] = 0x80;
                            if (call.callGuest(8, 0x22cf20, 0x207b4c)) // DrawMenu2DSprite
                                return;
                        drawn:
                            r[19].ud[0] = sx(r[19].uw[0] + 1);
                            r[18].ud[0] = sx(r[18].uw[0] - 20);
                            r[3].ud[0] = sx(DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) - 40);
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[3].uw[0];
                        arrowTest:
                            r[3].ud[0] = sd(r[19].ud[0]) < 2 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x207b1c))
                                return;
                        }
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            pairTest:
                r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x207aa8))
                    return;
            }
            r[3].ud[0] = sd(sx(w.itemNaviFrame)) < 60 ? 1 : 0;
            if (r[3].ud[0] == 0)
                w.itemNaviFrame = 0;
        }
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x2078e0, 0x207920, 0x207aa8, 0x207b1c, 0x207b4c);

    // void CharaStatusMsgDraw(int x, int y, int chara, int scaled, int alpha): the character's status word (gp -
    // 0x6B2C's table + 0x42C8, by character) gives the icon: 0x40 5, 0x20 2, 0x10 4, 8 1, 4 3 (the last set wins),
    // none -1; 0 when its HP (+ 0x12, a half) is 0 or less, or its 2 flag is set. The icon (column icon / 3, row
    // icon % 3) drawn 68 x 36 at (x, y + 4 sin(phase)), 35 high, with the alpha, from btStatus2Texture.
    DC_ROUTINE(0x207bc0, "CharaStatusMsgDraw__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x207c18: goto sine;
        case 0x207c40: goto bob;
        case 0x207d60: goto drawn;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.charaStatusStarted)));
        if (r[2].ud[0] == 0)
        {
            f[0] = gpWord(call, -0x7d14); // -pi
            w.charaStatusPhase = f[0];
            r[2].ud[0] = 1;
            w.charaStatusStarted = 1;
        }
        f[12] = w.charaStatusPhase;
        if (call.callGuest(8, 0x11d8a0, 0x207c18)) // sinf
            return;
    sine:
        r[2].ud[0] = 0x40800000;
        f[1] = 0x40800000; // 4
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = bozo::ps2f::fromInt(r[19].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x207c40)) // fptosi
            return;
    bob:
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(world().menuUserStatus);
        r[3].ud[0] = sx((r[18].uw[0] << 2) + r[6].uw[0]);
        r[4].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, r[3].uw[0] + 0x42c8));
        for (const auto [bit, icon] : {std::pair{0x40u, 5u}, {0x20u, 2u}, {0x10u, 4u}, {0x8u, 1u}, {0x4u, 3u}})
        {
            r[3].ud[0] = r[4].ud[0] & bit;
            if (r[3].ud[0] != 0)
                r[5].ud[0] = icon;
        }
        r[3].ud[0] = sx((r[18].uw[0] << 1) + r[6].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12))));
        if (sd(r[3].ud[0]) <= 0)
            r[5] = {};
        else
        {
            r[3].ud[0] = r[4].ud[0] & 2;
            if (r[3].ud[0] != 0)
                r[5] = {};
        }
        if (sd(r[5].ud[0]) < 0)
            goto drawn;
        r[3].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[4].ud[0] = call.ctx->lo;
        r[6].ud[0] = sx((((r[4].uw[0] << 4) + r[4].uw[0]) << 2) + 0x78);
        r[3].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[4].ud[0] = call.ctx->hi;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[6].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = (((r[4].uw[0] << 3) + r[4].uw[0]) << 2) + 0x14;
        r[4].ud[0] = 0x44;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = 0x44;
        r[3].ud[0] = 0x24;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = 0x24;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[20].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = 0x44;
        r[2].ud[0] = 0x23;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = 0x23;
        r[4].ud[0] = sx(world().btStatus2Texture);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x207d60)) // DrawMenu2DSprite
            return;
    drawn:
        if (r[17].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().menuUserStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0]))));
            f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
            r[3].ud[0] = 0x42480000;
            f[0] = 0x42480000; // 50
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        }
        else
        {
            r[3].ud[0] = 0x42480000;
            f[0] = 0x42480000;
        }
        f[2] = gpWord(call, -0x7f50); // pi
        f[1] = bozo::fdiv(call.ctx, f[2], f[0]);
        f[0] = bozo::fadd(call.ctx, w.charaStatusPhase, f[1]);
        w.charaStatusPhase = f[0];
        call.leaveCondition(bozo::ps2f::lt(f[0], f[2]));
        if (!bozo::ps2f::lt(f[0], f[2]))
        {
            f[0] = gpWord(call, -0x7d14);
            w.charaStatusPhase = f[0];
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x207bc0, 0x207c18, 0x207c40, 0x207d60);
}
