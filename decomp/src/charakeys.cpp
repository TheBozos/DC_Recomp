// The characters' attacks by the keys (UngagaKey_Play): their state left guest RAM for the native world (world.h).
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
        f[20] = charaMain(call.ram).motionFrame;
        r[2].ud[0] = sx(world().dunPlayerChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fd80;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1b6f30, 0x243294)) // getFramePos
            return;
    L243294:
        r[2].ud[0] = sx(world().dunPlayerChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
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
        r[3].ud[0] = sx(world().nowWeaponHave);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[3].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L2432d8;
    L2432d8:
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4)));
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x2432e8)) // StatusErrCheck
            return;
    L2432e8:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] << 1);
        }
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
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x243494)) // CCollisionData::SetKickBack
            return;
    L243494:
        f[13] = 0;
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x243594)) // CCollisionData::SetKickBack
            return;
    L243594:
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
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
        r[4].ud[0] = sx(world().dunCollision);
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
        f[0] = ungagaKeyTable(call.ram).key2;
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
        r[4].ud[0] = sx(charaMain(call.ram).keyData);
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
        btActStatus(call.ram).gaugeGainBlock = static_cast<uint16_t>(r[2].uw[0]);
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
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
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
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x25;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x24387c)) // CGamePad::On
                return;
        L24387c:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0x25;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x254);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[4].uw[0];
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
            r[3].ud[0] = sx(btActStatus(call.ram).comboQueued);
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                f[1] = btActStatus(call.ram).gauge;
                r[2].ud[0] = 0x41a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L243938;
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
            L243938:
                r[2].ud[0] = 0x26;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[2].uw[0];
                r[2].ud[0] = 1;
                world().dunBattleTold = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboWindow = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboQueued = 0;
                r[1].ud[0] = 0x1dc0000;
                f[12] = btActStatus(call.ram).moveX;
                r[1].ud[0] = 0x1dc0000;
                f[13] = btActStatus(call.ram).moveZ;
                if (call.callGuest(8, 0x11dd40, 0x243984)) // atan2f
                    return;
            L243984:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackFacing = f[0];
                goto L243a10;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 0xd;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
                world().dunBattleTold = r[4].uw[0];
                goto L24402c;
            }
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
            r[3].ud[0] = 0x14;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackCooldown = static_cast<uint16_t>(r[3].uw[0]);
        }
    L243a10:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x26;
        if (r[4].ud[0] == r[3].ud[0])
        {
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
            btActStatus(call.ram).lungeSpeed = r[2].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
        L243a6c:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x243a80)) // CGamePad::On
                return;
        L243a80:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0x26;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x264);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[4].uw[0];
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
            r[3].ud[0] = sx(btActStatus(call.ram).comboQueued);
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                f[1] = btActStatus(call.ram).gauge;
                r[3].ud[0] = 0x41a00000;
                f[0] = r[3].uw[0];
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L243b3c;
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
            L243b3c:
                r[3].ud[0] = 0x27;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
                r[3].ud[0] = 1;
                world().dunBattleTold = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboWindow = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboQueued = 0;
                goto L243bb8;
            }
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
        }
    L243bb8:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x27;
        if (r[4].ud[0] == r[3].ud[0])
        {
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
            btActStatus(call.ram).lungeSpeed = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
        L243c10:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x243c24)) // CGamePad::On
                return;
        L243c24:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0x27;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x274);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[3].uw[0];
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
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
        }
    L243cd0:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x243cf8)) // CGamePad::On
                return;
        L243cf8:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0xd;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectState = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
                r[3].ud[0] = sx(world().dunTarget);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
            }
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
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
            btActStatus(call.ram).motion = r[2].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackKind = r[2].uw[0];
            r[4].ud[0] = 0x1a6;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x243dc0)) // SndSePlay
                return;
        }
    L243dc0:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xe;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x243de8)) // CGamePad::On
                return;
        L243de8:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0xe;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.ungagaStateSet));
            if (r[3].ud[0] == 0)
            {
                w.ungagaState = 0;
                r[3].ud[0] = 1;
                w.ungagaStateSet = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[3].ud[0] = sx(w.ungagaState);
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            w.ungagaState = r[3].uw[0];
            r[3].ud[0] = sx(w.ungagaState);
            r[3].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0x192;
                r[5].ud[0] = 0x1e;
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x15af20, 0x243e50)) // SndSeSeqPlayStop
                    return;
            L243e50:
                w.ungagaState = 0;
                r[1].ud[0] = 0x1ea0000;
                r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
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
                r[4].ud[0] = sx(world().dunShotEffect);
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
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
                if (call.callGuest(8, 0x1ae3c0, 0x243eec)) // CSHOT_E::SetVsMonster
                    return;
            L243eec:
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1ae380, 0x243f00)) // CSHOT_E::SetWepStatus
                    return;
            L243f00:
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
                if (call.callGuest(8, 0x1b69f0, 0x243f10)) // GetWeaponElementAttr
                    return;
            L243f10:
                r[4].ud[0] = sx(world().dunShotEffect);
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
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5] = r[2];
                if (call.callGuest(8, 0x1ae310, 0x243f50)) // CSHOT_E::SetDmg
                    return;
            L243f50:
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5].ud[0] = 0x2d;
                if (call.callGuest(8, 0x1ae1c0, 0x243f60)) // CSHOT_E::SetWait
                    return;
            L243f60:
                f[12] = gpWord(call, -0x7c24);
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x243f70)) // SwordDmgCheck1
                    return;
            }
        L243f70:
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0xf;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
            }
        }
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xf;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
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
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[2].ud[0] = sx(world().dunTarget);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[2].uw[0];
            }
            r[4].ud[0] = sx(world().dunShotEffect);
            if (call.callGuest(8, 0x1acb30, 0x24402c)) // CSHOT_E::EndEffect
                return;
        }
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

    // void ToanKey_On(): Toan's attack started by the keys (the battle told: dunBattleTold).
    DC_ROUTINE(0x241450, "ToanKey_On__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2414f0: goto L2414f0;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).attackCooldown));
        if (sd(r[3].ud[0]) <= 0)
        {
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboTimer = 0;
                r[2].ud[0] = 0x24;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = 0;
                r[2].ud[0] = 0x3f800000;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackScale = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectStarted = 0;
                w.dunBattleTold = r[3].uw[0];
                r[2].ud[0] = 0x43080000;
                r[1].ud[0] = 0x1ea0000;
                charaMain(call.ram).motionFrame = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboWindow = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboQueued = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea1d20;
                r[5].ud[0] = sx(call.sp() + 0x10);
                if (call.callGuest(8, 0x156ef0, 0x2414f0)) // CObject::GetRotation
                    return;
            L2414f0:
                f[0] = word(call, call.sp() + 0x14);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackFacing = f[0];
                goto L241674;
            }
            r[1].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
            r[3].ud[0] = 0x24;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).comboWindow);
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[3].ud[0] = 0x41a00000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L241560;
                    }
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboQueued = r[3].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboTimer = 0;
                }
            }
        L241560:
            r[1].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
            r[3].ud[0] = 0x25;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).comboWindow);
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[3].ud[0] = 0x41a00000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L2415bc;
                    }
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboQueued = r[3].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboTimer = 0;
                }
            }
        L2415bc:
            r[1].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
            r[3].ud[0] = 0x26;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).comboWindow);
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[3].ud[0] = 0x41a00000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L241618;
                    }
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboQueued = r[3].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboTimer = 0;
                }
            }
        L241618:
            r[1].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
            r[3].ud[0] = 0x27;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).comboWindow);
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[3].ud[0] = 0x41a00000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L241674;
                    }
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboQueued = r[3].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboTimer = 0;
                }
            }
        }
    L241674:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x241450, 0x2414f0);

    // void ToanKey_Play(): Toan's attack by the keys: its combo, swings, shots and effects.
    DC_ROUTINE(0x241690, "ToanKey_Play__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x2416c4: goto L2416c4;
        case 0x241714: goto L241714;
        case 0x241728: goto L241728;
        case 0x241794: goto L241794;
        case 0x2417a4: goto L2417a4;
        case 0x2417c0: goto L2417c0;
        case 0x241830: goto L241830;
        case 0x241840: goto L241840;
        case 0x24185c: goto L24185c;
        case 0x2418c8: goto L2418c8;
        case 0x2418d8: goto L2418d8;
        case 0x2418f8: goto L2418f8;
        case 0x241968: goto L241968;
        case 0x241978: goto L241978;
        case 0x241998: goto L241998;
        case 0x2419f4: goto L2419f4;
        case 0x241a28: goto L241a28;
        case 0x241a38: goto L241a38;
        case 0x241a58: goto L241a58;
        case 0x241a9c: goto L241a9c;
        case 0x241ab0: goto L241ab0;
        case 0x241abc: goto L241abc;
        case 0x241af4: goto L241af4;
        case 0x241b04: goto L241b04;
        case 0x241b24: goto L241b24;
        case 0x241b6c: goto L241b6c;
        case 0x241b80: goto L241b80;
        case 0x241b8c: goto L241b8c;
        case 0x241bc4: goto L241bc4;
        case 0x241bd4: goto L241bd4;
        case 0x241bf4: goto L241bf4;
        case 0x241c14: goto L241c14;
        case 0x241ca0: goto L241ca0;
        case 0x241cc4: goto L241cc4;
        case 0x241ce8: goto L241ce8;
        case 0x241d04: goto L241d04;
        case 0x241d20: goto L241d20;
        case 0x241d3c: goto L241d3c;
        case 0x241d60: goto L241d60;
        case 0x241d84: goto L241d84;
        case 0x241da8: goto L241da8;
        case 0x241dcc: goto L241dcc;
        case 0x241de8: goto L241de8;
        case 0x241e04: goto L241e04;
        case 0x241e2c: goto L241e2c;
        case 0x241e38: goto L241e38;
        case 0x241e4c: goto L241e4c;
        case 0x241e64: goto L241e64;
        case 0x241edc: goto L241edc;
        case 0x241f60: goto L241f60;
        case 0x24205c: goto L24205c;
        case 0x24207c: goto L24207c;
        case 0x242134: goto L242134;
        case 0x242154: goto L242154;
        case 0x2421d0: goto L2421d0;
        case 0x242290: goto L242290;
        case 0x2422b0: goto L2422b0;
        case 0x24235c: goto L24235c;
        case 0x24237c: goto L24237c;
        case 0x2423f0: goto L2423f0;
        case 0x2424b0: goto L2424b0;
        case 0x2424d0: goto L2424d0;
        case 0x24257c: goto L24257c;
        case 0x24259c: goto L24259c;
        case 0x242610: goto L242610;
        case 0x2426d0: goto L2426d0;
        case 0x2427e8: goto L2427e8;
        case 0x2428a0: goto L2428a0;
        case 0x24293c: goto L24293c;
        case 0x2429bc: goto L2429bc;
        case 0x242a84: goto L242a84;
        case 0x242ab4: goto L242ab4;
        case 0x242adc: goto L242adc;
        case 0x242af0: goto L242af0;
        case 0x242b04: goto L242b04;
        case 0x242b24: goto L242b24;
        case 0x242b34: goto L242b34;
        case 0x242b44: goto L242b44;
        case 0x242b54: goto L242b54;
        case 0x242b64: goto L242b64;
        case 0x242b78: goto L242b78;
        case 0x242ba8: goto L242ba8;
        case 0x242c48: goto L242c48;
        case 0x242d88: goto L242d88;
        case 0x242d98: goto L242d98;
        case 0x242db0: goto L242db0;
        case 0x242e08: goto L242e08;
        case 0x242ef4: goto L242ef4;
        case 0x242f20: goto L242f20;
        default: break;
        }
        call.open(0x110, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1ea0000;
        f[20] = charaMain(call.ram).motionFrame;
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half04, call.ram, r[2].uw[0])));
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x2416c4)) // StatusErrCheck
            return;
    L2416c4:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] << 1);
        }
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[2].uw[0] + 0x65);
        }
        r[2].ud[0] = 0x66;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2416f8;
    L2416f8:
        r[2].ud[0] = sx(w.dunPlayerChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fd78;
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1b6f30, 0x241714)) // getFramePos
            return;
    L241714:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x241728)) // sceVu0CopyVector
            return;
    L241728:
        r[2].ud[0] = 0x339;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2417c0;
        }
        r[2].ud[0] = 0x444f0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2417c0;
        }
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        f[12] = gpWord(call, -0x7b88);
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x241794)) // CCollisionData::Set
            return;
    L241794:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x241370, 0x2417a4)) // basic_damage
            return;
    L2417a4:
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[12] = gpWord(call, -0x7cf8);
        f[13] = gpWord(call, -0x7ba0);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x2417c0)) // CCollisionData::SetKickBack
            return;
    L2417c0:
        r[2].ud[0] = 0x341;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L24185c;
        }
        r[2].ud[0] = 0x343;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L24185c;
        }
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        f[12] = gpWord(call, -0x7b84);
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x241830)) // CCollisionData::Set
            return;
    L241830:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x241370, 0x241840)) // basic_damage
            return;
    L241840:
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[12] = gpWord(call, -0x7cf8);
        f[13] = gpWord(call, -0x7ba0);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x24185c)) // CCollisionData::SetKickBack
            return;
    L24185c:
        r[2].ud[0] = 0x34a;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2418f8;
        }
        r[2].ud[0] = 0x44530000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2418f8;
        }
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        f[12] = gpWord(call, -0x7b80);
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x2418c8)) // CCollisionData::Set
            return;
    L2418c8:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x241370, 0x2418d8)) // basic_damage
            return;
    L2418d8:
        r[2].ud[0] = 0x3fc00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7d70);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x2418f8)) // CCollisionData::SetKickBack
            return;
    L2418f8:
        r[2].ud[0] = 0x353;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L241998;
        }
        r[2].ud[0] = 0x356;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L241998;
        }
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        f[12] = gpWord(call, -0x7b80);
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x241968)) // CCollisionData::Set
            return;
    L241968:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x241370, 0x241978)) // basic_damage
            return;
    L241978:
        r[2].ud[0] = 0x40000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7c94);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x241998)) // CCollisionData::SetKickBack
            return;
    L241998:
        r[2].ud[0] = 0x35e;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L241a58;
        }
        r[2].ud[0] = 0x362;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L241a58;
        }
        f[0] = r[16].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7b7c);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x2419f4)) // fptosi
            return;
    L2419f4:
        r[16] = r[2];
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        f[12] = gpWord(call, -0x7b80);
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x241a28)) // CCollisionData::Set
            return;
    L241a28:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x241370, 0x241a38)) // basic_damage
            return;
    L241a38:
        r[2].ud[0] = 0x40400000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7d70);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x241a58)) // CCollisionData::SetKickBack
            return;
    L241a58:
        r[2].ud[0] = 0x43410000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L241b24;
        }
        r[2].ud[0] = 0x43440000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L241b24;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x1103f0, 0x241a9c)) // litodp
            return;
    L241a9c:
        r[3].ud[0] = 0x3ff80000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x241ab0)) // dpmul
            return;
    L241ab0:
        r[4] = r[2];
        if (call.callGuest(8, 0x1104a8, 0x241abc)) // dptoli
            return;
    L241abc:
        r[16] = r[2];
        r[2].ud[0] = 0x40c00000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x241af4)) // CCollisionData::Set
            return;
    L241af4:
        r[4].ud[0] = 2;
        r[5] = {};
        if (call.callGuest(8, 0x241370, 0x241b04)) // basic_damage
            return;
    L241b04:
        r[2].ud[0] = 0x40400000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7d70);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x241b24)) // CCollisionData::SetKickBack
            return;
    L241b24:
        r[2].ud[0] = 0x44340000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L241bf4;
        }
        r[2].ud[0] = 0x2d2;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L241bf4;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x1103f0, 0x241b6c)) // litodp
            return;
    L241b6c:
        r[3].ud[0] = 0x3ff80000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x241b80)) // dpmul
            return;
    L241b80:
        r[4] = r[2];
        if (call.callGuest(8, 0x1104a8, 0x241b8c)) // dptoli
            return;
    L241b8c:
        r[16] = r[2];
        r[2].ud[0] = 0x41400000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x241bc4)) // CCollisionData::Set
            return;
    L241bc4:
        r[4].ud[0] = 3;
        r[5] = {};
        if (call.callGuest(8, 0x241370, 0x241bd4)) // basic_damage
            return;
    L241bd4:
        r[2].ud[0] = 0x40400000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[13] = gpWord(call, -0x7d70);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x241bf4)) // CCollisionData::SetKickBack
            return;
    L241bf4:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2965c0;
        r[3].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[3] = {};
        goto L241c70;
    L241c14:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).keyData);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0x4);
        f[1] = bozo::ps2f::fromInt(f[1]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L241c6c;
        }
        {
            const bool c = bozo::ps2f::le(f[1], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L241c6c;
        }
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).gaugeGainBlock = static_cast<uint16_t>(r[2].uw[0]);
    L241c6c:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L241c70:
        r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x241c14))
                return;
            goto L241c14;
        }
        r[2].ud[0] = 0x339;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7b78);
        f[14] = f[20];
        r[4].ud[0] = 0x190;
        if (call.callGuest(8, 0x241320, 0x241ca0)) // sound_play
            return;
    L241ca0:
        r[2].ud[0] = 0x341;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7b74);
        f[14] = f[20];
        r[4].ud[0] = 0x191;
        if (call.callGuest(8, 0x241320, 0x241cc4)) // sound_play
            return;
    L241cc4:
        r[2].ud[0] = 0x34a;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7b70);
        f[14] = f[20];
        r[4].ud[0] = 0x190;
        if (call.callGuest(8, 0x241320, 0x241ce8)) // sound_play
            return;
    L241ce8:
        r[2].ud[0] = 0x44550000;
        f[12] = r[2].uw[0];
        f[13] = gpWord(call, -0x7b6c);
        f[14] = f[20];
        r[4].ud[0] = 0x190;
        if (call.callGuest(8, 0x241320, 0x241d04)) // sound_play
            return;
    L241d04:
        r[2].ud[0] = 0x44580000;
        f[12] = r[2].uw[0];
        f[13] = gpWord(call, -0x7b68);
        f[14] = f[20];
        r[4].ud[0] = 0x191;
        if (call.callGuest(8, 0x241320, 0x241d20)) // sound_play
            return;
    L241d20:
        r[2].ud[0] = 0x43410000;
        f[12] = r[2].uw[0];
        f[13] = gpWord(call, -0x7b64);
        f[14] = f[20];
        r[4].ud[0] = 0x191;
        if (call.callGuest(8, 0x241320, 0x241d3c)) // sound_play
            return;
    L241d3c:
        r[2].ud[0] = 0x2cd;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7b60);
        f[14] = f[20];
        r[4].ud[0] = 0x191;
        if (call.callGuest(8, 0x241320, 0x241d60)) // sound_play
            return;
    L241d60:
        r[2].ud[0] = 0x339;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7b78);
        f[14] = f[20];
        r[4].ud[0] = 0x1a4;
        if (call.callGuest(8, 0x241320, 0x241d84)) // sound_play
            return;
    L241d84:
        r[2].ud[0] = 0x341;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7b74);
        f[14] = f[20];
        r[4].ud[0] = 0x1a5;
        if (call.callGuest(8, 0x241320, 0x241da8)) // sound_play
            return;
    L241da8:
        r[2].ud[0] = 0x34a;
        f[0] = r[2].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        f[13] = gpWord(call, -0x7b70);
        f[14] = f[20];
        r[4].ud[0] = 0x1a5;
        if (call.callGuest(8, 0x241320, 0x241dcc)) // sound_play
            return;
    L241dcc:
        r[2].ud[0] = 0x44550000;
        f[12] = r[2].uw[0];
        f[13] = gpWord(call, -0x7b6c);
        f[14] = f[20];
        r[4].ud[0] = 0x1a4;
        if (call.callGuest(8, 0x241320, 0x241de8)) // sound_play
            return;
    L241de8:
        r[2].ud[0] = 0x44580000;
        f[12] = r[2].uw[0];
        f[13] = gpWord(call, -0x7b68);
        f[14] = f[20];
        r[4].ud[0] = 0x1a6;
        if (call.callGuest(8, 0x241320, 0x241e04)) // sound_play
            return;
    L241e04:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2965d0;
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x128e30, 0x241e2c)) // CFrame::GetRotation
            return;
    L241e2c:
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1218a8, 0x241e38)) // sceVu0UnitMatrix
            return;
    L241e38:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        f[12] = word(call, call.sp() + 0x84);
        if (call.callGuest(8, 0x121a98, 0x241e4c)) // sceVu0RotMatrixY
            return;
    L241e4c:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4580;
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121588, 0x241e64)) // sceVu0ApplyMatrix
            return;
    L241e64:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x24;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x444d0000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L241ebc;
            }
            f[0] = gpWord(call, -0x7b5c);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L241ebc;
            }
            f[0] = gpWord(call, -0x7b58);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = f[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
        L241ebc:
            r[2].ud[0] = 0x24;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[2].uw[0];
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(w.dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x241edc)) // CGamePad::On
                return;
        L241edc:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x244);
            f[21] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x444e0000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L241f60;
            }
            r[3].ud[0] = 0x339;
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L241f60;
            }
            r[2].ud[0] = 0x42000000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x42800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = 8;
            if (call.callGuest(8, 0x1d6640, 0x241f60)) // CWeaponEffect::Set
                return;
        L241f60:
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[4].uw[0];
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[21], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L2420e8;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[21]);
                call.leaveCondition(c);
                if (!c)
                    goto L2420e8;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 0xe;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeSpeed = 0;
            }
            else
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).comboQueued);
                if (r[3].ud[0] == r[4].ud[0])
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[2].ud[0] = 0x41c80000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).gauge = f[1];
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L242028;
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).gauge = 0;
                L242028:
                    r[2].ud[0] = 0x25;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackKind = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[2].uw[0];
                    r[2].ud[0] = 1;
                    w.dunBattleTold = r[2].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29fd78;
                    if (call.callGuest(8, 0x128700, 0x24205c)) // CFrame::SearchFrame
                        return;
                L24205c:
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).sinceAttack = 0;
                    r[1].ud[0] = 0x1dc0000;
                    f[12] = btActStatus(call.ram).moveX;
                    r[1].ud[0] = 0x1dc0000;
                    f[13] = btActStatus(call.ram).moveZ;
                    if (call.callGuest(8, 0x11dd40, 0x24207c)) // atan2f
                        return;
                L24207c:
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackFacing = f[0];
                    goto L2420d8;
                }
                r[3].ud[0] = sx(w.dunTarget);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectState = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeSpeed = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeDecay = 0;
                r[3].ud[0] = 0xf;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackCooldown = static_cast<uint16_t>(r[3].uw[0]);
            }
        L2420d8:
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboQueued = 0;
        }
    L2420e8:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x25;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).moveDist;
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242154;
            }
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            r[1].ud[0] = 0x1dc0000;
            f[12] = btActStatus(call.ram).attackFacing;
            if (call.callGuest(8, 0x140810, 0x242134)) // unitRotation
                return;
        L242134:
            f[12] = 0;
            f[14] = f[12];
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            f[13] = f[0];
            if (call.callGuest(8, 0x128dc0, 0x242154)) // CFrame::SetRotation
                return;
        L242154:
            r[3].ud[0] = 0x25;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x254);
            f[21] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x44500000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L2421d0;
            }
            r[3].ud[0] = 0x341;
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L2421d0;
            }
            r[2].ud[0] = 0x42000000;
            f[12] = r[2].uw[0];
            f[13] = f[12];
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = 0xa;
            if (call.callGuest(8, 0x1d6640, 0x2421d0)) // CWeaponEffect::Set
                return;
        L2421d0:
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[4].uw[0];
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[21], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242310;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[21]);
                call.leaveCondition(c);
                if (!c)
                    goto L242310;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).comboQueued);
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                f[1] = btActStatus(call.ram).gauge;
                r[2].ud[0] = 0x41c80000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L24225c;
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
            L24225c:
                r[2].ud[0] = 0x26;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[2].uw[0];
                r[2].ud[0] = 1;
                w.dunBattleTold = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29fd78;
                if (call.callGuest(8, 0x128700, 0x242290)) // CFrame::SearchFrame
                    return;
            L242290:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                r[1].ud[0] = 0x1dc0000;
                f[12] = btActStatus(call.ram).moveX;
                r[1].ud[0] = 0x1dc0000;
                f[13] = btActStatus(call.ram).moveZ;
                if (call.callGuest(8, 0x11dd40, 0x2422b0)) // atan2f
                    return;
            L2422b0:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackFacing = f[0];
            }
            else
            {
                r[3].ud[0] = sx(w.dunTarget);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectState = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeSpeed = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeDecay = 0;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboQueued = 0;
        }
    L242310:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x26;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).moveDist;
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L24237c;
            }
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            r[1].ud[0] = 0x1dc0000;
            f[12] = btActStatus(call.ram).attackFacing;
            if (call.callGuest(8, 0x140810, 0x24235c)) // unitRotation
                return;
        L24235c:
            f[12] = 0;
            f[14] = f[12];
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            f[13] = f[0];
            if (call.callGuest(8, 0x128dc0, 0x24237c)) // CFrame::SetRotation
                return;
        L24237c:
            r[3].ud[0] = 0x26;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x264);
            f[21] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x349;
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L2423f0;
            }
            f[0] = gpWord(call, -0x7b54);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L2423f0;
            }
            r[2].ud[0] = 0x42000000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x42800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = 8;
            if (call.callGuest(8, 0x1d6640, 0x2423f0)) // CWeaponEffect::Set
                return;
        L2423f0:
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[4].uw[0];
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[21], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242530;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[21]);
                call.leaveCondition(c);
                if (!c)
                    goto L242530;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).comboQueued);
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                f[1] = btActStatus(call.ram).gauge;
                r[2].ud[0] = 0x41c80000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L24247c;
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
            L24247c:
                r[2].ud[0] = 0x27;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[2].uw[0];
                r[2].ud[0] = 1;
                w.dunBattleTold = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29fd78;
                if (call.callGuest(8, 0x128700, 0x2424b0)) // CFrame::SearchFrame
                    return;
            L2424b0:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                r[1].ud[0] = 0x1dc0000;
                f[12] = btActStatus(call.ram).moveX;
                r[1].ud[0] = 0x1dc0000;
                f[13] = btActStatus(call.ram).moveZ;
                if (call.callGuest(8, 0x11dd40, 0x2424d0)) // atan2f
                    return;
            L2424d0:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackFacing = f[0];
            }
            else
            {
                r[3].ud[0] = sx(w.dunTarget);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectState = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeSpeed = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeDecay = 0;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboQueued = 0;
        }
    L242530:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x27;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).moveDist;
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L24259c;
            }
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            r[1].ud[0] = 0x1dc0000;
            f[12] = btActStatus(call.ram).attackFacing;
            if (call.callGuest(8, 0x140810, 0x24257c)) // unitRotation
                return;
        L24257c:
            f[12] = 0;
            f[14] = f[12];
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            f[13] = f[0];
            if (call.callGuest(8, 0x128dc0, 0x24259c)) // CFrame::SetRotation
                return;
        L24259c:
            r[3].ud[0] = 0x27;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x274);
            f[21] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x351;
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242610;
            }
            f[0] = gpWord(call, -0x7b50);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L242610;
            }
            r[2].ud[0] = 0x42000000;
            f[12] = r[2].uw[0];
            f[13] = f[12];
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = 0xa;
            if (call.callGuest(8, 0x1d6640, 0x242610)) // CWeaponEffect::Set
                return;
        L242610:
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[4].uw[0];
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[21], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242730;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[21]);
                call.leaveCondition(c);
                if (!c)
                    goto L242730;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).comboQueued);
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                f[1] = btActStatus(call.ram).gauge;
                r[2].ud[0] = 0x41c80000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L24269c;
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
            L24269c:
                r[2].ud[0] = 0x28;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[2].uw[0];
                r[2].ud[0] = 1;
                w.dunBattleTold = r[2].uw[0];
                r[1].ud[0] = 0x1ea0000;
                r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29fd78;
                if (call.callGuest(8, 0x128700, 0x2426d0)) // CFrame::SearchFrame
                    return;
            L2426d0:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
            }
            else
            {
                r[3].ud[0] = sx(w.dunTarget);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectState = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeSpeed = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeDecay = 0;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboQueued = 0;
        }
    L242730:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x28;
        if (r[4].ud[0] == r[3].ud[0])
        {
            f[0] = gpWord(call, -0x7b4c);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242784;
            }
            r[3].ud[0] = 0x44590000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L242784;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
        L242784:
            r[3].ud[0] = 0x28;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[3].ud[0] = 0x35d;
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L2427e8;
            }
            f[0] = gpWord(call, -0x7b48);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L2427e8;
            }
            r[2].ud[0] = 0x41c00000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x42000000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = 0xe;
            if (call.callGuest(8, 0x1d6640, 0x2427e8)) // CWeaponEffect::Set
                return;
        L2427e8:
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x284);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242878;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L242878;
            }
            r[3].ud[0] = sx(w.dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboQueued = 0;
        }
    L242878:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xe;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(w.dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x2428a0)) // CGamePad::On
                return;
        L2428a0:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0xe;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).attackScale;
            f[0] = gpWord(call, -0x7b44);
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackScale = f[1];
            r[3].ud[0] = 0x3fc00000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L24293c;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).effectStarted);
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectStarted = r[2].uw[0];
                r[2].ud[0] = 0x41700000;
                f[12] = r[2].uw[0];
                r[2].ud[0] = 0x3f800000;
                f[13] = r[2].uw[0];
                f[14] = 0;
                r[2].ud[0] = 0x42f40000;
                f[15] = r[2].uw[0];
                r[2].ud[0] = 0x43500000;
                f[16] = r[2].uw[0];
                if (call.callGuest(8, 0x1dc1000, 0x24293c)) // setUnitAmbientAnime
                    return;
            }
        L24293c:
            r[3].ud[0] = sx(world().dunStatus);
            r[3].ud[0] = sx(DC_FIELD(CDngStatusData, specialSkill0, call.ram, r[3].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x1dc0000;
                f[1] = btActStatus(call.ram).attackScale;
                r[3].ud[0] = 0x40200000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L2429bc;
                }
                r[1].ud[0] = 0x1dc0000;
                r[4].ud[0] = sx(btActStatus(call.ram).effectStarted);
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 2;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).effectStarted = r[2].uw[0];
                    r[2].ud[0] = 0x41700000;
                    f[12] = r[2].uw[0];
                    r[2].ud[0] = 0x3f800000;
                    f[13] = r[2].uw[0];
                    f[14] = 0;
                    r[2].ud[0] = 0x42f40000;
                    f[15] = r[2].uw[0];
                    r[2].ud[0] = 0x43500000;
                    f[16] = r[2].uw[0];
                    if (call.callGuest(8, 0x1dc1000, 0x2429bc)) // setUnitAmbientAnime
                        return;
                }
            }
        L2429bc:
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            r[4].ud[0] = 1;
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                f[1] = btActStatus(call.ram).attackScale;
                r[3].ud[0] = 0x3fc00000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L242bb0;
                }
                r[17] = {};
                r[3].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = sx(DC_FIELD(CDngStatusData, specialSkill0, call.ram, r[3].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x40200000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L242a28;
                    }
                    r[17] = r[4];
                }
            L242a28:
                r[3].ud[0] = 0x40400000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L242a4c;
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackScale = r[3].uw[0];
            L242a4c:
                if (r[17].ud[0] == 0)
                {
                    r[2].ud[0] = 0xf;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackKind = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[2].uw[0];
                    r[2].ud[0] = 1;
                    w.dunBattleTold = r[2].uw[0];
                    r[2].ud[0] = 0x40000000;
                    f[12] = r[2].uw[0];
                    r[4] = {};
                    if (call.callGuest(8, 0x1db9b30, 0x242a84)) // SwordDmgCheck1
                        return;
                }
            L242a84:
                if (r[17].ud[0] != 0)
                {
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x2965e0;
                    r[3].ud[0] = sx(call.sp() + 0xe0);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[4].ud[0] = sx(call.sp() + 0xd0);
                    r[2].ud[0] = 0x1ea0000;
                    r[5].ud[0] = 0x1ea1d30;
                    if (call.callGuest(8, 0x121830, 0x242ab4)) // sceVu0CopyVector
                        return;
                L242ab4:
                    r[4].ud[0] = sx(w.dunShotEffect);
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7] = {};
                    r[8].ud[0] = sx(0xffffffff);
                    r[9] = {};
                    r[10] = {};
                    r[11] = r[8];
                    if (call.callGuest(8, 0x1add60, 0x242adc)) // CSHOT_E::Set
                        return;
                L242adc:
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = sx(w.dunShotEffect);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
                    if (call.callGuest(8, 0x1ae3c0, 0x242af0)) // CSHOT_E::SetVsMonster
                        return;
                L242af0:
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
                    r[4].ud[0] = sx(w.dunShotEffect);
                    if (call.callGuest(8, 0x1ae380, 0x242b04)) // CSHOT_E::SetWepStatus
                        return;
                L242b04:
                    r[2].ud[0] = 0x3fc00000;
                    f[1] = r[2].uw[0];
                    f[0] = r[16].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x242b24)) // fptosi
                        return;
                L242b24:
                    r[4].ud[0] = sx(w.dunShotEffect);
                    r[5] = r[2];
                    if (call.callGuest(8, 0x1ae310, 0x242b34)) // CSHOT_E::SetDmg
                        return;
                L242b34:
                    r[4].ud[0] = sx(w.dunShotEffect);
                    r[5].ud[0] = 0x2d;
                    if (call.callGuest(8, 0x1ae1c0, 0x242b44)) // CSHOT_E::SetWait
                        return;
                L242b44:
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
                    if (call.callGuest(8, 0x1b69f0, 0x242b54)) // GetWeaponElementAttr
                        return;
                L242b54:
                    r[4].ud[0] = sx(w.dunShotEffect);
                    r[5] = r[2];
                    if (call.callGuest(8, 0x1ae350, 0x242b64)) // CSHOT_E::SetAttribute
                        return;
                L242b64:
                    r[2].ud[0] = 0x40400000;
                    f[12] = r[2].uw[0];
                    r[4] = {};
                    if (call.callGuest(8, 0x1db9b30, 0x242b78)) // SwordDmgCheck1
                        return;
                L242b78:
                    r[2].ud[0] = 0x18;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackKind = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[2].uw[0];
                    r[2].ud[0] = 1;
                    w.dunBattleTold = r[2].uw[0];
                    r[4].ud[0] = 0x1a7;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x242ba8)) // SndSePlay
                        return;
                L242ba8:
                    goto L242be0;
                L242bb0:
                    r[3].ud[0] = sx(w.dunTarget);
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x12;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).motion = r[3].uw[0];
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).effectState = 0;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = 0;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackRunning = 0;
                }
            }
        }
    L242be0:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x18;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x44340000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242c48;
            }
            f[0] = gpWord(call, -0x7b3c);
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L242c48;
            }
            r[2].ud[0] = 0x41e00000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x41800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = 0x1e;
            if (call.callGuest(8, 0x1d6640, 0x242c48)) // CWeaponEffect::Set
                return;
        L242c48:
            r[3].ud[0] = 0x1770;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackGuard = r[3].uw[0];
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackProtect = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).padOn = static_cast<uint16_t>(0);
            r[3].ud[0] = 0x18;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x184);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242d00;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L242d00;
            }
            r[3].ud[0] = sx(w.dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackGuard = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackProtect = 0;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).padOn = static_cast<uint16_t>(r[3].uw[0]);
        }
    L242d00:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xf;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[3].ud[0] = 0x1770;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackGuard = r[3].uw[0];
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackProtect = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).padOn = static_cast<uint16_t>(0);
            r[3].ud[0] = 0x433b0000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242e18;
            }
            r[3].ud[0] = 0x433c0000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L242e18;
            }
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x242d88)) // sceVu0CopyVector
                return;
        L242d88:
            f[12] = 0;
            r[4].ud[0] = sx(call.sp() + 0x100);
            if (call.callGuest(8, 0x1d41a0, 0x242d98)) // getCharacterVector
                return;
        L242d98:
            r[2].ud[0] = 0x41800000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x100);
            r[5] = r[4];
            if (call.callGuest(8, 0x122118, 0x242db0)) // sceVu0ScaleVectorXYZ
                return;
        L242db0:
            f[1] = word(call, call.sp() + 0x100);
            f[0] = word(call, call.sp() + 0xf0);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x100) = f[0];
            f[0] = word(call, call.sp() + 0xf4);
            word(call, call.sp() + 0x104) = f[0];
            f[1] = word(call, call.sp() + 0x108);
            f[0] = word(call, call.sp() + 0xf8);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x108) = f[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).jumping = r[2].uw[0];
            r[2].ud[0] = 0x42200000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc44b0;
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = sx(call.sp() + 0x100);
            f[12] = gpWord(call, -0x7f80);
            if (call.callGuest(8, 0x1d4080, 0x242e08)) // ParabolicInitialVector
                return;
        L242e08:
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).jumpVelZ = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).jumpVelX = 0;
        L242e18:
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[4].uw[0] + 0xf4);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242e84;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L242e84;
            }
            r[3].ud[0] = 0x10;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackKind = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[3].ud[0] = 1;
            w.dunBattleTold = r[3].uw[0];
            f[0] = word(call, r[4].uw[0] + 0x100);
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1ea0000;
            charaMain(call.ram).motionFrame = f[0];
        }
    L242e84:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x10;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).jumpVelY;
            f[0] = gpWord(call, -0x7b38);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L242f20;
            }
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackKind = r[2].uw[0];
            r[2].ud[0] = 1;
            w.dunBattleTold = r[2].uw[0];
            r[2].ud[0] = 0x41800000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x42800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = 0x14;
            if (call.callGuest(8, 0x1d6640, 0x242ef4)) // CWeaponEffect::Set
                return;
        L242ef4:
            r[1].ud[0] = 0x1ea0000;
            r[2].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[2].uw[0] + 0x30);
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1ea0000;
            charaMain(call.ram).motionFrame = f[0];
            r[4].ud[0] = 0x1a6;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x242f20)) // SndSePlay
                return;
        }
    L242f20:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[4].uw[0] + 0x34);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L242fa0;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L242fa0;
            }
            r[3].ud[0] = 0x19;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackKind = r[3].uw[0];
            r[3].ud[0] = 1;
            w.dunBattleTold = r[3].uw[0];
            f[0] = word(call, r[4].uw[0] + 0x190);
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1ea0000;
            charaMain(call.ram).motionFrame = f[0];
        }
    L242fa0:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x19;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).groundGap;
            r[3].ud[0] = 0x40000000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L243014;
            }
            r[3].ud[0] = 0x11;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackKind = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).jumping = 0;
            r[3].ud[0] = 1;
            w.dunBattleTold = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x110);
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1ea0000;
            charaMain(call.ram).motionFrame = f[0];
        }
    L243014:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x11;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x114);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L2430bc;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L2430bc;
            }
            r[3].ud[0] = sx(w.dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackGuard = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackProtect = 0;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).padOn = static_cast<uint16_t>(r[3].uw[0]);
        }
    L2430bc:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x241690, 0x2416c4, 0x241714, 0x241728, 0x241794, 0x2417a4, 0x2417c0, 0x241830, 0x241840, 0x24185c,
               0x2418c8, 0x2418d8, 0x2418f8, 0x241968, 0x241978, 0x241998, 0x2419f4, 0x241a28, 0x241a38, 0x241a58,
               0x241a9c, 0x241ab0, 0x241abc, 0x241af4, 0x241b04, 0x241b24, 0x241b6c, 0x241b80, 0x241b8c, 0x241bc4,
               0x241bd4, 0x241bf4, 0x241c14, 0x241ca0, 0x241cc4, 0x241ce8, 0x241d04, 0x241d20, 0x241d3c, 0x241d60,
               0x241d84, 0x241da8, 0x241dcc, 0x241de8, 0x241e04, 0x241e2c, 0x241e38, 0x241e4c, 0x241e64, 0x241edc,
               0x241f60, 0x24205c, 0x24207c, 0x242134, 0x242154, 0x2421d0, 0x242290, 0x2422b0, 0x24235c, 0x24237c,
               0x2423f0, 0x2424b0, 0x2424d0, 0x24257c, 0x24259c, 0x242610, 0x2426d0, 0x2427e8, 0x2428a0, 0x24293c,
               0x2429bc, 0x242a84, 0x242ab4, 0x242adc, 0x242af0, 0x242b04, 0x242b24, 0x242b34, 0x242b44, 0x242b54,
               0x242b64, 0x242b78, 0x242ba8, 0x242c48, 0x242d88, 0x242d98, 0x242db0, 0x242e08, 0x242ef4, 0x242f20);

    // void UngagaKey_On(): Ungaga's attack started by the keys.
    DC_ROUTINE(0x2430e0, "UngagaKey_On__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x243188: goto L243188;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).attackCooldown));
        if (sd(r[3].ud[0]) <= 0)
        {
            r[3].ud[0] = sx(world().dunStatus);
            r[5].ud[0] = 1;
            DC_FIELD(CDngStatusData, specialSkill4, call.ram, r[3].uw[0]) = r[5].uw[0];
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboTimer = 0;
                r[2].ud[0] = 0x25;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = r[5].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = 0;
                r[2].ud[0] = 0x3f800000;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackScale = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectStarted = 0;
                w.dunBattleTold = r[5].uw[0];
                r[2].ud[0] = 0x43080000;
                r[1].ud[0] = 0x1ea0000;
                charaMain(call.ram).motionFrame = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboWindow = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).comboQueued = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea1d20;
                r[5].ud[0] = sx(call.sp() + 0x10);
                if (call.callGuest(8, 0x156ef0, 0x243188)) // CObject::GetRotation
                    return;
            L243188:
                f[0] = word(call, call.sp() + 0x14);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackFacing = f[0];
                goto L243250;
            }
            r[1].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
            r[3].ud[0] = 0x25;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).comboWindow);
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[3].ud[0] = 0x42200000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L2431f4;
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboQueued = r[5].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboTimer = 0;
                }
            }
        L2431f4:
            r[1].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
            r[3].ud[0] = 0x26;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).comboWindow);
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[3].ud[0] = 0x42200000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L243250;
                    }
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboQueued = r[3].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboTimer = 0;
                }
            }
        }
    L243250:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2430e0, 0x243188);

    // void GoroKey_On(): Goro's attack started by the keys.
    DC_ROUTINE(0x244050, "GoroKey_On__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x244104: goto L244104;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).gauge;
            r[3].ud[0] = 0x42c80000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L244110;
            }
            r[2].ud[0] = 0x24;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackKind = r[2].uw[0];
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).buttonReleased = 0;
            r[2].ud[0] = 0x3f800000;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackScale = r[2].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).gauge = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectStarted = 0;
            w.dunBattleTold = r[3].uw[0];
            r[2].ud[0] = 0x43080000;
            r[1].ud[0] = 0x1ea0000;
            charaMain(call.ram).motionFrame = r[2].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboQueued = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).sinceAttack = 0;
            r[2].ud[0] = 0x1ea0000;
            r[4].ud[0] = 0x1ea1d20;
            r[5].ud[0] = sx(call.sp() + 0x10);
            if (call.callGuest(8, 0x156ef0, 0x244104)) // CObject::GetRotation
                return;
        L244104:
            f[0] = word(call, call.sp() + 0x14);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackFacing = f[0];
        L244110:
            goto L244118;
        }
    L244118:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x244050, 0x244104);

    // void GoroKey_Play(): Goro's attack by the keys: its charge, swing and effects.
    DC_ROUTINE(0x244130, "GoroKey_Play__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x244160: goto L244160;
        case 0x2441c4: goto L2441c4;
        case 0x2441d8: goto L2441d8;
        case 0x244244: goto L244244;
        case 0x244254: goto L244254;
        case 0x244274: goto L244274;
        case 0x2442b8: goto L2442b8;
        case 0x2442cc: goto L2442cc;
        case 0x2442d8: goto L2442d8;
        case 0x244310: goto L244310;
        case 0x24436c: goto L24436c;
        case 0x244418: goto L244418;
        case 0x24442c: goto L24442c;
        case 0x244440: goto L244440;
        case 0x24445c: goto L24445c;
        case 0x24446c: goto L24446c;
        case 0x24447c: goto L24447c;
        case 0x24448c: goto L24448c;
        case 0x24449c: goto L24449c;
        case 0x2444bc: goto L2444bc;
        case 0x244578: goto L244578;
        case 0x2445c0: goto L2445c0;
        case 0x244608: goto L244608;
        case 0x24464c: goto L24464c;
        case 0x244694: goto L244694;
        case 0x2446bc: goto L2446bc;
        case 0x2446c8: goto L2446c8;
        case 0x2446dc: goto L2446dc;
        case 0x2446f4: goto L2446f4;
        case 0x244778: goto L244778;
        case 0x244918: goto L244918;
        case 0x244944: goto L244944;
        case 0x2449d4: goto L2449d4;
        case 0x244a44: goto L244a44;
        case 0x244a58: goto L244a58;
        default: break;
        }
        call.open(0xe0, saves);
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1ea0000;
        f[20] = charaMain(call.ram).motionFrame;
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half04, call.ram, r[2].uw[0])));
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x244160)) // StatusErrCheck
            return;
    L244160:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] << 1);
        }
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[2].uw[0] + 0x65);
        }
        r[2].ud[0] = 0x66;
        if (r[3].ud[0] != r[2].ud[0])
            goto L244194;
    L244194:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x296610;
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = sx(w.dunPlayerChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29fd80;
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1b6f30, 0x2441c4)) // getFramePos
            return;
    L2441c4:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x2441d8)) // sceVu0CopyVector
            return;
    L2441d8:
        r[2].ud[0] = 0x42c60000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L244274;
        }
        r[2].ud[0] = 0x42cc0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L244274;
        }
        r[2].ud[0] = 0x40a00000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x244244)) // CCollisionData::Set
            return;
    L244244:
        r[4] = {};
        r[5].ud[0] = 2;
        if (call.callGuest(8, 0x241370, 0x244254)) // basic_damage
            return;
    L244254:
        r[2].ud[0] = 0x40200000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x60);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x244274)) // CCollisionData::SetKickBack
            return;
    L244274:
        r[2].ud[0] = 0x43e70000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2443c0;
        }
        r[2].ud[0] = 0x43f10000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2443c0;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x1103f0, 0x2442b8)) // litodp
            return;
    L2442b8:
        r[3].ud[0] = 0x3ff80000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x2442cc)) // dpmul
            return;
    L2442cc:
        r[4] = r[2];
        if (call.callGuest(8, 0x1104a8, 0x2442d8)) // dptoli
            return;
    L2442d8:
        r[16] = r[2];
        r[2].ud[0] = 0x40a00000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6] = r[16];
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x244310)) // CCollisionData::Set
            return;
    L244310:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[5].ud[0] = sx(world().dunCollision);
        r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x64) = r[4].uw[0];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
        r[5].ud[0] = sx(world().dunCollision);
        r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x6c) = r[4].uw[0];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
        r[17].ud[0] = sx(world().dunCollision);
        if (call.callGuest(8, 0x1b69f0, 0x24436c)) // GetWeaponElementAttr
            return;
    L24436c:
        r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[17].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0x50) = r[2].uw[0];
        r[5].ud[0] = sx(world().dunCollision);
        r[4].ud[0] = 2;
        r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x58) = r[4].uw[0];
        r[4].ud[0] = 1;
        r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x60) = r[4].uw[0];
    L2443c0:
        r[2].ud[0] = 0x43f10000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2444e0;
        }
        f[0] = gpWord(call, -0x7b34);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2444e0;
        }
        r[4].ud[0] = sx(w.dunShotEffect);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x40);
        r[7].ud[0] = 2;
        r[8].ud[0] = sx(0xffffffff);
        r[9] = {};
        r[10] = {};
        r[11] = r[8];
        if (call.callGuest(8, 0x1add60, 0x244418)) // CSHOT_E::Set
            return;
    L244418:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
        r[4].ud[0] = sx(w.dunShotEffect);
        if (call.callGuest(8, 0x1ae380, 0x24442c)) // CSHOT_E::SetWepStatus
            return;
    L24442c:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = sx(w.dunShotEffect);
        r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
        if (call.callGuest(8, 0x1ae3c0, 0x244440)) // CSHOT_E::SetVsMonster
            return;
    L244440:
        f[0] = r[16].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7cf8);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x24445c)) // fptosi
            return;
    L24445c:
        r[4].ud[0] = sx(w.dunShotEffect);
        r[5] = r[2];
        if (call.callGuest(8, 0x1ae310, 0x24446c)) // CSHOT_E::SetDmg
            return;
    L24446c:
        r[4].ud[0] = sx(w.dunShotEffect);
        r[5].ud[0] = 0x2d;
        if (call.callGuest(8, 0x1ae1c0, 0x24447c)) // CSHOT_E::SetWait
            return;
    L24447c:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x1b69f0, 0x24448c)) // GetWeaponElementAttr
            return;
    L24448c:
        r[4].ud[0] = sx(w.dunShotEffect);
        r[5] = r[2];
        if (call.callGuest(8, 0x1ae350, 0x24449c)) // CSHOT_E::SetAttribute
            return;
    L24449c:
        r[2].ud[0] = 0x40200000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x60);
        f[13] = gpWord(call, -0x7f80);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1b5ae0, 0x2444bc)) // CCollisionData::SetKickBack
            return;
    L2444bc:
        r[2].ud[0] = 0x41000000;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeAmount = r[2].uw[0];
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeDecay = f[0];
        r[2].ud[0] = 0x1e;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeFrames = r[2].uw[0];
    L2444e0:
        r[2].ud[0] = 0x42ce0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L244534;
        }
        f[0] = gpWord(call, -0x7b30);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L244534;
        }
        r[2].ud[0] = 0x40000000;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeAmount = r[2].uw[0];
        f[0] = gpWord(call, -0x7bec);
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeDecay = f[0];
        r[2].ud[0] = 0x14;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shakeFrames = r[2].uw[0];
    L244534:
        r[2].ud[0] = 0x42c40000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L244578;
        }
        f[0] = gpWord(call, -0x7b2c);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L244578;
        }
        r[4].ud[0] = 0x1a4;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x244578)) // SndSePlay
            return;
    L244578:
        r[2].ud[0] = 0x1d7;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L2445c0;
        }
        f[0] = gpWord(call, -0x7b28);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L2445c0;
        }
        r[4].ud[0] = 0x1a5;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x2445c0)) // SndSePlay
            return;
    L2445c0:
        r[2].ud[0] = 0x1d7;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L244608;
        }
        f[0] = gpWord(call, -0x7b28);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L244608;
        }
        r[4].ud[0] = 0x192;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x244608)) // SndSePlay
            return;
    L244608:
        r[2].ud[0] = 0x43ef0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L24464c;
        }
        f[0] = gpWord(call, -0x7b24);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L24464c;
        }
        r[4].ud[0] = 0x192;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x24464c)) // SndSePlay
            return;
    L24464c:
        r[2].ud[0] = 0x1e1;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L244694;
        }
        f[0] = gpWord(call, -0x7b20);
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L244694;
        }
        r[4].ud[0] = 0x193;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x244694)) // SndSePlay
            return;
    L244694:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x296620;
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x128e30, 0x2446bc)) // CFrame::GetRotation
            return;
    L2446bc:
        r[4].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1218a8, 0x2446c8)) // sceVu0UnitMatrix
            return;
    L2446c8:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        f[12] = word(call, call.sp() + 0x84);
        if (call.callGuest(8, 0x121a98, 0x2446dc)) // sceVu0RotMatrixY
            return;
    L2446dc:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4580;
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121588, 0x2446f4)) // sceVu0ApplyMatrix
            return;
    L2446f4:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x24;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x42bd0000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L244758;
            }
            r[2].ud[0] = 0x42be0000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L244758;
            }
            r[2].ud[0] = 0x3e800000;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = r[2].uw[0];
            f[0] = gpWord(call, -0x7bec);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = f[0];
        L244758:
            r[2].ud[0] = 0x24;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[2].uw[0];
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(w.dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x244778)) // CGamePad::On
                return;
        L244778:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x244);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = r[3].uw[0];
            r[3].ud[0] = 0x42be0000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L244824;
            }
            r[3].ud[0] = 0x42bf0000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L244824;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = 0;
                r[3].ud[0] = 0xd;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeSpeed = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lungeDecay = 0;
                goto L244b08;
            }
        L244824:
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L2448a4;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L2448a4;
            }
            r[3].ud[0] = sx(w.dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeSpeed = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).lungeDecay = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboWindow = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).comboQueued = 0;
        }
    L2448a4:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).buttonReleased = r[2].uw[0];
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            r[2].ud[0] = sd(r[3].ud[0]) < 45 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2d;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x3f800000;
                    f[13] = r[2].uw[0];
                    f[14] = 0;
                    r[2].ud[0] = 0x43500000;
                    f[16] = r[2].uw[0];
                    r[2].ud[0] = 0x41700000;
                    f[12] = r[2].uw[0];
                    r[2].ud[0] = 0x42f40000;
                    f[15] = r[2].uw[0];
                    if (call.callGuest(8, 0x1dc1000, 0x244918)) // setUnitAmbientAnime
                        return;
                }
            L244918:
                r[2].ud[0] = 0x2e;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[2].uw[0];
            }
            r[2].ud[0] = 0xd;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[2].uw[0];
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(w.dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x244944)) // CGamePad::On
                return;
        L244944:
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).buttonReleased);
                r[1].ud[0] = sd(r[2].ud[0]) < 45 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackRunning = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).buttonReleased = 0;
                    r[2].ud[0] = 0x3f800000;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackScale = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).gauge;
                    r[2].ud[0] = 0x41700000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).gauge = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).effectStarted = 0;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboWindow = 0;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboQueued = 0;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).sinceAttack = 0;
                    r[2].ud[0] = 0x1ea0000;
                    r[4].ud[0] = 0x1ea1d20;
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x156ef0, 0x2449d4)) // CObject::GetRotation
                        return;
                L2449d4:
                    f[0] = word(call, call.sp() + 0xd4);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackFacing = f[0];
                    r[3].ud[0] = 0x24;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackKind = r[3].uw[0];
                    goto L244a58;
                }
                r[2].ud[0] = 0xe;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackGuard = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackProtect = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).padOn = static_cast<uint16_t>(0);
                r[2].ud[0] = 0x3e7;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackGuard = r[2].uw[0];
                r[2].ud[0] = 0x40000000;
                f[12] = r[2].uw[0];
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x244a44)) // SwordDmgCheck1
                    return;
            L244a44:
                r[4].ud[0] = 0x108;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x244a58)) // SndSePlay
                    return;
            }
        }
    L244a58:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xe;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0xe4);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L244b08;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L244b08;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackGuard = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackProtect = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackGuard = 0;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).padOn = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = sx(w.dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
        }
    L244b08:
        f[20] = word(call, call.sp());
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x244130, 0x244160, 0x2441c4, 0x2441d8, 0x244244, 0x244254, 0x244274, 0x2442b8, 0x2442cc, 0x2442d8,
               0x244310, 0x24436c, 0x244418, 0x24442c, 0x244440, 0x24445c, 0x24446c, 0x24447c, 0x24448c, 0x24449c,
               0x2444bc, 0x244578, 0x2445c0, 0x244608, 0x24464c, 0x244694, 0x2446bc, 0x2446c8, 0x2446dc, 0x2446f4,
               0x244778, 0x244918, 0x244944, 0x2449d4, 0x244a44, 0x244a58);

    // void basic_damage(int, int): a hit's basic damage set.
    DC_ROUTINE(0x241370, "basic_damage__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2413e8: goto L2413e8;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[5].ud[0] = sx(w.dunCollision);
        r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x64) = r[4].uw[0];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
        r[5].ud[0] = sx(w.dunCollision);
        r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x6c) = r[4].uw[0];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
        r[18].ud[0] = sx(w.dunCollision);
        if (call.callGuest(8, 0x1b69f0, 0x2413e8)) // GetWeaponElementAttr
            return;
    L2413e8:
        r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0] + 0x50) = r[2].uw[0];
        r[5].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0] + 0x58) = r[16].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0] + 0x60) = r[17].uw[0];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x241370, 0x2413e8);

    // GetFishFileName(int): a leaf (no calls).
    DC_ROUTINE(0x2412e0, "GetFishFileName__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 18 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L241300;
        }
        r[2] = {};
        goto L241318;
    L241300:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x296570;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
    L241318:
        return;
    }

    // sound_play(float, float, float, int): it calls SndSePlay.
    DC_ROUTINE(0x241320, "sound_play__Ffffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x241358: goto L241358;
        default: break;
        }
        call.open(0x10, saves);
        {
            const bool c = bozo::ps2f::lt(f[14], f[12]);
            call.leaveCondition(c);
            if (c)
                goto L241358;
        }
        {
            const bool c = bozo::ps2f::le(f[14], f[13]);
            call.leaveCondition(c);
            if (!c)
                goto L241358;
        }
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x241358)) // SndSePlay
            return;
    L241358:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x241320, 0x241358);
}
