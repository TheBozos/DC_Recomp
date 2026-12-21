// The fire bar shot (CSHOT_FIREBAR::Step, a weapon's effect in the dungeon): each of its 24 flames moves, shrinks
// by 4 a frame and turns, every 30th frame a hit set where it is (the battle's collision list, with the weapon's
// element), and dies at 32 or less. The 30-frame cycle and its first-call byte left guest RAM for the native world
// (world.h: fireBar...). The other shots (CSHOT::step, CSHOT_EFFECT::Step, CSHOT_MACHINGUN::Step) set their hits in the
// floor's collision data (world.h: dunCollision).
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CSHOT_FIREBAR::Step(): flame i has its position at + 16 i, its velocity at + 0x400 + 16 i, its turn at
    // + 0x800 + 4 i (up by gp - 0x7A3C's 0.06), its size at + 0x900 + 4 i, its hit size at + 0xA00 + 4 i and its
    // state at + 0xC00 + 4 i (0 alive, -1 dead). On the cycle's frame 0 a live flame's hit is set (CCollisionData::
    // Set on dunCollision's list: the position, the hit size, 2, 2, 2, 0, 0, 1.0), the new entry (+ 0x3D80's index,
    // 0xA0 each) given kind 5, 6, the player's (nowWeaponHave) attack (+ 0xEE, a half), the player + 0x1C, and the
    // weapon's element (GetWeaponElementAttr of + 0x16, a byte).
    DC_ROUTINE(0x1aefa0, "Step__13CSHOT_FIREBARFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        // The list's new entry (+ 0x3D80's index, 0xA0 bytes each) of r5's list, into r2.
        const auto entry = [&](int list) {
            r[3].ud[0] = sx(DC_MEMBER(CCollisionData, lastSet, call.ram, r[list].uw[0] + 0x3d80));
            r[2].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 5) + r[list].uw[0]);
        };
        switch (call.from)
        {
        case 0x1af004: goto flame;
        case 0x1af094: goto hit;
        case 0x1af12c: goto element;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.fireBarStarted)));
        if (r[3].ud[0] == 0)
        {
            w.fireBarFrame = 0;
            r[3].ud[0] = 1;
            w.fireBarStarted = 1;
        }
        w.fireBarFrame = w.fireBarFrame + 1;
        r[3].ud[0] = sd(sx(w.fireBarFrame)) < 30 ? 1 : 0;
        if (r[3].ud[0] == 0)
            w.fireBarFrame = 0;
        r[16] = {};
        goto test;
        for (;;)
        {
        flame:
            r[6].ud[0] = sx((r[16].uw[0] << 2) + r[20].uw[0]);
            r[19].ud[0] = sx(r[6].uw[0] + 0xc00);
            r[4].ud[0] = sx(DC_ELEMENT(CSHOT_FIREBAR, state, call.ram, r[6].uw[0] + 0xc00));
            r[3].ud[0] = sx(0xffffffff);
            if (!(r[4].ud[0] == r[3].ud[0] || r[4].ud[0] != 0))
            {
                r[18].ud[0] = sx(r[6].uw[0] + 0x900);
                r[3].ud[0] = 0x40800000;
                f[12] = 0x40800000; // 4
                DC_ELEMENT(CSHOT_FIREBAR, fade, call.ram, r[6].uw[0] + 0x900) = bozo::fsub(call.ctx, DC_ELEMENT(CSHOT_FIREBAR, fade, call.ram, r[6].uw[0] + 0x900), f[12]);
                f[1] = DC_ELEMENT(CSHOT_FIREBAR, turn, call.ram, r[6].uw[0] + 0x800);
                f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7a3c));
                DC_ELEMENT(CSHOT_FIREBAR, turn, call.ram, r[6].uw[0] + 0x800) = f[0];
                r[3].ud[0] = sx(w.fireBarFrame);
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = 0x3f800000;
                    f[13] = 0x3f800000; // 1
                    r[2].ud[0] = sx(r[16].uw[0] << 4);
                    r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(world().dunCollision);
                    r[6].ud[0] = sx(DC_ELEMENT(CSHOT_FIREBAR, hitSize, call.ram, r[6].uw[0] + 0xa00));
                    r[7].ud[0] = 2;
                    r[8] = r[7];
                    r[9] = r[7];
                    r[10] = {};
                    r[11] = {};
                    if (call.callGuest(8, 0x1b57a0, 0x1af094)) // CCollisionData::Set
                        return;
                hit:
                    r[5].ud[0] = sx(world().dunCollision);
                    r[4].ud[0] = 5;
                    entry(5);
                    DC_MEMBER(CCollisionData, entries[0].tagKind, call.ram, r[2].uw[0] + 0x58) = 5;
                    r[4].ud[0] = 6;
                    entry(5);
                    DC_MEMBER(CCollisionData, entries[0].tagId, call.ram, r[2].uw[0] + 0x60) = 6;
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0]))));
                    r[5].ud[0] = sx(world().dunCollision);
                    entry(5);
                    DC_MEMBER(CCollisionData, entries[0].word6C, call.ram, r[2].uw[0] + 0x6c) = r[4].uw[0];
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                    r[5].ud[0] = sx(world().dunCollision);
                    entry(5);
                    DC_MEMBER(CCollisionData, entries[0].word64, call.ram, r[2].uw[0] + 0x64) = r[4].uw[0];
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0]))));
                    r[17].ud[0] = sx(world().dunCollision);
                    if (call.callGuest(8, 0x1b69f0, 0x1af12c)) // GetWeaponElementAttr
                        return;
                element:
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[17].uw[0]));
                    r[3].ud[0] = sx((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[17].uw[0]);
                    DC_MEMBER(CollisionEntry, attribute, call.ram, r[3].uw[0] + 0x50) = r[2].uw[0];
                }
                r[3].ud[0] = sx((r[16].uw[0] << 4) + r[20].uw[0]);
                for (uint32_t i = 0; i < 12; i += 4)
                {
                    f[1] = word(call, r[3].uw[0] + 0x400 + i);
                    f[0] = bozo::fadd(call.ctx, word(call, r[3].uw[0] + i), f[1]);
                    word(call, r[3].uw[0] + i) = f[0];
                }
                f[1] = DC_ELEMENT(CSHOT_FIREBAR, fade, call.ram, r[18].uw[0]);
                r[3].ud[0] = 0x42000000;
                f[0] = 0x42000000; // 32
                call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
                if (bozo::ps2f::le(f[1], f[0]))
                {
                    r[3].ud[0] = sx(0xffffffff);
                    DC_ELEMENT(CSHOT_FIREBAR, state, call.ram, r[19].uw[0]) = 0xffffffff;
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        test:
            r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1af004))
                return;
        }
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1aefa0, 0x1af004, 0x1af094, 0x1af12c);

    // void CSHOT::step(): the shots stepped (12).
    DC_ROUTINE(0x1abd10, "step__5CSHOTFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1abd90: goto L1abd90;
        case 0x1abe0c: goto L1abe0c;
        case 0x1abe58: goto L1abe58;
        case 0x1abd40: goto L1abd40;
        default: break;
        }
        call.open(0x80, saves);
        r[17] = r[4];
        r[18] = {};
        goto L1abee0;
        for (;;)
        {
        L1abd40:
            r[20].ud[0] = sx(r[18].uw[0] << 2);
            r[4].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
            r[16].ud[0] = sx(r[4].uw[0] + 0x3d0);
            r[3].ud[0] = sx(DC_ELEMENT(CShot, active, call.ram, r[4].uw[0] + 0x3d0));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_ELEMENT(CShot, stopped, call.ram, r[4].uw[0] + 0x280));
                if (r[3].ud[0] == 0)
                {
                    r[19].ud[0] = sx(r[18].uw[0] << 4);
                    r[3].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                    r[2].ud[0] = 0x40000000;
                    f[12] = r[2].uw[0];
                    r[21].ud[0] = sx(r[3].uw[0] + 0x40);
                    r[4].ud[0] = sx(call.sp() + 0x70);
                    r[5] = r[21];
                    r[6].ud[0] = sx(r[3].uw[0] + 0x1c0);
                    r[7].ud[0] = 2;
                    if (call.callGuest(8, 0x1ab740, 0x1abd90)) // checkCollision
                        return;
                L1abd90:
                    if (r[2].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(r[19].uw[0] + r[17].uw[0]);
                        DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x40) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x40), DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x1c0));
                        DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x44) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x44), DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x1c4));
                        f[1] = DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x1c8);
                        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x48), f[1]);
                        DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x48) = f[0];
                        goto L1abebc;
                    }
                    f[12] = 0x40400000;
                    f[13] = 0;
                    r[2].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
                    r[4].ud[0] = sx(w.dunCollision);
                    r[5] = r[21];
                    r[6].ud[0] = sx(DC_ELEMENT(CShot, power, call.ram, r[2].uw[0] + 0x2e0));
                    r[7].ud[0] = 1;
                    r[8].ud[0] = 2;
                    r[9] = r[8];
                    r[10] = {};
                    r[11] = {};
                    if (call.callGuest(8, 0x1b57a0, 0x1abe0c)) // CCollisionData::Set
                        return;
                L1abe0c:
                    r[5].ud[0] = sx(w.dunCollision);
                    r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
                    DC_MEMBER(CollisionEntry, tagKind, call.ram, ((((r[3].uw[0] << 2) + r[3].uw[0]) << 5) + r[5].uw[0]) + 0x58) = 1;
                    r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
                    DC_MEMBER(CollisionEntry, tagId, call.ram, ((((r[3].uw[0] << 2) + r[3].uw[0]) << 5) + r[5].uw[0]) + 0x60) = 0;
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
                    r[19].ud[0] = sx(w.dunCollision);
                    if (call.callGuest(8, 0x1b69f0, 0x1abe58)) // GetWeaponElementAttr
                        return;
                L1abe58:
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[19].uw[0]));
                    DC_MEMBER(CollisionEntry, attribute, call.ram, ((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[19].uw[0]) + 0x50) = r[2].uw[0];
                    r[3].ud[0] = sx(world().nowWeaponHave);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[3].uw[0])));
                    r[6].ud[0] = sx(w.dunCollision);
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                    DC_MEMBER(CollisionEntry, word6C, call.ram, ((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[6].uw[0]) + 0x6c) = r[5].uw[0];
                    r[5].ud[0] = sx(world().nowWeaponHave + 0x1c);
                    r[6].ud[0] = sx(w.dunCollision);
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                    r[3].ud[0] = sx((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[6].uw[0]);
                    DC_MEMBER(CollisionEntry, word64, call.ram, r[3].uw[0] + 0x64) = r[5].uw[0];
                    DC_ELEMENT(CShot, active, call.ram, r[16].uw[0]) = 0;
                }
            L1abebc:
                r[4].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
                DC_ELEMENT(CShot, life, call.ram, r[4].uw[0] + 0x2b0) = DC_ELEMENT(CShot, life, call.ram, r[4].uw[0] + 0x2b0) - 0x1;
                r[3].ud[0] = sx(DC_ELEMENT(CShot, life, call.ram, r[4].uw[0] + 0x2b0));
                if (sd(r[3].ud[0]) <= 0)
                {
                    DC_ELEMENT(CShot, active, call.ram, r[16].uw[0]) = 0;
                }
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1abee0:
            r[3].ud[0] = sd(r[18].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1abd40))
                return;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1abd10, 0x1abd90, 0x1abe0c, 0x1abe58, 0x1abd40);

    // void CSHOT_EFFECT::Step(): a shot's effect stepped: its move, its hits set in the floor's collision data
    // (dunCollision).
    DC_ROUTINE(0x1ac180, "Step__12CSHOT_EFFECTFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1ac390: goto L1ac390;
        case 0x1ac3a8: goto L1ac3a8;
        case 0x1ac3f0: goto L1ac3f0;
        case 0x1ac4a8: goto L1ac4a8;
        case 0x1ac61c: goto L1ac61c;
        case 0x1ac658: goto L1ac658;
        case 0x1ac670: goto L1ac670;
        case 0x1ac69c: goto L1ac69c;
        case 0x1ac6c0: goto L1ac6c0;
        case 0x1ac6ec: goto L1ac6ec;
        case 0x1ac78c: goto L1ac78c;
        case 0x1ac82c: goto L1ac82c;
        case 0x1ac8a0: goto L1ac8a0;
        case 0x1ac8c4: goto L1ac8c4;
        case 0x1ac908: goto L1ac908;
        case 0x1ac980: goto L1ac980;
        case 0x1ac9f8: goto L1ac9f8;
        case 0x1aca1c: goto L1aca1c;
        case 0x1aca60: goto L1aca60;
        case 0x1acae8: goto L1acae8;
        case 0x1ac1c0: goto L1ac1c0;
        default: break;
        }
        call.open(0x170, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[16] = {};
        goto L1acaec;
        for (;;)
        {
        L1ac1c0:
            DC_MEMBER(ShotEffectStepFrame, shotOffset, call.ram, call.sp() + 0xe0) = r[16].uw[0] << 1;
            r[4].ud[0] = sx(DC_MEMBER(ShotEffectStepFrame, shotOffset, call.ram, call.sp() + 0xe0) + r[21].uw[0]);
            r[18].ud[0] = sx((r[4].uw[0] + 0x2008) + 0x7ff8);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, partOn, call.ram, r[18].uw[0])));
            if (r[3].ud[0] != 0)
            {
                r[17].ud[0] = sx((r[4].uw[0] + 0x1ff8) + 0x7ff8);
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                r[4].ud[0] = sx(r[7].uw[0] << 1);
                r[3].ud[0] = sx(r[4].uw[0] + DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, r[3].uw[0] + 0x4c)));
                r[3].ud[0] = 0x11b0;
                r[30].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
                r[3].ud[0] = sx(r[30].uw[0] + r[21].uw[0]);
                r[23].ud[0] = sx(r[3].uw[0] + 0x14b0);
                f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, r[3].uw[0] + 0x14b0);
                DC_MEMBER(ShotEffectStepFrame, keyDataAddr, call.ram, call.sp() + 0xf0) = r[3].uw[0] + 0x1504;
                f[0] = word(call, ((r[5].uw[0] << 4) + DC_MEMBER(CCharacter, keyData, call.ram, r[3].uw[0] + 0x1504)) + 0x4);
                f[20] = bozo::ps2f::fromInt(f[0]);
                r[20].ud[0] = sx(r[16].uw[0] << 2);
                r[1].ud[0] = sx((r[20].uw[0] + r[21].uw[0]) + 0x10000u);
                r[4].ud[0] = sx(DC_ELEMENT(CShotEffect, loops, call.ram, r[1].uw[0] - 0x5f50));
                r[6].ud[0] = sx(0xffffffff);
                if (r[4].ud[0] != r[6].ud[0])
                {
                    r[1].ud[0] = sd(r[7].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L1acae8;
                    r[4].ud[0] = 0x3f800000;
                    f[0] = bozo::fsub(call.ctx, f[20], r[4].uw[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1acae8;
                    }
                    {
                        const bool c = bozo::ps2f::le(f[1], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1acae8;
                    }
                    DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[7].uw[0] + 0x1);
                    r[5].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, ((r[4].uw[0] << 1) + r[5].uw[0]) + 0x4c)));
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[3].uw[0] + 0x1e28) = r[4].uw[0];
                    DC_MEMBER(CCharacter, motionFlags, call.ram, r[3].uw[0] + 0x1e24) = 4;
                    r[4].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(CCharacter, motionOverride, call.ram, r[3].uw[0] + 0x1e20) = r[4].uw[0];
                    goto L1acae8;
                }
                if (r[7].ud[0] == 0)
                {
                    r[4].ud[0] = 0x3f800000;
                    f[0] = bozo::fsub(call.ctx, f[20], r[4].uw[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1ac370;
                    }
                    {
                        const bool c = bozo::ps2f::le(f[1], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1ac370;
                    }
                    DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[7].uw[0] + 0x1);
                    r[5].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, ((r[4].uw[0] << 1) + r[5].uw[0]) + 0x4c)));
                    if (r[4].ud[0] == r[6].ud[0])
                    {
                        DC_ELEMENT(CShotEffect, partOn, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
                        goto L1acae8;
                    }
                    f[0] = bozo::ps2f::fromInt(word(call, word(call, DC_MEMBER(ShotEffectStepFrame, keyDataAddr, call.ram, call.sp() + 0xf0)) + (r[4].uw[0] << 4)));
                    DC_MEMBER(CCharacter, motionFrame, call.ram, r[23].uw[0]) = f[0];
                    r[4].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, ((r[2].uw[0] << 1) + r[4].uw[0]) + 0x4c)));
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[3].uw[0] + 0x1e28) = r[2].uw[0];
                    DC_MEMBER(CCharacter, motionFlags, call.ram, r[3].uw[0] + 0x1e24) = 4;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(CCharacter, motionOverride, call.ram, r[3].uw[0] + 0x1e20) = r[2].uw[0];
                }
            L1ac370:
                r[2].ud[0] = sx(r[21].uw[0] + r[30].uw[0]);
                r[19].ud[0] = sx(r[2].uw[0] + 0x11c0);
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[2].uw[0] + 0x1260) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1ac390))
                    return;
            L1ac390:
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x110);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[19].uw[0] + 0xa0) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1ac3a8))
                    return;
            L1ac3a8:
                DC_MEMBER(ShotEffectStepFrame, hit, call.ram, call.sp() + 0xbc) = 0;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                r[1].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[7].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[21].uw[0] + (r[16].uw[0] << 4));
                    r[2].ud[0] = sx((r[4].uw[0] << 2) + r[7].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x110);
                    r[5].ud[0] = sx(call.sp() + 0x120);
                    r[6].ud[0] = sx((r[3].uw[0] + 0x1f48) + 0x7ff8);
                    r[7].ud[0] = sx(DC_FIELD(BtShotEffect, targetMask, call.ram, r[7].uw[0]));
                    f[12] = DC_ELEMENT(BtShotEffect, radii, call.ram, r[2].uw[0] + 0x28);
                    if (call.callGuest(8, 0x1ab740, 0x1ac3f0)) // checkCollision
                        return;
                L1ac3f0:
                    DC_MEMBER(ShotEffectStepFrame, hit, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                }
                r[5].ud[0] = sx(((r[20].uw[0] + r[21].uw[0]) + 0x20f8) + 0x7ff8);
                r[3].ud[0] = sx(DC_ELEMENT(CShotEffect, lifeTimes, call.ram, r[5].uw[0]));
                if (sd(r[3].ud[0]) > 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    DC_ELEMENT(CShotEffect, lifeTimes, call.ram, r[5].uw[0]) = r[3].uw[0];
                }
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                r[4].ud[0] = sx((r[4].uw[0] << 2) + r[3].uw[0]);
                f[12] = DC_ELEMENT(BtShotEffect, radii, call.ram, r[4].uw[0] + 0x28);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[12], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1ac718;
                }
                r[4].ud[0] = sx(DC_ELEMENT(CShotEffect, lifeTimes, call.ram, r[5].uw[0]));
                if (r[4].ud[0] != 0)
                {
                    DC_MEMBER(ShotEffectStepFrame, hitFlagAddr, call.ram, call.sp() + 0x100) = ((r[16].uw[0] + r[21].uw[0]) + 0x2148) + 0x7ff8;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, DC_MEMBER(ShotEffectStepFrame, hitFlagAddr, call.ram, call.sp() + 0x100))));
                    if (sd(r[4].ud[0]) > 0)
                        goto L1ac70c;
                    r[2].ud[0] = 0x3f800000;
                    f[13] = r[2].uw[0];
                    r[4].ud[0] = sx(w.dunCollision);
                    r[5].ud[0] = sx(call.sp() + 0x110);
                    r[1].ud[0] = sx((r[20].uw[0] + r[21].uw[0]) + 0x10000u);
                    r[6].ud[0] = sx(DC_ELEMENT(CShotEffect, damages, call.ram, r[1].uw[0] - 0x5ff0));
                    r[7].ud[0] = 2;
                    r[8].ud[0] = sx(DC_FIELD(BtShotEffect, targetMask, call.ram, r[3].uw[0]));
                    r[9].ud[0] = sx(DC_FIELD(BtShotEffect, hitKind, call.ram, r[3].uw[0]));
                    r[10].ud[0] = sx(DC_FIELD(BtShotEffect, attribute, call.ram, r[3].uw[0]));
                    r[11] = {};
                    if (call.callGuest(8, 0x1b57a0, 0x1ac4a8)) // CCollisionData::Set
                        return;
                L1ac4a8:
                    r[22] = r[2];
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[22].ud[0] != r[3].ud[0])
                    {
                        r[4].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                        r[5].ud[0] = sx(DC_ELEMENT(CShotEffect, setArg2, call.ram, r[1].uw[0] - 0x5f90));
                        r[3].ud[0] = sx(DC_MEMBER(ShotEffectStepFrame, shotOffset, call.ram, call.sp() + 0xe0) + r[21].uw[0]);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                        r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, userIds, call.ram, r[1].uw[0] - 0x5fb0)));
                        r[6].ud[0] = sx(w.dunCollision);
                        r[8].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                        DC_MEMBER(CollisionEntry, tagKind, call.ram, ((((r[8].uw[0] << 2) + r[8].uw[0]) << 5) + r[6].uw[0]) + 0x58) = r[9].uw[0];
                        r[8].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                        DC_MEMBER(CollisionEntry, tagId, call.ram, ((((r[8].uw[0] << 2) + r[8].uw[0]) << 5) + r[6].uw[0]) + 0x60) = r[5].uw[0];
                        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                        r[8].ud[0] = sx(w.dunCollision);
                        r[6].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[8].uw[0]));
                        DC_MEMBER(CollisionEntry, word6C, call.ram, ((((r[6].uw[0] << 2) + r[6].uw[0]) << 5) + r[8].uw[0]) + 0x6c) = DC_ELEMENT(CShotEffect, wepStatus, call.ram, r[1].uw[0] - 0x5fd0);
                        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                        r[8].ud[0] = sx(w.dunCollision);
                        r[6].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[8].uw[0]));
                        DC_MEMBER(CollisionEntry, word64, call.ram, ((((r[6].uw[0] << 2) + r[6].uw[0]) << 5) + r[8].uw[0]) + 0x64) = DC_ELEMENT(CShotEffect, vsMonsters, call.ram, r[1].uw[0] - 0x5f70);
                        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, userIds2, call.ram, r[1].uw[0] - 0x5fa0)));
                        r[7].ud[0] = sx(w.dunCollision);
                        r[5].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[7].uw[0]));
                        DC_MEMBER(CollisionEntry, ownerUnit, call.ram, ((((r[5].uw[0] << 2) + r[5].uw[0]) << 5) + r[7].uw[0]) + 0x5c) = r[6].uw[0];
                        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                        r[5].ud[0] = sx(DC_ELEMENT(CShotEffect, enemyAttrs, call.ram, r[1].uw[0] - 0x5ef0));
                        r[6].ud[0] = sx(w.dunCollision);
                        r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                        DC_MEMBER(CollisionEntry, word68, call.ram, ((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[6].uw[0]) + 0x68) = r[5].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(BtShotEffect, hitKind, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0])));
                        r[3].ud[0] = 3;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[5].ud[0] = sx((r[16].uw[0] << 4) + r[21].uw[0]);
                            r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                            DC_MEMBER(FVector, w, call.ram, r[1].uw[0] - 0x60b4) = 0x3f800000;
                            r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                            r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
                            f[1] = DC_ELEMENT(BtShotEffect, speeds, call.ram, r[2].uw[0] + 0x18);
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1ac6a4;
                            }
                            r[4].ud[0] = sx(call.sp() + 0x130);
                            r[2].ud[0] = 0x1ea0000;
                            r[5].ud[0] = 0x1ea1d30;
                            if (call.callGuest(8, 0x121830, 0x1ac61c)) // sceVu0CopyVector
                                return;
                        L1ac61c:
                            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140) = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x130), DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120));
                            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144) = 0;
                            f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x138);
                            f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128));
                            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148) = f[0];
                            r[2].ud[0] = 0x3f800000;
                            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x14c) = r[2].uw[0];
                            r[4].ud[0] = sx(call.sp() + 0x140);
                            r[5] = r[4];
                            if (call.callGuest(8, 0x121648, 0x1ac658)) // sceVu0Normalize
                                return;
                        L1ac658:
                            r[2].ud[0] = sx(w.dunCollision);
                            DC_MEMBER(ShotEffectStepFrame, collisionA, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                            r[4].ud[0] = sx(call.sp() + 0x150);
                            r[5].ud[0] = sx(call.sp() + 0x140);
                            if (call.callGuest(8, 0x121648, 0x1ac670)) // sceVu0Normalize
                                return;
                        L1ac670:
                            r[3].ud[0] = sx(DC_MEMBER(ShotEffectStepFrame, collisionA, call.ram, call.sp() + 0xc0) + (((r[22].uw[0] << 2) + r[22].uw[0]) << 5));
                            r[2].ud[0] = 0x3f800000;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = sx(r[3].uw[0] + 0x20);
                            r[5].ud[0] = sx(call.sp() + 0x150);
                            if (call.callGuest(8, 0x122118, 0x1ac69c)) // sceVu0ScaleVectorXYZ
                                return;
                        L1ac69c:
                            goto L1ac6ec;
                        L1ac6a4:
                            r[2].ud[0] = sx(w.dunCollision);
                            DC_MEMBER(ShotEffectStepFrame, collisionB, call.ram, call.sp() + 0xd0) = r[2].uw[0];
                            r[4].ud[0] = sx(call.sp() + 0x160);
                            r[5].ud[0] = sx((r[5].uw[0] + 0x1f48) + 0x7ff8);
                            if (call.callGuest(8, 0x121648, 0x1ac6c0)) // sceVu0Normalize
                                return;
                        L1ac6c0:
                            r[3].ud[0] = sx(DC_MEMBER(ShotEffectStepFrame, collisionB, call.ram, call.sp() + 0xd0) + (((r[22].uw[0] << 2) + r[22].uw[0]) << 5));
                            r[2].ud[0] = 0x3f800000;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = sx(r[3].uw[0] + 0x20);
                            r[5].ud[0] = sx(call.sp() + 0x160);
                            if (call.callGuest(8, 0x122118, 0x1ac6ec)) // sceVu0ScaleVectorXYZ
                                return;
                        }
                    L1ac6ec:
                        r[1].ud[0] = sx((r[16].uw[0] + r[21].uw[0]) + 0x10000u);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CShotEffect, waits, call.ram, r[1].uw[0] - 0x5ec8)));
                        r[3].ud[0] = sx(DC_MEMBER(ShotEffectStepFrame, hitFlagAddr, call.ram, call.sp() + 0x100));
                        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                        goto L1ac718;
                    L1ac70c:
                        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                        r[3].ud[0] = sx(DC_MEMBER(ShotEffectStepFrame, hitFlagAddr, call.ram, call.sp() + 0x100));
                        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                    }
                }
            L1ac718:
                r[3].ud[0] = sx(DC_MEMBER(ShotEffectStepFrame, hit, call.ram, call.sp() + 0xbc));
                if (r[3].ud[0] != 0)
                    goto L1ac910;
                r[22].ud[0] = sx(r[16].uw[0] << 4);
                r[2].ud[0] = sx(r[22].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120), DC_MEMBER(FVector, x, call.ram, r[1].uw[0] - 0x60c0));
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124), DC_MEMBER(FVector, y, call.ram, r[1].uw[0] - 0x60bc));
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                f[1] = DC_MEMBER(FVector, z, call.ram, r[1].uw[0] - 0x60b8);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128), f[1]);
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128) = f[0];
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x1ac78c))
                    return;
            L1ac78c:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(((r[20].uw[0] + r[21].uw[0]) + 0x1fd8) + 0x7ff8);
                    r[3].ud[0] = sx(DC_ELEMENT(CShotEffect, recWord38, call.ram, r[4].uw[0]));
                    r[6].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] != r[6].ud[0])
                    {
                        DC_ELEMENT(CShotEffect, recWord38, call.ram, r[4].uw[0]) = r[3].uw[0] - 0x1;
                        r[3].ud[0] = sx(DC_ELEMENT(CShotEffect, recWord38, call.ram, r[4].uw[0]));
                        if (r[3].ud[0] == r[6].ud[0])
                        {
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                            DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + 0x2);
                            r[5].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, ((r[4].uw[0] << 1) + r[5].uw[0]) + 0x4c)));
                            if (r[3].ud[0] == r[6].ud[0])
                            {
                                DC_ELEMENT(CShotEffect, partOn, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
                                r[7].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, endAction, call.ram, r[7].uw[0])));
                                r[3].ud[0] = 0x64;
                                if (r[4].ud[0] != r[3].ud[0])
                                {
                                    goto L1acae8;
                                }
                                r[4].ud[0] = sx(call.sp() + 0x110);
                                r[5].ud[0] = sx(DC_FIELD(BtShotEffect, targetMask, call.ram, r[7].uw[0]));
                                r[6].ud[0] = sx(DC_FIELD(BtShotEffect, bombDamage, call.ram, r[7].uw[0]));
                                f[12] = DC_FIELD(BtShotEffect, bombScale, call.ram, r[7].uw[0]);
                                if (call.callGuest(8, 0x1d5940, 0x1ac82c)) // SetBombEffect
                                    return;
                            L1ac82c:
                                goto L1acae8;
                            }
                            if (r[4].ud[0] != r[6].ud[0])
                            {
                                f[0] = bozo::ps2f::fromInt(word(call, word(call, DC_MEMBER(ShotEffectStepFrame, keyDataAddr, call.ram, call.sp() + 0xf0)) + (r[3].uw[0] << 4)));
                                DC_MEMBER(CCharacter, motionFrame, call.ram, r[23].uw[0]) = f[0];
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                r[2].ud[0] = sx((r[2].uw[0] << 1) + DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, r[2].uw[0] + 0x4c)));
                                r[3].ud[0] = sx(r[30].uw[0] + r[21].uw[0]);
                                DC_MEMBER(CCharacter, motionNo, call.ram, r[3].uw[0] + 0x1e28) = r[2].uw[0];
                                DC_MEMBER(CCharacter, motionFlags, call.ram, r[3].uw[0] + 0x1e24) = 6;
                                r[2].ud[0] = 0xffffffffbf800000ull;
                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[3].uw[0] + 0x1e20) = r[2].uw[0];
                                r[2].ud[0] = sx(r[21].uw[0] + r[22].uw[0]);
                                r[19].ud[0] = sx((r[2].uw[0] + 0x1f48) + 0x7ff8);
                                r[4] = r[19];
                                r[5] = r[19];
                                if (call.callGuest(8, 0x121648, 0x1ac8a0)) // sceVu0Normalize
                                    return;
                            L1ac8a0:
                                r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
                                r[4] = r[19];
                                r[5] = r[19];
                                f[12] = DC_ELEMENT(BtShotEffect, speeds, call.ram, r[2].uw[0] + 0x18);
                                if (call.callGuest(8, 0x122118, 0x1ac8c4)) // sceVu0ScaleVectorXYZ
                                    return;
                            L1ac8c4:
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                r[3].ud[0] = sx((r[3].uw[0] << 2) + DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                r[4].ud[0] = sx(DC_ELEMENT(BtShotEffect, sounds, call.ram, r[3].uw[0] + 0x60));
                                r[5].ud[0] = sx(0xffffffff);
                                if (r[4].ud[0] != r[5].ud[0])
                                {
                                    r[1].ud[0] = sx((r[16].uw[0] + r[21].uw[0]) + 0x10000u);
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CShotEffect, noSound, call.ram, r[1].uw[0] - 0x5ed0)));
                                    if (r[3].ud[0] == 0)
                                    {
                                        r[6] = {};
                                        if (call.callGuest(8, 0x15a6b0, 0x1ac908)) // SndSePlay
                                            return;
                                    L1ac908:
                                        goto L1aca60;
                                    L1ac910:
                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                        r[3].ud[0] = 1;
                                        if (r[4].ud[0] == r[3].ud[0])
                                        {
                                            DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[4].uw[0] + 0x1);
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                            r[3].ud[0] = sx((r[3].uw[0] << 1) + DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, r[3].uw[0] + 0x4c)));
                                            r[3].ud[0] = sx(0xffffffff);
                                            if (r[4].ud[0] == r[3].ud[0])
                                            {
                                                DC_ELEMENT(CShotEffect, partOn, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
                                                r[7].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, endAction, call.ram, r[7].uw[0])));
                                                r[3].ud[0] = 0x64;
                                                if (r[4].ud[0] != r[3].ud[0])
                                                {
                                                    goto L1acae8;
                                                }
                                                r[4].ud[0] = sx(call.sp() + 0x110);
                                                r[5].ud[0] = sx(DC_FIELD(BtShotEffect, targetMask, call.ram, r[7].uw[0]));
                                                r[6].ud[0] = sx(DC_FIELD(BtShotEffect, bombDamage, call.ram, r[7].uw[0]));
                                                f[12] = DC_FIELD(BtShotEffect, bombScale, call.ram, r[7].uw[0]);
                                                if (call.callGuest(8, 0x1d5940, 0x1ac980)) // SetBombEffect
                                                    return;
                                            L1ac980:
                                                goto L1acae8;
                                            }
                                            if (r[4].ud[0] != r[3].ud[0])
                                            {
                                                f[0] = word(call, word(call, DC_MEMBER(ShotEffectStepFrame, keyDataAddr, call.ram, call.sp() + 0xf0)) + (r[4].uw[0] << 4));
                                                f[0] = bozo::ps2f::fromInt(f[0]);
                                                DC_MEMBER(CCharacter, motionFrame, call.ram, r[23].uw[0]) = f[0];
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                                r[2].ud[0] = sx((r[2].uw[0] << 1) + DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, r[2].uw[0] + 0x4c)));
                                                r[3].ud[0] = sx(r[30].uw[0] + r[21].uw[0]);
                                                DC_MEMBER(CCharacter, motionNo, call.ram, r[3].uw[0] + 0x1e28) = r[2].uw[0];
                                                DC_MEMBER(CCharacter, motionFlags, call.ram, r[3].uw[0] + 0x1e24) = 6;
                                                r[2].ud[0] = 0xffffffffbf800000ull;
                                                DC_MEMBER(CCharacter, motionOverride, call.ram, r[3].uw[0] + 0x1e20) = r[2].uw[0];
                                                r[2].ud[0] = sx(r[21].uw[0] + (r[16].uw[0] << 4));
                                                r[19].ud[0] = sx((r[2].uw[0] + 0x1f48) + 0x7ff8);
                                                r[4] = r[19];
                                                r[5] = r[19];
                                                if (call.callGuest(8, 0x121648, 0x1ac9f8)) // sceVu0Normalize
                                                    return;
                                            L1ac9f8:
                                                r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                                r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
                                                r[4] = r[19];
                                                r[5] = r[19];
                                                f[12] = DC_ELEMENT(BtShotEffect, speeds, call.ram, r[2].uw[0] + 0x18);
                                                if (call.callGuest(8, 0x122118, 0x1aca1c)) // sceVu0ScaleVectorXYZ
                                                    return;
                                            L1aca1c:
                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                                                r[3].ud[0] = sx((r[3].uw[0] << 2) + DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                                                r[4].ud[0] = sx(DC_ELEMENT(BtShotEffect, sounds, call.ram, r[3].uw[0] + 0x60));
                                                r[5].ud[0] = sx(0xffffffff);
                                                if (r[4].ud[0] != r[5].ud[0])
                                                {
                                                    r[1].ud[0] = sx((r[16].uw[0] + r[21].uw[0]) + 0x10000u);
                                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CShotEffect, noSound, call.ram, r[1].uw[0] - 0x5ed0)));
                                                    if (r[3].ud[0] == 0)
                                                    {
                                                        r[6] = {};
                                                        if (call.callGuest(8, 0x15a6b0, 0x1aca60)) // SndSePlay
                                                            return;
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
            L1aca60:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                        goto L1acae8;
                }
                f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, r[23].uw[0]);
                r[3].ud[0] = 0x3f800000;
                f[0] = bozo::fsub(call.ctx, f[20], r[3].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1acae8;
                }
                {
                    const bool c = bozo::ps2f::lt(f[1], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1acae8;
                }
                DC_ELEMENT(CShotEffect, partOn, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
                r[7].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, endAction, call.ram, r[7].uw[0])));
                r[3].ud[0] = 0x64;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    goto L1acae8;
                }
                r[4].ud[0] = sx(call.sp() + 0x110);
                r[5].ud[0] = sx(DC_FIELD(BtShotEffect, targetMask, call.ram, r[7].uw[0]));
                r[6].ud[0] = sx(DC_FIELD(BtShotEffect, bombDamage, call.ram, r[7].uw[0]));
                f[12] = DC_FIELD(BtShotEffect, bombScale, call.ram, r[7].uw[0]);
                if (call.callGuest(8, 0x1d5940, 0x1acae8)) // SetBombEffect
                    return;
            }
        L1acae8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1acaec:
            r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ac1c0))
                return;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x170, saves);
    }
    DC_RESUMES(0x1ac180, 0x1ac390, 0x1ac3a8, 0x1ac3f0, 0x1ac4a8, 0x1ac61c, 0x1ac658, 0x1ac670, 0x1ac69c, 0x1ac6c0,
               0x1ac6ec, 0x1ac78c, 0x1ac82c, 0x1ac8a0, 0x1ac8c4, 0x1ac908, 0x1ac980, 0x1ac9f8, 0x1aca1c, 0x1aca60,
               0x1acae8, 0x1ac1c0);

    // void CSHOT_MACHINGUN::Step(): the machine gun's shots stepped.
    DC_ROUTINE(0x1ae750, "Step__15CSHOT_MACHINGUNFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ae7ec: goto L1ae7ec;
        case 0x1ae810: goto L1ae810;
        case 0x1ae85c: goto L1ae85c;
        case 0x1ae870: goto L1ae870;
        case 0x1ae784: goto L1ae784;
        default: break;
        }
        call.open(0x80, saves);
        r[17] = r[4];
        r[18] = {};
        goto L1ae948;
        for (;;)
        {
        L1ae784:
            r[22].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
            r[20].ud[0] = sx(r[3].uw[0] + 0x280);
            r[3].ud[0] = sx(DC_ELEMENT(CShotMachinegun, age, call.ram, r[3].uw[0] + 0x280));
            if (sd(r[3].ud[0]) > 0)
            {
                DC_ELEMENT(CShotMachinegun, age, call.ram, r[20].uw[0]) = DC_ELEMENT(CShotMachinegun, age, call.ram, r[20].uw[0]) + 0x1;
                r[3].ud[0] = sd(sx(DC_ELEMENT(CShotMachinegun, age, call.ram, r[20].uw[0]))) < 240 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    DC_ELEMENT(CShotMachinegun, age, call.ram, r[20].uw[0]) = 0;
                    goto L1ae944;
                }
                r[16].ud[0] = sx(r[18].uw[0] << 4);
                r[21].ud[0] = sx(r[17].uw[0] + r[16].uw[0]);
                r[2].ud[0] = 0x40000000;
                f[12] = r[2].uw[0];
                r[4] = r[21];
                r[5] = r[21];
                r[6].ud[0] = sx(r[21].uw[0] + 0x100);
                r[7].ud[0] = 2;
                if (call.callGuest(8, 0x1ab740, 0x1ae7ec)) // checkCollision
                    return;
            L1ae7ec:
                r[19] = r[2];
                r[3].ud[0] = 1;
                if (r[19].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 0x1f00000;
                    r[4].ud[0] = 0x1efc000;
                    r[5] = r[21];
                    if (call.callGuest(8, 0x1ae980, 0x1ae810)) // CHIT_MACHINGUN_E::Set
                        return;
                L1ae810:
                    DC_ELEMENT(CShotMachinegun, age, call.ram, r[20].uw[0]) = 0;
                }
                r[3].ud[0] = 3;
                if (r[19].ud[0] == r[3].ud[0])
                {
                    f[12] = 0x40800000;
                    r[3].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
                    r[2].ud[0] = 0x3f800000;
                    f[13] = r[2].uw[0];
                    r[4].ud[0] = sx(w.dunCollision);
                    r[5] = r[21];
                    r[6].ud[0] = sx(DC_ELEMENT(CShotMachinegun, power, call.ram, r[3].uw[0] + 0x200));
                    r[7].ud[0] = 2;
                    r[8] = r[7];
                    r[9] = r[7];
                    r[10] = {};
                    r[11] = {};
                    if (call.callGuest(8, 0x1b57a0, 0x1ae85c)) // CCollisionData::Set
                        return;
                L1ae85c:
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
                    r[19].ud[0] = sx(w.dunCollision);
                    if (call.callGuest(8, 0x1b69f0, 0x1ae870)) // GetWeaponElementAttr
                        return;
                L1ae870:
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[19].uw[0]));
                    DC_MEMBER(CollisionEntry, attribute, call.ram, ((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[19].uw[0]) + 0x50) = r[2].uw[0];
                    r[6].ud[0] = sx(w.dunCollision);
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                    DC_MEMBER(CollisionEntry, word64, call.ram, ((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[6].uw[0]) + 0x64) = world().nowWeaponHave + 0x1c;
                    r[3].ud[0] = sx(world().nowWeaponHave);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[3].uw[0])));
                    r[6].ud[0] = sx(w.dunCollision);
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                    DC_MEMBER(CollisionEntry, word6C, call.ram, ((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[6].uw[0]) + 0x6c) = r[5].uw[0];
                    r[6].ud[0] = sx(w.dunCollision);
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                    DC_MEMBER(CollisionEntry, tagKind, call.ram, ((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[6].uw[0]) + 0x58) = 5;
                    r[5].ud[0] = 6;
                    r[4].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[6].uw[0]));
                    r[3].ud[0] = sx((((r[4].uw[0] << 2) + r[4].uw[0]) << 5) + r[6].uw[0]);
                    DC_MEMBER(CollisionEntry, tagId, call.ram, r[3].uw[0] + 0x60) = r[5].uw[0];
                    DC_ELEMENT(CShotMachinegun, age, call.ram, r[20].uw[0]) = 0;
                }
                r[3].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
                DC_MEMBER(FVector, x, call.ram, r[21].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, r[21].uw[0]), DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x100));
                DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x4) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x4), DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x104));
                f[1] = DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x108);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x8), f[1]);
                DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x8) = f[0];
            }
        L1ae944:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1ae948:
            r[3].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ae784))
                return;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1ae750, 0x1ae7ec, 0x1ae810, 0x1ae85c, 0x1ae870, 0x1ae784);

    // int checkCollision(float *, float *, float *, int, float): a shot's path checked against the floor's collision.
    DC_ROUTINE(0x1ab740, "checkCollision__FPfPfPfif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1ab79c: goto L1ab79c;
        case 0x1ab7c4: goto L1ab7c4;
        case 0x1ab7e8: goto L1ab7e8;
        case 0x1ab838: goto L1ab838;
        case 0x1ab884: goto L1ab884;
        case 0x1ab8b4: goto L1ab8b4;
        case 0x1ab9a0: goto L1ab9a0;
        case 0x1ab9e8: goto L1ab9e8;
        case 0x1ab948: goto L1ab948;
        case 0x1ab8d8: goto L1ab8d8;
        case 0x1aba38: goto L1aba38;
        case 0x1abab8: goto L1abab8;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        f[20] = f[12];
        r[2].ud[0] = sx(world().workBuffer);
        DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(world().workBuffer);
        r[5].ud[0] = 0x500;
        if (call.callGuest(8, 0x1278a0, 0x1ab79c)) // CDataAlloc2_1_::Alloc
            return;
    L1ab79c:
        r[16] = r[2];
        f[12] = 0x41a00000;
        r[2].ud[0] = 0x3fc00000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(world().nowDngMap);
        r[5] = r[16];
        r[6] = r[20];
        if (call.callGuest(8, 0x1c0fc0, 0x1ab7c4)) // setCollisionData
            return;
    L1ab7c4:
        r[17] = r[2];
        r[2].ud[0] = sd(r[17].ud[0]) < 256 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29b4c0;
            r[5] = r[17];
            if (call.callGuest(8, 0x104698, 0x1ab7e8)) // printf
                return;
        }
    L1ab7e8:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xc0) = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[20].uw[0]), word(call, r[19].uw[0]));
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xc4) = bozo::fadd(call.ctx, DC_FIELD(FVector, y, call.ram, r[20].uw[0]), word(call, r[19].uw[0] + 0x4));
        f[1] = DC_FIELD(FVector, z, call.ram, r[20].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], word(call, r[19].uw[0] + 0x8));
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xc8) = f[0];
        r[2].ud[0] = 2;
        if (r[18].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1ab838)) // sceVu0CopyVector
                return;
        L1ab838:
            r[5].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x26afe0;
            r[4].ud[0] = sx(call.sp() + 0xe0);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = charaHitHeights(call.ram).heights45;
            sq(call.ram, r[4].uw[0], &r[3]);
            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
            r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
            f[1] = word(call, r[2].uw[0] + 0xe0);
            f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4), f[1]);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = f[0];
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x123590, 0x1ab884)) // DistVector
                return;
        L1ab884:
            r[2].ud[0] = 0x40c00000;
            f[1] = bozo::fadd(call.ctx, r[2].uw[0], f[20]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ab8c0;
            }
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x121830, 0x1ab8b4)) // sceVu0CopyVector
                return;
        L1ab8b4:
            r[2].ud[0] = 2;
        }
        else
        {
        L1ab8c0:
            r[2].ud[0] = 1;
            if (r[18].ud[0] != r[2].ud[0])
            {
                r[18] = {};
                goto L1aba08;
                for (;;)
                {
                L1ab8d8:
                    r[3].ud[0] = sx((r[18].uw[0] << 2) + r[18].uw[0]);
                    r[4].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + world().nowMonstorUnit);
                    r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                    r[3].ud[0] = sx(DC_MEMBER(MonsterSlot, state, call.ram, r[1].uw[0] - 0x1c30));
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (sd(r[18].ud[0]) >= 0)
                        {
                            r[1].ud[0] = sd(r[18].ud[0]) < 17 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[1].ud[0] = sx(r[4].uw[0] + 0x20000u);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MonsterSlot, mimicState, call.ram, r[1].uw[0] - 0x1b5c)));
                                DC_MEMBER(ShotCheckCollisionFrame, mimicState, call.ram, call.sp() + 0xb0) = r[2].uw[0];
                            }
                        }
                        r[2].ud[0] = sx(DC_MEMBER(ShotCheckCollisionFrame, mimicState, call.ram, call.sp() + 0xb0));
                        if (r[2].ud[0] != 0)
                        {
                            r[19] = {};
                            goto L1ab9f8;
                            for (;;)
                            {
                            L1ab948:
                                r[4].ud[0] = sx(world().nowMonstorUnit);
                                r[3].ud[0] = sx((r[18].uw[0] << 3) + r[18].uw[0]);
                                r[30].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 3)) << 4);
                                r[3].ud[0] = sx(r[30].uw[0] + r[4].uw[0]);
                                r[23].ud[0] = sx(r[19].uw[0] << 2);
                                r[1].ud[0] = sx((r[23].uw[0] + r[3].uw[0]) + 0x50000u);
                                r[2].ud[0] = sx(DC_ELEMENT(MonsterUnitWork, used, call.ram, r[1].uw[0] + 0x5450));
                                if (r[2].ud[0] != 0)
                                {
                                    r[22].ud[0] = sx(r[19].uw[0] << 4);
                                    r[2].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
                                    r[1].ud[0] = 0x50000;
                                    r[1].ud[0] = r[1].ud[0] | 0x5250;
                                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    r[5] = r[20];
                                    if (call.callGuest(8, 0x123590, 0x1ab9a0)) // DistVector
                                        return;
                                L1ab9a0:
                                    r[3].ud[0] = sx(r[30].uw[0] + world().nowMonstorUnit);
                                    r[2].ud[0] = sx(r[23].uw[0] + r[3].uw[0]);
                                    r[1].ud[0] = sx(r[2].uw[0] + 0x50000u);
                                    f[1] = bozo::fadd(call.ctx, f[20], DC_ELEMENT(MonsterUnitWork, radius, call.ram, r[1].uw[0] + 0x5390));
                                    {
                                        const bool c = bozo::ps2f::le(f[0], f[1]);
                                        call.leaveCondition(c);
                                        if (!c)
                                            goto L1ab9f4;
                                    }
                                    r[2].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
                                    r[4] = r[21];
                                    r[1].ud[0] = 0x50000;
                                    r[1].ud[0] = r[1].ud[0] | 0x5250;
                                    r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    if (call.callGuest(8, 0x121830, 0x1ab9e8)) // sceVu0CopyVector
                                        return;
                                L1ab9e8:
                                    r[2].ud[0] = 3;
                                    goto L1ababc;
                                }
                            L1ab9f4:
                                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                            L1ab9f8:
                                r[2].ud[0] = sd(r[19].ud[0]) < 16 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1ab948))
                                    return;
                            }
                        }
                    }
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L1aba08:
                    r[2].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1ab8d8))
                        return;
                }
            }
            r[4] = r[16];
            r[5] = r[17];
            r[6] = r[20];
            r[7].ud[0] = sx(call.sp() + 0xc0);
            r[8] = r[21];
            r[9].ud[0] = 1;
            r[10].ud[0] = 4;
            if (call.callGuest(8, 0x149d50, 0x1aba38)) // CheckHit
                return;
        L1aba38:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[16].uw[0] + ((r[3].uw[0] + r[2].uw[0]) << 4));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(CollisionPoly, attr40, call.ram, r[2].uw[0]))));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < 13 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4].ud[0] = sx((r[2].uw[0] << 2) + world().nowDranMapField);
                        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                        r[3].ud[0] = sx(DC_ELEMENT(DranMapField, pieceStates, call.ram, r[1].uw[0] - 0x2b94));
                        r[2].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                            DC_ELEMENT(DranMapField, pieceStates, call.ram, r[1].uw[0] - 0x2b94) = r[2].uw[0];
                        }
                    }
                }
                r[2].ud[0] = 1;
                goto L1ababc;
            }
            r[4] = r[21];
            r[5] = r[20];
            if (call.callGuest(8, 0x121830, 0x1abab8)) // sceVu0CopyVector
                return;
        L1abab8:
            r[2] = {};
        }
    L1ababc:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1ab740, 0x1ab79c, 0x1ab7c4, 0x1ab7e8, 0x1ab838, 0x1ab884, 0x1ab8b4, 0x1ab9a0, 0x1ab9e8, 0x1ab948,
               0x1ab8d8, 0x1aba38, 0x1abab8);

    // void CSHOT::draw(): a shot drawn (the equipped weapon's).
    DC_ROUTINE(0x1abc40, "draw__5CSHOTFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1abce4: goto L1abce4;
        case 0x1abc60: goto L1abc60;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1abce8;
        for (;;)
        {
        L1abc60:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(DC_ELEMENT(CShot, active, call.ram, (r[4].uw[0] + r[17].uw[0]) + 0x3d0));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, w.nowWeaponHave)));
                r[3].ud[0] = sx((r[2].uw[0] - 0x12b) - 0x1);
                if (sd(r[3].ud[0]) <= 0)
                {
                    r[3] = {};
                }
                r[2].ud[0] = r[3].ud[0] & 0x3;
                if (sd(r[3].ud[0]) < 0)
                {
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                    }
                }
                r[6].ud[0] = sx(r[2].uw[0] << 5);
                r[7].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2) << 5);
                r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
                r[4].ud[0] = sx((r[17].uw[0] + (r[16].uw[0] << 4)) + 0x40);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b4c8;
                f[12] = DC_ELEMENT(CShot, scale, call.ram, r[3].uw[0] + 0x310);
                r[8].ud[0] = 0x20;
                r[9] = r[8];
                r[10].ud[0] = 0x80;
                if (call.callGuest(8, 0x1abb00, 0x1abce4)) // set3DCellModel
                    return;
            }
        L1abce4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1abce8:
            r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1abc60))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1abc40, 0x1abce4, 0x1abc60);

    // set3DCellModel(float *, char *, float, int, int, int, int, unsigned char): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_ROUTINE(0x1abb00, "set3DCellModel__FPfPcfiiiiUc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1abb58: goto L1abb58;
        case 0x1abb90: goto L1abb90;
        case 0x1abc04: goto L1abc04;
        default: break;
        }
        call.open(0xe0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        f[20] = f[12];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1abb58)) // CTextureManager::GetTexture
            return;
    L1abb58:
        r[22] = r[2];
        word(call, r[21].uw[0] + 0xc) = 0x3f800000;
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fdiv(call.ctx, f[20], f[0]);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6] = r[21];
        f[12] = f[20];
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1abb90)) // MGRotTransPers3DSprite
            return;
    L1abb90:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xa0) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xc0);
            DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xa4) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x94);
            DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xa8) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x98);
            DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xb0) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x90);
            DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xb4) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xc4);
            r[2].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xc8));
            DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xb8) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[19].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[18].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[17].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[22];
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = sx(call.sp() + 0x90);
            r[8].ud[0] = sx(call.sp() + 0xa0);
            r[9].ud[0] = sx(call.sp() + 0xb0);
            r[10].ud[0] = sx(call.sp() + 0xc0);
            r[11] = r[16];
            if (call.callGuest(8, 0x15d470, 0x1abc04)) // set3DSprite
                return;
        }
    L1abc04:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1abb00, 0x1abb58, 0x1abb90, 0x1abc04);

    // CSHOT_EFFECT::EndEffect(): a leaf (no calls).
    DC_ROUTINE(0x1acb30, "EndEffect__12CSHOT_EFFECTFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1acb3c: goto L1acb3c;
        default: break;
        }
        r[3] = {};
        goto L1acbf0;
        for (;;)
        {
        L1acb3c:
            r[6].ud[0] = sx((r[3].uw[0] << 1) + r[4].uw[0]);
            r[1].ud[0] = sx(r[6].uw[0] + 0x10000u);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000)));
            if (r[5].ud[0] != 0)
            {
                r[8].ud[0] = sx((r[6].uw[0] + 0x1ff8) + 0x7ff8);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[8].uw[0])));
                r[5].ud[0] = 1;
                if (r[6].ud[0] != r[5].ud[0])
                {
                    if (r[6].ud[0] != 0)
                        goto L1acbec;
                }
                DC_ELEMENT(CShotEffect, steps, call.ram, r[8].uw[0]) = static_cast<uint16_t>(2);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[8].uw[0])));
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, ((r[5].uw[0] << 1) + DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0])) + 0x4c)));
                r[5].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] != r[5].ud[0])
                {
                    r[5].ud[0] = 0x11b0;
                    r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
                    r[7].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                    f[0] = bozo::ps2f::fromInt(word(call, DC_MEMBER(CCharacter, keyData, call.ram, r[7].uw[0] + 0x1504) + (r[6].uw[0] << 4)));
                    DC_MEMBER(CCharacter, motionFrame, call.ram, r[7].uw[0] + 0x14b0) = f[0];
                    r[6].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[8].uw[0])));
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(BtShotEffect, motions, call.ram, ((r[5].uw[0] << 1) + r[6].uw[0]) + 0x4c)));
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[7].uw[0] + 0x1e28) = r[5].uw[0];
                    DC_MEMBER(CCharacter, motionFlags, call.ram, r[7].uw[0] + 0x1e24) = 6;
                    r[5].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(CCharacter, motionOverride, call.ram, r[7].uw[0] + 0x1e20) = r[5].uw[0];
                }
            }
        L1acbec:
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1acbf0:
            r[5].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
            if (r[5].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1acb3c))
                return;
        }
        return;
    }
    DC_RESUMES(0x1acb30, 0x1acb3c);

    // CSHOT_EFFECT::OffEffect(int): a leaf (no calls).
    DC_ROUTINE(0x1acc10, "OffEffect__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1acc44: goto L1acc44;
        default: break;
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[5].uw[0] << 1) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000) = static_cast<uint16_t>(0);
        }
        else
        {
            r[5] = {};
            goto L1acc5c;
            for (;;)
            {
            L1acc44:
                r[3].ud[0] = sx((r[5].uw[0] << 1) + r[4].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000) = static_cast<uint16_t>(0);
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L1acc5c:
                r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1acc44))
                    return;
            }
        }
        return;
    }
    DC_RESUMES(0x1acc10, 0x1acc44);

    // CSHOT_EFFECT::SetLoop(int): a leaf (no calls).
    DC_ROUTINE(0x1add20, "SetLoop__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, loops, call.ram, r[1].uw[0] - 0x5f50) = r[5].uw[0];
        }
        return;
    }

    // CSHOT_EFFECT::Set(float *, float *, int, int, int, CFrame *, int): it calls printf, sceVu0SubVector,
    // sceVu0Normalize, LookAtMatrixZ, CFrame::SetTransMatrix, CFrame::DeleteReference, CFrame::SetReference,
    // sceVu0ScaleVectorXYZ.
    DC_ROUTINE(0x1add60, "Set__12CSHOT_EFFECTFPfPfiiiP6CFramei", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1addd0: goto L1addd0;
        case 0x1adde4: goto L1adde4;
        case 0x1adeac: goto L1adeac;
        case 0x1adebc: goto L1adebc;
        case 0x1adee4: goto L1adee4;
        case 0x1adf00: goto L1adf00;
        case 0x1adf18: goto L1adf18;
        case 0x1adf3c: goto L1adf3c;
        case 0x1adf68: goto L1adf68;
        case 0x1adf8c: goto L1adf8c;
        case 0x1adfb0: goto L1adfb0;
        case 0x1ae080: goto L1ae080;
        default: break;
        }
        call.open(0xf0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[30] = r[7];
        DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac) = r[8].uw[0];
        DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8) = r[9].uw[0];
        r[19] = r[10];
        r[16].ud[0] = sx(0xffffffff);
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0) = r[16].uw[0];
        r[5].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29b500;
            if (call.callGuest(8, 0x104698, 0x1addd0)) // printf
                return;
        L1addd0:
        }
        else
        {
            r[4] = {};
            goto L1ade10;
        L1adde4:
            r[1].ud[0] = sx(((r[4].uw[0] << 1) + r[21].uw[0]) + 0x10000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000)));
            if (r[3].ud[0] == 0)
            {
                r[16] = r[4];
            }
            else
            {
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1ade10:
                r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(DC_MEMBER(CShotEffect, partCount, call.ram, r[1].uw[0] - 0x5eb4))) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1adde4))
                        return;
                    goto L1adde4;
                }
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] != r[3].ud[0])
            {
                r[4] = {};
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[0], call.ram, r[5].uw[0])));
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                }
                r[23].ud[0] = sx(r[16].uw[0] << 1);
                r[17].ud[0] = sx(((r[23].uw[0] + r[21].uw[0]) + 0x1ff8) + 0x7ff8);
                DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                r[2].ud[0] = sx(0xffffffff);
                if (r[11].ud[0] != r[2].ud[0])
                {
                    DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[11].uw[0]);
                }
                r[2].ud[0] = sx(DC_FIELD(BtShotEffect, fixed, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0])));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x3f800000;
                    word(call, r[20].uw[0] + 0xc) = r[2].uw[0];
                    word(call, r[6].uw[0] + 0xc) = r[2].uw[0];
                    r[2].ud[0] = sx(r[21].uw[0] + (r[16].uw[0] << 4));
                    r[18].ud[0] = sx((r[2].uw[0] + 0x1f48) + 0x7ff8);
                    r[4] = r[18];
                    r[5] = r[6];
                    r[6] = r[20];
                    if (call.callGuest(8, 0x1217b8, 0x1adeac)) // sceVu0SubVector
                        return;
                L1adeac:
                    r[4] = r[18];
                    r[5] = r[18];
                    if (call.callGuest(8, 0x121648, 0x1adebc)) // sceVu0Normalize
                        return;
                L1adebc:
                    if (r[19].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(BtShotEffect, faceShot, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0])));
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(call.sp() + 0xb0);
                            r[5] = r[18];
                            if (call.callGuest(8, 0x1236d0, 0x1adee4)) // LookAtMatrixZ
                                return;
                        L1adee4:
                            r[2].ud[0] = 0x11b0;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0] + 0x127c));
                            r[5].ud[0] = sx(call.sp() + 0xb0);
                            if (call.callGuest(8, 0x128560, 0x1adf00)) // C::SetTransMatrix
                                return;
                        }
                    L1adf00:
                        r[2].ud[0] = 0x11b0;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0] + 0x127c));
                        if (call.callGuest(8, 0x1281a0, 0x1adf18)) // C::DeleteReference
                            return;
                    L1adf18:
                    }
                    else
                    {
                        r[2].ud[0] = 0x11b0;
                        r[22].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[22].uw[0] + r[21].uw[0]);
                        r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0] + 0x127c));
                        r[5] = r[19];
                        if (call.callGuest(8, 0x128180, 0x1adf3c)) // C::SetReference
                            return;
                    L1adf3c:
                        f[12] = 0;
                        f[13] = f[12];
                        r[2].ud[0] = sx(r[21].uw[0] + r[22].uw[0]);
                        r[22].ud[0] = sx(r[2].uw[0] + 0x11c0);
                        f[14] = f[12];
                        r[4] = r[22];
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionXyz, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[2].uw[0] + 0x1260) + 0x18));
                        if (call.callGuest(8, r[25].uw[0], 0x1adf68))
                            return;
                    L1adf68:
                        f[14] = 0;
                        f[12] = f[14];
                        r[4] = r[22];
                        f[13] = gpWord(call, -0x7d08);
                        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationXyz, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[22].uw[0] + 0xa0) + 0x30));
                        if (call.callGuest(8, r[25].uw[0], 0x1adf8c))
                            return;
                    }
                L1adf8c:
                    r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                    r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
                    r[4] = r[18];
                    r[5] = r[18];
                    f[12] = DC_ELEMENT(BtShotEffect, speeds, call.ram, r[2].uw[0] + 0x18);
                    if (call.callGuest(8, 0x122118, 0x1adfb0)) // sceVu0ScaleVectorXYZ
                        return;
                }
            L1adfb0:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CShotEffect, steps, call.ram, r[17].uw[0])));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[0], call.ram, r[2].uw[0])));
                    r[2].ud[0] = 0x11b0;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = r[3].uw[0];
                    DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = 6;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[0], call.ram, r[2].uw[0])));
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(DC_MEMBER(CCharacter, keyData, call.ram, r[4].uw[0] + 0x1504) + r[3].uw[0]);
                    f[0] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, startFrame, call.ram, r[2].uw[0]));
                    DC_MEMBER(CCharacter, motionFrame, call.ram, r[4].uw[0] + 0x14b0) = f[0];
                }
                else
                {
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[1], call.ram, r[2].uw[0])));
                    r[2].ud[0] = 0x11b0;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = r[3].uw[0];
                    DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = 4;
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(BtShotEffect, motions[1], call.ram, r[2].uw[0])));
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(DC_MEMBER(CCharacter, keyData, call.ram, r[4].uw[0] + 0x1504) + r[3].uw[0]);
                    f[0] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, startFrame, call.ram, r[2].uw[0]));
                    DC_MEMBER(CCharacter, motionFrame, call.ram, r[4].uw[0] + 0x14b0) = f[0];
                }
                if (r[19].ud[0] == 0)
                {
                    r[2].ud[0] = 0x11b0;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x11c0);
                    r[5] = r[20];
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[2].uw[0] + 0x1260) + 0x14));
                    if (call.callGuest(8, r[25].uw[0], 0x1ae080))
                        return;
                }
            L1ae080:
                r[5].ud[0] = sx((r[16].uw[0] << 2) + r[21].uw[0]);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, damages, call.ram, r[1].uw[0] - 0x5ff0) = DC_FIELD(BtShotEffect, damage, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, recWord38, call.ram, r[1].uw[0] - 0x6030) = DC_FIELD(BtShotEffect, word38, call.ram, DC_FIELD(CShotEffect, shotData, call.ram, r[21].uw[0]));
                r[3].ud[0] = 1;
                r[4].ud[0] = sx(r[23].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000) = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, userIds, call.ram, r[1].uw[0] - 0x5fb0) = static_cast<uint16_t>(r[30].uw[0]);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, setArg2, call.ram, r[1].uw[0] - 0x5f90) = DC_MEMBER(ArgSpills, r8, call.ram, call.sp() + 0xac);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, wepStatus, call.ram, r[1].uw[0] - 0x5fd0) = r[3].uw[0];
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, setArg3, call.ram, r[1].uw[0] - 0x6040) = static_cast<uint16_t>(DC_MEMBER(ArgSpills, r9, call.ram, call.sp() + 0xa8));
                r[3].ud[0] = sx(0xffffffff);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, loops, call.ram, r[1].uw[0] - 0x5f50) = r[3].uw[0];
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, randomRates, call.ram, r[1].uw[0] - 0x5f30) = r[2].uw[0];
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, lifeTimes, call.ram, r[1].uw[0] - 0x5f10) = r[3].uw[0];
                r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                DC_MEMBER(CShotEffect, wordA148, call.ram, r[1].uw[0] - 0x5eb8) = 0;
                r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0) = r[16].uw[0];
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, userIds2, call.ram, r[1].uw[0] - 0x5fa0) = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, enemyAttrs, call.ram, r[1].uw[0] - 0x5ef0) = r[3].uw[0];
                r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, noSound, call.ram, r[1].uw[0] - 0x5ed0) = static_cast<uint8_t>(0);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, waits, call.ram, r[1].uw[0] - 0x5ec8) = static_cast<uint8_t>(0);
                r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                DC_ELEMENT(CShotEffect, waitMarks, call.ram, r[1].uw[0] - 0x5ec0) = static_cast<uint8_t>(0);
                r[2] = r[16];
            }
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1add60, 0x1addd0, 0x1adde4, 0x1adeac, 0x1adebc, 0x1adee4, 0x1adf00, 0x1adf18, 0x1adf3c, 0x1adf68,
               0x1adf8c, 0x1adfb0, 0x1ae080);

    // CSHOT_EFFECT::SetWait(int): a leaf (no calls).
    DC_ROUTINE(0x1ae1c0, "SetWait__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[1].ud[0] = sx((r[6].uw[0] + r[4].uw[0]) + 0x10000u);
            DC_ELEMENT(CShotEffect, waits, call.ram, r[1].uw[0] - 0x5ec8) = static_cast<uint8_t>(r[5].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, waitMarks, call.ram, r[1].uw[0] - 0x5ec0) = static_cast<uint8_t>(0);
        }
        return;
    }

    // CSHOT_EFFECT::SetNoSound(): a leaf (no calls).
    DC_ROUTINE(0x1ae210, "SetNoSound__12CSHOT_EFFECTFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, noSound, call.ram, r[1].uw[0] - 0x5ed0) = static_cast<uint8_t>(r[5].uw[0]);
        }
        return;
    }

    // CSHOT_EFFECT::SetRandomRate(float): a leaf (no calls).
    DC_ROUTINE(0x1ae250, "SetRandomRate__12CSHOT_EFFECTFf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[5].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, randomRates, call.ram, r[1].uw[0] - 0x5f30) = f[12];
        }
        return;
    }

    // CSHOT_EFFECT::SetLifeTime(int): a leaf (no calls).
    DC_ROUTINE(0x1ae290, "SetLifeTime__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, lifeTimes, call.ram, r[1].uw[0] - 0x5f10) = r[5].uw[0];
        }
        return;
    }

    // CSHOT_EFFECT::SetEnemyAttr(int): a leaf (no calls).
    DC_ROUTINE(0x1ae2d0, "SetEnemyAttr__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, enemyAttrs, call.ram, r[1].uw[0] - 0x5ef0) = r[5].uw[0];
        }
        return;
    }

    // CSHOT_EFFECT::SetDmg(int): a leaf (no calls).
    DC_ROUTINE(0x1ae310, "SetDmg__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, damages, call.ram, r[1].uw[0] - 0x5ff0) = r[5].uw[0];
        }
        return;
    }

    // CSHOT_EFFECT::SetAttribute(int): a leaf (no calls).
    DC_ROUTINE(0x1ae350, "SetAttribute__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
            DC_FIELD(BtShotEffect, attribute, call.ram, r[3].uw[0]) = r[5].uw[0];
        }
        return;
    }

    // CSHOT_EFFECT::SetWepStatus(int): a leaf (no calls).
    DC_ROUTINE(0x1ae380, "SetWepStatus__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, wepStatus, call.ram, r[1].uw[0] - 0x5fd0) = r[5].uw[0];
        }
        return;
    }

    // CSHOT_EFFECT::SetVsMonster(char *): a leaf (no calls).
    DC_ROUTINE(0x1ae3c0, "SetVsMonster__12CSHOT_EFFECTFPc", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, vsMonsters, call.ram, r[1].uw[0] - 0x5f70) = r[5].uw[0];
        }
        return;
    }

    // CSHOT_EFFECT::SetUserID2(int): a leaf (no calls).
    DC_ROUTINE(0x1ae400, "SetUserID2__12CSHOT_EFFECTFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx((r[6].uw[0] << 1) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, userIds2, call.ram, r[1].uw[0] - 0x5fa0) = static_cast<uint16_t>(r[5].uw[0]);
        }
        return;
    }

    // CSHOT_EFFECT::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x1ae440, "Initialize__12CSHOT_EFFECTFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1ae450: goto L1ae450;
        default: break;
        }
        DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]) = 0;
        r[6] = {};
        goto L1ae49c;
        for (;;)
        {
        L1ae450:
            r[3].ud[0] = sx((r[6].uw[0] << 1) + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, partOn, call.ram, r[1].uw[0] - 0x6000) = static_cast<uint16_t>(0);
            r[5].ud[0] = sx(0xffffffff);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CShotEffect, userIds, call.ram, r[1].uw[0] - 0x5fb0) = static_cast<uint16_t>(r[5].uw[0]);
            r[1].ud[0] = sx(((r[6].uw[0] << 2) + r[4].uw[0]) + 0x10000u);
            DC_ELEMENT(CShotEffect, setArg2, call.ram, r[1].uw[0] - 0x5f90) = r[5].uw[0];
            r[3].ud[0] = 4;
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            DC_MEMBER(CShotEffect, partCount, call.ram, r[1].uw[0] - 0x5eb4) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1ae49c:
            r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ae450))
                return;
        }
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        DC_MEMBER(CShotEffect, lastPart, call.ram, r[1].uw[0] - 0x5eb0) = r[3].uw[0];
        return;
    }
    DC_RESUMES(0x1ae440, 0x1ae450);

    // CSHOT_EFFECT_PACK::SetUserID2(int): it calls CSHOT_EFFECT::SetUserID2.
    DC_ROUTINE(0x1ae5c0, "SetUserID2__17CSHOT_EFFECT_PACKFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1ae5f4: goto L1ae5f4;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = sx(r[4].uw[0] + 0x30000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffectPack, lastEffect, call.ram, r[1].uw[0] + 0x26e0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 0xa160;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            if (call.callGuest(8, 0x1ae400, 0x1ae5f4)) // CSHOT_E::SetUserID2
                return;
        }
    L1ae5f4:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1ae5c0, 0x1ae5f4);

    // CSHOT_EFFECT_PACK::SetDmg(int): it calls CSHOT_EFFECT::SetDmg.
    DC_ROUTINE(0x1ae610, "SetDmg__17CSHOT_EFFECT_PACKFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1ae644: goto L1ae644;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = sx(r[4].uw[0] + 0x30000u);
        r[6].ud[0] = sx(DC_MEMBER(CShotEffectPack, lastEffect, call.ram, r[1].uw[0] + 0x26e0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 0xa160;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[2].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            if (call.callGuest(8, 0x1ae310, 0x1ae644)) // CSHOT_E::SetDmg
                return;
        }
    L1ae644:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1ae610, 0x1ae644);

    // CSHOT_MACHINGUN::Set(float *, float *, int, int): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1ae660, "Set__15CSHOT_MACHINGUNFPfPfii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ae6a0: goto L1ae6a0;
        case 0x1ae6f8: goto L1ae6f8;
        case 0x1ae708: goto L1ae708;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16].ud[0] = sx(0xffffffff);
        r[3] = {};
        goto L1ae6c4;
    L1ae6a0:
        r[2].ud[0] = sx(DC_ELEMENT(CShotMachinegun, age, call.ram, ((r[3].uw[0] << 2) + r[20].uw[0]) + 0x280));
        if (r[2].ud[0] == 0)
        {
            r[16] = r[3];
        }
        else
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1ae6c4:
            r[2].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ae6a0))
                    return;
                goto L1ae6a0;
            }
        }
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
        {
        }
        else
        {
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[21].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            r[4] = r[21];
            if (call.callGuest(8, 0x121830, 0x1ae6f8)) // sceVu0CopyVector
                return;
        L1ae6f8:
            r[4].ud[0] = sx(r[21].uw[0] + 0x100);
            r[5] = r[19];
            if (call.callGuest(8, 0x121830, 0x1ae708)) // sceVu0CopyVector
                return;
        L1ae708:
            r[3].ud[0] = sx((r[16].uw[0] << 2) + r[20].uw[0]);
            DC_ELEMENT(CShotMachinegun, power, call.ram, r[3].uw[0] + 0x200) = r[18].uw[0];
            DC_ELEMENT(CShotMachinegun, word240, call.ram, r[3].uw[0] + 0x240) = r[17].uw[0];
            DC_ELEMENT(CShotMachinegun, age, call.ram, r[3].uw[0] + 0x280) = 1;
            r[2] = r[16];
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1ae660, 0x1ae6a0, 0x1ae6f8, 0x1ae708);

    // CHIT_MACHINGUN_EFFECT::Set(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1ae980, "Set__21CHIT_MACHINGUN_EFFECTFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ae9a4: goto L1ae9a4;
        case 0x1ae9f0: goto L1ae9f0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16].ud[0] = sx(0xffffffff);
        r[4] = {};
        goto L1ae9c8;
    L1ae9a4:
        r[3].ud[0] = sx(word(call, ((r[4].uw[0] << 2) + r[17].uw[0]) + 0x100));
        if (sd(r[3].ud[0]) < 0)
        {
            r[16] = r[4];
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1ae9c8:
            r[3].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ae9a4))
                    return;
                goto L1ae9a4;
            }
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[4].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            if (call.callGuest(8, 0x121830, 0x1ae9f0)) // sceVu0CopyVector
                return;
        L1ae9f0:
            r[4].ud[0] = 0x11;
            r[3].ud[0] = sx((r[16].uw[0] << 2) + r[17].uw[0]);
            word(call, r[3].uw[0] + 0x100) = r[4].uw[0];
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1ae980, 0x1ae9a4, 0x1ae9f0);

    // CHIT_MACHINGUN_EFFECT::Draw(): it calls set3DCellModel.
    DC_ROUTINE(0x1aea20, "Draw__21CHIT_MACHINGUN_EFFECTFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1aeaa8: goto L1aeaa8;
        case 0x1aea40: goto L1aea40;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1aeaac;
        for (;;)
        {
        L1aea40:
            r[3].ud[0] = sx(word(call, ((r[16].uw[0] << 2) + r[17].uw[0]) + 0x100));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[2].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x1aea64; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(2u - r[3].uw[0]);
                r[4].ud[0] = sx(r[17].uw[0] + (r[16].uw[0] << 4));
                f[12] = 0x40a00000;
                r[6].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b520;
                r[7].ud[0] = 0x70;
                r[8].ud[0] = 0x10;
                r[9] = r[8];
                r[10].ud[0] = 0x80;
                if (call.callGuest(8, 0x1abb00, 0x1aeaa8)) // set3DCellModel
                    return;
            }
        L1aeaa8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aeaac:
            r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aea40))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1aea20, 0x1aeaa8, 0x1aea40);

    // CHIT_MACHINGUN_EFFECT::Step(): a leaf (no calls).
    DC_ROUTINE(0x1aead0, "Step__21CHIT_MACHINGUN_EFFECTFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1aeadc: goto L1aeadc;
        default: break;
        }
        r[5] = {};
        goto L1aeb04;
        for (;;)
        {
        L1aeadc:
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
            r[6].ud[0] = sx(r[3].uw[0] + 0x100);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x100));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(word(call, r[6].uw[0]) - 0x1);
                word(call, r[6].uw[0]) = r[3].uw[0];
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1aeb04:
            r[3].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aeadc))
                return;
        }
        return;
    }
    DC_RESUMES(0x1aead0, 0x1aeadc);

    // CSHOT_FIREBAR::Init(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ,
    // sceVu0CopyVector.
    DC_ROUTINE(0x1aeb20, "Init__13CSHOT_FIREBARFPfPfii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1aeb6c: goto L1aeb6c;
        case 0x1aeb84: goto L1aeb84;
        case 0x1aebac: goto L1aebac;
        case 0x1aeb90: goto L1aeb90;
        default: break;
        }
        call.open(0x80, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(FVector, w, call.ram, r[6].uw[0]) = r[2].uw[0];
        r[4] = r[19];
        r[5] = r[19];
        if (call.callGuest(8, 0x121648, 0x1aeb6c)) // sceVu0Normalize
            return;
    L1aeb6c:
        r[2].ud[0] = 0x40000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[19];
        if (call.callGuest(8, 0x122118, 0x1aeb84)) // sceVu0ScaleVectorXYZ
            return;
    L1aeb84:
        r[16] = {};
        goto L1aecfc;
        for (;;)
        {
        L1aeb90:
            r[2].ud[0] = sx((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 4);
            r[4].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[5] = r[20];
            if (call.callGuest(8, 0x121830, 0x1aebac)) // sceVu0CopyVector
                return;
        L1aebac:
            f[2] = bozo::ps2f::fromInt(r[16].uw[0]);
            r[2].ud[0] = sx(r[21].uw[0] + ((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 4));
            DC_MEMBER(CSHOT_FIREBAR, pos[0].x, call.ram, r[2].uw[0]) = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[20].uw[0]), bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70), f[2]));
            f[0] = bozo::fadd(call.ctx, DC_FIELD(FVector, y, call.ram, r[20].uw[0]), bozo::fmul(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74), f[2]));
            DC_MEMBER(CSHOT_FIREBAR, pos[0].y, call.ram, (((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 4) + r[21].uw[0]) + 0x4) = f[0];
            f[0] = bozo::fadd(call.ctx, DC_FIELD(FVector, z, call.ram, r[20].uw[0]), bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78), f[2]));
            DC_MEMBER(CSHOT_FIREBAR, pos[0].z, call.ram, (((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 4) + r[21].uw[0]) + 0x8) = f[0];
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 4) + r[21].uw[0]);
            DC_MEMBER(CSHOT_FIREBAR, vel[0].x, call.ram, r[2].uw[0] + 0x400) = bozo::fmul(call.ctx, gpWord(call, -0x7bec), DC_FIELD(FVector, x, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 4) + r[21].uw[0]);
            DC_MEMBER(CSHOT_FIREBAR, vel[0].y, call.ram, r[2].uw[0] + 0x404) = bozo::fmul(call.ctx, gpWord(call, -0x7bec), DC_FIELD(FVector, y, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 4) + r[21].uw[0]);
            DC_MEMBER(CSHOT_FIREBAR, vel[0].z, call.ram, r[2].uw[0] + 0x408) = bozo::fmul(call.ctx, gpWord(call, -0x7bec), DC_FIELD(FVector, z, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 2) + r[21].uw[0]);
            DC_ELEMENT(CSHOT_FIREBAR, turn, call.ram, r[2].uw[0] + 0x800) = bozo::fadd(call.ctx, 0x40400000u, bozo::fmul(call.ctx, gpWord(call, -0x7d70), f[2]));
            f[1] = bozo::fmul(call.ctx, 0x41000000u, f[2]);
            f[0] = bozo::fsub(call.ctx, 0x43340000u, f[1]);
            DC_ELEMENT(CSHOT_FIREBAR, fade, call.ram, (((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 2) + r[21].uw[0]) + 0x900) = f[0];
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[21].uw[0])) << 2) + r[21].uw[0]);
            DC_ELEMENT(CSHOT_FIREBAR, state, call.ram, r[2].uw[0] + 0xc00) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aecfc:
            r[2].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aeb90))
                return;
        }
        DC_FIELD(CSHOT_FIREBAR, word9FC, call.ram, r[21].uw[0]) = r[18].uw[0];
        DC_FIELD(CSHOT_FIREBAR, wordAFC, call.ram, r[21].uw[0]) = r[17].uw[0];
        r[2].ud[0] = sx(0xffffffff);
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1aeb20, 0x1aeb6c, 0x1aeb84, 0x1aebac, 0x1aeb90);

    // CSHOT_FIREBAR::Set(float *, float *, int, int): it calls sceVu0Normalize, sceVu0ScaleVectorXYZ, rand.
    DC_ROUTINE(0x1aed40, "Set__13CSHOT_FIREBARFPfPfii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1aed88: goto L1aed88;
        case 0x1aeda0: goto L1aeda0;
        case 0x1aee84: goto L1aee84;
        case 0x1aedac: goto L1aedac;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[16] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[2].ud[0] = 0x3f800000;
        DC_MEMBER(FVector, w, call.ram, r[6].uw[0] + 0xc) = r[2].uw[0];
        r[4] = r[16];
        r[5] = r[16];
        if (call.callGuest(8, 0x121648, 0x1aed88)) // sceVu0Normalize
            return;
    L1aed88:
        r[2].ud[0] = 0x40000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[16];
        if (call.callGuest(8, 0x122118, 0x1aeda0)) // sceVu0ScaleVectorXYZ
            return;
    L1aeda0:
        r[16] = {};
        goto L1aef28;
        for (;;)
        {
        L1aedac:
            f[3] = bozo::ps2f::fromInt(r[16].uw[0]);
            f[1] = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[19].uw[0]), bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60), f[3]));
            r[3].ud[0] = sx(r[20].uw[0] + ((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[20].uw[0])) << 4));
            f[2] = bozo::fsub(call.ctx, f[1], DC_MEMBER(CSHOT_FIREBAR, pos[0].x, call.ram, r[3].uw[0]));
            f[4] = bozo::fadd(call.ctx, 0x3f800000u, bozo::fmul(call.ctx, 0x3f000000u, f[3]));
            DC_MEMBER(CSHOT_FIREBAR, vel[0].x, call.ram, r[3].uw[0] + 0x400) = bozo::fdiv(call.ctx, f[2], f[4]);
            f[1] = bozo::fadd(call.ctx, DC_FIELD(FVector, y, call.ram, r[19].uw[0]), bozo::fmul(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64), f[3]));
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[20].uw[0])) << 4) + r[20].uw[0]);
            DC_MEMBER(CSHOT_FIREBAR, vel[0].y, call.ram, r[2].uw[0] + 0x404) = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[1], DC_MEMBER(CSHOT_FIREBAR, pos[0].y, call.ram, r[2].uw[0] + 0x4)), f[4]);
            f[1] = bozo::fadd(call.ctx, DC_FIELD(FVector, z, call.ram, r[19].uw[0]), bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68), f[3]));
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[20].uw[0])) << 4) + r[20].uw[0]);
            f[0] = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[1], DC_MEMBER(CSHOT_FIREBAR, pos[0].z, call.ram, r[2].uw[0] + 0x8)), f[4]);
            DC_MEMBER(CSHOT_FIREBAR, vel[0].z, call.ram, r[2].uw[0] + 0x408) = f[0];
            r[2].ud[0] = sx(((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[20].uw[0])) << 2) + r[20].uw[0]);
            DC_ELEMENT(CSHOT_FIREBAR, state, call.ram, r[2].uw[0] + 0xc00) = 0;
            if (call.callGuest(8, 0x1046f8, 0x1aee84)) // rand
                return;
        L1aee84:
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[3] = 0x40400000;
            f[1] = bozo::fmul(call.ctx, f[3], f[0]);
            f[2] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[1] = bozo::ps2f::fromInt(r[16].uw[0]);
            f[0] = bozo::fadd(call.ctx, bozo::fadd(call.ctx, f[3], bozo::fmul(call.ctx, gpWord(call, -0x7d70), f[1])), f[2]);
            DC_ELEMENT(CSHOT_FIREBAR, turn, call.ram, (((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[20].uw[0])) << 2) + r[20].uw[0]) + 0x800) = f[0];
            f[1] = bozo::fmul(call.ctx, 0x41000000u, f[1]);
            f[0] = bozo::fsub(call.ctx, 0x43340000u, f[1]);
            DC_ELEMENT(CSHOT_FIREBAR, fade, call.ram, (((r[16].uw[0] + DC_FIELD(CSHOT_FIREBAR, firstFlame, call.ram, r[20].uw[0])) << 2) + r[20].uw[0]) + 0x900) = f[0];
            r[2].ud[0] = sx((r[16].uw[0] << 2) + r[20].uw[0]);
            DC_ELEMENT(CSHOT_FIREBAR, hitSize, call.ram, r[2].uw[0] + 0xa00) = r[18].uw[0];
            DC_ELEMENT(CSHOT_FIREBAR, kind, call.ram, r[2].uw[0] + 0xb00) = r[17].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1aef28:
            r[2].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aedac))
                return;
        }
        r[2].ud[0] = sx(0xffffffff);
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1aed40, 0x1aed88, 0x1aeda0, 0x1aee84, 0x1aedac);

    // CSHOT_FIREBAR::Rset(): a leaf (no calls).
    DC_ROUTINE(0x1aef60, "Rset__13CSHOT_FIREBARFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1aef6c: goto L1aef6c;
        default: break;
        }
        r[6] = {};
        goto L1aef80;
        for (;;)
        {
        L1aef6c:
            r[5].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
            DC_ELEMENT(CSHOT_FIREBAR, state, call.ram, r[3].uw[0] + 0xc00) = r[5].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1aef80:
            r[3].ud[0] = sd(r[6].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1aef6c))
                return;
        }
        return;
    }
    DC_RESUMES(0x1aef60, 0x1aef6c);

    // CSHOT_EFFECT::Entry(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls sprintf, LoadFile,
    // wait_now_loading_vsync, CObject::__as, CopyFrameVu1.
    // It waits (the loading screen): DC_WAITS.
    DC_ROUTINE(0x1acc70, "Entry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1acce0: goto L1acce0;
        case 0x1accf4: goto L1accf4;
        case 0x1accfc: goto L1accfc;
        case 0x1acd20: goto L1acd20;
        case 0x1acd34: goto L1acd34;
        case 0x1acd6c: goto L1acd6c;
        case 0x1acda0: goto L1acda0;
        case 0x1ace0c: goto L1ace0c;
        case 0x1ace50: goto L1ace50;
        case 0x1ace84: goto L1ace84;
        case 0x1aceb8: goto L1aceb8;
        case 0x1aceec: goto L1aceec;
        case 0x1acf20: goto L1acf20;
        case 0x1acf54: goto L1acf54;
        case 0x1acf8c: goto L1acf8c;
        case 0x1acfc0: goto L1acfc0;
        case 0x1ad024: goto L1ad024;
        case 0x1ad070: goto L1ad070;
        case 0x1ad104: goto L1ad104;
        case 0x1ad138: goto L1ad138;
        case 0x1ad18c: goto L1ad18c;
        case 0x1ad1c0: goto L1ad1c0;
        case 0x1ad1fc: goto L1ad1fc;
        case 0x1acd84: goto L1acd84;
        default: break;
        }
        call.open(0xd0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[21] = r[6];
        r[16] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b4e0;
            r[6] = r[19];
            if (call.callGuest(8, 0x105058, 0x1acce0)) // sprintf
                return;
        L1acce0:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = r[21];
            r[6] = {};
            if (call.callGuest(8, 0x13f360, 0x1accf4)) // LoadFile
                return;
        L1accf4:
            if (call.callGuest(8, 0x153f70, 0x1accfc)) // wait_now_loading_vsync
                return;
        L1accfc:
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            DC_MEMBER(CShotEffect, textureGroup, call.ram, r[1].uw[0] - 0x5eac) = r[16].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b4f8;
            r[6] = r[19];
            if (call.callGuest(8, 0x105058, 0x1acd20)) // sprintf
                return;
        L1acd20:
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CShotEffect, chara.vtable, call.ram, r[20].uw[0]) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x1acd34))
                return;
        L1acd34:
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7] = r[18];
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            r[8].ud[0] = sx(DC_MEMBER(CShotEffect, textureGroup, call.ram, r[1].uw[0] - 0x5eac));
            r[9] = r[18];
            r[10].ud[0] = 1;
            r[11].ud[0] = 0x10;
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData3, call.ram, DC_FIELD(CShotEffect, chara.vtable, call.ram, r[20].uw[0]) + 0xc0));
            if (call.callGuest(8, r[25].uw[0], 0x1acd6c))
                return;
        L1acd6c:
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            DC_MEMBER(CShotEffect, partCount, call.ram, r[1].uw[0] - 0x5eb4) = r[17].uw[0];
            r[21] = {};
            goto L1ad204;
            for (;;)
            {
            L1acd84:
                r[2].ud[0] = 0x11b0;
                r[22].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                r[23].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
                r[4].ud[0] = sx(r[23].uw[0] + 0x11c0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x1431e0, 0x1acda0)) // CObject::__as
                    return;
            L1acda0:
                r[3] = r[23];
                DC_MEMBER(CCharacter, bodyRadius, call.ram, r[3].uw[0] + 0x1270) = DC_FIELD(CShotEffect, chara.bodyRadius, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, shopTalkScale, call.ram, r[3].uw[0] + 0x1274) = DC_FIELD(CShotEffect, chara.shopTalkScale, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, bodySizeC, call.ram, r[3].uw[0] + 0x1278) = DC_FIELD(CShotEffect, chara.bodySizeC, call.ram, r[20].uw[0]);
                r[16].ud[0] = sx(r[3].uw[0] + 0x127c);
                DC_MEMBER(CCharacter, rootFrame, call.ram, r[3].uw[0] + 0x127c) = DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, partFrame, call.ram, r[3].uw[0] + 0x1280) = DC_FIELD(CShotEffect, chara.partFrame, call.ram, r[20].uw[0]);
                f[3] = DC_FIELD(CShotEffect, chara.texName0, call.ram, r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.texName1, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.texName2, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.texName3, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, texName0, call.ram, r[3].uw[0] + 0x1284) = f[3];
                DC_MEMBER(CCharacter, texName1, call.ram, r[3].uw[0] + 0x1288) = f[2];
                DC_MEMBER(CCharacter, texName2, call.ram, r[3].uw[0] + 0x128c) = f[1];
                DC_MEMBER(CCharacter, texName3, call.ram, r[3].uw[0] + 0x1290) = f[0];
                DC_MEMBER(CCharacter, infoCopy, call.ram, r[3].uw[0] + 0x1294) = DC_FIELD(CShotEffect, chara.infoCopy, call.ram, r[20].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.infoSize, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, infoSize, call.ram, r[3].uw[0] + 0x1298) = r[2].uw[0];
                r[6].ud[0] = sx(r[20].uw[0] + 0xec);
                r[5].ud[0] = sx(r[3].uw[0] + 0x129c);
                r[4].ud[0] = 0x3e;
                for (;;)
                {
                L1ace0c:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ace0c))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, frameData, call.ram, r[3].uw[0] + 0x148c) = DC_FIELD(CShotEffect, chara.frameData, call.ram, r[20].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.shadowFrameData, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, shadowFrameData, call.ram, r[3].uw[0] + 0x1490) = r[2].uw[0];
                r[6].ud[0] = sx(r[20].uw[0] + 0x2f0);
                r[5].ud[0] = sx(r[3].uw[0] + 0x14a0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ace50:
                    lq(call.ram, r[6].uw[0], &r[3]);
                    lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    sq(call.ram, r[5].uw[0], &r[3]);
                    sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ace50))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x370);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1520);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ace84:
                    lq(call.ram, r[6].uw[0], &r[3]);
                    lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    sq(call.ram, r[5].uw[0], &r[3]);
                    sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ace84))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x3f0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15a0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1aceb8:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1aceb8))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x410);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15c0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1aceec:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1aceec))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x430);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15e0);
                r[4].ud[0] = 0x80;
                for (;;)
                {
                L1acf20:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acf20))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x830);
                r[5].ud[0] = sx(r[2].uw[0] + 0x19e0);
                r[4].ud[0] = 0x80;
                for (;;)
                {
                L1acf54:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acf54))
                        return;
                }
                r[2].ud[0] = sx((r[22].uw[0] + r[20].uw[0]) + 0x1de0);
                r[7].ud[0] = sx(r[20].uw[0] + 0xc30);
                r[5].ud[0] = 4;
                r[6] = r[2];
                for (;;)
                {
                L1acf8c:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acf8c))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0xc50);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1e00);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1acfc0:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1acfc0))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = DC_FIELD(CShotEffect, chara.motionOverride, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = DC_FIELD(CShotEffect, chara.motionFlags, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = DC_FIELD(CShotEffect, chara.motionNo, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.wordC6C, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, wordC6C, call.ram, r[4].uw[0] + 0x1e2c) = f[0];
                DC_MEMBER(CCharacter, motionState, call.ram, r[4].uw[0] + 0x1e30) = DC_FIELD(CShotEffect, chara.motionState, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.cloths, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, cloths, call.ram, r[4].uw[0] + 0x1e34) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xc88);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1e38);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1ad024:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad024))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, clothWind, call.ram, r[4].uw[0] + 0x1e58) = DC_FIELD(CShotEffect, chara.clothWind, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, lightDim, call.ram, r[4].uw[0] + 0x1e5c) = DC_FIELD(CShotEffect, chara.lightDim, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.tintTarget, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, tintTarget, call.ram, r[4].uw[0] + 0x1e60) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xcc0);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1e70);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1ad070:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad070))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.tint[1], call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.tint[2], call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.tint[3], call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, tint[0], call.ram, r[3].uw[0] + 0x1e90) = DC_FIELD(CShotEffect, chara.tint[0], call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, tint[1], call.ram, r[3].uw[0] + 0x1e94) = f[2];
                DC_MEMBER(CCharacter, tint[2], call.ram, r[3].uw[0] + 0x1e98) = f[1];
                DC_MEMBER(CCharacter, tint[3], call.ram, r[3].uw[0] + 0x1e9c) = f[0];
                f[2] = DC_FIELD(CShotEffect, chara.ambientAddG, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.ambientAddB, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.ambientAlpha, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, ambientAddR, call.ram, r[3].uw[0] + 0x1ea0) = DC_FIELD(CShotEffect, chara.ambientAddR, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, ambientAddG, call.ram, r[3].uw[0] + 0x1ea4) = f[2];
                DC_MEMBER(CCharacter, ambientAddB, call.ram, r[3].uw[0] + 0x1ea8) = f[1];
                DC_MEMBER(CCharacter, ambientAlpha, call.ram, r[3].uw[0] + 0x1eac) = f[0];
                f[3] = DC_FIELD(CShotEffect, chara.lightScale, call.ram, r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.wordCF4, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.wordCF8, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.lightScaleMin, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, lightScale, call.ram, r[3].uw[0] + 0x1eb0) = f[3];
                DC_MEMBER(CCharacter, wordCF4, call.ram, r[3].uw[0] + 0x1eb4) = f[2];
                DC_MEMBER(CCharacter, wordCF8, call.ram, r[3].uw[0] + 0x1eb8) = f[1];
                DC_MEMBER(CCharacter, lightScaleMin, call.ram, r[3].uw[0] + 0x1ebc) = f[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xd10);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1ec0);
                r[5].ud[0] = 0xc;
                for (;;)
                {
                L1ad104:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad104))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0xd70);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1f20);
                r[5].ud[0] = 0xf;
                for (;;)
                {
                L1ad138:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad138))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundId, call.ram, r[4].uw[0] + 0x1f98) = DC_FIELD(CShotEffect, chara.footSoundId, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundOn, call.ram, r[4].uw[0] + 0x1f9c) = DC_FIELD(CShotEffect, chara.footSoundOn, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundWait, call.ram, r[4].uw[0] + 0x1fa0) = DC_FIELD(CShotEffect, chara.footSoundWait, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.eventsOn, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, eventsOn, call.ram, r[4].uw[0] + 0x1fa4) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xdf8);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1fa8);
                r[5].ud[0] = 0x50;
                for (;;)
                {
                L1ad18c:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad18c))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0x1078);
                r[6].ud[0] = sx(r[3].uw[0] + 0x2228);
                r[5].ud[0] = 0x28;
                for (;;)
                {
                L1ad1c0:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad1c0))
                        return;
                }
                r[3].ud[0] = sx(r[23].uw[0] + 0x14a0);
                DC_ELEMENT(CCharacter, motionTypes, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[20].uw[0]));
                r[5] = r[18];
                if (call.callGuest(8, 0x127610, 0x1ad1fc)) // CopyFrameVu1
                    return;
            L1ad1fc:
                DC_MEMBER(CCharacter, rootFrame, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            L1ad204:
                r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1acd84))
                    return;
            }
            DC_FIELD(CShotEffect, shotData, call.ram, r[20].uw[0]) = r[19].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[20].uw[0]));
            r[2] = {};
            r[3].ud[0] = 1;
            if (r[4].ud[0] != 0) r[2].ud[0] = r[3].ud[0];
        }
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1acc70, 0x1acce0, 0x1accf4, 0x1accfc, 0x1acd20, 0x1acd34, 0x1acd6c, 0x1acda0, 0x1ace0c, 0x1ace50,
               0x1ace84, 0x1aceb8, 0x1aceec, 0x1acf20, 0x1acf54, 0x1acf8c, 0x1acfc0, 0x1ad024, 0x1ad070, 0x1ad104,
               0x1ad138, 0x1ad18c, 0x1ad1c0, 0x1ad1fc, 0x1acd84);
    DC_WAITS(0x1acc70);

    // CSHOT_EFFECT::Entry2(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls sprintf,
    // CObject::__as, CopyFrameVu1.
    DC_ROUTINE(0x1ad260, "Entry2__12CSHOT_EFFECTFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1ad2d0: goto L1ad2d0;
        case 0x1ad2f0: goto L1ad2f0;
        case 0x1ad320: goto L1ad320;
        case 0x1ad354: goto L1ad354;
        case 0x1ad3c0: goto L1ad3c0;
        case 0x1ad404: goto L1ad404;
        case 0x1ad438: goto L1ad438;
        case 0x1ad46c: goto L1ad46c;
        case 0x1ad4a0: goto L1ad4a0;
        case 0x1ad4d4: goto L1ad4d4;
        case 0x1ad508: goto L1ad508;
        case 0x1ad540: goto L1ad540;
        case 0x1ad574: goto L1ad574;
        case 0x1ad5d8: goto L1ad5d8;
        case 0x1ad624: goto L1ad624;
        case 0x1ad6b8: goto L1ad6b8;
        case 0x1ad6ec: goto L1ad6ec;
        case 0x1ad740: goto L1ad740;
        case 0x1ad774: goto L1ad774;
        case 0x1ad7b0: goto L1ad7b0;
        case 0x1ad338: goto L1ad338;
        default: break;
        }
        call.open(0xd0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[21] = r[6];
        r[16] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[2].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b4f8;
            r[6] = r[19];
            if (call.callGuest(8, 0x105058, 0x1ad2d0)) // sprintf
                return;
        L1ad2d0:
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            DC_MEMBER(CShotEffect, textureGroup, call.ram, r[1].uw[0] - 0x5eac) = r[16].uw[0];
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CShotEffect, chara.vtable, call.ram, r[20].uw[0]) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x1ad2f0))
                return;
        L1ad2f0:
            r[4].ud[0] = sx(r[20].uw[0] + 0x10);
            r[5] = r[21];
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7] = r[18];
            r[8] = r[16];
            r[9] = r[18];
            r[10].ud[0] = 1;
            r[11].ud[0] = 0x10;
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData3, call.ram, DC_FIELD(CShotEffect, chara.vtable, call.ram, r[20].uw[0]) + 0xc0));
            if (call.callGuest(8, r[25].uw[0], 0x1ad320))
                return;
        L1ad320:
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            DC_MEMBER(CShotEffect, partCount, call.ram, r[1].uw[0] - 0x5eb4) = r[17].uw[0];
            r[21] = {};
            goto L1ad7b8;
            for (;;)
            {
            L1ad338:
                r[2].ud[0] = 0x11b0;
                r[22].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                r[23].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
                r[4].ud[0] = sx(r[23].uw[0] + 0x11c0);
                r[5].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x1431e0, 0x1ad354)) // CObject::__as
                    return;
            L1ad354:
                r[3] = r[23];
                DC_MEMBER(CCharacter, bodyRadius, call.ram, r[3].uw[0] + 0x1270) = DC_FIELD(CShotEffect, chara.bodyRadius, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, shopTalkScale, call.ram, r[3].uw[0] + 0x1274) = DC_FIELD(CShotEffect, chara.shopTalkScale, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, bodySizeC, call.ram, r[3].uw[0] + 0x1278) = DC_FIELD(CShotEffect, chara.bodySizeC, call.ram, r[20].uw[0]);
                r[16].ud[0] = sx(r[3].uw[0] + 0x127c);
                DC_MEMBER(CCharacter, rootFrame, call.ram, r[3].uw[0] + 0x127c) = DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, partFrame, call.ram, r[3].uw[0] + 0x1280) = DC_FIELD(CShotEffect, chara.partFrame, call.ram, r[20].uw[0]);
                f[3] = DC_FIELD(CShotEffect, chara.texName0, call.ram, r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.texName1, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.texName2, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.texName3, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, texName0, call.ram, r[3].uw[0] + 0x1284) = f[3];
                DC_MEMBER(CCharacter, texName1, call.ram, r[3].uw[0] + 0x1288) = f[2];
                DC_MEMBER(CCharacter, texName2, call.ram, r[3].uw[0] + 0x128c) = f[1];
                DC_MEMBER(CCharacter, texName3, call.ram, r[3].uw[0] + 0x1290) = f[0];
                DC_MEMBER(CCharacter, infoCopy, call.ram, r[3].uw[0] + 0x1294) = DC_FIELD(CShotEffect, chara.infoCopy, call.ram, r[20].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.infoSize, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, infoSize, call.ram, r[3].uw[0] + 0x1298) = r[2].uw[0];
                r[6].ud[0] = sx(r[20].uw[0] + 0xec);
                r[5].ud[0] = sx(r[3].uw[0] + 0x129c);
                r[4].ud[0] = 0x3e;
                for (;;)
                {
                L1ad3c0:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad3c0))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, frameData, call.ram, r[3].uw[0] + 0x148c) = DC_FIELD(CShotEffect, chara.frameData, call.ram, r[20].uw[0]);
                r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.shadowFrameData, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, shadowFrameData, call.ram, r[3].uw[0] + 0x1490) = r[2].uw[0];
                r[6].ud[0] = sx(r[20].uw[0] + 0x2f0);
                r[5].ud[0] = sx(r[3].uw[0] + 0x14a0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ad404:
                    lq(call.ram, r[6].uw[0], &r[3]);
                    lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    sq(call.ram, r[5].uw[0], &r[3]);
                    sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad404))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x370);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1520);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ad438:
                    lq(call.ram, r[6].uw[0], &r[3]);
                    lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    sq(call.ram, r[5].uw[0], &r[3]);
                    sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad438))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x3f0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15a0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ad46c:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad46c))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x410);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15c0);
                r[4].ud[0] = 4;
                for (;;)
                {
                L1ad4a0:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad4a0))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x430);
                r[5].ud[0] = sx(r[2].uw[0] + 0x15e0);
                r[4].ud[0] = 0x80;
                for (;;)
                {
                L1ad4d4:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad4d4))
                        return;
                }
                r[2].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[6].ud[0] = sx(r[20].uw[0] + 0x830);
                r[5].ud[0] = sx(r[2].uw[0] + 0x19e0);
                r[4].ud[0] = 0x80;
                for (;;)
                {
                L1ad508:
                    r[3].ud[0] = sx(word(call, r[6].uw[0]));
                    r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                    word(call, r[5].uw[0]) = r[3].uw[0];
                    word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                    if (sd(r[4].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad508))
                        return;
                }
                r[2].ud[0] = sx((r[22].uw[0] + r[20].uw[0]) + 0x1de0);
                r[7].ud[0] = sx(r[20].uw[0] + 0xc30);
                r[5].ud[0] = 4;
                r[6] = r[2];
                for (;;)
                {
                L1ad540:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad540))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0xc50);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1e00);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1ad574:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad574))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = DC_FIELD(CShotEffect, chara.motionOverride, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = DC_FIELD(CShotEffect, chara.motionFlags, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = DC_FIELD(CShotEffect, chara.motionNo, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.wordC6C, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, wordC6C, call.ram, r[4].uw[0] + 0x1e2c) = f[0];
                DC_MEMBER(CCharacter, motionState, call.ram, r[4].uw[0] + 0x1e30) = DC_FIELD(CShotEffect, chara.motionState, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.cloths, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, cloths, call.ram, r[4].uw[0] + 0x1e34) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xc88);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1e38);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1ad5d8:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad5d8))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, clothWind, call.ram, r[4].uw[0] + 0x1e58) = DC_FIELD(CShotEffect, chara.clothWind, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, lightDim, call.ram, r[4].uw[0] + 0x1e5c) = DC_FIELD(CShotEffect, chara.lightDim, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.tintTarget, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, tintTarget, call.ram, r[4].uw[0] + 0x1e60) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xcc0);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1e70);
                r[5].ud[0] = 4;
                for (;;)
                {
                L1ad624:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad624))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.tint[1], call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.tint[2], call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.tint[3], call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, tint[0], call.ram, r[3].uw[0] + 0x1e90) = DC_FIELD(CShotEffect, chara.tint[0], call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, tint[1], call.ram, r[3].uw[0] + 0x1e94) = f[2];
                DC_MEMBER(CCharacter, tint[2], call.ram, r[3].uw[0] + 0x1e98) = f[1];
                DC_MEMBER(CCharacter, tint[3], call.ram, r[3].uw[0] + 0x1e9c) = f[0];
                f[2] = DC_FIELD(CShotEffect, chara.ambientAddG, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.ambientAddB, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.ambientAlpha, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, ambientAddR, call.ram, r[3].uw[0] + 0x1ea0) = DC_FIELD(CShotEffect, chara.ambientAddR, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, ambientAddG, call.ram, r[3].uw[0] + 0x1ea4) = f[2];
                DC_MEMBER(CCharacter, ambientAddB, call.ram, r[3].uw[0] + 0x1ea8) = f[1];
                DC_MEMBER(CCharacter, ambientAlpha, call.ram, r[3].uw[0] + 0x1eac) = f[0];
                f[3] = DC_FIELD(CShotEffect, chara.lightScale, call.ram, r[20].uw[0]);
                f[2] = DC_FIELD(CShotEffect, chara.wordCF4, call.ram, r[20].uw[0]);
                f[1] = DC_FIELD(CShotEffect, chara.wordCF8, call.ram, r[20].uw[0]);
                f[0] = DC_FIELD(CShotEffect, chara.lightScaleMin, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, lightScale, call.ram, r[3].uw[0] + 0x1eb0) = f[3];
                DC_MEMBER(CCharacter, wordCF4, call.ram, r[3].uw[0] + 0x1eb4) = f[2];
                DC_MEMBER(CCharacter, wordCF8, call.ram, r[3].uw[0] + 0x1eb8) = f[1];
                DC_MEMBER(CCharacter, lightScaleMin, call.ram, r[3].uw[0] + 0x1ebc) = f[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xd10);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1ec0);
                r[5].ud[0] = 0xc;
                for (;;)
                {
                L1ad6b8:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad6b8))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0xd70);
                r[6].ud[0] = sx(r[3].uw[0] + 0x1f20);
                r[5].ud[0] = 0xf;
                for (;;)
                {
                L1ad6ec:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad6ec))
                        return;
                }
                r[4].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundId, call.ram, r[4].uw[0] + 0x1f98) = DC_FIELD(CShotEffect, chara.footSoundId, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundOn, call.ram, r[4].uw[0] + 0x1f9c) = DC_FIELD(CShotEffect, chara.footSoundOn, call.ram, r[20].uw[0]);
                DC_MEMBER(CCharacter, footSoundWait, call.ram, r[4].uw[0] + 0x1fa0) = DC_FIELD(CShotEffect, chara.footSoundWait, call.ram, r[20].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.eventsOn, call.ram, r[20].uw[0]));
                DC_MEMBER(CCharacter, eventsOn, call.ram, r[4].uw[0] + 0x1fa4) = r[3].uw[0];
                r[7].ud[0] = sx(r[20].uw[0] + 0xdf8);
                r[6].ud[0] = sx(r[4].uw[0] + 0x1fa8);
                r[5].ud[0] = 0x50;
                for (;;)
                {
                L1ad740:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad740))
                        return;
                }
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                r[7].ud[0] = sx(r[20].uw[0] + 0x1078);
                r[6].ud[0] = sx(r[3].uw[0] + 0x2228);
                r[5].ud[0] = 0x28;
                for (;;)
                {
                L1ad774:
                    r[4].ud[0] = sx(word(call, r[7].uw[0]));
                    r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                    r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                    r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                    word(call, r[6].uw[0]) = r[4].uw[0];
                    word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                    r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                    if (sd(r[5].ud[0]) <= 0)
                        break;
                    if (call.checkpoint(32, 0x1ad774))
                        return;
                }
                r[3].ud[0] = sx(r[23].uw[0] + 0x14a0);
                DC_ELEMENT(CCharacter, motionTypes, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[20].uw[0]));
                r[5] = r[18];
                if (call.callGuest(8, 0x127610, 0x1ad7b0)) // CopyFrameVu1
                    return;
            L1ad7b0:
                DC_MEMBER(CCharacter, rootFrame, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            L1ad7b8:
                r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1ad338))
                    return;
            }
            DC_FIELD(CShotEffect, shotData, call.ram, r[20].uw[0]) = r[19].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[20].uw[0]));
            r[2] = {};
            r[3].ud[0] = 1;
            if (r[4].ud[0] != 0) r[2].ud[0] = r[3].ud[0];
        }
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1ad260, 0x1ad2d0, 0x1ad2f0, 0x1ad320, 0x1ad354, 0x1ad3c0, 0x1ad404, 0x1ad438, 0x1ad46c, 0x1ad4a0,
               0x1ad4d4, 0x1ad508, 0x1ad540, 0x1ad574, 0x1ad5d8, 0x1ad624, 0x1ad6b8, 0x1ad6ec, 0x1ad740, 0x1ad774,
               0x1ad7b0, 0x1ad338);

    // CSHOT_EFFECT::ReEntry(BT_SHOT_EFFECT *, CDataAlloc2<1> *): it calls CObject::__as, CopyFrameVu1.
    DC_ROUTINE(0x1ad810, "ReEntry__12CSHOT_EFFECTFP14BT_SHOT_EFFECTP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ad868: goto L1ad868;
        case 0x1ad8d4: goto L1ad8d4;
        case 0x1ad918: goto L1ad918;
        case 0x1ad94c: goto L1ad94c;
        case 0x1ad980: goto L1ad980;
        case 0x1ad9b4: goto L1ad9b4;
        case 0x1ad9e8: goto L1ad9e8;
        case 0x1ada1c: goto L1ada1c;
        case 0x1ada54: goto L1ada54;
        case 0x1ada88: goto L1ada88;
        case 0x1adaec: goto L1adaec;
        case 0x1adb38: goto L1adb38;
        case 0x1adbcc: goto L1adbcc;
        case 0x1adc00: goto L1adc00;
        case 0x1adc54: goto L1adc54;
        case 0x1adc88: goto L1adc88;
        case 0x1adcc4: goto L1adcc4;
        case 0x1ad84c: goto L1ad84c;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[16] = {};
        goto L1adccc;
        for (;;)
        {
        L1ad84c:
            r[2].ud[0] = 0x11b0;
            r[17].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[18].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
            r[4].ud[0] = sx(r[18].uw[0] + 0x11c0);
            r[5].ud[0] = sx(r[22].uw[0] + 0x10);
            if (call.callGuest(8, 0x1431e0, 0x1ad868)) // CObject::__as
                return;
        L1ad868:
            r[3] = r[18];
            DC_MEMBER(CCharacter, bodyRadius, call.ram, r[3].uw[0] + 0x1270) = DC_FIELD(CShotEffect, chara.bodyRadius, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, shopTalkScale, call.ram, r[3].uw[0] + 0x1274) = DC_FIELD(CShotEffect, chara.shopTalkScale, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, bodySizeC, call.ram, r[3].uw[0] + 0x1278) = DC_FIELD(CShotEffect, chara.bodySizeC, call.ram, r[22].uw[0]);
            r[19].ud[0] = sx(r[3].uw[0] + 0x127c);
            DC_MEMBER(CCharacter, rootFrame, call.ram, r[3].uw[0] + 0x127c) = DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, partFrame, call.ram, r[3].uw[0] + 0x1280) = DC_FIELD(CShotEffect, chara.partFrame, call.ram, r[22].uw[0]);
            f[3] = DC_FIELD(CShotEffect, chara.texName0, call.ram, r[22].uw[0]);
            f[2] = DC_FIELD(CShotEffect, chara.texName1, call.ram, r[22].uw[0]);
            f[1] = DC_FIELD(CShotEffect, chara.texName2, call.ram, r[22].uw[0]);
            f[0] = DC_FIELD(CShotEffect, chara.texName3, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, texName0, call.ram, r[3].uw[0] + 0x1284) = f[3];
            DC_MEMBER(CCharacter, texName1, call.ram, r[3].uw[0] + 0x1288) = f[2];
            DC_MEMBER(CCharacter, texName2, call.ram, r[3].uw[0] + 0x128c) = f[1];
            DC_MEMBER(CCharacter, texName3, call.ram, r[3].uw[0] + 0x1290) = f[0];
            DC_MEMBER(CCharacter, infoCopy, call.ram, r[3].uw[0] + 0x1294) = DC_FIELD(CShotEffect, chara.infoCopy, call.ram, r[22].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.infoSize, call.ram, r[22].uw[0]));
            DC_MEMBER(CCharacter, infoSize, call.ram, r[3].uw[0] + 0x1298) = r[2].uw[0];
            r[6].ud[0] = sx(r[22].uw[0] + 0xec);
            r[5].ud[0] = sx(r[3].uw[0] + 0x129c);
            r[4].ud[0] = 0x3e;
            for (;;)
            {
            L1ad8d4:
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                word(call, r[5].uw[0]) = r[3].uw[0];
                word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ad8d4))
                    return;
            }
            r[3].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            DC_MEMBER(CCharacter, frameData, call.ram, r[3].uw[0] + 0x148c) = DC_FIELD(CShotEffect, chara.frameData, call.ram, r[22].uw[0]);
            r[2].ud[0] = sx(DC_FIELD(CShotEffect, chara.shadowFrameData, call.ram, r[22].uw[0]));
            DC_MEMBER(CCharacter, shadowFrameData, call.ram, r[3].uw[0] + 0x1490) = r[2].uw[0];
            r[6].ud[0] = sx(r[22].uw[0] + 0x2f0);
            r[5].ud[0] = sx(r[3].uw[0] + 0x14a0);
            r[4].ud[0] = 4;
            for (;;)
            {
            L1ad918:
                lq(call.ram, r[6].uw[0], &r[3]);
                lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                sq(call.ram, r[5].uw[0], &r[3]);
                sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ad918))
                    return;
            }
            r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[22].uw[0] + 0x370);
            r[5].ud[0] = sx(r[2].uw[0] + 0x1520);
            r[4].ud[0] = 4;
            for (;;)
            {
            L1ad94c:
                lq(call.ram, r[6].uw[0], &r[3]);
                lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                sq(call.ram, r[5].uw[0], &r[3]);
                sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ad94c))
                    return;
            }
            r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[22].uw[0] + 0x3f0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x15a0);
            r[4].ud[0] = 4;
            for (;;)
            {
            L1ad980:
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                word(call, r[5].uw[0]) = r[3].uw[0];
                word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ad980))
                    return;
            }
            r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[22].uw[0] + 0x410);
            r[5].ud[0] = sx(r[2].uw[0] + 0x15c0);
            r[4].ud[0] = 4;
            for (;;)
            {
            L1ad9b4:
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                word(call, r[5].uw[0]) = r[3].uw[0];
                word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ad9b4))
                    return;
            }
            r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[22].uw[0] + 0x430);
            r[5].ud[0] = sx(r[2].uw[0] + 0x15e0);
            r[4].ud[0] = 0x80;
            for (;;)
            {
            L1ad9e8:
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                word(call, r[5].uw[0]) = r[3].uw[0];
                word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ad9e8))
                    return;
            }
            r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[22].uw[0] + 0x830);
            r[5].ud[0] = sx(r[2].uw[0] + 0x19e0);
            r[4].ud[0] = 0x80;
            for (;;)
            {
            L1ada1c:
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                word(call, r[5].uw[0]) = r[3].uw[0];
                word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 0x8);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ada1c))
                    return;
            }
            r[2].ud[0] = sx((r[17].uw[0] + r[22].uw[0]) + 0x1de0);
            r[7].ud[0] = sx(r[22].uw[0] + 0xc30);
            r[5].ud[0] = 4;
            r[6] = r[2];
            for (;;)
            {
            L1ada54:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ada54))
                    return;
            }
            r[3].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[7].ud[0] = sx(r[22].uw[0] + 0xc50);
            r[6].ud[0] = sx(r[3].uw[0] + 0x1e00);
            r[5].ud[0] = 4;
            for (;;)
            {
            L1ada88:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1ada88))
                    return;
            }
            r[4].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            DC_MEMBER(CCharacter, motionOverride, call.ram, r[4].uw[0] + 0x1e20) = DC_FIELD(CShotEffect, chara.motionOverride, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, motionFlags, call.ram, r[4].uw[0] + 0x1e24) = DC_FIELD(CShotEffect, chara.motionFlags, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0] + 0x1e28) = DC_FIELD(CShotEffect, chara.motionNo, call.ram, r[22].uw[0]);
            f[0] = DC_FIELD(CShotEffect, chara.wordC6C, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, wordC6C, call.ram, r[4].uw[0] + 0x1e2c) = f[0];
            DC_MEMBER(CCharacter, motionState, call.ram, r[4].uw[0] + 0x1e30) = DC_FIELD(CShotEffect, chara.motionState, call.ram, r[22].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.cloths, call.ram, r[22].uw[0]));
            DC_MEMBER(CCharacter, cloths, call.ram, r[4].uw[0] + 0x1e34) = r[3].uw[0];
            r[7].ud[0] = sx(r[22].uw[0] + 0xc88);
            r[6].ud[0] = sx(r[4].uw[0] + 0x1e38);
            r[5].ud[0] = 4;
            for (;;)
            {
            L1adaec:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1adaec))
                    return;
            }
            r[4].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            DC_MEMBER(CCharacter, clothWind, call.ram, r[4].uw[0] + 0x1e58) = DC_FIELD(CShotEffect, chara.clothWind, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, lightDim, call.ram, r[4].uw[0] + 0x1e5c) = DC_FIELD(CShotEffect, chara.lightDim, call.ram, r[22].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.tintTarget, call.ram, r[22].uw[0]));
            DC_MEMBER(CCharacter, tintTarget, call.ram, r[4].uw[0] + 0x1e60) = r[3].uw[0];
            r[7].ud[0] = sx(r[22].uw[0] + 0xcc0);
            r[6].ud[0] = sx(r[4].uw[0] + 0x1e70);
            r[5].ud[0] = 4;
            for (;;)
            {
            L1adb38:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1adb38))
                    return;
            }
            r[3].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            f[2] = DC_FIELD(CShotEffect, chara.tint[1], call.ram, r[22].uw[0]);
            f[1] = DC_FIELD(CShotEffect, chara.tint[2], call.ram, r[22].uw[0]);
            f[0] = DC_FIELD(CShotEffect, chara.tint[3], call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, tint[0], call.ram, r[3].uw[0] + 0x1e90) = DC_FIELD(CShotEffect, chara.tint[0], call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, tint[1], call.ram, r[3].uw[0] + 0x1e94) = f[2];
            DC_MEMBER(CCharacter, tint[2], call.ram, r[3].uw[0] + 0x1e98) = f[1];
            DC_MEMBER(CCharacter, tint[3], call.ram, r[3].uw[0] + 0x1e9c) = f[0];
            f[2] = DC_FIELD(CShotEffect, chara.ambientAddG, call.ram, r[22].uw[0]);
            f[1] = DC_FIELD(CShotEffect, chara.ambientAddB, call.ram, r[22].uw[0]);
            f[0] = DC_FIELD(CShotEffect, chara.ambientAlpha, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, ambientAddR, call.ram, r[3].uw[0] + 0x1ea0) = DC_FIELD(CShotEffect, chara.ambientAddR, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, ambientAddG, call.ram, r[3].uw[0] + 0x1ea4) = f[2];
            DC_MEMBER(CCharacter, ambientAddB, call.ram, r[3].uw[0] + 0x1ea8) = f[1];
            DC_MEMBER(CCharacter, ambientAlpha, call.ram, r[3].uw[0] + 0x1eac) = f[0];
            f[3] = DC_FIELD(CShotEffect, chara.lightScale, call.ram, r[22].uw[0]);
            f[2] = DC_FIELD(CShotEffect, chara.wordCF4, call.ram, r[22].uw[0]);
            f[1] = DC_FIELD(CShotEffect, chara.wordCF8, call.ram, r[22].uw[0]);
            f[0] = DC_FIELD(CShotEffect, chara.lightScaleMin, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, lightScale, call.ram, r[3].uw[0] + 0x1eb0) = f[3];
            DC_MEMBER(CCharacter, wordCF4, call.ram, r[3].uw[0] + 0x1eb4) = f[2];
            DC_MEMBER(CCharacter, wordCF8, call.ram, r[3].uw[0] + 0x1eb8) = f[1];
            DC_MEMBER(CCharacter, lightScaleMin, call.ram, r[3].uw[0] + 0x1ebc) = f[0];
            r[7].ud[0] = sx(r[22].uw[0] + 0xd10);
            r[6].ud[0] = sx(r[3].uw[0] + 0x1ec0);
            r[5].ud[0] = 0xc;
            for (;;)
            {
            L1adbcc:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1adbcc))
                    return;
            }
            r[3].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[7].ud[0] = sx(r[22].uw[0] + 0xd70);
            r[6].ud[0] = sx(r[3].uw[0] + 0x1f20);
            r[5].ud[0] = 0xf;
            for (;;)
            {
            L1adc00:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1adc00))
                    return;
            }
            r[4].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            DC_MEMBER(CCharacter, footSoundId, call.ram, r[4].uw[0] + 0x1f98) = DC_FIELD(CShotEffect, chara.footSoundId, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, footSoundOn, call.ram, r[4].uw[0] + 0x1f9c) = DC_FIELD(CShotEffect, chara.footSoundOn, call.ram, r[22].uw[0]);
            DC_MEMBER(CCharacter, footSoundWait, call.ram, r[4].uw[0] + 0x1fa0) = DC_FIELD(CShotEffect, chara.footSoundWait, call.ram, r[22].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(CShotEffect, chara.eventsOn, call.ram, r[22].uw[0]));
            DC_MEMBER(CCharacter, eventsOn, call.ram, r[4].uw[0] + 0x1fa4) = r[3].uw[0];
            r[7].ud[0] = sx(r[22].uw[0] + 0xdf8);
            r[6].ud[0] = sx(r[4].uw[0] + 0x1fa8);
            r[5].ud[0] = 0x50;
            for (;;)
            {
            L1adc54:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1adc54))
                    return;
            }
            r[3].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[7].ud[0] = sx(r[22].uw[0] + 0x1078);
            r[6].ud[0] = sx(r[3].uw[0] + 0x2228);
            r[5].ud[0] = 0x28;
            for (;;)
            {
            L1adc88:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1adc88))
                    return;
            }
            r[3].ud[0] = sx(r[18].uw[0] + 0x14a0);
            DC_ELEMENT(CCharacter, motionTypes, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CShotEffect, chara.rootFrame, call.ram, r[22].uw[0]));
            r[5] = r[20];
            if (call.callGuest(8, 0x127610, 0x1adcc4)) // CopyFrameVu1
                return;
        L1adcc4:
            DC_MEMBER(CCharacter, rootFrame, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1adccc:
            r[1].ud[0] = sx(r[22].uw[0] + 0x10000u);
            r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(CShotEffect, partCount, call.ram, r[1].uw[0] - 0x5eb4))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ad84c))
                return;
        }
        DC_FIELD(CShotEffect, shotData, call.ram, r[22].uw[0]) = r[21].uw[0];
        r[2].ud[0] = 1;
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1ad810, 0x1ad868, 0x1ad8d4, 0x1ad918, 0x1ad94c, 0x1ad980, 0x1ad9b4, 0x1ad9e8, 0x1ada1c, 0x1ada54,
               0x1ada88, 0x1adaec, 0x1adb38, 0x1adbcc, 0x1adc00, 0x1adc54, 0x1adc88, 0x1adcc4, 0x1ad84c);

    // CSHOT_EFFECT_PACK::Entry(BT_SHOT_EFFECT *, unsigned int *, int, CDataAlloc2<1> *, int): it calls
    // CSHOT_EFFECT::Entry.
    // It waits (the loading screen): DC_WAITS.
    DC_ROUTINE(0x1ae4c0, "Entry__17CSHOT_EFFECT_PACKFP14BT_SHOT_EFFECTPUiiP14CDataAlloc2<1>i", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1ae508: goto L1ae508;
        case 0x1ae56c: goto L1ae56c;
        case 0x1ae544: goto L1ae544;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[2] = {};
        goto L1ae52c;
    L1ae508:
        r[3].ud[0] = 0xa160;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[22].uw[0] + r[3].uw[0]));
        if (r[3].ud[0] == r[21].ud[0])
        {
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L1ae52c:
            r[3].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ae508))
                    return;
                goto L1ae508;
            }
            r[16] = {};
            goto L1ae584;
            for (;;)
            {
            L1ae544:
                r[2].ud[0] = 0xa160;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[4].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[5] = r[21];
                r[6] = r[20];
                r[7] = r[19];
                r[8] = r[18];
                r[9] = r[17];
                if (call.callGuest(8, 0x1acc70, 0x1ae56c)) // CSHOT_E::Entry
                    return;
            L1ae56c:
                if (r[2].ud[0] != 0)
                {
                    r[2] = r[16];
                    goto L1ae594;
                }
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1ae584:
                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1ae544))
                    return;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
    L1ae594:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1ae4c0, 0x1ae508, 0x1ae56c, 0x1ae544);
    DC_WAITS(0x1ae4c0);
}
