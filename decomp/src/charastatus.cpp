// Two of the menus' small animations: a character's status icon (CharaStatusMsgDraw: the worst of its status flags
// picks one of six icons from a 3 x 2 sheet, bobbing four pixels on a sine whose phase runs from -pi to pi, a step
// of pi / 50, or pi / (50 x the menu's speed) when asked) and an item's navigation arrows (ItemNaviCursor: up to
// three pairs of arrows blinking on a 60-frame cycle, by the item's kind). Their phase, cycle and first-call bytes
// left guest RAM for the native world (world.h: charaStatus..., itemNavi...).
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x2078e0, "ItemNaviCursor__Fi", void, ItemNaviCursor, (int item))
    {
        Frame<0xa0> frame;
        World &w = world();
        int n = *Pointer<uint8_t>(0x2a20b2);
        *Pointer<uint16_t>(frame + 0x9c) = *Pointer<int16_t>(0x2a20b0);
        *Pointer<uint8_t>(frame + 0x9e) = n;
        Pointer<UseItemData> itemData(GetItemData(item));
        if (!itemData)
            return;
        int type = int16_t(itemData->type);
        if (type == 2)
        {
            *Pointer<uint8_t>(frame + 0x9d) = 1;
            if (!w.menuMode && item >= 166 && item < 171 && item != 168)
                *Pointer<uint8_t>(frame + 0x9c) = 1;
        }
        else if (type == 3)
        {
            if (uint32_t(item - 177) < 2)
                *Pointer<uint8_t>(frame + 0x9e) = 1;
            if (item == 176)
            {
                *Pointer<uint8_t>(frame + 0x9d) = 1;
                if (Float(int16_t(Pointer<CDngStatusData>(w.menuUserStatus)->hp[int16_t(itemMenuMode().chara)])) <= 0.0f)
                    *Pointer<uint8_t>(frame + 0x9c) = 1;
            }
        }
        else if (type == 1)
        {
            *Pointer<uint8_t>(frame + 0x9c) = 1;
            if (item >= 145 && item < 156)
                *Pointer<uint8_t>(frame + 0x9d) = 1;
            if (item == 170)
                *Pointer<uint8_t>(frame + 0x9d) = 1;
        }
        else if (item == 235)
            *Pointer<uint8_t>(frame + 0x9d) = 1;
        if (!w.itemNaviStarted)
        {
            w.itemNaviFrame = 0;
            w.itemNaviStarted = 1;
        }
        int n2 = frame + 0x90;
        Float f = asFloat(*Pointer<uint32_t>(0x293598));
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x293590);
        *Pointer<uint32_t>(n2 + 8) = f.bits;
        w.itemNaviFrame++;
        for (int i = 0; turn(i < 3); i++)
        {
            if (*Pointer<int8_t>(i + (frame + 0) + 156) && int(w.itemNaviFrame) % 60 < 30)
            {
                int n3 = (i << 2) + (frame + 0);
                int n4 = *Pointer<int16_t>(n3 + 144);
                int i2 = *Pointer<int16_t>(n3 + 146);
                Pointer<IntRect>(frame + 0x70)->x = 216;
                Member(IntRect, y, frame + 0x74) = 0;
                int n5 = frame + 0x78;
                Member(IntRect, w, uint32_t(n5)) = 40;
                int n6 = frame + 0x7c;
                Member(IntRect, h, uint32_t(n6)) = 20;
                int i3 = 0;
                while (turn(i3 < 2))
                {
                    Pointer<IntRect>(frame + 0x80)->x = n4;
                    Member(IntRect, y, frame + 0x84) = i2;
                    Member(IntRect, w, frame + 0x88) = Member(IntRect, w, uint32_t(n5));
                    Member(IntRect, h, frame + 0x8c) = Member(IntRect, h, uint32_t(n6));
                    DrawMenu2DSprite(w.btStatus2Texture, frame + 0x80, frame + 0x70, 128);
                    i3++;
                    i2 -= 20;
                    Pointer<IntRect>(frame + 0x70)->x -= 40;
                }
            }
        }
        if (int(w.itemNaviFrame) < 60)
            return;
        w.itemNaviFrame = 0;
    }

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
