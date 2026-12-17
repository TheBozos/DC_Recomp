// The fire bar shot (CSHOT_FIREBAR::Step, a weapon's effect in the dungeon): each of its 24 flames moves, shrinks
// by 4 a frame and turns, every 30th frame a hit set where it is (the battle's collision list, with the weapon's
// element), and dies at 32 or less. The 30-frame cycle and its first-call byte left guest RAM for the native world
// (world.h: fireBar...). The other shots (CSHOT::step, CSHOT_EFFECT::Step, CSHOT_MACHINGUN::Step) set their hits in the
// floor's collision data (world.h: dunCollision).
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
            r[3].ud[0] = sx(word(call, r[list].uw[0] + 0x3d80));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(r[2].uw[0] + r[list].uw[0]);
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
        r[3].ud[0] = sx(w.fireBarFrame + 1);
        w.fireBarFrame = r[3].uw[0];
        r[3].ud[0] = sx(w.fireBarFrame);
        r[3].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
        if (r[3].ud[0] == 0)
            w.fireBarFrame = 0;
        r[16] = {};
        goto test;
    flame:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[6].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[19].ud[0] = sx(r[6].uw[0] + 0xc00);
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0xc00));
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[3].ud[0] || r[4].ud[0] != 0)
            goto next;
        r[18].ud[0] = sx(r[6].uw[0] + 0x900);
        f[0] = word(call, r[6].uw[0] + 0x900);
        r[3].ud[0] = 0x40800000;
        f[12] = 0x40800000; // 4
        f[0] = bozo::fsub(call.ctx, f[0], f[12]);
        word(call, r[6].uw[0] + 0x900) = f[0];
        f[1] = word(call, r[6].uw[0] + 0x800);
        f[0] = gpWord(call, -0x7a3c);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[6].uw[0] + 0x800) = f[0];
        r[3].ud[0] = sx(w.fireBarFrame);
        if (r[3].ud[0] != 0)
            goto move;
        r[2].ud[0] = 0x3f800000;
        f[13] = 0x3f800000; // 1
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(world().dunCollision);
        r[6].ud[0] = sx(word(call, r[6].uw[0] + 0xa00));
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
        word(call, r[2].uw[0] + 0x58) = 5;
        r[4].ud[0] = 6;
        entry(5);
        word(call, r[2].uw[0] + 0x60) = 6;
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0xee}));
        r[5].ud[0] = sx(world().dunCollision);
        entry(5);
        word(call, r[2].uw[0] + 0x6c) = r[4].uw[0];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[5].ud[0] = sx(world().dunCollision);
        entry(5);
        word(call, r[2].uw[0] + 0x64) = r[4].uw[0];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x16}));
        r[17].ud[0] = sx(world().dunCollision);
        if (call.callGuest(8, 0x1b69f0, 0x1af12c)) // GetWeaponElementAttr
            return;
    element:
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0x50) = r[2].uw[0];
    move:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        for (uint32_t i = 0; i < 12; i += 4)
        {
            f[1] = word(call, r[3].uw[0] + 0x400 + i);
            f[0] = word(call, r[3].uw[0] + i);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[3].uw[0] + i) = f[0];
        }
        f[1] = word(call, r[18].uw[0]);
        r[3].ud[0] = 0x42000000;
        f[0] = 0x42000000; // 32
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (bozo::ps2f::le(f[1], f[0]))
        {
            r[3].ud[0] = sx(0xffffffff);
            word(call, r[19].uw[0]) = 0xffffffff;
        }
    next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    test:
        r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1af004))
                return;
            goto flame;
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
    L1abd40:
        r[20].ud[0] = sx(r[18].uw[0] << 2);
        r[4].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
        r[16].ud[0] = sx(r[4].uw[0] + 0x3d0);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x3d0));
        if (r[3].ud[0] == 0)
            goto L1abedc;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x280));
        if (r[3].ud[0] != 0)
            goto L1abebc;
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
        if (r[2].ud[0] != 0)
            goto L1abdd4;
        r[3].ud[0] = sx(r[19].uw[0] + r[17].uw[0]);
        f[1] = word(call, r[3].uw[0] + 0x1c0);
        f[0] = word(call, r[3].uw[0] + 0x40);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x40) = f[0];
        f[1] = word(call, r[3].uw[0] + 0x1c4);
        f[0] = word(call, r[3].uw[0] + 0x44);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x44) = f[0];
        f[1] = word(call, r[3].uw[0] + 0x1c8);
        f[0] = word(call, r[3].uw[0] + 0x48);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x48) = f[0];
        goto L1abebc;
    L1abdd4:
        r[2].ud[0] = 0x40400000;
        f[12] = r[2].uw[0];
        f[13] = 0;
        r[2].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(w.dunCollision);
        r[5] = r[21];
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x2e0));
        r[7].ud[0] = 1;
        r[8].ud[0] = 2;
        r[9] = r[8];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x1abe0c)) // CCollisionData::Set
            return;
    L1abe0c:
        r[5].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = 1;
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x3d80));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x58) = r[4].uw[0];
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x3d80));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0] + 0x60) = 0;
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x16)));
        r[19].ud[0] = sx(w.dunCollision);
        if (call.callGuest(8, 0x1b69f0, 0x1abe58)) // GetWeaponElementAttr
            return;
    L1abe58:
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x50) = r[2].uw[0];
        r[3].ud[0] = sx(world().nowWeaponHave);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xee)));
        r[6].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0] + 0x6c) = r[5].uw[0];
        r[3].ud[0] = sx(world().nowWeaponHave);
        r[5].ud[0] = sx(r[3].uw[0] + 0x1c);
        r[6].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0] + 0x64) = r[5].uw[0];
        word(call, r[16].uw[0]) = 0;
    L1abebc:
        r[4].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x2b0));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        word(call, r[4].uw[0] + 0x2b0) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x2b0));
        if (sd(r[3].ud[0]) > 0)
            goto L1abedc;
        word(call, r[16].uw[0]) = 0;
    L1abedc:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1abee0:
        r[3].ud[0] = sd(r[18].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1abd40))
                return;
            goto L1abd40;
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
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[16] = {};
        goto L1acaec;
    L1ac1c0:
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        word(call, call.sp() + 0xe0) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0xe0));
        r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[18].ud[0] = sx(r[4].uw[0] + 0x2008);
        r[18].ud[0] = sx(r[18].uw[0] + 0x7ff8);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[18].uw[0])));
        if (r[3].ud[0] == 0)
            goto L1acae8;
        r[17].ud[0] = sx(r[4].uw[0] + 0x1ff8);
        r[17].ud[0] = sx(r[17].uw[0] + 0x7ff8);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[4].ud[0] = sx(r[7].uw[0] << 1);
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4c)));
        r[3].ud[0] = 0x11b0;
        r[30].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[30].uw[0] + r[21].uw[0]);
        r[23].ud[0] = sx(r[3].uw[0] + 0x14b0);
        f[1] = word(call, r[3].uw[0] + 0x14b0);
        r[4].ud[0] = sx(r[3].uw[0] + 0x1504);
        word(call, call.sp() + 0xf0) = r[4].uw[0];
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x1504));
        r[4].ud[0] = sx(r[5].uw[0] << 4);
        r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
        f[0] = word(call, r[4].uw[0] + 0x4);
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[20].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x5f50));
        r[6].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[6].ud[0])
            goto L1ac2c4;
        r[1].ud[0] = sd(r[7].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1acae8;
        r[4].ud[0] = 0x3f800000;
        f[0] = r[4].uw[0];
        f[0] = bozo::fsub(call.ctx, f[20], f[0]);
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
        r[4].ud[0] = sx(r[7].uw[0] + 0x1);
        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x4c)));
        word(call, r[3].uw[0] + 0x1e28) = r[4].uw[0];
        r[4].ud[0] = 4;
        word(call, r[3].uw[0] + 0x1e24) = r[4].uw[0];
        r[4].ud[0] = 0xffffffffbf800000ull;
        word(call, r[3].uw[0] + 0x1e20) = r[4].uw[0];
        goto L1acae8;
    L1ac2c4:
        if (r[7].ud[0] != 0)
            goto L1ac370;
        r[4].ud[0] = 0x3f800000;
        f[0] = r[4].uw[0];
        f[0] = bozo::fsub(call.ctx, f[20], f[0]);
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
        r[4].ud[0] = sx(r[7].uw[0] + 0x1);
        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x4c)));
        if (r[4].ud[0] != r[6].ud[0])
            goto L1ac32c;
        half(call, r[18].uw[0]) = static_cast<uint16_t>(0);
        goto L1acae8;
    L1ac32c:
        r[4].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[23].uw[0]) = f[0];
        r[4].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4c)));
        word(call, r[3].uw[0] + 0x1e28) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, r[3].uw[0] + 0x1e24) = r[2].uw[0];
        r[2].ud[0] = 0xffffffffbf800000ull;
        word(call, r[3].uw[0] + 0x1e20) = r[2].uw[0];
    L1ac370:
        r[2].ud[0] = sx(r[21].uw[0] + r[30].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] + 0x11c0);
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[25].ud[0] = sx(word(call, r[2].uw[0] + 0x1260));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1ac390))
            return;
    L1ac390:
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1ac3a8))
            return;
    L1ac3a8:
        word(call, call.sp() + 0xbc) = 0;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[1].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ac3f4;
        r[7].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[6].ud[0] = sx(r[3].uw[0] + 0x1f48);
        r[6].ud[0] = sx(r[6].uw[0] + 0x7ff8);
        r[7].ud[0] = sx(word(call, r[7].uw[0] + 0x48));
        f[12] = word(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x1ab740, 0x1ac3f0)) // checkCollision
            return;
    L1ac3f0:
        word(call, call.sp() + 0xbc) = r[2].uw[0];
    L1ac3f4:
        r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + 0x20f8);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        if (sd(r[3].ud[0]) <= 0)
            goto L1ac414;
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        word(call, r[5].uw[0]) = r[3].uw[0];
    L1ac414:
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        f[12] = word(call, r[4].uw[0] + 0x28);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1ac718;
        }
        r[4].ud[0] = sx(word(call, r[5].uw[0]));
        if (r[4].ud[0] == 0)
            goto L1ac718;
        r[4].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x2148);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        word(call, call.sp() + 0x100) = r[4].uw[0];
        r[4].ud[0] = sx(word(call, call.sp() + 0x100));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (sd(r[4].ud[0]) > 0)
            goto L1ac70c;
        r[6].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(w.dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x5ff0));
        r[7].ud[0] = 2;
        r[8].ud[0] = sx(word(call, r[3].uw[0] + 0x48));
        r[9].ud[0] = sx(word(call, r[3].uw[0] + 0x44));
        r[10].ud[0] = sx(word(call, r[3].uw[0] + 0x40));
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x1ac4a8)) // CCollisionData::Set
            return;
    L1ac4a8:
        r[22] = r[2];
        r[3].ud[0] = sx(0xffffffff);
        if (r[22].ud[0] == r[3].ud[0])
            goto L1ac718;
        r[4].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x5f90));
        r[3].ud[0] = sx(word(call, call.sp() + 0xe0));
        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x5fb0)));
        r[6].ud[0] = sx(w.dunCollision);
        r[8].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[7].ud[0] = sx(r[8].uw[0] << 2);
        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] << 5);
        r[7].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        word(call, r[7].uw[0] + 0x58) = r[9].uw[0];
        r[8].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[7].ud[0] = sx(r[8].uw[0] << 2);
        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] << 5);
        r[6].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        word(call, r[6].uw[0] + 0x60) = r[5].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x5fd0));
        r[8].ud[0] = sx(w.dunCollision);
        r[6].ud[0] = sx(word(call, r[8].uw[0] + 0x3d80));
        r[5].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 5);
        r[5].ud[0] = sx(r[5].uw[0] + r[8].uw[0]);
        word(call, r[5].uw[0] + 0x6c) = r[7].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x5f70));
        r[8].ud[0] = sx(w.dunCollision);
        r[6].ud[0] = sx(word(call, r[8].uw[0] + 0x3d80));
        r[5].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 5);
        r[5].ud[0] = sx(r[5].uw[0] + r[8].uw[0]);
        word(call, r[5].uw[0] + 0x64) = r[7].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x5fa0)));
        r[7].ud[0] = sx(w.dunCollision);
        r[5].ud[0] = sx(word(call, r[7].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        word(call, r[3].uw[0] + 0x5c) = r[6].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x5ef0));
        r[6].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0] + 0x68) = r[5].uw[0];
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x44));
        r[3].ud[0] = 3;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1ac6ec;
        r[2].ud[0] = 0x3f800000;
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[5].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x60b4) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0x18);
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
        f[1] = word(call, call.sp() + 0x130);
        f[0] = word(call, call.sp() + 0x120);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x140) = f[0];
        word(call, call.sp() + 0x144) = 0;
        f[1] = word(call, call.sp() + 0x138);
        f[0] = word(call, call.sp() + 0x128);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x148) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x14c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x140);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1ac658)) // sceVu0Normalize
            return;
    L1ac658:
        r[2].ud[0] = sx(w.dunCollision);
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x121648, 0x1ac670)) // sceVu0Normalize
            return;
    L1ac670:
        r[2].ud[0] = sx(r[22].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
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
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1f48);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        if (call.callGuest(8, 0x121648, 0x1ac6c0)) // sceVu0Normalize
            return;
    L1ac6c0:
        r[2].ud[0] = sx(r[22].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(r[3].uw[0] + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x160);
        if (call.callGuest(8, 0x122118, 0x1ac6ec)) // sceVu0ScaleVectorXYZ
            return;
    L1ac6ec:
        r[3].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[1].uw[0] - 0x5ec8)));
        r[3].ud[0] = sx(word(call, call.sp() + 0x100));
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
        goto L1ac718;
    L1ac70c:
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        r[3].ud[0] = sx(word(call, call.sp() + 0x100));
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
    L1ac718:
        r[3].ud[0] = sx(word(call, call.sp() + 0xbc));
        if (r[3].ud[0] != 0)
            goto L1ac910;
        r[22].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[22].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x60c0);
        f[0] = word(call, call.sp() + 0x120);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x120) = f[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x60bc);
        f[0] = word(call, call.sp() + 0x124);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x124) = f[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x60b8);
        f[0] = word(call, call.sp() + 0x128);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x128) = f[0];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x1ac78c))
            return;
    L1ac78c:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1aca60;
        r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x1fd8);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[6].ud[0])
            goto L1aca60;
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        word(call, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[3].ud[0] != r[6].ud[0])
            goto L1aca60;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] + 0x2);
        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4c)));
        if (r[3].ud[0] != r[6].ud[0])
            goto L1ac834;
        half(call, r[18].uw[0]) = static_cast<uint16_t>(0);
        r[7].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x54)));
        r[3].ud[0] = 0x64;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1ac814;
        goto L1acae8;
    L1ac814:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(word(call, r[7].uw[0] + 0x48));
        r[6].ud[0] = sx(word(call, r[7].uw[0] + 0x5c));
        f[12] = word(call, r[7].uw[0] + 0x58);
        if (call.callGuest(8, 0x1d5940, 0x1ac82c)) // SetBombEffect
            return;
    L1ac82c:
        goto L1acae8;
    L1ac834:
        if (r[4].ud[0] == r[6].ud[0])
            goto L1aca60;
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[23].uw[0]) = f[0];
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4c)));
        r[3].ud[0] = sx(r[30].uw[0] + r[21].uw[0]);
        word(call, r[3].uw[0] + 0x1e28) = r[2].uw[0];
        r[2].ud[0] = 6;
        word(call, r[3].uw[0] + 0x1e24) = r[2].uw[0];
        r[2].ud[0] = 0xffffffffbf800000ull;
        word(call, r[3].uw[0] + 0x1e20) = r[2].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + r[22].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] + 0x1f48);
        r[19].ud[0] = sx(r[19].uw[0] + 0x7ff8);
        r[4] = r[19];
        r[5] = r[19];
        if (call.callGuest(8, 0x121648, 0x1ac8a0)) // sceVu0Normalize
            return;
    L1ac8a0:
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[19];
        r[5] = r[19];
        f[12] = word(call, r[2].uw[0] + 0x18);
        if (call.callGuest(8, 0x122118, 0x1ac8c4)) // sceVu0ScaleVectorXYZ
            return;
    L1ac8c4:
        r[4].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x60));
        r[5].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[5].ud[0])
            goto L1aca60;
        r[3].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[1].uw[0] - 0x5ed0)));
        if (r[3].ud[0] != 0)
            goto L1aca60;
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1ac908)) // SndSePlay
            return;
    L1ac908:
        goto L1aca60;
    L1ac910:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1aca60;
        r[3].ud[0] = sx(r[4].uw[0] + 0x1);
        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4c)));
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != r[3].ud[0])
            goto L1ac988;
        half(call, r[18].uw[0]) = static_cast<uint16_t>(0);
        r[7].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x54)));
        r[3].ud[0] = 0x64;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1ac968;
        goto L1acae8;
    L1ac968:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(word(call, r[7].uw[0] + 0x48));
        r[6].ud[0] = sx(word(call, r[7].uw[0] + 0x5c));
        f[12] = word(call, r[7].uw[0] + 0x58);
        if (call.callGuest(8, 0x1d5940, 0x1ac980)) // SetBombEffect
            return;
    L1ac980:
        goto L1acae8;
    L1ac988:
        if (r[4].ud[0] == r[3].ud[0])
            goto L1aca60;
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[23].uw[0]) = f[0];
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4c)));
        r[3].ud[0] = sx(r[30].uw[0] + r[21].uw[0]);
        word(call, r[3].uw[0] + 0x1e28) = r[2].uw[0];
        r[2].ud[0] = 6;
        word(call, r[3].uw[0] + 0x1e24) = r[2].uw[0];
        r[2].ud[0] = 0xffffffffbf800000ull;
        word(call, r[3].uw[0] + 0x1e20) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] + 0x1f48);
        r[19].ud[0] = sx(r[19].uw[0] + 0x7ff8);
        r[4] = r[19];
        r[5] = r[19];
        if (call.callGuest(8, 0x121648, 0x1ac9f8)) // sceVu0Normalize
            return;
    L1ac9f8:
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[19];
        r[5] = r[19];
        f[12] = word(call, r[2].uw[0] + 0x18);
        if (call.callGuest(8, 0x122118, 0x1aca1c)) // sceVu0ScaleVectorXYZ
            return;
    L1aca1c:
        r[4].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x60));
        r[5].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[5].ud[0])
            goto L1aca60;
        r[3].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[1].uw[0] - 0x5ed0)));
        if (r[3].ud[0] != 0)
            goto L1aca60;
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1aca60)) // SndSePlay
            return;
    L1aca60:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1aca7c;
        r[3].ud[0] = 3;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1acae8;
    L1aca7c:
        f[1] = word(call, r[23].uw[0]);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fsub(call.ctx, f[20], f[0]);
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
        half(call, r[18].uw[0]) = static_cast<uint16_t>(0);
        r[7].ud[0] = sx(word(call, r[21].uw[0]));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x54)));
        r[3].ud[0] = 0x64;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1acad0;
        goto L1acae8;
    L1acad0:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(word(call, r[7].uw[0] + 0x48));
        r[6].ud[0] = sx(word(call, r[7].uw[0] + 0x5c));
        f[12] = word(call, r[7].uw[0] + 0x58);
        if (call.callGuest(8, 0x1d5940, 0x1acae8)) // SetBombEffect
            return;
    L1acae8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1acaec:
        r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ac1c0))
                return;
            goto L1ac1c0;
        }
        f[20] = word(call, call.sp());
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
    L1ae784:
        r[22].ud[0] = sx(r[18].uw[0] << 2);
        r[3].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
        r[20].ud[0] = sx(r[3].uw[0] + 0x280);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x280));
        if (sd(r[3].ud[0]) <= 0)
            goto L1ae944;
        r[3].ud[0] = sx(word(call, r[20].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        word(call, r[20].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[20].uw[0]));
        r[3].ud[0] = sd(r[3].ud[0]) < 240 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1ae7c4;
        word(call, r[20].uw[0]) = 0;
        goto L1ae944;
    L1ae7c4:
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
        if (r[19].ud[0] != r[3].ud[0])
            goto L1ae814;
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = 0x1efc000;
        r[5] = r[21];
        if (call.callGuest(8, 0x1ae980, 0x1ae810)) // CHIT_MACHINGUN_E::Set
            return;
    L1ae810:
        word(call, r[20].uw[0]) = 0;
    L1ae814:
        r[3].ud[0] = 3;
        if (r[19].ud[0] != r[3].ud[0])
            goto L1ae910;
        r[2].ud[0] = 0x40800000;
        f[12] = r[2].uw[0];
        r[3].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(w.dunCollision);
        r[5] = r[21];
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x200));
        r[7].ud[0] = 2;
        r[8] = r[7];
        r[9] = r[7];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x1ae85c)) // CCollisionData::Set
            return;
    L1ae85c:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x16)));
        r[19].ud[0] = sx(w.dunCollision);
        if (call.callGuest(8, 0x1b69f0, 0x1ae870)) // GetWeaponElementAttr
            return;
    L1ae870:
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x50) = r[2].uw[0];
        r[3].ud[0] = sx(world().nowWeaponHave);
        r[5].ud[0] = sx(r[3].uw[0] + 0x1c);
        r[6].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0] + 0x64) = r[5].uw[0];
        r[3].ud[0] = sx(world().nowWeaponHave);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xee)));
        r[6].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0] + 0x6c) = r[5].uw[0];
        r[6].ud[0] = sx(w.dunCollision);
        r[5].ud[0] = 5;
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0] + 0x58) = r[5].uw[0];
        r[5].ud[0] = 6;
        r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x3d80));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0] + 0x60) = r[5].uw[0];
        word(call, r[20].uw[0]) = 0;
    L1ae910:
        r[3].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        f[1] = word(call, r[3].uw[0] + 0x100);
        f[0] = word(call, r[21].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[21].uw[0]) = f[0];
        f[1] = word(call, r[3].uw[0] + 0x104);
        f[0] = word(call, r[3].uw[0] + 0x4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x4) = f[0];
        f[1] = word(call, r[3].uw[0] + 0x108);
        f[0] = word(call, r[3].uw[0] + 0x8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x8) = f[0];
    L1ae944:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1ae948:
        r[3].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ae784))
                return;
            goto L1ae784;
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
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        f[20] = f[12];
        r[2].ud[0] = sx(gpWord(call, -0x7468));
        word(call, r[2].uw[0] + 0x8) = 0;
        r[4].ud[0] = sx(gpWord(call, -0x7468));
        r[5].ud[0] = 0x500;
        if (call.callGuest(8, 0x1278a0, 0x1ab79c)) // CDataAlloc2_1_::Alloc
            return;
    L1ab79c:
        r[16] = r[2];
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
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
        if (r[2].ud[0] != 0)
            goto L1ab7e8;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29b4c0;
        r[5] = r[17];
        if (call.callGuest(8, 0x104698, 0x1ab7e8)) // printf
            return;
    L1ab7e8:
        f[1] = word(call, r[20].uw[0]);
        f[0] = word(call, r[19].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xc0) = f[0];
        f[1] = word(call, r[20].uw[0] + 0x4);
        f[0] = word(call, r[19].uw[0] + 0x4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xc4) = f[0];
        f[1] = word(call, r[20].uw[0] + 0x8);
        f[0] = word(call, r[19].uw[0] + 0x8);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xc8) = f[0];
        r[2].ud[0] = 2;
        if (r[18].ud[0] == r[2].ud[0])
            goto L1ab8c0;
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
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
        r[2].ud[0] = dword(call, 0x26aff0);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x4)));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[1] = word(call, r[2].uw[0] + 0xe0);
        f[0] = word(call, call.sp() + 0xd4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xd4) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x123590, 0x1ab884)) // DistVector
            return;
    L1ab884:
        r[2].ud[0] = 0x40c00000;
        f[1] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[1], f[20]);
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
        goto L1ababc;
    L1ab8c0:
        r[2].ud[0] = 1;
        if (r[18].ud[0] == r[2].ud[0])
            goto L1aba14;
        r[18] = {};
        goto L1aba08;
    L1ab8d8:
        r[4].ud[0] = sx(world().nowMonstorUnit);
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
            goto L1aba04;
        if (sd(r[18].ud[0]) < 0)
            goto L1ab930;
        r[1].ud[0] = sd(r[18].ud[0]) < 17 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ab930;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
    L1ab930:
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        if (r[2].ud[0] == 0)
            goto L1aba04;
        r[19] = {};
        goto L1ab9f8;
    L1ab948:
        r[4].ud[0] = sx(world().nowMonstorUnit);
        r[2].ud[0] = sx(r[18].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[30].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[30].uw[0] + r[4].uw[0]);
        r[23].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[23].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5450));
        if (r[2].ud[0] == 0)
            goto L1ab9f4;
        r[22].ud[0] = sx(r[19].uw[0] << 4);
        r[2].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = r[1].ud[0] | 0x5250;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5] = r[20];
        if (call.callGuest(8, 0x123590, 0x1ab9a0)) // DistVector
            return;
    L1ab9a0:
        r[2].ud[0] = sx(world().nowMonstorUnit);
        r[3].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[23].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] + 0x5390);
        f[1] = bozo::fadd(call.ctx, f[20], f[1]);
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
    L1ab9f4:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L1ab9f8:
        r[2].ud[0] = sd(r[19].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ab948))
                return;
            goto L1ab948;
        }
    L1aba04:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1aba08:
        r[2].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ab8d8))
                return;
            goto L1ab8d8;
        }
    L1aba14:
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
        if (sd(r[2].ud[0]) < 0)
            goto L1abaa8;
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x40)));
        if (sd(r[2].ud[0]) <= 0)
            goto L1aba9c;
        r[1].ud[0] = sd(r[2].ud[0]) < 13 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1aba9c;
        r[3].ud[0] = sx(gpWord(call, -0x6334));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x2b94));
        r[2].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1aba9c;
        r[2].ud[0] = sx(r[3].uw[0] - 0x1);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x2b94) = r[2].uw[0];
    L1aba9c:
        r[2].ud[0] = 1;
        goto L1ababc;
    L1abaa8:
        r[4] = r[21];
        r[5] = r[20];
        if (call.callGuest(8, 0x121830, 0x1abab8)) // sceVu0CopyVector
            return;
    L1abab8:
        r[2] = {};
    L1ababc:
        f[20] = word(call, call.sp());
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
    L1abc60:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x3d0));
        if (r[3].ud[0] == 0)
            goto L1abce4;
        r[2].ud[0] = sx(w.nowWeaponHave);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[3].ud[0] = sx(r[2].uw[0] - 0x12b);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        if (sd(r[3].ud[0]) > 0)
            goto L1abc90;
        r[3] = {};
    L1abc90:
        r[2].ud[0] = r[3].ud[0] & 0x3;
        if (sd(r[3].ud[0]) >= 0)
            goto L1abca8;
        if (r[2].ud[0] == 0)
            goto L1abca8;
        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
    L1abca8:
        r[6].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
        r[7].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b4c8;
        f[12] = word(call, r[3].uw[0] + 0x310);
        r[8].ud[0] = 0x20;
        r[9] = r[8];
        r[10].ud[0] = 0x80;
        if (call.callGuest(8, 0x1abb00, 0x1abce4)) // set3DCellModel
            return;
    L1abce4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1abce8:
        r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1abc60))
                return;
            goto L1abc60;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1abc40, 0x1abce4, 0x1abc60);
}
