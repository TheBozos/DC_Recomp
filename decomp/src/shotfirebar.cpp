// The fire bar shot (CSHOT_FIREBAR::Step, a weapon's effect in the dungeon): each of its 24 flames moves, shrinks
// by 4 a frame and turns, every 30th frame a hit set where it is (the battle's collision list, with the weapon's
// element), and dies at 32 or less. The 30-frame cycle and its first-call byte left guest RAM for the native world
// (world.h: fireBar...).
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
    }

    // void CSHOT_FIREBAR::Step(): flame i has its position at + 16 i, its velocity at + 0x400 + 16 i, its turn at
    // + 0x800 + 4 i (up by gp - 0x7A3C's 0.06), its size at + 0x900 + 4 i, its hit size at + 0xA00 + 4 i and its
    // state at + 0xC00 + 4 i (0 alive, -1 dead). On the cycle's frame 0 a live flame's hit is set (CCollisionData::
    // Set on gp - 0x6210's list: the position, the hit size, 2, 2, 2, 0, 0, 1.0), the new entry (+ 0x3D80's index,
    // 0xA0 each) given kind 5, 6, the player's (gp - 0x62FC) attack (+ 0xEE, a half), the player + 0x1C, and the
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
        r[4].ud[0] = sx(gpWord(call, -0x6210));
        r[6].ud[0] = sx(word(call, r[6].uw[0] + 0xa00));
        r[7].ud[0] = 2;
        r[8] = r[7];
        r[9] = r[7];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x1af094)) // CCollisionData::Set
            return;
    hit:
        r[5].ud[0] = sx(gpWord(call, -0x6210));
        r[4].ud[0] = 5;
        entry(5);
        word(call, r[2].uw[0] + 0x58) = 5;
        r[4].ud[0] = 6;
        entry(5);
        word(call, r[2].uw[0] + 0x60) = 6;
        r[2].ud[0] = sx(gpWord(call, -0x62fc));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0xee}));
        r[5].ud[0] = sx(gpWord(call, -0x6210));
        entry(5);
        word(call, r[2].uw[0] + 0x6c) = r[4].uw[0];
        r[2].ud[0] = sx(gpWord(call, -0x62fc));
        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[5].ud[0] = sx(gpWord(call, -0x6210));
        entry(5);
        word(call, r[2].uw[0] + 0x64) = r[4].uw[0];
        r[2].ud[0] = sx(gpWord(call, -0x62fc));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x16}));
        r[17].ud[0] = sx(gpWord(call, -0x6210));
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
}
