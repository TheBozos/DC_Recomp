// A weapon's damage panel in the menus (DrawWepDamageDraw): its frame, the exp bar (its gradation, the width the
// exp's share of 99), the attack number, the exp numbers ("now / max", their slashes) at the menu's texture. When
// the weapon's whp is at most a tenth of its max, or its exp is full, a frame counter runs twice as fast through a
// sine whose result the original throws away (abs of sin(n / 18) * 60, unused), wrapping past 1,000,000. That counter
// (a function static with its started byte) left guest RAM for the native world (world.h: wepDamageFrame). The
// weapon select dialog (DrawWeaponSelectDialog) too, its two pulses' counters native (world.h: weaponSelect...).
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
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        }

        constexpr int16_t kTenth = -0x7f80;   // 0.1f (0x2A1870, .sdata)
        constexpr uint32_t kNumberRect = 0x293020;
    }

    // void DrawWepDamageDraw(RECT rect, WEAPON_HAVE *weapon, int alpha): rect by pointer in a0. s5 the weapon, s4
    // the alpha, s0/s3 x and y, s6 the whp then sp + 0xD4, s7 &rect.y, s8 the display attack, s1 the max exp,
    // s2 the exp (at most the max, at least 0).
    DC_ROUTINE(0x1f8d30, "DrawWepDamageDraw__F4RECTP11WEAPON_HAVEi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // DrawMenu2DSprite(texture, sp + at, sp + at + 0x10, alpha) for the rect at sp + at.
        auto sprite = [&](uint32_t at, uint32_t ret) {
            r[4].ud[0] = sx(world().wepStatusTexture);
            r[5].ud[0] = sx(call.sp() + at);
            r[6].ud[0] = sx(call.sp() + at + 0x10);
            r[7] = r[20];
            return call.callGuest(8, 0x22cf20, ret); // DrawMenu2DSprite
        };
        // DrawMenuNumber(a0, x, y, texture, rect at sp + 0xD0, 1, alpha).
        auto number = [&](uint32_t ret) {
            r[6] = r[19];
            r[7].ud[0] = sx(world().wepStatusTexture);
            r[8].ud[0] = sx(call.sp() + 0xd0);
            r[9].ud[0] = 1;
            r[10] = r[20];
            return call.callGuest(8, 0x217dc0, ret); // DrawMenuNumber
        };
        switch (call.from)
        {
        case 0x1f8da4: goto attack;
        case 0x1f8db4: goto maxExp;
        case 0x1f8e54: goto framed;
        case 0x1f8ecc: goto sine;
        case 0x1f8ee4: goto truncated;
        case 0x1f8ef0: goto pulsed;
        case 0x1f8f64: goto barFilled;
        case 0x1f8f70: goto gradation;
        case 0x1f8f84: goto copied;
        case 0x1f8fc8: goto graded;
        case 0x1f9010: goto attackDrawn;
        case 0x1f9064: goto slashed;
        case 0x1f9088: goto expDrawn;
        case 0x1f90e4: goto labelled;
        case 0x1f90f0: goto digits;
        case 0x1f9138: goto maxDrawn;
        case 0x1f918c: goto slashed2;
        case 0x1f91b0: goto out;
        default: break;
        }
        call.open(0x180, saves);
        r[21] = r[5];
        r[20] = r[6];
        r[2].ud[0] = sx(call.sp() + 0xb0);
        f[3] = word(call, r[4].uw[0]);
        f[2] = word(call, r[4].uw[0] + 4);
        f[1] = word(call, r[4].uw[0] + 8);
        f[0] = word(call, r[4].uw[0] + 0xc);
        word(call, r[2].uw[0]) = f[3];
        word(call, r[2].uw[0] + 4) = f[2];
        word(call, r[2].uw[0] + 8) = f[1];
        word(call, r[2].uw[0] + 0xc) = f[0];
        r[16].ud[0] = sx(local(0xb0));
        r[23].ud[0] = sx(call.sp() + 0xb4);
        r[19].ud[0] = sx(word(call, r[23].uw[0]));
        r[22].ud[0] = shalf(call, r[5].uw[0] + 0xc);
        f[12] = word(call, r[5].uw[0] + 0x10);
        if (call.callGuest(8, 0x22abc0, 0x1f8da4)) // GetDispVolumeForFloat
            return;
    attack:
        r[30] = r[2];
        r[4] = r[21];
        if (call.callGuest(8, 0x232080, 0x1f8db4)) // GetWeaponMaxExp
            return;
    maxExp:
        r[17] = r[2];
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[21].uw[0]))));
        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[18] = r[17];
        if (sd(r[18].ud[0]) < 0)
            r[18] = {};
        if (sd(r[17].ud[0]) <= 0)
            r[17].ud[0] = 0x63;
        r[2].ud[0] = sx(r[18].uw[0] << 5);
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]); // never by 0: 99 when the max is
        r[2].ud[0] = call.ctx->lo;
        local(0xa0) = r[2].uw[0];
        local(0xf0) = 0x100;
        local(0xf4) = 0x70;
        r[3].ud[0] = 8;
        local(0xf8) = 8;
        local(0xfc) = 8;
        r[2].ud[0] = sx(local(0xb0));
        local(0xe0) = r[2].uw[0];
        local(0xe4) = r[19].uw[0];
        local(0xe8) = r[22].uw[0];
        local(0xec) = 8;
        if (sprite(0xe0, 0x1f8e54))
            return;
    framed:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.wepDamageStarted)));
        if (r[2].ud[0] == 0)
        {
            w.wepDamageFrame = 0;
            r[2].ud[0] = 1;
            w.wepDamageStarted = 1;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(w.wepDamageFrame) + 1);
        w.wepDamageFrame = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[21].uw[0]))));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, kTenth);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = DC_FIELD(WeaponHave, word10, call.ram, r[21].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (!c && r[17].ud[0] != r[18].ud[0])
                goto bar;
        }
        f[0] = static_cast<uint32_t>(w.wepDamageFrame);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41900000;
        f[0] = 0x41900000; // 18.0f
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x11d8a0, 0x1f8ecc)) // sinf
            return;
    sine:
        r[2].ud[0] = 0x42700000;
        f[1] = 0x42700000; // 60.0f
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1f8ee4)) // __fixsfsi
            return;
    truncated:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x1f8ef0)) // abs
            return;
    pulsed:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.wepDamageFrame) + 1);
        w.wepDamageFrame = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = sx(static_cast<uint32_t>(w.wepDamageFrame));
        r[1].ud[0] = 0xf4241;
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            w.wepDamageFrame = 0;
    bar:
        r[2].ud[0] = sx(local(0xb0));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        local(0x100) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] - 1);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        local(0x104) = r[2].uw[0];
        r[2].ud[0] = sx(r[22].uw[0] + 1);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        local(0x108) = r[2].uw[0];
        r[2].ud[0] = 0x50;
        local(0x10c) = 0x50;
        r[8].ud[0] = r[20].ud[0] & 0xff;
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = 0x4f;
        r[6] = r[5];
        r[7] = r[5];
        if (call.callGuest(8, 0x12fa70, 0x1f8f64)) // MGFillBox
            return;
    barFilled:
        r[4].ud[0] = 0x19;
        if (call.callGuest(8, 0x1f3ee0, 0x1f8f70)) // GetGradationColorInfo2
            return;
    gradation:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5] = r[2];
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x1f8f84)) // memcpy
            return;
    copied:
        for (const uint32_t at : {0xcfu, 0xcbu, 0xc7u, 0xc3u})
            *Ptr<uint8_t>{call.ram, call.sp() + at} = static_cast<uint8_t>(r[20].uw[0]);
        r[2].ud[0] = sx(local(0xb0));
        local(0x110) = r[2].uw[0];
        local(0x114) = r[19].uw[0];
        local(0x118) = r[30].uw[0];
        r[2].ud[0] = 8;
        local(0x11c) = 8;
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xc4);
        r[7].ud[0] = sx(call.sp() + 0xc8);
        r[8].ud[0] = sx(call.sp() + 0xcc);
        if (call.callGuest(8, 0x22d3d0, 0x1f8fc8)) // DrawMenuColorGradation
            return;
    graded:
        r[2].ud[0] = sx(call.sp() + 0xbc);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[2].ud[0] = kNumberRect;
        r[8].ud[0] = sx(call.sp() + 0xd0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[2].ud[0] = sx(local(0xb8));
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4] = r[22];
        r[5] = r[16];
        if (number(0x1f9010))
            return;
    attackDrawn:
        r[22].ud[0] = sx(call.sp() + 0xd4);
        r[3].ud[0] = sx(word(call, r[22].uw[0]));
        r[2].ud[0] = sx(local(0xd0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x78);
        local(0x130) = r[2].uw[0];
        local(0x134) = r[3].uw[0];
        r[3].ud[0] = 0xc;
        local(0x138) = 0xc;
        local(0x13c) = 0xc;
        r[2].ud[0] = sx(r[16].uw[0] - 0x20);
        local(0x120) = r[2].uw[0];
        local(0x124) = r[19].uw[0];
        local(0x128) = 0xc;
        r[2].ud[0] = 0xb;
        local(0x12c) = 0xb;
        if (sprite(0x120, 0x1f9064))
            return;
    slashed:
        r[5].ud[0] = sx(r[16].uw[0] - 0x20);
        r[4] = r[30];
        if (number(0x1f9088))
            return;
    expDrawn:
        r[2].ud[0] = sx(word(call, r[23].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x14);
        word(call, r[23].uw[0]) = r[2].uw[0];
        r[19].ud[0] = sx(word(call, r[23].uw[0]));
        local(0x150) = 0x100;
        r[2].ud[0] = 0x78;
        local(0x154) = 0x78;
        r[3].ud[0] = 8;
        local(0x158) = 8;
        local(0x15c) = 8;
        r[2].ud[0] = sx(local(0xb0));
        local(0x140) = r[2].uw[0];
        local(0x144) = r[19].uw[0];
        r[2].ud[0] = sx(local(0xa0));
        local(0x148) = r[2].uw[0];
        local(0x14c) = 8;
        if (sprite(0x140, 0x1f90e4))
            return;
    labelled:
        r[4] = r[17];
        if (call.callGuest(8, 0x22df00, 0x1f90f0)) // GetNumberKeta
            return;
    digits:
        r[21] = r[2];
        r[16].ud[0] = sx(local(0xb0));
        r[3].ud[0] = sx(call.sp() + 0xbc);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[19].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4] = r[17];
        r[5] = r[16];
        if (number(0x1f9138))
            return;
    maxDrawn:
        r[2].ud[0] = sx(r[21].uw[0] << 4);
        r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
        r[3].ud[0] = sx(word(call, r[22].uw[0]));
        r[2].ud[0] = sx(local(0xd0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x78);
        local(0x170) = r[2].uw[0];
        local(0x174) = r[3].uw[0];
        r[2].ud[0] = 0xc;
        local(0x178) = 0xc;
        local(0x17c) = 0xc;
        local(0x160) = r[16].uw[0];
        local(0x164) = r[19].uw[0];
        local(0x168) = 0xc;
        r[2].ud[0] = 0xb;
        local(0x16c) = 0xb;
        if (sprite(0x160, 0x1f918c))
            return;
    slashed2:
        r[4] = r[18];
        r[5] = r[16];
        if (number(0x1f91b0))
            return;
    out:
        call.close(0x180, saves);
    }
    DC_RESUMES(0x1f8d30, 0x1f8da4, 0x1f8db4, 0x1f8e54, 0x1f8ecc, 0x1f8ee4, 0x1f8ef0, 0x1f8f64, 0x1f8f70, 0x1f8f84,
               0x1f8fc8, 0x1f9010, 0x1f9064, 0x1f9088, 0x1f90e4, 0x1f90f0, 0x1f9138, 0x1f918c, 0x1f91b0);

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
        constexpr uint32_t kMode = 0x1d9ea7c, kSprite = 0x22cf20, kSpriteColor = 0x22cf90, kSinf = 0x11d8a0,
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
        r[3].ud[0] = shalf(call, kMode);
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
        r[2].ud[0] = sx(word(call, r[20].uw[0]) + 0x20);
        word(call, r[20].uw[0]) = r[2].uw[0];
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
            f[1] = DC_FIELD(WeaponHave, word10, call.ram, r[19].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[19].uw[0]))));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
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
        r[3].ud[0] = shalf(call, r[19].uw[0] + 0xc);
        f[0] = r[3].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, kTenth);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = word(call, r[19].uw[0] + 0x10);
        {
            const bool le = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(le);
            if (!le)
            {
                r[3].ud[0] = shalf(call, r[19].uw[0]);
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
            r[2].ud[0] = sx(static_cast<uint32_t>(w.weaponSelectRepairFrame) + 1);
            w.weaponSelectRepairFrame = static_cast<int32_t>(r[2].uw[0]);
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
        r[3].ud[0] = sx(word(call, r[20].uw[0]) + 0x20);
        word(call, r[20].uw[0]) = r[3].uw[0];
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
        r[3].ud[0] = sx(word(call, r[20].uw[0]) + 0x20);
        word(call, r[20].uw[0]) = r[3].uw[0];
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
        if (r[1].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1fc5b0))
                return;
            goto line;
        }
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = shalf(call, kMode);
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
        r[2].ud[0] = sx(r[23].uw[0] + 0x64);
        local(0x130) = r[2].uw[0];
        r[2].ud[0] = sx(r[30].uw[0] + 0x33);
        local(0x134) = r[2].uw[0];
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
    DC_ROUTINE(0x1b5d90, "BattleSubWeaponDmg__Ffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b5e28: goto L1b5e28;
        case 0x1b5f38: goto L1b5f38;
        case 0x1b5f50: goto L1b5f50;
        case 0x1b5f98: goto L1b5f98;
        case 0x1b5fcc: goto L1b5fcc;
        case 0x1b600c: goto L1b600c;
        case 0x1b6050: goto L1b6050;
        case 0x1b605c: goto L1b605c;
        case 0x1b60b0: goto L1b60b0;
        case 0x1b60bc: goto L1b60bc;
        case 0x1b60dc: goto L1b60dc;
        case 0x1b6140: goto L1b6140;
        case 0x1b614c: goto L1b614c;
        case 0x1b616c: goto L1b616c;
        case 0x1b6094: goto L1b6094;
        case 0x1b6220: goto L1b6220;
        case 0x1b629c: goto L1b629c;
        default: break;
        }
        call.open(0x90, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[21] = f[12];
        r[20] = r[4];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b1d0;
        r[4].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = subWeaponCharaItems(call.ram).noDamageItem45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[4].ud[0] = sx(world().dunStatus);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
        r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = 0xaa8;
        r[19].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        r[2].ud[0] = 0x10c;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5].ud[0] = 0x30;
            if (call.callGuest(8, 0x158200, 0x1b5e28)) // CSaveData::GetGameFlag
                return;
        L1b5e28:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1b62d4;
            }
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xee)));
        r[2].ud[0] = r[3].ud[0] & 0x200;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
        }
        r[2].ud[0] = r[3].ud[0] & 0x100;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x40000000;
            f[0] = r[2].uw[0];
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
        }
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0x70));
        r[4].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(world().nowWeaponHave);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half06, call.ram, r[2].uw[0])));
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7bec);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x3fc00000;
            f[0] = r[2].uw[0];
            f[2] = bozo::fsub(call.ctx, f[0], f[1]);
            f[20] = word(call, r[18].uw[0] + 0x10);
            f[2] = bozo::fmul(call.ctx, f[2], f[21]);
            f[0] = r[20].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7f80);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            f[2] = bozo::fadd(call.ctx, f[2], f[0]);
            f[1] = bozo::fsub(call.ctx, f[20], f[2]);
            word(call, r[18].uw[0] + 0x10) = f[1];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b5f98;
            }
            r[4].ud[0] = sx(world().dunStatus);
            r[5].ud[0] = 0xb7;
            if (call.callGuest(8, 0x1be460, 0x1b5f38)) // CDngStatusData::CheckActItemSlot
                return;
        L1b5f38:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[4].ud[0] = sx(r[2].uw[0] + 0x1);
                if (call.callGuest(8, 0x1dbf9d0, 0x1b5f50)) // DelActiveItem
                    return;
            L1b5f50:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xc)));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                word(call, r[18].uw[0] + 0x10) = f[0];
                r[2].ud[0] = 0xbc;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).messageId = r[2].uw[0];
                r[2].ud[0] = 0xf0;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).framesLeft = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).altWindow = 0;
                r[4].ud[0] = 0x18;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1b5f98)) // SndSePlay
                    return;
            }
        L1b5f98:
            f[1] = word(call, r[18].uw[0] + 0x10);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b61d8;
            }
            word(call, r[18].uw[0] + 0x10) = 0;
            r[4].ud[0] = 0xe0;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1b5fcc)) // SndSePlay
                return;
        L1b5fcc:
            r[4].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] + 0x4340);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
            r[2].ud[0] = sx(r[3].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[4].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
            r[3].ud[0] = sx(r[17].uw[0] + 0x1);
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                if (call.callGuest(8, 0x1d1000, 0x1b600c)) // GetCommonItemDataSystemMsg
                    return;
            L1b600c:
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).itemName1 = r[2].uw[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x2)));
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).itemValue1 = r[2].uw[0];
                r[2].ud[0] = 0xa1;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).messageId = r[2].uw[0];
                r[2].ud[0] = 0x1e0;
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).framesLeft = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                dngMessMan(call.ram).altWindow = 0;
                r[4] = r[17];
                r[5] = r[18];
                if (call.callGuest(8, 0x232490, 0x1b6050)) // WepDataListToHaveCopy
                    return;
            L1b6050:
                r[4].ud[0] = sx(world().nowWeaponHave);
                if (call.callGuest(8, 0x225aa0, 0x1b605c)) // SetWeaponAttachStatus
                    return;
            L1b605c:
                r[2].ud[0] = sx(world().nowWeaponHave);
                DC_FIELD(WeaponHave, word10, call.ram, r[2].uw[0]) = 0;
                word(call, r[18].uw[0] + 0x10) = 0;
                r[2].ud[0] = 1;
                goto L1b62d4;
            }
            r[2].ud[0] = r[2].ud[0] << 48;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[19].ud[0] = sx(r[4].uw[0] + 0x450c);
                r[4] = {};
                goto L1b61cc;
            L1b6094:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                if (r[3].ud[0] == r[17].ud[0])
                {
                    byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    r[4].ud[0] = sx(world().nowWeaponHave);
                    if (call.callGuest(8, 0x225aa0, 0x1b60b0)) // SetWeaponAttachStatus
                        return;
                L1b60b0:
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                    if (call.callGuest(8, 0x1d1000, 0x1b60bc)) // GetCommonItemDataSystemMsg
                        return;
                L1b60bc:
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemName1 = r[2].uw[0];
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x2)));
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemValue1 = r[2].uw[0];
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    if (call.callGuest(8, 0x1d1000, 0x1b60dc)) // GetCommonItemDataSystemMsg
                        return;
                L1b60dc:
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemName2 = r[2].uw[0];
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemValue2 = r[2].uw[0];
                    r[2].ud[0] = 0xa0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).messageId = r[2].uw[0];
                    r[2].ud[0] = 0x1e0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).framesLeft = r[2].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).altWindow = 0;
                    r[2].ud[0] = sx(0xffffffff);
                    half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[2].ud[0] = 1;
                    goto L1b62d4;
                }
                r[2].ud[0] = sx(r[17].uw[0] + 0x1);
                if (r[3].ud[0] == r[2].ud[0])
                {
                    byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    r[4].ud[0] = sx(world().nowWeaponHave);
                    if (call.callGuest(8, 0x225aa0, 0x1b6140)) // SetWeaponAttachStatus
                        return;
                L1b6140:
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
                    if (call.callGuest(8, 0x1d1000, 0x1b614c)) // GetCommonItemDataSystemMsg
                        return;
                L1b614c:
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemName1 = r[2].uw[0];
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x2)));
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemValue1 = r[2].uw[0];
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    if (call.callGuest(8, 0x1d1000, 0x1b616c)) // GetCommonItemDataSystemMsg
                        return;
                L1b616c:
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemName2 = r[2].uw[0];
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).itemValue2 = r[2].uw[0];
                    r[2].ud[0] = 0xa0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).messageId = r[2].uw[0];
                    r[2].ud[0] = 0x1e0;
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).framesLeft = r[2].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).altWindow = 0;
                    r[2].ud[0] = 3;
                    if (r[16].ud[0] == r[2].ud[0])
                    {
                        byte(call, r[19].uw[0] + 0x16) = static_cast<uint8_t>(0);
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[2].ud[0] = 2;
                    goto L1b62d4;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0xf8);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1b61cc:
                r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b6094))
                        return;
                    goto L1b6094;
                }
            }
        L1b61d8:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xc)));
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7f80);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            {
                const bool c = bozo::ps2f::le(f[1], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b6254;
            }
            f[0] = word(call, r[18].uw[0] + 0x10);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1b6254;
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
            if (call.callGuest(8, 0x1d1000, 0x1b6220)) // GetCommonItemDataSystemMsg
                return;
        L1b6220:
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).itemName1 = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x2)));
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).itemValue1 = r[2].uw[0];
            r[2].ud[0] = 0x97;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).messageId = r[2].uw[0];
            r[2].ud[0] = 0xf0;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).framesLeft = r[2].uw[0];
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).altWindow = 0;
        L1b6254:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0xc)));
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7b40);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            {
                const bool c = bozo::ps2f::le(f[1], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b62d0;
            }
            f[0] = word(call, r[18].uw[0] + 0x10);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1b62d0;
            }
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
            if (call.callGuest(8, 0x1d1000, 0x1b629c)) // GetCommonItemDataSystemMsg
                return;
        L1b629c:
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).itemName1 = r[2].uw[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0] + 0x2)));
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).itemValue1 = r[2].uw[0];
            r[2].ud[0] = 0x98;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).messageId = r[2].uw[0];
            r[2].ud[0] = 0xf0;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).framesLeft = r[2].uw[0];
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).altWindow = 0;
        L1b62d0:
            r[2] = {};
        }
    L1b62d4:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1b5d90, 0x1b5e28, 0x1b5f38, 0x1b5f50, 0x1b5f98, 0x1b5fcc, 0x1b600c, 0x1b6050, 0x1b605c, 0x1b60b0,
               0x1b60bc, 0x1b60dc, 0x1b6140, 0x1b614c, 0x1b616c, 0x1b6094, 0x1b6220, 0x1b629c);

    // WeaponMenuCheckEnableSetElem(WEAPON_HAVE *, WEAPON_HAVE *, int): it calls EnableWeaponElemNone, printf.
    DC_ROUTINE(0x1fc110, "WeaponMenuCheckEnableSetElem__FP11WEAPON_HAVEP11WEAPON_HAVEi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1fc148: goto L1fc148;
        case 0x1fc1d4: goto L1fc1d4;
        case 0x1fc1fc: goto L1fc1fc;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[4].uw[0])));
        if (r[2].ud[0] == r[6].ud[0])
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[18].uw[0])));
            if (call.callGuest(8, 0x1fbfd0, 0x1fc148)) // EnableWeaponElemNone
                return;
        L1fc148:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0xb;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = 9;
                r[1].ud[0] = 0x1da0000;
                wepMenu(call.ram).stepMessage = static_cast<uint8_t>(r[2].uw[0]);
                r[16].ud[0] = 1;
                goto L1fc1b8;
            }
            r[2].ud[0] = 5;
            DC_FIELD(WeaponHave, element, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        }
        else
        {
            r[2].ud[0] = sx(r[6].uw[0] + r[17].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x17)));
            if (sd(r[2].ud[0]) > 0)
            {
                DC_FIELD(WeaponHave, element, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
                goto L1fc1b8;
            }
            r[2].ud[0] = 0xb;
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).step = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1da0000;
            wepMenu(call.ram).stepMessage = static_cast<uint8_t>(0);
            r[16].ud[0] = 1;
        }
    L1fc1b8:
        if (r[18].ud[0] != 0)
        {
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[18].uw[0])));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29d8c8;
            if (call.callGuest(8, 0x104698, 0x1fc1d4)) // printf
                return;
        L1fc1d4:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[18].uw[0])));
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x17)));
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29d8e0;
                if (call.callGuest(8, 0x104698, 0x1fc1fc)) // printf
                    return;
            }
        }
    L1fc1fc:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1fc110, 0x1fc148, 0x1fc1d4, 0x1fc1fc);

    // CDngMessageMan::SetSteevMes(int): a leaf (no calls).
    DC_ROUTINE(0x1b5d40, "SetSteevMes__14CDngMessageManFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(DC_FIELD(CDngMessageMan, framesLeft, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) <= 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CDngMessageMan, steevMesIndex, call.ram, r[4].uw[0]));
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0xf0;
            DC_FIELD(CDngMessageMan, framesLeft, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 1;
            DC_FIELD(CDngMessageMan, altWindow, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CDngMessageMan, steevMesIndex, call.ram, r[4].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CDngMessageMan, steevMesIndex, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CDngMessageMan, steevMesIndex, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_FIELD(CDngMessageMan, steevMesIndex, call.ram, r[4].uw[0]) = 0;
            }
        }
        return;
    }
}
