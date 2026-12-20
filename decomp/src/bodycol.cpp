// The dungeon script's body colour commands (_SET_BODY_COL, _SET_BODY_COL_PARA): a frame of the current monster unit
// (the unit table at 0x2A34D0, its current unit at +0x90, 0x510 bytes each) found by name and given a colour, kept
// in the first of its 16 colour slots that is free; then the slot's parameters, five at 100, six at 100, which
// _SET_BODY_COL_PARA sets one at a time (below 10 counted from the five's start, from 10 the six's).
// The slot set last (-1 when the frame was not found) left guest RAM for the native world (world.h: bodyColourSlot):
// these two commands are its only reader and writer.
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr uint32_t kGetStackInt = 0x1e1640, kGetStackFloat = 0x1e1690, kGetStackString = 0x1e16c0,
                           kSearchFrame = 0x128700, kPrintf = 0x104698;
    }

    // int _SET_BODY_COL(RS_STACKDATA *args, int count): 1. The frame's name, then its colour (r, and g, b when four
    // arguments are given, else 0). s0 the name; s1 the slot; s2 the unit; s3 the slot x 4; s4 the unit's offset;
    // f20..f22 the colour (saved at sp + 0, 4, 8).
    DC_ROUTINE(0x1e39f0, "_SET_BODY_COL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        // An address in the unit's slots: the table + the unit's offset + the slot x 4 + 0x50000 + off.
        auto slotWord = [&](uint32_t off) -> uint32_t & {
            r[3].ud[0] = sx(world().nowMonstorUnit);
            r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            return word(call, r[1].uw[0] + off);
        };
        switch (call.from)
        {
        case 0x1e3a24: goto named;
        case 0x1e3a38: goto red;
        case 0x1e3a64: goto green;
        case 0x1e3a74: goto blue;
        case 0x1e3a8c: goto slot;
        case 0x1e3ae8: goto found;
        case 0x1e3b78: goto first;
        case 0x1e3bc4: goto second;
        case 0x1e3c4c: goto printed;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp() + 8) = f[22];
        word(call, call.sp() + 4) = f[21];
        word(call, call.sp()) = f[20];
        r[3].ud[0] = sx(r[4].uw[0] + 8);
        if (call.callGuest(8, kGetStackString, 0x1e3a24))
            return;
    named:
        r[16] = r[2];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 8);
        if (call.callGuest(8, kGetStackFloat, 0x1e3a38))
            return;
    red:
        f[20] = f[0];
        f[21] = 0;
        f[22] = f[21];
        r[2].ud[0] = 4;
        if (r[5].ud[0] == 4)
        {
            r[4] = r[3];
            r[3].ud[0] = sx(r[4].uw[0] + 8);
            if (call.callGuest(8, kGetStackFloat, 0x1e3a64))
                return;
        green:
            f[21] = f[0];
            r[4] = r[3];
            if (call.callGuest(8, kGetStackFloat, 0x1e3a74))
                return;
        blue:
            f[22] = f[0];
        }
        r[2].ud[0] = sx(world().nowMonstorUnit);
        r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[2].uw[0]));
        r[17] = {};
        for (;;)
        {
            r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                goto out;
            if (call.checkpoint(32, 0x1e3a8c))
                return;
        slot:
            r[4].ud[0] = sx(world().nowMonstorUnit);
            r[2].ud[0] = sx(r[18].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[20].ud[0] = sx(r[2].uw[0] << 4); // the unit x 0x510
            r[2].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
            r[19].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5450));
            if (r[2].ud[0] != 0) // in use
                goto next;
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274)); // the unit's frame
            r[5] = r[16];
            if (call.callGuest(8, kSearchFrame, 0x1e3ae8))
                return;
        found:
            if (r[2].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().nowMonstorUnit);
                r[2].ud[0] = sx(r[18].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4); // the unit x 0x190
                r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29d090; // "[%d]body col -> %s\n"
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1c14));
                r[6] = r[16];
                if (call.callGuest(8, kPrintf, 0x1e3c4c))
                    return;
            printed:
                r[2].ud[0] = ~0ull;
                w.bodyColourSlot = -1;
            }
            else
            {
                r[4].ud[0] = 1;
                slotWord(0x5450) = 1;
                slotWord(0x5350) = r[2].uw[0];
                {
                    uint32_t &a = slotWord(0x5390);
                    r[2] = r[3];
                    a = f[20];
                }
                {
                    uint32_t &a = slotWord(0x53d0);
                    r[2] = r[3];
                    a = f[21];
                }
                {
                    uint32_t &a = slotWord(0x5410);
                    r[2] = r[3];
                    a = f[22];
                }
                r[5] = {};
                for (;;) // the slot's five parameters (20 bytes each slot) at 100
                {
                    r[2].ud[0] = sd(r[5].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1e3b78))
                        return;
                first:
                    r[4].ud[0] = 0x64;
                    r[2].ud[0] = sx(world().nowMonstorUnit);
                    r[3].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[17].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[5].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x5490) = 0x64;
                    r[5].ud[0] = sx(r[5].uw[0] + 1);
                }
                r[5] = {};
                for (;;) // and its six (24 bytes each slot) at 100
                {
                    r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1e3bc4))
                        return;
                second:
                    r[4].ud[0] = 0x64;
                    r[2].ud[0] = sx(world().nowMonstorUnit);
                    r[3].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[17].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[5].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x55d0) = 0x64;
                    r[5].ud[0] = sx(r[5].uw[0] + 1);
                }
                w.bodyColourSlot = static_cast<int32_t>(r[17].uw[0]);
                goto out;
            }
        next:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        }
    out:
        r[2].ud[0] = 1;
        f[22] = word(call, call.sp() + 8);
        f[21] = word(call, call.sp() + 4);
        f[20] = word(call, call.sp());
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1e39f0, 0x1e3a24, 0x1e3a38, 0x1e3a64, 0x1e3a74, 0x1e3a8c, 0x1e3ae8, 0x1e3b78, 0x1e3bc4, 0x1e3c4c);

    // int _SET_BODY_COL_PARA(RS_STACKDATA *args, int count): 1. Parameter i of the slot set last to value: below 10
    // word i from the five's start, from 10 word i - 10 of the six's; nothing when the last _SET_BODY_COL found no
    // frame. s0 i; s1 the next argument.
    DC_ROUTINE(0x1e3ca0, "_SET_BODY_COL_PARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        const World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e3cbc: goto index;
        case 0x1e3ccc: goto value;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 8);
        if (call.callGuest(8, kGetStackInt, 0x1e3cbc))
            return;
    index:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, kGetStackInt, 0x1e3ccc))
            return;
    value:
        r[5].ud[0] = sx(world().nowMonstorUnit);
        r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[5].uw[0]));
        r[7].ud[0] = sx(static_cast<uint32_t>(w.bodyColourSlot));
        r[3].ud[0] = ~0ull;
        if (r[7].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 1;
            call.close(0x30, saves);
            return;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[6].uw[0] << 3);
            r[4].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x5490) = r[2].uw[0];
        }
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[5].ud[0] = sx(world().nowMonstorUnit);
            r[3].ud[0] = sx(r[6].uw[0] << 3);
            r[4].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(static_cast<uint32_t>(w.bodyColourSlot));
            r[3].ud[0] = sx(r[4].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x55a8) = r[2].uw[0];
        }
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1e3ca0, 0x1e3cbc, 0x1e3ccc);
}
