// The characters' attacks by the keys (UngagaKey_Play): their state left guest RAM for the native world (world.h).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void UngagaKey_Play(): Ungaga's attack by the keys: its charge, swing and effects (ungagaState, its first-call
    // byte).
    DC_ROUTINE(0x243260, "UngagaKey_Play__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x243294: goto L243294;
        case 0x2432b0: goto L2432b0;
        case 0x2432c4: goto L2432c4;
        case 0x2432e8: goto L2432e8;
        case 0x243368: goto L243368;
        case 0x243378: goto L243378;
        case 0x243394: goto L243394;
        case 0x2433c8: goto L2433c8;
        case 0x2433d8: goto L2433d8;
        case 0x2433f4: goto L2433f4;
        case 0x243464: goto L243464;
        case 0x243474: goto L243474;
        case 0x243494: goto L243494;
        case 0x2434c8: goto L2434c8;
        case 0x2434d8: goto L2434d8;
        case 0x2434f8: goto L2434f8;
        case 0x243564: goto L243564;
        case 0x243574: goto L243574;
        case 0x243594: goto L243594;
        case 0x2435c8: goto L2435c8;
        case 0x2435d8: goto L2435d8;
        case 0x2435f8: goto L2435f8;
        case 0x243620: goto L243620;
        case 0x2436e0: goto L2436e0;
        case 0x243738: goto L243738;
        case 0x243790: goto L243790;
        case 0x2437b4: goto L2437b4;
        case 0x2437d8: goto L2437d8;
        case 0x2437f4: goto L2437f4;
        case 0x24381c: goto L24381c;
        case 0x243828: goto L243828;
        case 0x24383c: goto L24383c;
        case 0x243854: goto L243854;
        case 0x24387c: goto L24387c;
        case 0x243984: goto L243984;
        case 0x243a80: goto L243a80;
        case 0x243c24: goto L243c24;
        case 0x243cf8: goto L243cf8;
        case 0x243dc0: goto L243dc0;
        case 0x243de8: goto L243de8;
        case 0x243e50: goto L243e50;
        case 0x243e70: goto L243e70;
        case 0x243e80: goto L243e80;
        case 0x243ed8: goto L243ed8;
        case 0x243eec: goto L243eec;
        case 0x243f00: goto L243f00;
        case 0x243f10: goto L243f10;
        case 0x243f20: goto L243f20;
        case 0x243f40: goto L243f40;
        case 0x243f50: goto L243f50;
        case 0x243f60: goto L243f60;
        case 0x243f70: goto L243f70;
        case 0x24402c: goto L24402c;
        default: break;
        }
        call.open(0xf0, saves);
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1ea0000;
        f[20] = word(call, 0x1ea2010);
        r[2].ud[0] = sx(gpWord(call, -0x6300));
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xbc));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fd80;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1b6f30, 0x243294)) // getFramePos
            return;
    L243294:
        r[2].ud[0] = sx(gpWord(call, -0x6300));
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xbc));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fd78;
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1b6f30, 0x2432b0)) // getFramePos
            return;
    L2432b0:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x2432c4)) // sceVu0CopyVector
            return;
    L2432c4:
        r[3].ud[0] = sx(gpWord(call, -0x62fc));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x16)));
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L2432d8;
    L2432d8:
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4)));
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x2432e8)) // StatusErrCheck
            return;
    L2432e8:
        if (r[2].ud[0] == 0)
            goto L2432f4;
        r[16].ud[0] = sx(r[16].uw[0] << 1);
    L2432f4:
        r[2].ud[0] = 0x2a2;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2433f4;
        }
        r[2].ud[0] = 0x2a5;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2433f4;
        }
        f[13] = 0;
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x243368)) // CCollisionData::Set
            return;
    L243368:
        r[4] = {};
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x241370, 0x243378)) // basic_damage
            return;
    L243378:
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[12] = gpWord(call, -0x7cf8);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x243394)) // CCollisionData::SetKickBack
            return;
    L243394:
        f[13] = 0;
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x2433c8)) // CCollisionData::Set
            return;
    L2433c8:
        r[4] = {};
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x241370, 0x2433d8)) // basic_damage
            return;
    L2433d8:
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[12] = gpWord(call, -0x7cf8);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x2433f4)) // CCollisionData::SetKickBack
            return;
    L2433f4:
        r[2].ud[0] = 0x2ae;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2434f8;
        }
        r[2].ud[0] = 0x442d0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2434f8;
        }
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x243464)) // CCollisionData::Set
            return;
    L243464:
        r[4] = {};
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x241370, 0x243474)) // basic_damage
            return;
    L243474:
        r[2].ud[0] = 0x3fc00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x243494)) // CCollisionData::SetKickBack
            return;
    L243494:
        f[13] = 0;
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x2434c8)) // CCollisionData::Set
            return;
    L2434c8:
        r[4] = {};
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x241370, 0x2434d8)) // basic_damage
            return;
    L2434d8:
        r[2].ud[0] = 0x3fc00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x2434f8)) // CCollisionData::SetKickBack
            return;
    L2434f8:
        r[2].ud[0] = 0x442f0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2435f8;
        }
        r[2].ud[0] = 0x44300000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2435f8;
        }
        f[13] = 0;
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x243564)) // CCollisionData::Set
            return;
    L243564:
        r[4] = {};
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x241370, 0x243574)) // basic_damage
            return;
    L243574:
        r[2].ud[0] = 0x40000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x243594)) // CCollisionData::SetKickBack
            return;
    L243594:
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x2435c8)) // CCollisionData::Set
            return;
    L2435c8:
        r[4] = {};
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x241370, 0x2435d8)) // basic_damage
            return;
    L2435d8:
        r[2].ud[0] = 0x40000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x2435f8)) // CCollisionData::SetKickBack
            return;
    L2435f8:
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = 0x2965f0;
        r[3].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = dword(call, r[4].uw[0]);
        f[0] = word(call, 0x2965f8);
        dword(call, r[3].uw[0]) = r[2].ud[0];
        word(call, r[3].uw[0] + 0x8) = f[0];
        r[3] = {};
        goto L24367c;
    L243620:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xe0));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(word(call, 0x1ea2064));
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0x4);
        f[1] = bozo::ps2f::fromInt(f[1]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L243678;
        }
        {
            const bool c = bozo::ps2f::le(f[1], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L243678;
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        half(call, 0x1dc45ca) = static_cast<uint16_t>(r[2].uw[0]);
    L243678:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L24367c:
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x243620))
                return;
            goto L243620;
        }
        r[2].ud[0] = 0x2a2;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2436e0;
        }
        f[0] = gpWord(call, -0x7b00);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2436e0;
        }
        r[2].ud[0] = 0x41800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x42800000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e58f40;
        r[5].ud[0] = 0x10;
        if (call.callGuest(8, 0x1d6640, 0x2436e0)) // CWeaponEffect::Set
            return;
    L2436e0:
        r[2].ud[0] = 0x2ae;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243738;
        }
        f[0] = gpWord(call, -0x7afc);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L243738;
        }
        r[2].ud[0] = 0x41800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x42800000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e58f40;
        r[5].ud[0] = 0x10;
        if (call.callGuest(8, 0x1d6640, 0x243738)) // CWeaponEffect::Set
            return;
    L243738:
        r[2].ud[0] = 0x2bb;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243790;
        }
        f[0] = gpWord(call, -0x7af8);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L243790;
        }
        r[2].ud[0] = 0x41800000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x42800000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e58f40;
        r[5].ud[0] = 0x10;
        if (call.callGuest(8, 0x1d6640, 0x243790)) // CWeaponEffect::Set
            return;
    L243790:
        r[2].ud[0] = 0x2a3;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7af4);
        f[14] = f[20];
        r[4].ud[0] = 0x1a4;
        if (call.callGuest(8, 0x241320, 0x2437b4)) // sound_play
            return;
    L2437b4:
        r[2].ud[0] = 0x2af;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7af0);
        f[14] = f[20];
        r[4].ud[0] = 0x1a5;
        if (call.callGuest(8, 0x241320, 0x2437d8)) // sound_play
            return;
    L2437d8:
        r[2].ud[0] = 0x442f0000;
        f[12] = r[2].uw[0];
        f[13] = gpWord(call, -0x7aec);
        f[14] = f[20];
        r[4].ud[0] = 0x1a5;
        if (call.callGuest(8, 0x241320, 0x2437f4)) // sound_play
            return;
    L2437f4:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x296600;
        r[3].ud[0] = sx(call.sp() + 0x60);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(word(call, 0x1ea1ddc));
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x128e30, 0x24381c)) // CFrame::GetRotation
            return;
    L24381c:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1218a8, 0x243828)) // sceVu0UnitMatrix
            return;
    L243828:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[4];
        f[12] = word(call, call.sp() + 0x74);
        if (call.callGuest(8, 0x121a98, 0x24383c)) // sceVu0RotMatrixY
            return;
    L24383c:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4580;
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121588, 0x243854)) // sceVu0ApplyMatrix
            return;
    L243854:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(word(call, 0x1dc4494));
        r[3].ud[0] = 0x25;
        if (r[4].ud[0] != r[3].ud[0])
            goto L243a10;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = sx(gpWord(call, -0x6364));
        if (call.callGuest(8, 0x12b810, 0x24387c)) // CGamePad::On
            return;
    L24387c:
        if (r[2].ud[0] != 0)
            goto L243890;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4498) = r[3].uw[0];
    L243890:
        r[3].ud[0] = 0x25;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[1].ud[0] = 0x1ea0000;
        r[3].ud[0] = sx(word(call, 0x1ea2064));
        f[0] = word(call, r[3].uw[0] + 0x254);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4568) = r[4].uw[0];
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243a10;
        }
        {
            const bool c = bozo::ps2f::le(f[20], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L243a10;
        }
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(word(call, 0x1dc4570));
        if (r[3].ud[0] != r[4].ud[0])
            goto L243994;
        r[1].ud[0] = 0x1dc0000;
        f[1] = word(call, 0x1dc44c8);
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44c8) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L243938;
        }
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44c8) = 0;
    L243938:
        r[2].ud[0] = 0x26;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4494) = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[2].uw[0];
        r[2].ud[0] = 1;
        gpWord(call, -0x6284) = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4560) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4568) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4570) = 0;
        r[1].ud[0] = 0x1dc0000;
        f[12] = word(call, 0x1dc4534);
        r[1].ud[0] = 0x1dc0000;
        f[13] = word(call, 0x1dc4538);
        if (call.callGuest(8, 0x11dd40, 0x243984)) // atan2f
            return;
    L243984:
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4574) = f[0];
        goto L243a10;
    L243994:
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(word(call, 0x1dc4498));
        if (r[3].ud[0] != 0)
            goto L2439c4;
        r[3].ud[0] = 0xd;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4494) = r[3].uw[0];
        gpWord(call, -0x6284) = r[4].uw[0];
        goto L24402c;
    L2439c4:
        r[3].ud[0] = sx(gpWord(call, -0x6268));
        if (r[3].ud[0] == 0)
            goto L2439dc;
        r[3].ud[0] = 0x12;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
    L2439dc:
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44a8) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4490) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4590) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4594) = 0;
        r[3].ud[0] = 0x14;
        r[1].ud[0] = 0x1dc0000;
        half(call, 0x1dc45cc) = static_cast<uint16_t>(r[3].uw[0]);
    L243a10:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(word(call, 0x1dc4494));
        r[3].ud[0] = 0x26;
        if (r[4].ud[0] != r[3].ud[0])
            goto L243bb8;
        r[2].ud[0] = 0x2a7;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243a6c;
        }
        f[0] = gpWord(call, -0x7ae8);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L243a6c;
        }
        r[2].ud[0] = 0x3e800000;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4590) = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4594) = 0;
    L243a6c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = sx(gpWord(call, -0x6364));
        if (call.callGuest(8, 0x12b810, 0x243a80)) // CGamePad::On
            return;
    L243a80:
        if (r[2].ud[0] != 0)
            goto L243a94;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4498) = r[3].uw[0];
    L243a94:
        r[3].ud[0] = 0x26;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[1].ud[0] = 0x1ea0000;
        r[3].ud[0] = sx(word(call, 0x1ea2064));
        f[0] = word(call, r[3].uw[0] + 0x264);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4568) = r[4].uw[0];
        r[3].ud[0] = 0x3f000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243bb8;
        }
        {
            const bool c = bozo::ps2f::le(f[20], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L243bb8;
        }
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(word(call, 0x1dc4570));
        if (r[3].ud[0] != r[4].ud[0])
            goto L243b78;
        r[1].ud[0] = 0x1dc0000;
        f[1] = word(call, 0x1dc44c8);
        r[3].ud[0] = 0x41a00000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44c8) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L243b3c;
        }
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44c8) = 0;
    L243b3c:
        r[3].ud[0] = 0x27;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4494) = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[3].ud[0] = 1;
        gpWord(call, -0x6284) = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4560) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4568) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4570) = 0;
        goto L243bb8;
    L243b78:
        r[3].ud[0] = sx(gpWord(call, -0x6268));
        if (r[3].ud[0] == 0)
            goto L243b90;
        r[3].ud[0] = 0x12;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
    L243b90:
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44a8) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4490) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4590) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4594) = 0;
    L243bb8:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(word(call, 0x1dc4494));
        r[3].ud[0] = 0x27;
        if (r[4].ud[0] != r[3].ud[0])
            goto L243cd0;
        r[2].ud[0] = 0x2bb;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243c10;
        }
        f[0] = gpWord(call, -0x7af8);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L243c10;
        }
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4590) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4594) = 0;
    L243c10:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = sx(gpWord(call, -0x6364));
        if (call.callGuest(8, 0x12b810, 0x243c24)) // CGamePad::On
            return;
    L243c24:
        if (r[2].ud[0] != 0)
            goto L243c38;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4498) = r[3].uw[0];
    L243c38:
        r[3].ud[0] = 0x27;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[1].ud[0] = 0x1ea0000;
        r[3].ud[0] = sx(word(call, 0x1ea2064));
        f[0] = word(call, r[3].uw[0] + 0x274);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4568) = r[3].uw[0];
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243cd0;
        }
        {
            const bool c = bozo::ps2f::le(f[20], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L243cd0;
        }
        r[3].ud[0] = sx(gpWord(call, -0x6268));
        if (r[3].ud[0] == 0)
            goto L243ca8;
        r[3].ud[0] = 0x12;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
    L243ca8:
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44a8) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4490) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4590) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4594) = 0;
    L243cd0:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(word(call, 0x1dc4494));
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] != r[3].ud[0])
            goto L243dc0;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = sx(gpWord(call, -0x6364));
        if (call.callGuest(8, 0x12b810, 0x243cf8)) // CGamePad::On
            return;
    L243cf8:
        if (r[2].ud[0] != 0)
            goto L243d0c;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4498) = r[3].uw[0];
    L243d0c:
        r[3].ud[0] = 0xd;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(word(call, 0x1dc4498));
        if (r[3].ud[0] == 0)
            goto L243d58;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44a8) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4490) = 0;
        r[3].ud[0] = sx(gpWord(call, -0x6268));
        if (r[3].ud[0] == 0)
            goto L243d58;
        r[3].ud[0] = 0x12;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
    L243d58:
        r[1].ud[0] = 0x1ea0000;
        r[3].ud[0] = sx(word(call, 0x1ea2064));
        f[0] = word(call, r[3].uw[0] + 0xd4);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = 0x40000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L243dc0;
        }
        {
            const bool c = bozo::ps2f::le(f[20], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L243dc0;
        }
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4494) = r[2].uw[0];
        r[4].ud[0] = 0x1a6;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x243dc0)) // SndSePlay
            return;
    L243dc0:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(word(call, 0x1dc4494));
        r[3].ud[0] = 0xe;
        if (r[4].ud[0] != r[3].ud[0])
            goto L243f94;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = sx(gpWord(call, -0x6364));
        if (call.callGuest(8, 0x12b810, 0x243de8)) // CGamePad::On
            return;
    L243de8:
        if (r[2].ud[0] != 0)
            goto L243dfc;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4498) = r[3].uw[0];
    L243dfc:
        r[3].ud[0] = 0xe;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.ungagaStateSet));
        if (r[3].ud[0] != 0)
            goto L243e20;
        w.ungagaState = 0;
        r[3].ud[0] = 1;
        w.ungagaStateSet = static_cast<uint8_t>(r[3].uw[0]);
    L243e20:
        r[3].ud[0] = sx(w.ungagaState);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        w.ungagaState = r[3].uw[0];
        r[3].ud[0] = sx(w.ungagaState);
        r[3].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L243f70;
        r[4].ud[0] = 0x192;
        r[5].ud[0] = 0x1e;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x15af20, 0x243e50)) // SndSeSeqPlayStop
            return;
    L243e50:
        w.ungagaState = 0;
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(word(call, 0x1ea1ddc));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fd88;
        r[6].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x1b6f30, 0x243e70)) // getFramePos
            return;
    L243e70:
        f[12] = 0;
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1d41a0, 0x243e80)) // getCharacterVector
            return;
    L243e80:
        f[1] = word(call, call.sp() + 0xd0);
        f[0] = word(call, call.sp() + 0xc0);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xd0) = f[0];
        f[1] = word(call, call.sp() + 0xd4);
        f[0] = word(call, call.sp() + 0xc4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xd4) = f[0];
        f[1] = word(call, call.sp() + 0xd8);
        f[0] = word(call, call.sp() + 0xc8);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xd8) = f[0];
        r[4].ud[0] = sx(gpWord(call, -0x6304));
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7].ud[0] = 4;
        r[8].ud[0] = 2;
        r[9] = {};
        r[10] = {};
        r[11].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1add60, 0x243ed8)) // CSHOT_E::Set
            return;
    L243ed8:
        r[2].ud[0] = sx(gpWord(call, -0x62fc));
        r[4].ud[0] = sx(gpWord(call, -0x6304));
        r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
        if (call.callGuest(8, 0x1ae3c0, 0x243eec)) // CSHOT_E::SetVsMonster
            return;
    L243eec:
        r[2].ud[0] = sx(gpWord(call, -0x62fc));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xee)));
        r[4].ud[0] = sx(gpWord(call, -0x6304));
        if (call.callGuest(8, 0x1ae380, 0x243f00)) // CSHOT_E::SetWepStatus
            return;
    L243f00:
        r[2].ud[0] = sx(gpWord(call, -0x62fc));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x16)));
        if (call.callGuest(8, 0x1b69f0, 0x243f10)) // GetWeaponElementAttr
            return;
    L243f10:
        r[4].ud[0] = sx(gpWord(call, -0x6304));
        r[5] = r[2];
        if (call.callGuest(8, 0x1ae350, 0x243f20)) // CSHOT_E::SetAttribute
            return;
    L243f20:
        r[2].ud[0] = 0x3fc00000;
        f[1] = r[2].uw[0];
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x243f40)) // fptosi
            return;
    L243f40:
        r[4].ud[0] = sx(gpWord(call, -0x6304));
        r[5] = r[2];
        if (call.callGuest(8, 0x1ae310, 0x243f50)) // CSHOT_E::SetDmg
            return;
    L243f50:
        r[4].ud[0] = sx(gpWord(call, -0x6304));
        r[5].ud[0] = 0x2d;
        if (call.callGuest(8, 0x1ae1c0, 0x243f60)) // CSHOT_E::SetWait
            return;
    L243f60:
        f[12] = gpWord(call, -0x7c24);
        r[4] = {};
        if (call.callGuest(8, 0x1db9b30, 0x243f70)) // SwordDmgCheck1
            return;
    L243f70:
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(word(call, 0x1dc4498));
        if (r[3].ud[0] == 0)
            goto L243f94;
        r[3].ud[0] = 0xf;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4494) = r[3].uw[0];
    L243f94:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(word(call, 0x1dc4494));
        r[3].ud[0] = 0xf;
        if (r[4].ud[0] != r[3].ud[0])
            goto L24402c;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[3].uw[0];
        r[1].ud[0] = 0x1ea0000;
        r[3].ud[0] = sx(word(call, 0x1ea2064));
        f[0] = word(call, r[3].uw[0] + 0xf4);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = 0x40000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L24402c;
        }
        {
            const bool c = bozo::ps2f::le(f[20], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L24402c;
        }
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44a8) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4490) = 0;
        r[2].ud[0] = sx(gpWord(call, -0x6268));
        if (r[2].ud[0] == 0)
            goto L244020;
        r[2].ud[0] = 0x12;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = r[2].uw[0];
    L244020:
        r[4].ud[0] = sx(gpWord(call, -0x6304));
        if (call.callGuest(8, 0x1acb30, 0x24402c)) // CSHOT_E::EndEffect
            return;
    L24402c:
        f[20] = word(call, call.sp());
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x243260, 0x243294, 0x2432b0, 0x2432c4, 0x2432e8, 0x243368, 0x243378, 0x243394, 0x2433c8, 0x2433d8,
               0x2433f4, 0x243464, 0x243474, 0x243494, 0x2434c8, 0x2434d8, 0x2434f8, 0x243564, 0x243574, 0x243594,
               0x2435c8, 0x2435d8, 0x2435f8, 0x243620, 0x2436e0, 0x243738, 0x243790, 0x2437b4, 0x2437d8, 0x2437f4,
               0x24381c, 0x243828, 0x24383c, 0x243854, 0x24387c, 0x243984, 0x243a80, 0x243c24, 0x243cf8, 0x243dc0,
               0x243de8, 0x243e50, 0x243e70, 0x243e80, 0x243ed8, 0x243eec, 0x243f00, 0x243f10, 0x243f20, 0x243f40,
               0x243f50, 0x243f60, 0x243f70, 0x24402c);
}
