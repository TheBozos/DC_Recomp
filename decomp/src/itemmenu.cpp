// The menus' item mode: its set-up (InitItemMode: the personal board, the cursor from the save data, the bag's
// throwable goods counted, the weapon's slot, the board's scroll, the weapon icons' read, the character's model, the
// messages, the equipped weapon's data for the messages) and the character change with L1 / R1 (ChangeMenuChara: the
// read broken, the next character's model read, the weapon's data). The menu's buffer (MenuCalcBufAlignment's, where
// the characters' models go) left guest RAM for the native world (world.h: itemMenuBuffer). An item used from the menu
// (ItemUseFunc: life, thirst, stock, caps, ailments, a weapon's whetstone and level); the amount it gave left guest RAM
// (world.h: menuItemUseVolume, GetMenuItemUseVolume).
#include "dc/decomp/routine.h"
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, a))));
        }
        uint64_t sbyte(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, a}));
        }

        // The item mode's work: + 0 its mode (a half), + 2 the character, + 0xA the slots' bits, + 0xC the weapon's
        // flag, + 0xE the goods, + 0x10 the attachments, + 0x12 the weapons (halves), + 0x18, + 0x1C, + 0x20 the
        // personal board, + 0x24 the slot, + 0x28, + 0x2C the cursor, + 0x30 / + 0x34 the board's (floats), + 0x38
        // the scroll, + 0x50 the model's read.
        constexpr uint32_t kItem = 0x1d9ebf0;
        constexpr int16_t kUserStatus = -0x6b2c, kModelRead = -0x6afc;
        constexpr uint32_t kStartLoadCharaMds = 0x20e1a0, kSetWeaponForMsg = 0x1f3e50;

        // The character's equipped weapon (its data at the status + 0x450C + the character x 0xAA8 + its slot (+
        // 0x4340) x 248): SetNowEquipWeaponDataForMsg(its kind, its number), or (0, 0) with none.
        bool equip(const Call &call, uint32_t ret, uint32_t retNone)
        {
            auto &r = call.ctx->r;
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = shalf(call, kItem + 2);
            r[5].ud[0] = sx(gpWord(call, kUserStatus));
            r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sbyte(call, r[2].uw[0] + 0x4340);
            r[2].ud[0] = 0xaa8;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
            r[2].ud[0] = sx(r[3].uw[0] * 31);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                r[4] = {};
                r[5] = {};
                return call.callGuest(8, kSetWeaponForMsg, retNone);
            }
            r[4].ud[0] = shalf(call, r[2].uw[0]);
            r[5].ud[0] = shalf(call, r[2].uw[0] + 2);
            return call.callGuest(8, kSetWeaponForMsg, ret);
        }
    }

    // void InitItemMode(int, int chara): sp + 0x40 CheckItemThrow's seven words, sp + 0x5C the icons' read size.
    DC_ROUTINE(0x2025e0, "InitItemMode__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto addHalf = [&](uint32_t at) {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = shalf(call, at);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            half(call, at) = static_cast<uint16_t>(r[2].uw[0]);
        };
        switch (call.from)
        {
        case 0x202614: goto board;
        case 0x202634: goto cursor;
        case 0x202684: goto max;
        case 0x202708: goto maxNone;
        case 0x202720: goto cleared;
        case 0x20272c: goto clearSlot;
        case 0x202770: goto thrown;
        case 0x202784: goto good;
        case 0x2027f0: goto weapon;
        case 0x202838: goto bit;
        case 0x202890: goto slot;
        case 0x2028e0: goto equipped;
        case 0x202a20: goto iconsRead;
        case 0x202a40: goto aligned;
        case 0x202a64: goto modelRead;
        case 0x202a80: goto filled;
        case 0x202a94: goto preset1;
        case 0x202ad8: goto preset2;
        case 0x202afc: goto line;
        case 0x202b7c: goto font;
        case 0x202bd0: case 0x202be8: goto out;
        default: break;
        }
        call.open(0x60, saves);
        r[18] = r[5];
        r[4].ud[0] = sx(gpWord(call, kUserStatus));
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = sx(kItem + 0x20);
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x22e740, 0x202614)) // InitPersonalBoardMode
            return;
    board:
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1da0000;
        half(call, kItem) = 4;
        half(call, kItem + 2) = static_cast<uint16_t>(r[18].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x72e4));
        if (call.callGuest(8, 0x157b40, 0x202634)) // CSaveData::GetMenuCursor
            return;
    cursor:
        r[16] = r[2];
        r[2].ud[0] = shalf(call, r[2].uw[0]);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 4;
            r[1].ud[0] = 0x1da0000;
            half(call, kItem) = 4;
            word(call, kItem + 0x2c) = 0;
            word(call, kItem + 0x38) = 0;
            r[4] = {};
            if (call.callGuest(8, 0x22f760, 0x202708)) // PersonalRetMax
                return;
            goto maxNone;
        }
        r[2].ud[0] = shalf(call, r[16].uw[0] + 0x16);
        r[1].ud[0] = 0x1da0000;
        half(call, kItem) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = shalf(call, kItem);
        if (sd(r[2].ud[0]) < 0 || (r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0) == 0)
        {
            r[2].ud[0] = 4;
            r[1].ud[0] = 0x1da0000;
            half(call, kItem) = 4;
        }
        r[4].ud[0] = shalf(call, r[16].uw[0] + 0x2a);
        if (call.callGuest(8, 0x22f760, 0x202684))
            return;
    max:
        r[17] = r[2];
        r[2].ud[0] = shalf(call, r[16].uw[0] + 2);
        r[1].ud[0] = 0x1da0000;
        word(call, kItem + 0x2c) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, kItem + 0x2c));
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(call.ctx->lo) - 3);
        word(call, kItem + 0x38) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, kItem + 0x38));
        if (sd(r[2].ud[0]) < 0)
            word(call, kItem + 0x38) = 0;
        goto clear;
    maxNone:
        r[17] = r[2];
    clear:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = {};
        r[6].ud[0] = 0x1c;
        if (call.callGuest(8, 0x103568, 0x202720)) // memset
            return;
    cleared:
        r[4] = {};
        goto clearTest;
    clearSlot:
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(kItem + 0xe + r[3].uw[0]);
        half(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    clearTest:
        r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20272c))
                return;
            goto clearSlot;
        }
        r[1].ud[0] = 0x1da0000;
        half(call, kItem + 0xa) = 0;
        half(call, kItem + 0xc) = 0;
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = {};
        if (call.callGuest(8, 0x20f4d0, 0x202770)) // CheckItemThrow
            return;
    thrown:
        if (r[2].ud[0] == 0)
            goto board2;
        r[3] = {};
        goto goodsTest;
    good:
        r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
        r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] == 0)
            addHalf(kItem + 0xe);
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    goodsTest:
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x202784))
                return;
            goto good;
        }
        r[4].ud[0] = sx(local(0x4c));
        r[2].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] == 0)
            addHalf(kItem + 0x10);
        r[3] = {};
        goto weaponsTest;
    weapon:
        r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto bits;
        addHalf(kItem + 0x12);
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    weaponsTest:
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2027f0))
                return;
            goto weapon;
        }
    bits:
        r[5] = {};
        goto bitsTest;
    bit:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(kItem + 0xe + r[3].uw[0]);
        r[2].ud[0] = shalf(call, r[2].uw[0]);
        if (sd(r[2].ud[0]) > 0)
        {
            r[3].ud[0] = sx(r[5].uw[0] + 1);
            r[2].ud[0] = 1;
            r[3].ud[0] = sx(1u << (r[3].uw[0] & 31));
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = shalf(call, kItem + 0xa) | r[3].ud[0];
            half(call, kItem + 0xa) = static_cast<uint16_t>(r[2].uw[0]);
        }
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    bitsTest:
        r[2].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x202838))
                return;
            goto bit;
        }
        r[5].ud[0] = 2;
        goto slotTest;
    slot:
        r[3].ud[0] = sx(r[5].uw[0] + 1);
        r[2].ud[0] = 1;
        r[3].ud[0] = sx(1u << (r[3].uw[0] & 31));
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = shalf(call, kItem + 0xa) & r[3].ud[0];
        if (r[2].ud[0] != 0)
            word(call, kItem + 0x24) = r[5].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] - 1);
    slotTest:
        if (sd(r[5].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x202890))
                return;
            goto slot;
        }
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, kItem + 0x24));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto weaponFlag;
        if (call.callGuest(8, 0x231e90, 0x2028e0)) // WhoIsWeaponEquip
            return;
    equipped:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[1].ud[0] = 0x1da0000;
        word(call, kItem + 0x2c) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, kItem + 0x2c));
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        word(call, kItem + 0x38) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, kItem + 0x38));
        if (sd(r[2].ud[0]) < 0)
            word(call, kItem + 0x38) = 0;
        r[2].ud[0] = sx(word(call, kItem + 0x38));
        r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 9;
            r[1].ud[0] = 0x1da0000;
            word(call, kItem + 0x38) = 9;
        }
    weaponFlag:
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        half(call, kItem + 0xc) = 1;
        r[2].ud[0] = sx(gpWord(call, kUserStatus));
        word(call, r[2].uw[0] + 0x431c) = 1;
    board2:
        r[4].ud[0] = 0x7f;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, kItem + 0x38));
        r[2].ud[0] = sx(r[3].uw[0] * 40);
        r[2].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        word(call, kItem + 0x30) = f[0];
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = 0x42e40000;
        f[1] = 0x42e40000; // 114.0f
        f[0] = bozo::ps2f::fromInt(word(call, kItem + 0x38));
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x430c0000;
        f[0] = 0x430c0000; // 140.0f
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, kItem + 0x34) = f[0];
        r[2].ud[0] = 1;
        word(call, kItem + 0x28) = 1;
        half(call, kItem + 0x18) = 1;
        word(call, kItem + 0x1c) = 0;
        r[4].ud[0] = sx(gpWord(call, -0x6b1c));
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x5c);
        if (call.callGuest(8, 0x2024b0, 0x202a20)) // StartBGReadItemMenuWepIcon
            return;
    iconsRead:
        r[2].ud[0] = sx(local(0x5c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx((r[2].uw[0] + 1) << 4);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4] = r[16];
        if (call.callGuest(8, 0x22bc00, 0x202a40)) // MenuCalcBufAlignment
            return;
    aligned:
        w.itemMenuBuffer = r[2].uw[0];
        r[2].ud[0] = sx(kItem + 0x50);
        gpWord(call, -0x6a8c) = r[2].uw[0];
        r[4].ud[0] = sx(w.itemMenuBuffer);
        r[5] = r[18];
        r[6].ud[0] = 1;
        if (call.callGuest(8, kStartLoadCharaMds, 0x202a64)) // StartLoadCharaMDS
            return;
    modelRead:
        gpWord(call, kModelRead) = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1d9ed80);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = 0x30;
        if (call.callGuest(8, 0x103568, 0x202a80)) // memset
            return;
    filled:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da3b10);
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x202a94)) // ClsMes::Preset
            return;
    preset1:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da51cc) = 0xffffffff;
        r[5].ud[0] = 1;
        word(call, 0x1da3b24) = 1;
        r[2].ud[0] = 0xc;
        word(call, 0x1da3b18) = 0xc;
        word(call, 0x1da224c) = 0xffffffff;
        word(call, 0x1da69fc) = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da52d0);
        if (call.callGuest(8, 0x14da60, 0x202ad8))
            return;
    preset2:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da698c) = 0xffffffff;
        r[2].ud[0] = 3;
        word(call, 0x1da52e4) = 3;
        r[4] = {};
        goto linesTest;
    line:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(0x1da69b0 + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(0x1da69d8 + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(0xffffffff);
                r[5].ud[0] = sx(r[4].uw[0] << 3);
                r[2].ud[0] = sx(0x1da6a20 + r[5].uw[0]);
                word(call, r[2].uw[0]) = 0xffffffff;
                r[2].ud[0] = sx(0x1da6a24 + r[5].uw[0]);
                word(call, r[2].uw[0]) = 0xffffffff;
            }
        }
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    linesTest:
        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x202afc))
                return;
            goto line;
        }
        r[4].ud[0] = sx(gpWord(call, -0x77e4));
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x22c090, 0x202b7c)) // GetMenuCommonFontW
            return;
    font:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da52d8) = r[2].uw[0];
        if (equip(call, 0x202bd0, 0x202be8))
            return;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x2025e0, 0x202614, 0x202634, 0x202684, 0x202708, 0x202720, 0x20272c, 0x202770, 0x202784, 0x2027f0,
               0x202838, 0x202890, 0x2028e0, 0x202a20, 0x202a40, 0x202a64, 0x202a80, 0x202a94, 0x202ad8, 0x202afc,
               0x202b7c, 0x202bd0, 0x202be8);

    // void ChangeMenuChara(): outside the menu's modes 4..13 (0x1DABBE2), L1 / R1 (CGamePad::Down 5 / 10) turn the
    // character back / on, wrapping by the party's size (the status + 5). A new one past the party marks the model
    // read (gp - 0x6AFC = 1); else the read in flight broken, the character's model read into the menu's buffer and
    // the weapon's data for the messages.
    DC_ROUTINE(0x202d50, "ChangeMenuChara__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto down = [&](uint32_t button, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = button;
            return call.callGuest(8, 0x12b870, ret); // CGamePad::Down
        };
        switch (call.from)
        {
        case 0x202da4: goto back;
        case 0x202df0: goto on;
        case 0x202e58: goto synced;
        case 0x202e68: goto broken;
        case 0x202e80: goto loading;
        case 0x202ed0: case 0x202ee8: goto out;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = shalf(call, 0x1dabbe2);
        r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 14 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto out;
        }
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = shalf(call, kItem + 2);
        r[2].ud[0] = sx(gpWord(call, kUserStatus));
        r[17].ud[0] = sbyte(call, r[2].uw[0] + 5);
        if (down(5, 0x202da4))
            return;
    back:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(static_cast<uint32_t>(shalf(call, kItem + 2)) - 1);
            half(call, kItem + 2) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = shalf(call, kItem + 2);
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] - 1);
                half(call, kItem + 2) = static_cast<uint16_t>(r[2].uw[0]);
            }
        }
        if (down(0xa, 0x202df0))
            return;
    on:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(static_cast<uint32_t>(shalf(call, kItem + 2)) + 1);
            half(call, kItem + 2) = static_cast<uint16_t>(r[3].uw[0]);
            r[4].ud[0] = sx(r[17].uw[0] - 1);
            r[3].ud[0] = shalf(call, kItem + 2);
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                half(call, kItem + 2) = 0;
            }
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = shalf(call, kItem + 2);
        if (r[16].ud[0] == r[4].ud[0])
            goto out;
        r[3].ud[0] = sx(gpWord(call, kUserStatus));
        r[3].ud[0] = sbyte(call, r[3].uw[0] + 5);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            gpWord(call, kModelRead) = 1;
            goto out;
        }
        if (call.callGuest(8, 0x13ee30, 0x202e58)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0 && call.callGuest(8, 0x13eec0, 0x202e68)) // BreakReadBG
            return;
    broken:
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = shalf(call, kItem + 2);
        r[4].ud[0] = sx(w.itemMenuBuffer);
        r[6] = {};
        if (call.callGuest(8, kStartLoadCharaMds, 0x202e80)) // StartLoadCharaMDS
            return;
    loading:
        gpWord(call, kModelRead) = r[2].uw[0];
        if (equip(call, 0x202ed0, 0x202ee8))
            return;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x202d50, 0x202da4, 0x202df0, 0x202e58, 0x202e68, 0x202e80, 0x202ed0, 0x202ee8);

    // int GetMenuItemUseVolume(): the amount the last item used gave (world.h: menuItemUseVolume).
    DC_ROUTINE(0x20c3d0, "GetMenuItemUseVolume__Fv", leaf, v0)
    {
        call.ctx->r[2].ud[0] = sx(world().menuItemUseVolume);
    }

    // int ItemUseFunc(CUserStatus *status, int item, int chara, int mode, WEAPON_HAVE *weapon): an item's effects
    // (GetItemData's flags + 4 / + 8, its values from + 0xA) used (mode 1) on a character, or on a weapon (modes 2,
    // 4): life (its next life, raised by the item's value, SetNextLife; the 0xAA item a full heal and a drink), its
    // thirst (the floats at + 0x4304 / + 0x42EC), a character's own item (136..141) adding a random amount to its
    // stock (+ 0x4348, up to 99), the 0xB3 item raising the fish count (+ 0x4360, up to 100) with its new slots
    // cleared, the 0xB4 item raising the life cap (to the table at 0x293978), the 0xB6 item the thirst cap (to 90);
    // the status ailments (the word + 0x42C8: 4 poison, 0x10, 0x20, 0x40, 8, their cures and the 0x9A item), the
    // 0xB0 item reviving at half life; on a weapon, the 0xB1 item its whetstone (+ 0x10 up to + 0xC, the next
    // weapon's copy when it is the default), the 0xB2 item its level (WeaponLevelUpValueCalc, except the default
    // weapon or the Hebikiri flagged); with no ailment flagged, the ailments the item gives (+ 4's 0x100..0x800) and
    // their sound. The amount given (the random stock, the fish count) left guest RAM (world.h: menuItemUseVolume).
    // 0: nothing; 1 used; 2 the whetstone on the default weapon. s0 the result, s1 the item's data, s2 the
    // ailments' word, s3 the weapon, s4 the item, s5 the status, s6 the value's index, s7 the ailments, fp the life.
    DC_ROUTINE(0x20c3e0, "ItemUseFunc__FP11CUserStatusiiiP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
            {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kPrintf = 0x104698, kNextLife = 0x1be900, kSe = 0x22cef0;
        constexpr int16_t kMenuMode = -0x6b28;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto flags = [&] { return sx(word(call, r[17].uw[0] + 4)); };
        const auto kind = [&] { return shalf(call, r[17].uw[0] + 8); };
        const auto ailments = [&]() -> uint32_t & { return word(call, r[18].uw[0]); };
        const auto sext16 = [](uint64_t v) { return static_cast<uint64_t>(static_cast<int64_t>(v << 48) >> 48); };
        // SetNextLife(status, chara, life (r6, set), f12 = rate).
        const auto nextLife = [&](uint32_t rate, uint32_t ret) {
            f[12] = rate;
            r[4] = r[21];
            r[5].ud[0] = sx(local(0x15c));
            return call.callGuest(8, kNextLife, ret);
        };
        const auto se = [&](uint32_t ret) {
            r[4].ud[0] = 0x6b;
            return call.callGuest(8, kSe, ret); // ComMenuSePlay
        };
        switch (call.from)
        {
        case 0x20c47c: goto thirst;
        case 0x20c4b0: goto printed;
        case 0x20c4c0: goto data;
        case 0x20c55c: goto healed;
        case 0x20c634: goto fullHealed;
        case 0x20c650: goto drunk;
        case 0x20c6d4: goto noValue;
        case 0x20c6e4: goto random;
        case 0x20c7e8: goto fishSlot;
        case 0x20c8d8: goto capped;
        case 0x20c944: goto status;
        case 0x20cb08: goto defaultWeapon;
        case 0x20cb64: goto copied;
        case 0x20cb8c: goto hebikiri;
        case 0x20cbd8: goto maxExp;
        case 0x20cbfc: goto levelled;
        case 0x20cc10: goto levelCopied;
        case 0x20cc30: goto levelCleared;
        case 0x20ccd8: goto give200;
        case 0x20cd1c: goto give400;
        case 0x20cd44: goto give800;
        case 0x20cd78: goto given;
        default: break;
        }
        call.open(0x270, saves);
        local(0) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        local(0x15c) = r[6].uw[0];
        local(0x158) = r[7].uw[0];
        r[19] = r[8];
        r[16] = {};
        w.menuItemUseVolume = 0;
        r[2].ud[0] = sx(r[6].uw[0] << 1);
        local(0xe0) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xe0));
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + 0x12);
        local(0x140) = r[2].uw[0];
        r[30].ud[0] = shalf(call, r[3].uw[0] + 0x12);
        r[2].ud[0] = sx(r[3].uw[0] + 6);
        local(0x130) = r[2].uw[0];
        r[2].ud[0] = shalf(call, r[3].uw[0] + 6);
        local(0xb0) = r[2].uw[0];
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        local(0xf0) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xf0));
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + 0x4304);
        local(0x100) = r[2].uw[0];
        f[12] = word(call, r[3].uw[0] + 0x4304);
        if (call.callGuest(8, 0x1110b0, 0x20c47c)) // fptosi
            return;
    thirst:
        local(0xcc) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xf0));
        r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + 0x42ec);
        local(0x110) = r[2].uw[0];
        f[20] = word(call, r[3].uw[0] + 0x42ec);
        r[18].ud[0] = sx(r[3].uw[0] + 0x42c8);
        r[23].ud[0] = sx(word(call, r[3].uw[0] + 0x42c8));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29dd60); // "trueNo = %d\n"
        r[5] = r[20];
        if (call.callGuest(8, kPrintf, 0x20c4b0))
            return;
    printed:
        r[22] = {};
        r[4] = r[20];
        if (call.callGuest(8, 0x1d0e80, 0x20c4c0)) // GetItemData
            return;
    data:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        // Life and thirst.
        r[2].ud[0] = kind() & 4;
        if (r[2].ud[0] == 0)
            goto stock;
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(local(0x158));
        if (r[2].ud[0] != r[3].ud[0])
            goto stock;
        r[2].ud[0] = 0xaa;
        if (r[20].ud[0] == 0xaa)
            goto fullHeal;
        r[2].ud[0] = flags() & 0x40;
        if (r[2].ud[0] == 0)
            goto drink;
        r[1].ud[0] = 0 < sd(r[30].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto drink;
        r[2].ud[0] = sx(local(0xb0));
        r[1].ud[0] = sd(r[30].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto drink;
        r[2].ud[0] = shalf(call, r[17].uw[0] + 0xa);
        r[22].ud[0] = sx(r[22].uw[0] + 1);
        r[2].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
        r[6].ud[0] = sext16(r[2].ud[0]);
        r[2].ud[0] = 0x40a00000;
        if (nextLife(r[2].uw[0], 0x20c55c))
            return;
    healed:
        r[16].ud[0] = 1;
    drink:
        r[2].ud[0] = flags() & 0x80;
        if (r[2].ud[0] == 0)
            goto stock;
        r[2].ud[0] = 0x40000000; // 2.0
        f[1] = r[2].uw[0];
        r[2].ud[0] = sx(local(0xcc));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto stock;
        }
        r[2].ud[0] = sx(r[22].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = shalf(call, r[2].uw[0] + 0xa);
        r[22].ud[0] = sx(r[22].uw[0] + 1);
        r[2].ud[0] = sx(local(0x100));
        f[2] = word(call, r[2].uw[0]);
        r[2].ud[0] = sx(local(0x110));
        f[1] = word(call, r[2].uw[0]);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[2] = bozo::fadd(call.ctx, f[2], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[2]);
            call.leaveCondition(c);
            if (c)
                f[2] = f[1];
        }
        r[2].ud[0] = sx(local(0x100));
        word(call, r[2].uw[0]) = f[2];
        r[16].ud[0] = 1;
        goto stock;
    fullHeal:
        if (sd(r[30].ud[0]) <= 0)
            goto stock;
        r[2].ud[0] = sx(local(0xb0));
        r[1].ud[0] = sd(r[30].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto stock;
        r[22].ud[0] = sx(r[22].uw[0] + 1);
        r[2].ud[0] = sx(r[30].uw[0] + 0xc8);
        r[6].ud[0] = sext16(r[2].ud[0]);
        r[2].ud[0] = 0x40a00000;
        if (nextLife(r[2].uw[0], 0x20c634))
            return;
    fullHealed:
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(local(0x15c));
        r[6].ud[0] = sx(0xffffffec);
        if (call.callGuest(8, 0x1be510, 0x20c650)) // CUserStatus::AddDrink
            return;
    drunk:
        r[16].ud[0] = 1;
    stock:
        // A character's own item (136..141, its own character's): a random amount added to its stock.
        r[2].ud[0] = kind() & 0x20;
        if (r[2].ud[0] == 0)
            goto effects;
        r[2].ud[0] = flags() & 0x20;
        if (r[2].ud[0] == 0)
            goto effects;
        r[2].ud[0] = sd(r[20].ud[0]) < 136 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto effects;
        r[1].ud[0] = sd(r[20].ud[0]) < 142 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto effects;
        r[3].ud[0] = sx(r[20].uw[0] - 136);
        r[2].ud[0] = sx(local(0x15c));
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[16] = {};
            goto effects;
        }
        r[2].ud[0] = sx(local(0xf0));
        r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + 0x4348);
        local(0x120) = r[2].uw[0];
        r[16].ud[0] = sx(word(call, r[3].uw[0] + 0x4348));
        r[2].ud[0] = shalf(call, r[17].uw[0] + 0xc);
        local(0xd0) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xd0));
        if (sd(r[2].ud[0]) > 0)
            goto roll;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29dd70); // "value=0\n"
        if (call.callGuest(8, kPrintf, 0x20c6d4))
            return;
    noValue:
        r[2].ud[0] = 1;
        local(0xd0) = 1;
    roll:
        if (call.callGuest(8, 0x1046f8, 0x20c6e4)) // rand
            return;
    random:
        r[3].ud[0] = sx(local(0xd0));
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2] = r[3];
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = shalf(call, r[17].uw[0] + 0xa);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.menuItemUseVolume = r[2].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sd(r[16].ud[0]) < 99 ? 1 : 0;
        if (r[2].ud[0] == 0)
            r[16].ud[0] = 99;
        r[2].ud[0] = sx(local(0x120));
        word(call, r[2].uw[0]) = r[16].uw[0];
        r[16].ud[0] = 1;
    effects:
        r[2].ud[0] = kind() & 1;
        if (r[2].ud[0] == 0)
            goto ailments;
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(local(0x158));
        if (r[2].ud[0] != r[3].ud[0])
            goto weapon;
        r[2].ud[0] = flags() & 0x20;
        if (r[2].ud[0] == 0)
            goto statusPrint;
        r[2].ud[0] = 0xb6;
        if (r[20].ud[0] == 0xb6)
            goto thirstCap;
        r[2].ud[0] = 0xb4;
        if (r[20].ud[0] == 0xb4)
            goto lifeCap;
        r[2].ud[0] = 0xb3;
        if (r[20].ud[0] != 0xb3)
            goto statusPrint;
        // The fish count raised (up to 100), its new slots cleared (-1 below 132).
        r[3].ud[0] = sx(r[21].uw[0] + 0x4360);
        r[2].ud[0] = sbyte(call, r[21].uw[0] + 0x4360);
        r[1].ud[0] = sd(r[2].ud[0]) < 96 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto statusPrint;
        r[4].ud[0] = sx(r[22].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[5].ud[0] = sbyte(call, r[4].uw[0] + 0xa);
        r[4].ud[0] = sbyte(call, r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        *Ptr<uint8_t>{call.ram, r[3].uw[0]} = static_cast<uint8_t>(r[4].uw[0]);
        r[4].ud[0] = sbyte(call, r[3].uw[0]);
        w.menuItemUseVolume = r[4].uw[0];
        r[4].ud[0] = sbyte(call, r[3].uw[0]);
        r[1].ud[0] = sd(r[4].ud[0]) < 101 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 100;
            *Ptr<uint8_t>{call.ram, r[3].uw[0]} = 100;
        }
        goto fishTest;
    fishSlot:
        r[4].ud[0] = sx(r[2].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[4].uw[0] + 0xe);
        r[4].ud[0] = shalf(call, r[4].uw[0] + 0xe);
        r[1].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = sx(0xffffffff);
            half(call, r[5].uw[0]) = 0xffff;
        }
        r[2].ud[0] = sx(r[2].uw[0] + 1);
    fishTest:
        r[4].ud[0] = sbyte(call, r[3].uw[0]);
        r[4].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20c7e8))
                return;
            goto fishSlot;
        }
        r[16].ud[0] = 1;
        goto statusPrint;
    lifeCap:
        // The life cap raised by the item's value, up to the character's (0x293978's halves).
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = sx(0x293978);
        r[3].ud[0] = sx(call.sp() + 0x260);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[4].uw[0]};
        f[0] = word(call, r[4].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        word(call, r[3].uw[0] + 8) = f[0];
        r[2].ud[0] = r[23].ud[0] & 2;
        if (r[2].ud[0] != 0 || sd(r[30].ud[0]) <= 0)
        {
            r[16] = {};
            goto statusPrint;
        }
        r[2].ud[0] = shalf(call, call.sp() + 0xb0);
        r[3] = r[2];
        r[2].ud[0] = sx(local(0xe0));
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = shalf(call, r[2].uw[0] + 0x260);
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[16] = {};
            goto statusPrint;
        }
        r[2].ud[0] = sx(r[22].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = shalf(call, r[2].uw[0] + 0xa);
        r[2].ud[0] = sx(local(0xb0));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(local(0x130));
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[6].ud[0] = shalf(call, r[2].uw[0]);
        r[2].ud[0] = sd(r[6].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[6].ud[0] = sext16(r[4].ud[0]);
            r[2].ud[0] = sx(local(0x130));
            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        }
        if (nextLife(0, 0x20c8d8))
            return;
    capped:
        r[16].ud[0] = 1;
        goto statusPrint;
    thirstCap:
        r[2].ud[0] = 0x42b40000; // 90.0
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto statusPrint;
        }
        r[2].ud[0] = sx(r[22].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = shalf(call, r[2].uw[0] + 0xa);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fadd(call.ctx, f[20], f[0]);
        r[2].ud[0] = sx(local(0x110));
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx(local(0x100));
        word(call, r[2].uw[0]) = f[0];
        r[16] = r[3];
    statusPrint:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29dd80); // "prev status = %d\n"
        r[5] = r[23];
        if (call.callGuest(8, kPrintf, 0x20c944))
            return;
    status:
        // The ailments cured: on a living character (or the 0xB0 item reviving at half life).
        r[3].ud[0] = flags();
        r[2].ud[0] = r[23].ud[0] & 2;
        if (r[2].ud[0] != 0 || sd(r[30].ud[0]) <= 0)
        {
            r[2].ud[0] = 0xb0;
            if (r[20].ud[0] != 0xb0)
                goto weapon;
            ailments() = 0;
            r[2].ud[0] = sx(local(0xb0));
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(local(0x140));
            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[16].ud[0] = 1;
            goto weapon;
        }
        {
            struct Cure
            {
                uint32_t flag, ailment;
            };
            static constexpr Cure kCures[4] = {{0x4000, 4}, {0x8000, 0x10}, {0x10000, 0x20}, {0x20000, 0x40}};
            for (int i = 0; i < 4; ++i)
            {
                if (i >= 2)
                {
                    r[3].ud[0] = flags();
                    r[2].ud[0] = kCures[i].flag;
                    r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                }
                else if (i == 1)
                    r[2].ud[0] = flags() & kCures[i].flag;
                else
                    r[2].ud[0] = r[3].ud[0] & kCures[i].flag;
                if (r[2].ud[0] == 0)
                    continue;
                r[2].ud[0] = r[23].ud[0] & kCures[i].ailment;
                if (r[2].ud[0] == 0)
                    continue;
                r[2].ud[0] = sx(ailments());
                r[2].ud[0] = r[2].ud[0] ^ kCures[i].ailment;
                ailments() = r[2].uw[0];
                r[16].ud[0] = 1;
            }
        }
        r[2].ud[0] = 0x9a;
        if (r[20].ud[0] == 0x9a)
        {
            r[2].ud[0] = r[23].ud[0] & 0x74;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(ailments()) & 8;
                ailments() = 0;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(ailments());
                    r[2].ud[0] = r[2].ud[0] | 8;
                    ailments() = r[2].uw[0];
                }
                r[16].ud[0] = 1;
            }
        }
        r[2].ud[0] = sx(gpWord(call, kMenuMode));
        if (r[2].ud[0] != 0)
            goto weapon;
        r[2].ud[0] = flags() & 0x1000;
        if (r[2].ud[0] == 0)
            goto weapon;
        r[3].ud[0] = sx(ailments());
        r[2].ud[0] = r[3].ud[0] & 4;
        if (r[2].ud[0] != 0)
            goto weapon;
        r[2].ud[0] = r[3].ud[0] | 8;
        ailments() = r[2].uw[0];
        r[3].ud[0] = 0x708;
        r[2].ud[0] = sx(local(0xe0));
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        half(call, r[2].uw[0] + 0x42e0) = 0x708;
        r[16].ud[0] = 1;
    weapon:
        r[3].ud[0] = 4;
        r[2].ud[0] = sx(local(0x158));
        if (r[2].ud[0] != 4)
        {
            r[3].ud[0] = 2;
            if (r[2].ud[0] != 2)
                goto ailments;
        }
        if (r[19].ud[0] == 0)
        {
            r[2] = r[16];
            goto out;
        }
        r[4].ud[0] = sx(local(0x15c));
        if (call.callGuest(8, 0x1f3da0, 0x20cb08)) // GetDefaultWeaponNo
            return;
    defaultWeapon:
        r[22] = r[2];
        r[2].ud[0] = 0xb1;
        if (r[20].ud[0] != 0xb1)
            goto levelItem;
        f[1] = word(call, r[19].uw[0] + 0x10);
        r[2].ud[0] = shalf(call, r[19].uw[0] + 0xc);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto levelItem;
        }
        word(call, r[19].uw[0] + 0x10) = f[0];
        r[2].ud[0] = shalf(call, r[19].uw[0]);
        if (r[2].ud[0] == r[22].ud[0])
        {
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            half(call, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4].ud[0] = shalf(call, r[19].uw[0]);
            r[5] = r[19];
            if (call.callGuest(8, 0x232490, 0x20cb64)) // WepDataListToHaveCopy
                return;
        }
    copied:
        r[16].ud[0] = 2;
    levelItem:
        r[2].ud[0] = 0xb2;
        if (r[20].ud[0] != 0xb2)
            goto ailments;
        r[3].ud[0] = shalf(call, r[19].uw[0]);
        r[2].ud[0] = 0x10c;
        if (r[3].ud[0] == 0x10c)
        {
            if (call.callGuest(8, 0x20bf80, 0x20cb8c)) // GetMenuHebikiriFlag
                return;
            goto hebikiri;
        }
        goto level;
    hebikiri:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
    level:
        r[2].ud[0] = shalf(call, r[19].uw[0] + 2);
        r[2].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        r[2].ud[0] = shalf(call, r[19].uw[0]);
        if (r[2].ud[0] == r[22].ud[0])
            goto ailments;
        r[20].ud[0] = shalf(call, r[19].uw[0] + 0x14);
        r[4] = r[19];
        if (call.callGuest(8, 0x232080, 0x20cbd8)) // GetWeaponMaxExp
            return;
    maxExp:
        r[1].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto ailments;
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x160);
        r[6].ud[0] = 1;
        r[7] = {};
        if (call.callGuest(8, 0x235c00, 0x20cbfc)) // WeaponLevelUpValueCalc
            return;
    levelled:
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x160);
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x20cc10)) // memcpy
            return;
    levelCopied:
        r[2].ud[0] = shalf(call, r[19].uw[0] + 2);
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        half(call, r[19].uw[0] + 2) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = sx(r[19].uw[0] + 0x28);
        r[5] = {};
        r[6].ud[0] = 0xc0;
        if (call.callGuest(8, 0x103568, 0x20cc30)) // memset
            return;
    levelCleared:
        r[16].ud[0] = 1;
    ailments:
        // The ailments the item gives (outside the menu, on a living, unmarked character).
        r[2].ud[0] = sx(gpWord(call, kMenuMode));
        if (r[2].ud[0] != 0)
            goto result;
        r[2].ud[0] = r[23].ud[0] & 2;
        if (r[2].ud[0] != 0)
            goto result;
        if (sd(r[30].ud[0]) <= 0)
            goto result;
        r[2].ud[0] = kind() & 2;
        if (r[2].ud[0] == 0)
            goto result;
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(local(0x158));
        if (r[2].ud[0] != r[3].ud[0])
            goto result;
        r[19].ud[0] = sx(ailments());
        r[2].ud[0] = flags() & 0x100;
        if (r[2].ud[0] == 0)
            goto give200;
        r[2].ud[0] = r[23].ud[0] & 4;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = r[19].ud[0] ^ 4;
            ailments() = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = r[19].ud[0] | 4;
            ailments() = r[2].uw[0];
            r[3].ud[0] = sx(ailments());
            r[2].ud[0] = sx(0xffffffa7);
            r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
            ailments() = r[2].uw[0];
            r[3].ud[0] = 0x12c;
            r[2].ud[0] = sx(local(0xe0));
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            half(call, r[2].uw[0] + 0x42e0) = 0x12c;
        }
        if (se(0x20ccd8))
            return;
    give200:
        r[2].ud[0] = flags() & 0x200;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(ailments());
            r[2].ud[0] = r[3].ud[0] & 0xc;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = r[3].ud[0] | 0x10;
                ailments() = r[2].uw[0];
                r[3].ud[0] = sx(ailments());
                r[2].ud[0] = sx(0xffffffbf);
                r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                ailments() = r[2].uw[0];
                if (se(0x20cd1c))
                    return;
            }
        }
    give400:
        r[2].ud[0] = flags() & 0x400;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(ailments());
            r[2].ud[0] = r[2].ud[0] | 0x20;
            ailments() = r[2].uw[0];
            if (se(0x20cd44))
                return;
        }
    give800:
        r[2].ud[0] = flags() & 0x800;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(ailments());
            r[2].ud[0] = r[3].ud[0] & 0x1c;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = r[3].ud[0] | 0x40;
                ailments() = r[2].uw[0];
                if (se(0x20cd78))
                    return;
            }
        }
    given:
        r[2].ud[0] = sx(ailments());
        if (r[19].ud[0] != r[2].ud[0])
            r[16].ud[0] = 1;
    result:
        r[2] = r[16];
    out:
        f[20] = local(0);
        call.close(0x270, saves);
    }
    DC_RESUMES(0x20c3e0, 0x20c47c, 0x20c4b0, 0x20c4c0, 0x20c55c, 0x20c634, 0x20c650, 0x20c6d4, 0x20c6e4, 0x20c7e8,
               0x20c8d8, 0x20c944, 0x20cb08, 0x20cb64, 0x20cb8c, 0x20cbd8, 0x20cbfc, 0x20cc10, 0x20cc30, 0x20ccd8,
               0x20cd1c, 0x20cd44, 0x20cd78);
}
