// The menus' item mode: its set-up (InitItemMode: the personal board, the cursor from the save data, the bag's
// throwable goods counted, the weapon's slot, the board's scroll, the weapon icons' read, the character's model, the
// messages, the equipped weapon's data for the messages) and the character change with L1 / R1 (ChangeMenuChara: the
// read broken, the next character's model read, the weapon's data). The menu's buffer (MenuCalcBufAlignment's, where
// the characters' models go) left guest RAM for the native world (world.h: itemMenuBuffer). An item used from the menu
// (ItemUseFunc: life, thirst, stock, caps, ailments, a weapon's whetstone and level); the amount it gave left guest RAM
// (world.h: menuItemUseVolume, GetMenuItemUseVolume).
#include "dc/decomp/ps2float.h"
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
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
        constexpr uint32_t kStartLoadCharaMds = 0x20e1a0, kSetWeaponForMsg = 0x1f3e50;

        // The character's equipped weapon (its data at the status + 0x450C + the character x 0xAA8 + its slot (+
        // 0x4340) x 248): SetNowEquipWeaponDataForMsg(its kind, its number), or (0, 0) with none.
        bool equip(const Call &call, uint32_t ret, uint32_t retNone)
        {
            auto &r = call.ctx->r;
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = shalf(call, kItem + 2);
            r[5].ud[0] = sx(world().menuUserStatus);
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
        r[4].ud[0] = sx(world().menuUserStatus);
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        }
        else
        {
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
        }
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
        if (r[2].ud[0] != 0)
        {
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
            if (r[2].ud[0] == 0)
            {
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
            }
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
            if (r[3].ud[0] == r[2].ud[0])
            {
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
            }
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            half(call, kItem + 0xc) = 1;
            r[2].ud[0] = sx(world().menuUserStatus);
            DC_FIELD(CDngStatusData, stockFull, call.ram, r[2].uw[0]) = 1;
        }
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
        r[4].ud[0] = sx(world().menuModelBuffer);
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
        world().menuHaveData = r[2].uw[0];
        r[4].ud[0] = sx(w.itemMenuBuffer);
        r[5] = r[18];
        r[6].ud[0] = 1;
        if (call.callGuest(8, kStartLoadCharaMds, 0x202a64)) // StartLoadCharaMDS
            return;
    modelRead:
        world().menuWeaponModelRead = 0;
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
        commonMenuMes3(call.ram).mesId = 0xffffffff;
        r[5].ud[0] = 1;
        commonMenuMes3(call.ram).maxRows = 1;
        r[2].ud[0] = 0xc;
        commonMenuMes3(call.ram).cellW = 0xc;
        commonMenuMes1(call.ram).mesId = 0xffffffff;
        atoraNameMes(call.ram).numberSigned = 0;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da52d0);
        if (call.callGuest(8, 0x14da60, 0x202ad8))
            return;
    preset2:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 3;
        atoraNameMes(call.ram).maxRows = 3;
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
        r[4].ud[0] = sx(world().menuLanguage);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x22c090, 0x202b7c)) // GetMenuCommonFontW
            return;
    font:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cellW = r[2].uw[0];
        if (equip(call, 0x202bd0, 0x202be8))
            return;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x2025e0, 0x202614, 0x202634, 0x202684, 0x202708, 0x202720, 0x20272c, 0x202770, 0x202784, 0x2027f0,
               0x202838, 0x202890, 0x2028e0, 0x202a20, 0x202a40, 0x202a64, 0x202a80, 0x202a94, 0x202ad8, 0x202afc,
               0x202b7c, 0x202bd0, 0x202be8);

    // void ChangeMenuChara(): outside the menu's modes 4..13 (0x1DABBE2), L1 / R1 (CGamePad::Down 5 / 10) turn the
    // character back / on, wrapping by the party's size (the status + 5). A new one past the party marks the model read
    // (menuWeaponModelRead = 1); else the read in flight broken, the character's model read into the menu's buffer and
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
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).mode)));
        r[3].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 14 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto out;
        }
        r[1].ud[0] = 0x1da0000;
        r[16].ud[0] = shalf(call, kItem + 2);
        r[2].ud[0] = sx(world().menuUserStatus);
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
        r[3].ud[0] = sx(world().menuUserStatus);
        r[3].ud[0] = sbyte(call, r[3].uw[0] + 5);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            world().menuWeaponModelRead = 1;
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
        world().menuWeaponModelRead = r[2].uw[0];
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
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            r[2].ud[0] = sx(local(0x158));
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0xaa;
                if (r[20].ud[0] != 0xaa)
                {
                    r[2].ud[0] = flags() & 0x40;
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0 < sd(r[30].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(local(0xb0));
                            r[1].ud[0] = sd(r[30].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = shalf(call, r[17].uw[0] + 0xa);
                                r[22].ud[0] = sx(r[22].uw[0] + 1);
                                r[2].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
                                r[6].ud[0] = sext16(r[2].ud[0]);
                                r[2].ud[0] = 0x40a00000;
                                if (nextLife(r[2].uw[0], 0x20c55c))
                                    return;
                            healed:
                                r[16].ud[0] = 1;
                            }
                        }
                    }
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
                }
                if (sd(r[30].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(local(0xb0));
                    r[1].ud[0] = sd(r[30].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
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
                    }
                }
            }
        }
    stock:
        // A character's own item (136..141, its own character's): a random amount added to its stock.
        r[2].ud[0] = kind() & 0x20;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = flags() & 0x20;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sd(r[20].ud[0]) < 136 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[20].ud[0]) < 142 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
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
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = sx(0x29dd70); // "value=0\n"
                            if (call.callGuest(8, kPrintf, 0x20c6d4))
                                return;
                        noValue:
                            r[2].ud[0] = 1;
                            local(0xd0) = 1;
                        }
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
                    }
                }
            }
        }
    effects:
        r[2].ud[0] = kind() & 1;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            r[2].ud[0] = sx(local(0x158));
            if (r[2].ud[0] != r[3].ud[0])
                goto weapon;
            r[2].ud[0] = flags() & 0x20;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0xb6;
                if (r[20].ud[0] != 0xb6)
                {
                    r[2].ud[0] = 0xb4;
                    if (r[20].ud[0] != 0xb4)
                    {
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
                    }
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
                }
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
            }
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
            r[2].ud[0] = sx(world().menuMode);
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
            if (r[20].ud[0] == 0xb1)
            {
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
            }
        levelItem:
            r[2].ud[0] = 0xb2;
            if (r[20].ud[0] == 0xb2)
            {
                r[3].ud[0] = shalf(call, r[19].uw[0]);
                r[2].ud[0] = 0x10c;
                if (r[3].ud[0] == 0x10c)
                {
                    if (call.callGuest(8, 0x20bf80, 0x20cb8c)) // GetMenuHebikiriFlag
                        return;
                }
                else
                {
                    goto level;
                }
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
                if (r[2].ud[0] != r[22].ud[0])
                {
                    r[20].ud[0] = shalf(call, r[19].uw[0] + 0x14);
                    r[4] = r[19];
                    if (call.callGuest(8, 0x232080, 0x20cbd8)) // GetWeaponMaxExp
                        return;
                maxExp:
                    r[1].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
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
                    }
                }
            }
        }
    ailments:
        // The ailments the item gives (outside the menu, on a living, unmarked character).
        r[2].ud[0] = sx(world().menuMode);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = r[23].ud[0] & 2;
            if (r[2].ud[0] == 0)
            {
                if (sd(r[30].ud[0]) > 0)
                {
                    r[2].ud[0] = kind() & 2;
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = 1;
                        r[2].ud[0] = sx(local(0x158));
                        if (r[2].ud[0] == r[3].ud[0])
                        {
                            r[19].ud[0] = sx(ailments());
                            r[2].ud[0] = flags() & 0x100;
                            if (r[2].ud[0] != 0)
                            {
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
                            }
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
                        }
                    }
                }
            }
        }
        r[2] = r[16];
    out:
        f[20] = local(0);
        call.close(0x270, saves);
    }
    DC_RESUMES(0x20c3e0, 0x20c47c, 0x20c4b0, 0x20c4c0, 0x20c55c, 0x20c634, 0x20c650, 0x20c6d4, 0x20c6e4, 0x20c7e8,
               0x20c8d8, 0x20c944, 0x20cb08, 0x20cb64, 0x20cb8c, 0x20cbd8, 0x20cbfc, 0x20cc10, 0x20cc30, 0x20ccd8,
               0x20cd1c, 0x20cd44, 0x20cd78);

    // void StartBGReadItemMenuWepIcon(R *, int): the weapon icons' file read in the background (itemMenuWepIconRead
    // cleared).
    DC_ROUTINE(0x2024b0, "StartBGReadItemMenuWepIcon__FP1Ri", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2024d0: goto L2024d0;
        case 0x2024e4: goto L2024e4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x13ecc0, 0x2024d0)) // StartReadBG
            return;
    L2024d0:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29da70;
        r[5] = r[17];
        if (call.callGuest(8, 0x22bab0, 0x2024e4)) // LoadFileBGMenuData
            return;
    L2024e4:
        word(call, r[16].uw[0]) = r[2].uw[0];
        w.itemMenuWepIconRead = 0;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x2024b0, 0x2024d0, 0x2024e4);

    // void ReadSyncItemMenuWepIcon(): the weapon icons' read waited for and their textures loaded ("status":
    // statusTexture).
    DC_ROUTINE(0x202510, "ReadSyncItemMenuWepIcon__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x202524: goto L202524;
        case 0x202534: goto L202534;
        case 0x202588: goto L202588;
        case 0x2025a0: goto L2025a0;
        case 0x2025b0: goto L2025b0;
        case 0x2025c8: goto L2025c8;
        default: break;
        }
        call.open(0x40, saves);
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x202524)) // GetReadBGFile
            return;
    L202524:
        r[3].ud[0] = 0x290000;
        r[6].ud[0] = 0x293490;
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = 2;
    L202534:
        lq(call.ram, r[6].uw[0], &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x202534))
                return;
            goto L202534;
        }
        f[3] = word(call, r[6].uw[0]);
        word(call, r[5].uw[0]) = f[3];
        r[3].ud[0] = sx(world().menuTexture);
        word(call, call.sp() + 0x14) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        word(call, call.sp() + 0x1c) = r[2].uw[0];
        word(call, call.sp() + 0x20) = r[3].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29da80;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x202588)) // CTextureManager::GetTexture
            return;
    L202588:
        w.statusTexture = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(world().menuTexture);
        if (call.callGuest(8, 0x133700, 0x2025a0)) // CTextureManager::DeleteTextureBlock
            return;
    L2025a0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x2025b0)) // CTextureManager::CleanUpTextureList
            return;
    L2025b0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x1340c0, 0x2025c8)) // CTextureManager::LoadTextureBlockEX
            return;
    L2025c8:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x202510, 0x202524, 0x202534, 0x202588, 0x2025a0, 0x2025b0, 0x2025c8);

    // void ItemMenuMainKey(): the item menu's keys: the modes, the items used, thrown or equipped, the held item's
    // model.
    DC_ROUTINE(0x202f10, "ItemMenuMainKey__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x202f6c: goto L202f6c;
        case 0x202f88: goto L202f88;
        case 0x202fb0: goto L202fb0;
        case 0x202fe0: goto L202fe0;
        case 0x203004: goto L203004;
        case 0x203058: goto L203058;
        case 0x203088: goto L203088;
        case 0x2030b0: goto L2030b0;
        case 0x20309c: goto L20309c;
        case 0x2030e0: goto L2030e0;
        case 0x203124: goto L203124;
        case 0x2035e8: goto L2035e8;
        case 0x203154: goto L203154;
        case 0x203168: goto L203168;
        case 0x2031d0: goto L2031d0;
        case 0x20324c: goto L20324c;
        case 0x205368: goto L205368;
        case 0x20339c: goto L20339c;
        case 0x203160: goto L203160;
        case 0x203174: goto L203174;
        case 0x2031dc: goto L2031dc;
        case 0x2031f8: goto L2031f8;
        case 0x203240: goto L203240;
        case 0x2032e0: goto L2032e0;
        case 0x203314: goto L203314;
        case 0x203324: goto L203324;
        case 0x203394: goto L203394;
        case 0x2033b0: goto L2033b0;
        case 0x2033f0: goto L2033f0;
        case 0x203404: goto L203404;
        case 0x203444: goto L203444;
        case 0x203474: goto L203474;
        case 0x203538: goto L203538;
        case 0x203548: goto L203548;
        case 0x20356c: goto L20356c;
        case 0x203578: goto L203578;
        case 0x20358c: goto L20358c;
        case 0x2035a8: goto L2035a8;
        case 0x2035c4: goto L2035c4;
        case 0x2035e0: goto L2035e0;
        case 0x203618: goto L203618;
        case 0x203630: goto L203630;
        case 0x203620: goto L203620;
        case 0x203628: goto L203628;
        case 0x203638: goto L203638;
        case 0x203770: goto L203770;
        case 0x203790: goto L203790;
        case 0x2037c0: goto L2037c0;
        case 0x203af0: goto L203af0;
        case 0x203f70: goto L203f70;
        case 0x204234: goto L204234;
        case 0x204248: goto L204248;
        case 0x204608: goto L204608;
        case 0x2037f8: goto L2037f8;
        case 0x203810: goto L203810;
        case 0x203824: goto L203824;
        case 0x20385c: goto L20385c;
        case 0x203884: goto L203884;
        case 0x2039b8: goto L2039b8;
        case 0x2039f8: goto L2039f8;
        case 0x203a6c: goto L203a6c;
        case 0x203ae8: goto L203ae8;
        case 0x203b04: goto L203b04;
        case 0x203b28: goto L203b28;
        case 0x203b50: goto L203b50;
        case 0x203b9c: goto L203b9c;
        case 0x203bb4: goto L203bb4;
        case 0x203c34: goto L203c34;
        case 0x203c70: goto L203c70;
        case 0x203d8c: goto L203d8c;
        case 0x203dc8: goto L203dc8;
        case 0x203e00: goto L203e00;
        case 0x203e48: goto L203e48;
        case 0x203e90: goto L203e90;
        case 0x203ed8: goto L203ed8;
        case 0x203f28: goto L203f28;
        case 0x203f38: goto L203f38;
        case 0x203f5c: goto L203f5c;
        case 0x203f68: goto L203f68;
        case 0x203fcc: goto L203fcc;
        case 0x20400c: goto L20400c;
        case 0x204024: goto L204024;
        case 0x204048: goto L204048;
        case 0x204068: goto L204068;
        case 0x20407c: goto L20407c;
        case 0x2040b0: goto L2040b0;
        case 0x2040dc: goto L2040dc;
        case 0x204100: goto L204100;
        case 0x20413c: goto L20413c;
        case 0x204174: goto L204174;
        case 0x2041b4: goto L2041b4;
        case 0x2041f4: goto L2041f4;
        case 0x20420c: goto L20420c;
        case 0x204218: goto L204218;
        case 0x20422c: goto L20422c;
        case 0x204240: goto L204240;
        case 0x204288: goto L204288;
        case 0x204298: goto L204298;
        case 0x2042b8: goto L2042b8;
        case 0x2042c4: goto L2042c4;
        case 0x2042d8: goto L2042d8;
        case 0x204380: goto L204380;
        case 0x204394: goto L204394;
        case 0x2043d4: goto L2043d4;
        case 0x2043e4: goto L2043e4;
        case 0x2043f4: goto L2043f4;
        case 0x204400: goto L204400;
        case 0x2044b4: goto L2044b4;
        case 0x2044c4: goto L2044c4;
        case 0x2044e8: goto L2044e8;
        case 0x204544: goto L204544;
        case 0x20455c: goto L20455c;
        case 0x204568: goto L204568;
        case 0x20459c: goto L20459c;
        case 0x2045d0: goto L2045d0;
        case 0x2045ec: goto L2045ec;
        case 0x204600: goto L204600;
        case 0x204620: goto L204620;
        case 0x204650: goto L204650;
        case 0x204664: goto L204664;
        case 0x204680: goto L204680;
        case 0x204694: goto L204694;
        case 0x2046b8: goto L2046b8;
        case 0x2046f8: goto L2046f8;
        case 0x204704: goto L204704;
        case 0x204730: goto L204730;
        case 0x204744: goto L204744;
        case 0x204798: goto L204798;
        case 0x2047ec: goto L2047ec;
        case 0x204818: goto L204818;
        case 0x20482c: goto L20482c;
        case 0x20485c: goto L20485c;
        case 0x204884: goto L204884;
        case 0x204894: goto L204894;
        case 0x2048d0: goto L2048d0;
        case 0x2048ec: goto L2048ec;
        case 0x204960: goto L204960;
        case 0x2049d4: goto L2049d4;
        case 0x204a08: goto L204a08;
        case 0x204a60: goto L204a60;
        case 0x204a7c: goto L204a7c;
        case 0x204a98: goto L204a98;
        case 0x204b30: goto L204b30;
        case 0x204bd0: goto L204bd0;
        case 0x204be0: goto L204be0;
        case 0x204bec: goto L204bec;
        case 0x204c24: goto L204c24;
        case 0x204c40: goto L204c40;
        case 0x204c4c: goto L204c4c;
        case 0x204c68: goto L204c68;
        case 0x204c74: goto L204c74;
        case 0x204c90: goto L204c90;
        case 0x204d00: goto L204d00;
        case 0x204d10: goto L204d10;
        case 0x204d2c: goto L204d2c;
        case 0x204d48: goto L204d48;
        case 0x204d60: goto L204d60;
        case 0x204d84: goto L204d84;
        case 0x204d9c: goto L204d9c;
        case 0x204dc8: goto L204dc8;
        case 0x204e18: goto L204e18;
        case 0x204eb8: goto L204eb8;
        case 0x204f3c: goto L204f3c;
        case 0x204e30: goto L204e30;
        case 0x204fe0: goto L204fe0;
        case 0x204ff4: goto L204ff4;
        case 0x205018: goto L205018;
        case 0x205048: goto L205048;
        case 0x205060: goto L205060;
        case 0x20507c: goto L20507c;
        case 0x205090: goto L205090;
        case 0x2050b4: goto L2050b4;
        case 0x2050d0: goto L2050d0;
        case 0x2050e4: goto L2050e4;
        case 0x205104: goto L205104;
        case 0x205164: goto L205164;
        case 0x20513c: goto L20513c;
        case 0x205210: goto L205210;
        case 0x205244: goto L205244;
        case 0x20529c: goto L20529c;
        case 0x205310: goto L205310;
        case 0x20534c: goto L20534c;
        case 0x205360: goto L205360;
        case 0x205370: goto L205370;
        case 0x2053e0: goto L2053e0;
        case 0x2053f4: goto L2053f4;
        case 0x205430: goto L205430;
        case 0x205458: goto L205458;
        case 0x205490: goto L205490;
        case 0x2054a4: goto L2054a4;
        case 0x20554c: goto L20554c;
        case 0x2055f8: goto L2055f8;
        case 0x2055c8: goto L2055c8;
        case 0x205668: goto L205668;
        case 0x205678: goto L205678;
        case 0x205760: goto L205760;
        case 0x2057a8: goto L2057a8;
        case 0x2057c8: goto L2057c8;
        case 0x2058e8: goto L2058e8;
        case 0x205928: goto L205928;
        case 0x205970: goto L205970;
        default: break;
        }
        call.open(0x220, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[3].ud[0] = sx(world().menuWeaponModelRead);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L20301c;
            }
            if (call.callGuest(8, 0x13ee30, 0x202f6c)) // ReadBGSync
                return;
        L202f6c:
            if (r[2].ud[0] != 0)
                goto L20301c;
            r[2].ud[0] = sx(w.itemMenuWepIconRead);
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x202510, 0x202f88)) // ReadSyncItemMenuWepIcon
                    return;
            L202f88:
                r[2].ud[0] = 1;
                w.itemMenuWepIconRead = r[2].uw[0];
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
            r[5].ud[0] = sx(world().menuWeaponModel);
            if (call.callGuest(8, 0x20e280, 0x202fb0)) // MenuCharaMDSBuild2
                return;
        L202fb0:
            r[2].ud[0] = 1;
            world().menuWeaponModelRead = r[2].uw[0];
            world().menuChara = 0;
        }
        else
        {
            r[2].ud[0] = sx(world().menuChara);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            world().menuChara = r[2].uw[0];
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90480;
            if (call.callGuest(8, 0x138530, 0x202fe0)) // CCharacter::Step
                return;
        L202fe0:
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1d90000;
                r[4].ud[0] = 0x1d90480;
                r[5] = {};
                if (call.callGuest(8, 0x138e50, 0x203004)) // CCharacter::ClothStep
                    return;
            }
        L203004:
            r[2].ud[0] = sx(world().menuChara);
            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 2;
                world().menuWeaponModelRead = r[2].uw[0];
            }
        }
    L20301c:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        r[3] = {};
        goto L20306c;
    L203058:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x120) = 0;
        word(call, r[2].uw[0] + 0x170) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L20306c:
        r[2].ud[0] = sd(r[3].ud[0]) < 18 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x203058))
                return;
            goto L203058;
        }
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x20f4d0, 0x203088)) // CheckItemThrow
            return;
    L203088:
        r[16] = r[2];
        r[17] = {};
        r[18] = {};
        goto L2030c4;
    L20309c:
        word(call, call.sp() + 0x210) = 0;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x210);
        if (call.callGuest(8, 0x232290, 0x2030b0)) // GetNowModeMaxNum
            return;
    L2030b0:
        r[2].ud[0] = sx(word(call, call.sp() + 0x210));
        if (r[2].ud[0] != 0)
        {
            r[17].ud[0] = 1;
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L2030c4:
        r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20309c))
                return;
            goto L20309c;
        }
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1d9ed80;
        if (call.callGuest(8, 0x2380b0, 0x2030e0)) // CMenuIconAutoGet::IsMoveIcon
            return;
    L2030e0:
        if (r[2].ud[0] == 0)
        {
            if (r[16].ud[0] == 0)
            {
                if (r[17].ud[0] == 0)
                {
                    r[2].ud[0] = sx(world().menuHaveData);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                    r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1da0000;
                        itemMenuMode(call.ram).weaponFlag = static_cast<uint16_t>(0);
                        r[2].ud[0] = sx(world().menuUserStatus);
                        DC_FIELD(CDngStatusData, stockFull, call.ram, r[2].uw[0]) = 0;
                        if (call.callGuest(8, 0x22e710, 0x203124)) // DeleteMenuTrushMark
                            return;
                    }
                }
            }
        }
    L203124:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).step));
        r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29db10;
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x2035e8: goto L2035e8;
                case 0x203154: goto L203154;
                case 0x203168: goto L203168;
                case 0x2031d0: goto L2031d0;
                case 0x20324c: goto L20324c;
                case 0x205368: goto L205368;
                case 0x20339c: goto L20339c;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L203154:
            r[4] = {};
            if (call.callGuest(8, 0x1f6f60, 0x203160)) // ToFromSelect
                return;
        L203160:
            goto L205384;
        L203168:
            r[4] = {};
            if (call.callGuest(8, 0x1f6f60, 0x203174)) // ToFromSelect
                return;
        L203174:
            r[16] = r[2];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).stepFrames);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x1da0000;
            itemMenuMode(call.ram).stepFrames = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).stepFrames);
            r[2].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                if (r[16].ud[0] != 0)
                {
                    r[2].ud[0] = sx(0xffffffff);
                    w.menuScreenFade = r[2].uw[0];
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).stepFrames = 0;
                    r[2].ud[0] = 1;
                    world().battleMenuFlag = r[2].uw[0];
                    goto L205384;
                L2031d0:
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x1f6f60, 0x2031dc)) // ToFromSelect
                        return;
                L2031dc:
                    r[16] = r[2];
                    r[2].ud[0] = sx(w.itemMenuModelBuilt);
                    if (r[2].ud[0] == 0)
                    {
                        r[4] = {};
                        if (call.callGuest(8, 0x22a390, 0x2031f8)) // DngActItemModelBuild
                            return;
                    L2031f8:
                        w.itemMenuModelBuilt = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(itemMenuMode(call.ram).stepFrames);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).stepFrames = r[2].uw[0];
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(itemMenuMode(call.ram).stepFrames);
                    r[1].ud[0] = sd(r[2].ud[0]) < 18 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        if (r[16].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(w.itemMenuModelBuilt);
                            if (r[2].ud[0] != 0)
                            {
                                if (call.callGuest(8, 0x202c90, 0x203240)) // ExistItemMenu
                                    return;
                            L203240:
                                world().battleMenuFlag = 0;
                                goto L205384;
                            L20324c:
                                r[1].ud[0] = 0x1db0000;
                                r[3].ud[0] = sx(menuWepLevelUp(call.ram).state);
                                r[1].ud[0] = 0x1db0000;
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).menuKind));
                                r[2].ud[0] = 0x15;
                                if (r[4].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x1d;
                                    if (r[4].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x1b;
                                        if (r[4].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0x1f;
                                            if (r[4].ud[0] != r[2].ud[0])
                                            {
                                                if (r[4].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0x19;
                                                    if (r[4].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x17;
                                                        if (r[4].ud[0] != r[2].ud[0])
                                                            goto L20332c;
                                                        r[1].ud[0] = 0x1db0000;
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).useTarget));
                                                        r[1].ud[0] = sd(r[2].ud[0]) < 401 ? 1 : 0;
                                                        if (r[1].ud[0] != 0)
                                                            goto L20332c;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x60;
                                    if (call.callGuest(8, 0x12b870, 0x2032e0)) // CGamePad::Down
                                        return;
                                L2032e0:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1da0000;
                                        itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                        r[1].ud[0] = 0x1db0000;
                                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).soundA));
                                        r[1].ud[0] = 0x1db0000;
                                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).soundB));
                                        r[2].ud[0] = 0x1db0000;
                                        r[4].ud[0] = 0x1daa8e0;
                                        r[7].ud[0] = 7;
                                        if (call.callGuest(8, 0x236eb0, 0x203314)) // CWeaponLevelUp::SetSnd
                                            return;
                                    L203314:
                                        r[2].ud[0] = 0x1db0000;
                                        r[4].ud[0] = 0x1daa8e0;
                                        if (call.callGuest(8, 0x2361f0, 0x203324)) // CWeaponLevelUp::Initialize
                                            return;
                                    L203324:
                                        goto L205384;
                                    L20332c:
                                        r[2].ud[0] = 0xd;
                                        if (r[4].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0xf;
                                            if (r[4].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 0x17;
                                                if (r[4].ud[0] != r[2].ud[0])
                                                    goto L203364;
                                                r[1].ud[0] = 0x1db0000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).useTarget));
                                                r[2].ud[0] = sd(r[2].ud[0]) < 400 ? 1 : 0;
                                                if (r[2].ud[0] == 0)
                                                {
                                                L203364:
                                                    r[2].ud[0] = 0x11;
                                                    if (r[4].ud[0] != r[2].ud[0])
                                                        goto L205384;
                                                }
                                            }
                                        }
                                        r[2].ud[0] = 3;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[1].ud[0] = 0x1da0000;
                                            itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                            r[2].ud[0] = 0x1db0000;
                                            r[4].ud[0] = 0x1daa8e0;
                                            if (call.callGuest(8, 0x2361f0, 0x203394)) // CWeaponLevelUp::Initialize
                                                return;
                                        L203394:
                                            goto L205384;
                                        L20339c:
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x5000;
                                            if (call.callGuest(8, 0x12b870, 0x2033b0)) // CGamePad::Down
                                                return;
                                        L2033b0:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogChoice));
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(0);
                                                }
                                                else
                                                {
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x1da0000;
                                                    itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(r[2].uw[0]);
                                                }
                                                r[4] = {};
                                                if (call.callGuest(8, 0x22cef0, 0x2033f0)) // ComMenuSePlay
                                                    return;
                                            }
                                        L2033f0:
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x40;
                                            if (call.callGuest(8, 0x12b870, 0x203404)) // CGamePad::Down
                                                return;
                                        L203404:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogChoice));
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[8].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                    r[4].ud[0] = sx(world().menuUserStatus);
                                                    r[7].ud[0] = 2;
                                                    if (call.callGuest(8, 0x20c3e0, 0x203444)) // ItemUseFunc
                                                        return;
                                                L203444:
                                                    r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                                                    r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
                                                    if (r[1].ud[0] != 0)
                                                    {
                                                        r[4].ud[0] = sx(call.sp() + 0x1f8);
                                                        r[3].ud[0] = dword(call, call.gpRelative(-0x7768));
                                                        dword(call, r[4].uw[0]) = r[3].ud[0];
                                                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x1f4));
                                                        if (call.callGuest(8, 0x22cef0, 0x203474)) // ComMenuSePlay
                                                            return;
                                                    }
                                                L203474:
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogMessage));
                                                    r[2].ud[0] = 2;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        f[20] = gpWord(call, -0x7d3c);
                                                        r[2].ud[0] = 0x3f800000;
                                                        f[21] = r[2].uw[0];
                                                    }
                                                    r[2].ud[0] = 4;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[6].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                        r[3].ud[0] = 5;
                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                        r[2].ud[0] = call.ctx->hi;
                                                        f[0] = r[2].uw[0];
                                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                                        f[0] = gpWord(call, -0x7d38);
                                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                                        f[0] = gpWord(call, -0x7d34);
                                                        f[20] = bozo::fadd(call.ctx, f[0], f[1]);
                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                        if (r[3].ud[0] == 0)
                                                        {
                                                            call.ctx->pc = 0x2034e4; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                        }
                                                        r[3].ud[0] = call.ctx->lo;
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = sx(itemMenuMode(call.ram).boardScroll);
                                                        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                                        f[0] = r[2].uw[0];
                                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                                        f[0] = gpWord(call, -0x7d38);
                                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                                        f[0] = gpWord(call, -0x7d30);
                                                        f[21] = bozo::fsub(call.ctx, f[0], f[1]);
                                                    }
                                                    r[1].ud[0] = 0x1d90000;
                                                    r[2].ud[0] = sx(menuExCashBuffer(call.ram).used);
                                                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                                                    r[1].ud[0] = 0x1d90000;
                                                    r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
                                                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    f[12] = f[20];
                                                    if (call.callGuest(8, 0x1110b0, 0x203538)) // fptosi
                                                        return;
                                                L203538:
                                                    r[16] = r[2];
                                                    f[12] = f[21];
                                                    if (call.callGuest(8, 0x1110b0, 0x203548)) // fptosi
                                                        return;
                                                L203548:
                                                    r[3].ud[0] = 0x1db0000;
                                                    r[4].ud[0] = 0x1daa8e0;
                                                    r[5] = r[16];
                                                    r[6] = r[2];
                                                    r[7] = r[17];
                                                    r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                    r[9].ud[0] = 6;
                                                    if (call.callGuest(8, 0x236d90, 0x20356c)) // CWeaponLevelUp::CureEffect
                                                        return;
                                                L20356c:
                                                    r[4].ud[0] = sx(world().menuHaveData);
                                                    if (call.callGuest(8, 0x22e440, 0x203578)) // InitHaveData
                                                        return;
                                                L203578:
                                                    r[1].ud[0] = 0x1da0000;
                                                    itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                                    r[4].ud[0] = 0x18;
                                                    if (call.callGuest(8, 0x22cef0, 0x20358c)) // ComMenuSePlay
                                                        return;
                                                L20358c:
                                                    goto L205384;
                                                }
                                                r[1].ud[0] = 0x1da0000;
                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                                r[4].ud[0] = 2;
                                                if (call.callGuest(8, 0x22cef0, 0x2035a8)) // ComMenuSePlay
                                                    return;
                                            L2035a8:
                                                goto L205384;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x20;
                                            if (call.callGuest(8, 0x12b870, 0x2035c4)) // CGamePad::Down
                                                return;
                                        L2035c4:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                                r[4].ud[0] = 2;
                                                if (call.callGuest(8, 0x22cef0, 0x2035e0)) // ComMenuSePlay
                                                    return;
                                            L2035e0:
                                                goto L205384;
                                            L2035e8:
                                                r[1].ud[0] = 0x1da0000;
                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
                                                if (r[1].ud[0] != 0)
                                                {
                                                    r[2].ud[0] = 0x2a0000;
                                                    r[3].ud[0] = 0x29daf0;
                                                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                                    {
                                                        const uint32_t target = r[2].uw[0];
                                                        if (call.checkpoint(8, target))
                                                            return;
                                                        if (call.jump(target))
                                                            return;
                                                        switch (target)
                                                        {
                                                        case 0x203618: goto L203618;
                                                        case 0x203630: goto L203630;
                                                        case 0x203620: goto L203620;
                                                        default: break;
                                                        }
                                                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                                        return;
                                                    }
                                                L203618:
                                                    if (call.callGuest(8, 0x202d50, 0x203620)) // ChangeMenuChara
                                                        return;
                                                L203620:
                                                    if (call.callGuest(8, 0x2063e0, 0x203628)) // ItemMenuModeKey
                                                        return;
                                                L203628:
                                                    goto L203738;
                                                L203630:
                                                    if (call.callGuest(8, 0x22ef60, 0x203638)) // PersonalBoardKey
                                                        return;
                                                L203638:
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[4].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                    r[3].ud[0] = 5;
                                                    bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                                                    if (r[3].ud[0] == 0)
                                                    {
                                                        call.ctx->pc = 0x203650; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                    }
                                                    r[4].ud[0] = call.ctx->lo;
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[3].ud[0] = sx(itemMenuMode(call.ram).boardScroll);
                                                    r[5].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
                                                        if (r[1].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).mode = static_cast<uint16_t>(0);
                                                            r[2].ud[0] = 2;
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                                                        }
                                                        else
                                                        {
                                                            r[2].ud[0] = 1;
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
                                                        }
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[6].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                        r[3].ud[0] = sx(r[6].uw[0] << 1);
                                                        r[2].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = 0x1d9ebfe;
                                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                                                        r[3].ud[0] = sx(r[6].uw[0] + 0x1);
                                                        r[2].ud[0] = 1;
                                                        r[3].ud[0] = sx(r[2].uw[0] << (r[3].uw[0] & 31));
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).categoryBits));
                                                        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = 5;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).boardCursor = r[5].uw[0];
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = sx(r[4].uw[0] - 0x1);
                                                                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                                                                }
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                if (sd(r[2].ud[0]) <= 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).boardCursor = 0;
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            L203738:
                                                r[2].ud[0] = sx(world().menuWeaponModelRead);
                                                r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[1].ud[0] = 0x1db0000;
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuWepLevelUp(call.ram).mode));
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x40;
                                                        if (call.callGuest(8, 0x12b870, 0x203770)) // CGamePad::Down
                                                            return;
                                                    L203770:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[16].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            if (call.callGuest(8, 0x1d0dd0, 0x203790)) // GetCommonItemInfo
                                                                return;
                                                        L203790:
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                            r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
                                                            if (r[1].ud[0] == 0)
                                                                goto L205384;
                                                            r[3].ud[0] = 0x2a0000;
                                                            r[4].ud[0] = 0x29dad0;
                                                            r[3].ud[0] = sx(r[5].uw[0] << 2);
                                                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                                            r[3].ud[0] = sx(word(call, r[3].uw[0]));
                                                            {
                                                                const uint32_t target = r[3].uw[0];
                                                                if (call.checkpoint(8, target))
                                                                    return;
                                                                if (call.jump(target))
                                                                    return;
                                                                switch (target)
                                                                {
                                                                case 0x2037c0: goto L2037c0;
                                                                case 0x203af0: goto L203af0;
                                                                case 0x203f70: goto L203f70;
                                                                case 0x204234: goto L204234;
                                                                case 0x204248: goto L204248;
                                                                case 0x204608: goto L204608;
                                                                default: break;
                                                                }
                                                                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                                                return;
                                                            }
                                                        L2037c0:
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                                                                if (r[2].ud[0] != 0)
                                                                    goto L2037ec;
                                                            }
                                                            r[2].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                            L2037ec:
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x2037f8)) // ComMenuSePlay
                                                                    return;
                                                            L2037f8:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = 0x1d9ed80;
                                                            if (call.callGuest(8, 0x2380b0, 0x203810)) // CMenuIconAutoGet::IsMoveIcon
                                                                return;
                                                        L203810:
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x203824)) // ComMenuSePlay
                                                                    return;
                                                            L203824:
                                                                goto L205384;
                                                            }
                                                            r[3].ud[0] = sx(r[16].uw[0] << 1);
                                                            r[2].ud[0] = sx(world().menuItems);
                                                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                            r[17].ud[0] = sx(r[2].uw[0] + 0x2);
                                                            r[18].ud[0] = sx(r[2].uw[0] + 0x8);
                                                            r[19] = {};
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
                                                            r[2].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                if (call.callGuest(8, 0x1d0e80, 0x20385c)) // GetItemData
                                                                    return;
                                                            L20385c:
                                                                r[19] = r[2];
                                                            }
                                                            r[5] = {};
                                                            r[2] = {};
                                                            r[3].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                            r[3].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                            if (r[3].ud[0] == 0)
                                                            {
                                                                if (call.callGuest(8, 0x1d0e80, 0x203884)) // GetItemData
                                                                    return;
                                                            L203884:
                                                                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                                                            }
                                                            r[6] = {};
                                                            r[7] = {};
                                                            r[8] = {};
                                                            if (r[5].ud[0] != 0)
                                                            {
                                                                r[3].ud[0] = 1;
                                                                if (r[5].ud[0] != r[3].ud[0])
                                                                {
                                                                    r[2].ud[0] = 2;
                                                                    if (r[5].ud[0] == r[2].ud[0])
                                                                        goto L2039a4;
                                                                    goto L2039a4;
                                                                }
                                                                if (r[19].ud[0] == 0)
                                                                {
                                                                    r[7] = r[3];
                                                                    goto L2039a4;
                                                                }
                                                                r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    if (r[2].ud[0] != r[3].ud[0])
                                                                    {
                                                                        goto L2039a4;
                                                                    }
                                                                    r[7] = r[3];
                                                                    goto L2039a4;
                                                                }
                                                                r[7] = r[3];
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                                                                if (r[2].ud[0] != 0)
                                                                    goto L2039a4;
                                                                r[7] = {};
                                                            }
                                                            else
                                                            {
                                                                if (r[19].ud[0] == 0)
                                                                {
                                                                    r[7].ud[0] = 1;
                                                                    goto L2039a4;
                                                                }
                                                                r[7].ud[0] = 1;
                                                                r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                    r[3].ud[0] = sx(world().menuHaveData);
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                                    if (r[4].ud[0] == r[3].ud[0])
                                                                    {
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                        r[1].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                                                                        if (r[1].ud[0] != 0)
                                                                        {
                                                                            r[6] = r[7];
                                                                            goto L2039a4;
                                                                        }
                                                                        r[7] = {};
                                                                        goto L2039a4;
                                                                    }
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[8] = r[7];
                                                                        goto L2039a4;
                                                                    }
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[7] = {};
                                                                    }
                                                                }
                                                            }
                                                        L2039a4:
                                                            if (r[7].ud[0] == 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x2039b8)) // ComMenuSePlay
                                                                    return;
                                                            L2039b8:
                                                                goto L205384;
                                                            }
                                                            if (r[6].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = 1;
                                                                    half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                }
                                                                else
                                                                {
                                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                    half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                }
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                if (call.callGuest(8, 0x22e440, 0x2039f8)) // InitHaveData
                                                                    return;
                                                            L2039f8:
                                                            }
                                                            else
                                                            {
                                                                if (r[8].ud[0] != 0)
                                                                {
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, word00, call.ram, r[2].uw[0]) = 0;
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[16].uw[0];
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                                                    half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                    if (sd(r[2].ud[0]) > 0)
                                                                        goto L203adc;
                                                                    r[2].ud[0] = sx(0xffffffff);
                                                                    half(call, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                    half(call, r[18].uw[0]) = static_cast<uint16_t>(0);
                                                                    goto L203adc;
                                                                }
                                                                if (r[7].ud[0] != 0)
                                                                {
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    r[4] = r[17];
                                                                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                                                    if (call.callGuest(8, 0x22e4e0, 0x203a6c)) // MenuDataSwap
                                                                        return;
                                                                L203a6c:
                                                                    r[3].ud[0] = sx(world().menuUserStatus);
                                                                    r[2].ud[0] = sx(r[16].uw[0] << 2);
                                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                    r[4].ud[0] = sx(r[2].uw[0] + 0xb1c);
                                                                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                                                    r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                                    word(call, r[4].uw[0]) = r[2].uw[0];
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[2].ud[0] = 1;
                                                                        half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                    }
                                                                    else
                                                                    {
                                                                        half(call, r[18].uw[0]) = static_cast<uint16_t>(0);
                                                                    }
                                                                    r[3].ud[0] = sx(world().menuHaveData);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        DC_FIELD(HaveItem, word00, call.ram, r[3].uw[0]) = 0;
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[16].uw[0];
                                                                    }
                                                                }
                                                            }
                                                        L203adc:
                                                            r[4].ud[0] = 1;
                                                            if (call.callGuest(8, 0x22cef0, 0x203ae8)) // ComMenuSePlay
                                                                return;
                                                        L203ae8:
                                                            goto L205384;
                                                        L203af0:
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x203b04)) // ComMenuSePlay
                                                                    return;
                                                            L203b04:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                                                            r[7].ud[0] = 1;
                                                            if (r[2].ud[0] != r[7].ud[0])
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x203b28)) // ComMenuSePlay
                                                                    return;
                                                            L203b28:
                                                                goto L205384;
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[4].ud[0] = sx(world().menuUserStatus);
                                                            r[8] = {};
                                                            if (call.callGuest(8, 0x20c3e0, 0x203b50)) // ItemUseFunc
                                                                return;
                                                        L203b50:
                                                            r[3].ud[0] = 0x290000;
                                                            r[3].ud[0] = 0x2934d0;
                                                            r[4].ud[0] = sx(call.sp() + 0x1c0);
                                                            lq(call.ram, r[3].uw[0], &r[3]);
                                                            sq(call.ram, r[4].uw[0], &r[3]);
                                                            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                                r[18].ud[0] = sx(word(call, r[2].uw[0] + 0x1c0));
                                                            }
                                                            else
                                                            {
                                                                r[18].ud[0] = 2;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (r[18].ud[0] == r[4].ud[0])
                                                            {
                                                                if (call.callGuest(8, 0x22cef0, 0x203b9c)) // ComMenuSePlay
                                                                    return;
                                                            L203b9c:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            if (call.callGuest(8, 0x1d0e80, 0x203bb4)) // GetItemData
                                                                return;
                                                        L203bb4:
                                                            r[16] = r[2];
                                                            r[17].ud[0] = sx(0xffffffff);
                                                            if (sd(r[18].ud[0]) <= 0)
                                                                goto L205384;
                                                            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
                                                            r[2].ud[0] = r[3].ud[0] & 0x80;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
                                                                r[2].ud[0] = r[2].ud[0] & 0x4;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 5;
                                                                    r[2].ud[0] = 0xffffffffc0a00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0400000ull;
                                                                    f[21] = r[2].uw[0];
                                                                }
                                                            }
                                                            r[2].ud[0] = r[3].ud[0] & 0x40;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
                                                                r[2].ud[0] = r[2].ud[0] & 0x4;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 4;
                                                                    r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                    f[21] = r[2].uw[0];
                                                                    r[4].ud[0] = 0x13;
                                                                    if (call.callGuest(8, 0x22cef0, 0x203c34)) // ComMenuSePlay
                                                                        return;
                                                                }
                                                            }
                                                        L203c34:
                                                            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
                                                            r[2].ud[0] = r[2].ud[0] & 0x20;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
                                                                r[2].ud[0] = r[2].ud[0] & 0x20;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 8;
                                                                    r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                    f[21] = r[2].uw[0];
                                                                    if (call.callGuest(8, 0x20c3d0, 0x203c70)) // GetMenuItemUseVolume
                                                                        return;
                                                                L203c70:
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                    r[1].ud[0] = 0x1db0000;
                                                                    menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                    r[1].ud[0] = 0x1db0000;
                                                                    menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                                }
                                                            }
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
                                                            r[2].ud[0] = r[2].ud[0] & 0x1;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
                                                                r[2].ud[0] = r[3].ud[0] & 0x4000;
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = r[3].ud[0] & 0x8000;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[2].ud[0] = 0x10000;
                                                                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            r[2].ud[0] = 0x20000;
                                                                            r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                                                                            if (r[2].ud[0] == 0)
                                                                            {
                                                                                r[2].ud[0] = 0x30000;
                                                                                r[2].ud[0] = r[2].ud[0] | 0xc000;
                                                                                r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                                                                                if (r[2].ud[0] == 0)
                                                                                    goto L203d8c;
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                r[2].ud[0] = 0x9a;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 0x99;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        r[2].ud[0] = 0x98;
                                                                        if (r[3].ud[0] != r[2].ud[0])
                                                                        {
                                                                            r[2].ud[0] = 0x97;
                                                                            if (r[3].ud[0] != r[2].ud[0])
                                                                            {
                                                                                goto L203d58;
                                                                            }
                                                                            r[2].ud[0] = 0x1a2;
                                                                            goto L203d5c;
                                                                        }
                                                                        r[2].ud[0] = 0x1a3;
                                                                        goto L203d5c;
                                                                    }
                                                                    r[2].ud[0] = 0x1a4;
                                                                }
                                                                else
                                                                {
                                                                    r[2].ud[0] = 0x1a5;
                                                                    goto L203d5c;
                                                                L203d58:
                                                                    r[2].ud[0] = sx(0xffffffff);
                                                                }
                                                            L203d5c:
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = 0;
                                                                r[17].ud[0] = 9;
                                                                r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0000000ull;
                                                                f[21] = r[2].uw[0];
                                                                r[4].ud[0] = 0x13;
                                                                if (call.callGuest(8, 0x22cef0, 0x203d8c)) // ComMenuSePlay
                                                                    return;
                                                            }
                                                        L203d8c:
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
                                                            r[2].ud[0] = r[2].ud[0] & 0x1;
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
                                                                r[2].ud[0] = r[2].ud[0] & 0x1000;
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[17].ud[0] = 9;
                                                                    r[2].ud[0] = sx(world().menuMode);
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4].ud[0] = 0x6f;
                                                                        if (call.callGuest(8, 0x22cef0, 0x203dc8)) // ComMenuSePlay
                                                                            return;
                                                                    }
                                                                L203dc8:
                                                                    r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                    f[20] = r[2].uw[0];
                                                                    r[2].ud[0] = 0xffffffffc0000000ull;
                                                                    f[21] = r[2].uw[0];
                                                                }
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb3;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xd;
                                                                f[20] = gpWord(call, -0x7d2c);
                                                                f[21] = gpWord(call, -0x7d28);
                                                                if (call.callGuest(8, 0x20c3d0, 0x203e00)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203e00:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb4;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xc;
                                                                r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                f[21] = r[2].uw[0];
                                                                if (call.callGuest(8, 0x20c3d0, 0x203e48)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203e48:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb6;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xb;
                                                                r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0c00000ull;
                                                                f[21] = r[2].uw[0];
                                                                if (call.callGuest(8, 0x20c3d0, 0x203e90)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203e90:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb0;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[17].ud[0] = 0xa;
                                                                r[2].ud[0] = 0xffffffffc0b00000ull;
                                                                f[20] = r[2].uw[0];
                                                                r[2].ud[0] = 0xffffffffc0000000ull;
                                                                f[21] = r[2].uw[0];
                                                                if (call.callGuest(8, 0x20c3d0, 0x203ed8)) // GetMenuItemUseVolume
                                                                    return;
                                                            L203ed8:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useTarget = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[1].ud[0] = 0x1db0000;
                                                                menuWepLevelUp(call.ram).useVolume = r[2].uw[0];
                                                            }
                                                            if (sd(r[17].ud[0]) > 0)
                                                            {
                                                                r[2].ud[0] = 4;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[2].ud[0] = sx(menuExCashBuffer(call.ram).used);
                                                                r[3].ud[0] = sx(r[2].uw[0] << 4);
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
                                                                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                f[12] = f[20];
                                                                if (call.callGuest(8, 0x1110b0, 0x203f28)) // fptosi
                                                                    return;
                                                            L203f28:
                                                                r[16] = r[2];
                                                                f[12] = f[21];
                                                                if (call.callGuest(8, 0x1110b0, 0x203f38)) // fptosi
                                                                    return;
                                                            L203f38:
                                                                r[3].ud[0] = 0x1db0000;
                                                                r[4].ud[0] = 0x1daa8e0;
                                                                r[5] = r[16];
                                                                r[6] = r[2];
                                                                r[7] = r[18];
                                                                r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                                r[9] = r[17];
                                                                if (call.callGuest(8, 0x236d90, 0x203f5c)) // CWeaponLevelUp::CureEffect
                                                                    return;
                                                            }
                                                        L203f5c:
                                                            r[4].ud[0] = sx(world().menuHaveData);
                                                            if (call.callGuest(8, 0x22e440, 0x203f68)) // InitHaveData
                                                                return;
                                                        L203f68:
                                                            goto L205384;
                                                        L203f70:
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            r[5].ud[0] = sx(world().menuUserStatus);
                                                            r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
                                                            r[2].ud[0] = 0xaa8;
                                                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                                            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                                                            r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
                                                            r[2].ud[0] = sx(r[3].uw[0] << 5);
                                                            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                                                            r[2].ud[0] = sx(r[2].uw[0] << 3);
                                                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                            r[1].ud[0] = 0x1da0000;
                                                            itemMenuMode(call.ram).equipWeapon = r[2].uw[0];
                                                            r[18] = {};
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[16].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            if (call.callGuest(8, 0x1f3da0, 0x203fcc)) // GetDefaultWeaponNo
                                                                return;
                                                        L203fcc:
                                                            if (r[17].ud[0] == r[2].ud[0])
                                                            {
                                                                r[18].ud[0] = 1;
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0xb2;
                                                            if (r[5].ud[0] == r[2].ud[0])
                                                            {
                                                                if (r[18].ud[0] == 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[18].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                    r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[18].uw[0])));
                                                                    r[4] = r[16];
                                                                    if (call.callGuest(8, 0x232080, 0x20400c)) // GetWeaponMaxExp
                                                                        return;
                                                                L20400c:
                                                                    r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x204024)) // ComMenuSePlay
                                                                            return;
                                                                    L204024:
                                                                        goto L205384;
                                                                    }
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x2)));
                                                                    r[2].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x204048)) // ComMenuSePlay
                                                                            return;
                                                                    L204048:
                                                                        goto L205384;
                                                                    }
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                    r[2].ud[0] = 0x10c;
                                                                    if (r[3].ud[0] == r[2].ud[0])
                                                                    {
                                                                        if (call.callGuest(8, 0x20bf80, 0x204068)) // GetMenuHebikiriFlag
                                                                            return;
                                                                    L204068:
                                                                        if (r[2].ud[0] == 0)
                                                                        {
                                                                            r[4].ud[0] = 2;
                                                                            if (call.callGuest(8, 0x22cef0, 0x20407c)) // ComMenuSePlay
                                                                                return;
                                                                        L20407c:
                                                                            goto L205384;
                                                                        }
                                                                    }
                                                                    r[2].ud[0] = 6;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                                    r[2].ud[0] = 2;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).dialogMessage = static_cast<uint16_t>(r[2].uw[0]);
                                                                    r[4].ud[0] = 1;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(r[4].uw[0]);
                                                                    if (call.callGuest(8, 0x22cef0, 0x2040b0)) // ComMenuSePlay
                                                                        return;
                                                                L2040b0:
                                                                    goto L205384;
                                                                }
                                                            }
                                                            r[2].ud[0] = 0xb2;
                                                            if (r[5].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 0xb1;
                                                                if (r[5].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x2040dc)) // ComMenuSePlay
                                                                        return;
                                                                L2040dc:
                                                                    goto L205384;
                                                                }
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                            r[4].ud[0] = sx(world().menuUserStatus);
                                                            r[7].ud[0] = 4;
                                                            r[8] = r[16];
                                                            if (call.callGuest(8, 0x20c3e0, 0x204100)) // ItemUseFunc
                                                                return;
                                                        L204100:
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[3].uw[0])));
                                                            r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                                                            r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[3].ud[0] = sx(call.sp() + 0x214);
                                                                f[0] = gpWord(call, -0x7760);
                                                                word(call, r[3].uw[0]) = f[0];
                                                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x212)));
                                                                if (call.callGuest(8, 0x22cef0, 0x20413c)) // ComMenuSePlay
                                                                    return;
                                                            L20413c:
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[2].ud[0] = sx(menuExCashBuffer(call.ram).used);
                                                                r[3].ud[0] = sx(r[2].uw[0] << 4);
                                                                r[1].ud[0] = 0x1d90000;
                                                                r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
                                                                r[7].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                r[2].ud[0] = 0x1db0000;
                                                                r[4].ud[0] = 0x1daa8e0;
                                                                r[5].ud[0] = sx(0xfffffff0);
                                                                r[6].ud[0] = 1;
                                                                r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                                r[9].ud[0] = 6;
                                                                if (call.callGuest(8, 0x236d90, 0x204174)) // CWeaponLevelUp::CureEffect
                                                                    return;
                                                            L204174:
                                                                r[2].ud[0] = sx(world().menuMode);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    if (r[17].ud[0] != r[16].ud[0])
                                                                    {
                                                                        r[2].ud[0] = sx(world().menuUserStatus);
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                        if (r[5].ud[0] == r[2].ud[0])
                                                                        {
                                                                            r[2].ud[0] = 0x1ea0000;
                                                                            r[4].ud[0] = 0x1ea5230;
                                                                            r[6].ud[0] = sx(world().dunWeaponFlag);
                                                                            if (call.callGuest(8, 0x1db9660, 0x2041b4)) // EquipWeaponFrame
                                                                                return;
                                                                        L2041b4:
                                                                            r[2].ud[0] = sx(world().menuUserStatus);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                                                                            r[2].ud[0] = 5;
                                                                            if (r[3].ud[0] == r[2].ud[0])
                                                                            {
                                                                                r[2].ud[0] = 0x1e90000;
                                                                                r[2].ud[0] = 0x1e97bc0;
                                                                                world().dunShotEffect = r[2].uw[0];
                                                                                r[1].ud[0] = 0x1dc0000;
                                                                                btActStatus(call.ram).weaponEffectKind = 0;
                                                                            }
                                                                        }
                                                                    }
                                                                    r[2].ud[0] = 0x1ea0000;
                                                                    r[4].ud[0] = 0x1ea4080;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[5].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                    if (call.callGuest(8, 0x20cf30, 0x2041f4)) // MenuWeaponSpSet
                                                                        return;
                                                                }
                                                            L2041f4:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, level, call.ram, r[2].uw[0])));
                                                                if (call.callGuest(8, 0x1f3e50, 0x20420c)) // SetNowEquipWeaponDataForMsg
                                                                    return;
                                                            L20420c:
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                if (call.callGuest(8, 0x22e440, 0x204218)) // InitHaveData
                                                                    return;
                                                            L204218:
                                                                goto L205384;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x20422c)) // ComMenuSePlay
                                                                return;
                                                        L20422c:
                                                            goto L205384;
                                                        L204234:
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x204240)) // ComMenuSePlay
                                                                return;
                                                        L204240:
                                                            goto L205384;
                                                        L204248:
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[16].ud[0] = 0x1d9ec10;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).boardPage);
                                                            r[2].ud[0] = 2;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[4].ud[0] = r[4].ud[0] << 48;
                                                                r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
                                                                r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[4] = r[2];
                                                                    if (call.callGuest(8, 0x22cef0, 0x204288)) // ComMenuSePlay
                                                                        return;
                                                                L204288:
                                                                    goto L205384;
                                                                }
                                                                if (call.callGuest(8, 0x2311a0, 0x204298)) // IsEnableTrushThrow
                                                                    return;
                                                            L204298:
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[2].ud[0] = 1;
                                                                    half(call, r[16].uw[0] + 0x1c) = static_cast<uint16_t>(r[2].uw[0]);
                                                                    word(call, r[16].uw[0] + 0x20) = 0;
                                                                    r[4].ud[0] = sx(world().menuHaveData);
                                                                    if (call.callGuest(8, 0x22e440, 0x2042b8)) // InitHaveData
                                                                        return;
                                                                L2042b8:
                                                                    r[4].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x22cef0, 0x2042c4)) // ComMenuSePlay
                                                                        return;
                                                                L2042c4:
                                                                    goto L205384;
                                                                }
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x2042d8)) // ComMenuSePlay
                                                                    return;
                                                            L2042d8:
                                                                goto L205384;
                                                            }
                                                            r[16].ud[0] = sx(0xffffffff);
                                                            r[17].ud[0] = r[4].ud[0] << 48;
                                                            r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 48);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                            r[2].ud[0] = 1;
                                                            if (r[3].ud[0] == r[2].ud[0])
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = 0xa;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x204318; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[4].ud[0] = call.ctx->lo;
                                                                r[2].ud[0] = 0xa;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                r[5].ud[0] = call.ctx->hi;
                                                                r[3].ud[0] = sx(world().menuUserStatus);
                                                                r[2].ud[0] = 0xaa8;
                                                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                r[3].ud[0] = sx(r[2].uw[0] + 0x450c);
                                                                r[2].ud[0] = sx(r[5].uw[0] << 5);
                                                                r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
                                                                r[2].ud[0] = sx(r[2].uw[0] << 3);
                                                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).equipWeapon = r[2].uw[0];
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                            if (call.callGuest(8, 0x22f4d0, 0x204380)) // PersonalBoardItemGetorSwap
                                                                return;
                                                        L204380:
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204394)) // ComMenuSePlay
                                                                    return;
                                                            L204394:
                                                                goto L205384;
                                                            }
                                                            r[6].ud[0] = 1;
                                                            if (r[2].ud[0] == r[6].ud[0])
                                                            {
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
                                                                r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = 4;
                                                                    DC_FIELD(HaveItem, word00, call.ram, r[4].uw[0]) = r[2].uw[0];
                                                                }
                                                                else
                                                                {
                                                                    if (call.callGuest(8, 0x22e440, 0x2043d4)) // InitHaveData
                                                                        return;
                                                                L2043d4:
                                                                    r[2].ud[0] = 0x1da0000;
                                                                    r[4].ud[0] = 0x1d9ec54;
                                                                    if (call.callGuest(8, 0x22e470, 0x2043e4)) // InitHaveWep
                                                                        return;
                                                                L2043e4:
                                                                    r[2].ud[0] = 0x1da0000;
                                                                    r[4].ud[0] = 0x1d9ed4c;
                                                                    if (call.callGuest(8, 0x22e4b0, 0x2043f4)) // InitHaveAttach
                                                                        return;
                                                                }
                                                            L2043f4:
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x204400)) // ComMenuSePlay
                                                                    return;
                                                            L204400:
                                                                goto L205384;
                                                            }
                                                            r[3].ud[0] = 2;
                                                            if (r[2].ud[0] == r[3].ud[0])
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[6].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[3].ud[0] = 5;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                                r[2].ud[0] = call.ctx->hi;
                                                                f[0] = r[2].uw[0];
                                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                                f[0] = gpWord(call, -0x7d38);
                                                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                                                f[0] = gpWord(call, -0x7d34);
                                                                f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x204458; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[3].ud[0] = call.ctx->lo;
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).boardScroll);
                                                                r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                                                f[0] = r[2].uw[0];
                                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                                f[0] = gpWord(call, -0x7d38);
                                                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                                                f[0] = gpWord(call, -0x7d30);
                                                                f[20] = bozo::fsub(call.ctx, f[0], f[1]);
                                                                r[2].ud[0] = 0xb1;
                                                                if (r[17].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1d90000;
                                                                    r[2].ud[0] = sx(menuExCashBuffer(call.ram).used);
                                                                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                                                                    r[1].ud[0] = 0x1d90000;
                                                                    r[2].ud[0] = sx(menuExCashBuffer(call.ram).base);
                                                                    r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                    if (call.callGuest(8, 0x1110b0, 0x2044b4)) // fptosi
                                                                        return;
                                                                L2044b4:
                                                                    r[18] = r[2];
                                                                    f[12] = f[20];
                                                                    if (call.callGuest(8, 0x1110b0, 0x2044c4)) // fptosi
                                                                        return;
                                                                L2044c4:
                                                                    r[3].ud[0] = 0x1db0000;
                                                                    r[4].ud[0] = 0x1daa8e0;
                                                                    r[5] = r[18];
                                                                    r[6] = r[2];
                                                                    r[7] = r[19];
                                                                    r[8].ud[0] = sx(w.itemMenuTexBlock);
                                                                    r[9].ud[0] = 6;
                                                                    if (call.callGuest(8, 0x236d90, 0x2044e8)) // CWeaponLevelUp::CureEffect
                                                                        return;
                                                                }
                                                            L2044e8:
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                                r[2].ud[0] = 1;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                    goto L205384;
                                                                r[2].ud[0] = 0xb1;
                                                                if (r[17].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[2].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[2].uw[0])));
                                                                    r[2].ud[0] = sx(world().menuMode);
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        if (r[3].ud[0] != r[16].ud[0])
                                                                        {
                                                                            r[1].ud[0] = 0x1da0000;
                                                                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                                                                            r[2].ud[0] = 0x1ea0000;
                                                                            r[4].ud[0] = 0x1ea5230;
                                                                            r[6].ud[0] = sx(world().dunWeaponFlag);
                                                                            if (call.callGuest(8, 0x1db9660, 0x204544)) // EquipWeaponFrame
                                                                                return;
                                                                        }
                                                                    L204544:
                                                                        r[2].ud[0] = 0x1ea0000;
                                                                        r[4].ud[0] = 0x1ea4080;
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        r[5].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
                                                                        if (call.callGuest(8, 0x20cf30, 0x20455c)) // MenuWeaponSpSet
                                                                            return;
                                                                    }
                                                                L20455c:
                                                                    r[4].ud[0] = 0x18;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204568)) // ComMenuSePlay
                                                                        return;
                                                                }
                                                            L204568:
                                                                r[2].ud[0] = 0xb2;
                                                                if (r[17].ud[0] != r[2].ud[0])
                                                                    goto L205384;
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = 0xa;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x20458c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[4].ud[0] = call.ctx->lo;
                                                                if (call.callGuest(8, 0x1f3da0, 0x20459c)) // GetDefaultWeaponNo
                                                                    return;
                                                            L20459c:
                                                                if (r[16].ud[0] == r[2].ud[0])
                                                                    goto L205384;
                                                                r[2].ud[0] = 6;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[2].ud[0] = 4;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).dialogMessage = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[4].ud[0] = 1;
                                                                r[1].ud[0] = 0x1da0000;
                                                                itemMenuMode(call.ram).dialogChoice = static_cast<uint16_t>(r[4].uw[0]);
                                                                if (call.callGuest(8, 0x22cef0, 0x2045d0)) // ComMenuSePlay
                                                                    return;
                                                            L2045d0:
                                                                goto L205384;
                                                            }
                                                            if (r[2].ud[0] == r[6].ud[0])
                                                            {
                                                                r[4] = r[6];
                                                                if (call.callGuest(8, 0x22cef0, 0x2045ec)) // ComMenuSePlay
                                                                    return;
                                                            L2045ec:
                                                                goto L205384;
                                                            }
                                                            r[4] = r[3];
                                                            if (call.callGuest(8, 0x22cef0, 0x204600)) // ComMenuSePlay
                                                                return;
                                                        L204600:
                                                            goto L205384;
                                                        L204608:
                                                            r[4].ud[0] = sx(call.sp() + 0x120);
                                                            r[5].ud[0] = sx(call.sp() + 0x170);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[6].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                            if (call.callGuest(8, 0x201e30, 0x204620)) // ItemTrushKey
                                                                return;
                                                        L204620:
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[3].ud[0] = 5;
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                DC_FIELD(HaveItem, word00, call.ram, r[2].uw[0]) = r[3].uw[0];
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[3].uw[0];
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x204650)) // ComMenuSePlay
                                                                    return;
                                                            L204650:
                                                                goto L205384;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x204664)) // ComMenuSePlay
                                                                return;
                                                        L204664:
                                                            goto L205384;
                                                        }
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x20;
                                                        if (call.callGuest(8, 0x12b870, 0x204680)) // CGamePad::Down
                                                            return;
                                                    L204680:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x204694)) // ComMenuSePlay
                                                                return;
                                                        L204694:
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x2380b0, 0x2046b8)) // CMenuIconAutoGet::IsMoveIcon
                                                                    return;
                                                            L2046b8:
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[2].ud[0] = 0x11;
                                                                        world().battleMenuFlag = r[2].uw[0];
                                                                        r[4].ud[0] = sx(world().menuModelBuffer);
                                                                        r[2].ud[0] = sx(world().menuMode);
                                                                        if (r[2].ud[0] != 0)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            if (call.callGuest(8, 0x22a210, 0x2046f8)) // DngActItemModelReadStart
                                                                                return;
                                                                        L2046f8:
                                                                            w.itemMenuModelBuilt = r[2].uw[0];
                                                                        }
                                                                        if (call.callGuest(8, 0x202420, 0x204704)) // ExitItemSelect
                                                                            return;
                                                                    L204704:
                                                                        r[2].ud[0] = 3;
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        itemMenuMode(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        itemMenuMode(call.ram).stepFrames = 0;
                                                                        goto L205384;
                                                                    }
                                                                }
                                                            }
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = 0x1d9ed80;
                                                            if (call.callGuest(8, 0x2380b0, 0x204730)) // CMenuIconAutoGet::IsMoveIcon
                                                                return;
                                                        L204730:
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204744)) // ComMenuSePlay
                                                                    return;
                                                            L204744:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                                            r[19].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                            r[3].ud[0] = sx(DC_FIELD(HaveItem, word00, call.ram, r[2].uw[0]));
                                                            if (r[3].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = 4;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 5;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        goto L205384;
                                                                    }
                                                                    r[16].ud[0] = r[19].ud[0] << 48;
                                                                    r[16].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 48);
                                                                    r[4] = r[16];
                                                                    if (call.callGuest(8, 0x231e20, 0x204798)) // WhatIsKindofItem
                                                                        return;
                                                                L204798:
                                                                    r[3].ud[0] = 2;
                                                                    if (r[2].ud[0] != r[3].ud[0])
                                                                    {
                                                                        r[3].ud[0] = 1;
                                                                        if (r[2].ud[0] != r[3].ud[0])
                                                                        {
                                                                            if (r[2].ud[0] != 0)
                                                                            {
                                                                                goto L205384;
                                                                            }
                                                                            r[5].ud[0] = sx(world().menuHaveData);
                                                                            r[4].ud[0] = sx(world().menuItems);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[4].uw[0])));
                                                                            r[2].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[5].uw[0]));
                                                                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                                            r[4].ud[0] = sx(r[5].uw[0] + 0x10);
                                                                            r[5].ud[0] = sx(r[2].uw[0] + 0xe);
                                                                            if (call.callGuest(8, 0x22e4e0, 0x2047ec)) // MenuDataSwap
                                                                                return;
                                                                        L2047ec:
                                                                            r[5].ud[0] = sx(world().menuHaveData);
                                                                            r[4].ud[0] = sx(world().menuItems);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[4].uw[0])));
                                                                            r[2].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[5].uw[0]));
                                                                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                                            r[4].ud[0] = sx(r[5].uw[0] + 0x12);
                                                                            r[5].ud[0] = sx(r[2].uw[0] + 0xdc);
                                                                            if (call.callGuest(8, 0x22e4e0, 0x204818)) // MenuDataSwap
                                                                                return;
                                                                        L204818:
                                                                            goto L205384;
                                                                        }
                                                                        r[4] = r[16];
                                                                        if (call.callGuest(8, 0x231e90, 0x20482c)) // WhoIsWeaponEquip
                                                                            return;
                                                                    L20482c:
                                                                        r[4].ud[0] = sx(world().menuUserStatus);
                                                                        r[3].ud[0] = 0xaa8;
                                                                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                                                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                                        r[3].ud[0] = sx(r[2].uw[0] + 0x450c);
                                                                        r[17].ud[0] = sx(r[3].uw[0] + 0x9b0);
                                                                        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4ebc)));
                                                                        r[4] = r[17];
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[5].ud[0] = 0x1d9ec54;
                                                                        if (call.callGuest(8, 0x22e540, 0x20485c)) // MenuDataSwap
                                                                            return;
                                                                    L20485c:
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                                                                        DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                                                                        r[4].ud[0] = sx(world().menuHaveData);
                                                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
                                                                        r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
                                                                        if (r[1].ud[0] == 0)
                                                                            goto L205384;
                                                                        if (call.callGuest(8, 0x22e440, 0x204884)) // InitHaveData
                                                                            return;
                                                                    L204884:
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[4].ud[0] = 0x1d9ec54;
                                                                        if (call.callGuest(8, 0x22e470, 0x204894)) // InitHaveWep
                                                                            return;
                                                                    L204894:
                                                                        goto L205384;
                                                                    }
                                                                    r[2].ud[0] = sx(world().menuUserStatus);
                                                                    r[3].ud[0] = sx(r[2].uw[0] + 0x504);
                                                                    r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    r[2].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]));
                                                                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                                                                    r[17].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                    r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0])));
                                                                    r[4] = r[17];
                                                                    r[2].ud[0] = 0x1da0000;
                                                                    r[5].ud[0] = 0x1d9ed4c;
                                                                    if (call.callGuest(8, 0x22e5d0, 0x2048d0)) // MenuDataSwap
                                                                        return;
                                                                L2048d0:
                                                                    r[2].ud[0] = sx(world().menuHaveData);
                                                                    DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                                                                    DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[19].uw[0]);
                                                                    goto L205384;
                                                                }
                                                                if (call.callGuest(8, 0x22f550, 0x2048ec)) // PersonalBoardItemCancel
                                                                    return;
                                                            L2048ec:
                                                                goto L205384;
                                                            }
                                                            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                                                            r[3].ud[0] = sx(r[4].uw[0] << 1);
                                                            r[2].ud[0] = sx(world().menuItems);
                                                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                            r[16].ud[0] = sx(r[3].uw[0] + 0x2);
                                                            r[17].ud[0] = sx(r[3].uw[0] + 0x8);
                                                            r[2].ud[0] = sx(world().menuUserStatus);
                                                            r[20].ud[0] = sx(r[4].uw[0] << 2);
                                                            r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                                                            r[1].ud[0] = 0x10000;
                                                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                            r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x74ec)));
                                                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
                                                            r[1].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
                                                            if (r[1].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                                                                r[3].ud[0] = r[19].ud[0] << 48;
                                                                r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
                                                                if (r[2].ud[0] != r[3].ud[0])
                                                                {
                                                                    r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[4] = r[16];
                                                                        if (call.callGuest(8, 0x22e4e0, 0x204960)) // MenuDataSwap
                                                                            return;
                                                                    L204960:
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                                        if (sd(r[3].ud[0]) <= 0)
                                                                        {
                                                                            r[3] = {};
                                                                        }
                                                                        r[2].ud[0] = sx(world().menuUserStatus);
                                                                        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                                                                        r[1].ud[0] = 0x10000;
                                                                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                                        word(call, r[1].uw[0] - 0x74ec) = r[3].uw[0];
                                                                        r[2].ud[0] = sx(world().menuHaveData);
                                                                        DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                                                                        r[2].ud[0] = 1;
                                                                        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                        goto L205384;
                                                                    }
                                                                }
                                                            }
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                                                            r[4].ud[0] = r[19].ud[0] << 48;
                                                            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
                                                            if (r[2].ud[0] != r[4].ud[0])
                                                                goto L205384;
                                                            r[2].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                            if (r[2].ud[0] != 0)
                                                                goto L205384;
                                                            r[1].ud[0] = sd(r[6].ud[0]) < 9 ? 1 : 0;
                                                            if (r[1].ud[0] == 0)
                                                                goto L205384;
                                                            if (call.callGuest(8, 0x1d0e80, 0x2049d4)) // GetItemData
                                                                return;
                                                        L2049d4:
                                                            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                                                            if (r[3].ud[0] != 0)
                                                            {
                                                                r[2].ud[0] = 1;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    goto L204a60;
                                                                }
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[4] = r[16];
                                                                r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                                                if (call.callGuest(8, 0x22e4e0, 0x204a08)) // MenuDataSwap
                                                                    return;
                                                            L204a08:
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, count, call.ram, r[2].uw[0])));
                                                                if (sd(r[3].ud[0]) <= 0)
                                                                {
                                                                    r[3] = {};
                                                                }
                                                                r[2].ud[0] = sx(world().menuUserStatus);
                                                                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                                                                r[1].ud[0] = 0x10000;
                                                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                                                word(call, r[1].uw[0] - 0x74ec) = r[3].uw[0];
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                DC_FIELD(HaveItem, count, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                                                                r[2].ud[0] = 1;
                                                                half(call, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                            }
                                                            else
                                                            {
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                half(call, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                r[4].ud[0] = sx(world().menuHaveData);
                                                                if (call.callGuest(8, 0x22e440, 0x204a60)) // InitHaveData
                                                                    return;
                                                            }
                                                        L204a60:
                                                            r[4].ud[0] = sx(world().menuHaveData);
                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0])));
                                                            r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                                            if (r[1].ud[0] == 0)
                                                                goto L205384;
                                                            if (call.callGuest(8, 0x22e440, 0x204a7c)) // InitHaveData
                                                                return;
                                                        L204a7c:
                                                            goto L205384;
                                                        }
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x80;
                                                        if (call.callGuest(8, 0x12b870, 0x204a98)) // CGamePad::Down
                                                            return;
                                                    L204a98:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                            r[2].ud[0] = 1;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 3;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 4;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        if (r[3].ud[0] != 0)
                                                                        {
                                                                            goto L205384;
                                                                        }
                                                                        r[1].ud[0] = 0x1da0000;
                                                                        r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                        r[6].ud[0] = sx(world().menuItems);
                                                                        r[4].ud[0] = sx(r[6].uw[0] + 0xe);
                                                                        r[5].ud[0] = sx(r[6].uw[0] + 0xdc);
                                                                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                                                                        r[8].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                                                                        r[6].ud[0] = sx(r[8].uw[0] + 0x2);
                                                                        r[7].ud[0] = sx(r[8].uw[0] + 0x8);
                                                                        r[9].ud[0] = sx(world().menuUserStatus);
                                                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                                        r[3].ud[0] = sx(r[2].uw[0] + r[9].uw[0]);
                                                                        r[1].ud[0] = 0x10000;
                                                                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                                                        r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x74ec)));
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[8].uw[0] + 0x2)));
                                                                        if (sd(r[3].ud[0]) > 0)
                                                                        {
                                                                            r[8] = {};
                                                                            goto L204b94;
                                                                        L204b30:
                                                                            r[11].ud[0] = sx(r[8].uw[0] << 1);
                                                                            r[10].ud[0] = sx(r[4].uw[0] + r[11].uw[0]);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[10].uw[0])));
                                                                            if (sd(r[3].ud[0]) < 0)
                                                                            {
                                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                                                                                half(call, r[10].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                r[3].ud[0] = sx(r[5].uw[0] + r[11].uw[0]);
                                                                                half(call, r[3].uw[0]) = static_cast<uint16_t>(r[9].uw[0]);
                                                                                r[3].ud[0] = sx(world().menuUserStatus);
                                                                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                                r[1].ud[0] = 0x10000;
                                                                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                                                                word(call, r[1].uw[0] - 0x74ec) = 0;
                                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
                                                                                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                                                                half(call, r[7].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
                                                                                if (sd(r[3].ud[0]) <= 0)
                                                                                {
                                                                                    r[2].ud[0] = sx(0xffffffff);
                                                                                    half(call, r[6].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                                    goto L204bb8;
                                                                                }
                                                                            }
                                                                            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                                                                        L204b94:
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
                                                                            r[3].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                            if (r[3].ud[0] != 0)
                                                                            {
                                                                                if (call.checkpoint(32, 0x204b30))
                                                                                    return;
                                                                                goto L204b30;
                                                                            }
                                                                            r[3].ud[0] = sx(world().menuItems);
                                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[3].uw[0])));
                                                                            r[3].ud[0] = sd(r[8].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                            if (r[3].ud[0] != 0)
                                                                            {
                                                                                if (call.checkpoint(32, 0x204b30))
                                                                                    return;
                                                                                goto L204b30;
                                                                            }
                                                                        }
                                                                    L204bb8:
                                                                        r[2].ud[0] = sx(world().menuUserStatus);
                                                                        r[2].ud[0] = sx(DC_FIELD(CDngStatusData, stockFull, call.ram, r[2].uw[0]));
                                                                        if (r[2].ud[0] != 0)
                                                                        {
                                                                            if (call.callGuest(8, 0x22e710, 0x204bd0)) // DeleteMenuTrushMark
                                                                                return;
                                                                        L204bd0:
                                                                            r[2].ud[0] = sx(world().menuUserStatus);
                                                                            r[4].ud[0] = sx(r[2].uw[0] + 0x4360);
                                                                            if (call.callGuest(8, 0x22e660, 0x204be0)) // SetMenuTrushMark
                                                                                return;
                                                                        }
                                                                    L204be0:
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x204bec)) // ComMenuSePlay
                                                                            return;
                                                                    L204bec:
                                                                        goto L205384;
                                                                    }
                                                                }
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                            r[2].ud[0] = 2;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != 0)
                                                                {
                                                                    goto L205384;
                                                                }
                                                                r[4].ud[0] = sx(world().menuItems);
                                                                if (call.callGuest(8, 0x231a40, 0x204c24)) // SeitonItemBoard
                                                                    return;
                                                            L204c24:
                                                                r[3].ud[0] = sx(world().menuUserStatus);
                                                                r[2].ud[0] = sx(DC_FIELD(CDngStatusData, stockFull, call.ram, r[3].uw[0]));
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = sx(r[3].uw[0] + 0x4360);
                                                                    if (call.callGuest(8, 0x22e660, 0x204c40)) // SetMenuTrushMark
                                                                        return;
                                                                }
                                                            L204c40:
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x204c4c)) // ComMenuSePlay
                                                                    return;
                                                            L204c4c:
                                                                goto L205384;
                                                            }
                                                            r[2].ud[0] = sx(world().menuUserStatus);
                                                            r[4].ud[0] = sx(r[2].uw[0] + 0x504);
                                                            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                                            if (call.callGuest(8, 0x231d90, 0x204c68)) // SeitonAttachBoard
                                                                return;
                                                        L204c68:
                                                            r[4].ud[0] = 1;
                                                            if (call.callGuest(8, 0x22cef0, 0x204c74)) // ComMenuSePlay
                                                                return;
                                                        L204c74:
                                                            goto L205384;
                                                        }
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x10;
                                                        if (call.callGuest(8, 0x12b870, 0x204c90)) // CGamePad::Down
                                                            return;
                                                    L204c90:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                            word(call, call.sp() + 0xf0) = r[2].uw[0];
                                                            r[4].ud[0] = sx(world().menuItems);
                                                            r[16].ud[0] = sx(r[4].uw[0] + 0xe);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                                                            r[2].ud[0] = 4;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != 0)
                                                                {
                                                                    goto L205384;
                                                                }
                                                                r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
                                                                r[23].ud[0] = sx(r[2].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[4].uw[0] + r[23].uw[0]);
                                                                r[17].ud[0] = sx(r[2].uw[0] + 0x2);
                                                                r[18].ud[0] = sx(r[2].uw[0] + 0x8);
                                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
                                                                r[1].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d00)) // ComMenuSePlay
                                                                        return;
                                                                L204d00:
                                                                    goto L205384;
                                                                }
                                                                if (call.callGuest(8, 0x1d0e80, 0x204d10)) // GetItemData
                                                                    return;
                                                            L204d10:
                                                                r[20] = r[2];
                                                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                                                                r[4].ud[0] = 2;
                                                                if (r[2].ud[0] == r[4].ud[0])
                                                                {
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d2c)) // ComMenuSePlay
                                                                        return;
                                                                L204d2c:
                                                                    goto L205384;
                                                                }
                                                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x2380f0, 0x204d48)) // CMenuIconAutoGet::IsSameItem
                                                                    return;
                                                            L204d48:
                                                                r[19] = r[2];
                                                                if (sd(r[19].ud[0]) > 0)
                                                                {
                                                                    r[4].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d60)) // ComMenuSePlay
                                                                        return;
                                                                L204d60:
                                                                    goto L205384;
                                                                }
                                                                r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x10));
                                                                r[2].ud[0] = 1;
                                                                if (r[3].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204d84)) // ComMenuSePlay
                                                                        return;
                                                                L204d84:
                                                                    goto L205384;
                                                                }
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x238180, 0x204d9c)) // CMenuIconAutoGet::GetSpace
                                                                    return;
                                                            L204d9c:
                                                                r[30] = r[2];
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                r[6].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                                                                r[1].ud[0] = sd(r[6].ud[0]) < 9 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    if (sd(r[30].ud[0]) >= 0)
                                                                        goto L204dd0;
                                                                }
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204dc8)) // ComMenuSePlay
                                                                    return;
                                                            L204dc8:
                                                                goto L205384;
                                                            L204dd0:
                                                                r[2].ud[0] = sx(world().menuHaveData);
                                                                r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                                                r[2].ud[0] = sd(r[21].ud[0]) < 132 ? 1 : 0;
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                    if (r[21].ud[0] == r[2].ud[0])
                                                                    {
                                                                        r[2].ud[0] = 8;
                                                                        if (r[6].ud[0] == r[2].ud[0])
                                                                        {
                                                                            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                                                                            half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                                            DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(0);
                                                                            r[4].ud[0] = 1;
                                                                            if (call.callGuest(8, 0x22cef0, 0x204e18)) // ComMenuSePlay
                                                                                return;
                                                                        L204e18:
                                                                            goto L205384;
                                                                        }
                                                                    }
                                                                }
                                                                r[2] = {};
                                                                r[19] = {};
                                                                goto L204f7c;
                                                            L204e30:
                                                                r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                r[3].ud[0] = sd(r[20].ud[0]) < 132 ? 1 : 0;
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    r[3].ud[0] = sx(r[19].uw[0] << 1);
                                                                    r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                                                                    if (r[20].ud[0] != r[3].ud[0])
                                                                        goto L204f78;
                                                                }
                                                                r[1].ud[0] = sd(r[20].ud[0]) < 132 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[3].ud[0] = sx(r[19].uw[0] << 1);
                                                                    r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
                                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                                                                    if (r[21].ud[0] != r[3].ud[0])
                                                                        goto L204f78;
                                                                }
                                                                r[2].ud[0] = 5;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x204e84; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[3].ud[0] = call.ctx->lo;
                                                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                r[2].ud[0] = sx(r[2].uw[0] << 3);
                                                                f[0] = r[2].uw[0];
                                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                                r[1].ud[0] = 0x1da0000;
                                                                f[0] = itemMenuMode(call.ram).boardListY;
                                                                f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                                                                if (call.callGuest(8, 0x1110b0, 0x204eb8)) // fptosi
                                                                    return;
                                                            L204eb8:
                                                                r[3].ud[0] = sd(r[2].ud[0]) < 120 ? 1 : 0;
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    r[1].ud[0] = sd(r[2].ud[0]) < 281 ? 1 : 0;
                                                                    if (r[1].ud[0] != 0)
                                                                    {
                                                                        r[3].ud[0] = 5;
                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
                                                                        r[4].ud[0] = call.ctx->hi;
                                                                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                                                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                                                        r[3].ud[0] = sx(r[3].uw[0] << 3);
                                                                        r[4].ud[0] = sx(r[3].uw[0] + 0x168);
                                                                        r[3].ud[0] = sx(r[23].uw[0] + r[22].uw[0]);
                                                                        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xdc)));
                                                                        if (sd(r[20].ud[0]) < 0)
                                                                        {
                                                                            r[20] = r[21];
                                                                        }
                                                                        f[0] = r[4].uw[0];
                                                                        f[12] = bozo::ps2f::fromInt(f[0]);
                                                                        f[0] = r[2].uw[0];
                                                                        f[13] = bozo::ps2f::fromInt(f[0]);
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[4].ud[0] = 0x1d9ed80;
                                                                        r[5] = r[30];
                                                                        r[6].ud[0] = sx(word(call, call.sp() + 0xf0));
                                                                        r[7] = r[20];
                                                                        if (call.callGuest(8, 0x238360, 0x204f3c)) // CMenuIconAutoGet::IconMoveTarSet
                                                                            return;
                                                                    L204f3c:
                                                                        goto L204f5c;
                                                                    }
                                                                }
                                                                if (sd(r[20].ud[0]) <= 0)
                                                                {
                                                                    half(call, r[17].uw[0]) = static_cast<uint16_t>(r[21].uw[0]);
                                                                }
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                            L204f5c:
                                                                r[3].ud[0] = sx(0xffffffff);
                                                                r[2].ud[0] = sx(r[19].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                                                                half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[2].ud[0] = 1;
                                                                goto L204f90;
                                                            L204f78:
                                                                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                                            L204f7c:
                                                                r[22].ud[0] = sx(world().menuItems);
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[22].uw[0])));
                                                                r[3].ud[0] = sd(r[19].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                if (r[3].ud[0] != 0)
                                                                {
                                                                    if (call.checkpoint(32, 0x204e30))
                                                                        return;
                                                                    goto L204e30;
                                                                }
                                                            L204f90:
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[3].ud[0] = sx(world().menuHaveData);
                                                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                                                                    if (sd(r[4].ud[0]) > 0)
                                                                    {
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
                                                                        if (r[4].ud[0] == r[3].ud[0])
                                                                        {
                                                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                                                                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                            half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                                                            r[2].ud[0] = sx(world().menuHaveData);
                                                                            DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(0);
                                                                            r[2].ud[0] = 1;
                                                                        }
                                                                    }
                                                                }
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 1;
                                                                    if (call.callGuest(8, 0x22cef0, 0x204fe0)) // ComMenuSePlay
                                                                        return;
                                                                L204fe0:
                                                                    goto L205384;
                                                                }
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x204ff4)) // ComMenuSePlay
                                                                    return;
                                                            L204ff4:
                                                                goto L205384;
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = sx(itemMenuMode(call.ram).boardPage);
                                                            r[4].ud[0] = 2;
                                                            if (r[2].ud[0] == r[4].ud[0])
                                                            {
                                                                if (call.callGuest(8, 0x22cef0, 0x205018)) // ComMenuSePlay
                                                                    return;
                                                            L205018:
                                                                goto L205384;
                                                            }
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                            r[2].ud[0] = 1;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != r[4].ud[0])
                                                                    goto L205050;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x205048)) // ComMenuSePlay
                                                                return;
                                                        L205048:
                                                            goto L205384;
                                                        L205050:
                                                            r[2].ud[0] = 0x1da0000;
                                                            r[4].ud[0] = 0x1d9ed80;
                                                            if (call.callGuest(8, 0x238180, 0x205060)) // CMenuIconAutoGet::GetSpace
                                                                return;
                                                        L205060:
                                                            r[30] = r[2];
                                                            if (sd(r[30].ud[0]) >= 0)
                                                            {
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                if (call.callGuest(8, 0x2380b0, 0x20507c)) // CMenuIconAutoGet::IsMoveIcon
                                                                    return;
                                                            L20507c:
                                                                if (r[2].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x205090)) // ComMenuSePlay
                                                                        return;
                                                                L205090:
                                                                    goto L205384;
                                                                }
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[17].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                                                                r[5] = r[17];
                                                                if (call.callGuest(8, 0x2314e0, 0x2050b4)) // SearchBoardNowPosItemExist
                                                                    return;
                                                            L2050b4:
                                                                r[18] = r[2];
                                                                r[1].ud[0] = sd(r[18].ud[0]) < 132 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[4].ud[0] = 2;
                                                                    if (call.callGuest(8, 0x22cef0, 0x2050d0)) // ComMenuSePlay
                                                                        return;
                                                                L2050d0:
                                                                    goto L205384;
                                                                }
                                                                r[4] = r[18];
                                                                if (call.callGuest(8, 0x1d0e80, 0x2050e4)) // GetItemData
                                                                    return;
                                                            L2050e4:
                                                                word(call, call.sp() + 0x10c) = r[2].uw[0];
                                                                r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                                                                r[2].ud[0] = 2;
                                                                if (r[3].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[4] = r[2];
                                                                    if (call.callGuest(8, 0x22cef0, 0x205104)) // ComMenuSePlay
                                                                        return;
                                                                L205104:
                                                                    goto L205384;
                                                                }
                                                                r[3].ud[0] = sx(world().menuItems);
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                                                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xdc)));
                                                                word(call, call.sp() + 0x110) = r[2].uw[0];
                                                                r[22] = {};
                                                                r[20].ud[0] = sx(0xffffffff);
                                                                r[19] = {};
                                                                goto L2051d8;
                                                            L20513c:
                                                                r[2].ud[0] = sx(world().menuItems);
                                                                r[23].ud[0] = sx(r[19].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                                                                r[21].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
                                                                r[2].ud[0] = 0x1da0000;
                                                                r[4].ud[0] = 0x1d9ed80;
                                                                r[5] = r[19];
                                                                r[6] = r[21];
                                                                if (call.callGuest(8, 0x238130, 0x205164)) // CMenuIconAutoGet::GetMoveIconGole
                                                                    return;
                                                            L205164:
                                                                r[3].ud[0] = sx(word(call, call.sp() + 0x10c));
                                                                r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x10));
                                                                if (r[6].ud[0] == 0)
                                                                {
                                                                    if (r[21].ud[0] == r[18].ud[0])
                                                                    {
                                                                        r[3].ud[0] = sx(world().menuItems);
                                                                        r[3].ud[0] = sx(r[23].uw[0] + r[3].uw[0]);
                                                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
                                                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                        r[2].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                                                                        if (r[2].ud[0] != 0)
                                                                            goto L2051b0;
                                                                    }
                                                                }
                                                                r[2].ud[0] = 1;
                                                                if (r[6].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = sd(r[21].ud[0]) < 132 ? 1 : 0;
                                                                    if (r[1].ud[0] != 0)
                                                                    {
                                                                    L2051b0:
                                                                        r[22].ud[0] = 1;
                                                                        goto L2051e4;
                                                                    }
                                                                }
                                                                r[1].ud[0] = sd(r[21].ud[0]) < 132 ? 1 : 0;
                                                                if (r[1].ud[0] != 0)
                                                                {
                                                                    r[20] = r[19];
                                                                }
                                                                else
                                                                {
                                                                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                                                                L2051d8:
                                                                    r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
                                                                    if (r[2].ud[0] != 0)
                                                                    {
                                                                        if (call.checkpoint(32, 0x20513c))
                                                                            return;
                                                                        goto L20513c;
                                                                    }
                                                                }
                                                            L2051e4:
                                                                if (r[22].ud[0] == 0)
                                                                {
                                                                    if (sd(r[20].ud[0]) < 0)
                                                                        goto L205354;
                                                                }
                                                                r[21] = {};
                                                                if (r[22].ud[0] == 0)
                                                                    goto L20524c;
                                                                r[21] = r[19];
                                                                r[4] = r[18];
                                                                if (call.callGuest(8, 0x1d0e80, 0x205210)) // GetItemData
                                                                    return;
                                                            L205210:
                                                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                                                                r[6].ud[0] = 1;
                                                                if (r[2].ud[0] == r[6].ud[0])
                                                                {
                                                                    r[3].ud[0] = sx(world().menuItems);
                                                                    r[2].ud[0] = sx(r[19].uw[0] << 1);
                                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x8)));
                                                                    if (r[2].ud[0] == r[6].ud[0])
                                                                    {
                                                                        r[4].ud[0] = 2;
                                                                        if (call.callGuest(8, 0x22cef0, 0x205244)) // ComMenuSePlay
                                                                            return;
                                                                    L205244:
                                                                        goto L205384;
                                                                    L20524c:
                                                                        if (sd(r[20].ud[0]) >= 0)
                                                                        {
                                                                            r[21] = r[20];
                                                                        }
                                                                    }
                                                                }
                                                                r[2].ud[0] = 5;
                                                                bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    call.ctx->pc = 0x205268; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                                                }
                                                                r[3].ud[0] = call.ctx->lo;
                                                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                r[2].ud[0] = sx(r[2].uw[0] << 3);
                                                                f[0] = r[2].uw[0];
                                                                f[1] = bozo::ps2f::fromInt(f[0]);
                                                                r[1].ud[0] = 0x1da0000;
                                                                f[0] = itemMenuMode(call.ram).boardListY;
                                                                f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                                                                if (call.callGuest(8, 0x1110b0, 0x20529c)) // fptosi
                                                                    return;
                                                            L20529c:
                                                                r[3].ud[0] = sd(r[2].ud[0]) < 120 ? 1 : 0;
                                                                if (r[3].ud[0] == 0)
                                                                {
                                                                    r[1].ud[0] = sd(r[2].ud[0]) < 281 ? 1 : 0;
                                                                    if (r[1].ud[0] != 0)
                                                                    {
                                                                        r[3].ud[0] = 5;
                                                                        bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
                                                                        r[4].ud[0] = call.ctx->hi;
                                                                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                                                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                                                        r[3].ud[0] = sx(r[3].uw[0] << 3);
                                                                        r[3].ud[0] = sx(r[3].uw[0] + 0x176);
                                                                        f[0] = r[3].uw[0];
                                                                        f[12] = bozo::ps2f::fromInt(f[0]);
                                                                        f[0] = r[2].uw[0];
                                                                        f[13] = bozo::ps2f::fromInt(f[0]);
                                                                        r[2].ud[0] = 0x1da0000;
                                                                        r[4].ud[0] = 0x1d9ed80;
                                                                        r[5] = r[30];
                                                                        r[6] = r[21];
                                                                        r[7] = r[18];
                                                                        r[8].ud[0] = sx(word(call, call.sp() + 0x110));
                                                                        if (call.callGuest(8, 0x238360, 0x205310)) // CMenuIconAutoGet::IconMoveTarSet
                                                                            return;
                                                                    L205310:
                                                                        goto L205330;
                                                                    }
                                                                }
                                                                r[3].ud[0] = sx(world().menuItems);
                                                                r[2].ud[0] = sx(r[21].uw[0] << 1);
                                                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
                                                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                                half(call, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
                                                            L205330:
                                                                r[3].ud[0] = sx(0xffffffff);
                                                                r[2].ud[0] = sx(r[17].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                                                                half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x20534c)) // ComMenuSePlay
                                                                    return;
                                                            L20534c:
                                                                goto L205384;
                                                            L205354:
                                                                r[4].ud[0] = 2;
                                                                if (call.callGuest(8, 0x22cef0, 0x205360)) // ComMenuSePlay
                                                                    return;
                                                            L205360:
                                                                goto L205384;
                                                            L205368:
                                                                if (call.callGuest(8, 0x22b240, 0x205370)) // DebugItemGetKey
                                                                    return;
                                                            L205370:
                                                                r[3].ud[0] = sx(0xffffffff);
                                                                if (r[2].ud[0] == r[3].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    itemMenuMode(call.ram).step = static_cast<uint16_t>(0);
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L205384:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L2053d4;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L2053d4;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
        r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L2053d4;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
        r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
        if (r[2].ud[0] != r[3].ud[0])
        {
        L2053d4:
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x2053e0)) // ComMenuSePlay
                return;
        }
    L2053e0:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf;
        if (call.callGuest(8, 0x12b870, 0x2053f4)) // CGamePad::Down
            return;
    L2053f4:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x205430)) // ComMenuSePlay
                        return;
                }
            }
        }
    L205430:
        r[2].ud[0] = 0x1da0000;
        r[16].ud[0] = 0x1d9ec10;
        r[17].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
        r[18].ud[0] = sx(0xffffffff);
        word(call, call.sp() + 0x218) = r[18].uw[0];
        word(call, call.sp() + 0x21c) = r[18].uw[0];
        r[2].ud[0] = sx(world().menuHaveData);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x1d0dd0, 0x205458)) // GetCommonItemInfo
            return;
    L205458:
        if (r[2].ud[0] == 0)
            goto L205460;
    L205460:
        r[2].ud[0] = sx(world().menuHaveData);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
        r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x5a;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).attachMsgItem));
                if (call.callGuest(8, 0x22a840, 0x205490)) // GetWeaponMsgNo2
                    return;
            L205490:
                word(call, call.sp() + 0x21c) = r[2].uw[0];
            }
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1d9ed4c;
            if (call.callGuest(8, 0x2260b0, 0x2054a4)) // GetAttachVolumeForMsg
                return;
        L2054a4:
            word(call, call.sp() + 0x218) = r[2].uw[0];
        }
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2934e0;
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        lq(call.ram, r[2].uw[0], &r[4]);
        r[3].ud[0] = itemModeMes(call.ram).mode45Mes;
        f[2] = itemModeMes(call.ram).mode6Mes;
        sq(call.ram, r[5].uw[0], &r[4]);
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[5].uw[0] + 0x18) = f[2];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + call.sp());
        r[19].ud[0] = sx(word(call, r[2].uw[0] + 0x1d0));
        r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[2].ud[0] = 0x29dab0;
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            switch (r[2].uw[0]) // the jump table at 0x29DAB0
            {
            case 0x205504: goto L205504;
            case 0x20552c: goto L20552c;
            case 0x20553c: goto L20553c;
            case 0x2057ec: goto L2057ec;
            case 0x205684: goto L205684;
            case 0x205554: goto L205554;
            default: break;
            }
            call.tailCall(r[2].uw[0]); // not a case of the table: dispatched (bozo_call_indirect)
            return;
        L205504:
            r[3].ud[0] = sx(r[17].uw[0] << 1);
            r[2].ud[0] = sx(world().menuItems);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
            r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                goto L2057ec;
            L20552c:
                r[1].ud[0] = 0x1da0000;
                r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
                goto L2057ec;
            L20553c:
                r[4].ud[0] = sx(call.sp() + 0x21c);
                r[5].ud[0] = sx(call.sp() + 0x218);
                if (call.callGuest(8, 0x1f3e70, 0x20554c)) // GetNowEquipWeaponDataForMsg
                    return;
            L20554c:
                goto L2057ec;
            L205554:
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L2057ec;
                        }
                        r[4].ud[0] = sx(world().menuItems);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[4].uw[0])));
                        r[1].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xe)));
                        r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                            goto L2057ec;
                        r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                        goto L2057ec;
                    }
                    r[3] = {};
                    goto L205610;
                L2055c8:
                    r[4].ud[0] = sx(world().menuUserStatus);
                    r[2].ud[0] = 0xaa8;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
                    r[16].ud[0] = sx(r[4].uw[0] + 0x9b0);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4ebc)));
                    r[2].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x22a840, 0x2055f8)) // GetWeaponMsgNo2
                            return;
                    L2055f8:
                        r[19].ud[0] = sx(r[2].uw[0] + 0x1f4);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
                        word(call, call.sp() + 0x218) = r[2].uw[0];
                        goto L2057ec;
                    }
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L205610:
                    r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x2055c8))
                            return;
                        goto L2055c8;
                    }
                    goto L2057ec;
                }
                r[2].ud[0] = sx(world().menuUserStatus);
                r[3].ud[0] = sx(r[2].uw[0] + 0x504);
                r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                r[2].ud[0] = sx(r[17].uw[0] << 5);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[16].ud[0] = sx(r[2].uw[0] + 0x500);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x500)));
                r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                    r[2].ud[0] = 0x5a;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
                        if (call.callGuest(8, 0x22a840, 0x205668)) // GetWeaponMsgNo2
                            return;
                    L205668:
                        word(call, call.sp() + 0x21c) = r[2].uw[0];
                    }
                    r[4] = r[16];
                    if (call.callGuest(8, 0x2260b0, 0x205678)) // GetAttachVolumeForMsg
                        return;
                L205678:
                    word(call, call.sp() + 0x218) = r[2].uw[0];
                    goto L2057ec;
                L205684:
                    r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
                    r[4].ud[0] = 2;
                    if (r[2].ud[0] == r[4].ud[0])
                        goto L2057d4;
                    r[3].ud[0] = 1;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        goto L2057ec;
                    }
                    r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
                    if (r[2].ud[0] == r[4].ud[0])
                        goto L205774;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        if (r[2].ud[0] != 0)
                        {
                            goto L2057ec;
                        }
                        r[3].ud[0] = sx(r[17].uw[0] << 1);
                        r[2].ud[0] = sx(world().menuItems);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xe)));
                        r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                            goto L2057ec;
                        r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                        goto L2057ec;
                    }
                    r[5].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x205708; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[3].ud[0] = call.ctx->lo;
                    r[4].ud[0] = sx(world().menuUserStatus);
                    r[2].ud[0] = 0xaa8;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = sx(r[3].uw[0] << 5);
                    r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                    r[16].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                    r[2].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x22a840, 0x205760)) // GetWeaponMsgNo2
                            return;
                    L205760:
                        r[19].ud[0] = sx(r[2].uw[0] + 0x1f4);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
                        word(call, call.sp() + 0x218) = r[2].uw[0];
                        goto L2057ec;
                    L205774:
                        r[1].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                        r[3].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x28));
                        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
                        r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[19].ud[0] = sx(r[3].uw[0] + 0x1f4);
                            r[4] = r[16];
                            if (call.callGuest(8, 0x2260b0, 0x2057a8)) // GetAttachVolumeForMsg
                                return;
                        L2057a8:
                            word(call, call.sp() + 0x218) = r[2].uw[0];
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[16].uw[0])));
                            r[2].ud[0] = 0x5a;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, r[16].uw[0])));
                                if (call.callGuest(8, 0x22a840, 0x2057c8)) // GetWeaponMsgNo2
                                    return;
                            L2057c8:
                                word(call, call.sp() + 0x21c) = r[2].uw[0];
                                goto L2057ec;
                            L2057d4:
                                r[2].ud[0] = sx(world().menuHaveData);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[19].ud[0] = 0xbe;
                                }
                            }
                        }
                    }
                }
            }
        }
    L2057ec:
        if (sd(r[19].ud[0]) < 0)
        {
            r[19] = {};
        }
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).step));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3] = {};
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
            if (r[2].ud[0] != r[19].ud[0])
            {
                r[3].ud[0] = 1;
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes2(call.ram).textVar0);
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = sx(commonMenuMes2(call.ram).number);
            r[6].ud[0] = sx(word(call, call.sp() + 0x21c));
            if (sd(r[6].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[6].uw[0] + 0x64);
                if (r[4].ud[0] != r[2].ud[0])
                    goto L205874;
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0x218));
            if (sd(r[2].ud[0]) >= 0)
            {
                if (r[5].ud[0] != r[2].ud[0])
                    goto L205874;
            }
            if (sd(r[18].ud[0]) >= 0)
            {
                r[2].ud[0] = sx(r[18].uw[0] + 0x32);
                if (r[4].ud[0] != r[2].ud[0])
                {
                L205874:
                    r[3].ud[0] = 1;
                }
            }
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).numberSigned = r[2].uw[0];
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).numberZero = 0;
                r[2].ud[0] = sx(word(call, call.sp() + 0x218));
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).number = r[2].uw[0];
                if (sd(r[6].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[6].uw[0] + 0x64);
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes2(call.ram).textVar0 = r[2].uw[0];
                }
                if (sd(r[18].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx(r[18].uw[0] + 0x32);
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes2(call.ram).textVar0 = r[2].uw[0];
                }
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).mesId = r[2].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                r[5] = r[19];
                if (call.callGuest(8, 0x150550, 0x2058e8)) // ClsMes::MakeMesWin
                    return;
            }
        }
    L2058e8:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29da90;
                r[2].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                {
                    const uint32_t target = r[2].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x205928: goto L205928;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L205928:
                r[2].ud[0] = 0x290000;
                r[4].ud[0] = 0x293500;
                r[3].ud[0] = sx(call.sp() + 0x200);
                r[2].ud[0] = dword(call, r[4].uw[0]);
                f[0] = itemModeHelpMes(call.ram).mode45Mes;
                dword(call, r[3].uw[0]) = r[2].ud[0];
                word(call, r[3].uw[0] + 0x8) = f[0];
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(atoraNameMes(call.ram).mesId);
                r[2].ud[0] = sx(r[5].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x200)));
                if (r[3].ud[0] != r[5].ud[0])
                {
                    r[2].ud[0] = 0x1da0000;
                    r[4].ud[0] = 0x1da52d0;
                    if (call.callGuest(8, 0x150550, 0x205970)) // ClsMes::MakeMesWin
                        return;
                }
            }
        }
    L205970:
        r[2].ud[0] = 1;
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x220, saves);
    }
    DC_RESUMES(0x202f10, 0x202f6c, 0x202f88, 0x202fb0, 0x202fe0, 0x203004, 0x203058, 0x203088, 0x2030b0, 0x20309c,
               0x2030e0, 0x203124, 0x2035e8, 0x203154, 0x203168, 0x2031d0, 0x20324c, 0x205368, 0x20339c, 0x203160,
               0x203174, 0x2031dc, 0x2031f8, 0x203240, 0x2032e0, 0x203314, 0x203324, 0x203394, 0x2033b0, 0x2033f0,
               0x203404, 0x203444, 0x203474, 0x203538, 0x203548, 0x20356c, 0x203578, 0x20358c, 0x2035a8, 0x2035c4,
               0x2035e0, 0x203618, 0x203630, 0x203620, 0x203628, 0x203638, 0x203770, 0x203790, 0x2037c0, 0x203af0,
               0x203f70, 0x204234, 0x204248, 0x204608, 0x2037f8, 0x203810, 0x203824, 0x20385c, 0x203884, 0x2039b8,
               0x2039f8, 0x203a6c, 0x203ae8, 0x203b04, 0x203b28, 0x203b50, 0x203b9c, 0x203bb4, 0x203c34, 0x203c70,
               0x203d8c, 0x203dc8, 0x203e00, 0x203e48, 0x203e90, 0x203ed8, 0x203f28, 0x203f38, 0x203f5c, 0x203f68,
               0x203fcc, 0x20400c, 0x204024, 0x204048, 0x204068, 0x20407c, 0x2040b0, 0x2040dc, 0x204100, 0x20413c,
               0x204174, 0x2041b4, 0x2041f4, 0x20420c, 0x204218, 0x20422c, 0x204240, 0x204288, 0x204298, 0x2042b8,
               0x2042c4, 0x2042d8, 0x204380, 0x204394, 0x2043d4, 0x2043e4, 0x2043f4, 0x204400, 0x2044b4, 0x2044c4,
               0x2044e8, 0x204544, 0x20455c, 0x204568, 0x20459c, 0x2045d0, 0x2045ec, 0x204600, 0x204620, 0x204650,
               0x204664, 0x204680, 0x204694, 0x2046b8, 0x2046f8, 0x204704, 0x204730, 0x204744, 0x204798, 0x2047ec,
               0x204818, 0x20482c, 0x20485c, 0x204884, 0x204894, 0x2048d0, 0x2048ec, 0x204960, 0x2049d4, 0x204a08,
               0x204a60, 0x204a7c, 0x204a98, 0x204b30, 0x204bd0, 0x204be0, 0x204bec, 0x204c24, 0x204c40, 0x204c4c,
               0x204c68, 0x204c74, 0x204c90, 0x204d00, 0x204d10, 0x204d2c, 0x204d48, 0x204d60, 0x204d84, 0x204d9c,
               0x204dc8, 0x204e18, 0x204eb8, 0x204f3c, 0x204e30, 0x204fe0, 0x204ff4, 0x205018, 0x205048, 0x205060,
               0x20507c, 0x205090, 0x2050b4, 0x2050d0, 0x2050e4, 0x205104, 0x205164, 0x20513c, 0x205210, 0x205244,
               0x20529c, 0x205310, 0x20534c, 0x205360, 0x205370, 0x2053e0, 0x2053f4, 0x205430, 0x205458, 0x205490,
               0x2054a4, 0x20554c, 0x2055f8, 0x2055c8, 0x205668, 0x205678, 0x205760, 0x2057a8, 0x2057c8, 0x2058e8,
               0x205928, 0x205970);

    // void ItemMenuModeDraw(): the item menu drawn by its mode.
    DC_ROUTINE(0x2059b0, "ItemMenuModeDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2059e0: goto L2059e0;
        case 0x2059fc: goto L2059fc;
        case 0x205a30: goto L205a30;
        case 0x205a44: goto L205a44;
        case 0x205a64: goto L205a64;
        case 0x205a78: goto L205a78;
        case 0x205a94: goto L205a94;
        case 0x205a9c: goto L205a9c;
        case 0x205aac: goto L205aac;
        case 0x205abc: goto L205abc;
        case 0x205ad8: goto L205ad8;
        case 0x205ae4: goto L205ae4;
        case 0x205b20: goto L205b20;
        case 0x205b48: goto L205b48;
        case 0x205b6c: goto L205b6c;
        case 0x205b8c: goto L205b8c;
        case 0x205bd8: goto L205bd8;
        case 0x205c14: goto L205c14;
        case 0x205c24: goto L205c24;
        case 0x205c30: goto L205c30;
        case 0x205c4c: goto L205c4c;
        case 0x205e30: goto L205e30;
        case 0x205f40: goto L205f40;
        case 0x205f4c: goto L205f4c;
        case 0x205f78: goto L205f78;
        case 0x205f88: goto L205f88;
        case 0x205f9c: goto L205f9c;
        case 0x205fb8: goto L205fb8;
        case 0x20608c: goto L20608c;
        case 0x2060ac: goto L2060ac;
        case 0x2060bc: goto L2060bc;
        case 0x206134: goto L206134;
        case 0x2061a4: goto L2061a4;
        case 0x2061e8: goto L2061e8;
        case 0x206218: goto L206218;
        case 0x206228: goto L206228;
        case 0x206234: goto L206234;
        case 0x206240: goto L206240;
        case 0x206274: goto L206274;
        case 0x206280: goto L206280;
        case 0x20629c: goto L20629c;
        case 0x2062a8: goto L2062a8;
        case 0x2062bc: goto L2062bc;
        case 0x206308: goto L206308;
        case 0x206320: goto L206320;
        case 0x206374: goto L206374;
        case 0x206384: goto L206384;
        case 0x206398: goto L206398;
        case 0x2063b0: goto L2063b0;
        default: break;
        }
        call.open(0xe0, saves);
        if (call.callGuest(8, 0x1f58a0, 0x2059e0)) // BtlMenuTexBlockEnter
            return;
    L2059e0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29da80;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x2059fc)) // CTextureManager::GetTexture
            return;
    L2059fc:
        w.statusTexture = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        r[1].ud[0] = r[4].ud[0] < 0x6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29db50;
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x205a30: goto L205a30;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L205a30:
            r[4].ud[0] = 0x3a;
            r[5].ud[0] = 0x4a;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x2068c0, 0x205a44)) // ActiveItemDraw
                return;
        L205a44:
            r[4].ud[0] = 0x154;
            r[5].ud[0] = 0x78;
            r[1].ud[0] = 0x1da0000;
            r[6].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
            r[7].ud[0] = 0x80;
            r[8] = {};
            if (call.callGuest(8, 0x22f7d0, 0x205a64)) // DrawPersonalBoard
                return;
        L205a64:
            r[4].ud[0] = 0x232;
            r[5].ud[0] = 0x10c;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x231060, 0x205a78)) // CommonTrushDraw
                return;
        L205a78:
            r[2].ud[0] = sx(world().menuUserStatus);
            r[6].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[2].uw[0]);
            r[4].ud[0] = 0x163;
            r[5].ud[0] = 0x120;
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x231360, 0x205a94)) // CommonMoneyBoardDraw
                return;
        L205a94:
            if (call.callGuest(8, 0x202120, 0x205a9c)) // DrawTrushItem
                return;
        L205a9c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1d9ed80;
            if (call.callGuest(8, 0x2381d0, 0x205aac)) // CMenuIconAutoGet::IconAutoMove
                return;
        L205aac:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1d9ed80;
            if (call.callGuest(8, 0x238390, 0x205abc)) // CMenuIconAutoGet::IconAutoMoveDraw
                return;
        L205abc:
            r[1].ud[0] = 0x1da0000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
            r[4].ud[0] = 0x3a;
            r[5].ud[0] = 0xb4;
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x206b40, 0x205ad8)) // ItemMenuCharaStatusDraw
                return;
        L205ad8:
            r[4].ud[0] = sx(world().battleMenuReadBlock);
            if (call.callGuest(8, 0x22d0e0, 0x205ae4)) // MenuTextureReload
                return;
        L205ae4:
            r[4].ud[0] = sx(0xffffffff);
            r[5] = r[4];
            r[6] = r[4];
            r[1].ud[0] = 0x1da0000;
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[1].ud[0] = r[7].ud[0] < 0x6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[3].ud[0] = 0x29db30;
                r[2].ud[0] = sx(r[7].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                {
                    const uint32_t target = r[2].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x205b20: goto L205b20;
                    case 0x205b48: goto L205b48;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L205b20:
                r[2].ud[0] = sx(world().menuUserStatus);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[4].ud[0] = 0x32;
                    r[5].ud[0] = 0x9c;
                    r[6].ud[0] = 0xe8;
                    goto L205b54;
                L205b48:
                    r[4].ud[0] = 0x146;
                    r[5].ud[0] = 0x2a;
                    r[6].ud[0] = 0xe6;
                }
            }
        L205b54:
            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[7].ud[0] = 0x80;
                if (call.callGuest(8, 0x1f9f10, 0x205b6c)) // DrawBtlMenuLRCursor
                    return;
            }
        }
    L205b6c:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(atoraNameMes(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x205b8c)) // MenuTextureReload
                return;
        L205b8c:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x293510;
            r[5].ud[0] = sx(call.sp() + 0x90);
            lq(call.ram, r[2].uw[0], &r[4]);
            r[3].ud[0] = itemHelpWinArgs(call.ram).lang45Arg;
            f[2] = itemHelpWinArgs(call.ram).lang6Arg;
            sq(call.ram, r[5].uw[0], &r[4]);
            dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
            word(call, r[5].uw[0] + 0x18) = f[2];
            r[2].ud[0] = sx(world().menuLanguage);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = 0x36;
            r[5].ud[0] = 0x154;
            f[12] = word(call, r[2].uw[0] + 0x90);
            f[13] = gpWord(call, -0x7cf8);
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x217a60, 0x205bd8)) // MenuHelpWinDraw
                return;
        L205bd8:
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).fitToText = 0;
            r[2].ud[0] = 0x4a;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).x = r[2].uw[0];
            r[2].ud[0] = 0x158;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).y = r[2].uw[0];
            r[2].ud[0] = 0x80;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).alpha = r[2].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            if (call.callGuest(8, 0x14dd90, 0x205c14)) // ClsMes::Step
                return;
        L205c14:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            if (call.callGuest(8, 0x153310, 0x205c24)) // ClsMes::DrawMesWin
                return;
        }
    L205c24:
        r[4].ud[0] = sx(world().battleMenuReadBlock);
        if (call.callGuest(8, 0x22d0e0, 0x205c30)) // MenuTextureReload
            return;
    L205c30:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).step));
        r[3].ud[0] = 5;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x22b5b0, 0x205c4c)) // DebugItemGetDraw
                return;
        }
    L205c4c:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x293530;
        r[6].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[3].uw[0], &r[5]);
        r[4].ud[0] = itemModePos(call.ram).mode45Pos;
        f[3] = itemModePos(call.ram).mode6Pos;
        sq(call.ram, r[6].uw[0], &r[5]);
        dword(call, r[6].uw[0] + 0x10) = r[4].ud[0];
        word(call, r[6].uw[0] + 0x18) = f[3];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(itemMenuMode(call.ram).boardCursor)));
        r[3].ud[0] = sx(r[4].uw[0] << 6);
        r[3].ud[0] = sx(r[3].uw[0] + 0x3e);
        half(call, call.sp() + 0xb0) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + 0x7e);
        half(call, call.sp() + 0xc6) = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[4].uw[0] + call.sp());
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xb0)));
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xb2)));
        r[4].ud[0] = 0x1da0000;
        r[18].ud[0] = 0x1d9ec10;
        r[4].ud[0] = 4;
        if (r[3].ud[0] != r[4].ud[0])
        {
        }
        else
        {
            r[5].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
            r[4].ud[0] = 2;
            if (r[5].ud[0] != r[4].ud[0])
            {
                r[4].ud[0] = 1;
                if (r[5].ud[0] != r[4].ud[0])
                {
                    goto L205d64;
                }
                r[7].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
                r[6].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
                r[5].ud[0] = call.ctx->hi;
                r[4].ud[0] = sx(r[5].uw[0] << 2);
                r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 3);
                r[16].ud[0] = sx(r[4].uw[0] + 0x148);
                r[5].ud[0] = sx(word(call, r[18].uw[0] + 0x18));
                r[4].ud[0] = sx(r[5].uw[0] << 2);
                r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                r[7].ud[0] = sx(r[7].uw[0] - r[4].uw[0]);
                bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
                if (r[6].ud[0] == 0)
                {
                    call.ctx->pc = 0x205d3c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[5].ud[0] = call.ctx->lo;
                r[4].ud[0] = sx(r[5].uw[0] << 2);
                r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 3);
                r[17].ud[0] = sx(r[4].uw[0] + 0x7c);
                goto L205d64;
            }
            r[16].ud[0] = 0x216;
            r[17].ud[0] = 0x110;
        }
    L205d64:
        r[23].ud[0] = 0x2a;
        r[19].ud[0] = 0x22;
        r[22].ud[0] = sx(r[16].uw[0] + 0x17);
        r[20].ud[0] = sx(r[17].uw[0] - 0x2);
        r[4].ud[0] = 1;
        if (r[3].ud[0] == r[4].ud[0])
        {
            r[19].ud[0] = 0x68;
            r[23] = r[19];
            r[22].ud[0] = sx(r[16].uw[0] + 0xe);
            r[20].ud[0] = sx(r[17].uw[0] - 0x26);
        }
        r[21] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x40)));
        r[4].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[4].ud[0] == 0)
        {
            r[21].ud[0] = 2;
        }
        else
        {
            r[4].ud[0] = 4;
            if (r[3].ud[0] != r[4].ud[0])
            {
                r[4].ud[0] = 5;
                if (r[3].ud[0] != r[4].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L205e68;
                    }
                    r[1].ud[0] = 0x1da0000;
                    r[5].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                    r[4].ud[0] = sx(r[5].uw[0] << 1);
                    r[3].ud[0] = sx(world().menuItems);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x2);
                    r[1].ud[0] = sd(r[5].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto L205e68;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                    r[3].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                        goto L205e68;
                    r[21].ud[0] = 1;
                    goto L205e68;
                }
            }
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
            if (call.callGuest(8, 0x2314e0, 0x205e30)) // SearchBoardNowPosItemExist
                return;
        L205e30:
            r[3].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[21].ud[0] = 1;
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(itemMenuMode(call.ram).boardPage);
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x40)));
                r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[21] = {};
                }
            }
        }
    L205e68:
        r[3].ud[0] = 0x290000;
        r[5].ud[0] = 0x293550;
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[0] = itemCursorOffsets(call.ram).offset2;
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        r[3].ud[0] = sx(r[21].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xd0)));
        r[16].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xd2)));
        r[17].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[21].uw[0] << 5);
        r[21].ud[0] = sx(r[3].uw[0] + 0x40);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.x;
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x40800000;
        f[2] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1d90000;
        world().sysCur.x = f[0];
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.y;
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1d90000;
        world().sysCur.y = f[0];
        r[16].ud[0] = 1;
        r[3].ud[0] = sd(r[21].ud[0]) < 128 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[16] = {};
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x40)));
        r[3].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).step));
            r[3].ud[0] = 6;
            if (r[5].ud[0] != r[3].ud[0])
            {
                if (call.callGuest(8, 0x2078e0, 0x205f40)) // ItemNaviCursor
                    return;
            L205f40:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x40)));
                if (call.callGuest(8, 0x1d0dd0, 0x205f4c)) // GetCommonItemInfo
                    return;
            L205f4c:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                            goto L205f78;
                    }
                    r[4].ud[0] = sx(world().menuTexture);
                    if (call.callGuest(8, 0x22d0e0, 0x205f78)) // MenuTextureReload
                        return;
                }
            L205f78:
                r[1].ud[0] = 0x1d90000;
                f[12] = world().sysCur.x;
                if (call.callGuest(8, 0x1110b0, 0x205f88)) // fptosi
                    return;
            L205f88:
                r[17] = r[2];
                r[1].ud[0] = 0x1d90000;
                f[12] = world().sysCur.y;
                if (call.callGuest(8, 0x1110b0, 0x205f9c)) // fptosi
                    return;
            L205f9c:
                r[4] = r[17];
                r[5] = r[2];
                r[6].ud[0] = 2;
                r[7].ud[0] = sx(0xfffffff4);
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x22e180, 0x205fb8)) // DrawMenuVibeItem
                    return;
            }
        }
    L205fb8:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).step));
        r[3].ud[0] = 6;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 3;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L206328;
                    }
                }
            }
            r[5] = {};
            r[2].ud[0] = 3;
            if (r[4].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[4].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[4].ud[0] != r[2].ud[0])
                    {
                        goto L206064;
                    }
                    r[5].ud[0] = 0x80;
                    goto L206064;
                }
                r[3].ud[0] = 0x80;
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(itemMenuMode(call.ram).stepFrames);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[5].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            }
            else
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(itemMenuMode(call.ram).stepFrames);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5].ud[0] = sx(r[2].uw[0] + 0x40);
            }
        L206064:
            if (sd(r[5].ud[0]) < 0)
            {
                r[5] = {};
            }
            r[1].ud[0] = sd(r[5].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[5].ud[0] = 0x80;
            }
            r[4].ud[0] = 0x40;
            if (call.callGuest(8, 0x22d2b0, 0x20608c)) // FrameImageDraw
                return;
        L20608c:
        }
        else
        {
            r[1].ud[0] = 0x1da0000;
            r[16].ud[0] = sx(itemMenuMode(call.ram).equipWeapon);
            r[17] = {};
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[16].uw[0])));
            if (call.callGuest(8, 0x231f10, 0x2060ac)) // GetWeaponHoleNum
                return;
        L2060ac:
            r[18] = r[2];
            r[4] = {};
            goto L2060dc;
        L2060bc:
            r[3].ud[0] = sx(r[4].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x28)));
            r[3].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L2060dc:
            r[3].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2060bc))
                    return;
                goto L2060bc;
            }
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).numberZero = r[3].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes1(call.ram).mesId);
            r[3].ud[0] = 0xbc;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(commonMenuMes1(call.ram).number0);
                if (r[3].ud[0] == r[17].ud[0])
                {
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(commonMenuMes1(call.ram).number1);
                    if (r[3].ud[0] == r[18].ud[0])
                        goto L2061a4;
                }
            }
            r[4] = {};
            goto L206160;
        L206134:
            r[3].ud[0] = sx(0xffffffff);
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = 0x1da2270;
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = 0x1da2298;
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L206160:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x206134))
                    return;
                goto L206134;
            }
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).numberSigned = 0;
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).mesId = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).number0 = r[17].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).number1 = r[18].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            r[5].ud[0] = 0xbc;
            if (call.callGuest(8, 0x150550, 0x2061a4)) // ClsMes::MakeMesWin
                return;
        L2061a4:
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogMessage));
            r[3].ud[0] = 4;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    goto L2063b0;
                }
            }
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x2061e8)) // MenuTextureReload
                return;
        L2061e8:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).anchorMode = 0;
            r[2].ud[0] = 0xe2;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).x = r[2].uw[0];
            r[2].ud[0] = 0x92;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).y = r[2].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x14dd90, 0x206218)) // ClsMes::Step
                return;
        L206218:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x153310, 0x206228)) // ClsMes::DrawMesWin
                return;
        L206228:
            r[4] = {};
            if (call.callGuest(8, 0x15bc10, 0x206234)) // setbilinear
                return;
        L206234:
            r[4].ud[0] = sx(world().battleMenuReadBlock);
            if (call.callGuest(8, 0x22d0e0, 0x206240)) // MenuTextureReload
                return;
        L206240:
            r[2].ud[0] = sx(r[18].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[3].ud[0] = sx(r[2].uw[0] + 0xa);
            r[2].ud[0] = 0x13c;
            r[17].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[4] = r[17];
            r[5].ud[0] = 0x5a;
            r[6] = r[16];
            r[7].ud[0] = 1;
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x20b2e0, 0x206274)) // DrawWepHole
                return;
        L206274:
            r[4].ud[0] = sx(world().menuTexture);
            if (call.callGuest(8, 0x22d0e0, 0x206280)) // MenuTextureReload
                return;
        L206280:
            r[4].ud[0] = sx(r[17].uw[0] + 0xe);
            r[5].ud[0] = 0x60;
            r[6] = r[16];
            r[7].ud[0] = 1;
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x22a880, 0x20629c)) // DrawWepAttach
                return;
        L20629c:
            r[4].ud[0] = sx(world().battleMenuReadBlock);
            if (call.callGuest(8, 0x22d0e0, 0x2062a8)) // MenuTextureReload
                return;
        L2062a8:
            r[4].ud[0] = 0x114;
            r[5].ud[0] = 0xe6;
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x1f3fe0, 0x2062bc)) // DrawDngYesNoDialog
                return;
        L2062bc:
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).dialogChoice));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[16].ud[0] = sx(r[2].uw[0] + 0xe0);
            r[2].ud[0] = sx(r[16].uw[0] - 0x2);
            f[0] = r[2].uw[0];
            f[13] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x43860000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = 0x60;
            r[5].ud[0] = 0x18;
            r[6] = {};
            r[7].ud[0] = sx(world().stayTexture);
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x217b00, 0x206308)) // DrawMenuWaku
                return;
        L206308:
            r[4].ud[0] = 0xf2;
            r[5] = r[16];
            r[6] = {};
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x216f40, 0x206320)) // DrawMenuObjectVibe
                return;
        L206320:
            goto L2063b0;
        L206328:
            r[3].ud[0] = 5;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 4;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    f[0] = r[22].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                    f[0] = r[20].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                    r[4] = r[23];
                    r[5] = r[19];
                    r[6] = {};
                    r[7].ud[0] = sx(world().stayTexture);
                    r[8].ud[0] = 0x80;
                    if (call.callGuest(8, 0x217b00, 0x206374)) // DrawMenuWaku
                        return;
                L206374:
                    r[1].ud[0] = 0x1d90000;
                    f[12] = world().sysCur.x;
                    if (call.callGuest(8, 0x1110b0, 0x206384)) // fptosi
                        return;
                L206384:
                    r[17] = r[2];
                    r[1].ud[0] = 0x1d90000;
                    f[12] = world().sysCur.y;
                    if (call.callGuest(8, 0x1110b0, 0x206398)) // fptosi
                        return;
                L206398:
                    r[4] = r[17];
                    r[5] = r[2];
                    r[6] = r[16];
                    r[7] = r[21];
                    if (call.callGuest(8, 0x216f40, 0x2063b0)) // DrawMenuObjectVibe
                        return;
                }
            }
        }
    L2063b0:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x2059b0, 0x2059e0, 0x2059fc, 0x205a30, 0x205a44, 0x205a64, 0x205a78, 0x205a94, 0x205a9c, 0x205aac,
               0x205abc, 0x205ad8, 0x205ae4, 0x205b20, 0x205b48, 0x205b6c, 0x205b8c, 0x205bd8, 0x205c14, 0x205c24,
               0x205c30, 0x205c4c, 0x205e30, 0x205f40, 0x205f4c, 0x205f78, 0x205f88, 0x205f9c, 0x205fb8, 0x20608c,
               0x2060ac, 0x2060bc, 0x206134, 0x2061a4, 0x2061e8, 0x206218, 0x206228, 0x206234, 0x206240, 0x206274,
               0x206280, 0x20629c, 0x2062a8, 0x2062bc, 0x206308, 0x206320, 0x206374, 0x206384, 0x206398, 0x2063b0);

    // void ActiveItemDraw(int, int, int): the active items' row drawn.
    DC_ROUTINE(0x2068c0, "ActiveItemDraw__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x206918: goto L206918;
        case 0x206964: goto L206964;
        case 0x2069f4: goto L2069f4;
        case 0x206a18: goto L206a18;
        case 0x206a4c: goto L206a4c;
        case 0x206980: goto L206980;
        case 0x206a78: goto L206a78;
        default: break;
        }
        call.open(0x100, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293570;
        r[3].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(world().menuTexture);
        if (call.callGuest(8, 0x22d0e0, 0x206918)) // MenuTextureReload
            return;
    L206918:
        r[16].ud[0] = sx(r[21].uw[0] + 0xe);
        word(call, call.sp() + 0xd0) = 0;
        word(call, call.sp() + 0xd4) = 0;
        r[3].ud[0] = 0xe0;
        word(call, call.sp() + 0xd8) = r[3].uw[0];
        r[2].ud[0] = 0x50;
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        word(call, call.sp() + 0xc0) = r[16].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x1);
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        word(call, call.sp() + 0xc8) = r[3].uw[0];
        r[2].ud[0] = 0x4f;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4].ud[0] = sx(w.statusTexture);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x206964)) // DrawMenu2DSprite
            return;
    L206964:
        r[4].ud[0] = sx(world().menuItems);
        r[3].ud[0] = sx(r[4].uw[0] + 0x2);
        word(call, call.sp() + 0xa0) = r[3].uw[0];
        r[30].ud[0] = sx(r[4].uw[0] + 0x8);
        r[18] = {};
        goto L206a50;
    L206980:
        r[22].ud[0] = sx(r[18].uw[0] << 1);
        r[3].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
        r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
        r[3].ud[0] = sd(r[23].ud[0]) < 132 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[21].uw[0] + 0x22);
                r[2].ud[0] = sx(r[18].uw[0] << 6);
                r[16].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            }
            r[17].ud[0] = sx(r[20].uw[0] + 0x1f);
            r[2].ud[0] = 0x128;
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            word(call, call.sp() + 0xf4) = 0;
            r[2].ud[0] = 0x2c;
            word(call, call.sp() + 0xf8) = r[2].uw[0];
            word(call, call.sp() + 0xfc) = r[2].uw[0];
            word(call, call.sp() + 0xe0) = r[16].uw[0];
            word(call, call.sp() + 0xe4) = r[17].uw[0];
            word(call, call.sp() + 0xe8) = r[2].uw[0];
            word(call, call.sp() + 0xec) = r[2].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x2069f4)) // DrawMenu2DSprite
                return;
        L2069f4:
            r[5].ud[0] = sx(r[16].uw[0] + 0x6);
            r[6].ud[0] = sx(r[17].uw[0] + 0x6);
            r[4] = r[23];
            r[7] = {};
            r[8].ud[0] = 0x280;
            r[9] = r[19];
            r[10] = {};
            if (call.callGuest(8, 0x22d5a0, 0x206a18)) // DrawIconParts
                return;
        L206a18:
            r[3].ud[0] = sx(r[30].uw[0] + r[22].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            r[3].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[5].ud[0] = sx(r[16].uw[0] + 0x26);
                r[6].ud[0] = sx(r[17].uw[0] + 0x1e);
                r[7].ud[0] = sx(world().perBrdTexture);
                r[8].ud[0] = sx(call.sp() + 0xb0);
                r[9] = {};
                r[10] = r[19];
                if (call.callGuest(8, 0x217dc0, 0x206a4c)) // DrawMenuNumber
                    return;
            }
        }
    L206a4c:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L206a50:
        r[3].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x206980))
                return;
            goto L206980;
        }
        r[3].ud[0] = sx(world().menuMode);
        if (r[3].ud[0] != 0)
        {
        }
        else
        {
            if (call.callGuest(8, 0x22a5a0, 0x206a78)) // DngActiveItemTextureCopy
                return;
        }
    L206a78:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x2068c0, 0x206918, 0x206964, 0x2069f4, 0x206a18, 0x206a4c, 0x206980, 0x206a78);

    // void ItemMenuCharaStatusDraw(int, int, int, int): the character's status drawn in the item menu.
    DC_ROUTINE(0x206b40, "ItemMenuCharaStatusDraw__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x206ba4: goto L206ba4;
        case 0x206bf0: goto L206bf0;
        case 0x206c38: goto L206c38;
        case 0x206c68: goto L206c68;
        case 0x206c94: goto L206c94;
        case 0x206ca8: goto L206ca8;
        case 0x206cb0: goto L206cb0;
        case 0x206ce0: goto L206ce0;
        case 0x206d24: goto L206d24;
        case 0x206d54: goto L206d54;
        case 0x206d60: goto L206d60;
        case 0x206d84: goto L206d84;
        case 0x206e3c: goto L206e3c;
        case 0x206e90: goto L206e90;
        case 0x206ee4: goto L206ee4;
        case 0x206f34: goto L206f34;
        case 0x206f6c: goto L206f6c;
        case 0x206fbc: goto L206fbc;
        case 0x206fe4: goto L206fe4;
        case 0x20704c: goto L20704c;
        case 0x206ffc: goto L206ffc;
        case 0x2070b8: goto L2070b8;
        case 0x20715c: goto L20715c;
        case 0x207174: goto L207174;
        case 0x2071ac: goto L2071ac;
        case 0x2071d4: goto L2071d4;
        case 0x207214: goto L207214;
        case 0x2072ac: goto L2072ac;
        case 0x2072c4: goto L2072c4;
        case 0x2072f8: goto L2072f8;
        case 0x207320: goto L207320;
        case 0x20733c: goto L20733c;
        case 0x20734c: goto L20734c;
        case 0x20736c: goto L20736c;
        case 0x20738c: goto L20738c;
        case 0x2073f8: goto L2073f8;
        case 0x2073b0: goto L2073b0;
        case 0x207424: goto L207424;
        case 0x207464: goto L207464;
        case 0x2074b8: goto L2074b8;
        case 0x20754c: goto L20754c;
        case 0x2075a4: goto L2075a4;
        case 0x2075f8: goto L2075f8;
        case 0x207678: goto L207678;
        case 0x2076d4: goto L2076d4;
        case 0x2074dc: goto L2074dc;
        case 0x207714: goto L207714;
        case 0x207730: goto L207730;
        case 0x207754: goto L207754;
        case 0x207768: goto L207768;
        case 0x2077ac: goto L2077ac;
        case 0x2077d0: goto L2077d0;
        case 0x2077e0: goto L2077e0;
        case 0x207804: goto L207804;
        case 0x207810: goto L207810;
        case 0x20789c: goto L20789c;
        default: break;
        }
        call.open(0x470, saves);
        word(call, call.sp() + 0x1c) = f[23];
        word(call, call.sp() + 0x18) = f[22];
        word(call, call.sp() + 0x14) = f[21];
        word(call, call.sp() + 0x10) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[3].ud[0] = sx(w.statusTexture);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().menuTexture);
            if (call.callGuest(8, 0x22d0e0, 0x206ba4)) // MenuTextureReload
                return;
        L206ba4:
            word(call, call.sp() + 0x260) = 0;
            r[2].ud[0] = 0x50;
            word(call, call.sp() + 0x264) = r[2].uw[0];
            r[3].ud[0] = 0xfc;
            word(call, call.sp() + 0x268) = r[3].uw[0];
            r[2].ud[0] = 0x86;
            word(call, call.sp() + 0x26c) = r[2].uw[0];
            word(call, call.sp() + 0x250) = r[21].uw[0];
            r[2].ud[0] = sx(r[20].uw[0] + 0x1);
            word(call, call.sp() + 0x254) = r[2].uw[0];
            word(call, call.sp() + 0x258) = r[3].uw[0];
            r[2].ud[0] = 0x85;
            word(call, call.sp() + 0x25c) = r[2].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x250);
            r[6].ud[0] = sx(call.sp() + 0x260);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x206bf0)) // DrawMenu2DSprite
                return;
        L206bf0:
            r[3].ud[0] = sx(world().menuUserStatus);
            r[2].ud[0] = sx(r[19].uw[0] << 2);
            word(call, call.sp() + 0x110) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x110));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x4348));
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x293580;
            r[8].ud[0] = sx(call.sp() + 0x120);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[8].uw[0], &r[2]);
            r[5].ud[0] = sx(r[21].uw[0] + 0x64);
            r[6].ud[0] = sx(r[20].uw[0] + 0x24);
            r[7].ud[0] = sx(w.statusTexture);
            r[9].ud[0] = 1;
            r[10] = r[18];
            if (call.callGuest(8, 0x217dc0, 0x206c38)) // DrawMenuNumber
                return;
        L206c38:
            r[3].ud[0] = sx(world().menuWeaponModelRead);
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(world().menuUserStatus);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
                r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(world().menuWeaponModel);
                    if (call.callGuest(8, 0x22d0e0, 0x206c68)) // MenuTextureReload
                        return;
                L206c68:
                    r[2].ud[0] = sx(r[21].uw[0] + 0x82);
                    word(call, call.sp() + 0x270) = r[2].uw[0];
                    r[2].ud[0] = 0x5d;
                    word(call, call.sp() + 0x274) = r[2].uw[0];
                    r[2].ud[0] = 0x76;
                    word(call, call.sp() + 0x278) = r[2].uw[0];
                    r[2].ud[0] = 0x3f;
                    word(call, call.sp() + 0x27c) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x270);
                    if (call.callGuest(8, 0x12dae0, 0x206c94)) // MGSetWindowRect
                        return;
                L206c94:
                    r[4] = r[18];
                    r[2].ud[0] = 0x200000;
                    r[5].ud[0] = 0x206ab0;
                    if (call.callGuest(8, 0x22be90, 0x206ca8)) // MenuPolygonDraw
                        return;
                L206ca8:
                    if (call.callGuest(8, 0x12d9a0, 0x206cb0)) // MGSetWindowRect
                        return;
                L206cb0:
                    r[2].ud[0] = 0x80;
                    byte(call, call.sp() + 0x466) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, call.sp() + 0x465) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, call.sp() + 0x464) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, call.sp() + 0x462) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, call.sp() + 0x461) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, call.sp() + 0x460) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, call.sp() + 0x463) = static_cast<uint8_t>(0);
                    byte(call, call.sp() + 0x467) = static_cast<uint8_t>(r[18].uw[0]);
                    r[4].ud[0] = sx(world().menuTexture);
                    if (call.callGuest(8, 0x22d0e0, 0x206ce0)) // MenuTextureReload
                        return;
                L206ce0:
                    r[16].ud[0] = sx(r[21].uw[0] + 0x7e);
                    r[17].ud[0] = sx(r[20].uw[0] + 0x6e);
                    r[3].ud[0] = 0x7e;
                    word(call, call.sp() + 0x290) = r[3].uw[0];
                    r[2].ud[0] = 0xbe;
                    word(call, call.sp() + 0x294) = r[2].uw[0];
                    word(call, call.sp() + 0x298) = r[3].uw[0];
                    r[2].ud[0] = 0x18;
                    word(call, call.sp() + 0x29c) = r[2].uw[0];
                    word(call, call.sp() + 0x280) = r[16].uw[0];
                    r[2].ud[0] = sx(r[17].uw[0] + 0x1);
                    word(call, call.sp() + 0x284) = r[2].uw[0];
                    word(call, call.sp() + 0x288) = r[3].uw[0];
                    r[2].ud[0] = 0x17;
                    word(call, call.sp() + 0x28c) = r[2].uw[0];
                    if (call.callGuest(8, 0x12e280, 0x206d24)) // GetVif1Packet
                        return;
                L206d24:
                    r[3].ud[0] = 1;
                    dword(call, call.sp()) = r[3].ud[0];
                    r[4] = r[2];
                    r[5].ud[0] = sx(w.statusTexture);
                    r[6].ud[0] = sx(call.sp() + 0x280);
                    r[7].ud[0] = sx(call.sp() + 0x290);
                    r[8].ud[0] = sx(call.sp() + 0x460);
                    r[9] = r[8];
                    r[10].ud[0] = sx(call.sp() + 0x464);
                    r[11] = r[10];
                    if (call.callGuest(8, 0x15c980, 0x206d54)) // set2DSprite
                        return;
                }
            }
        L206d54:
            r[4].ud[0] = sx(world().battleMenuReadBlock);
            if (call.callGuest(8, 0x22d0e0, 0x206d60)) // MenuTextureReload
                return;
        L206d60:
            r[16].ud[0] = sx(r[21].uw[0] + 0x6e);
            r[17].ud[0] = sx(r[20].uw[0] + 0x14);
            r[4] = r[16];
            r[5] = r[17];
            r[6] = r[19];
            r[7] = {};
            r[8] = r[18];
            if (call.callGuest(8, 0x207bc0, 0x206d84)) // CharaStatusMsgDraw
                return;
        L206d84:
            r[4].ud[0] = sx(world().menuUserStatus);
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x12)));
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
            if (sd(r[23].ud[0]) <= 0)
            {
                r[23].ud[0] = 1;
            }
            r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
            if (sd(r[3].ud[0]) < 0)
            {
                r[2].ud[0] = 0x1da0000;
                r[30].ud[0] = 0x1d9ec54;
            }
            else
            {
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
                r[2].ud[0] = sx(r[3].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[30].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            }
            f[20] = 0;
            f[21] = f[20];
            if (r[30].ud[0] != 0)
            {
                f[20] = word(call, r[30].uw[0] + 0x10);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[30].uw[0] + 0xc)));
                f[0] = r[2].uw[0];
                f[21] = bozo::ps2f::fromInt(f[0]);
            }
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L206e30;
            }
            r[2].ud[0] = 0x3f800000;
            f[21] = r[2].uw[0];
        L206e30:
            r[4].ud[0] = sx(world().menuTexture);
            if (call.callGuest(8, 0x22d0e0, 0x206e3c)) // MenuTextureReload
                return;
        L206e3c:
            r[2].ud[0] = sx(r[23].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = 0xc8;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x206e5c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->lo;
            word(call, call.sp() + 0xd0) = r[2].uw[0];
            r[2].ud[0] = 0x43190000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[21]);
            r[2].ud[0] = 0x42c60000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x206e90)) // fptosi
                return;
        L206e90:
            word(call, call.sp() + 0xe8) = r[2].uw[0];
            r[2].ud[0] = 0x154;
            word(call, call.sp() + 0x130) = r[2].uw[0];
            word(call, call.sp() + 0x134) = 0;
            r[2].ud[0] = 4;
            word(call, call.sp() + 0x138) = r[2].uw[0];
            r[3].ud[0] = 0x10;
            word(call, call.sp() + 0x13c) = r[3].uw[0];
            r[17].ud[0] = sx(r[20].uw[0] + 0x41);
            r[2].ud[0] = sx(r[21].uw[0] + 0x22);
            word(call, call.sp() + 0x2a0) = r[2].uw[0];
            word(call, call.sp() + 0x2a4) = r[17].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            word(call, call.sp() + 0x2a8) = r[2].uw[0];
            word(call, call.sp() + 0x2ac) = r[3].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x2a0);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x206ee4)) // DrawMenu2DSprite
                return;
        L206ee4:
            r[2].ud[0] = 0x154;
            word(call, call.sp() + 0x2c0) = r[2].uw[0];
            word(call, call.sp() + 0x2c4) = 0;
            r[5].ud[0] = 0xa;
            word(call, call.sp() + 0x2c8) = r[5].uw[0];
            r[4].ud[0] = 0x10;
            word(call, call.sp() + 0x2cc) = r[4].uw[0];
            r[3].ud[0] = sx(r[21].uw[0] + 0x1a);
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0x2b0) = r[2].uw[0];
            word(call, call.sp() + 0x2b4) = r[17].uw[0];
            word(call, call.sp() + 0x2b8) = r[5].uw[0];
            word(call, call.sp() + 0x2bc) = r[4].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x2b0);
            r[6].ud[0] = sx(call.sp() + 0x2c0);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x206f34)) // DrawMenu2DSprite
                return;
        L206f34:
            r[17].ud[0] = sx(r[20].uw[0] + 0x51);
            r[2].ud[0] = sx(r[21].uw[0] + 0x22);
            word(call, call.sp() + 0x2d0) = r[2].uw[0];
            word(call, call.sp() + 0x2d4) = r[17].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
            word(call, call.sp() + 0x2d8) = r[2].uw[0];
            r[2].ud[0] = 0x10;
            word(call, call.sp() + 0x2dc) = r[2].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x2d0);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x206f6c)) // DrawMenu2DSprite
                return;
        L206f6c:
            r[2].ud[0] = 0x158;
            word(call, call.sp() + 0x2f0) = r[2].uw[0];
            word(call, call.sp() + 0x2f4) = 0;
            r[5].ud[0] = 0xa;
            word(call, call.sp() + 0x2f8) = r[5].uw[0];
            r[4].ud[0] = 0x10;
            word(call, call.sp() + 0x2fc) = r[4].uw[0];
            r[3].ud[0] = sx(r[21].uw[0] + 0x1a);
            r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, call.sp() + 0x2e0) = r[2].uw[0];
            word(call, call.sp() + 0x2e4) = r[17].uw[0];
            word(call, call.sp() + 0x2e8) = r[5].uw[0];
            word(call, call.sp() + 0x2ec) = r[4].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x2e0);
            r[6].ud[0] = sx(call.sp() + 0x2f0);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x206fbc)) // DrawMenu2DSprite
                return;
        L206fbc:
            r[3].ud[0] = sx(world().menuUserStatus);
            r[2].ud[0] = sx(word(call, call.sp() + 0x110));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[1] = word(call, r[2].uw[0] + 0x42ec);
            r[2].ud[0] = 0x41200000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x206fe4)) // fptosi
                return;
        L206fe4:
            word(call, call.sp() + 0xec) = r[2].uw[0];
            r[16].ud[0] = sx(r[21].uw[0] + 0x1e);
            r[17].ud[0] = sx(r[20].uw[0] + 0x62);
            r[22] = {};
            goto L207054;
        L206ffc:
            r[2].ud[0] = 0x154;
            word(call, call.sp() + 0x310) = r[2].uw[0];
            r[2].ud[0] = 0x10;
            word(call, call.sp() + 0x314) = r[2].uw[0];
            r[3].ud[0] = 0x12;
            word(call, call.sp() + 0x318) = r[3].uw[0];
            r[2].ud[0] = 0x14;
            word(call, call.sp() + 0x31c) = r[2].uw[0];
            word(call, call.sp() + 0x300) = r[16].uw[0];
            r[2].ud[0] = sx(r[17].uw[0] + 0x2);
            word(call, call.sp() + 0x304) = r[2].uw[0];
            word(call, call.sp() + 0x308) = r[3].uw[0];
            r[2].ud[0] = 0x15;
            word(call, call.sp() + 0x30c) = r[2].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x300);
            r[6].ud[0] = sx(call.sp() + 0x310);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x20704c)) // DrawMenu2DSprite
                return;
        L20704c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x12);
            r[22].ud[0] = sx(r[22].uw[0] + 0x1);
        L207054:
            r[2].ud[0] = sx(word(call, call.sp() + 0xec));
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            r[2].ud[0] = sd(r[22].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x206ffc))
                    return;
                goto L206ffc;
            }
            r[2].ud[0] = 0x166;
            word(call, call.sp() + 0x330) = r[2].uw[0];
            r[2].ud[0] = 0x10;
            word(call, call.sp() + 0x334) = r[2].uw[0];
            r[3].ud[0] = 0x18;
            word(call, call.sp() + 0x338) = r[3].uw[0];
            r[2].ud[0] = 0x14;
            word(call, call.sp() + 0x33c) = r[2].uw[0];
            word(call, call.sp() + 0x320) = r[16].uw[0];
            r[2].ud[0] = sx(r[17].uw[0] + 0x2);
            word(call, call.sp() + 0x324) = r[2].uw[0];
            word(call, call.sp() + 0x328) = r[3].uw[0];
            r[2].ud[0] = 0x15;
            word(call, call.sp() + 0x32c) = r[2].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x320);
            r[6].ud[0] = sx(call.sp() + 0x330);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x2070b8)) // DrawMenu2DSprite
                return;
        L2070b8:
            r[16].ud[0] = sx(r[21].uw[0] + 0x1f);
            r[17].ud[0] = sx(r[20].uw[0] + 0x47);
            r[3].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            f[0] = r[2].uw[0];
            f[2] = bozo::ps2f::fromInt(f[0]);
            f[0] = r[23].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[22] = bozo::fdiv(call.ctx, f[2], f[1]);
            r[3] = {};
            f[0] = gpWord(call, -0x7d70);
            f[23] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[23]);
                call.leaveCondition(c);
                if (!c)
                    goto L207118;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L207118:
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            f[0] = r[2].uw[0];
            f[2] = bozo::ps2f::fromInt(f[0]);
            f[0] = r[23].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7db8);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L207150;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L207150:
            r[4].ud[0] = sx(r[3].uw[0] + 0x16);
            if (call.callGuest(8, 0x1f3ee0, 0x20715c)) // GetGradationColorInfo2
                return;
        L20715c:
            r[22] = r[2];
            r[4].ud[0] = sx(call.sp() + 0x140);
            r[5] = r[22];
            r[6].ud[0] = 0x10;
            if (call.callGuest(8, 0x1033b0, 0x207174)) // memcpy
                return;
        L207174:
            r[2].ud[0] = sx(call.sp() + 0x14f);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x14b);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x147);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x143);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            word(call, call.sp() + 0x340) = r[16].uw[0];
            r[2].ud[0] = sx(r[17].uw[0] - 0x1);
            word(call, call.sp() + 0x344) = r[2].uw[0];
            f[12] = f[22];
            if (call.callGuest(8, 0x1110b0, 0x2071ac)) // fptosi
                return;
        L2071ac:
            word(call, call.sp() + 0x348) = r[2].uw[0];
            r[2].ud[0] = 6;
            word(call, call.sp() + 0x34c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x340);
            r[5] = r[22];
            r[6].ud[0] = sx(r[22].uw[0] + 0x4);
            r[7].ud[0] = sx(r[22].uw[0] + 0x8);
            r[8].ud[0] = sx(r[22].uw[0] + 0xc);
            if (call.callGuest(8, 0x22d3d0, 0x2071d4)) // DrawMenuColorGradation
                return;
        L2071d4:
            r[4].ud[0] = sx(call.sp() + 0x448);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7758));
            dword(call, r[4].uw[0]) = r[2].ud[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            word(call, call.sp() + 0x448) = r[2].uw[0];
            word(call, call.sp() + 0x44c) = r[23].uw[0];
            r[3].ud[0] = sx(r[21].uw[0] + 0x3c);
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[16].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[17].ud[0] = sx(r[20].uw[0] + 0x47);
            r[5] = r[16];
            r[6] = r[17];
            r[7].ud[0] = 1;
            r[8] = r[18];
            if (call.callGuest(8, 0x20b1b0, 0x207214)) // DrawStatusNumberNowAndMax
                return;
        L207214:
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(menuCharaFrame(call.ram).motionNo);
            {
                const bool c = bozo::ps2f::lt(f[22], f[23]);
                call.leaveCondition(c);
                if (!c)
                    goto L207238;
            }
            r[2].ud[0] = 1;
            goto L20723c;
        L207238:
            r[2] = {};
        L20723c:
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[1].ud[0] = 0x1d90000;
                menuCharaFrame(call.ram).motionNo = r[2].uw[0];
                r[1].ud[0] = 0x1d90000;
                menuCharaFrame(call.ram).motionFlags = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[1].ud[0] = 0x1d90000;
                menuCharaFrame(call.ram).motionOverride = r[2].uw[0];
            }
            r[16].ud[0] = sx(r[21].uw[0] + 0x1f);
            r[17].ud[0] = sx(r[20].uw[0] + 0x56);
            r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            f[22] = bozo::fdiv(call.ctx, f[0], f[21]);
            f[0] = gpWord(call, -0x7d70);
            f[0] = bozo::fmul(call.ctx, f[0], f[21]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L2072a0;
            }
            goto L2072a0;
        L2072a0:
            r[4].ud[0] = 0x19;
            if (call.callGuest(8, 0x1f3ee0, 0x2072ac)) // GetGradationColorInfo2
                return;
        L2072ac:
            r[22] = r[2];
            r[4].ud[0] = sx(call.sp() + 0x140);
            r[5] = r[22];
            r[6].ud[0] = 0x10;
            if (call.callGuest(8, 0x1033b0, 0x2072c4)) // memcpy
                return;
        L2072c4:
            r[2].ud[0] = sx(call.sp() + 0x14f);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x14b);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x147);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            r[2].ud[0] = sx(call.sp() + 0x143);
            byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
            word(call, call.sp() + 0x350) = r[16].uw[0];
            word(call, call.sp() + 0x354) = r[17].uw[0];
            f[12] = f[22];
            if (call.callGuest(8, 0x1110b0, 0x2072f8)) // fptosi
                return;
        L2072f8:
            word(call, call.sp() + 0x358) = r[2].uw[0];
            r[2].ud[0] = 6;
            word(call, call.sp() + 0x35c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x350);
            r[5].ud[0] = sx(call.sp() + 0x140);
            r[6].ud[0] = sx(call.sp() + 0x144);
            r[7].ud[0] = sx(call.sp() + 0x148);
            r[8].ud[0] = sx(call.sp() + 0x14c);
            if (call.callGuest(8, 0x22d3d0, 0x207320)) // DrawMenuColorGradation
                return;
        L207320:
            r[3].ud[0] = sx(r[21].uw[0] + 0x3c);
            r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
            r[16].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[17].ud[0] = sx(r[20].uw[0] + 0x57);
            f[12] = f[20];
            if (call.callGuest(8, 0x22abc0, 0x20733c)) // GetDispVolumeForFloat
                return;
        L20733c:
            word(call, call.sp() + 0x448) = r[2].uw[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x20734c)) // fptosi
                return;
        L20734c:
            word(call, call.sp() + 0x44c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x448);
            r[5] = r[16];
            r[6] = r[17];
            r[7].ud[0] = 1;
            r[8] = r[18];
            if (call.callGuest(8, 0x20b1b0, 0x20736c)) // DrawStatusNumberNowAndMax
                return;
        L20736c:
            r[16].ud[0] = sx(r[21].uw[0] + 0x20);
            r[17].ud[0] = sx(r[20].uw[0] + 0x60);
            r[3].ud[0] = sx(world().menuUserStatus);
            r[2].ud[0] = sx(word(call, call.sp() + 0x110));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[12] = word(call, r[2].uw[0] + 0x4304);
            if (call.callGuest(8, 0x1110b0, 0x20738c)) // fptosi
                return;
        L20738c:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x20739c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[22].ud[0] = call.ctx->lo;
            r[23] = {};
            goto L207400;
        L2073b0:
            r[2].ud[0] = 0x128;
            word(call, call.sp() + 0x370) = r[2].uw[0];
            r[2].ud[0] = 0x2c;
            word(call, call.sp() + 0x374) = r[2].uw[0];
            r[3].ud[0] = 0x10;
            word(call, call.sp() + 0x378) = r[3].uw[0];
            r[2].ud[0] = 0x14;
            word(call, call.sp() + 0x37c) = r[2].uw[0];
            word(call, call.sp() + 0x360) = r[16].uw[0];
            word(call, call.sp() + 0x364) = r[17].uw[0];
            word(call, call.sp() + 0x368) = r[3].uw[0];
            word(call, call.sp() + 0x36c) = r[2].uw[0];
            r[4].ud[0] = sx(w.statusTexture);
            r[5].ud[0] = sx(call.sp() + 0x360);
            r[6].ud[0] = sx(call.sp() + 0x370);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x2073f8)) // DrawMenu2DSprite
                return;
        L2073f8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x12);
            r[23].ud[0] = sx(r[23].uw[0] + 0x1);
        L207400:
            r[2].ud[0] = sd(r[23].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2073b0))
                    return;
                goto L2073b0;
            }
            r[3].ud[0] = sx(world().menuUserStatus);
            r[2].ud[0] = sx(word(call, call.sp() + 0x110));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[12] = word(call, r[2].uw[0] + 0x4304);
            if (call.callGuest(8, 0x1110b0, 0x207424)) // fptosi
                return;
        L207424:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[22].ud[0] = call.ctx->hi;
            if (r[22].ud[0] != 0)
            {
                f[0] = r[22].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x207464)) // fptosi
                    return;
            L207464:
                r[3].ud[0] = 3;
                r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + 0x128);
                word(call, call.sp() + 0x390) = r[2].uw[0];
                r[2].ud[0] = 0x2c;
                word(call, call.sp() + 0x394) = r[2].uw[0];
                r[3].ud[0] = 0x10;
                word(call, call.sp() + 0x398) = r[3].uw[0];
                r[2].ud[0] = 0x14;
                word(call, call.sp() + 0x39c) = r[2].uw[0];
                word(call, call.sp() + 0x380) = r[16].uw[0];
                word(call, call.sp() + 0x384) = r[17].uw[0];
                word(call, call.sp() + 0x388) = r[3].uw[0];
                word(call, call.sp() + 0x38c) = r[2].uw[0];
                r[4].ud[0] = sx(w.statusTexture);
                r[5].ud[0] = sx(call.sp() + 0x380);
                r[6].ud[0] = sx(call.sp() + 0x390);
                r[7] = r[18];
                if (call.callGuest(8, 0x22cf20, 0x2074b8)) // DrawMenu2DSprite
                    return;
            }
        L2074b8:
            r[17].ud[0] = sx(r[20].uw[0] - 0x14);
            r[2].ud[0] = sx(world().menuUserStatus);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            r[22] = {};
            word(call, call.sp() + 0x100) = 0;
            r[23] = {};
            goto L2076e0;
        L2074dc:
            if (r[22].ud[0] == r[19].ud[0])
            {
                if (r[23].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[21].uw[0] + 0x10);
                    r[2].ud[0] = sx(r[19].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[16].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    word(call, call.sp() + 0x3b0) = 0;
                    r[2].ud[0] = 0xd8;
                    word(call, call.sp() + 0x3b4) = r[2].uw[0];
                    r[3].ud[0] = 0x20;
                    word(call, call.sp() + 0x3b8) = r[3].uw[0];
                    r[2].ud[0] = 0x1c;
                    word(call, call.sp() + 0x3bc) = r[2].uw[0];
                    word(call, call.sp() + 0x3a0) = r[16].uw[0];
                    r[2].ud[0] = sx(r[17].uw[0] - 0x1);
                    word(call, call.sp() + 0x3a4) = r[2].uw[0];
                    word(call, call.sp() + 0x3a8) = r[3].uw[0];
                    r[2].ud[0] = 0x1b;
                    word(call, call.sp() + 0x3ac) = r[2].uw[0];
                    r[4].ud[0] = sx(w.statusTexture);
                    r[5].ud[0] = sx(call.sp() + 0x3a0);
                    r[6].ud[0] = sx(call.sp() + 0x3b0);
                    r[7] = r[18];
                    if (call.callGuest(8, 0x22cf20, 0x20754c)) // DrawMenu2DSprite
                        return;
                L20754c:
                    r[2].ud[0] = 0x20;
                    word(call, call.sp() + 0x3d0) = r[2].uw[0];
                    r[2].ud[0] = 0xd8;
                    word(call, call.sp() + 0x3d4) = r[2].uw[0];
                    r[2].ud[0] = 0x4a;
                    word(call, call.sp() + 0x3d8) = r[2].uw[0];
                    r[2].ud[0] = 0x1c;
                    word(call, call.sp() + 0x3dc) = r[2].uw[0];
                    r[2].ud[0] = sx(r[16].uw[0] + 0x20);
                    word(call, call.sp() + 0x3c0) = r[2].uw[0];
                    r[2].ud[0] = sx(r[17].uw[0] - 0x1);
                    word(call, call.sp() + 0x3c4) = r[2].uw[0];
                    r[2].ud[0] = 0x5e;
                    word(call, call.sp() + 0x3c8) = r[2].uw[0];
                    r[2].ud[0] = 0x1b;
                    word(call, call.sp() + 0x3cc) = r[2].uw[0];
                    r[4].ud[0] = sx(w.statusTexture);
                    r[5].ud[0] = sx(call.sp() + 0x3c0);
                    r[6].ud[0] = sx(call.sp() + 0x3d0);
                    r[7] = r[18];
                    if (call.callGuest(8, 0x22cf20, 0x2075a4)) // DrawMenu2DSprite
                        return;
                L2075a4:
                    r[2].ud[0] = 0x6a;
                    word(call, call.sp() + 0x3f0) = r[2].uw[0];
                    r[2].ud[0] = 0xd8;
                    word(call, call.sp() + 0x3f4) = r[2].uw[0];
                    r[3].ud[0] = 0x20;
                    word(call, call.sp() + 0x3f8) = r[3].uw[0];
                    r[2].ud[0] = 0x1c;
                    word(call, call.sp() + 0x3fc) = r[2].uw[0];
                    r[2].ud[0] = sx(r[16].uw[0] + 0x7e);
                    word(call, call.sp() + 0x3e0) = r[2].uw[0];
                    r[2].ud[0] = sx(r[17].uw[0] - 0x1);
                    word(call, call.sp() + 0x3e4) = r[2].uw[0];
                    word(call, call.sp() + 0x3e8) = r[3].uw[0];
                    r[2].ud[0] = 0x1b;
                    word(call, call.sp() + 0x3ec) = r[2].uw[0];
                    r[4].ud[0] = sx(w.statusTexture);
                    r[5].ud[0] = sx(call.sp() + 0x3e0);
                    r[6].ud[0] = sx(call.sp() + 0x3f0);
                    r[7] = r[18];
                    if (call.callGuest(8, 0x22cf20, 0x2075f8)) // DrawMenu2DSprite
                        return;
                L2075f8:
                    goto L2076d4;
                }
                r[23].ud[0] = 1;
                r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
                r[22].ud[0] = sx(r[2].uw[0] - 0x1);
            }
            else
            {
                r[4].ud[0] = sx(r[21].uw[0] + 0x10);
                r[2].ud[0] = sx(r[23].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[22].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[17].ud[0] = sx(r[20].uw[0] - 0x14);
                r[2].ud[0] = 0xd8;
                word(call, call.sp() + 0x46c) = r[2].uw[0];
                if (r[23].ud[0] == 0)
                {
                    r[2].ud[0] = 0xa6;
                    word(call, call.sp() + 0x468) = r[2].uw[0];
                    r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                }
                else
                {
                    r[2].ud[0] = 0x8a;
                    word(call, call.sp() + 0x468) = r[2].uw[0];
                    r[22].ud[0] = sx(r[22].uw[0] - 0x1);
                    if (call.callGuest(8, 0x22ba00, 0x207678)) // GetMenuLangFlag
                        return;
                L207678:
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[16].ud[0] = sx(r[16].uw[0] + 0x14);
                    }
                }
                r[3].ud[0] = sx(word(call, call.sp() + 0x46c));
                r[2].ud[0] = sx(word(call, call.sp() + 0x468));
                word(call, call.sp() + 0x410) = r[2].uw[0];
                word(call, call.sp() + 0x414) = r[3].uw[0];
                r[3].ud[0] = 0x1c;
                word(call, call.sp() + 0x418) = r[3].uw[0];
                r[2].ud[0] = 0x14;
                word(call, call.sp() + 0x41c) = r[2].uw[0];
                word(call, call.sp() + 0x400) = r[16].uw[0];
                r[2].ud[0] = sx(r[17].uw[0] + 0x2);
                word(call, call.sp() + 0x404) = r[2].uw[0];
                word(call, call.sp() + 0x408) = r[3].uw[0];
                r[2].ud[0] = 0x13;
                word(call, call.sp() + 0x40c) = r[2].uw[0];
                r[4].ud[0] = sx(w.statusTexture);
                r[5].ud[0] = sx(call.sp() + 0x400);
                r[6].ud[0] = sx(call.sp() + 0x410);
                r[7] = r[18];
                if (call.callGuest(8, 0x22cf20, 0x2076d4)) // DrawMenu2DSprite
                    return;
            }
        L2076d4:
            r[2].ud[0] = sx(word(call, call.sp() + 0x100));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, call.sp() + 0x100) = r[2].uw[0];
        L2076e0:
            r[3].ud[0] = sx(word(call, call.sp() + 0x100));
            r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x2074dc))
                    return;
                goto L2074dc;
            }
            r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[30].uw[0])));
            r[16].ud[0] = sx(r[21].uw[0] + 0x16);
            r[17].ud[0] = sx(r[20].uw[0] + 0x10);
            r[4] = r[23];
            r[5].ud[0] = sx(call.sp() + 0x468);
            r[6].ud[0] = sx(call.sp() + 0x46c);
            if (call.callGuest(8, 0x22dd90, 0x207714)) // RetCTex
                return;
        L207714:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29d518;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x207730)) // CTextureManager::GetTexture
                return;
        L207730:
            r[22] = r[2];
            if (r[22].ud[0] != 0)
            {
                r[2].ud[0] = sd(r[23].ud[0]) < 257 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(world().menuTexture);
                    if (call.callGuest(8, 0x22d0e0, 0x207754)) // MenuTextureReload
                        return;
                L207754:
                    r[4] = r[30];
                    r[5].ud[0] = sx(call.sp() + 0x150);
                    r[6] = {};
                    if (call.callGuest(8, 0x225b60, 0x207768)) // WeaponAllValueSet
                        return;
                L207768:
                    r[3].ud[0] = sx(word(call, call.sp() + 0x46c));
                    r[2].ud[0] = sx(word(call, call.sp() + 0x468));
                    word(call, call.sp() + 0x430) = r[2].uw[0];
                    word(call, call.sp() + 0x434) = r[3].uw[0];
                    r[2].ud[0] = 0x20;
                    word(call, call.sp() + 0x438) = r[2].uw[0];
                    word(call, call.sp() + 0x43c) = r[2].uw[0];
                    word(call, call.sp() + 0x420) = r[16].uw[0];
                    word(call, call.sp() + 0x424) = r[17].uw[0];
                    word(call, call.sp() + 0x428) = r[2].uw[0];
                    word(call, call.sp() + 0x42c) = r[2].uw[0];
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0x420);
                    r[6].ud[0] = sx(call.sp() + 0x430);
                    r[7] = r[18];
                    if (call.callGuest(8, 0x22cf20, 0x2077ac)) // DrawMenu2DSprite
                        return;
                L2077ac:
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x154)));
                    r[5].ud[0] = sx(r[16].uw[0] + 0x20);
                    r[6].ud[0] = sx(r[17].uw[0] + 0x14);
                    r[7].ud[0] = sx(w.statusTexture);
                    r[8].ud[0] = sx(call.sp() + 0x120);
                    r[9].ud[0] = 1;
                    r[10] = r[18];
                    if (call.callGuest(8, 0x217dc0, 0x2077d0)) // DrawMenuNumber
                        return;
                }
            }
        L2077d0:
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes3(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x2077e0)) // MenuTextureReload
                return;
        L2077e0:
            r[5].ud[0] = sx(r[19].uw[0] + 0xc2);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
            if (r[2].ud[0] != r[5].ud[0])
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da3b10;
                if (call.callGuest(8, 0x150550, 0x207804)) // ClsMes::MakeMesWin
                    return;
            }
        L207804:
            r[4] = r[19];
            if (call.callGuest(8, 0x23cde0, 0x207810)) // GetMsgLengthCharaName
                return;
        L207810:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).alpha = r[18].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).fitToText = 0;
            r[5].ud[0] = sx(call.sp() + 0x450);
            f[0] = gpWord(call, -0x7750);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x774c))));
            r[3].ud[0] = byte(call, call.gpRelative(-0x774a));
            word(call, r[5].uw[0]) = f[0];
            half(call, r[5].uw[0] + 0x4) = static_cast<uint16_t>(r[4].uw[0]);
            byte(call, r[5].uw[0] + 0x6) = static_cast<uint8_t>(r[3].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x458);
            f[0] = gpWord(call, -0x7748);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7744))));
            r[3].ud[0] = byte(call, call.gpRelative(-0x7742));
            word(call, r[5].uw[0]) = f[0];
            half(call, r[5].uw[0] + 0x4) = static_cast<uint16_t>(r[4].uw[0]);
            byte(call, r[5].uw[0] + 0x6) = static_cast<uint8_t>(r[3].uw[0]);
            r[6].ud[0] = sx(world().menuLanguage);
            r[4].ud[0] = sx(r[21].uw[0] + 0x5a);
            r[3].ud[0] = sx(r[19].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[6].uw[0] + call.sp());
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x450)));
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[3].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x458)));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[6].ud[0] = sx(r[20].uw[0] - 0x12);
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x22cea0, 0x20789c)) // DrawMenuClsMes
                return;
        }
    L20789c:
        f[23] = word(call, call.sp() + 0x1c);
        f[22] = word(call, call.sp() + 0x18);
        f[21] = word(call, call.sp() + 0x14);
        f[20] = word(call, call.sp() + 0x10);
        call.close(0x470, saves);
    }
    DC_RESUMES(0x206b40, 0x206ba4, 0x206bf0, 0x206c38, 0x206c68, 0x206c94, 0x206ca8, 0x206cb0, 0x206ce0, 0x206d24,
               0x206d54, 0x206d60, 0x206d84, 0x206e3c, 0x206e90, 0x206ee4, 0x206f34, 0x206f6c, 0x206fbc, 0x206fe4,
               0x20704c, 0x206ffc, 0x2070b8, 0x20715c, 0x207174, 0x2071ac, 0x2071d4, 0x207214, 0x2072ac, 0x2072c4,
               0x2072f8, 0x207320, 0x20733c, 0x20734c, 0x20736c, 0x20738c, 0x2073f8, 0x2073b0, 0x207424, 0x207464,
               0x2074b8, 0x20754c, 0x2075a4, 0x2075f8, 0x207678, 0x2076d4, 0x2074dc, 0x207714, 0x207730, 0x207754,
               0x207768, 0x2077ac, 0x2077d0, 0x2077e0, 0x207804, 0x207810, 0x20789c);

    // void DrawEscapeItem(int, int, int): the escape items drawn.
    DC_ROUTINE(0x209cc0, "DrawEscapeItem__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x209d2c: goto L209d2c;
        case 0x209d3c: goto L209d3c;
        case 0x209d64: goto L209d64;
        case 0x209d84: goto L209d84;
        case 0x209d94: goto L209d94;
        case 0x209dac: goto L209dac;
        case 0x209df4: goto L209df4;
        case 0x209e40: goto L209e40;
        case 0x209e50: goto L209e50;
        case 0x209e88: goto L209e88;
        case 0x209ee8: goto L209ee8;
        case 0x209f34: goto L209f34;
        case 0x209f5c: goto L209f5c;
        default: break;
        }
        call.open(0xe0, saves);
        r[20] = r[4];
        r[17] = r[5];
        r[19] = r[6];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293790;
        r[8].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[7]);
        r[3].ud[0] = escapeHelpWinArgs(call.ram).lang45Arg;
        f[2] = escapeHelpWinArgs(call.ram).lang6Arg;
        sq(call.ram, r[8].uw[0], &r[7]);
        dword(call, r[8].uw[0] + 0x10) = r[3].ud[0];
        word(call, r[8].uw[0] + 0x18) = f[2];
        r[2].ud[0] = 0x3f800000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = sx(world().menuLanguage);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0x60);
        if (call.callGuest(8, 0x217a60, 0x209d2c)) // MenuHelpWinDraw
            return;
    L209d2c:
        r[16].ud[0] = sx(r[17].uw[0] + 0x10);
        r[4].ud[0] = sx(world().battleMenuReadBlock);
        if (call.callGuest(8, 0x22d0e0, 0x209d3c)) // MenuTextureReload
            return;
    L209d3c:
        r[2].ud[0] = sx(world().perBrdTexture);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29d530;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x209d64)) // CTextureManager::GetTexture
                return;
        L209d64:
            world().perBrdTexture = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().menuUserStatus);
        r[6].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[2].uw[0]);
        r[5].ud[0] = sx(r[17].uw[0] - 0x1e);
        r[4] = r[20];
        r[7] = r[19];
        if (call.callGuest(8, 0x231360, 0x209d84)) // CommonMoneyBoardDraw
            return;
    L209d84:
        r[4].ud[0] = 0xaf;
        r[5].ud[0] = sx(world().menuItems);
        if (call.callGuest(8, 0x232130, 0x209d94)) // GetNowItemNum
            return;
    L209d94:
        r[17] = r[2];
        r[4].ud[0] = 0xaf;
        r[5].ud[0] = sx(call.sp() + 0xd8);
        r[6].ud[0] = sx(call.sp() + 0xdc);
        if (call.callGuest(8, 0x22dd90, 0x209dac)) // RetCTex
            return;
    L209dac:
        r[4].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[3].ud[0] = sx(word(call, call.sp() + 0xd8));
        word(call, call.sp() + 0x90) = r[3].uw[0];
        word(call, call.sp() + 0x94) = r[4].uw[0];
        r[4].ud[0] = 0x20;
        word(call, call.sp() + 0x98) = r[4].uw[0];
        word(call, call.sp() + 0x9c) = r[4].uw[0];
        r[3].ud[0] = sx(r[20].uw[0] + 0x14);
        word(call, call.sp() + 0x80) = r[3].uw[0];
        word(call, call.sp() + 0x84) = r[16].uw[0];
        word(call, call.sp() + 0x88) = r[4].uw[0];
        word(call, call.sp() + 0x8c) = r[4].uw[0];
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x90);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x209df4)) // DrawMenu2DSprite
            return;
    L209df4:
        r[2].ud[0] = 0x60;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[2].ud[0] = 0x58;
        word(call, call.sp() + 0xb4) = r[2].uw[0];
        r[3].ud[0] = 0x10;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        word(call, call.sp() + 0xbc) = r[3].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x86);
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] + 0x8);
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        word(call, call.sp() + 0xa8) = r[3].uw[0];
        word(call, call.sp() + 0xac) = r[3].uw[0];
        r[4].ud[0] = sx(w.btStatus2Texture);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x209e40)) // DrawMenu2DSprite
            return;
    L209e40:
        r[18].ud[0] = sx(r[20].uw[0] + 0xa2);
        r[4] = r[17];
        if (call.callGuest(8, 0x22df00, 0x209e50)) // GetNumberKeta
            return;
    L209e50:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[6].ud[0] = sx(r[16].uw[0] + 0x8);
        r[4] = r[17];
        r[5] = r[18];
        r[7].ud[0] = sx(world().stayTexture);
        r[2].ud[0] = 0x290000;
        r[8].ud[0] = 0x292b20;
        r[9].ud[0] = 2;
        r[10] = r[19];
        if (call.callGuest(8, 0x217dc0, 0x209e88)) // DrawMenuNumber
            return;
    L209e88:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2937b0;
        r[4].ud[0] = sx(call.sp() + 0xc8);
        r[3].ud[0] = dword(call, r[2].uw[0]);
        f[0] = escapeHelpMes(call.ram).lang45Mes;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(escapeHelpMes(call.ram).lang6Mes));
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        half(call, r[4].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(commonMenuMes1(call.ram).mesId);
        r[2].ud[0] = sx(world().menuLanguage);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc8)));
        if (r[3].ud[0] != r[5].ud[0])
        {
            r[2].ud[0] = 0x113;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).textVar0 = r[2].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0b90;
            if (call.callGuest(8, 0x150550, 0x209ee8)) // ClsMes::MakeMesWin
                return;
        }
    L209ee8:
        r[2].ud[0] = sx(world().menuLanguage);
        if (sd(r[2].ud[0]) > 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x10);
            r[2].ud[0] = sx(r[20].uw[0] + 0x38);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).line0X = r[2].uw[0];
            r[2].ud[0] = sx(r[16].uw[0] - 0x14);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).line0Y = r[2].uw[0];
            r[2].ud[0] = sx(r[20].uw[0] + 0x3c);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).line1X = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).line1Y = r[16].uw[0];
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x209f34)) // MenuTextureReload
            return;
    L209f34:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).alpha = r[19].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes1(call.ram).fitToText = 0;
        r[5].ud[0] = sx(r[20].uw[0] + 0x38);
        r[6].ud[0] = sx(r[16].uw[0] - 0x10);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x22cea0, 0x209f5c)) // DrawMenuClsMes
            return;
    L209f5c:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x209cc0, 0x209d2c, 0x209d3c, 0x209d64, 0x209d84, 0x209d94, 0x209dac, 0x209df4, 0x209e40, 0x209e50,
               0x209e88, 0x209ee8, 0x209f34, 0x209f5c);

    // void ExistItemMenu(): the item menu left: its models and textures freed.
    DC_ROUTINE(0x202c90, "ExistItemMenu__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x202cd0: goto L202cd0;
        case 0x202ce0: goto L202ce0;
        case 0x202ce8: goto L202ce8;
        case 0x202d24: goto L202d24;
        case 0x202cf4: goto L202cf4;
        case 0x202d3c: goto L202d3c;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0x290000;
        r[3].ud[0] = 0x2934b8;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = dword(call, r[3].uw[0]);
        f[0] = existItemList(call.ram).endMark;
        dword(call, r[4].uw[0]) = r[2].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        r[2].ud[0] = sx(w.menuWeaponModel);
        word(call, call.sp() + 0x20) = r[2].uw[0];
        r[2].ud[0] = sx(w.menuTexture);
        word(call, call.sp() + 0x24) = r[2].uw[0];
        if (call.callGuest(8, 0x22d130, 0x202cd0)) // MenuTextureDelete
            return;
    L202cd0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x202ce0)) // CTextureManager::CleanUpTextureList
            return;
    L202ce0:
        if (call.callGuest(8, 0x1f58a0, 0x202ce8)) // BtlMenuTexBlockEnter
            return;
    L202ce8:
        r[16] = {};
        goto L202d28;
    L202cf4:
        r[3].ud[0] = sx(world().menuUserStatus);
        r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x4340)));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L202d24;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x20bfb0, 0x202d24)) // EquipDefaultWeapon
            return;
    L202d24:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L202d28:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x202cf4))
                return;
            goto L202cf4;
        }
        if (call.callGuest(8, 0x1f7200, 0x202d3c)) // ForBackMenu
            return;
    L202d3c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x202c90, 0x202cd0, 0x202ce0, 0x202ce8, 0x202d24, 0x202cf4, 0x202d3c);

    // int ItemTrushKey(int *, int *, int): the trash dialog's keys.
    DC_ROUTINE(0x201e30, "ItemTrushKey__FPiPii", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x201e70: goto L201e70;
        case 0x201edc: goto L201edc;
        case 0x201f04: goto L201f04;
        case 0x201f38: goto L201f38;
        case 0x201f88: goto L201f88;
        case 0x201f50: goto L201f50;
        case 0x201fec: goto L201fec;
        case 0x201fe0: goto L201fe0;
        case 0x20207c: goto L20207c;
        case 0x2020e4: goto L2020e4;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[6];
        r[16] = {};
        r[1].ud[0] = 0x1da0000;
        r[17].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
        r[2].ud[0] = sx(w.menuHaveData);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x231e20, 0x201e70)) // WhatIsKindofItem
            return;
    L201e70:
        r[3].ud[0] = sx(w.menuHaveData);
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
        r[3].ud[0] = 2;
        if (r[17].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[17].ud[0] != r[3].ud[0])
            {
                if (r[17].ud[0] != 0)
                {
                    goto L2020f4;
                }
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[2].ud[0] != r[3].ud[0])
                        goto L2020f4;
                }
                r[3].ud[0] = sx(w.menuItems);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[3].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0xe);
                r[2].ud[0] = 0x1da0000;
                r[5].ud[0] = 0x1d9ec50;
                if (call.callGuest(8, 0x22e4e0, 0x201edc)) // MenuDataSwap
                    return;
            L201edc:
                r[3].ud[0] = sx(w.menuItems);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[3].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1d9ec52;
                r[5].ud[0] = sx(r[3].uw[0] + 0xdc);
                if (call.callGuest(8, 0x22e4e0, 0x201f04)) // MenuDataSwap
                    return;
            L201f04:
                r[16].ud[0] = 1;
                goto L2020f4;
            }
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] != r[3].ud[0])
                    goto L2020f4;
            }
            r[16].ud[0] = sx(0xffffffff);
            r[4].ud[0] = r[18].ud[0] << 48;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
            if (call.callGuest(8, 0x231e90, 0x201f38)) // WhoIsWeaponEquip
                return;
        L201f38:
            r[17] = r[2];
            if (sd(r[17].ud[0]) < 0)
            {
                r[3] = {};
                goto L201f98;
            L201f50:
                r[4].ud[0] = sx(world().menuUserStatus);
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + 0x450c);
                r[19].ud[0] = sx(r[2].uw[0] + 0x9b0);
                if (r[19].ud[0] != 0)
                {
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    r[2].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x1d0f50, 0x201f88)) // GetWeaponData
                            return;
                    L201f88:
                        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xa)));
                        goto L201fd0;
                    }
                }
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L201f98:
                r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x201f50))
                        return;
                    goto L201f50;
                }
            }
            else
            {
                r[3].ud[0] = sx(world().menuUserStatus);
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + 0x450c);
                r[19].ud[0] = sx(r[2].uw[0] + 0x9b0);
                if (r[19].ud[0] != 0)
                {
                    r[16] = r[17];
                }
            }
        L201fd0:
            r[20] = {};
            r[21] = {};
            goto L202010;
        L201fe0:
            r[4] = r[21];
            if (call.callGuest(8, 0x1f3da0, 0x201fec)) // GetDefaultWeaponNo
                return;
        L201fec:
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).haveWepNo));
            if (r[3].ud[0] == r[2].ud[0])
                goto L202008;
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            if (r[3].ud[0] == r[2].ud[0])
            {
            L202008:
                r[20].ud[0] = 1;
            }
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L202010:
            r[2].ud[0] = sd(r[21].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x201fe0))
                    return;
                goto L201fe0;
            }
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).word17C);
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3] = {};
            }
            if (r[20].ud[0] != 0)
            {
                r[3] = {};
            }
            if (sd(r[17].ud[0]) >= 0)
            {
                if (r[16].ud[0] != r[17].ud[0])
                {
                    if (sd(r[16].ud[0]) >= 0)
                    {
                        r[3] = {};
                    }
                }
            }
            if (r[3].ud[0] != 0)
            {
                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                r[4] = r[19];
                r[2].ud[0] = 0x1da0000;
                r[5].ud[0] = 0x1d9ec54;
                if (call.callGuest(8, 0x22e540, 0x20207c)) // MenuDataSwap
                    return;
            L20207c:
                r[2].ud[0] = sx(w.menuHaveData);
                DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                half(call, r[19].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                r[16].ud[0] = 1;
                goto L2020f4;
            }
            r[16] = {};
        }
        else
        {
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] != r[3].ud[0])
                    goto L2020f4;
            }
            r[2].ud[0] = sx(world().menuUserStatus);
            r[3].ud[0] = sx(r[2].uw[0] + 0x504);
            r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
            r[2].ud[0] = sx(r[20].uw[0] << 5);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] + 0x500);
            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x500)));
            r[4] = r[17];
            r[2].ud[0] = 0x1da0000;
            r[5].ud[0] = 0x1d9ed4c;
            if (call.callGuest(8, 0x22e5d0, 0x2020e4)) // MenuDataSwap
                return;
        L2020e4:
            r[2].ud[0] = sx(w.menuHaveData);
            DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
            DC_FIELD(AttachList, itemId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
            r[16].ud[0] = 1;
        }
    L2020f4:
        r[2] = r[16];
        call.close(0x70, saves);
    }
    DC_RESUMES(0x201e30, 0x201e70, 0x201edc, 0x201f04, 0x201f38, 0x201f88, 0x201f50, 0x201fec, 0x201fe0, 0x20207c,
               0x2020e4);

    // int CheckItemThrow(int *, int *): whether the item can be thrown.
    DC_ROUTINE(0x20f4d0, "CheckItemThrow__FPiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        switch (call.from)
        {
        case 0x20f4ec: goto L20f4ec;
        case 0x20f554: goto L20f554;
        case 0x20f5c8: goto L20f5c8;
        default: break;
        }
        r[2] = {};
        r[6] = {};
        r[3].ud[0] = sx(w.menuUserStatus);
        r[9].ud[0] = sx(r[3].uw[0] + 0x4360);
        r[3] = {};
        goto L20f53c;
    L20f4ec:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[9].uw[0])));
        r[7].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] << 1);
        r[7].ud[0] = sx(r[7].uw[0] + r[9].uw[0]);
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xe)));
        r[7].ud[0] = sd(r[8].ud[0]) < 132 ? 1 : 0;
        if (r[7].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            if (r[4].ud[0] != 0)
            {
                r[7].ud[0] = sx(r[3].uw[0] << 2);
                r[7].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
                word(call, r[7].uw[0]) = r[8].uw[0];
            }
            if (r[5].ud[0] != 0)
            {
                r[7].ud[0] = sx(r[3].uw[0] << 2);
                r[7].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
                word(call, r[7].uw[0]) = 0;
            }
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L20f53c:
        r[7].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20f4ec))
                return;
            goto L20f4ec;
        }
        r[3] = {};
        goto L20f5a4;
    L20f554:
        r[8].ud[0] = sx(w.menuUserStatus);
        r[7].ud[0] = 0xaa8;
        r[7].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[7].uw[0]);
        r[7].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
        r[9].ud[0] = sx(r[7].uw[0] + 0x450c);
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x4ebc)));
        r[7].ud[0] = sd(r[8].ud[0]) < 257 ? 1 : 0;
        if (r[7].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            if (r[4].ud[0] != 0)
            {
                word(call, r[4].uw[0] + 0xc) = r[8].uw[0];
            }
            if (r[5].ud[0] == 0)
                goto L20f5b0;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[9].uw[0] + 0x9b2)));
            word(call, r[5].uw[0] + 0xc) = r[3].uw[0];
        }
        else
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L20f5a4:
            r[7].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[7].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x20f554))
                    return;
                goto L20f554;
            }
        }
    L20f5b0:
        r[3].ud[0] = sx(w.menuUserStatus);
        r[10].ud[0] = sx(r[3].uw[0] + 0x504);
        r[10].ud[0] = sx(r[10].uw[0] + 0x7ff8);
        r[3] = {};
        goto L20f660;
    L20f5c8:
        r[11].ud[0] = sx(r[3].uw[0] << 5);
        r[7].ud[0] = sx(r[11].uw[0] + r[10].uw[0]);
        r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x500)));
        r[7].ud[0] = sd(r[9].ud[0]) < 81 ? 1 : 0;
        if (r[7].ud[0] == 0)
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            if (r[4].ud[0] != 0)
            {
                r[7].ud[0] = sx(r[3].uw[0] << 2);
                r[7].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
                word(call, r[7].uw[0] + 0x10) = r[9].uw[0];
            }
            if (r[5].ud[0] != 0)
            {
                r[7].ud[0] = sd(r[9].ud[0]) < 91 ? 1 : 0;
                if (r[7].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[9].ud[0]) < 95 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[8].ud[0] = sx(r[11].uw[0] + r[10].uw[0]);
                        r[7].ud[0] = sx(r[9].uw[0] << 1);
                        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
                        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x452)));
                        r[7].ud[0] = sx(r[3].uw[0] << 2);
                        r[7].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
                        word(call, r[7].uw[0] + 0x10) = r[8].uw[0];
                    }
                }
            }
            if (r[5].ud[0] != 0)
            {
                r[7].ud[0] = 0x5a;
                if (r[9].ud[0] == r[7].ud[0])
                {
                    r[7].ud[0] = sx(r[11].uw[0] + r[10].uw[0]);
                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x502)));
                    r[7].ud[0] = sx(r[3].uw[0] << 2);
                    r[7].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
                    word(call, r[7].uw[0] + 0x10) = r[8].uw[0];
                }
            }
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L20f660:
        r[7].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20f5c8))
                return;
            goto L20f5c8;
        }
        if (sd(r[6].ud[0]) > 0)
        {
            r[2].ud[0] = 1;
        }
        return;
    }
    DC_RESUMES(0x20f4d0, 0x20f4ec, 0x20f554, 0x20f5c8);

    // int DngActItemModelReadStart(R *): the held item's model read started.
    DC_ROUTINE(0x22a210, "DngActItemModelReadStart__FP1", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22a254: goto L22a254;
        case 0x22a26c: goto L22a26c;
        case 0x22a278: goto L22a278;
        case 0x22a2b4: goto L22a2b4;
        case 0x22a2c8: goto L22a2c8;
        case 0x22a2dc: goto L22a2dc;
        case 0x22a2f0: goto L22a2f0;
        case 0x22a320: goto L22a320;
        case 0x22a284: goto L22a284;
        default: break;
        }
        call.open(0xf0, saves);
        word(call, call.sp() + 0xec) = 0;
        r[2].ud[0] = sx(w.menuUserStatus);
        r[19].ud[0] = sx(r[2].uw[0] + 0x4360);
        if (r[19].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            if (call.callGuest(8, 0x22bc00, 0x22a254)) // MenuCalcBufAlignment
                return;
        L22a254:
            r[16] = r[2];
            r[17].ud[0] = sx(r[16].uw[0] + 0x7a18);
            r[17].ud[0] = sx(r[17].uw[0] + 0x7ff8);
            r[4] = r[17];
            if (call.callGuest(8, 0x22bc00, 0x22a26c)) // MenuCalcBufAlignment
                return;
        L22a26c:
            r[17] = r[2];
            if (call.callGuest(8, 0x13ecc0, 0x22a278)) // StartReadBG
                return;
        L22a278:
            r[18] = {};
            goto L22a358;
        L22a284:
            r[2].ud[0] = sx(r[18].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[20].ud[0] = sx(r[2].uw[0] + 0x2);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
            r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f020;
                r[5] = r[16];
                if (call.callGuest(8, 0x104698, 0x22a2b4)) // printf
                    return;
            L22a2b4:
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29f030;
                r[5] = r[17];
                if (call.callGuest(8, 0x104698, 0x22a2c8)) // printf
                    return;
            L22a2c8:
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1b7120, 0x22a2dc)) // BtGetItemNamePath
                    return;
            L22a2dc:
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0xec);
                if (call.callGuest(8, 0x13eab0, 0x22a2f0)) // LoadFileBG
                    return;
            L22a2f0:
                r[2].ud[0] = sx(word(call, call.sp() + 0xec));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 6);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5] = r[17];
                r[6].ud[0] = sx(call.sp() + 0xec);
                if (call.callGuest(8, 0x13eab0, 0x22a320)) // LoadFileBG
                    return;
            L22a320:
                r[2].ud[0] = sx(word(call, call.sp() + 0xec));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] << 6);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                half(call, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L22a358:
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x22a284))
                    return;
                goto L22a284;
            }
            r[2] = {};
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x22a210, 0x22a254, 0x22a26c, 0x22a278, 0x22a2b4, 0x22a2c8, 0x22a2dc, 0x22a2f0, 0x22a320, 0x22a284);

    // int DngActItemModelBuild(int): the held item's model built; 1 when done.
    DC_ROUTINE(0x22a390, "DngActItemModelBuild__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22a3c8: goto L22a3c8;
        case 0x22a3e0: goto L22a3e0;
        case 0x22a3d8: goto L22a3d8;
        case 0x22a3f8: goto L22a3f8;
        case 0x22a474: goto L22a474;
        case 0x22a484: goto L22a484;
        case 0x22a4e8: goto L22a4e8;
        case 0x22a510: goto L22a510;
        case 0x22a530: goto L22a530;
        case 0x22a44c: goto L22a44c;
        default: break;
        }
        call.open(0xb0, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x13ee30, 0x22a3c8)) // ReadBGSync
            return;
    L22a3c8:
        if (r[2].ud[0] != 0)
        {
            if (r[16].ud[0] != 0)
            {
            L22a3d8:
                if (call.callGuest(8, 0x13ee30, 0x22a3e0)) // ReadBGSync
                    return;
            L22a3e0:
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x22a3d8))
                        return;
                    goto L22a3d8;
                }
                goto L22a404;
            }
            if (call.callGuest(8, 0x13ece0, 0x22a3f8)) // ReadBG
                return;
        L22a3f8:
            r[2] = {};
        }
        else
        {
        L22a404:
            r[5].ud[0] = sx(w.menuUserStatus);
            r[2].ud[0] = 0x290000;
            r[4].ud[0] = 0x2942c0;
            r[3].ud[0] = sx(call.sp() + 0xa0);
            r[2].ud[0] = dword(call, r[4].uw[0]);
            f[0] = actItemNoInit(call.ram).item2;
            dword(call, r[3].uw[0]) = r[2].ud[0];
            word(call, r[3].uw[0] + 0x8) = f[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CDngStatusData, slotItem0, call.ram, r[5].uw[0])));
            word(call, call.sp() + 0xa0) = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CDngStatusData, slotItem1, call.ram, r[5].uw[0])));
            word(call, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CDngStatusData, slotItem2, call.ram, r[5].uw[0])));
            word(call, call.sp() + 0xa8) = r[2].uw[0];
            r[18] = {};
            r[19] = {};
            goto L22a558;
        L22a44c:
            r[21].ud[0] = sx(r[19].uw[0] << 2);
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[22].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
            r[2].ud[0] = sd(r[22].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[20].ud[0] = sx(r[18].uw[0] << 1);
                r[4] = r[20];
                if (call.callGuest(8, 0x13ec60, 0x22a474)) // GetReadBGFile
                    return;
            L22a474:
                r[16] = r[2];
                r[4].ud[0] = sx(r[20].uw[0] + 0x1);
                if (call.callGuest(8, 0x13ec60, 0x22a484)) // GetReadBGFile
                    return;
            L22a484:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                if (r[16].ud[0] != 0)
                {
                    r[30].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                }
                if (r[2].ud[0] != 0)
                {
                    r[23].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
                    r[17].ud[0] = sx(word(call, r[2].uw[0] + 0x90));
                }
                if (r[16].ud[0] != 0)
                {
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec7888;
                        r[16].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[5].ud[0] = sx(word(call, r[16].uw[0]));
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[5].ud[0] != r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1ec0000;
                            r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                            if (call.callGuest(8, 0x1d4770, 0x22a4e8)) // CMainItemModel::DeleteModel
                                return;
                        L22a4e8:
                            r[2].ud[0] = sx(0xffffffff);
                            word(call, r[16].uw[0]) = r[2].uw[0];
                        }
                        r[5].ud[0] = sx(word(call, r[16].uw[0]));
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[5].ud[0] != r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1ec0000;
                            r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                            if (call.callGuest(8, 0x1d4770, 0x22a510)) // CMainItemModel::DeleteModel
                                return;
                        }
                    L22a510:
                        r[1].ud[0] = 0x1ec0000;
                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                        r[5] = r[22];
                        r[6] = r[30];
                        r[7] = r[23];
                        r[8] = r[17];
                        if (call.callGuest(8, 0x1d45e0, 0x22a530)) // CMainItemModel::SetCashModel
                            return;
                    L22a530:
                        word(call, r[16].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec7898;
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        word(call, r[2].uw[0]) = 0;
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec7878;
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        word(call, r[2].uw[0]) = r[22].uw[0];
                    }
                }
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L22a558:
            r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x22a44c))
                    return;
                goto L22a44c;
            }
            r[2].ud[0] = 1;
        }
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x22a390, 0x22a3c8, 0x22a3e0, 0x22a3d8, 0x22a3f8, 0x22a474, 0x22a484, 0x22a4e8, 0x22a510, 0x22a530,
               0x22a44c);

    // void DrawDontSetItemMark(int, int, int, int, int): the can't-set mark drawn.
    DC_ROUTINE(0x22d4c0, "DrawDontSetItemMark__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22d538: goto L22d538;
        case 0x22d584: goto L22d584;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[10] = r[6];
        r[9] = r[7];
        r[16] = r[8];
        r[3].ud[0] = sx(r[10].uw[0] - 0x1f);
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L22d500;
        r[3].ud[0] = sx(r[9].uw[0] - 0x1);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
        L22d500:
        }
        else
        {
            word(call, call.sp() + 0x54) = r[5].uw[0];
            r[2].ud[0] = 0x20;
            word(call, call.sp() + 0x58) = r[2].uw[0];
            r[2].ud[0] = 0xc0;
            word(call, call.sp() + 0x5c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x54);
            r[5].ud[0] = sx(call.sp() + 0x5c);
            r[6].ud[0] = sx(call.sp() + 0x58);
            r[7] = r[10];
            r[8] = r[9];
            if (call.callGuest(8, 0x22de80, 0x22d538)) // MenuTextureClip
                return;
        L22d538:
            r[4].ud[0] = sx(word(call, call.sp() + 0x58));
            r[3].ud[0] = sx(word(call, call.sp() + 0x5c));
            r[2].ud[0] = 0x13c;
            word(call, call.sp() + 0x40) = r[2].uw[0];
            word(call, call.sp() + 0x44) = r[3].uw[0];
            r[2].ud[0] = 0x20;
            word(call, call.sp() + 0x48) = r[2].uw[0];
            word(call, call.sp() + 0x4c) = r[4].uw[0];
            r[3].ud[0] = sx(word(call, call.sp() + 0x54));
            word(call, call.sp() + 0x30) = r[17].uw[0];
            word(call, call.sp() + 0x34) = r[3].uw[0];
            word(call, call.sp() + 0x38) = r[2].uw[0];
            word(call, call.sp() + 0x3c) = r[4].uw[0];
            r[4].ud[0] = sx(w.perBrdTexture);
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[6].ud[0] = sx(call.sp() + 0x40);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x22d584)) // DrawMenu2DSprite
                return;
        }
    L22d584:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x22d4c0, 0x22d538, 0x22d584);

    // int DngActiveItemTextureCopy(): the active items' textures copied to the menu.
    DC_ROUTINE(0x22a5a0, "DngActiveItemTextureCopy__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22a614: goto L22a614;
        case 0x22a678: goto L22a678;
        case 0x22a5f4: goto L22a5f4;
        default: break;
        }
        call.open(0x40, saves);
        r[2].ud[0] = sx(world().dunStatus);
        r[17].ud[0] = sx(r[2].uw[0] + 0x4360);
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2942d0;
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[3].ud[0] = dword(call, r[2].uw[0]);
            r[2].ud[0] = itemIconName(call.ram).terminator;
            dword(call, r[4].uw[0]) = r[3].ud[0];
            byte(call, r[4].uw[0] + 0x8) = static_cast<uint8_t>(r[2].uw[0]);
            r[16] = {};
            goto L22a67c;
        L22a5f4:
            r[2].ud[0] = sx(r[16].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
            r[2].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x1d0dd0, 0x22a614)) // GetCommonItemInfo
                    return;
            L22a614:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
                    if (sd(r[3].ud[0]) >= 0)
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = r[3].ud[0] & 0x7;
                            if (sd(r[3].ud[0]) < 0)
                            {
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                                }
                            }
                            r[5].ud[0] = sx(r[2].uw[0] << 5);
                            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3));
                            r[6].ud[0] = sx(r[2].uw[0] << 5);
                            r[2].ud[0] = sx(r[16].uw[0] << 5);
                            r[8].ud[0] = sx(r[2].uw[0] + 0x20);
                            r[4].ud[0] = sx(call.sp() + 0x30);
                            r[2].ud[0] = 0x2a0000;
                            r[7].ud[0] = 0x29f040;
                            r[9] = {};
                            if (call.callGuest(8, 0x1b1ef0, 0x22a678)) // setItemToReserved
                                return;
                        }
                    }
                }
            }
        L22a678:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L22a67c:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x22a5f4))
                    return;
                goto L22a5f4;
            }
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22a5a0, 0x22a614, 0x22a678, 0x22a5f4);

    // int DngActiveWeaponTextureCopy(): the weapons' textures copied to the menu.
    DC_ROUTINE(0x22a6b0, "DngActiveWeaponTextureCopy__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22a700: goto L22a700;
        case 0x22a764: goto L22a764;
        case 0x22a7b8: goto L22a7b8;
        case 0x22a750: goto L22a750;
        default: break;
        }
        call.open(0x40, saves);
        r[5].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
        r[3].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7660));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[16].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        if (call.callGuest(8, 0x1f3da0, 0x22a700)) // GetDefaultWeaponNo
            return;
    L22a700:
        r[3].ud[0] = 0x290000;
        r[5].ud[0] = 0x2942e0;
        r[4].ud[0] = sx(call.sp() + 0x28);
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[0] = weaponTexPos(call.ram).slot2Pos;
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x38);
        f[0] = gpWord(call, -0x7658);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7654))));
        word(call, r[4].uw[0]) = f[0];
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        half(call, call.sp() + 0x38) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x1);
        half(call, call.sp() + 0x3a) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, call.sp() + 0x3c) = static_cast<uint16_t>(r[2].uw[0]);
        r[16] = {};
        goto L22a7bc;
    L22a750:
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x38)));
        if (call.callGuest(8, 0x1d0dd0, 0x22a764)) // GetCommonItemInfo
            return;
    L22a764:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
            r[2].ud[0] = r[3].ud[0] & 0x7;
            if (sd(r[3].ud[0]) < 0)
            {
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                }
            }
            r[5].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3));
            r[6].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x28)));
            r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2a)));
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[2].ud[0] = 0x2a0000;
            r[7].ud[0] = 0x29f040;
            if (call.callGuest(8, 0x1b1ef0, 0x22a7b8)) // setItemToReserved
                return;
        }
    L22a7b8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L22a7bc:
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22a750))
                return;
            goto L22a750;
        }
        r[2].ud[0] = 1;
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22a6b0, 0x22a700, 0x22a764, 0x22a7b8, 0x22a750);

    // ItemMenuModeKey(): it calls CGamePad::Down.
    DC_ROUTINE(0x2063e0, "ItemMenuModeKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x206448: goto L206448;
        case 0x206504: goto L206504;
        case 0x2065e4: goto L2065e4;
        case 0x2066a0: goto L2066a0;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(call.gpRelative(-0x77d8));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = r[2].uw[0];
            }
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x206448)) // CGamePad::Down
            return;
    L206448:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L2064dc;
                    }
                }
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = 0;
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).mode = static_cast<uint16_t>(0);
                goto L2064f0;
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = r[2].uw[0];
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            if (sd(r[2].ud[0]) < 0)
            {
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = 0;
                goto L2064f0;
            L2064dc:
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).mode = static_cast<uint16_t>(0);
            }
        }
    L2064f0:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x206504)) // CGamePad::Down
            return;
    L206504:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            if (r[3].ud[0] == 0)
                goto L2065a0;
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L2065c4;
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x1da0000;
            itemMenuMode(call.ram).boardCursor = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = 0x1d9ebfe;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = r[2].uw[0];
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            if (sd(r[2].ud[0]) < 0)
            {
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = 0;
                goto L2065d0;
            L2065a0:
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 2;
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
                    goto L2065d0;
                }
            L2065c4:
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
            }
        }
    L2065d0:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x8000;
        if (call.callGuest(8, 0x12b870, 0x2065e4)) // CGamePad::Down
            return;
    L2065e4:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L20668c;
                        }
                        r[1].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                            goto L20668c;
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1da0000;
                        itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                        goto L20668c;
                    }
                    r[2].ud[0] = 2;
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
                    goto L20668c;
                }
                r[2].ud[0] = 3;
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
                goto L20668c;
            }
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1da0000;
            itemMenuMode(call.ram).boardCursor = 0;
        }
    L20668c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x2066a0)) // CGamePad::Down
            return;
    L2066a0:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            r[5].ud[0] = 1;
            if (r[2].ud[0] != r[5].ud[0])
            {
                r[4].ud[0] = 3;
                if (r[2].ud[0] != r[4].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = 5;
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                goto L2067dc;
                            }
                            r[3].ud[0] = 4;
                            r[1].ud[0] = 0x1da0000;
                            itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[3].uw[0]);
                            r[1].ud[0] = 0x1da0000;
                            itemMenuMode(call.ram).boardPage = r[5].uw[0];
                            r[1].ud[0] = 0x1da0000;
                            r[4].ud[0] = sx(itemMenuMode(call.ram).boardScroll);
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[1].ud[0] = 0x1da0000;
                            itemMenuMode(call.ram).boardCursor = r[3].uw[0];
                            goto L2067dc;
                        }
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                        r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                            r[1].ud[0] = 0x1da0000;
                            itemMenuMode(call.ram).boardCursor = r[3].uw[0];
                            goto L2067dc;
                        }
                        r[3].ud[0] = 4;
                        r[1].ud[0] = 0x1da0000;
                        itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[3].uw[0]);
                        r[1].ud[0] = 0x1da0000;
                        itemMenuMode(call.ram).boardPage = r[5].uw[0];
                        r[1].ud[0] = 0x1da0000;
                        r[4].ud[0] = sx(itemMenuMode(call.ram).boardScroll);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[1].ud[0] = 0x1da0000;
                        itemMenuMode(call.ram).boardCursor = r[3].uw[0];
                        goto L2067dc;
                    }
                    r[1].ud[0] = 0x1da0000;
                    itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[4].uw[0]);
                    goto L2067dc;
                }
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[5].uw[0]);
            }
            else
            {
                r[3].ud[0] = 4;
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardPage = r[5].uw[0];
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(itemMenuMode(call.ram).boardScroll);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] + 0x5);
                r[1].ud[0] = 0x1da0000;
                itemMenuMode(call.ram).boardCursor = r[3].uw[0];
            }
        L2067dc:
            r[3].ud[0] = 5;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
                r[3].ud[0] = 4;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = 0x290000;
                    r[3].ud[0] = 0x293560;
                    r[4].ud[0] = sx(call.sp() + 0x10);
                    lq(call.ram, r[3].uw[0], &r[3]);
                    sq(call.ram, r[4].uw[0], &r[3]);
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                    r[4].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[3].ud[0] = 1;
                    r[4].ud[0] = sx(r[3].uw[0] << (r[4].uw[0] & 31));
                    r[1].ud[0] = 0x1da0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).categoryBits));
                    r[3].ud[0] = r[3].ud[0] & r[4].ud[0];
                    if (r[3].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).weaponFlag));
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
                            r[1].ud[0] = 0x1da0000;
                            itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                            r[1].ud[0] = 0x1da0000;
                            r[4].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
                            r[1].ud[0] = 0x1da0000;
                            r[2].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
                            r[3].ud[0] = sx(r[2].uw[0] << 1);
                            r[2].ud[0] = 0x1da0000;
                            r[2].ud[0] = 0x1d9ebfe;
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                itemMenuMode(call.ram).boardCursor = r[2].uw[0];
                            }
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1da0000;
                            itemMenuMode(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
                        }
                    }
                }
            }
        }
        r[2] = {};
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2063e0, 0x206448, 0x206504, 0x2065e4, 0x2066a0);

    // MenuCharaPolyDraw(): it calls SetNowCharaMotionNo, SetItemMenuColor, CCharacter::Step, CCharacter::ClothStep,
    // CCharacter::Draw, SetItemMenuOldAmbient.
    DC_ROUTINE(0x206ab0, "MenuCharaPolyDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x206ac8: goto L206ac8;
        case 0x206ad8: goto L206ad8;
        case 0x206ae8: goto L206ae8;
        case 0x206b0c: goto L206b0c;
        case 0x206b1c: goto L206b1c;
        case 0x206b24: goto L206b24;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
        if (call.callGuest(8, 0x20def0, 0x206ac8)) // SetNowCharaMotionNo
            return;
    L206ac8:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
        if (call.callGuest(8, 0x20e020, 0x206ad8)) // SetItemMenuColor
            return;
    L206ad8:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        if (call.callGuest(8, 0x138530, 0x206ae8)) // CCharacter::Step
            return;
    L206ae8:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).chara));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90480;
            r[5] = {};
            if (call.callGuest(8, 0x138e50, 0x206b0c)) // CCharacter::ClothStep
                return;
        }
    L206b0c:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        if (call.callGuest(8, 0x139310, 0x206b1c)) // CCharacter::Draw
            return;
    L206b1c:
        if (call.callGuest(8, 0x20e170, 0x206b24)) // SetItemMenuOldAmbient
            return;
    L206b24:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x206ab0, 0x206ac8, 0x206ad8, 0x206ae8, 0x206b0c, 0x206b1c, 0x206b24);

    // DrawIconParts(int, int, int, int, int, int, int): it calls GetCommonItemInfo, RetCTex, MenuTextureClip,
    // GetVif1Packet, set2DSprite, DrawMenu2DSprite, DrawAttachNumberOrWeapon.
    DC_ROUTINE(0x22d5a0, "DrawIconParts__Fiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x22d618: goto L22d618;
        case 0x22d644: goto L22d644;
        case 0x22d674: goto L22d674;
        case 0x22d6b8: goto L22d6b8;
        case 0x22d6f0: goto L22d6f0;
        case 0x22d724: goto L22d724;
        case 0x22d74c: goto L22d74c;
        default: break;
        }
        call.open(0xd0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[23] = r[10];
        r[3].ud[0] = sx(r[19].uw[0] - 0x1f);
        r[3].ud[0] = sd(r[20].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L22d604;
        r[3].ud[0] = sx(r[18].uw[0] - 0x1);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
        L22d604:
        }
        else
        {
            word(call, call.sp() + 0xc0) = r[20].uw[0];
            if (call.callGuest(8, 0x1d0dd0, 0x22d618)) // GetCommonItemInfo
                return;
        L22d618:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[4].ud[0] = r[22].ud[0] << 48;
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
                    r[5].ud[0] = sx(call.sp() + 0xc4);
                    r[6].ud[0] = sx(call.sp() + 0xc8);
                    if (call.callGuest(8, 0x22dd90, 0x22d644)) // RetCTex
                        return;
                L22d644:
                    r[16] = r[2];
                    if (r[16].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x20;
                        word(call, call.sp() + 0xcc) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0xc0);
                        r[5].ud[0] = sx(call.sp() + 0xc8);
                        r[6].ud[0] = sx(call.sp() + 0xcc);
                        r[7] = r[19];
                        r[8] = r[18];
                        if (call.callGuest(8, 0x22de80, 0x22d674)) // MenuTextureClip
                            return;
                    L22d674:
                        r[4].ud[0] = sx(word(call, call.sp() + 0xcc));
                        r[3].ud[0] = sx(word(call, call.sp() + 0xc8));
                        r[2].ud[0] = sx(word(call, call.sp() + 0xc4));
                        word(call, call.sp() + 0x90) = r[2].uw[0];
                        word(call, call.sp() + 0x94) = r[3].uw[0];
                        r[3].ud[0] = 0x20;
                        word(call, call.sp() + 0x98) = r[3].uw[0];
                        word(call, call.sp() + 0x9c) = r[4].uw[0];
                        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
                        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[2].ud[0] = sx(r[21].uw[0] + 0x2);
                        word(call, call.sp() + 0xa0) = r[2].uw[0];
                        word(call, call.sp() + 0xa4) = r[5].uw[0];
                        word(call, call.sp() + 0xa8) = r[3].uw[0];
                        word(call, call.sp() + 0xac) = r[4].uw[0];
                        if (call.callGuest(8, 0x12e280, 0x22d6b8)) // GetVif1Packet
                            return;
                    L22d6b8:
                        r[3].ud[0] = sx(r[17].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 7));
                        r[11].ud[0] = r[3].ud[0] & 0xff;
                        r[4] = r[2];
                        r[5] = r[16];
                        r[6].ud[0] = sx(call.sp() + 0xa0);
                        r[7].ud[0] = sx(call.sp() + 0x90);
                        r[8] = {};
                        r[9] = {};
                        r[10] = {};
                        if (call.callGuest(8, 0x15c630, 0x22d6f0)) // set2DSprite
                            return;
                    L22d6f0:
                        r[3].ud[0] = sx(word(call, call.sp() + 0xcc));
                        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
                        word(call, call.sp() + 0xb0) = r[21].uw[0];
                        word(call, call.sp() + 0xb4) = r[2].uw[0];
                        r[2].ud[0] = 0x20;
                        word(call, call.sp() + 0xb8) = r[2].uw[0];
                        word(call, call.sp() + 0xbc) = r[3].uw[0];
                        r[4] = r[16];
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        r[6].ud[0] = sx(call.sp() + 0x90);
                        r[7] = r[17];
                        if (call.callGuest(8, 0x22cf20, 0x22d724)) // DrawMenu2DSprite
                            return;
                    L22d724:
                        r[4] = r[21];
                        r[5] = r[20];
                        r[6] = r[19];
                        r[7] = r[18];
                        r[8] = r[22];
                        r[9] = r[23];
                        r[10] = r[17];
                        r[11] = {};
                        if (call.callGuest(8, 0x22d780, 0x22d74c)) // DrawAttachNumberOrWeapon
                            return;
                    }
                }
            }
        }
    L22d74c:
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x22d5a0, 0x22d618, 0x22d644, 0x22d674, 0x22d6b8, 0x22d6f0, 0x22d724, 0x22d74c);

    // DrawMenuColorGradation(CRect<i> &, spRGBA *, spRGBA *, spRGBA *, spRGBA *): it calls GetVif1Packet,
    // set2DSpriteC4.
    DC_ROUTINE(0x22d3d0, "DrawMenuColorGradation__FR8CRect<i>P6spRGBAP6spRGBAP6spRGBAP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22d408: goto L22d408;
        case 0x22d428: goto L22d428;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        if (call.callGuest(8, 0x12e280, 0x22d408)) // GetVif1Packet
            return;
    L22d408:
        r[4] = r[2];
        r[5] = r[20];
        r[6] = r[19];
        r[7] = r[18];
        r[8] = r[17];
        r[9] = r[16];
        if (call.callGuest(8, 0x15e120, 0x22d428)) // set2DSpriteC4
            return;
    L22d428:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x22d3d0, 0x22d408, 0x22d428);

    // DrawMenuSideGradation(CRect<i> &, spRGBA *, spRGBA *): it calls GetVif1Packet, set2DSpriteC4.
    DC_ROUTINE(0x22d450, "DrawMenuSideGradation__FR8CRect<i>P6spRGBAP6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22d478: goto L22d478;
        case 0x22d498: goto L22d498;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (call.callGuest(8, 0x12e280, 0x22d478)) // GetVif1Packet
            return;
    L22d478:
        r[4] = r[2];
        r[5] = r[18];
        r[6] = r[17];
        r[7] = r[16];
        r[8] = r[17];
        r[9] = r[16];
        if (call.callGuest(8, 0x15e120, 0x22d498)) // set2DSpriteC4
            return;
    L22d498:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x22d450, 0x22d478, 0x22d498);
}
