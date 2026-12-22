// A weapon's damage panel in the menus (DrawWepDamageDraw): its frame, the exp bar (its gradation, the width the
// exp's share of 99), the attack number, the exp numbers ("now / max", their slashes) at the menu's texture. When
// the weapon's whp is at most a tenth of its max, or its exp is full, a frame counter runs twice as fast through a
// sine whose result the original throws away (abs of sin(n / 18) * 60, unused), wrapping past 1,000,000. That counter
// (a function static with its started byte) left guest RAM for the native world (world.h: wepDamageFrame). The
// weapon select dialog (DrawWeaponSelectDialog) too, its two pulses' counters native (world.h: weaponSelect...).
#include "dc/decomp/ps2float.h"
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr int16_t kTenth = -0x7f80;   // 0.1f (0x2A1870, .sdata)
        constexpr uint32_t kNumberRect = 0x293020;
    }

    // void DrawWepDamageDraw(RECT rect, WEAPON_HAVE *weapon, int alpha): rect by pointer in a0. s5 the weapon, s4
    // the alpha, s0/s3 x and y, s6 the whp then sp + 0xD4, s7 &rect.y, s8 the display attack, s1 the max exp,
    // s2 the exp (at most the max, at least 0).
    DC_FUNCTION(0x1f8d30, "DrawWepDamageDraw__F4RECTP11WEAPON_HAVEi", void, DrawWepDamageDraw, (Pointer<ScreenRect> rect, Pointer<WeaponHave> weapon, int alpha))
    {
        Frame<0x180> frame;
        World &w = world();
        int n = frame + 0xb0;
        Float y = asFloat(rect->y);
        Float width = asFloat(rect->width);
        Float height = asFloat(rect->height);
        *Pointer<uint32_t>(n) = rect->x;
        *Pointer<uint32_t>(n + 4) = y.bits;
        *Pointer<uint32_t>(n + 8) = width.bits;
        *Pointer<uint32_t>(n + 12) = height.bits;
        int n2 = *Pointer<uint32_t>(frame + 0xb0);
        int n3 = frame + 0xb4;
        int n4 = *Pointer<uint32_t>(n3);
        int maxWhp = int16_t(weapon->maxWhp);
        int dispVolumeForFloat = GetDispVolumeForFloat(asFloat(weapon->whp));
        int weaponMaxExp = GetWeaponMaxExp(weapon);
        int abs2 = int16_t(weapon->abs);
        if (weaponMaxExp < abs2)
            abs2 = weaponMaxExp;
        if (abs2 < 0)
            abs2 = 0;
        if (weaponMaxExp <= 0)
            weaponMaxExp = 99;
        int n5 = (abs2 << 5) + abs2;
        uint32_t n6 = ((n5 << 2) - n5) / weaponMaxExp;
        *Pointer<uint32_t>(frame + 0xf0) = 256;
        *Pointer<uint32_t>(frame + 0xf4) = 112;
        *Pointer<uint32_t>(frame + 0xf8) = 8;
        *Pointer<uint32_t>(frame + 0xfc) = 8;
        *Pointer<uint32_t>(frame + 0xe0) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0xe4) = n4;
        *Pointer<uint32_t>(frame + 0xe8) = maxWhp;
        *Pointer<uint32_t>(frame + 0xec) = 8;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0xe0, frame + 0xf0, alpha);
        if (!w.wepDamageStarted)
        {
            w.wepDamageFrame = 0;
            w.wepDamageStarted = 1;
        }
        w.wepDamageFrame++;
        if (asFloat(weapon->whp) <= asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(int16_t(weapon->maxWhp)) || weaponMaxExp == abs2)
        {
            abs(fptosi(60.0f * sinf(Float(w.wepDamageFrame) / 18.0f)));
            w.wepDamageFrame++;
            if (w.wepDamageFrame >= 0xf4241)
                w.wepDamageFrame = 0;
        }
        *Pointer<uint32_t>(frame + 0x100) = *Pointer<uint32_t>(frame + 0xb0) << 4;
        *Pointer<uint32_t>(frame + 0x104) = ((n4 - 1) >> 1) << 4;
        *Pointer<uint32_t>(frame + 0x108) = (maxWhp + 1) << 4;
        *Pointer<uint32_t>(frame + 0x10c) = 80;
        MGFillBox(frame + 0x100, 79, 79, 79, alpha & 255);
        at_1033b0(frame + 0xc0, GetGradationColorInfo2(25), 16);
        *Pointer<uint8_t>(frame + 0xcf) = alpha;
        *Pointer<uint8_t>(frame + 0xcb) = alpha;
        *Pointer<uint8_t>(frame + 0xc7) = alpha;
        *Pointer<uint8_t>(frame + 0xc3) = alpha;
        *Pointer<uint32_t>(frame + 0x110) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0x114) = n4;
        *Pointer<uint32_t>(frame + 0x118) = dispVolumeForFloat;
        *Pointer<uint32_t>(frame + 0x11c) = 8;
        DrawMenuColorGradation(frame + 0x110, frame + 0xc0, frame + 0xc4, frame + 0xc8, frame + 0xcc);
        int n7 = n4 + *Pointer<uint32_t>(frame + 0xbc);
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(kNumberRect);
        int n8 = n2 + *Pointer<uint32_t>(frame + 0xb8);
        DrawMenuNumber(maxWhp, n8, n7, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        int n9 = frame + 0xd4;
        int n10 = *Pointer<uint32_t>(n9);
        *Pointer<uint32_t>(frame + 0x130) = *Pointer<uint32_t>(frame + 0xd0) + 120;
        *Pointer<uint32_t>(frame + 0x134) = n10;
        *Pointer<uint32_t>(frame + 0x138) = 12;
        *Pointer<uint32_t>(frame + 0x13c) = 12;
        *Pointer<uint32_t>(frame + 0x120) = n8 - 32;
        *Pointer<uint32_t>(frame + 0x124) = n7;
        *Pointer<uint32_t>(frame + 0x128) = 12;
        *Pointer<uint32_t>(frame + 0x12c) = 11;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x120, frame + 0x130, alpha);
        DrawMenuNumber(dispVolumeForFloat, n8 - 32, n7, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        *Pointer<uint32_t>(n3) += 20;
        int n11 = *Pointer<uint32_t>(n3);
        *Pointer<uint32_t>(frame + 0x150) = 256;
        *Pointer<uint32_t>(frame + 0x154) = 120;
        *Pointer<uint32_t>(frame + 0x158) = 8;
        *Pointer<uint32_t>(frame + 0x15c) = 8;
        *Pointer<uint32_t>(frame + 0x140) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0x144) = n11;
        *Pointer<uint32_t>(frame + 0x148) = n6;
        *Pointer<uint32_t>(frame + 0x14c) = 8;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x140, frame + 0x150, alpha);
        int numberKeta = GetNumberKeta(weaponMaxExp);
        int n12 = n11 + *Pointer<uint32_t>(frame + 0xbc);
        int n13 = *Pointer<uint32_t>(frame + 0xb0) + (((numberKeta << 1) + numberKeta) << 3);
        DrawMenuNumber(weaponMaxExp, n13, n12, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        int n14 = n13 - (numberKeta << 4);
        int n15 = *Pointer<uint32_t>(n9);
        *Pointer<uint32_t>(frame + 0x170) = *Pointer<uint32_t>(frame + 0xd0) + 120;
        *Pointer<uint32_t>(frame + 0x174) = n15;
        *Pointer<uint32_t>(frame + 0x178) = 12;
        *Pointer<uint32_t>(frame + 0x17c) = 12;
        *Pointer<uint32_t>(frame + 0x160) = n14;
        *Pointer<uint32_t>(frame + 0x164) = n12;
        *Pointer<uint32_t>(frame + 0x168) = 12;
        *Pointer<uint32_t>(frame + 0x16c) = 11;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x160, frame + 0x170, alpha);
        DrawMenuNumber(abs2, n14, n12, w.wepStatusTexture, frame + 0xd0, 1, alpha);
    }

    // void DrawWeaponSelectDialog(int x, int y, int alpha): the weapon picked's panel at (x, y) (shaken by 2 while
    // menuLanguage is above 0): its title (the menu's texture, its row by the menu's mode 0x1D9EA7C), the weapon's
    // line, its name line (moved 40 right on screen 2), the repair line (dimmed without repair powder, item 0xB1, or
    // at full whp; pulsing by a sine when the whp is at most a tenth or it is the character's default weapon), and
    // the status lines whose bits NowWeaponStatusValue set (the third pulsing while it can build up without
    // attachments); on modes 12 and 13 a mark (btStatus2Texture). The two pulses' frame counters (function
    // statics with their started bytes, 0 past 1,000,000) left guest RAM for the native world (world.h:
    // weaponSelectRepairFrame, weaponSelectBuildFrame).
    DC_ROUTINE(0x1fc220, "DrawWeaponSelectDialog__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        constexpr uint32_t kSprite = 0x22cf20, kSpriteColor = 0x22cf90, kSinf = 0x11d8a0,
                           kFptosi = 0x1110b0, kAbs = 0x1001c8, kWrap = 0xf4241;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t at, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(at) = x;
            local(at + 4) = y;
            local(at + 8) = width;
            local(at + 0xc) = height;
        };
        // DrawMenu2DSprite(the menu's texture, sp + to, sp + from, alpha).
        const auto sprite = [&](uint32_t to, uint32_t from, uint32_t ret) {
            r[4].ud[0] = sx(world().wepStatusTexture);
            r[5].ud[0] = sx(call.sp() + to);
            r[6].ud[0] = sx(call.sp() + from);
            r[7] = r[21];
            return call.callGuest(8, kSprite, ret);
        };
        // The same tinted grey by s2 (r, g, b all s2 & 0xFF).
        const auto tinted = [&](uint32_t to, uint32_t ret) {
            r[7].ud[0] = r[18].ud[0] & 0xff;
            r[8] = r[7];
            r[9] = r[7];
            r[4].ud[0] = sx(world().wepStatusTexture);
            r[5].ud[0] = sx(call.sp() + to);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[10] = r[21];
            return call.callGuest(8, kSpriteColor, ret);
        };
        // f12 = counter / 12, for sinf.
        const auto twelfth = [&](uint32_t counter) {
            f[0] = counter;
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x41400000;
            f[0] = 0x41400000; // 12.0f
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        };
        const auto wrap = [&](int32_t &counter) {
            r[3].ud[0] = sx(static_cast<uint32_t>(counter) + 1);
            counter = static_cast<int32_t>(r[3].uw[0]);
        };
        bool second = false;
        switch (call.from)
        {
        case 0x1fc284: goto picked;
        case 0x1fc298: goto counted;
        case 0x1fc2a8: goto status;
        case 0x1fc31c: goto titled;
        case 0x1fc370: goto weaponLine;
        case 0x1fc3e8: goto nameLine;
        case 0x1fc444: goto defaulted;
        case 0x1fc4a4: second = false; goto sine;
        case 0x1fc4bc: second = false; goto truncated;
        case 0x1fc4c8: second = false; goto pulsed;
        case 0x1fc534: goto repairLine;
        case 0x1fc5b0: goto line;
        case 0x1fc5ec: goto lineDrawn;
        case 0x1fc630: goto builtUp;
        case 0x1fc63c: goto attachments;
        case 0x1fc670: second = true; goto sine;
        case 0x1fc688: second = true; goto truncated;
        case 0x1fc694: second = true; goto pulsed;
        case 0x1fc71c: goto out;
        default: break;
        }
        call.open(0x160, saves);
        r[23] = r[4];
        r[30] = r[5];
        r[21] = r[6];
        r[3] = {};
        r[2].ud[0] = sx(world().menuLanguage);
        if (sd(r[2].ud[0]) > 0)
            r[3].ud[0] = 2;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 56) >> 56);
        r[16].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
        if (call.callGuest(8, 0x1f3f00, 0x1fc284)) // GetNowSelectWeapon
            return;
    picked:
        r[19] = r[2];
        r[4].ud[0] = 0xb1;
        r[5].ud[0] = sx(world().menuItems);
        if (call.callGuest(8, 0x232130, 0x1fc298)) // GetNowItemNum
            return;
    counted:
        r[22] = r[2];
        r[4] = r[19];
        if (call.callGuest(8, 0x1fbeb0, 0x1fc2a8)) // NowWeaponStatusValue
            return;
    status:
        local(0xac) = r[2].uw[0];
        r[4].ud[0] = 0x68;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            r[4].ud[0] = sx(r[4].uw[0] + 0xa0);
        r[2].ud[0] = 0x120;
        r[3].ud[0] = 0x60;
        rect(0xe0, 0x120, r[4].uw[0], 0x60, 0x20);
        r[2].ud[0] = sx(r[17].uw[0] + 1);
        rect(0xd0, r[16].uw[0], r[2].uw[0], 0x60, 0x1f);
        r[2].ud[0] = 0x1f;
        if (sprite(0xd0, 0xe0, 0x1fc31c))
            return;
    titled:
        r[20].ud[0] = sx(call.sp() + 0xb4);
        rect(0xb0, 0x120, 0x88, 0x60, 0x20);
        r[3].ud[0] = 0x60;
        r[2].ud[0] = sx(r[17].uw[0] + 0x1b);
        rect(0xf0, r[16].uw[0], r[2].uw[0], 0x60, 0x1f);
        r[2].ud[0] = 0x1f;
        if (sprite(0xf0, 0xb0, 0x1fc370))
            return;
    weaponLine:
        word(call, r[20].uw[0]) = word(call, r[20].uw[0]) + 0x20;
        r[4] = r[16];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(wepMenu(call.ram).screen)));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            r[4].ud[0] = sx(r[16].uw[0] + 0x28);
        rect(0x110, 0x120, 0x148, 0x60, 0x20);
        r[3].ud[0] = 0x60;
        r[2].ud[0] = sx(r[17].uw[0] + 0x35);
        rect(0x100, r[4].uw[0], r[2].uw[0], 0x60, 0x1f);
        r[2].ud[0] = 0x1f;
        if (sprite(0x100, 0x110, 0x1fc3e8))
            return;
    nameLine:
        r[18].ud[0] = 0x80;
        if (sd(r[22].ud[0]) > 0)
        {
            f[1] = DC_FIELD(WeaponHave, whp, call.ram, r[19].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[19].uw[0]))));
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            const bool eq = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(eq);
            if (!eq)
                goto repairPulse;
        }
        r[18].ud[0] = 0x40;
    repairPulse:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.weaponSelectRepairStarted)));
        if (r[2].ud[0] == 0)
        {
            w.weaponSelectRepairFrame = 0;
            r[2].ud[0] = 1;
            w.weaponSelectRepairStarted = 1;
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*Ptr<uint8_t>{call.ram,
                                                                                                   0x1d9ea75})));
        if (call.callGuest(8, 0x1f3da0, 0x1fc444)) // GetDefaultWeaponNo
            return;
    defaulted:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[19].uw[0]))));
        f[1] = bozo::fmul(call.ctx, gpWord(call, kTenth), bozo::ps2f::fromInt(r[3].uw[0]));
        f[0] = DC_FIELD(WeaponHave, whp, call.ram, r[19].uw[0]);
        {
            const bool le = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(le);
            if (!le)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[19].uw[0]))));
                if (r[3].ud[0] != r[2].ud[0])
                    goto repair;
            }
        }
        if (sd(r[22].ud[0]) > 0)
        {
            twelfth(static_cast<uint32_t>(w.weaponSelectRepairFrame));
            if (call.callGuest(8, kSinf, 0x1fc4a4))
                return;
        sine:
            r[2].ud[0] = second ? 0x42200000 : 0x42480000;
            f[1] = r[2].uw[0]; // 40.0f or 50.0f
            f[12] = bozo::fmul(call.ctx, f[1], f[0]);
            if (call.callGuest(8, kFptosi, second ? 0x1fc688 : 0x1fc4bc))
                return;
        truncated:
            r[4] = r[2];
            if (call.callGuest(8, kAbs, second ? 0x1fc694 : 0x1fc4c8))
                return;
        pulsed:
            if (second)
            {
                r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                goto nextLine;
            }
            r[18].ud[0] = sx(r[2].uw[0] + 0x78);
            w.weaponSelectRepairFrame = static_cast<int32_t>(static_cast<uint32_t>(w.weaponSelectRepairFrame) + 1);
            r[2].ud[0] = sx(static_cast<uint32_t>(w.weaponSelectRepairFrame));
            r[1].ud[0] = sd(r[2].ud[0]) < kWrap ? 1 : 0;
            if (r[1].ud[0] == 0)
                w.weaponSelectRepairFrame = 0;
        }
    repair:
        r[2].ud[0] = sx(r[17].uw[0] + 0x4f);
        rect(0x120, r[16].uw[0], r[2].uw[0], 0x60, 0x1f);
        r[2].ud[0] = 0x1f;
        if (tinted(0x120, 0x1fc534))
            return;
    repairLine:
        word(call, r[20].uw[0]) = word(call, r[20].uw[0]) + 0x20;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.weaponSelectBuildStarted)));
        if (r[3].ud[0] == 0)
        {
            w.weaponSelectBuildFrame = 0;
            r[3].ud[0] = 1;
            w.weaponSelectBuildStarted = 1;
        }
        r[18].ud[0] = 0x80;
        wrap(w.weaponSelectBuildFrame);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.weaponSelectBuildFrame));
        r[1].ud[0] = sd(r[3].ud[0]) < kWrap ? 1 : 0;
        if (r[1].ud[0] == 0)
            w.weaponSelectBuildFrame = 0;
        r[3].ud[0] = sx(r[17].uw[0] + 0x69);
        r[17].ud[0] = sx(call.sp() + 0xc4);
        rect(0xc0, r[16].uw[0], r[3].uw[0], 0x60, 0x1f);
        r[3].ud[0] = 0x1f;
        r[16].ud[0] = 1;
        goto lines;
        for (;;)
        {
        line:
            r[3].ud[0] = 1;
            r[4].ud[0] = sx(1u << (r[16].uw[0] & 31));
            r[3].ud[0] = sx(local(0xac));
            r[3].ud[0] &= r[4].ud[0];
            if (r[3].ud[0] != 0)
            {
                if (tinted(0xc0, 0x1fc5ec))
                    return;
            lineDrawn:
                r[3].ud[0] = sx(word(call, r[17].uw[0]) + 0x1a);
                word(call, r[17].uw[0]) = r[3].uw[0];
            }
            word(call, r[20].uw[0]) = word(call, r[20].uw[0]) + 0x20;
            r[3].ud[0] = 2;
            if (r[16].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(word(call, r[20].uw[0]) + 0x20);
                word(call, r[20].uw[0]) = r[2].uw[0];
                local(0x15c) = 0;
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x15c);
                if (call.callGuest(8, 0x20ce70, 0x1fc630)) // WeaponStatusBuildUp
                    return;
            builtUp:
                r[4] = r[19];
                if (call.callGuest(8, 0x231fd0, 0x1fc63c)) // GetNowWeaponAttachNum
                    return;
            attachments:
                r[3].ud[0] = sx(local(0x15c));
                if (!(sd(r[3].ud[0]) <= 0 || r[2].ud[0] != 0))
                {
                    twelfth(static_cast<uint32_t>(w.weaponSelectBuildFrame));
                    second = true;
                    if (call.callGuest(8, kSinf, 0x1fc670))
                        return;
                    goto sine;
                }
            }
        nextLine:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        lines:
            r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1fc5b0))
                return;
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(wepMenu(call.ram).step));
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0xc;
            if (r[4].ud[0] != r[3].ud[0])
                goto out;
        }
        r[7].ud[0] = 0x80;
        rect(0x140, 0, 0x80, 0x60, 0x20);
        r[3].ud[0] = 0x60;
        local(0x130) = r[23].uw[0] + 0x64;
        local(0x134) = r[30].uw[0] + 0x33;
        local(0x138) = 0x60;
        r[2].ud[0] = 0x1f;
        local(0x13c) = 0x1f;
        r[4].ud[0] = sx(world().btStatus2Texture);
        r[5].ud[0] = sx(call.sp() + 0x130);
        r[6].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, kSprite, 0x1fc71c))
            return;
    out:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x1fc220, 0x1fc284, 0x1fc298, 0x1fc2a8, 0x1fc31c, 0x1fc370, 0x1fc3e8, 0x1fc444, 0x1fc4a4, 0x1fc4bc,
               0x1fc4c8, 0x1fc534, 0x1fc5b0, 0x1fc5ec, 0x1fc630, 0x1fc63c, 0x1fc670, 0x1fc688, 0x1fc694, 0x1fc71c);

    // int BattleSubWeaponDmg(float, int): a sub weapon's use in battle: its active item spent, its attachments, the
    // message and sound.
    DC_FUNCTION(0x1b5d90, "BattleSubWeaponDmg__Ffi", int, BattleSubWeaponDmg, (Float a0, int a1))
    {
        Frame<0x90> frame;
        World &w = world();
        Float f, whp, f2, f3, f4;
        int n, chara, weaponSlots, n2, n3, statusFlags, charaItems, dunStatus2, weaponSlots2, actItemSlot;
        int dunStatus3, n4, weaponSlots3, n5, weaponId, n6, i, i2, n7;
        uint64_t noDamageItem45;
        Pointer<CDngStatusData> dunStatus, dngStatusData;
        Pointer<WeaponHave> weaponHave;
        f = a0;
        n = frame + 0x70;
        noDamageItem45 = subWeaponCharaItems().noDamageItem45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26b1d0);
        *Pointer<uint64_t>(n + 16) = noDamageItem45;
        dunStatus = Pointer<CDngStatusData>(w.dunStatus);
        chara = int8_t(dunStatus->chara);
        weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus.address)->weaponSlots[0]);
        n2 = chara * 2728;
        n3 = dunStatus.address + n2 + (((weaponSlots << 5) - weaponSlots) << 3);
        weaponHave = Pointer<WeaponHave>(n3 + 17676);
        if (int16_t(Pointer<WeaponHave>(n3 + 17676)->weaponId) == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
            return 0;
        statusFlags = int16_t(weaponHave->statusFlags);
        if (statusFlags & 512)
            f *= 0.5f;
        if (statusFlags & 256)
            f *= 2.0f;
        charaItems = Pointer<BattleSubWeaponDmgFrame>(frame + 0)->charaItems[chara];
        dunStatus2 = w.dunStatus;
        weaponSlots2 = int8_t(Pointer<CDngStatusData>(chara + dunStatus2)->weaponSlots[0]);
        if (charaItems == int16_t(Pointer<WeaponHave>((((weaponSlots2 << 5) - weaponSlots2) << 3) + (n2 + dunStatus2) + 17676)->weaponId))
            return 0;
        whp = asFloat(weaponHave->whp);
        f2 = whp - ((1.5f - asFloat(*Pointer<uint32_t>(0x2a1c04)) * Float(int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->endurance))) * f + asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(a1));
        weaponHave->whp = f2.bits;
        if (f2 <= 0.0f)
        {
            actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 183);
            if (actItemSlot != -1)
            {
                DelActiveItem(actItemSlot + 1);
                weaponHave->whp = Float(int16_t(weaponHave->maxWhp)).bits;
                dngMessMan().messageId = 188;
                dngMessMan().framesLeft = 240;
                dngMessMan().altWindow = 0;
                SndSePlay(24, -1, 0);
            }
        }
        if (asFloat(weaponHave->whp) <= 0.0f)
        {
            weaponHave->whp = 0;
            SndSePlay(224, -1, 0);
            dunStatus3 = w.dunStatus;
            dngStatusData = Pointer<CDngStatusData>(chara + dunStatus3);
            n4 = dngStatusData.address + 17216;
            weaponSlots3 = int8_t(dngStatusData->weaponSlots[0]);
            n5 = n2 + dunStatus3;
            weaponId = int16_t(Pointer<WeaponHave>((((weaponSlots3 << 5) - weaponSlots3) << 3) + n5 + 17676)->weaponId);
            n6 = charaItems + 1;
            if (n6 == weaponId)
            {
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
                dngMessMan().itemValue1 = int16_t(weaponHave->level);
                dngMessMan().messageId = 161;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                WepDataListToHaveCopy(charaItems, weaponHave);
                SetWeaponAttachStatus(w.nowWeaponHave);
                Pointer<WeaponHave>(w.nowWeaponHave)->whp = 0;
                weaponHave->whp = 0;
                return 1;
            }
            if (n6 != int16_t(weaponId))
            {
                i = n5 + 17676;
                i2 = 0;
                for (;;)
                {
                    if (i2 >= 10)
                        goto L1;
                    loopTurned();
                    n7 = int16_t(*Pointer<uint16_t>(i));
                    if (n7 == charaItems)
                        goto L2;
                    if (n7 == charaItems + 1)
                        break;
                    i += 248;
                    i2++;
                }
                *Pointer<uint8_t>(n4) = i2;
                SetWeaponAttachStatus(w.nowWeaponHave);
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
                dngMessMan().itemValue1 = int16_t(weaponHave->level);
                dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                dngMessMan().messageId = 160;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                if (chara == 3)
                    *Pointer<uint8_t>(i + 22) = 0;
                weaponHave->weaponId = 65535;
                return 2;
            L2:
                *Pointer<uint8_t>(n4) = i2;
                SetWeaponAttachStatus(w.nowWeaponHave);
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
                dngMessMan().itemValue1 = int16_t(weaponHave->level);
                dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                dngMessMan().messageId = 160;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                weaponHave->weaponId = 65535;
                return 1;
            }
        }
    L1:
        f3 = asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(int16_t(weaponHave->maxWhp));
        if (f3 <= whp && f3 > asFloat(weaponHave->whp))
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
            dngMessMan().itemValue1 = int16_t(weaponHave->level);
            dngMessMan().messageId = 151;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        f4 = asFloat(*Pointer<uint32_t>(0x2a1cb0)) * Float(int16_t(weaponHave->maxWhp));
        if (f4 <= whp && f4 > asFloat(weaponHave->whp))
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
            dngMessMan().itemValue1 = int16_t(weaponHave->level);
            dngMessMan().messageId = 152;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        return 0;
    }

    // WeaponMenuCheckEnableSetElem(WEAPON_HAVE *, WEAPON_HAVE *, int): it calls EnableWeaponElemNone, printf.
    DC_FUNCTION(0x1fc110, "WeaponMenuCheckEnableSetElem__FP11WEAPON_HAVEP11WEAPON_HAVEi", int, WeaponMenuCheckEnableSetElem, (Pointer<WeaponHave> a0, int a1, int a2))
    {
        int n = 0;
        if (int8_t(a0->element) == a2)
        {
            if (EnableWeaponElemNone(int16_t(a0->weaponId)))
            {
                wepMenu().step = 11;
                wepMenu().stepMessage = 9;
                n = 1;
            }
            else
                a0->element = 5;
        }
        else if (int8_t(*Pointer<uint8_t>(a2 + a1 + 23)) > 0)
            a0->element = a2;
        else
        {
            wepMenu().step = 11;
            wepMenu().stepMessage = 0;
            n = 1;
        }
        if (!a0)
            return n;
        at_104698(0x29d8c8);
        if (int8_t(a0->element) == 5)
            return n;
        at_104698(0x29d8e0);
        return n;
    }

    // CDngMessageMan::SetSteevMes(int): a leaf (no calls).
    DC_FUNCTION(0x1b5d40, "SetSteevMes__14CDngMessageManFi", void, CDngMessageMan_SetSteevMes, (Pointer<CDngMessageMan> self, int a1))
    {
        if (int(self->framesLeft) > 0)
            return;
        self->messageId = a1 + self->steevMesIndex;
        self->framesLeft = 240;
        self->altWindow = 1;
        self->steevMesIndex++;
        if (int(self->steevMesIndex) < 10)
            return;
        self->steevMesIndex = 0;
    }
}
