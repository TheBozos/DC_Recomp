// The dungeon's maps (CDungeonMap): the random floors (buildRandomMap, setRoomDivid, setRoomObject: the rooms
// divided, joined and furnished), their events, links and special parts, the floor's map drawn; the event manager's
// collision check. Their state left guest RAM for the native world (world.h: randomMapCount, dunNumber,
// dunCollision).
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

    // void setRoomObject(): the random map's rooms' objects placed.
    DC_ROUTINE(0x1c6a40, "setRoomObject__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c6a88: goto L1c6a88;
        case 0x1c6b2c: goto L1c6b2c;
        case 0x1c6bdc: goto L1c6bdc;
        case 0x1c6bd0: goto L1c6bd0;
        case 0x1c6ca8: goto L1c6ca8;
        case 0x1c6a6c: goto L1c6a6c;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = {};
        r[16] = {};
        goto L1c6d3c;
    L1c6a6c:
        r[1].ud[0] = sd(r[20].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[17] = {};
            r[2].ud[0] = 1;
            goto L1c6b00;
        L1c6a88:
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b24;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] << 2);
            r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[4].ud[0] = 0x1d60000;
            r[4].ud[0] = 0x1d65b20;
            r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
            r[6].ud[0] = sx(word(call, r[4].uw[0]));
            r[5].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(r[5].uw[0] << 3);
            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] << 1);
            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d56de8;
            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[5].ud[0] = r[4].ud[0] & 0x5;
            r[4].ud[0] = 1;
            if (r[5].ud[0] == r[4].ud[0])
            {
                r[18].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                r[19] = r[3];
                r[17] = r[4];
            }
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L1c6b00:
            r[6].ud[0] = sx(r[16].uw[0] << 4);
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b28;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            r[3].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c6a88))
                    return;
                goto L1c6a88;
            }
            if (call.callGuest(8, 0x1046f8, 0x1c6b2c)) // rand
                return;
        L1c6b2c:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x41f00000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c6bc0;
            }
            r[2].ud[0] = 1;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(r[19].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d56de8;
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                r[2].ud[0] = r[2].ud[0] | 0x8;
                word(call, r[3].uw[0]) = r[2].uw[0];
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            }
        }
    L1c6bc0:
        r[17] = {};
        r[3].ud[0] = 1;
        goto L1c6c7c;
    L1c6bd0:
        r[2].ud[0] = 1;
        goto L1c6c58;
    L1c6bdc:
        r[4].ud[0] = 0x1d60000;
        r[4].ud[0] = 0x1d65b24;
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[4].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[7].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[6].ud[0] = 0x1d60000;
        r[6].ud[0] = 0x1d65b20;
        r[6].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        r[8].ud[0] = sx(word(call, r[6].uw[0]));
        r[7].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(r[7].uw[0] << 3);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56de8;
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[7].ud[0] = r[6].ud[0] & 0x4d;
        r[6].ud[0] = 1;
        if (r[7].ud[0] == r[6].ud[0])
        {
            r[18].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
            r[19] = r[4];
            r[17] = r[6];
        }
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1c6c58:
        r[4].ud[0] = 0x1d60000;
        r[4].ud[0] = 0x1d65b28;
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        r[4].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6bdc))
                return;
            goto L1c6bdc;
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1c6c7c:
        r[5].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1d60000;
        r[2].ud[0] = 0x1d65b2c;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6bd0))
                return;
            goto L1c6bd0;
        }
        if (call.callGuest(8, 0x1046f8, 0x1c6ca8)) // rand
            return;
    L1c6ca8:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = 0x42c80000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x4f000000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x41f00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1c6d38;
        }
        r[3].ud[0] = 1;
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(r[19].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = 0x1d56de8;
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = r[3].ud[0] | 0x40;
            word(call, r[4].uw[0]) = r[3].uw[0];
        }
    L1c6d38:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c6d3c:
        r[3].ud[0] = sx(w.randomMapCount);
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6a6c))
                return;
            goto L1c6a6c;
        }
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1c6a40, 0x1c6a88, 0x1c6b2c, 0x1c6bdc, 0x1c6bd0, 0x1c6ca8, 0x1c6a6c);

    // void setRoomDivid(): the random map's rooms divided.
    DC_ROUTINE(0x1c6d70, "setRoomDivid__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c6db4: goto L1c6db4;
        case 0x1c6da4: goto L1c6da4;
        case 0x1c6ed4: goto L1c6ed4;
        case 0x1c6ec4: goto L1c6ec4;
        case 0x1c6fd4: goto L1c6fd4;
        case 0x1c7024: goto L1c7024;
        case 0x1c7058: goto L1c7058;
        case 0x1c707c: goto L1c707c;
        case 0x1c70e4: goto L1c70e4;
        case 0x1c711c: goto L1c711c;
        case 0x1c717c: goto L1c717c;
        case 0x1c71e4: goto L1c71e4;
        case 0x1c721c: goto L1c721c;
        case 0x1c6d94: goto L1c6d94;
        default: break;
        }
        call.open(0x450, saves);
        r[16] = {};
        goto L1c726c;
    L1c6d94:
        r[17] = {};
        r[5].ud[0] = 1;
        goto L1c6e94;
    L1c6da4:
        r[3].ud[0] = 1;
        r[4] = {};
        goto L1c6e28;
    L1c6db4:
        r[7].ud[0] = 0x1d60000;
        r[7].ud[0] = 0x1d65b24;
        r[7].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        r[7].ud[0] = sx(word(call, r[7].uw[0]));
        r[8].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
        r[7].ud[0] = sx(r[8].uw[0] << 2);
        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] << 2);
        r[8].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
        r[7].ud[0] = 0x1d60000;
        r[7].ud[0] = 0x1d65b20;
        r[7].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        r[7].ud[0] = sx(word(call, r[7].uw[0]));
        r[8].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[7].ud[0] = sx(r[8].uw[0] << 3);
        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] << 1);
        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[8].ud[0] = sx(r[7].uw[0] << 2);
        r[7].ud[0] = 0x1d50000;
        r[7].ud[0] = 0x1d56de8;
        r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
        r[7].ud[0] = sx(word(call, r[7].uw[0]));
        r[8].ud[0] = r[7].ud[0] & 0x4d;
        r[7].ud[0] = 1;
        if (r[8].ud[0] != r[7].ud[0])
        {
            r[3] = {};
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1c6e28:
        r[7].ud[0] = 0x1d60000;
        r[7].ud[0] = 0x1d65b28;
        r[7].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        r[8].ud[0] = sx(word(call, r[7].uw[0]));
        r[7].ud[0] = sd(r[4].ud[0]) < sd(r[8].ud[0]) ? 1 : 0;
        if (r[7].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6db4))
                return;
            goto L1c6db4;
        }
        r[4].ud[0] = 1;
        if (r[3].ud[0] == r[4].ud[0])
        {
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b20;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[4].ud[0] = sx(r[17].uw[0] << 2);
            r[4].ud[0] = sx(r[4].uw[0] + call.sp());
            word(call, r[4].uw[0] + 0x50) = r[3].uw[0];
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b24;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            word(call, r[4].uw[0] + 0x150) = r[3].uw[0];
            word(call, r[4].uw[0] + 0x250) = r[8].uw[0];
            word(call, r[4].uw[0] + 0x350) = 0;
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c6e94:
        r[6].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b2c;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[7].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(r[7].uw[0] - 0x1);
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6da4))
                return;
            goto L1c6da4;
        }
        r[4].ud[0] = 1;
        goto L1c6fa4;
    L1c6ec4:
        r[3].ud[0] = 1;
        r[5] = {};
        goto L1c6f48;
    L1c6ed4:
        r[8].ud[0] = 0x1d60000;
        r[8].ud[0] = 0x1d65b24;
        r[8].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
        r[8].ud[0] = sx(word(call, r[8].uw[0]));
        r[9].ud[0] = sx(r[5].uw[0] + r[8].uw[0]);
        r[8].ud[0] = sx(r[9].uw[0] << 2);
        r[8].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
        r[8].ud[0] = sx(r[8].uw[0] << 2);
        r[9].ud[0] = sx(r[4].uw[0] + r[8].uw[0]);
        r[8].ud[0] = 0x1d60000;
        r[8].ud[0] = 0x1d65b20;
        r[8].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
        r[8].ud[0] = sx(word(call, r[8].uw[0]));
        r[9].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
        r[8].ud[0] = sx(r[9].uw[0] << 3);
        r[8].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
        r[8].ud[0] = sx(r[8].uw[0] << 1);
        r[8].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
        r[9].ud[0] = sx(r[8].uw[0] << 2);
        r[8].ud[0] = 0x1d50000;
        r[8].ud[0] = 0x1d56de8;
        r[8].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
        r[8].ud[0] = sx(word(call, r[8].uw[0]));
        r[9].ud[0] = r[8].ud[0] & 0x4d;
        r[8].ud[0] = 1;
        if (r[9].ud[0] != r[8].ud[0])
        {
            r[3] = {};
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c6f48:
        r[8].ud[0] = sd(r[5].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[8].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6ed4))
                return;
            goto L1c6ed4;
        }
        r[8].ud[0] = 1;
        if (r[3].ud[0] == r[8].ud[0])
        {
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b20;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sx(r[17].uw[0] << 2);
            r[5].ud[0] = sx(r[5].uw[0] + call.sp());
            word(call, r[5].uw[0] + 0x50) = r[3].uw[0];
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b24;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            word(call, r[5].uw[0] + 0x150) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x250) = r[7].uw[0];
            word(call, r[5].uw[0] + 0x350) = r[8].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1c6fa4:
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b28;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6ec4))
                return;
            goto L1c6ec4;
        }
        if (r[17].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1046f8, 0x1c6fd4)) // rand
                return;
        L1c6fd4:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x42c80000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[3].ud[0] = 0x4f000000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[3].ud[0] = 0x42200000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c7268;
            }
            if (call.callGuest(8, 0x1046f8, 0x1c7024)) // rand
                return;
        L1c7024:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = r[17].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c7058)) // fptosi
                return;
        L1c7058:
            r[17].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[17].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x350));
            if (r[2].ud[0] == 0)
            {
                r[18].ud[0] = sx(word(call, r[3].uw[0] + 0x50));
                r[4] = r[18];
                goto L1c70c4;
            L1c707c:
                r[2].ud[0] = sx(r[17].uw[0] + call.sp());
                r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x150));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = 0x1d56de8;
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                r[2].ud[0] = r[2].ud[0] | 0x10;
                word(call, r[3].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1c70c4:
                r[2].ud[0] = sx(r[17].uw[0] + call.sp());
                r[19].ud[0] = sx(word(call, r[2].uw[0] + 0x250));
                r[2].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1c707c))
                        return;
                    goto L1c707c;
                }
                if (call.callGuest(8, 0x1046f8, 0x1c70e4)) // rand
                    return;
            L1c70e4:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = sx(r[19].uw[0] - 0x2);
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1c711c)) // fptosi
                    return;
            L1c711c:
                r[3].ud[0] = sx(r[17].uw[0] + call.sp());
                r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x150));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = 0x1d50000;
                r[3].ud[0] = 0x1d56e34;
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(word(call, r[4].uw[0]));
                r[3].ud[0] = r[3].ud[0] | 0x20;
                word(call, r[4].uw[0]) = r[3].uw[0];
                goto L1c7268;
            }
            r[18].ud[0] = sx(word(call, r[3].uw[0] + 0x150));
            r[5] = r[18];
            goto L1c71c4;
        L1c717c:
            r[2].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56de8;
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0]));
            r[2].ud[0] = r[2].ud[0] | 0x10;
            word(call, r[3].uw[0]) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1c71c4:
            r[2].ud[0] = sx(r[17].uw[0] + call.sp());
            r[19].ud[0] = sx(word(call, r[2].uw[0] + 0x250));
            r[2].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c717c))
                    return;
                goto L1c717c;
            }
            if (call.callGuest(8, 0x1046f8, 0x1c71e4)) // rand
                return;
        L1c71e4:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = sx(r[19].uw[0] - 0x2);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c721c)) // fptosi
                return;
        L1c721c:
            r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] + 0x1);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[17].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x50));
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = 0x1d56de8;
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = r[3].ud[0] | 0x20;
            word(call, r[4].uw[0]) = r[3].uw[0];
        }
    L1c7268:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c726c:
        r[3].ud[0] = sx(w.randomMapCount);
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c6d94))
                return;
            goto L1c6d94;
        }
        call.close(0x450, saves);
    }
    DC_RESUMES(0x1c6d70, 0x1c6db4, 0x1c6da4, 0x1c6ed4, 0x1c6ec4, 0x1c6fd4, 0x1c7024, 0x1c7058, 0x1c707c, 0x1c70e4,
               0x1c711c, 0x1c717c, 0x1c71e4, 0x1c721c, 0x1c6d94);

    // void CDungeonMap::buildRandomMap(int, int): a random floor's map built (randomMapCount).
    DC_ROUTINE(0x1cb670, "buildRandomMap__11CDungeonMapFii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cb6b8: goto L1cb6b8;
        case 0x1cb6e4: goto L1cb6e4;
        case 0x1cb6f4: goto L1cb6f4;
        case 0x1cb700: goto L1cb700;
        case 0x1cb748: goto L1cb748;
        case 0x1cb79c: goto L1cb79c;
        case 0x1cb7d8: goto L1cb7d8;
        case 0x1cb870: goto L1cb870;
        case 0x1cb81c: goto L1cb81c;
        case 0x1cb810: goto L1cb810;
        case 0x1cb904: goto L1cb904;
        case 0x1cb938: goto L1cb938;
        case 0x1cb944: goto L1cb944;
        case 0x1cb978: goto L1cb978;
        case 0x1cb984: goto L1cb984;
        case 0x1cb9c0: goto L1cb9c0;
        case 0x1cb9cc: goto L1cb9cc;
        case 0x1cba08: goto L1cba08;
        case 0x1cba24: goto L1cba24;
        case 0x1cb8fc: goto L1cb8fc;
        case 0x1cb8ec: goto L1cb8ec;
        case 0x1cbad8: goto L1cbad8;
        case 0x1cbaf8: goto L1cbaf8;
        case 0x1cbb2c: goto L1cbb2c;
        case 0x1cbb38: goto L1cbb38;
        case 0x1cbb6c: goto L1cbb6c;
        case 0x1cbb78: goto L1cbb78;
        case 0x1cbbb4: goto L1cbbb4;
        case 0x1cbbc0: goto L1cbbc0;
        case 0x1cbbfc: goto L1cbbfc;
        case 0x1cbc18: goto L1cbc18;
        case 0x1cbd50: goto L1cbd50;
        case 0x1cbd5c: goto L1cbd5c;
        case 0x1cbd68: goto L1cbd68;
        case 0x1cbc8c: goto L1cbc8c;
        case 0x1cbda0: goto L1cbda0;
        case 0x1cbaf0: goto L1cbaf0;
        case 0x1cbae0: goto L1cbae0;
        case 0x1cbdf0: goto L1cbdf0;
        case 0x1cbe00: goto L1cbe00;
        case 0x1cbe10: goto L1cbe10;
        case 0x1cbe20: goto L1cbe20;
        case 0x1cbe30: goto L1cbe30;
        case 0x1cbe38: goto L1cbe38;
        case 0x1cbe64: goto L1cbe64;
        case 0x1cbe7c: goto L1cbe7c;
        case 0x1cbe70: goto L1cbe70;
        case 0x1cbf1c: goto L1cbf1c;
        case 0x1cbf24: goto L1cbf24;
        case 0x1cbf58: goto L1cbf58;
        case 0x1cbf78: goto L1cbf78;
        case 0x1cbf8c: goto L1cbf8c;
        case 0x1cbfb8: goto L1cbfb8;
        case 0x1cc010: goto L1cc010;
        case 0x1cbfc8: goto L1cbfc8;
        case 0x1cbfd8: goto L1cbfd8;
        case 0x1cbfe8: goto L1cbfe8;
        case 0x1cbff8: goto L1cbff8;
        case 0x1cc008: goto L1cc008;
        case 0x1cc028: goto L1cc028;
        case 0x1cc05c: goto L1cc05c;
        case 0x1cc0ac: goto L1cc0ac;
        case 0x1cc0bc: goto L1cc0bc;
        default: break;
        }
        call.open(0xb0, saves);
        r[21] = r[4];
        r[30] = r[5];
        r[20] = r[6];
        if (r[20].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1046f8, 0x1cb6b8)) // rand
                return;
        L1cb6b8:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x10000;
            r[2].ud[0] = r[2].ud[0] | 0x86a0;
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cb6e4)) // fptosi
                return;
        L1cb6e4:
            DC_FIELD(DngMap, randomSeed, call.ram, r[21].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(DngMap, randomSeed, call.ram, r[21].uw[0]));
            if (call.callGuest(8, 0x1046e8, 0x1cb6f4)) // srand
                return;
        }
    L1cb6f4:
        r[4] = {};
        goto L1cb730;
    L1cb700:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x72a8) = r[3].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x7284) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1cb730:
        r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb700))
                return;
            goto L1cb700;
        }
        r[4] = {};
        goto L1cb778;
    L1cb748:
        r[2].ud[0] = sx(r[4].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x49a0) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4974) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4970) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1cb778:
        r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb748))
                return;
            goto L1cb748;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x43a0) = 0;
        r[4] = {};
        goto L1cb7b4;
    L1cb79c:
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x436c) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1cb7b4:
        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb79c))
                return;
            goto L1cb79c;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4280) = 0;
        r[4] = {};
        goto L1cb7f8;
    L1cb7d8:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4264) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1cb7f8:
        r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb7d8))
                return;
            goto L1cb7d8;
        }
        r[3] = {};
        goto L1cb8d0;
    L1cb810:
        r[2] = {};
        goto L1cb8c0;
    L1cb81c:
        r[6].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[4].uw[0] << 3);
        r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 1);
        r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[5].uw[0] << 2);
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56da0;
        r[5].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
        word(call, r[5].uw[0]) = r[6].uw[0];
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56da4;
        r[5].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
        word(call, r[5].uw[0]) = 0;
        r[18] = {};
        goto L1cb88c;
    L1cb870:
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56da8;
        r[6].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
        r[5].ud[0] = sx(r[18].uw[0] << 2);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        word(call, r[5].uw[0]) = 0;
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1cb88c:
        r[5].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
        if (r[5].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb870))
                return;
            goto L1cb870;
        }
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56de8;
        r[5].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
        word(call, r[5].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63ac) = 0;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1cb8c0:
        r[4].ud[0] = sd(r[2].ud[0]) < 20 ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb81c))
                return;
            goto L1cb81c;
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1cb8d0:
        r[2].ud[0] = sd(r[3].ud[0]) < 20 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb810))
                return;
            goto L1cb810;
        }
        w.randomMapCount = 0;
        r[19] = {};
        goto L1cbaac;
    L1cb8ec:
        r[18] = {};
        r[19] = {};
        goto L1cbaa4;
    L1cb8fc:
        if (call.callGuest(8, 0x1046f8, 0x1cb904)) // rand
            return;
    L1cb904:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cb938)) // fptosi
            return;
    L1cb938:
        r[16].ud[0] = sx(r[2].uw[0] + 0x3);
        if (call.callGuest(8, 0x1046f8, 0x1cb944)) // rand
            return;
    L1cb944:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cb978)) // fptosi
            return;
    L1cb978:
        r[17].ud[0] = sx(r[2].uw[0] + 0x3);
        if (call.callGuest(8, 0x1046f8, 0x1cb984)) // rand
            return;
    L1cb984:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x10;
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cb9c0)) // fptosi
            return;
    L1cb9c0:
        r[22] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1cb9cc)) // rand
            return;
    L1cb9cc:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x10;
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cba08)) // fptosi
            return;
    L1cba08:
        r[5] = r[2];
        r[4] = r[22];
        r[6] = r[16];
        r[7] = r[17];
        r[8].ud[0] = sx(w.randomMapCount);
        if (call.callGuest(8, 0x1c53c0, 0x1cba24)) // buildRoom
            return;
    L1cba24:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(w.randomMapCount);
            r[4].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b20;
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            word(call, r[2].uw[0]) = r[22].uw[0];
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b24;
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            word(call, r[2].uw[0]) = r[5].uw[0];
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b28;
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            word(call, r[2].uw[0]) = r[16].uw[0];
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b2c;
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            word(call, r[2].uw[0]) = r[17].uw[0];
            r[2].ud[0] = sx(w.randomMapCount);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.randomMapCount = r[2].uw[0];
            r[18] = r[3];
        }
        else
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            r[2].ud[0] = sd(r[19].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[18] = r[3];
            }
        }
    L1cbaa4:
        if (r[18].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1cb8fc))
                return;
            goto L1cb8fc;
        }
    L1cbaac:
        r[2].ud[0] = sx(w.randomMapCount);
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sd(r[19].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cb8ec))
                    return;
                goto L1cb8ec;
            }
        }
        r[4] = {};
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1c61c0, 0x1cbad8)) // joinRoom
            return;
    L1cbad8:
        goto L1cbdc8;
    L1cbae0:
        r[18] = {};
        r[19] = {};
        goto L1cbdc0;
    L1cbaf0:
        if (call.callGuest(8, 0x1046f8, 0x1cbaf8)) // rand
            return;
    L1cbaf8:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cbb2c)) // fptosi
            return;
    L1cbb2c:
        r[16].ud[0] = sx(r[2].uw[0] + 0x3);
        if (call.callGuest(8, 0x1046f8, 0x1cbb38)) // rand
            return;
    L1cbb38:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cbb6c)) // fptosi
            return;
    L1cbb6c:
        r[17].ud[0] = sx(r[2].uw[0] + 0x3);
        if (call.callGuest(8, 0x1046f8, 0x1cbb78)) // rand
            return;
    L1cbb78:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x10;
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cbbb4)) // fptosi
            return;
    L1cbbb4:
        r[22] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1cbbc0)) // rand
            return;
    L1cbbc0:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x10;
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cbbfc)) // fptosi
            return;
    L1cbbfc:
        r[5] = r[2];
        r[4] = r[22];
        r[6] = r[16];
        r[7] = r[17];
        r[8].ud[0] = sx(w.randomMapCount);
        if (call.callGuest(8, 0x1c53c0, 0x1cbc18)) // buildRoom
            return;
    L1cbc18:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(w.randomMapCount);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b20;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[22].uw[0];
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b24;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[5].uw[0];
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b28;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[16].uw[0];
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b2c;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[17].uw[0];
            r[2].ud[0] = sx(w.randomMapCount);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.randomMapCount = r[2].uw[0];
            r[23].ud[0] = sx(0xffffffff);
            r[22].ud[0] = 0x2710;
            r[18] = {};
            goto L1cbd80;
        L1cbc8c:
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b18;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b10;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[7].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[18].uw[0] << 4);
            r[4].ud[0] = 0x1d60000;
            r[4].ud[0] = 0x1d65b28;
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
            r[4].ud[0] = 0x1d60000;
            r[4].ud[0] = 0x1d65b20;
            r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
            r[16].ud[0] = sx(r[7].uw[0] - r[4].uw[0]);
            r[4].ud[0] = 0x1d60000;
            r[4].ud[0] = 0x1d65b1c;
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
            r[4].ud[0] = 0x1d60000;
            r[4].ud[0] = 0x1d65b14;
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b2c;
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b24;
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[17].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[16].uw[0]);
            r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[17].uw[0], r[17].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            if (call.callGuest(8, 0x1103f0, 0x1cbd50)) // litodp
                return;
        L1cbd50:
            r[4] = r[2];
            if (call.callGuest(8, 0x11db30, 0x1cbd5c)) // sqrt
                return;
        L1cbd5c:
            r[4] = r[2];
            if (call.callGuest(8, 0x1104a8, 0x1cbd68)) // dptoli
                return;
        L1cbd68:
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[23] = r[18];
                r[22] = r[2];
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1cbd80:
            r[3].ud[0] = sx(w.randomMapCount);
            r[4].ud[0] = sx(r[3].uw[0] - 0x1);
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cbc8c))
                    return;
                goto L1cbc8c;
            }
            r[5] = r[23];
            if (call.callGuest(8, 0x1c61c0, 0x1cbda0)) // joinRoom
                return;
        L1cbda0:
            r[18].ud[0] = 1;
        }
        else
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            r[2].ud[0] = sd(r[19].ud[0]) < 512 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[18] = r[3];
            }
        }
    L1cbdc0:
        if (r[18].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1cbaf0))
                return;
            goto L1cbaf0;
        }
    L1cbdc8:
        r[3].ud[0] = sx(w.randomMapCount);
        r[2].ud[0] = sx(r[30].uw[0] - 0x1);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = sd(r[19].ud[0]) < 512 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cbae0))
                    return;
                goto L1cbae0;
            }
        }
        if (call.callGuest(8, 0x1c6a40, 0x1cbdf0)) // setRoomObject
            return;
    L1cbdf0:
        if (r[20].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1c6d70, 0x1cbe00)) // setRoomDivid
                return;
        }
    L1cbe00:
        if (r[20].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1c72a0, 0x1cbe10)) // setUnderDungeonStart
                return;
        L1cbe10:
        }
        else
        {
            if (call.callGuest(8, 0x1c72a0, 0x1cbe20)) // setUnderDungeonStart
                return;
        }
    L1cbe20:
        if (r[20].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1c7530, 0x1cbe30)) // setStair
                return;
        }
    L1cbe30:
        if (call.callGuest(8, 0x1c5550, 0x1cbe38)) // mapPartsFilter
            return;
    L1cbe38:
        r[2].ud[0] = sx(w.randomMapCount);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x49b0) = r[2].uw[0];
        r[4].ud[0] = sx(r[21].uw[0] + 0x3558);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        r[2].ud[0] = 0x1d60000;
        r[5].ud[0] = 0x1d65b20;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x1033b0, 0x1cbe64)) // memcpy
            return;
    L1cbe64:
        r[3] = {};
        goto L1cbef4;
    L1cbe70:
        r[2] = {};
        goto L1cbee4;
    L1cbe7c:
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[5].uw[0] << 3);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[6].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56da0;
        r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(r[5].uw[0] << 4);
        r[5].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63b0) = r[4].uw[0];
        r[4].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56da4;
        r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63ac) = r[4].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1cbee4:
        r[4].ud[0] = sd(r[2].ud[0]) < 20 ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cbe7c))
                return;
            goto L1cbe7c;
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1cbef4:
        r[2].ud[0] = sd(r[3].ud[0]) < 20 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cbe70))
                return;
            goto L1cbe70;
        }
        r[3].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4] = r[21];
            if (call.callGuest(8, 0x1c9020, 0x1cbf1c)) // CDungeonMap::buildDummyModel
                return;
        }
    L1cbf1c:
        if (call.callGuest(8, 0x1046f8, 0x1cbf24)) // rand
            return;
    L1cbf24:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1cbf58)) // fptosi
            return;
    L1cbf58:
        r[1].ud[0] = sd(r[2].ud[0]) < 51 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (r[20].ud[0] != 0)
            {
                r[4] = r[21];
                if (call.callGuest(8, 0x1c95d0, 0x1cbf78)) // CDungeonMap::GetRoomLinkInfo
                    return;
            }
        }
    L1cbf78:
        if (r[20].ud[0] != 0)
        {
            r[4] = r[21];
            if (call.callGuest(8, 0x1ca480, 0x1cbf8c)) // CDungeonMap::BuildCharaSpecialParts
                return;
        }
    L1cbf8c:
        r[4].ud[0] = sx(world().dunNumber);
        r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29bf70;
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
                case 0x1cbfb8: goto L1cbfb8;
                case 0x1cc010: goto L1cc010;
                case 0x1cbfc8: goto L1cbfc8;
                case 0x1cbfd8: goto L1cbfd8;
                case 0x1cbfe8: goto L1cbfe8;
                case 0x1cbff8: goto L1cbff8;
                case 0x1cc008: goto L1cc008;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1cbfb8:
            r[2].ud[0] = 0xc3;
            DC_FIELD(DngMap, gateKeyNo, call.ram, r[21].uw[0]) = r[2].uw[0];
            goto L1cc010;
        L1cbfc8:
            r[2].ud[0] = 0xc9;
            DC_FIELD(DngMap, gateKeyNo, call.ram, r[21].uw[0]) = r[2].uw[0];
            goto L1cc010;
        L1cbfd8:
            r[2].ud[0] = 0xca;
            DC_FIELD(DngMap, gateKeyNo, call.ram, r[21].uw[0]) = r[2].uw[0];
            goto L1cc010;
        L1cbfe8:
            r[2].ud[0] = 0xcb;
            DC_FIELD(DngMap, gateKeyNo, call.ram, r[21].uw[0]) = r[2].uw[0];
            goto L1cc010;
        L1cbff8:
            r[2].ud[0] = 0xcc;
            DC_FIELD(DngMap, gateKeyNo, call.ram, r[21].uw[0]) = r[2].uw[0];
            goto L1cc010;
        L1cc008:
            r[2].ud[0] = 0xce;
            DC_FIELD(DngMap, gateKeyNo, call.ram, r[21].uw[0]) = r[2].uw[0];
        }
    L1cc010:
        r[3].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x1046f8, 0x1cc028)) // rand
                return;
        L1cc028:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40400000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1cc05c)) // fptosi
                return;
        L1cc05c:
            r[3].ud[0] = 0x280000;
            r[5].ud[0] = 0x27a090;
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[3].ud[0] = dword(call, r[5].uw[0]);
            f[0] = randomMapChoices(call.ram).choice2;
            dword(call, r[4].uw[0]) = r[3].ud[0];
            word(call, r[4].uw[0] + 0x8) = f[0];
            if (sd(r[2].ud[0]) < 0)
                goto L1cc08c;
            r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
            L1cc08c:
                r[2] = {};
            }
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
            DC_FIELD(DngMap, gateKeyNo, call.ram, r[21].uw[0]) = r[2].uw[0];
        }
        r[4] = r[21];
        if (call.callGuest(8, 0x1ca240, 0x1cc0ac)) // CDungeonMap::SetUnderLoad
            return;
    L1cc0ac:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bf50;
        if (call.callGuest(8, 0x104698, 0x1cc0bc)) // printf
            return;
    L1cc0bc:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1cb670, 0x1cb6b8, 0x1cb6e4, 0x1cb6f4, 0x1cb700, 0x1cb748, 0x1cb79c, 0x1cb7d8, 0x1cb870, 0x1cb81c,
               0x1cb810, 0x1cb904, 0x1cb938, 0x1cb944, 0x1cb978, 0x1cb984, 0x1cb9c0, 0x1cb9cc, 0x1cba08, 0x1cba24,
               0x1cb8fc, 0x1cb8ec, 0x1cbad8, 0x1cbaf8, 0x1cbb2c, 0x1cbb38, 0x1cbb6c, 0x1cbb78, 0x1cbbb4, 0x1cbbc0,
               0x1cbbfc, 0x1cbc18, 0x1cbd50, 0x1cbd5c, 0x1cbd68, 0x1cbc8c, 0x1cbda0, 0x1cbaf0, 0x1cbae0, 0x1cbdf0,
               0x1cbe00, 0x1cbe10, 0x1cbe20, 0x1cbe30, 0x1cbe38, 0x1cbe64, 0x1cbe7c, 0x1cbe70, 0x1cbf1c, 0x1cbf24,
               0x1cbf58, 0x1cbf78, 0x1cbf8c, 0x1cbfb8, 0x1cc010, 0x1cbfc8, 0x1cbfd8, 0x1cbfe8, 0x1cbff8, 0x1cc008,
               0x1cc028, 0x1cc05c, 0x1cc0ac, 0x1cc0bc);

    // void CDungeonMap::DrawMap(CCameraFollow *, CFrameVu1 *): the floor's map drawn.
    DC_ROUTINE(0x1c2690, "DrawMap__11CDungeonMapFP13CCameraFollowP9CFrameVu1", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xc0}, {30, 0xb0}, {23, 0xa0}, {22, 0x90},
                                                                    {21, 0x80}, {20, 0x70}, {19, 0x60}, {18, 0x50},
                                                                    {17, 0x40}, {16, 0x30}};
        switch (call.from)
        {
        case 0x1c26f8: goto L1c26f8;
        case 0x1c2708: goto L1c2708;
        case 0x1c2760: goto L1c2760;
        case 0x1c2770: goto L1c2770;
        case 0x1c2788: goto L1c2788;
        case 0x1c27a0: goto L1c27a0;
        case 0x1c27c8: goto L1c27c8;
        case 0x1c2848: goto L1c2848;
        case 0x1c2994: goto L1c2994;
        case 0x1c29a4: goto L1c29a4;
        case 0x1c2b18: goto L1c2b18;
        case 0x1c2ad0: goto L1c2ad0;
        case 0x1c2b48: goto L1c2b48;
        case 0x1c2b54: goto L1c2b54;
        case 0x1c2bc4: goto L1c2bc4;
        case 0x1c2bec: goto L1c2bec;
        case 0x1c2c0c: goto L1c2c0c;
        case 0x1c2c60: goto L1c2c60;
        case 0x1c2d64: goto L1c2d64;
        case 0x1c2d80: goto L1c2d80;
        case 0x1c2db4: goto L1c2db4;
        case 0x1c2dc8: goto L1c2dc8;
        case 0x1c2e38: goto L1c2e38;
        case 0x1c2d54: goto L1c2d54;
        case 0x1c2e90: goto L1c2e90;
        case 0x1c2c40: goto L1c2c40;
        case 0x1c2c28: goto L1c2c28;
        case 0x1c27f0: goto L1c27f0;
        case 0x1c27e4: goto L1c27e4;
        case 0x1c2f40: goto L1c2f40;
        case 0x1c2f54: goto L1c2f54;
        case 0x1c2f68: goto L1c2f68;
        default: break;
        }
        call.open(0x260, saves);
        word(call, call.sp() + 0x2c) = f[27];
        word(call, call.sp() + 0x28) = f[26];
        word(call, call.sp() + 0x24) = f[25];
        word(call, call.sp() + 0x20) = f[24];
        word(call, call.sp() + 0x1c) = f[23];
        word(call, call.sp() + 0x18) = f[22];
        word(call, call.sp() + 0x14) = f[21];
        word(call, call.sp() + 0x10) = f[20];
        r[21] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x124670, 0x1c26f8)) // CCamera::GetPos
            return;
    L1c26f8:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x1246a0, 0x1c2708)) // CCamera::GetRef
            return;
    L1c2708:
        f[1] = word(call, call.sp() + 0x140);
        f[0] = word(call, call.sp() + 0x120);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x130) = f[0];
        r[2].ud[0] = sx(call.sp() + 0x144);
        f[1] = word(call, r[2].uw[0]);
        f[0] = word(call, call.sp() + 0x124);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x134) = f[0];
        r[2].ud[0] = sx(call.sp() + 0x148);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x128);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(call.sp() + 0x138);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x13c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x121648, 0x1c2760)) // sceVu0Normalize
            return;
    L1c2760:
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5].ud[0] = sx(r[16].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c2770)) // sceVu0CopyVector
            return;
    L1c2770:
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x160);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c2788)) // fptosi
            return;
    L1c2788:
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x168);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c27a0)) // fptosi
            return;
    L1c27a0:
        r[2].ud[0] = sx(w.dunNumber);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x279d50;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x1c1e70, 0x1c27c8)) // CDungeonMap::ClearNPC_Cash
            return;
    L1c27c8:
        r[3].ud[0] = 0x2710;
        f[0] = r[3].uw[0];
        f[22] = bozo::ps2f::fromInt(f[0]);
        r[16] = {};
        goto L1c2ef0;
    L1c27e4:
        r[22] = {};
        goto L1c2ee0;
    L1c27f0:
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = r[22].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[23] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x120);
        f[21] = bozo::fsub(call.ctx, f[23], f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[24] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(call.sp() + 0x128);
        f[0] = word(call, r[2].uw[0]);
        f[25] = bozo::fsub(call.ctx, f[24], f[0]);
        word(call, call.sp() + 0x180) = f[21];
        word(call, call.sp() + 0x184) = 0;
        word(call, call.sp() + 0x188) = f[25];
        word(call, call.sp() + 0x18c) = 0;
        r[4].ud[0] = sx(call.sp() + 0x180);
        if (call.callGuest(8, 0x123560, 0x1c2848)) // DistVector
            return;
    L1c2848:
        f[20] = f[0];
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] << 4);
        r[4].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63a8) = f[0];
        r[19].ud[0] = sx(r[4].uw[0] + 0x1c58);
        r[19].ud[0] = sx(r[19].uw[0] + 0x7ff8);
        r[5].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x63a4) = 0;
        }
        else
        {
            r[3].ud[0] = 0x3b;
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(world().dunStatus);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[3].uw[0])));
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[22]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1c28ec;
                    }
                    f[22] = f[20];
                    word(call, call.sp() + 0x170) = f[23];
                    word(call, call.sp() + 0x174) = 0;
                    word(call, call.sp() + 0x178) = f[24];
                    r[3].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0x17c) = r[3].uw[0];
                    r[3].ud[0] = 0x41;
                    word(call, call.sp() + 0xe0) = r[3].uw[0];
                }
            }
        L1c28ec:
            r[3].ud[0] = sx(word(call, r[19].uw[0]));
            r[4].ud[0] = 0x4b;
            if (r[3].ud[0] == r[4].ud[0])
            {
                {
                    const bool c = bozo::ps2f::lt(f[20], f[22]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1c2928;
                }
                f[22] = f[20];
                word(call, call.sp() + 0x170) = f[23];
                word(call, call.sp() + 0x174) = 0;
                word(call, call.sp() + 0x178) = f[24];
                r[3].ud[0] = 0x3f800000;
                word(call, call.sp() + 0x17c) = r[3].uw[0];
                word(call, call.sp() + 0xe0) = r[4].uw[0];
            }
        L1c2928:
            r[3].ud[0] = 0x43200000;
            f[1] = r[3].uw[0];
            f[0] = DC_FIELD(DngMap, viewLevel, call.ram, r[21].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1c2954;
            }
            r[5] = {};
            goto L1c2a38;
        L1c2954:
            f[0] = word(call, call.sp() + 0x130);
            f[0] = bozo::fsub(call.ctx, f[21], f[0]);
            word(call, call.sp() + 0x140) = f[0];
            r[2].ud[0] = sx(call.sp() + 0x144);
            word(call, r[2].uw[0]) = 0;
            r[2].ud[0] = sx(call.sp() + 0x138);
            f[0] = word(call, r[2].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[25], f[0]);
            r[2].ud[0] = sx(call.sp() + 0x148);
            word(call, r[2].uw[0]) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x14c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x140);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x1c2994)) // sceVu0Normalize
                return;
        L1c2994:
            r[4].ud[0] = sx(call.sp() + 0x150);
            r[5].ud[0] = sx(call.sp() + 0x140);
            if (call.callGuest(8, 0x121620, 0x1c29a4)) // sceVu0InnerProduct
                return;
        L1c29a4:
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(world().dunStatus);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[3].uw[0])));
            r[3].ud[0] = 5;
            if (r[6].ud[0] == r[3].ud[0])
            {
                r[4].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = 0x2c;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = 0x3f800000;
                    f[0] = r[3].uw[0];
                }
            }
            f[1] = 0;
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c2a0c;
            }
            r[3].ud[0] = 0x43200000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1c2a0c;
            }
            r[5] = {};
        L1c2a0c:
            r[4].ud[0] = sx(word(call, r[19].uw[0]));
            r[3].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 44 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = 5;
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = 1;
                    }
                }
            }
        L1c2a38:
            r[4].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x63a4) = r[5].uw[0];
            r[6].ud[0] = sx(word(call, r[19].uw[0]));
            r[3].ud[0] = sx(0xffffffff);
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = sx(r[4].uw[0] + 0x1c5c);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x7ff8);
                    word(call, call.sp() + 0x100) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0x100));
                    r[3].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = sx(r[6].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    half(call, r[2].uw[0] + 0x590) = static_cast<uint16_t>(r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[19].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[3].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    word(call, r[3].uw[0] + 0x580) = f[23];
                    word(call, r[3].uw[0] + 0x584) = 0;
                    word(call, r[3].uw[0] + 0x588) = f[24];
                    r[2].ud[0] = 0x3f800000;
                    word(call, r[3].uw[0] + 0x58c) = r[2].uw[0];
                    r[17] = {};
                    goto L1c2b1c;
                L1c2ad0:
                    r[2].ud[0] = 0x1330;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x3040));
                    r[2].ud[0] = sx(word(call, r[19].uw[0]));
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        f[13] = 0;
                        r[4] = r[21];
                        r[5] = r[17];
                        f[12] = f[23];
                        f[14] = f[24];
                        r[2].ud[0] = sx(word(call, call.sp() + 0x100));
                        r[6].ud[0] = sx(word(call, r[2].uw[0]));
                        if (call.callGuest(8, 0x1c1eb0, 0x1c2b18)) // CDungeonMap::ReservNPC_Draw
                            return;
                    }
                L1c2b18:
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L1c2b1c:
                    r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1c2ad0))
                            return;
                        goto L1c2ad0;
                    }
                    r[2].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = sx(call.sp() + 0x1a0);
                        if (call.callGuest(8, 0x12dd30, 0x1c2b48)) // MGGetAmbient
                            return;
                    L1c2b48:
                        r[4].ud[0] = sx(call.sp() + 0x190);
                        if (call.callGuest(8, 0x12dd30, 0x1c2b54)) // MGGetAmbient
                            return;
                    L1c2b54:
                        r[2].ud[0] = 0x43f00000;
                        f[0] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1c2b80;
                        }
                        r[2].ud[0] = 0x43000000;
                        word(call, call.sp() + 0x19c) = r[2].uw[0];
                        goto L1c2bb8;
                    L1c2b80:
                        r[2].ud[0] = 0x43000000;
                        f[1] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[20], f[0]);
                        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[2].ud[0] = sx(call.sp() + 0x19c);
                        word(call, r[2].uw[0]) = f[1];
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1c2bb8;
                        }
                        word(call, r[2].uw[0]) = 0;
                    L1c2bb8:
                        r[4].ud[0] = sx(call.sp() + 0x190);
                        if (call.callGuest(8, 0x12dd00, 0x1c2bc4)) // MGSetAmbient
                            return;
                    }
                L1c2bc4:
                    r[3].ud[0] = sx(word(call, r[19].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x490);
                    if (call.callGuest(8, 0x1c16d0, 0x1c2bec)) // CDungeonParts::Draw
                        return;
                L1c2bec:
                    r[3].ud[0] = sx(world().dunStatus);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[3].uw[0])));
                    r[3].ud[0] = 4;
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = sx(call.sp() + 0x1a0);
                        if (call.callGuest(8, 0x12dd00, 0x1c2c0c)) // MGSetAmbient
                            return;
                    }
                L1c2c0c:
                    r[1].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(world().debugStatus.setting18);
                    if (r[3].ud[0] != 0)
                    {
                        r[30] = {};
                        goto L1c2eb0;
                    L1c2c28:
                        r[3].ud[0] = sx(word(call, r[19].uw[0]));
                        if (r[3].ud[0] == r[6].ud[0])
                        {
                            r[17] = {};
                            goto L1c2e94;
                        L1c2c40:
                            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
                            r[2].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x2)));
                            f[0] = r[2].uw[0];
                            f[12] = bozo::ps2f::fromInt(f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1c2c60)) // fptosi
                                return;
                        L1c2c60:
                            r[3].ud[0] = sx(word(call, call.sp() + 0x100));
                            r[3].ud[0] = sx(word(call, r[3].uw[0]));
                            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[1].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                r[6].ud[0] = sx(r[6].uw[0] - 0x4);
                            }
                            r[3].ud[0] = 1;
                            word(call, call.sp() + 0xf0) = r[3].uw[0];
                            r[3].ud[0] = 4;
                            r[6].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
                            r[3].ud[0] = sx(r[6].uw[0] << 4);
                            r[6].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
                            r[3].ud[0] = sx(r[6].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 1);
                            f[0] = r[3].uw[0];
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            f[0] = gpWord(call, -0x7f50);
                            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[3].ud[0] = 0x43340000;
                            f[0] = r[3].uw[0];
                            f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
                            r[3].ud[0] = sx(word(call, call.sp() + 0xd0));
                            r[6].ud[0] = sx(r[23].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[17].uw[0] << 1);
                            r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 3);
                            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                            f[0] = word(call, r[6].uw[0] + 0x4);
                            r[3].ud[0] = 0x41200000;
                            f[1] = r[3].uw[0];
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0x230) = f[0];
                            f[0] = word(call, r[6].uw[0] + 0x8);
                            f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = word(call, r[6].uw[0] + 0xc);
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0x240) = f[0];
                            f[0] = word(call, r[6].uw[0] + 0x10);
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[3].ud[0] = sx(call.sp() + 0x23c);
                            word(call, r[3].uw[0]) = f[0];
                            f[0] = word(call, r[6].uw[0] + 0x18);
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[6].ud[0] = sx(call.sp() + 0x24c);
                            word(call, r[6].uw[0]) = f[0];
                            f[0] = word(call, r[3].uw[0]);
                            word(call, call.sp() + 0x234) = f[0];
                            f[0] = word(call, call.sp() + 0x240);
                            word(call, call.sp() + 0x244) = f[0];
                            f[0] = word(call, call.sp() + 0x230);
                            word(call, call.sp() + 0x238) = f[0];
                            f[0] = word(call, r[6].uw[0]);
                            word(call, call.sp() + 0x248) = f[0];
                            r[18] = {};
                            goto L1c2e48;
                        L1c2d54:
                            r[20].ud[0] = sx(r[18].uw[0] << 2);
                            f[12] = f[20];
                            if (call.callGuest(8, 0x11d8a0, 0x1c2d64)) // sinf
                                return;
                        L1c2d64:
                            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                            f[26] = word(call, r[2].uw[0] + 0x240);
                            f[1] = f[26] ^ 0x80000000;
                            f[25] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[12] = f[20];
                            if (call.callGuest(8, 0x11d6b0, 0x1c2d80)) // cosf
                                return;
                        L1c2d80:
                            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                            f[27] = word(call, r[2].uw[0] + 0x230);
                            f[0] = bozo::fmul(call.ctx, f[27], f[0]);
                            f[0] = bozo::fsub(call.ctx, f[25], f[0]);
                            r[2].ud[0] = sx(r[18].uw[0] << 4);
                            word(call, call.sp() + 0x110) = r[2].uw[0];
                            r[2].ud[0] = sx(word(call, call.sp() + 0x110));
                            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                            r[20].ud[0] = sx(r[2].uw[0] + 0x1b0);
                            word(call, r[20].uw[0]) = f[0];
                            f[12] = f[20];
                            if (call.callGuest(8, 0x11d8a0, 0x1c2db4)) // sinf
                                return;
                        L1c2db4:
                            f[1] = f[27] ^ 0x80000000;
                            f[25] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[12] = f[20];
                            if (call.callGuest(8, 0x11d6b0, 0x1c2dc8)) // cosf
                                return;
                        L1c2dc8:
                            f[0] = bozo::fmul(call.ctx, f[26], f[0]);
                            f[0] = bozo::fadd(call.ctx, f[25], f[0]);
                            r[2].ud[0] = sx(word(call, call.sp() + 0x110));
                            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                            r[4].ud[0] = sx(r[3].uw[0] + 0x1b8);
                            word(call, r[4].uw[0]) = f[0];
                            r[2].ud[0] = 0xffffffffbf800000ull;
                            f[1] = r[2].uw[0];
                            f[0] = word(call, r[20].uw[0]);
                            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                            word(call, r[20].uw[0]) = f[0];
                            f[0] = bozo::fadd(call.ctx, f[0], f[23]);
                            word(call, r[20].uw[0]) = f[0];
                            r[2].ud[0] = 0x40000000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fadd(call.ctx, f[0], f[21]);
                            word(call, r[3].uw[0] + 0x1b4) = f[0];
                            f[0] = word(call, r[4].uw[0]);
                            f[0] = bozo::fadd(call.ctx, f[0], f[24]);
                            word(call, r[4].uw[0]) = f[0];
                            r[2].ud[0] = 0x3f800000;
                            word(call, r[3].uw[0] + 0x1bc) = r[2].uw[0];
                            r[4].ud[0] = sx(r[3].uw[0] + 0x1f0);
                            r[5] = r[20];
                            r[6] = {};
                            if (call.callGuest(8, 0x12e290, 0x1c2e38)) // MGRotTransPers
                                return;
                        L1c2e38:
                            if (r[2].ud[0] == 0)
                            {
                                word(call, call.sp() + 0xf0) = 0;
                            }
                            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                        L1c2e48:
                            r[3].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
                            if (r[3].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1c2d54))
                                    return;
                                goto L1c2d54;
                            }
                            r[3].ud[0] = sx(word(call, call.sp() + 0xf0));
                            if (r[3].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x40;
                                dword(call, call.sp()) = r[2].ud[0];
                                r[4].ud[0] = 0;
                                r[5].ud[0] = sx(call.sp() + 0x1f0);
                                r[6].ud[0] = sx(call.sp() + 0x200);
                                r[7].ud[0] = sx(call.sp() + 0x210);
                                r[8].ud[0] = sx(call.sp() + 0x220);
                                r[9].ud[0] = 0x80;
                                r[10] = {};
                                r[11] = {};
                                if (call.callGuest(8, 0x15ded0, 0x1c2e90)) // setColSprite
                                    return;
                            }
                        L1c2e90:
                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        L1c2e94:
                            r[3].ud[0] = sx(word(call, call.sp() + 0xd0));
                            r[3].ud[0] = sx(r[23].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x1)));
                            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                            if (r[3].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1c2c40))
                                    return;
                                goto L1c2c40;
                            }
                        }
                        r[30].ud[0] = sx(r[30].uw[0] + 0x1);
                    L1c2eb0:
                        r[3].ud[0] = sx(r[30].uw[0] << 2);
                        r[6].ud[0] = sx(r[3].uw[0] + r[30].uw[0]);
                        r[3].ud[0] = sx(r[6].uw[0] << 2);
                        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                        r[23].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(word(call, call.sp() + 0xd0));
                        r[3].ud[0] = sx(r[3].uw[0] + r[23].uw[0]);
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
                        r[3].ud[0] = sx(0xffffffff);
                        if (r[6].ud[0] != r[3].ud[0])
                        {
                            if (call.checkpoint(32, 0x1c2c28))
                                return;
                            goto L1c2c28;
                        }
                    }
                }
            }
        }
        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
    L1c2ee0:
        r[3].ud[0] = sd(r[22].ud[0]) < 20 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c27f0))
                return;
            goto L1c27f0;
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c2ef0:
        r[3].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c27e4))
                return;
            goto L1c27e4;
        }
        r[3].ud[0] = 0x2710;
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1c2f68;
        }
        r[2].ud[0] = 0x41200000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x43fa0000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x258);
        r[5].ud[0] = sx(call.sp() + 0x25c);
        r[6].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x15ac00, 0x1c2f40)) // SndGetVolPan
            return;
    L1c2f40:
        r[4].ud[0] = sx(word(call, call.sp() + 0xe0));
        f[12] = word(call, call.sp() + 0x258);
        r[5] = {};
        if (call.callGuest(8, 0x15aab0, 0x1c2f54)) // SndSetSeVolf
            return;
    L1c2f54:
        r[4].ud[0] = sx(word(call, call.sp() + 0xe0));
        f[12] = word(call, call.sp() + 0x25c);
        r[5] = {};
        if (call.callGuest(8, 0x15ab10, 0x1c2f68)) // SndSetSePanf
            return;
    L1c2f68:
        f[27] = word(call, call.sp() + 0x2c);
        f[26] = word(call, call.sp() + 0x28);
        f[25] = word(call, call.sp() + 0x24);
        f[24] = word(call, call.sp() + 0x20);
        f[23] = word(call, call.sp() + 0x1c);
        f[22] = word(call, call.sp() + 0x18);
        f[21] = word(call, call.sp() + 0x14);
        f[20] = word(call, call.sp() + 0x10);
        call.close(0x260, saves);
    }
    DC_RESUMES(0x1c2690, 0x1c26f8, 0x1c2708, 0x1c2760, 0x1c2770, 0x1c2788, 0x1c27a0, 0x1c27c8, 0x1c2848, 0x1c2994,
               0x1c29a4, 0x1c2b18, 0x1c2ad0, 0x1c2b48, 0x1c2b54, 0x1c2bc4, 0x1c2bec, 0x1c2c0c, 0x1c2c60, 0x1c2d64,
               0x1c2d80, 0x1c2db4, 0x1c2dc8, 0x1c2e38, 0x1c2d54, 0x1c2e90, 0x1c2c40, 0x1c2c28, 0x1c27f0, 0x1c27e4,
               0x1c2f40, 0x1c2f54, 0x1c2f68);

    // int CDungeonMap::CheckAtra(float *, float): whether an Atla is near a place.
    DC_ROUTINE(0x1c7fa0, "CheckAtra__11CDungeonMapFPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c801c: goto L1c801c;
        case 0x1c7fec: goto L1c7fec;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        f[20] = f[12];
        r[2].ud[0] = sx(w.dunNumber);
        r[2].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[18] = {};
            goto L1c803c;
        L1c7fec:
            r[2].ud[0] = sx(r[18].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x436c));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[3].uw[0] + 0x3c88);
                r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                r[5] = r[16];
                if (call.callGuest(8, 0x123590, 0x1c801c)) // DistVector
                    return;
            L1c801c:
                {
                    const bool c = bozo::ps2f::lt(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1c8038;
                }
                r[2] = {};
                goto L1c8058;
            }
        L1c8038:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1c803c:
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c7fec))
                    return;
                goto L1c7fec;
            }
            r[2].ud[0] = 1;
        }
    L1c8058:
        f[20] = word(call, call.sp());
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c7fa0, 0x1c801c, 0x1c7fec);

    // void CDungeonMap::buildEventData(int, int, int): the floor's events built (by dunNumber).
    DC_ROUTINE(0x1c8540, "buildEventData__11CDungeonMapFiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c85a0: goto L1c85a0;
        case 0x1c85d4: goto L1c85d4;
        case 0x1c8604: goto L1c8604;
        case 0x1c8620: goto L1c8620;
        case 0x1c8644: goto L1c8644;
        case 0x1c8668: goto L1c8668;
        case 0x1c8684: goto L1c8684;
        case 0x1c86f0: goto L1c86f0;
        case 0x1c8708: goto L1c8708;
        case 0x1c873c: goto L1c873c;
        case 0x1c8770: goto L1c8770;
        case 0x1c8794: goto L1c8794;
        case 0x1c87e0: goto L1c87e0;
        case 0x1c85e0: goto L1c85e0;
        case 0x1c8800: goto L1c8800;
        case 0x1c8814: goto L1c8814;
        case 0x1c8848: goto L1c8848;
        case 0x1c8878: goto L1c8878;
        case 0x1c8894: goto L1c8894;
        case 0x1c88b8: goto L1c88b8;
        case 0x1c88dc: goto L1c88dc;
        case 0x1c8900: goto L1c8900;
        case 0x1c880c: goto L1c880c;
        case 0x1c8930: goto L1c8930;
        case 0x1c8960: goto L1c8960;
        case 0x1c897c: goto L1c897c;
        case 0x1c89a0: goto L1c89a0;
        case 0x1c89c4: goto L1c89c4;
        case 0x1c8a00: goto L1c8a00;
        case 0x1c8a7c: goto L1c8a7c;
        case 0x1c8ad0: goto L1c8ad0;
        case 0x1c8adc: goto L1c8adc;
        case 0x1c8b4c: goto L1c8b4c;
        case 0x1c893c: goto L1c893c;
        default: break;
        }
        call.open(0xe0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[7];
        r[3].ud[0] = 1;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[19] = {};
            if (r[16].ud[0] == 0)
            {
                r[19] = r[3];
            }
            r[20] = {};
            if (call.callGuest(8, 0x1046f8, 0x1c85a0)) // rand
                return;
        L1c85a0:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40800000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c85d4)) // fptosi
                return;
        L1c85d4:
            r[23].ud[0] = sx(r[2].uw[0] + 0x1);
            goto L1c87e4;
        L1c85e0:
            r[4].ud[0] = sx(r[18].uw[0] + 0x1c58);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
            r[5] = {};
            r[6] = {};
            r[7].ud[0] = 0x14;
            r[8] = r[7];
            r[9].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x1c03c0, 0x1c8604)) // SearchiDoPutArea
                return;
        L1c8604:
            r[21].ud[0] = 1;
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x1c7ee0, 0x1c8620)) // CDungeonMap::CheckTreasureBox
                return;
        L1c8620:
            if (r[2].ud[0] == 0)
            {
                r[21] = {};
            }
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x1c7fa0, 0x1c8644)) // CDungeonMap::CheckAtra
                return;
        L1c8644:
            if (r[2].ud[0] == 0)
            {
                r[21] = {};
            }
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x1c79f0, 0x1c8668)) // CDungeonMap::CheckTrapCircle
                return;
        L1c8668:
            if (r[2].ud[0] != 0)
            {
                r[21] = {};
            }
            if (r[21].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1046f8, 0x1c8684)) // rand
                    return;
            L1c8684:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x42c80000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x42b00000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1c877c;
                }
                r[2].ud[0] = sd(r[20].ud[0]) < 2 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(w.dunNumber);
                    r[5] = r[17];
                    r[6] = r[19];
                    r[7] = {};
                    if (call.callGuest(8, 0x1bfef0, 0x1c86f0)) // PresetSmallItemNo_Get
                        return;
                L1c86f0:
                    r[21] = r[2];
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[21].ud[0] == r[2].ud[0])
                        goto L1c87e4;
                    if (call.callGuest(8, 0x1046f8, 0x1c8708)) // rand
                        return;
                L1c8708:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[2].ud[0] = 0x40c00000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1c873c)) // fptosi
                        return;
                L1c873c:
                    if (sd(r[2].ud[0]) < 0)
                        goto L1c8750;
                    r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                    L1c8750:
                        r[2].ud[0] = 1;
                    }
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    r[6] = r[21];
                    r[7] = {};
                    r[8] = r[2];
                    if (call.callGuest(8, 0x1c8240, 0x1c8770)) // CDungeonMap::SetTreasureBox
                        return;
                L1c8770:
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                    goto L1c87e4;
                }
            L1c877c:
                r[4].ud[0] = sx(w.dunNumber);
                r[5] = r[17];
                r[6] = r[19];
                r[7].ud[0] = 1;
                if (call.callGuest(8, 0x1bfef0, 0x1c8794)) // PresetSmallItemNo_Get
                    return;
            L1c8794:
                if (r[16].ud[0] != 0)
                {
                    if (r[20].ud[0] == 0)
                    {
                        r[2].ud[0] = 0xe9;
                    }
                    r[3].ud[0] = 1;
                    if (r[20].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = 0xea;
                    }
                }
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    r[6] = r[2];
                    r[7].ud[0] = 1;
                    r[8] = {};
                    if (call.callGuest(8, 0x1c8240, 0x1c87e0)) // CDungeonMap::SetTreasureBox
                        return;
                L1c87e0:
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                }
            }
        L1c87e4:
            r[2].ud[0] = sx(r[23].uw[0] + 0x3);
            r[2].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c85e0))
                    return;
                goto L1c85e0;
            }
            r[4] = r[18];
            if (call.callGuest(8, 0x1c79b0, 0x1c8800)) // CDungeonMap::initTrapCircle
                return;
        L1c8800:
            r[19] = {};
            goto L1c8904;
        L1c880c:
            if (call.callGuest(8, 0x1046f8, 0x1c8814)) // rand
                return;
        L1c8814:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c8848)) // fptosi
                return;
        L1c8848:
            r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[18].uw[0] + 0x1c58);
                r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                r[5] = {};
                r[6] = {};
                r[7].ud[0] = 0x14;
                r[8] = r[7];
                r[9].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c03c0, 0x1c8878)) // SearchiDoPutArea
                    return;
            L1c8878:
                r[21].ud[0] = 1;
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c7ee0, 0x1c8894)) // CDungeonMap::CheckTreasureBox
                    return;
            L1c8894:
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c7fa0, 0x1c88b8)) // CDungeonMap::CheckAtra
                    return;
            L1c88b8:
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c79f0, 0x1c88dc)) // CDungeonMap::CheckTrapCircle
                    return;
            L1c88dc:
                if (r[2].ud[0] != 0)
                {
                    r[21] = {};
                }
                if (r[21].ud[0] != 0)
                {
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x1c7ab0, 0x1c8900)) // CDungeonMap::SetupTrapCircle
                        return;
                }
            }
        L1c8900:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1c8904:
            r[3].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c880c))
                    return;
                goto L1c880c;
            }
            if (r[16].ud[0] != 0)
            {
                r[20] = {};
                r[4].ud[0] = sx(w.dunNumber);
                r[5] = r[17];
                r[6].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x1c0d20, 0x1c8930)) // BtAtraFloorCyoice
                    return;
            L1c8930:
                r[16] = r[2];
                goto L1c8b80;
            L1c893c:
                r[4].ud[0] = sx(r[18].uw[0] + 0x1c58);
                r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                r[5] = {};
                r[6] = {};
                r[7].ud[0] = 0x14;
                r[8] = r[7];
                r[9].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c03c0, 0x1c8960)) // SearchiDoPutArea
                    return;
            L1c8960:
                r[21].ud[0] = 1;
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c7ee0, 0x1c897c)) // CDungeonMap::CheckTreasureBox
                    return;
            L1c897c:
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c7fa0, 0x1c89a0)) // CDungeonMap::CheckAtra
                    return;
            L1c89a0:
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1c79f0, 0x1c89c4)) // CDungeonMap::CheckTrapCircle
                    return;
            L1c89c4:
                if (r[2].ud[0] != 0)
                {
                    r[21] = {};
                }
                if (r[21].ud[0] != 0)
                {
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x3c88);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x121830, 0x1c8a00)) // sceVu0CopyVector
                        return;
                L1c8a00:
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x4368) = 0;
                    r[2].ud[0] = sx(r[20].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[3].ud[0] = sx(word(call, r[2].uw[0] + 0xc0));
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x4370) = r[3].uw[0];
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x436c) = r[3].uw[0];
                    r[4] = {};
                    goto L1c8ab4;
                L1c8a7c:
                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x72a8));
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[22] = r[4];
                    }
                    else
                    {
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1c8ab4:
                        r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1c8a7c))
                                return;
                            goto L1c8a7c;
                        }
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29bec0;
                        if (call.callGuest(8, 0x104698, 0x1c8ad0)) // printf
                            return;
                    L1c8ad0:
                        r[4].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x101770, 0x1c8adc)) // exit
                            return;
                    }
                L1c8adc:
                    r[4].ud[0] = 3;
                    r[2].ud[0] = sx(r[22].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                    r[17].ud[0] = sx(r[2].uw[0] << 4);
                    r[3].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x72a8) = r[4].uw[0];
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x72a4) = 0;
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x72b0) = r[30].uw[0];
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x72ac) = r[30].uw[0];
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x7288) = r[2].uw[0];
                    r[4].ud[0] = sx(r[3].uw[0] + 0xd68);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x121830, 0x1c8b4c)) // sceVu0CopyVector
                        return;
                L1c8b4c:
                    r[4].ud[0] = 0x41500000;
                    r[3].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x728c) = r[4].uw[0];
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x4280) = r[3].uw[0];
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                }
            L1c8b80:
                r[3].ud[0] = sd(r[20].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1c893c))
                        return;
                    goto L1c893c;
                }
            }
        }
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1c8540, 0x1c85a0, 0x1c85d4, 0x1c8604, 0x1c8620, 0x1c8644, 0x1c8668, 0x1c8684, 0x1c86f0, 0x1c8708,
               0x1c873c, 0x1c8770, 0x1c8794, 0x1c87e0, 0x1c85e0, 0x1c8800, 0x1c8814, 0x1c8848, 0x1c8878, 0x1c8894,
               0x1c88b8, 0x1c88dc, 0x1c8900, 0x1c880c, 0x1c8930, 0x1c8960, 0x1c897c, 0x1c89a0, 0x1c89c4, 0x1c8a00,
               0x1c8a7c, 0x1c8ad0, 0x1c8adc, 0x1c8b4c, 0x1c893c);

    // void CDungeonMap::GetRoomLinkInfo(): the rooms' links read.
    DC_ROUTINE(0x1c95d0, "GetRoomLinkInfo__11CDungeonMapFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c9608: goto L1c9608;
        case 0x1c9640: goto L1c9640;
        case 0x1c9684: goto L1c9684;
        case 0x1c9678: goto L1c9678;
        case 0x1c96fc: goto L1c96fc;
        case 0x1c96f0: goto L1c96f0;
        case 0x1c9790: goto L1c9790;
        case 0x1c97c4: goto L1c97c4;
        case 0x1c9a7c: goto L1c9a7c;
        case 0x1c9bfc: goto L1c9bfc;
        case 0x1c9cf4: goto L1c9cf4;
        case 0x1c9dbc: goto L1c9dbc;
        case 0x1c9e84: goto L1c9e84;
        case 0x1c9aac: goto L1c9aac;
        case 0x1c9aa0: goto L1c9aa0;
        case 0x1c9a90: goto L1c9a90;
        case 0x1c9f48: goto L1c9f48;
        case 0x1c9fd4: goto L1c9fd4;
        case 0x1c9fe8: goto L1c9fe8;
        case 0x1ca01c: goto L1ca01c;
        case 0x1ca08c: goto L1ca08c;
        case 0x1ca0a8: goto L1ca0a8;
        case 0x1ca0cc: goto L1ca0cc;
        case 0x1ca0f0: goto L1ca0f0;
        case 0x1ca124: goto L1ca124;
        case 0x1c9fe0: goto L1c9fe0;
        default: break;
        }
        call.open(0x210, saves);
        r[21] = r[4];
        r[18] = {};
        r[3] = {};
        goto L1c9628;
    L1c9608:
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4264) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1c9628:
        r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9608))
                return;
            goto L1c9608;
        }
        r[5] = {};
        goto L1c965c;
    L1c9640:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d569a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c965c:
        r[2].ud[0] = sd(r[5].ud[0]) < 256 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9640))
                return;
            goto L1c9640;
        }
        r[17] = {};
        r[9] = {};
        goto L1c96d8;
    L1c9678:
        r[8] = {};
        goto L1c96c8;
    L1c9684:
        r[2].ud[0] = sx(r[9].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[9].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[2].ud[0] = 0x1e;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[22] = r[8];
            r[16] = r[9];
        }
        else
        {
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        L1c96c8:
            r[2].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c9684))
                    return;
                goto L1c9684;
            }
        }
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L1c96d8:
        r[2].ud[0] = sd(r[9].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9678))
                return;
            goto L1c9678;
        }
        r[9] = {};
        goto L1c977c;
    L1c96f0:
        r[8] = {};
        goto L1c976c;
    L1c96fc:
        r[2].ud[0] = sx(r[9].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[9].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d56de8;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = r[2].ud[0] & 0x4;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[17].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x80) = r[8].uw[0];
            word(call, r[2].uw[0] + 0x84) = r[9].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[2].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[9].ud[0] = 0x10;
                goto L1c9778;
            }
        }
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1c976c:
        r[2].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c96fc))
                return;
            goto L1c96fc;
        }
    L1c9778:
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L1c977c:
        r[2].ud[0] = sd(r[9].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c96f0))
                return;
            goto L1c96f0;
        }
        if (call.callGuest(8, 0x1046f8, 0x1c9790)) // rand
            return;
    L1c9790:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c97c4)) // fptosi
            return;
    L1c97c4:
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[8].ud[0] = sx(word(call, r[3].uw[0] + 0x80));
        r[9].ud[0] = sx(word(call, r[3].uw[0] + 0x84));
        r[4].ud[0] = 9;
        r[3].ud[0] = sx(r[9].uw[0] << 4);
        r[3].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d569a0;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(r[9].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[9].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56de8;
        r[6].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[6].uw[0]));
        r[4].ud[0] = r[4].ud[0] | 0x400;
        word(call, r[6].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4274) = r[8].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4270) = r[9].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4260) = 0;
        r[4] = {};
        r[7].ud[0] = sx(r[9].uw[0] - 0x1);
        r[6].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[7].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
        r[6].ud[0] = sx(r[7].uw[0] << 3);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56de8;
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[7].ud[0] = r[6].ud[0] & 0x2;
        r[6].ud[0] = 2;
        if (r[7].ud[0] == r[6].ud[0])
        {
            r[4].ud[0] = 1;
        }
        r[7].ud[0] = sx(r[9].uw[0] + 0x1);
        r[6].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[7].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
        r[6].ud[0] = sx(r[7].uw[0] << 3);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56de8;
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[7].ud[0] = r[6].ud[0] & 0x2;
        r[6].ud[0] = 2;
        if (r[7].ud[0] == r[6].ud[0])
        {
            r[4].ud[0] = 8;
        }
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56e34;
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[7].ud[0] = r[6].ud[0] & 0x2;
        r[6].ud[0] = 2;
        if (r[7].ud[0] == r[6].ud[0])
        {
            r[4] = r[6];
        }
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56d9c;
        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = r[3].ud[0] & 0x2;
        r[3].ud[0] = 2;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = 4;
        }
        r[3].ud[0] = 4;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 8;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L1c9a6c;
                    }
                    r[17].ud[0] = 0x24;
                    r[4].ud[0] = sx(r[9].uw[0] - 0x1);
                    r[4].ud[0] = sx(r[4].uw[0] << 4);
                    r[4].ud[0] = sx(r[8].uw[0] + r[4].uw[0]);
                    r[5].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d569a0;
                    r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                    word(call, r[4].uw[0]) = 0;
                    r[4].ud[0] = sx(r[9].uw[0] + 0x1);
                    r[4].ud[0] = sx(r[4].uw[0] << 4);
                    r[4].ud[0] = sx(r[8].uw[0] + r[4].uw[0]);
                    r[5].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d569a0;
                    r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                    word(call, r[4].uw[0]) = r[3].uw[0];
                    goto L1c9a84;
                }
                r[17].ud[0] = 0x25;
                r[3].ud[0] = 0x1d50000;
                r[3].ud[0] = 0x1d569a4;
                r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                word(call, r[3].uw[0]) = 0;
                r[4].ud[0] = 1;
                r[3].ud[0] = 0x1d50000;
                r[3].ud[0] = 0x1d5699c;
                r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                word(call, r[3].uw[0]) = r[4].uw[0];
                goto L1c9a84;
            }
            r[17].ud[0] = 0x26;
            r[3].ud[0] = sx(r[9].uw[0] - 0x1);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = 0x1d569a0;
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[3].uw[0]) = 0;
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(r[9].uw[0] + 0x1);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = 0x1d569a0;
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[3].uw[0]) = r[5].uw[0];
        }
        else
        {
            r[17].ud[0] = 0x27;
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = 0x1d569a4;
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            word(call, r[3].uw[0]) = 0;
            r[4].ud[0] = 1;
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = 0x1d5699c;
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            word(call, r[3].uw[0]) = r[4].uw[0];
            goto L1c9a84;
        L1c9a6c:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bed8;
            if (call.callGuest(8, 0x104698, 0x1c9a7c)) // printf
                return;
        L1c9a7c:
            goto L1ca214;
        }
    L1c9a84:
        r[20].ud[0] = 1;
        goto L1c9f0c;
    L1c9a90:
        r[20] = {};
        r[9].ud[0] = 1;
        goto L1c9f00;
    L1c9aa0:
        r[8].ud[0] = 1;
        goto L1c9ef0;
    L1c9aac:
        r[3].ud[0] = sx(r[9].uw[0] << 4);
        r[3].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d569a0;
        r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[11].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(0xffffffff);
        if (r[11].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 9;
            if (r[11].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = sx(r[9].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[9].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[6].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[6].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[6].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d56de8;
                r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[6].ud[0] = sx(word(call, r[6].uw[0]));
                r[10].ud[0] = r[6].ud[0] & 0x7;
                r[7].ud[0] = 5;
                if (r[10].ud[0] != r[7].ud[0])
                {
                    r[6].ud[0] = 1;
                    if (r[10].ud[0] != r[6].ud[0])
                    {
                        r[6].ud[0] = 2;
                        if (r[10].ud[0] != r[6].ud[0])
                        {
                            goto L1c9b68;
                        }
                        r[19].ud[0] = 0x86;
                        goto L1c9b68;
                    }
                    r[19] = r[7];
                }
                else
                {
                    r[19].ud[0] = 3;
                    goto L1c9b68;
                }
            L1c9b68:
                r[7].ud[0] = sx(r[9].uw[0] - 0x1);
                r[6].ud[0] = sx(r[7].uw[0] << 2);
                r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] << 2);
                r[10].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
                r[6].ud[0] = sx(r[10].uw[0] << 3);
                r[6].ud[0] = sx(r[6].uw[0] + r[10].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] << 1);
                r[6].ud[0] = sx(r[6].uw[0] + r[10].uw[0]);
                r[12].ud[0] = sx(r[6].uw[0] << 2);
                r[6].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d56da0;
                r[6].ud[0] = sx(r[6].uw[0] + r[12].uw[0]);
                r[10].ud[0] = sx(word(call, r[6].uw[0]));
                r[6].ud[0] = sx(0xffffffff);
                if (r[10].ud[0] != r[6].ud[0])
                {
                    r[7].ud[0] = sx(r[7].uw[0] << 4);
                    r[7].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
                    r[10].ud[0] = sx(r[7].uw[0] << 2);
                    r[7].ud[0] = 0x1d50000;
                    r[7].ud[0] = 0x1d569a0;
                    r[14].ud[0] = sx(r[7].uw[0] + r[10].uw[0]);
                    r[7].ud[0] = sx(word(call, r[14].uw[0]));
                    if (r[7].ud[0] == r[6].ud[0])
                    {
                        r[6].ud[0] = 0x1d50000;
                        r[6].ud[0] = 0x1d56de8;
                        r[6].ud[0] = sx(r[6].uw[0] + r[12].uw[0]);
                        r[6].ud[0] = sx(word(call, r[6].uw[0]));
                        r[6].ud[0] = r[19].ud[0] & r[6].ud[0];
                        if (r[6].ud[0] != 0)
                        {
                            r[7] = {};
                            r[10] = {};
                            goto L1c9c44;
                        L1c9bfc:
                            r[6].ud[0] = 0x1d50000;
                            r[6].ud[0] = 0x1d56da8;
                            r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                            r[13].ud[0] = sx(r[10].uw[0] << 2);
                            r[6].ud[0] = sx(r[13].uw[0] + r[6].uw[0]);
                            r[15].ud[0] = sx(word(call, r[6].uw[0]));
                            r[6].ud[0] = 1;
                            if (r[15].ud[0] == r[6].ud[0])
                            {
                                r[15].ud[0] = 0x1d50000;
                                r[15].ud[0] = 0x1d56da8;
                                r[15].ud[0] = sx(r[15].uw[0] + r[12].uw[0]);
                                r[13].ud[0] = sx(r[13].uw[0] + r[15].uw[0]);
                                r[13].ud[0] = sx(word(call, r[13].uw[0]));
                                if (r[13].ud[0] == r[6].ud[0])
                                {
                                    r[7] = r[6];
                                }
                            }
                            r[10].ud[0] = sx(r[10].uw[0] + 0x1);
                        L1c9c44:
                            r[6].ud[0] = sd(r[10].ud[0]) < 16 ? 1 : 0;
                            if (r[6].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1c9bfc))
                                    return;
                                goto L1c9bfc;
                            }
                            if (r[7].ud[0] != 0)
                            {
                                word(call, r[14].uw[0]) = r[11].uw[0];
                                r[20].ud[0] = 1;
                            }
                        }
                    }
                }
                r[6].ud[0] = sx(r[9].uw[0] + 0x1);
                r[7].ud[0] = sx(r[6].uw[0] << 2);
                r[7].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
                r[7].ud[0] = sx(r[7].uw[0] << 2);
                r[10].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
                r[7].ud[0] = sx(r[10].uw[0] << 3);
                r[7].ud[0] = sx(r[7].uw[0] + r[10].uw[0]);
                r[7].ud[0] = sx(r[7].uw[0] << 1);
                r[7].ud[0] = sx(r[7].uw[0] + r[10].uw[0]);
                r[11].ud[0] = sx(r[7].uw[0] << 2);
                r[7].ud[0] = 0x1d50000;
                r[7].ud[0] = 0x1d56da0;
                r[7].ud[0] = sx(r[7].uw[0] + r[11].uw[0]);
                r[7].ud[0] = sx(word(call, r[7].uw[0]));
                r[10].ud[0] = sx(0xffffffff);
                if (r[7].ud[0] != r[10].ud[0])
                {
                    r[6].ud[0] = sx(r[6].uw[0] << 4);
                    r[6].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
                    r[7].ud[0] = sx(r[6].uw[0] << 2);
                    r[6].ud[0] = 0x1d50000;
                    r[6].ud[0] = 0x1d569a0;
                    r[13].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
                    r[6].ud[0] = sx(word(call, r[13].uw[0]));
                    if (r[6].ud[0] == r[10].ud[0])
                    {
                        r[6].ud[0] = 0x1d50000;
                        r[6].ud[0] = 0x1d56de8;
                        r[6].ud[0] = sx(r[6].uw[0] + r[11].uw[0]);
                        r[6].ud[0] = sx(word(call, r[6].uw[0]));
                        r[6].ud[0] = r[19].ud[0] & r[6].ud[0];
                        if (r[6].ud[0] != 0)
                        {
                            r[7] = {};
                            r[10] = {};
                            goto L1c9d3c;
                        L1c9cf4:
                            r[6].ud[0] = 0x1d50000;
                            r[6].ud[0] = 0x1d56da8;
                            r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                            r[12].ud[0] = sx(r[10].uw[0] << 2);
                            r[6].ud[0] = sx(r[12].uw[0] + r[6].uw[0]);
                            r[14].ud[0] = sx(word(call, r[6].uw[0]));
                            r[6].ud[0] = 1;
                            if (r[14].ud[0] == r[6].ud[0])
                            {
                                r[14].ud[0] = 0x1d50000;
                                r[14].ud[0] = 0x1d56da8;
                                r[14].ud[0] = sx(r[14].uw[0] + r[11].uw[0]);
                                r[12].ud[0] = sx(r[12].uw[0] + r[14].uw[0]);
                                r[12].ud[0] = sx(word(call, r[12].uw[0]));
                                if (r[12].ud[0] == r[6].ud[0])
                                {
                                    r[7] = r[6];
                                }
                            }
                            r[10].ud[0] = sx(r[10].uw[0] + 0x1);
                        L1c9d3c:
                            r[6].ud[0] = sd(r[10].ud[0]) < 16 ? 1 : 0;
                            if (r[6].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1c9cf4))
                                    return;
                                goto L1c9cf4;
                            }
                            if (r[7].ud[0] != 0)
                            {
                                r[6].ud[0] = sx(word(call, r[4].uw[0]));
                                word(call, r[13].uw[0]) = r[6].uw[0];
                                r[20].ud[0] = 1;
                            }
                        }
                    }
                }
                r[6].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d56d54;
                r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[6].ud[0] = sx(word(call, r[6].uw[0]));
                r[7].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] != r[7].ud[0])
                {
                    r[6].ud[0] = 0x1d50000;
                    r[6].ud[0] = 0x1d5699c;
                    r[11].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
                    r[6].ud[0] = sx(word(call, r[11].uw[0]));
                    if (r[6].ud[0] == r[7].ud[0])
                    {
                        r[6].ud[0] = 0x1d50000;
                        r[6].ud[0] = 0x1d56d9c;
                        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                        r[6].ud[0] = sx(word(call, r[6].uw[0]));
                        r[6].ud[0] = r[19].ud[0] & r[6].ud[0];
                        if (r[6].ud[0] != 0)
                        {
                            r[6] = {};
                            r[7] = {};
                            goto L1c9e04;
                        L1c9dbc:
                            r[10].ud[0] = 0x1d50000;
                            r[10].ud[0] = 0x1d56da8;
                            r[12].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
                            r[10].ud[0] = sx(r[7].uw[0] << 2);
                            r[12].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
                            r[12].ud[0] = sx(word(call, r[12].uw[0]));
                            r[13].ud[0] = 1;
                            if (r[12].ud[0] == r[13].ud[0])
                            {
                                r[12].ud[0] = 0x1d50000;
                                r[12].ud[0] = 0x1d56d5c;
                                r[12].ud[0] = sx(r[12].uw[0] + r[3].uw[0]);
                                r[10].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
                                r[10].ud[0] = sx(word(call, r[10].uw[0]));
                                if (r[10].ud[0] == r[13].ud[0])
                                {
                                    r[6] = r[13];
                                }
                            }
                            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
                        L1c9e04:
                            r[10].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
                            if (r[10].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1c9dbc))
                                    return;
                                goto L1c9dbc;
                            }
                            if (r[6].ud[0] != 0)
                            {
                                r[6].ud[0] = sx(word(call, r[4].uw[0]));
                                word(call, r[11].uw[0]) = r[6].uw[0];
                                r[20].ud[0] = 1;
                            }
                        }
                    }
                }
                r[6].ud[0] = 0x1d50000;
                r[6].ud[0] = 0x1d56dec;
                r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[6].ud[0] = sx(word(call, r[6].uw[0]));
                r[10].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] != r[10].ud[0])
                {
                    r[6].ud[0] = 0x1d50000;
                    r[6].ud[0] = 0x1d569a4;
                    r[7].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
                    r[5].ud[0] = sx(word(call, r[7].uw[0]));
                    if (r[5].ud[0] == r[10].ud[0])
                    {
                        r[5].ud[0] = 0x1d50000;
                        r[5].ud[0] = 0x1d56e34;
                        r[5].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                        r[5].ud[0] = sx(word(call, r[5].uw[0]));
                        r[5].ud[0] = r[19].ud[0] & r[5].ud[0];
                        if (r[5].ud[0] != 0)
                        {
                            r[5] = {};
                            r[6] = {};
                            goto L1c9ecc;
                        L1c9e84:
                            r[10].ud[0] = 0x1d50000;
                            r[10].ud[0] = 0x1d56da8;
                            r[10].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
                            r[12].ud[0] = sx(r[6].uw[0] << 2);
                            r[10].ud[0] = sx(r[12].uw[0] + r[10].uw[0]);
                            r[10].ud[0] = sx(word(call, r[10].uw[0]));
                            r[11].ud[0] = 1;
                            if (r[10].ud[0] == r[11].ud[0])
                            {
                                r[10].ud[0] = 0x1d50000;
                                r[10].ud[0] = 0x1d56df4;
                                r[10].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
                                r[10].ud[0] = sx(r[12].uw[0] + r[10].uw[0]);
                                r[10].ud[0] = sx(word(call, r[10].uw[0]));
                                if (r[10].ud[0] == r[11].ud[0])
                                {
                                    r[5] = r[11];
                                }
                            }
                            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                        L1c9ecc:
                            r[10].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
                            if (r[10].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x1c9e84))
                                    return;
                                goto L1c9e84;
                            }
                            if (r[5].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                word(call, r[7].uw[0]) = r[3].uw[0];
                                r[20].ud[0] = 1;
                            }
                        }
                    }
                }
            }
        }
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1c9ef0:
        r[3].ud[0] = sd(r[8].ud[0]) < 15 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9aac))
                return;
            goto L1c9aac;
        }
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L1c9f00:
        r[3].ud[0] = sd(r[9].ud[0]) < 15 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9aa0))
                return;
            goto L1c9aa0;
        }
    L1c9f0c:
        if (r[20].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9a90))
                return;
            goto L1c9a90;
        }
        r[3].ud[0] = sx(r[16].uw[0] + 0x1);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d569a0;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[16] = {};
        r[20].ud[0] = 1;
        r[7] = {};
        goto L1c9fa4;
    L1c9f48:
        r[3].ud[0] = sx(r[7].uw[0] << 4);
        r[6].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4aac));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4ab0));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d569a4;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + call.sp());
            word(call, r[3].uw[0] + 0x180) = r[7].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        }
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1c9fa4:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x49b0));
        r[3].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9f48))
                return;
            goto L1c9f48;
        }
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bef0;
            if (call.callGuest(8, 0x104698, 0x1c9fd4)) // printf
                return;
        L1c9fd4:
            r[20] = {};
            goto L1ca20c;
        L1c9fe0:
            if (call.callGuest(8, 0x1046f8, 0x1c9fe8)) // rand
                return;
        L1c9fe8:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = r[16].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ca01c)) // fptosi
                return;
        L1ca01c:
            if (sd(r[2].ud[0]) < 0)
                goto L1ca030;
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            L1ca030:
                r[2] = {};
            }
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x180));
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[4].ud[0] = sx(r[21].uw[0] + 0x1c58);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x4ab0));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x4aac));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x4aa8));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = sx(word(call, r[1].uw[0] - 0x4aa4));
            r[9].ud[0] = sx(call.sp() + 0x200);
            if (call.callGuest(8, 0x1c03c0, 0x1ca08c)) // SearchiDoPutArea
                return;
        L1ca08c:
            r[19].ud[0] = 1;
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0x200);
            if (call.callGuest(8, 0x1c7ee0, 0x1ca0a8)) // CDungeonMap::CheckTreasureBox
                return;
        L1ca0a8:
            if (r[2].ud[0] == 0)
            {
                r[19] = {};
            }
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0x200);
            if (call.callGuest(8, 0x1c7fa0, 0x1ca0cc)) // CDungeonMap::CheckAtra
                return;
        L1ca0cc:
            if (r[2].ud[0] == 0)
            {
                r[19] = {};
            }
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0x200);
            if (call.callGuest(8, 0x1c79f0, 0x1ca0f0)) // CDungeonMap::CheckTrapCircle
                return;
        L1ca0f0:
            if (r[2].ud[0] != 0)
            {
                r[19] = {};
            }
            if (r[19].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.dunNumber);
                r[6].ud[0] = sx(r[2].uw[0] + 0xd8);
                r[4] = r[21];
                r[5].ud[0] = sx(call.sp() + 0x200);
                r[7].ud[0] = 1;
                r[8] = {};
                if (call.callGuest(8, 0x1c8240, 0x1ca124)) // CDungeonMap::SetTreasureBox
                    return;
            L1ca124:
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] == r[3].ud[0])
                {
                    goto L1ca214;
                }
                r[3].ud[0] = 0x42a00000;
                f[2] = r[3].uw[0];
                f[0] = word(call, call.sp() + 0x200);
                f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                r[3].ud[0] = 0x43200000;
                f[1] = r[3].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x426c) = f[0];
                f[0] = word(call, call.sp() + 0x208);
                f[0] = bozo::fadd(call.ctx, f[2], f[0]);
                f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4268) = f[0];
                r[3].ud[0] = sx(r[18].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[6].ud[0] = sx(r[3].uw[0] + 0x3d94);
                r[6].ud[0] = sx(r[6].uw[0] + 0x7ff8);
                r[5].ud[0] = sx(r[3].uw[0] + 0x3d98);
                r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                r[4].ud[0] = sx(word(call, r[5].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x63b0) = r[17].uw[0];
                r[4].ud[0] = sx(word(call, r[5].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(word(call, r[6].uw[0]));
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x63ac) = 0;
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[21].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4264) = r[3].uw[0];
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                r[20] = {};
            }
        }
    L1ca20c:
        if (r[20].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9fe0))
                return;
            goto L1c9fe0;
        }
    L1ca214:
        call.close(0x210, saves);
    }
    DC_RESUMES(0x1c95d0, 0x1c9608, 0x1c9640, 0x1c9684, 0x1c9678, 0x1c96fc, 0x1c96f0, 0x1c9790, 0x1c97c4, 0x1c9a7c,
               0x1c9bfc, 0x1c9cf4, 0x1c9dbc, 0x1c9e84, 0x1c9aac, 0x1c9aa0, 0x1c9a90, 0x1c9f48, 0x1c9fd4, 0x1c9fe8,
               0x1ca01c, 0x1ca08c, 0x1ca0a8, 0x1ca0cc, 0x1ca0f0, 0x1ca124, 0x1c9fe0);

    // void CDungeonMap::BuildCharaSpecialParts(): the characters' special parts placed on the floor.
    DC_ROUTINE(0x1ca480, "BuildCharaSpecialParts__11CDungeonMapFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1ca4e4: goto L1ca4e4;
        case 0x1ca518: goto L1ca518;
        case 0x1ca534: goto L1ca534;
        case 0x1ca54c: goto L1ca54c;
        case 0x1ca55c: goto L1ca55c;
        case 0x1ca56c: goto L1ca56c;
        case 0x1ca5a0: goto L1ca5a0;
        case 0x1ca604: goto L1ca604;
        case 0x1ca618: goto L1ca618;
        case 0x1ca64c: goto L1ca64c;
        case 0x1ca68c: goto L1ca68c;
        case 0x1ca6c0: goto L1ca6c0;
        case 0x1ca758: goto L1ca758;
        case 0x1ca76c: goto L1ca76c;
        case 0x1ca7a0: goto L1ca7a0;
        case 0x1ca81c: goto L1ca81c;
        case 0x1ca830: goto L1ca830;
        case 0x1ca864: goto L1ca864;
        case 0x1ca8f0: goto L1ca8f0;
        case 0x1ca904: goto L1ca904;
        case 0x1ca938: goto L1ca938;
        case 0x1ca9b4: goto L1ca9b4;
        case 0x1ca9c8: goto L1ca9c8;
        case 0x1ca9fc: goto L1ca9fc;
        case 0x1caa7c: goto L1caa7c;
        case 0x1caa90: goto L1caa90;
        case 0x1caac4: goto L1caac4;
        case 0x1cab50: goto L1cab50;
        case 0x1cab64: goto L1cab64;
        case 0x1cab98: goto L1cab98;
        case 0x1cac10: goto L1cac10;
        case 0x1cac24: goto L1cac24;
        case 0x1cac58: goto L1cac58;
        case 0x1cacd8: goto L1cacd8;
        case 0x1cacec: goto L1cacec;
        case 0x1cad20: goto L1cad20;
        case 0x1cada0: goto L1cada0;
        case 0x1cadb4: goto L1cadb4;
        case 0x1cade8: goto L1cade8;
        case 0x1cae70: goto L1cae70;
        case 0x1cae84: goto L1cae84;
        case 0x1caeb8: goto L1caeb8;
        case 0x1caf30: goto L1caf30;
        case 0x1caf44: goto L1caf44;
        case 0x1caf78: goto L1caf78;
        case 0x1caff8: goto L1caff8;
        case 0x1cb00c: goto L1cb00c;
        case 0x1cb040: goto L1cb040;
        case 0x1cb0c0: goto L1cb0c0;
        case 0x1cb0d4: goto L1cb0d4;
        case 0x1cb108: goto L1cb108;
        case 0x1cb184: goto L1cb184;
        case 0x1cb198: goto L1cb198;
        case 0x1cb1cc: goto L1cb1cc;
        default: break;
        }
        call.open(0x250, saves);
        r[18] = r[4];
        r[3].ud[0] = sx(w.dunNumber);
        r[1].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(world().dunStatus);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
            if (sd(r[5].ud[0]) >= 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    if (r[5].ud[0] == r[2].ud[0])
                    {
                        if (call.callGuest(8, 0x1046f8, 0x1ca4e4)) // rand
                            return;
                    L1ca4e4:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        r[2].ud[0] = 0x42c80000;
                        f[0] = r[2].uw[0];
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1ca518)) // fptosi
                            return;
                    L1ca518:
                        r[2].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[4] = r[18];
                            r[5] = {};
                            if (call.callGuest(8, 0x1cb230, 0x1ca534)) // CDungeonMap::SetCharaDoor
                                return;
                        L1ca534:
                        }
                        else
                        {
                            r[4] = r[18];
                            r[5] = {};
                            if (call.callGuest(8, 0x1cb230, 0x1ca54c)) // CDungeonMap::SetCharaDoor
                                return;
                        }
                    L1ca54c:
                        goto L1cb204;
                    }
                    if (call.callGuest(8, 0x1cb230, 0x1ca55c)) // CDungeonMap::SetCharaDoor
                        return;
                L1ca55c:
                    goto L1cb204;
                }
            }
            if (call.callGuest(8, 0x1046f8, 0x1ca56c)) // rand
                return;
        L1ca56c:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ca5a0)) // fptosi
                return;
        L1ca5a0:
            r[16] = r[2];
            r[2].ud[0] = sx(w.dunNumber);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16] = {};
                }
            }
            r[2].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 51 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = 0x40;
                    r[7] = {};
                    r[8].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1ca290, 0x1ca604)) // CDungeonMap::CreatPartsList
                        return;
                L1ca604:
                    r[19] = r[2];
                    if (sd(r[19].ud[0]) > 0)
                    {
                        if (call.callGuest(8, 0x1046f8, 0x1ca618)) // rand
                            return;
                    L1ca618:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[0] = r[19].uw[0];
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1ca64c)) // fptosi
                            return;
                    L1ca64c:
                        r[5].ud[0] = 0x3b;
                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                        r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x54));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x50));
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x63b0) = r[5].uw[0];
                    }
                }
            }
            if (call.callGuest(8, 0x1046f8, 0x1ca68c)) // rand
                return;
        L1ca68c:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ca6c0)) // fptosi
                return;
        L1ca6c0:
            r[16] = r[2];
            r[5].ud[0] = sx(world().dunStatus);
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[5].uw[0])));
            r[4].ud[0] = sx(w.dunNumber);
            r[3].ud[0] = 5;
            if (r[4].ud[0] == r[3].ud[0])
                goto L1caef8;
            r[3].ud[0] = 4;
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
                            goto L1cb204;
                        }
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
                        r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                        if (r[3].ud[0] != 0)
                            goto L1cb204;
                        r[1].ud[0] = sd(r[16].ud[0]) < 11 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                            goto L1cb204;
                        r[3].ud[0] = sd(r[17].ud[0]) < 9 ? 1 : 0;
                        if (r[3].ud[0] != 0)
                            goto L1cb204;
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x50);
                        r[6].ud[0] = 0x40;
                        r[7].ud[0] = 9;
                        r[8].ud[0] = 0xc;
                        if (call.callGuest(8, 0x1ca290, 0x1ca758)) // CDungeonMap::CreatPartsList
                            return;
                    L1ca758:
                        r[19] = r[2];
                        if (sd(r[19].ud[0]) <= 0)
                            goto L1cb204;
                        if (call.callGuest(8, 0x1046f8, 0x1ca76c)) // rand
                            return;
                    L1ca76c:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[0] = r[19].uw[0];
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1ca7a0)) // fptosi
                            return;
                    L1ca7a0:
                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                        r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                        r[3].ud[0] = sx(word(call, r[4].uw[0]));
                        r[3].ud[0] = sx(r[3].uw[0] + 0x33);
                        word(call, r[4].uw[0]) = r[3].uw[0];
                        goto L1cb204;
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
                    r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[4] = r[18];
                            r[5].ud[0] = sx(call.sp() + 0x50);
                            r[6].ud[0] = 0x40;
                            r[7].ud[0] = 9;
                            r[8].ud[0] = 0xc;
                            if (call.callGuest(8, 0x1ca290, 0x1ca81c)) // CDungeonMap::CreatPartsList
                                return;
                        L1ca81c:
                            r[19] = r[2];
                            if (sd(r[19].ud[0]) > 0)
                            {
                                if (call.callGuest(8, 0x1046f8, 0x1ca830)) // rand
                                    return;
                            L1ca830:
                                f[0] = r[2].uw[0];
                                f[1] = bozo::ps2f::fromInt(f[0]);
                                f[0] = r[19].uw[0];
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                r[2].ud[0] = 0x4f000000;
                                f[0] = r[2].uw[0];
                                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                if (call.callGuest(8, 0x1110b0, 0x1ca864)) // fptosi
                                    return;
                            L1ca864:
                                r[3].ud[0] = sx(r[2].uw[0] << 3);
                                r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                                r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                                r[3].ud[0] = sx(r[4].uw[0] << 2);
                                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                r[4].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 4);
                                r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                                r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                                r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                r[3].ud[0] = sx(r[3].uw[0] + 0x33);
                                word(call, r[4].uw[0]) = r[3].uw[0];
                                goto L1cb204;
                            }
                        }
                    }
                    r[3].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
                    r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                        goto L1cb204;
                    r[3].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                        goto L1cb204;
                    r[3].ud[0] = sd(r[17].ud[0]) < 9 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                        goto L1cb204;
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = 0x40;
                    r[7].ud[0] = 9;
                    r[8].ud[0] = 0xc;
                    if (call.callGuest(8, 0x1ca290, 0x1ca8f0)) // CDungeonMap::CreatPartsList
                        return;
                L1ca8f0:
                    r[19] = r[2];
                    if (sd(r[19].ud[0]) <= 0)
                        goto L1cb204;
                    if (call.callGuest(8, 0x1046f8, 0x1ca904)) // rand
                        return;
                L1ca904:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = r[19].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1ca938)) // fptosi
                        return;
                L1ca938:
                    r[3].ud[0] = sx(r[2].uw[0] << 3);
                    r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                    r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                    r[3].ud[0] = sx(word(call, r[4].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x37);
                    word(call, r[4].uw[0]) = r[3].uw[0];
                    goto L1cb204;
                }
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
                r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x50);
                        r[6].ud[0] = 0x40;
                        r[7].ud[0] = 9;
                        r[8].ud[0] = 0xc;
                        if (call.callGuest(8, 0x1ca290, 0x1ca9b4)) // CDungeonMap::CreatPartsList
                            return;
                    L1ca9b4:
                        r[19] = r[2];
                        if (sd(r[19].ud[0]) > 0)
                        {
                            if (call.callGuest(8, 0x1046f8, 0x1ca9c8)) // rand
                                return;
                        L1ca9c8:
                            f[0] = r[2].uw[0];
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            f[0] = r[19].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[2].ud[0] = 0x4f000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1ca9fc)) // fptosi
                                return;
                        L1ca9fc:
                            r[3].ud[0] = sx(r[2].uw[0] << 3);
                            r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                            r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[4].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                            r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                            r[3].ud[0] = sx(word(call, r[4].uw[0]));
                            r[3].ud[0] = sx(r[3].uw[0] + 0x33);
                            word(call, r[4].uw[0]) = r[3].uw[0];
                            goto L1cb204;
                        }
                    }
                }
                r[3].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
                r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x50);
                        r[6].ud[0] = 0x40;
                        r[7].ud[0] = 9;
                        r[8].ud[0] = 0xc;
                        if (call.callGuest(8, 0x1ca290, 0x1caa7c)) // CDungeonMap::CreatPartsList
                            return;
                    L1caa7c:
                        r[19] = r[2];
                        if (sd(r[19].ud[0]) > 0)
                        {
                            if (call.callGuest(8, 0x1046f8, 0x1caa90)) // rand
                                return;
                        L1caa90:
                            f[0] = r[2].uw[0];
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            f[0] = r[19].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[2].ud[0] = 0x4f000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1caac4)) // fptosi
                                return;
                        L1caac4:
                            r[3].ud[0] = sx(r[2].uw[0] << 3);
                            r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                            r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[4].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                            r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                            r[3].ud[0] = sx(word(call, r[4].uw[0]));
                            r[3].ud[0] = sx(r[3].uw[0] + 0x37);
                            word(call, r[4].uw[0]) = r[3].uw[0];
                            goto L1cb204;
                        }
                    }
                }
                r[3].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
                r[3].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L1cb204;
                r[3].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L1cb204;
                r[3].ud[0] = sd(r[17].ud[0]) < 9 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L1cb204;
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x50);
                r[6].ud[0] = 0x40;
                r[7] = {};
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1ca290, 0x1cab50)) // CDungeonMap::CreatPartsList
                    return;
            L1cab50:
                r[19] = r[2];
                if (sd(r[19].ud[0]) <= 0)
                    goto L1cb204;
                if (call.callGuest(8, 0x1046f8, 0x1cab64)) // rand
                    return;
            L1cab64:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = r[19].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1cab98)) // fptosi
                    return;
            L1cab98:
                r[6].ud[0] = 0x44;
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x63b0) = r[6].uw[0];
                goto L1cb204;
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
            r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = 0x40;
                    r[7].ud[0] = 9;
                    r[8].ud[0] = 0xc;
                    if (call.callGuest(8, 0x1ca290, 0x1cac10)) // CDungeonMap::CreatPartsList
                        return;
                L1cac10:
                    r[19] = r[2];
                    if (sd(r[19].ud[0]) > 0)
                    {
                        if (call.callGuest(8, 0x1046f8, 0x1cac24)) // rand
                            return;
                    L1cac24:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[0] = r[19].uw[0];
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1cac58)) // fptosi
                            return;
                    L1cac58:
                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                        r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                        r[3].ud[0] = sx(word(call, r[4].uw[0]));
                        r[3].ud[0] = sx(r[3].uw[0] + 0x33);
                        word(call, r[4].uw[0]) = r[3].uw[0];
                        goto L1cb204;
                    }
                }
            }
            r[3].ud[0] = sx(world().dunStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
            r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = 0x40;
                    r[7].ud[0] = 9;
                    r[8].ud[0] = 0xc;
                    if (call.callGuest(8, 0x1ca290, 0x1cacd8)) // CDungeonMap::CreatPartsList
                        return;
                L1cacd8:
                    r[19] = r[2];
                    if (sd(r[19].ud[0]) > 0)
                    {
                        if (call.callGuest(8, 0x1046f8, 0x1cacec)) // rand
                            return;
                    L1cacec:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[0] = r[19].uw[0];
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1cad20)) // fptosi
                            return;
                    L1cad20:
                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                        r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                        r[3].ud[0] = sx(word(call, r[4].uw[0]));
                        r[3].ud[0] = sx(r[3].uw[0] + 0x37);
                        word(call, r[4].uw[0]) = r[3].uw[0];
                        goto L1cb204;
                    }
                }
            }
            r[3].ud[0] = sx(world().dunStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
            r[3].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = 0x40;
                    r[7] = {};
                    r[8].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1ca290, 0x1cada0)) // CDungeonMap::CreatPartsList
                        return;
                L1cada0:
                    r[19] = r[2];
                    if (sd(r[19].ud[0]) > 0)
                    {
                        if (call.callGuest(8, 0x1046f8, 0x1cadb4)) // rand
                            return;
                    L1cadb4:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[0] = r[19].uw[0];
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1cade8)) // fptosi
                            return;
                    L1cade8:
                        r[6].ud[0] = 0x44;
                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x63b0) = r[6].uw[0];
                        goto L1cb204;
                    }
                }
            }
            r[3].ud[0] = sx(world().dunStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
            r[3].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 41 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[3].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[4] = r[18];
                        r[5].ud[0] = sx(call.sp() + 0x50);
                        r[6].ud[0] = 0x40;
                        r[7] = {};
                        r[8].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x1ca290, 0x1cae70)) // CDungeonMap::CreatPartsList
                            return;
                    L1cae70:
                        r[19] = r[2];
                        if (sd(r[19].ud[0]) > 0)
                        {
                            if (call.callGuest(8, 0x1046f8, 0x1cae84)) // rand
                                return;
                        L1cae84:
                            f[0] = r[2].uw[0];
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            f[0] = r[19].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[2].ud[0] = 0x4f000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1caeb8)) // fptosi
                                return;
                        L1caeb8:
                            r[6].ud[0] = 0x45;
                            r[3].ud[0] = sx(r[2].uw[0] << 3);
                            r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                            r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[4].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x63b0) = r[6].uw[0];
                            goto L1cb204;
                        L1caef8:
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
                            r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[4] = r[18];
                                    r[5].ud[0] = sx(call.sp() + 0x50);
                                    r[6].ud[0] = 0x40;
                                    r[7].ud[0] = 9;
                                    r[8].ud[0] = 0xc;
                                    if (call.callGuest(8, 0x1ca290, 0x1caf30)) // CDungeonMap::CreatPartsList
                                        return;
                                L1caf30:
                                    r[19] = r[2];
                                    if (sd(r[19].ud[0]) > 0)
                                    {
                                        if (call.callGuest(8, 0x1046f8, 0x1caf44)) // rand
                                            return;
                                    L1caf44:
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                        f[0] = r[19].uw[0];
                                        f[0] = bozo::ps2f::fromInt(f[0]);
                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1caf78)) // fptosi
                                            return;
                                    L1caf78:
                                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                                        r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                                        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                        r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                        r[3].ud[0] = sx(r[3].uw[0] + 0x33);
                                        word(call, r[4].uw[0]) = r[3].uw[0];
                                        goto L1cb204;
                                    }
                                }
                            }
                            r[3].ud[0] = sx(world().dunStatus);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
                            r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[4] = r[18];
                                    r[5].ud[0] = sx(call.sp() + 0x50);
                                    r[6].ud[0] = 0x40;
                                    r[7].ud[0] = 9;
                                    r[8].ud[0] = 0xc;
                                    if (call.callGuest(8, 0x1ca290, 0x1caff8)) // CDungeonMap::CreatPartsList
                                        return;
                                L1caff8:
                                    r[19] = r[2];
                                    if (sd(r[19].ud[0]) > 0)
                                    {
                                        if (call.callGuest(8, 0x1046f8, 0x1cb00c)) // rand
                                            return;
                                    L1cb00c:
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                        f[0] = r[19].uw[0];
                                        f[0] = bozo::ps2f::fromInt(f[0]);
                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1cb040)) // fptosi
                                            return;
                                    L1cb040:
                                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                                        r[4].ud[0] = sx(r[3].uw[0] + 0x1c58);
                                        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                        r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                        r[3].ud[0] = sx(r[3].uw[0] + 0x37);
                                        word(call, r[4].uw[0]) = r[3].uw[0];
                                        goto L1cb204;
                                    }
                                }
                            }
                            r[3].ud[0] = sx(world().dunStatus);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
                            r[3].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[4] = r[18];
                                    r[5].ud[0] = sx(call.sp() + 0x50);
                                    r[6].ud[0] = 0x40;
                                    r[7] = {};
                                    r[8].ud[0] = sx(0xffffffff);
                                    if (call.callGuest(8, 0x1ca290, 0x1cb0c0)) // CDungeonMap::CreatPartsList
                                        return;
                                L1cb0c0:
                                    r[19] = r[2];
                                    if (sd(r[19].ud[0]) > 0)
                                    {
                                        if (call.callGuest(8, 0x1046f8, 0x1cb0d4)) // rand
                                            return;
                                    L1cb0d4:
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                        f[0] = r[19].uw[0];
                                        f[0] = bozo::ps2f::fromInt(f[0]);
                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1cb108)) // fptosi
                                            return;
                                    L1cb108:
                                        r[6].ud[0] = 0x44;
                                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                                        r[1].ud[0] = 0x10000;
                                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                        word(call, r[1].uw[0] - 0x63b0) = r[6].uw[0];
                                        goto L1cb204;
                                    }
                                }
                            }
                            r[3].ud[0] = sx(world().dunStatus);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[3].uw[0])));
                            r[3].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[16].ud[0]) < 41 ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                {
                                    r[4] = r[18];
                                    r[5].ud[0] = sx(call.sp() + 0x50);
                                    r[6].ud[0] = 0x40;
                                    r[7] = {};
                                    r[8].ud[0] = sx(0xffffffff);
                                    if (call.callGuest(8, 0x1ca290, 0x1cb184)) // CDungeonMap::CreatPartsList
                                        return;
                                L1cb184:
                                    r[19] = r[2];
                                    if (sd(r[19].ud[0]) > 0)
                                    {
                                        if (call.callGuest(8, 0x1046f8, 0x1cb198)) // rand
                                            return;
                                    L1cb198:
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                        f[0] = r[19].uw[0];
                                        f[0] = bozo::ps2f::fromInt(f[0]);
                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1cb1cc)) // fptosi
                                            return;
                                    L1cb1cc:
                                        r[6].ud[0] = 0x45;
                                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                                        r[5].ud[0] = sx(r[3].uw[0] + call.sp());
                                        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x54));
                                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[4].ud[0] = sx(r[3].uw[0] << 2);
                                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x50));
                                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                                        r[1].ud[0] = 0x10000;
                                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                        word(call, r[1].uw[0] - 0x63b0) = r[6].uw[0];
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L1cb204:
        call.close(0x250, saves);
    }
    DC_RESUMES(0x1ca480, 0x1ca4e4, 0x1ca518, 0x1ca534, 0x1ca54c, 0x1ca55c, 0x1ca56c, 0x1ca5a0, 0x1ca604, 0x1ca618,
               0x1ca64c, 0x1ca68c, 0x1ca6c0, 0x1ca758, 0x1ca76c, 0x1ca7a0, 0x1ca81c, 0x1ca830, 0x1ca864, 0x1ca8f0,
               0x1ca904, 0x1ca938, 0x1ca9b4, 0x1ca9c8, 0x1ca9fc, 0x1caa7c, 0x1caa90, 0x1caac4, 0x1cab50, 0x1cab64,
               0x1cab98, 0x1cac10, 0x1cac24, 0x1cac58, 0x1cacd8, 0x1cacec, 0x1cad20, 0x1cada0, 0x1cadb4, 0x1cade8,
               0x1cae70, 0x1cae84, 0x1caeb8, 0x1caf30, 0x1caf44, 0x1caf78, 0x1caff8, 0x1cb00c, 0x1cb040, 0x1cb0c0,
               0x1cb0d4, 0x1cb108, 0x1cb184, 0x1cb198, 0x1cb1cc);

    // int SearchiDoPutArea(MAPPARTS *, int, int, int, int, float *): a free area to put something in.
    DC_ROUTINE(0x1c03c0, "SearchiDoPutArea__FP8MAPPARTSiiiiPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c05cc: goto L1c05cc;
        case 0x1c05ec: goto L1c05ec;
        case 0x1c0644: goto L1c0644;
        case 0x1c0658: goto L1c0658;
        case 0x1c05ac: goto L1c05ac;
        case 0x1c049c: goto L1c049c;
        case 0x1c0484: goto L1c0484;
        case 0x1c044c: goto L1c044c;
        case 0x1c0440: goto L1c0440;
        case 0x1c0790: goto L1c0790;
        case 0x1c07c4: goto L1c07c4;
        case 0x1c07f8: goto L1c07f8;
        case 0x1c0884: goto L1c0884;
        case 0x1c08c0: goto L1c08c0;
        default: break;
        }
        call.open(0x2620, saves);
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        word(call, call.sp() + 0x12c) = r[4].uw[0];
        word(call, call.sp() + 0x128) = r[5].uw[0];
        word(call, call.sp() + 0x124) = r[6].uw[0];
        word(call, call.sp() + 0x120) = r[7].uw[0];
        word(call, call.sp() + 0x11c) = r[8].uw[0];
        r[21] = r[9];
        r[16] = {};
        r[2].ud[0] = sx(w.dunNumber);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x279d50;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[17].ud[0] = sx(word(call, call.sp() + 0x124));
        goto L1c0770;
    L1c0440:
        r[18].ud[0] = sx(word(call, call.sp() + 0x128));
        goto L1c0754;
    L1c044c:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(word(call, call.sp() + 0x12c));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[18].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[30] = {};
        goto L1c0718;
    L1c0484:
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[19] = {};
            goto L1c06fc;
        L1c049c:
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x2)));
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x4);
            }
            r[2].ud[0] = 4;
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42b40000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            f[0] = gpWord(call, -0x7f50);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x43340000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            r[3].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[0] = word(call, r[3].uw[0] + 0x4);
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x25f0) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x8);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x2600) = f[0];
            f[0] = word(call, r[3].uw[0] + 0xc);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x2610) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x10);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = sx(call.sp() + 0x25fc);
            word(call, r[2].uw[0]) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x14);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x260c) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x18);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            r[3].ud[0] = sx(call.sp() + 0x261c);
            word(call, r[3].uw[0]) = f[0];
            f[0] = word(call, r[2].uw[0]);
            word(call, call.sp() + 0x25f4) = f[0];
            f[0] = word(call, call.sp() + 0x2600);
            word(call, call.sp() + 0x2604) = f[0];
            f[0] = word(call, call.sp() + 0x2610);
            word(call, call.sp() + 0x2614) = f[0];
            f[0] = word(call, call.sp() + 0x25f0);
            word(call, call.sp() + 0x25f8) = f[0];
            f[0] = word(call, call.sp() + 0x2600);
            word(call, call.sp() + 0x2608) = f[0];
            f[0] = word(call, r[3].uw[0]);
            word(call, call.sp() + 0x2618) = f[0];
            r[20] = {};
            goto L1c06dc;
        L1c05ac:
            r[1].ud[0] = sd(r[16].ud[0]) < 196 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[20].uw[0] << 2);
                word(call, call.sp() + 0xe0) = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x11d8a0, 0x1c05cc)) // sinf
                    return;
            L1c05cc:
                r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[22] = word(call, r[2].uw[0] + 0x2610);
                f[1] = f[22] ^ 0x80000000;
                f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                f[12] = f[20];
                if (call.callGuest(8, 0x11d6b0, 0x1c05ec)) // cosf
                    return;
            L1c05ec:
                r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[23] = word(call, r[2].uw[0] + 0x25f0);
                f[0] = bozo::fmul(call.ctx, f[23], f[0]);
                f[0] = bozo::fsub(call.ctx, f[21], f[0]);
                r[2].ud[0] = sx(r[16].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                word(call, call.sp() + 0x100) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x100));
                r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = sx(r[20].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                word(call, call.sp() + 0xf0) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[23].ud[0] = sx(r[2].uw[0] + 0x130);
                word(call, r[23].uw[0]) = f[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x11d8a0, 0x1c0644)) // sinf
                    return;
            L1c0644:
                f[1] = f[23] ^ 0x80000000;
                f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                f[12] = f[20];
                if (call.callGuest(8, 0x11d6b0, 0x1c0658)) // cosf
                    return;
            L1c0658:
                f[0] = bozo::fmul(call.ctx, f[22], f[0]);
                f[0] = bozo::fadd(call.ctx, f[21], f[0]);
                r[2].ud[0] = sx(word(call, call.sp() + 0x100));
                r[3].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x138);
                word(call, r[4].uw[0]) = f[0];
                r[2].ud[0] = 0xffffffffbf800000ull;
                f[1] = r[2].uw[0];
                f[0] = word(call, r[23].uw[0]);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                word(call, r[23].uw[0]) = f[1];
                r[2].ud[0] = 0x43200000;
                f[2] = r[2].uw[0];
                f[0] = r[18].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[23].uw[0]) = f[0];
                f[1] = word(call, r[4].uw[0]);
                f[0] = r[17].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[4].uw[0]) = f[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[0] = word(call, r[2].uw[0] + 0x2600);
                word(call, r[3].uw[0] + 0x134) = f[0];
            }
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L1c06dc:
            r[2].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c05ac))
                    return;
                goto L1c05ac;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[1].ud[0] = sd(r[16].ud[0]) < 196 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L1c06fc:
                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1)));
                r[2].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1c049c))
                        return;
                    goto L1c049c;
                }
            }
        }
        r[30].ud[0] = sx(r[30].uw[0] + 0x1);
    L1c0718:
        r[2].ud[0] = sx(r[30].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[30].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[22].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sd(r[16].ud[0]) < 196 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c0484))
                    return;
                goto L1c0484;
            }
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1c0754:
        r[3].ud[0] = sx(word(call, call.sp() + 0x128));
        r[2].ud[0] = sx(word(call, call.sp() + 0x120));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c044c))
                return;
            goto L1c044c;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1c0770:
        r[3].ud[0] = sx(word(call, call.sp() + 0x124));
        r[2].ud[0] = sx(word(call, call.sp() + 0x11c));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c0440))
                return;
            goto L1c0440;
        }
        if (call.callGuest(8, 0x1046f8, 0x1c0790)) // rand
            return;
    L1c0790:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c07c4)) // fptosi
            return;
    L1c07c4:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + call.sp());
        r[4].ud[0] = sx(r[2].uw[0] + 0x130);
        f[0] = word(call, r[4].uw[0]);
        f[22] = f[0];
        r[6].ud[0] = sx(r[2].uw[0] + 0x138);
        f[1] = word(call, r[6].uw[0]);
        f[20] = f[1];
        r[3].ud[0] = 1;
        goto L1c0868;
    L1c07f8:
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        f[2] = word(call, r[2].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[22], f[2]);
            call.leaveCondition(c);
            if (c)
                goto L1c0820;
        }
        f[22] = f[2];
    L1c0820:
        {
            const bool c = bozo::ps2f::lt(f[0], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L1c0834;
        }
        f[0] = f[2];
    L1c0834:
        r[2].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        f[2] = word(call, r[2].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[20], f[2]);
            call.leaveCondition(c);
            if (c)
                goto L1c0850;
        }
        f[20] = f[2];
    L1c0850:
        {
            const bool c = bozo::ps2f::lt(f[1], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L1c0864;
        }
        f[1] = f[2];
    L1c0864:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1c0868:
        r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c07f8))
                return;
            goto L1c07f8;
        }
        f[23] = bozo::fsub(call.ctx, f[0], f[22]);
        f[21] = bozo::fsub(call.ctx, f[1], f[20]);
        if (call.callGuest(8, 0x1046f8, 0x1c0884)) // rand
            return;
    L1c0884:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[23], f[0]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[22], f[0]);
        word(call, r[21].uw[0]) = f[0];
        r[2].ud[0] = sx(r[17].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x134);
        word(call, r[21].uw[0] + 0x4) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1c08c0)) // rand
            return;
    L1c08c0:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[21], f[0]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[20], f[0]);
        word(call, r[21].uw[0] + 0x8) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[21].uw[0] + 0xc) = r[2].uw[0];
        r[2] = r[16];
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x2620, saves);
    }
    DC_RESUMES(0x1c03c0, 0x1c05cc, 0x1c05ec, 0x1c0644, 0x1c0658, 0x1c05ac, 0x1c049c, 0x1c0484, 0x1c044c, 0x1c0440,
               0x1c0790, 0x1c07c4, 0x1c07f8, 0x1c0884, 0x1c08c0);

    // int CDungeonEventMan::CheckCollisionDataHit(int): whether an event's collision is hit (dunCollision).
    DC_ROUTINE(0x1ccba0, "CheckCollisionDataHit__16CDungeonEventManFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1ccc54: goto L1ccc54;
        case 0x1ccc70: goto L1ccc70;
        case 0x1ccbfc: goto L1ccbfc;
        default: break;
        }
        call.open(0xa0, saves);
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[19].ud[0] = sx(r[5].uw[0] << 6);
        r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
        r[22].ud[0] = sx(r[2].uw[0] + 0x1000);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1000));
        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
        r[18].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] != r[2].ud[0])
        {
            r[16] = {};
            goto L1ccc90;
        L1ccbfc:
            r[4].ud[0] = sx(w.dunCollision);
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x3c00));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                r[5].ud[0] = sx(r[2].uw[0] << 5);
                r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x58));
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[18].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x60));
                        if (r[18].ud[0] != r[2].ud[0])
                            goto L1ccc8c;
                    }
                    r[5].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x121830, 0x1ccc54)) // sceVu0CopyVector
                        return;
                L1ccc54:
                    r[2].ud[0] = sx(word(call, r[22].uw[0]));
                    f[20] = word(call, r[2].uw[0] + 0x18);
                    r[20].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5].ud[0] = sx(r[20].uw[0] + 0x1010);
                    if (call.callGuest(8, 0x123590, 0x1ccc70)) // DistVector
                        return;
                L1ccc70:
                    {
                        const bool c = bozo::ps2f::le(f[0], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1ccc8c;
                    }
                    r[2].ud[0] = sx(r[20].uw[0] + 0x1000);
                    goto L1ccca0;
                }
            }
        L1ccc8c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ccc90:
            r[2].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ccbfc))
                    return;
                goto L1ccbfc;
            }
        }
        r[2] = {};
    L1ccca0:
        f[20] = word(call, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1ccba0, 0x1ccc54, 0x1ccc70, 0x1ccbfc);

    // void CDungeonMap::DrawMiniMap(float *, float): the floor's mini map drawn (by the HUD's hook).
    DC_ROUTINE(0x1c3180, "DrawMiniMap__11CDungeonMapFPff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c327c: goto L1c327c;
        case 0x1c329c: goto L1c329c;
        case 0x1c33d8: goto L1c33d8;
        case 0x1c32b8: goto L1c32b8;
        case 0x1c32ac: goto L1c32ac;
        case 0x1c3460: goto L1c3460;
        case 0x1c3490: goto L1c3490;
        case 0x1c349c: goto L1c349c;
        case 0x1c34d4: goto L1c34d4;
        case 0x1c3518: goto L1c3518;
        case 0x1c353c: goto L1c353c;
        case 0x1c3568: goto L1c3568;
        case 0x1c3594: goto L1c3594;
        case 0x1c3648: goto L1c3648;
        case 0x1c34e0: goto L1c34e0;
        case 0x1c36b0: goto L1c36b0;
        case 0x1c36d4: goto L1c36d4;
        case 0x1c3700: goto L1c3700;
        case 0x1c372c: goto L1c372c;
        case 0x1c37e0: goto L1c37e0;
        case 0x1c3664: goto L1c3664;
        case 0x1c3834: goto L1c3834;
        case 0x1c3858: goto L1c3858;
        case 0x1c3884: goto L1c3884;
        case 0x1c38b0: goto L1c38b0;
        case 0x1c3964: goto L1c3964;
        case 0x1c37fc: goto L1c37fc;
        default: break;
        }
        call.open(0x190, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[18] = r[5];
        f[20] = f[12];
        r[3].ud[0] = sx(w.dunStatus);
        r[5].ud[0] = sx(DC_FIELD(CDngStatusData, minimapMode, call.ram, r[3].uw[0]));
        r[3].ud[0] = 3;
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x184);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7830))));
            r[2].ud[0] = byte(call, call.gpRelative(-0x782e));
            half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            byte(call, r[4].uw[0] + 0x2) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x188);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x782c))));
            r[2].ud[0] = byte(call, call.gpRelative(-0x782a));
            half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            byte(call, r[4].uw[0] + 0x2) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x18c);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7828))));
            r[2].ud[0] = byte(call, call.gpRelative(-0x7826));
            half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            byte(call, r[4].uw[0] + 0x2) = static_cast<uint8_t>(r[2].uw[0]);
            r[3].ud[0] = sx(r[5].uw[0] + call.sp());
            r[2].ud[0] = byte(call, r[3].uw[0] + 0x184);
            byte(call, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            r[30].ud[0] = byte(call, r[3].uw[0] + 0x188);
            r[22].ud[0] = byte(call, r[3].uw[0] + 0x18c);
            r[2].ud[0] = sx(w.dunMapReady);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[2].ud[0] = sx(world().equipMasuisyou);
            word(call, call.sp() + 0xd0) = r[2].uw[0];
            r[1].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(world().debugStatus.setting0C);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                w.dunMapReady = r[2].uw[0];
                world().equipMasuisyou = r[2].uw[0];
            }
            r[3].ud[0] = sx(w.dunMapReady);
            r[21] = {};
            r[2].ud[0] = 1;
            if (r[3].ud[0] == 0) r[21].ud[0] = r[2].ud[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29be28;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1c327c)) // CTextureManager::GetTexture
                return;
        L1c327c:
            r[23] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29be38;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1c329c)) // CTextureManager::GetTexture
                return;
        L1c329c:
            r[20] = r[2];
            r[17] = {};
            goto L1c33ec;
        L1c32ac:
            r[19] = {};
            goto L1c33dc;
        L1c32b8:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[6].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x78f0));
            if (r[21].ud[0] == 0)
            {
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 1;
                    r[2].ud[0] = byte(call, call.sp() + 0xb0);
                    r[8] = r[2];
                    goto L1c3304;
                }
            }
            r[8].ud[0] = r[30].ud[0] & 0xff;
        L1c3304:
            r[2].ud[0] = sx(r[6].uw[0] << 4);
            r[6].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
            r[2].ud[0] = sx(0xffffffff);
            if (r[7].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(r[7].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] - r[7].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x490)));
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x63ac));
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = r[3].ud[0] & 0x7;
                    if (sd(r[3].ud[0]) < 0)
                    {
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                        }
                    }
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    word(call, call.sp() + 0xf0) = r[2].uw[0];
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3));
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    word(call, call.sp() + 0xf4) = r[2].uw[0];
                    r[3].ud[0] = 0x10;
                    word(call, call.sp() + 0xf8) = r[3].uw[0];
                    word(call, call.sp() + 0xfc) = r[3].uw[0];
                    r[2].ud[0] = sx(r[19].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x17c);
                    word(call, call.sp() + 0xe0) = r[2].uw[0];
                    r[2].ud[0] = sx(r[17].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x40);
                    word(call, call.sp() + 0xe4) = r[2].uw[0];
                    word(call, call.sp() + 0xe8) = r[3].uw[0];
                    word(call, call.sp() + 0xec) = r[3].uw[0];
                    r[4].ud[0] = 0;
                    r[5] = r[23];
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = sx(call.sp() + 0xf0);
                    r[9] = r[8];
                    r[10] = r[8];
                    r[11] = r[22];
                    if (call.callGuest(8, 0x15c630, 0x1c33d8)) // set2DSprite
                        return;
                }
            }
        L1c33d8:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1c33dc:
            r[2].ud[0] = sd(r[19].ud[0]) < 20 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c32b8))
                    return;
                goto L1c32b8;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1c33ec:
            r[2].ud[0] = sd(r[17].ud[0]) < 20 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c32ac))
                    return;
                goto L1c32ac;
            }
            f[1] = word(call, r[18].uw[0]);
            f[0] = gpWord(call, -0x7f80);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, r[18].uw[0]) = f[0];
            f[1] = word(call, r[18].uw[0] + 0x8);
            f[0] = gpWord(call, -0x7f80);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, r[18].uw[0] + 0x8) = f[0];
            r[2].ud[0] = 0x58;
            word(call, call.sp() + 0x110) = r[2].uw[0];
            r[2].ud[0] = 0x60;
            word(call, call.sp() + 0x114) = r[2].uw[0];
            r[2].ud[0] = 0xc;
            word(call, call.sp() + 0x118) = r[2].uw[0];
            word(call, call.sp() + 0x11c) = r[2].uw[0];
            f[1] = word(call, r[18].uw[0] + 0x8);
            r[2].ud[0] = 0x42800000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fadd(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x41000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x1c3460)) // fptosi
                return;
        L1c3460:
            r[17] = r[2];
            r[2].ud[0] = 0x43be0000;
            f[1] = r[2].uw[0];
            f[0] = word(call, r[18].uw[0]);
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x41000000;
            f[0] = r[2].uw[0];
            f[21] = bozo::fadd(call.ctx, f[0], f[1]);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1c3490)) // fptosi
                return;
        L1c3490:
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1c349c)) // fptosi
                return;
        L1c349c:
            word(call, call.sp() + 0x100) = r[2].uw[0];
            word(call, call.sp() + 0x104) = r[17].uw[0];
            r[2].ud[0] = 0xc;
            word(call, call.sp() + 0x108) = r[2].uw[0];
            word(call, call.sp() + 0x10c) = r[2].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0x100);
            r[7].ud[0] = sx(call.sp() + 0x110);
            r[8].ud[0] = 7;
            r[9] = r[8];
            f[12] = f[20];
            if (call.callGuest(8, 0x15e540, 0x1c34d4)) // set2DSprite
                return;
        L1c34d4:
            r[21] = {};
            goto L1c364c;
        L1c34e0:
            r[18].ud[0] = sx(r[21].uw[0] << 5);
            r[6].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] + 0xac0));
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                f[20] = word(call, r[1].uw[0] + 0xab0);
                f[0] = gpWord(call, -0x7f80);
                f[12] = bozo::fmul(call.ctx, f[0], f[20]);
                if (call.callGuest(8, 0x1110b0, 0x1c3518)) // fptosi
                    return;
            L1c3518:
                r[17] = r[2];
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[21] = word(call, r[1].uw[0] + 0xab8);
                f[0] = gpWord(call, -0x7f80);
                f[12] = bozo::fmul(call.ctx, f[0], f[21]);
                if (call.callGuest(8, 0x1110b0, 0x1c353c)) // fptosi
                    return;
            L1c353c:
                r[18] = r[2];
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fadd(call.ctx, f[0], f[20]);
                r[2].ud[0] = 0x43200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1c3568)) // fptosi
                    return;
            L1c3568:
                r[19] = r[2];
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fadd(call.ctx, f[0], f[21]);
                r[2].ud[0] = 0x43200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1c3594)) // fptosi
                    return;
            L1c3594:
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[8].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[8].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x78f0));
                r[7].ud[0] = sx(world().equipMasuisyou);
                r[6].ud[0] = 1;
                if (r[7].ud[0] == r[6].ud[0])
                {
                    r[3] = r[6];
                }
                r[6].ud[0] = sx(r[8].uw[0] << 4);
                r[6].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
                r[6].ud[0] = sx(0xffffffff);
                if (r[7].ud[0] != r[6].ud[0])
                {
                    r[6].ud[0] = 1;
                    if (r[3].ud[0] == r[6].ud[0])
                    {
                        r[2].ud[0] = 0x58;
                        word(call, call.sp() + 0x130) = r[2].uw[0];
                        r[2].ud[0] = 0x70;
                        word(call, call.sp() + 0x134) = r[2].uw[0];
                        r[3].ud[0] = 8;
                        word(call, call.sp() + 0x138) = r[3].uw[0];
                        word(call, call.sp() + 0x13c) = r[3].uw[0];
                        r[2].ud[0] = sx(r[17].uw[0] + 0x180);
                        word(call, call.sp() + 0x120) = r[2].uw[0];
                        r[2].ud[0] = sx(r[18].uw[0] + 0x44);
                        word(call, call.sp() + 0x124) = r[2].uw[0];
                        word(call, call.sp() + 0x128) = r[3].uw[0];
                        word(call, call.sp() + 0x12c) = r[3].uw[0];
                        r[4].ud[0] = 0;
                        r[5] = r[20];
                        r[6].ud[0] = sx(call.sp() + 0x120);
                        r[7].ud[0] = sx(call.sp() + 0x130);
                        r[8] = r[22];
                        if (call.callGuest(8, 0x15c310, 0x1c3648)) // set2DSprite
                            return;
                    }
                }
            }
        L1c3648:
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L1c364c:
            r[3].ud[0] = sd(r[21].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c34e0))
                    return;
                goto L1c34e0;
            }
            r[21] = {};
            goto L1c37e4;
        L1c3664:
            r[18].ud[0] = sx(r[21].uw[0] << 6);
            r[6].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x49a0));
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x497c));
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    f[20] = word(call, r[1].uw[0] - 0x4990);
                    f[0] = gpWord(call, -0x7f80);
                    f[12] = bozo::fmul(call.ctx, f[0], f[20]);
                    if (call.callGuest(8, 0x1110b0, 0x1c36b0)) // fptosi
                        return;
                L1c36b0:
                    r[17] = r[2];
                    r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[21] = word(call, r[1].uw[0] - 0x4988);
                    f[0] = gpWord(call, -0x7f80);
                    f[12] = bozo::fmul(call.ctx, f[0], f[21]);
                    if (call.callGuest(8, 0x1110b0, 0x1c36d4)) // fptosi
                        return;
                L1c36d4:
                    r[18] = r[2];
                    r[2].ud[0] = 0x42a00000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fadd(call.ctx, f[0], f[20]);
                    r[2].ud[0] = 0x43200000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1c3700)) // fptosi
                        return;
                L1c3700:
                    r[19] = r[2];
                    r[2].ud[0] = 0x42a00000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fadd(call.ctx, f[0], f[21]);
                    r[2].ud[0] = 0x43200000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1c372c)) // fptosi
                        return;
                L1c372c:
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 2);
                    r[8].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[8].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x78f0));
                    r[7].ud[0] = sx(world().equipMasuisyou);
                    r[6].ud[0] = 1;
                    if (r[7].ud[0] == r[6].ud[0])
                    {
                        r[3] = r[6];
                    }
                    r[6].ud[0] = sx(r[8].uw[0] << 4);
                    r[6].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
                    r[6].ud[0] = sx(0xffffffff);
                    if (r[7].ud[0] != r[6].ud[0])
                    {
                        r[6].ud[0] = 1;
                        if (r[3].ud[0] == r[6].ud[0])
                        {
                            r[2].ud[0] = 0x50;
                            word(call, call.sp() + 0x150) = r[2].uw[0];
                            r[2].ud[0] = 0x60;
                            word(call, call.sp() + 0x154) = r[2].uw[0];
                            r[3].ud[0] = 8;
                            word(call, call.sp() + 0x158) = r[3].uw[0];
                            word(call, call.sp() + 0x15c) = r[3].uw[0];
                            r[2].ud[0] = sx(r[17].uw[0] + 0x180);
                            word(call, call.sp() + 0x140) = r[2].uw[0];
                            r[2].ud[0] = sx(r[18].uw[0] + 0x44);
                            word(call, call.sp() + 0x144) = r[2].uw[0];
                            word(call, call.sp() + 0x148) = r[3].uw[0];
                            word(call, call.sp() + 0x14c) = r[3].uw[0];
                            r[4].ud[0] = 0;
                            r[5] = r[20];
                            r[6].ud[0] = sx(call.sp() + 0x140);
                            r[7].ud[0] = sx(call.sp() + 0x150);
                            r[8] = r[22];
                            if (call.callGuest(8, 0x15c310, 0x1c37e0)) // set2DSprite
                                return;
                        }
                    }
                }
            }
        L1c37e0:
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L1c37e4:
            r[3].ud[0] = sd(r[21].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c3664))
                    return;
                goto L1c3664;
            }
            r[21] = {};
            goto L1c3968;
        L1c37fc:
            r[18].ud[0] = sx(r[21].uw[0] << 5);
            r[6].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x436c));
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                f[20] = word(call, r[1].uw[0] - 0x4380);
                f[0] = gpWord(call, -0x7f80);
                f[12] = bozo::fmul(call.ctx, f[0], f[20]);
                if (call.callGuest(8, 0x1110b0, 0x1c3834)) // fptosi
                    return;
            L1c3834:
                r[17] = r[2];
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[21] = word(call, r[1].uw[0] - 0x4378);
                f[0] = gpWord(call, -0x7f80);
                f[12] = bozo::fmul(call.ctx, f[0], f[21]);
                if (call.callGuest(8, 0x1110b0, 0x1c3858)) // fptosi
                    return;
            L1c3858:
                r[18] = r[2];
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fadd(call.ctx, f[0], f[20]);
                r[2].ud[0] = 0x43200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1c3884)) // fptosi
                    return;
            L1c3884:
                r[19] = r[2];
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fadd(call.ctx, f[0], f[21]);
                r[2].ud[0] = 0x43200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1c38b0)) // fptosi
                    return;
            L1c38b0:
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[8].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[8].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x78f0));
                r[7].ud[0] = sx(world().equipMasuisyou);
                r[6].ud[0] = 1;
                if (r[7].ud[0] == r[6].ud[0])
                {
                    r[3] = r[6];
                }
                r[6].ud[0] = sx(r[8].uw[0] << 4);
                r[6].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
                r[6].ud[0] = sx(0xffffffff);
                if (r[7].ud[0] != r[6].ud[0])
                {
                    r[6].ud[0] = 1;
                    if (r[3].ud[0] == r[6].ud[0])
                    {
                        r[2].ud[0] = 0x48;
                        word(call, call.sp() + 0x170) = r[2].uw[0];
                        r[2].ud[0] = 0x68;
                        word(call, call.sp() + 0x174) = r[2].uw[0];
                        r[3].ud[0] = 8;
                        word(call, call.sp() + 0x178) = r[3].uw[0];
                        word(call, call.sp() + 0x17c) = r[3].uw[0];
                        r[2].ud[0] = sx(r[17].uw[0] + 0x180);
                        word(call, call.sp() + 0x160) = r[2].uw[0];
                        r[2].ud[0] = sx(r[18].uw[0] + 0x44);
                        word(call, call.sp() + 0x164) = r[2].uw[0];
                        word(call, call.sp() + 0x168) = r[3].uw[0];
                        word(call, call.sp() + 0x16c) = r[3].uw[0];
                        r[4].ud[0] = 0;
                        r[5] = r[20];
                        r[6].ud[0] = sx(call.sp() + 0x160);
                        r[7].ud[0] = sx(call.sp() + 0x170);
                        r[8] = r[22];
                        if (call.callGuest(8, 0x15c310, 0x1c3964)) // set2DSprite
                            return;
                    }
                }
            }
        L1c3964:
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L1c3968:
            r[3].ud[0] = sd(r[21].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c37fc))
                    return;
                goto L1c37fc;
            }
            r[3].ud[0] = sx(word(call, call.sp() + 0xc0));
            w.dunMapReady = r[3].uw[0];
            r[3].ud[0] = sx(word(call, call.sp() + 0xd0));
            world().equipMasuisyou = r[3].uw[0];
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x190, saves);
    }
    DC_RESUMES(0x1c3180, 0x1c327c, 0x1c329c, 0x1c33d8, 0x1c32b8, 0x1c32ac, 0x1c3460, 0x1c3490, 0x1c349c, 0x1c34d4,
               0x1c3518, 0x1c353c, 0x1c3568, 0x1c3594, 0x1c3648, 0x1c34e0, 0x1c36b0, 0x1c36d4, 0x1c3700, 0x1c372c,
               0x1c37e0, 0x1c3664, 0x1c3834, 0x1c3858, 0x1c3884, 0x1c38b0, 0x1c3964, 0x1c37fc);

    // int CDungeonMap::SetCharaDoor(int): the doors near the character set.
    DC_ROUTINE(0x1cb230, "SetCharaDoor__11CDungeonMapFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cb270: goto L1cb270;
        case 0x1cb328: goto L1cb328;
        case 0x1cb3cc: goto L1cb3cc;
        case 0x1cb470: goto L1cb470;
        case 0x1cb514: goto L1cb514;
        case 0x1cb5b4: goto L1cb5b4;
        case 0x1cb2a0: goto L1cb2a0;
        case 0x1cb2b4: goto L1cb2b4;
        case 0x1cb2e8: goto L1cb2e8;
        case 0x1cb340: goto L1cb340;
        case 0x1cb354: goto L1cb354;
        case 0x1cb388: goto L1cb388;
        case 0x1cb3e4: goto L1cb3e4;
        case 0x1cb3f8: goto L1cb3f8;
        case 0x1cb42c: goto L1cb42c;
        case 0x1cb488: goto L1cb488;
        case 0x1cb49c: goto L1cb49c;
        case 0x1cb4d0: goto L1cb4d0;
        case 0x1cb52c: goto L1cb52c;
        case 0x1cb540: goto L1cb540;
        case 0x1cb574: goto L1cb574;
        case 0x1cb5cc: goto L1cb5cc;
        case 0x1cb5e0: goto L1cb5e0;
        case 0x1cb614: goto L1cb614;
        default: break;
        }
        call.open(0x230, saves);
        r[17] = r[4];
        r[16] = {};
        r[1].ud[0] = r[5].ud[0] < 0x6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29bf30;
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
                case 0x1cb270: goto L1cb270;
                case 0x1cb328: goto L1cb328;
                case 0x1cb3cc: goto L1cb3cc;
                case 0x1cb470: goto L1cb470;
                case 0x1cb514: goto L1cb514;
                case 0x1cb5b4: goto L1cb5b4;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1cb270:
            r[2].ud[0] = sx(w.dunStatus);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[6].ud[0] = 0x40;
                r[7] = {};
                r[8].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1ca290, 0x1cb2a0)) // CDungeonMap::CreatPartsList
                    return;
            L1cb2a0:
                r[16] = r[2];
                if (sd(r[16].ud[0]) > 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x1cb2b4)) // rand
                        return;
                L1cb2b4:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = r[16].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1cb2e8)) // fptosi
                        return;
                L1cb2e8:
                    r[5].ud[0] = 0x3b;
                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                    r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x63b0) = r[5].uw[0];
                    goto L1cb64c;
                L1cb328:
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    r[6].ud[0] = 0x40;
                    r[7].ud[0] = 9;
                    r[8].ud[0] = 0xc;
                    if (call.callGuest(8, 0x1ca290, 0x1cb340)) // CDungeonMap::CreatPartsList
                        return;
                L1cb340:
                    r[16] = r[2];
                    if (sd(r[16].ud[0]) > 0)
                    {
                        if (call.callGuest(8, 0x1046f8, 0x1cb354)) // rand
                            return;
                    L1cb354:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        f[0] = r[16].uw[0];
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1cb388)) // fptosi
                            return;
                    L1cb388:
                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                        r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] + 0x1c58);
                        r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                        r[2].ud[0] = sx(word(call, r[3].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x2e);
                        word(call, r[3].uw[0]) = r[2].uw[0];
                        goto L1cb64c;
                    L1cb3cc:
                        r[5].ud[0] = sx(call.sp() + 0x30);
                        r[6].ud[0] = 0x40;
                        r[7].ud[0] = 9;
                        r[8].ud[0] = 0xc;
                        if (call.callGuest(8, 0x1ca290, 0x1cb3e4)) // CDungeonMap::CreatPartsList
                            return;
                    L1cb3e4:
                        r[16] = r[2];
                        if (sd(r[16].ud[0]) > 0)
                        {
                            if (call.callGuest(8, 0x1046f8, 0x1cb3f8)) // rand
                                return;
                        L1cb3f8:
                            f[0] = r[2].uw[0];
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            f[0] = r[16].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[2].ud[0] = 0x4f000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1cb42c)) // fptosi
                                return;
                        L1cb42c:
                            r[2].ud[0] = sx(r[2].uw[0] << 3);
                            r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                            r[3].ud[0] = sx(r[2].uw[0] + 0x1c58);
                            r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                            r[2].ud[0] = sx(word(call, r[3].uw[0]));
                            r[2].ud[0] = sx(r[2].uw[0] + 0x33);
                            word(call, r[3].uw[0]) = r[2].uw[0];
                            goto L1cb64c;
                        L1cb470:
                            r[5].ud[0] = sx(call.sp() + 0x30);
                            r[6].ud[0] = 0x40;
                            r[7].ud[0] = 9;
                            r[8].ud[0] = 0xc;
                            if (call.callGuest(8, 0x1ca290, 0x1cb488)) // CDungeonMap::CreatPartsList
                                return;
                        L1cb488:
                            r[16] = r[2];
                            if (sd(r[16].ud[0]) > 0)
                            {
                                if (call.callGuest(8, 0x1046f8, 0x1cb49c)) // rand
                                    return;
                            L1cb49c:
                                f[0] = r[2].uw[0];
                                f[1] = bozo::ps2f::fromInt(f[0]);
                                f[0] = r[16].uw[0];
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                r[2].ud[0] = 0x4f000000;
                                f[0] = r[2].uw[0];
                                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                if (call.callGuest(8, 0x1110b0, 0x1cb4d0)) // fptosi
                                    return;
                            L1cb4d0:
                                r[2].ud[0] = sx(r[2].uw[0] << 3);
                                r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[3].ud[0] = sx(r[2].uw[0] << 2);
                                r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                r[3].ud[0] = sx(r[2].uw[0] + 0x1c58);
                                r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                                r[2].ud[0] = sx(r[2].uw[0] + 0x37);
                                word(call, r[3].uw[0]) = r[2].uw[0];
                                goto L1cb64c;
                            L1cb514:
                                r[5].ud[0] = sx(call.sp() + 0x30);
                                r[6].ud[0] = 0x40;
                                r[7] = {};
                                r[8].ud[0] = sx(0xffffffff);
                                if (call.callGuest(8, 0x1ca290, 0x1cb52c)) // CDungeonMap::CreatPartsList
                                    return;
                            L1cb52c:
                                r[16] = r[2];
                                if (sd(r[16].ud[0]) > 0)
                                {
                                    if (call.callGuest(8, 0x1046f8, 0x1cb540)) // rand
                                        return;
                                L1cb540:
                                    f[0] = r[2].uw[0];
                                    f[1] = bozo::ps2f::fromInt(f[0]);
                                    f[0] = r[16].uw[0];
                                    f[0] = bozo::ps2f::fromInt(f[0]);
                                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                    r[2].ud[0] = 0x4f000000;
                                    f[0] = r[2].uw[0];
                                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                    if (call.callGuest(8, 0x1110b0, 0x1cb574)) // fptosi
                                        return;
                                L1cb574:
                                    r[5].ud[0] = 0x44;
                                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                                    r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                                    r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                    r[1].ud[0] = 0x10000;
                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    word(call, r[1].uw[0] - 0x63b0) = r[5].uw[0];
                                    goto L1cb64c;
                                L1cb5b4:
                                    r[5].ud[0] = sx(call.sp() + 0x30);
                                    r[6].ud[0] = 0x40;
                                    r[7] = {};
                                    r[8].ud[0] = sx(0xffffffff);
                                    if (call.callGuest(8, 0x1ca290, 0x1cb5cc)) // CDungeonMap::CreatPartsList
                                        return;
                                L1cb5cc:
                                    r[16] = r[2];
                                    if (sd(r[16].ud[0]) > 0)
                                    {
                                        if (call.callGuest(8, 0x1046f8, 0x1cb5e0)) // rand
                                            return;
                                    L1cb5e0:
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                        f[0] = r[16].uw[0];
                                        f[0] = bozo::ps2f::fromInt(f[0]);
                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1cb614)) // fptosi
                                            return;
                                    L1cb614:
                                        r[5].ud[0] = 0x45;
                                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                                        r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                                        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                                        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                                        r[1].ud[0] = 0x10000;
                                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                        word(call, r[1].uw[0] - 0x63b0) = r[5].uw[0];
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L1cb64c:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x230, saves);
    }
    DC_RESUMES(0x1cb230, 0x1cb270, 0x1cb328, 0x1cb3cc, 0x1cb470, 0x1cb514, 0x1cb5b4, 0x1cb2a0, 0x1cb2b4, 0x1cb2e8,
               0x1cb340, 0x1cb354, 0x1cb388, 0x1cb3e4, 0x1cb3f8, 0x1cb42c, 0x1cb488, 0x1cb49c, 0x1cb4d0, 0x1cb52c,
               0x1cb540, 0x1cb574, 0x1cb5cc, 0x1cb5e0, 0x1cb614);

    // CDungeonMap::DrawNPCDraw(): it calls sceVu0CopyVector, CTextureManager::ReloadTexture, CCharacter::TextureAnime.
    DC_ROUTINE(0x1c1f80, "DrawNPCDraw__11CDungeonMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c1ff4: goto L1c1ff4;
        case 0x1c2004: goto L1c2004;
        case 0x1c2078: goto L1c2078;
        case 0x1c2148: goto L1c2148;
        case 0x1c2160: goto L1c2160;
        case 0x1c2170: goto L1c2170;
        case 0x1c2184: goto L1c2184;
        case 0x1c1fbc: goto L1c1fbc;
        case 0x1c1fb0: goto L1c1fb0;
        default: break;
        }
        call.open(0x90, saves);
        r[20] = r[4];
        r[16] = {};
        goto L1c21b0;
    L1c1fb0:
        r[17] = {};
        goto L1c2188;
    L1c1fbc:
        r[19].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4154));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[17].uw[0] << 4);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[21].ud[0] = sx(r[2].uw[0] + 0x4fd8);
            r[21].ud[0] = sx(r[21].uw[0] + 0x7ff8);
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5] = r[21];
            if (call.callGuest(8, 0x121830, 0x1c1ff4)) // sceVu0CopyVector
                return;
        L1c1ff4:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5] = r[21];
            if (call.callGuest(8, 0x121830, 0x1c2004)) // sceVu0CopyVector
                return;
        L1c2004:
            r[2] = r[19];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x3060);
            f[0] = word(call, call.sp() + 0x70);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x70) = f[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x305c);
            f[0] = word(call, call.sp() + 0x74);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x74) = f[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x3058);
            f[0] = word(call, call.sp() + 0x78);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x78) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x7c) = r[2].uw[0];
            r[19].ud[0] = sx(r[19].uw[0] + 0x3df8);
            r[19].ud[0] = sx(r[19].uw[0] + 0x7ff8);
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x70);
            r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x1c2078))
                return;
        L1c2078:
            r[3].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x2f30));
            r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x3);
            }
            r[2].ud[0] = 3;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(0xffffffff);
            }
            r[2].ud[0] = 0xffffffffc2b40000ull;
            f[1] = r[2].uw[0];
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            f[2] = gpWord(call, -0x7f50);
            f[1] = bozo::fmul(call.ctx, f[2], f[0]);
            r[2].ud[0] = 0x43340000;
            f[0] = r[2].uw[0];
            f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x304c);
            f[13] = bozo::fadd(call.ctx, f[13], f[0]);
            {
                const bool c = bozo::ps2f::le(f[13], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L1c210c;
            }
            f[0] = gpWord(call, -0x7a34);
            f[13] = bozo::fsub(call.ctx, f[13], f[0]);
        L1c210c:
            f[0] = gpWord(call, -0x7a24);
            {
                const bool c = bozo::ps2f::lt(f[13], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c2128;
            }
            f[0] = gpWord(call, -0x7a20);
            f[13] = bozo::fadd(call.ctx, f[13], f[0]);
        L1c2128:
            f[12] = 0;
            f[14] = f[12];
            r[4] = r[19];
            r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x1c2148))
                return;
        L1c2148:
            r[6].ud[0] = sx(r[16].uw[0] + 0x40);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x133070, 0x1c2160)) // CTextureManager::ReloadTexture
                return;
        L1c2160:
            r[5].ud[0] = sx(r[16].uw[0] + 0x40);
            r[4] = r[19];
            if (call.callGuest(8, 0x138050, 0x1c2170)) // CCharacter::TextureAnime
                return;
        L1c2170:
            r[4] = r[19];
            r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xac));
            if (call.callGuest(8, r[25].uw[0], 0x1c2184))
                return;
        L1c2184:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1c2188:
            r[3].ud[0] = 0x1330;
            r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
            r[3].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x2ef0));
            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c1fbc))
                    return;
                goto L1c1fbc;
            }
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c21b0:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c1fb0))
                return;
            goto L1c1fb0;
        }
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1c1f80, 0x1c1ff4, 0x1c2004, 0x1c2078, 0x1c2148, 0x1c2160, 0x1c2170, 0x1c2184, 0x1c1fbc, 0x1c1fb0);

    // CDungeonMap::StepNPC(): a leaf (no calls).
    DC_ROUTINE(0x1c21f0, "StepNPC__11CDungeonMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c2288: goto L1c2288;
        case 0x1c2210: goto L1c2210;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1c228c;
    L1c2210:
        r[3].ud[0] = 0x1330;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x303c));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x3038));
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4154));
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x3034));
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[4].ud[0] = sx(r[5].uw[0] + 0x3df8);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                        if (call.callGuest(8, r[25].uw[0], 0x1c2288))
                            return;
                    }
                }
            }
        }
    L1c2288:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c228c:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c2210))
                return;
            goto L1c2210;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1c21f0, 0x1c2288, 0x1c2210);

    // CDungeonMap::NPCSetMotion(int, int): a leaf (no calls).
    DC_ROUTINE(0x1c22b0, "NPCSetMotion__11CDungeonMapFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x1330;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x35a8) = r[6].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x35ac) = 0;
        r[3].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x35b0) = r[3].uw[0];
        return;
    }

    // CDungeonMap::NPCSetMotion(int, int, float, int): a leaf (no calls).
    DC_ROUTINE(0x1c22f0, "NPCSetMotion__11CDungeonMapFiifi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[3].ud[0] = 0x1330;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x35a8) = r[6].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x35ac) = r[7].uw[0];
        r[3].ud[0] = 0xffffffffbf800000ull;
        r[4].ud[0] = sx(r[4].uw[0] + 0x4a58);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        word(call, r[4].uw[0]) = r[3].uw[0];
        word(call, r[4].uw[0]) = f[12];
        return;
    }

    // CDungeonMap::GetFrameSearch(char *): it calls CDungeonParts::GetSearchFrame.
    DC_ROUTINE(0x1c2330, "GetFrameSearch__11CDungeonMapFPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c2380: goto L1c2380;
        case 0x1c2358: goto L1c2358;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = {};
        goto L1c2394;
    L1c2358:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x490);
        r[5] = r[17];
        if (call.callGuest(8, 0x1c1590, 0x1c2380)) // CDungeonParts::GetSearchFrame
            return;
    L1c2380:
        if (r[2].ud[0] != 0)
        {
        }
        else
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c2394:
            r[2].ud[0] = sd(r[16].ud[0]) < 72 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c2358))
                    return;
                goto L1c2358;
            }
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1c2330, 0x1c2380, 0x1c2358);

    // CDungeonMap::DrawMapFreeStyle(): it calls CDungeonMap::ClearNPC_Cash, CDungeonParts::Draw,
    // CDungeonMap::ReservNPC_Draw.
    DC_ROUTINE(0x1c23c0, "DrawMapFreeStyle__11CDungeonMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c23e0: goto L1c23e0;
        case 0x1c2414: goto L1c2414;
        case 0x1c2464: goto L1c2464;
        case 0x1c2420: goto L1c2420;
        case 0x1c23ec: goto L1c23ec;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x1c1e70, 0x1c23e0)) // CDungeonMap::ClearNPC_Cash
            return;
    L1c23e0:
        r[16] = {};
        goto L1c2478;
    L1c23ec:
        r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0x580) = 0;
        word(call, r[3].uw[0] + 0x584) = 0;
        word(call, r[3].uw[0] + 0x588) = 0;
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x58c) = r[2].uw[0];
        half(call, r[3].uw[0] + 0x590) = static_cast<uint16_t>(0);
        r[4].ud[0] = sx(r[3].uw[0] + 0x490);
        if (call.callGuest(8, 0x1c16d0, 0x1c2414)) // CDungeonParts::Draw
            return;
    L1c2414:
        r[18] = {};
        goto L1c2468;
    L1c2420:
        r[3].ud[0] = 0x1330;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x3040));
        if (r[3].ud[0] == r[16].ud[0])
        {
            f[14] = 0;
            f[12] = f[14];
            f[13] = f[14];
            r[4] = r[17];
            r[5] = r[18];
            r[6] = {};
            if (call.callGuest(8, 0x1c1eb0, 0x1c2464)) // CDungeonMap::ReservNPC_Draw
                return;
        }
    L1c2464:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1c2468:
        r[3].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c2420))
                return;
            goto L1c2420;
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c2478:
        r[3].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x640));
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c23ec))
                return;
            goto L1c23ec;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1c23c0, 0x1c23e0, 0x1c2414, 0x1c2464, 0x1c2420, 0x1c23ec);

    // CDungeonMap::DrawMapCalc(int): it calls CDungeonParts::DrawCalc.
    DC_ROUTINE(0x1c24c0, "DrawMapCalc__11CDungeonMapFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c25ec: goto L1c25ec;
        case 0x1c2504: goto L1c2504;
        case 0x1c24f8: goto L1c24f8;
        case 0x1c2640: goto L1c2640;
        case 0x1c2620: goto L1c2620;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[3].ud[0] = 1;
        if (r[18].ud[0] == r[3].ud[0])
        {
            r[16] = {};
            goto L1c2600;
        L1c24f8:
            r[17] = {};
            goto L1c25f0;
        L1c2504:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[5].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[5].uw[0] + 0x1c58);
            r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
            r[6].ud[0] = sx(word(call, r[3].uw[0]));
            r[4].ud[0] = sx(0xffffffff);
            if (r[6].ud[0] != r[4].ud[0])
            {
                r[2].ud[0] = sx(r[5].uw[0] + 0x1c5c);
                r[2].ud[0] = sx(r[2].uw[0] + 0x7ff8);
                r[5].ud[0] = sx(word(call, r[2].uw[0]));
                r[4].ud[0] = sx(r[6].uw[0] << 3);
                r[4].ud[0] = sx(r[4].uw[0] - r[6].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 4);
                r[4].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                half(call, r[4].uw[0] + 0x590) = static_cast<uint16_t>(r[5].uw[0]);
                r[5].ud[0] = sx(word(call, r[3].uw[0]));
                r[4].ud[0] = sx(r[5].uw[0] << 3);
                r[4].ud[0] = sx(r[4].uw[0] - r[5].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 4);
                r[5].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                r[4].ud[0] = 0x43200000;
                f[1] = r[4].uw[0];
                f[0] = r[17].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, r[5].uw[0] + 0x580) = f[0];
                word(call, r[5].uw[0] + 0x584) = 0;
                f[0] = r[16].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                word(call, r[5].uw[0] + 0x588) = f[0];
                r[4].ud[0] = 0x3f800000;
                word(call, r[5].uw[0] + 0x58c) = r[4].uw[0];
                r[4].ud[0] = sx(word(call, r[3].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x490);
                r[5] = r[17];
                r[6] = r[16];
                r[7].ud[0] = sx(word(call, r[2].uw[0]));
                r[8] = r[18];
                if (call.callGuest(8, 0x1c1850, 0x1c25ec)) // CDungeonParts::DrawCalc
                    return;
            }
        L1c25ec:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1c25f0:
            r[3].ud[0] = sd(r[17].ud[0]) < 20 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c2504))
                    return;
                goto L1c2504;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c2600:
            r[3].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c24f8))
                    return;
                goto L1c24f8;
            }
        }
        else
        {
            r[16] = {};
            goto L1c2644;
        L1c2620:
            r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x490);
            r[5] = {};
            r[6] = {};
            r[7] = {};
            r[8] = r[18];
            if (call.callGuest(8, 0x1c1850, 0x1c2640)) // CDungeonParts::DrawCalc
                return;
        L1c2640:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c2644:
            r[3].ud[0] = sx(r[16].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] - r[16].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[4].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x640));
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c2620))
                    return;
                goto L1c2620;
            }
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c24c0, 0x1c25ec, 0x1c2504, 0x1c24f8, 0x1c2640, 0x1c2620);

    // CDungeonMap::DrawBGModel(CCamera *): it calls CCamera::GetPos, CFrame::SetPosition, MGDraw.
    DC_ROUTINE(0x1c2fc0, "DrawBGModel__11CDungeonMapFP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c2fe8: goto L1c2fe8;
        case 0x1c301c: goto L1c301c;
        case 0x1c3028: goto L1c3028;
        case 0x1c2ff8: goto L1c2ff8;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x124670, 0x1c2fe8)) // CCamera::GetPos
            return;
    L1c2fe8:
        word(call, call.sp() + 0x44) = 0;
        r[16] = {};
        goto L1c302c;
    L1c2ff8:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] + 0x478);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x478));
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x127ee0, 0x1c301c)) // CFrame::SetPosition
                return;
        L1c301c:
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            if (call.callGuest(8, 0x12ed80, 0x1c3028)) // MGDraw
                return;
        }
    L1c3028:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c302c:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c2ff8))
                return;
            goto L1c2ff8;
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c2fc0, 0x1c2fe8, 0x1c301c, 0x1c3028, 0x1c2ff8);

    // CDungeonMap::DrawDummyModel(CCamera *): it calls CCamera::GetPos, DistVector, CFrame::SetPosition, MGDraw.
    DC_ROUTINE(0x1c3060, "DrawDummyModel__11CDungeonMapFP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c3098: goto L1c3098;
        case 0x1c30e4: goto L1c30e4;
        case 0x1c3134: goto L1c3134;
        case 0x1c314c: goto L1c314c;
        case 0x1c30a4: goto L1c30a4;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[3].ud[0] = sx(DC_FIELD(DngMap, dummyDraw, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[5];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x124670, 0x1c3098)) // CCamera::GetPos
                return;
        L1c3098:
            r[16] = {};
            goto L1c3150;
        L1c30a4:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[18].ud[0] = sx(r[3].uw[0] + 0x440);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x440));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x46c));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] << 4);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 0x3c0);
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x123590, 0x1c30e4)) // DistVector
                    return;
            L1c30e4:
                f[2] = DC_FIELD(DngMap, viewLevel, call.ram, r[19].uw[0]);
                r[3].ud[0] = 0x3f800000;
                f[1] = r[3].uw[0];
                f[2] = bozo::fadd(call.ctx, f[1], f[2]);
                r[3].ud[0] = 0x43200000;
                f[1] = r[3].uw[0];
                f[1] = bozo::fmul(call.ctx, f[1], f[2]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1c314c;
                }
                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x46c));
                r[5] = r[17];
                if (call.callGuest(8, 0x127ee0, 0x1c3134)) // CFrame::SetPosition
                    return;
            L1c3134:
                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x46c));
                if (call.callGuest(8, 0x12ed80, 0x1c314c)) // MGDraw
                    return;
            }
        L1c314c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c3150:
            r[3].ud[0] = sx(DC_FIELD(DngMap, dummyDraw, call.ram, r[19].uw[0]));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c30a4))
                    return;
                goto L1c30a4;
            }
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1c3060, 0x1c3098, 0x1c30e4, 0x1c3134, 0x1c314c, 0x1c30a4);

    // CDungeonMap::checkMask(float, float): it calls fptosi.
    DC_ROUTINE(0x1c39c0, "checkMask__11CDungeonMapFff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c3a0c: goto L1c3a0c;
        case 0x1c3a38: goto L1c3a38;
        case 0x1c3a44: goto L1c3a44;
        case 0x1c3b48: goto L1c3b48;
        case 0x1c3b30: goto L1c3b30;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        f[20] = f[13];
        r[17].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 0x42a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[12]);
        r[2].ud[0] = 0x43200000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c3a0c)) // fptosi
            return;
    L1c3a0c:
        r[16] = r[2];
        r[2].ud[0] = 0x42a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[20]);
        r[2].ud[0] = 0x43200000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c3a38)) // fptosi
            return;
    L1c3a38:
        r[5] = {};
        goto L1c3abc;
    L1c3a44:
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[4].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x4ab0));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4aa8));
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x4aac));
                r[3].ud[0] = sd(r[2].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4aa4));
                    r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[17] = r[5];
                    }
                }
            }
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c3abc:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x49b0));
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c3a44))
                return;
            goto L1c3a44;
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[7].ud[0] = sx(r[3].uw[0] + 0x8);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[17].uw[0] << 4);
                r[6].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[4].ud[0] = sx(r[6].uw[0] + 0x3560);
                r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                r[5].ud[0] = sx(word(call, r[4].uw[0]));
                if (r[5].ud[0] != 0)
                {
                    r[5].ud[0] = 1;
                    word(call, r[7].uw[0]) = r[5].uw[0];
                    r[5].ud[0] = sx(r[6].uw[0] + 0x355c);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
                    r[9].ud[0] = sx(word(call, r[5].uw[0]));
                    goto L1c3b90;
                L1c3b30:
                    r[6].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                    r[10].ud[0] = sx(r[6].uw[0] + 0x3558);
                    r[10].ud[0] = sx(r[10].uw[0] + 0x7ff8);
                    r[8].ud[0] = sx(word(call, r[10].uw[0]));
                    goto L1c3b74;
                L1c3b48:
                    r[7].ud[0] = 1;
                    r[6].ud[0] = sx(r[9].uw[0] << 2);
                    r[6].ud[0] = sx(r[6].uw[0] + r[9].uw[0]);
                    r[6].ud[0] = sx(r[6].uw[0] << 2);
                    r[6].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
                    r[6].ud[0] = sx(r[6].uw[0] << 2);
                    r[6].ud[0] = sx(r[6].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x78f0) = r[7].uw[0];
                    r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                L1c3b74:
                    r[7].ud[0] = sx(word(call, r[10].uw[0]));
                    r[6].ud[0] = sx(word(call, r[4].uw[0]));
                    r[6].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
                    r[6].ud[0] = sd(r[8].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                    if (r[6].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1c3b48))
                            return;
                        goto L1c3b48;
                    }
                    r[9].ud[0] = sx(r[9].uw[0] + 0x1);
                L1c3b90:
                    r[6].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                    r[7].ud[0] = sx(word(call, r[5].uw[0]));
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x4aa4));
                    r[6].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
                    r[6].ud[0] = sd(r[9].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                    if (r[6].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1c3b30))
                            return;
                        goto L1c3b30;
                    }
                }
            }
        }
        r[4].ud[0] = 1;
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x78f0) = r[4].uw[0];
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c39c0, 0x1c3a0c, 0x1c3a38, 0x1c3a44, 0x1c3b48, 0x1c3b30);

    // CDungeonMap::FlushCheckMask(): a leaf (no calls).
    DC_ROUTINE(0x1c3c00, "FlushCheckMask__11CDungeonMapFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c3c0c: goto L1c3c0c;
        case 0x1c3c3c: goto L1c3c3c;
        case 0x1c3c64: goto L1c3c64;
        default: break;
        }
        r[6] = {};
        goto L1c3c24;
    L1c3c0c:
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x78f0) = 0;
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1c3c24:
        r[3].ud[0] = sd(r[6].ud[0]) < 400 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c3c0c))
                return;
            goto L1c3c0c;
        }
        r[6] = {};
        goto L1c3c4c;
    L1c3c3c:
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x8) = 0;
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1c3c4c:
        r[3].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c3c3c))
                return;
            goto L1c3c3c;
        }
        r[6] = {};
        goto L1c3ca0;
    L1c3c64:
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[3].ud[0] = 0x1e;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x78f0) = r[5].uw[0];
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1c3ca0:
        r[3].ud[0] = sd(r[6].ud[0]) < 400 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c3c64))
                return;
            goto L1c3c64;
        }
        return;
    }
    DC_RESUMES(0x1c3c00, 0x1c3c0c, 0x1c3c3c, 0x1c3c64);

    // CDungeonMap::DrawFireFreeStyle(CFrameVu1 *, CCameraFollow *): it calls sceVu0CopyVector, CCamera::GetPos,
    // sceVu0ScaleVectorXYZ, CTextureManager::GetTexture, CFireOmni::SetTexture, CFireOmni::FireCreate, sinf, cosf and
    // others.
    DC_ROUTINE(0x1c3cc0, "DrawFireFreeStyle__11CDungeonMapFP9CFrameVu1P13CCameraFollow", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1c3d10: goto L1c3d10;
        case 0x1c3d20: goto L1c3d20;
        case 0x1c3d34: goto L1c3d34;
        case 0x1c3d50: goto L1c3d50;
        case 0x1c3d70: goto L1c3d70;
        case 0x1c3d84: goto L1c3d84;
        case 0x1c3d90: goto L1c3d90;
        case 0x1c3db8: goto L1c3db8;
        case 0x1c3e5c: goto L1c3e5c;
        case 0x1c3e74: goto L1c3e74;
        case 0x1c3e8c: goto L1c3e8c;
        case 0x1c3ea4: goto L1c3ea4;
        case 0x1c3f64: goto L1c3f64;
        case 0x1c3f74: goto L1c3f74;
        case 0x1c3f98: goto L1c3f98;
        case 0x1c3fb0: goto L1c3fb0;
        case 0x1c3dc4: goto L1c3dc4;
        case 0x1c3da4: goto L1c3da4;
        case 0x1c4030: goto L1c4030;
        case 0x1c4044: goto L1c4044;
        case 0x1c4058: goto L1c4058;
        case 0x1c4074: goto L1c4074;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[6];
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(r[5].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c3d10)) // sceVu0CopyVector
            return;
    L1c3d10:
        r[4] = r[20];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x124670, 0x1c3d20)) // CCamera::GetPos
            return;
    L1c3d20:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5] = r[4];
        f[12] = gpWord(call, -0x7f80);
        if (call.callGuest(8, 0x122118, 0x1c3d34)) // sceVu0ScaleVectorXYZ
            return;
    L1c3d34:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29be48;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1c3d50)) // CTextureManager::GetTexture
            return;
    L1c3d50:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29be58;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1c3d70)) // CTextureManager::GetTexture
            return;
    L1c3d70:
        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x161aa0, 0x1c3d84)) // C::SetTexture
            return;
    L1c3d84:
        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
        if (call.callGuest(8, 0x1617c0, 0x1c3d90)) // CFireOmni::FireCreate
            return;
    L1c3d90:
        r[2].ud[0] = 0x467a0000;
        f[20] = r[2].uw[0];
        r[17] = {};
        goto L1c3fcc;
    L1c3da4:
        r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x5a0);
        if (call.callGuest(8, 0x121830, 0x1c3db8)) // sceVu0CopyVector
            return;
    L1c3db8:
        r[16] = {};
        goto L1c3fb4;
    L1c3dc4:
        r[3].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0] + 0x4b0);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = word(call, r[2].uw[0] + 0x4b4);
        r[22].ud[0] = sx(call.sp() + 0xa4);
        word(call, r[22].uw[0]) = f[0];
        f[0] = word(call, r[2].uw[0] + 0x4b8);
        r[19].ud[0] = sx(call.sp() + 0xa8);
        word(call, r[19].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[23].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x510)));
        f[21] = word(call, r[3].uw[0] + 0x600);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[21]);
            call.leaveCondition(c);
            if (c)
                goto L1c3ec8;
        }
        r[2].ud[0] = 0x42b40000;
        f[1] = r[2].uw[0];
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[0], f[21]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7f50);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x43340000;
        f[0] = r[2].uw[0];
        f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x11d8a0, 0x1c3e5c)) // sinf
            return;
    L1c3e5c:
        f[1] = word(call, r[19].uw[0]);
        f[1] = f[1] ^ 0x80000000;
        f[22] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x11d6b0, 0x1c3e74)) // cosf
            return;
    L1c3e74:
        f[1] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[23] = bozo::fsub(call.ctx, f[22], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x11d8a0, 0x1c3e8c)) // sinf
            return;
    L1c3e8c:
        f[1] = word(call, call.sp() + 0xa0);
        f[1] = f[1] ^ 0x80000000;
        f[22] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x11d6b0, 0x1c3ea4)) // cosf
            return;
    L1c3ea4:
        f[1] = word(call, r[19].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[3] = bozo::fadd(call.ctx, f[22], f[0]);
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[2].uw[0];
        f[23] = bozo::fmul(call.ctx, f[23], f[0]);
        goto L1c3ed4;
    L1c3ec8:
        f[23] = word(call, call.sp() + 0xa0);
        f[3] = word(call, r[19].uw[0]);
    L1c3ed4:
        r[2].ud[0] = 0x41200000;
        f[2] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0xb0);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[0], f[23]);
        word(call, call.sp() + 0xa0) = f[0];
        f[1] = word(call, r[22].uw[0]);
        f[0] = word(call, call.sp() + 0xb4);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[22].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xb8);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[1] = bozo::fadd(call.ctx, f[0], f[3]);
        word(call, r[19].uw[0]) = f[1];
        f[3] = word(call, r[22].uw[0]);
        f[0] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        DC_FIELD(DngMap, fireX, call.ram, r[21].uw[0]) = f[0];
        f[0] = bozo::fmul(call.ctx, f[2], f[3]);
        DC_FIELD(DngMap, fireY, call.ram, r[21].uw[0]) = f[0];
        f[0] = bozo::fmul(call.ctx, f[2], f[1]);
        DC_FIELD(DngMap, fireZ, call.ram, r[21].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(DngMap, fireW, call.ram, r[21].uw[0]) = r[2].uw[0];
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
        r[5].ud[0] = 1;
        r[6] = r[5];
        r[7] = r[20];
        r[8].ud[0] = sx(call.sp() + 0xe0);
        r[9] = r[23];
        if (call.callGuest(8, 0x161ac0, 0x1c3f64)) // CFireOmni::DrawFire
            return;
    L1c3f64:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x123590, 0x1c3f74)) // DistVector
            return;
    L1c3f74:
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1c3fb0;
        }
        f[20] = f[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121830, 0x1c3f98)) // sceVu0CopyVector
            return;
    L1c3f98:
        r[2].ud[0] = 0x41200000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = r[4];
        if (call.callGuest(8, 0x122118, 0x1c3fb0)) // sceVu0ScaleVectorXYZ
            return;
    L1c3fb0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c3fb4:
        r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4a2)));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c3dc4))
                return;
            goto L1c3dc4;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1c3fcc:
        r[2].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x640));
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c3da4))
                return;
            goto L1c3da4;
        }
        r[2].ud[0] = 0x41f00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1c4060;
        }
        r[2].ud[0] = 0x41200000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x43fa0000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xf8);
        r[5].ud[0] = sx(call.sp() + 0xfc);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x15ac00, 0x1c4030)) // SndGetVolPan
            return;
    L1c4030:
        r[4].ud[0] = 0x35;
        f[12] = word(call, call.sp() + 0xf8);
        r[5] = {};
        if (call.callGuest(8, 0x15aab0, 0x1c4044)) // SndSetSeVolf
            return;
    L1c4044:
        r[4].ud[0] = 0x35;
        f[12] = word(call, call.sp() + 0xfc);
        r[5] = {};
        if (call.callGuest(8, 0x15ab10, 0x1c4058)) // SndSetSePanf
            return;
    L1c4058:
        goto L1c4074;
    L1c4060:
        r[4].ud[0] = 0x35;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x15a900, 0x1c4074)) // SndSetSeVol
            return;
    L1c4074:
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1c3cc0, 0x1c3d10, 0x1c3d20, 0x1c3d34, 0x1c3d50, 0x1c3d70, 0x1c3d84, 0x1c3d90, 0x1c3db8, 0x1c3e5c,
               0x1c3e74, 0x1c3e8c, 0x1c3ea4, 0x1c3f64, 0x1c3f74, 0x1c3f98, 0x1c3fb0, 0x1c3dc4, 0x1c3da4, 0x1c4030,
               0x1c4044, 0x1c4058, 0x1c4074);

    // copyMapInfo(BUILD_MAP_INFO *, BUILD_MAP_INFO *): a leaf (no calls).
    DC_ROUTINE(0x1c6130, "copyMapInfo__FP14BUILD_MAP_INFOP14BUILD_MAP_INFO", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c616c: goto L1c616c;
        case 0x1c613c: goto L1c613c;
        default: break;
        }
        r[7] = {};
        goto L1c61ac;
    L1c613c:
        r[3].ud[0] = sx(r[7].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[9].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] + r[9].uw[0]);
        r[6].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] + r[9].uw[0]);
        word(call, r[3].uw[0]) = r[6].uw[0];
        r[8] = {};
        goto L1c618c;
    L1c616c:
        r[10].ud[0] = sx(r[8].uw[0] << 2);
        r[3].ud[0] = sx(r[9].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[3].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0] + 0x8) = r[6].uw[0];
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1c618c:
        r[3].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c616c))
                return;
            goto L1c616c;
        }
        r[3].ud[0] = sx(r[9].uw[0] + r[5].uw[0]);
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x48));
        r[3].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x48) = r[6].uw[0];
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1c61ac:
        r[3].ud[0] = sd(r[7].ud[0]) < 400 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c613c))
                return;
            goto L1c613c;
        }
        return;
    }
    DC_RESUMES(0x1c6130, 0x1c616c, 0x1c613c);

    // joinRoom(int, int): it calls copyMapInfo.
    DC_ROUTINE(0x1c61c0, "joinRoom__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1c61e8: goto L1c61e8;
        case 0x1c677c: goto L1c677c;
        case 0x1c68a8: goto L1c68a8;
        case 0x1c65bc: goto L1c65bc;
        case 0x1c6a24: goto L1c6a24;
        default: break;
        }
        call.open(0x10, saves);
        r[12] = r[4];
        r[14] = r[5];
        r[3].ud[0] = 0x1d60000;
        r[4].ud[0] = 0x1d5e460;
        r[3].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56da0;
        if (call.callGuest(8, 0x1c6130, 0x1c61e8)) // copyMapInfo
            return;
    L1c61e8:
        r[7].ud[0] = sx(r[12].uw[0] << 4);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b20;
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[5].ud[0] = sx(r[14].uw[0] << 4);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b20;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[10].ud[0] = sx(word(call, r[3].uw[0]));
        r[14].ud[0] = sx(r[4].uw[0] - r[10].uw[0]);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b24;
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[8].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b24;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[9].ud[0] = sx(word(call, r[3].uw[0]));
        r[15].ud[0] = sx(r[8].uw[0] - r[9].uw[0]);
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[14].uw[0], r[14].uw[0]);
        r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[15].uw[0], r[15].uw[0]);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (sd(r[14].ud[0]) < 0)
            {
                r[6].ud[0] = 2;
                goto L1c6284;
            }
            r[6].ud[0] = 4;
        }
        else
        {
            if (sd(r[15].ud[0]) < 0)
            {
                r[6].ud[0] = 8;
                goto L1c6284;
            }
            r[6].ud[0] = 1;
        }
    L1c6284:
        r[3].ud[0] = 4;
        if (r[6].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 2;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[6].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[6].ud[0] != r[3].ud[0])
                    {
                        goto L1c6500;
                    }
                    r[2].ud[0] = 0x1d60000;
                    r[2].ud[0] = 0x1d65b28;
                    r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                    r[11].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[8].uw[0] - 0x1);
                    r[13].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[4].ud[0] = sx(r[13].uw[0] << 2);
                    r[4].ud[0] = sx(r[4].uw[0] + r[13].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] << 2);
                    r[13].ud[0] = sx(r[11].uw[0] + r[4].uw[0]);
                    r[4].ud[0] = sx(r[13].uw[0] << 3);
                    r[4].ud[0] = sx(r[4].uw[0] + r[13].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] << 1);
                    r[4].ud[0] = sx(r[4].uw[0] + r[13].uw[0]);
                    r[14].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = 0x1d60000;
                    r[4].ud[0] = 0x1d5e4a8;
                    r[13].ud[0] = sx(r[4].uw[0] + r[14].uw[0]);
                    r[4].ud[0] = sx(word(call, r[13].uw[0]));
                    r[4].ud[0] = r[4].ud[0] | 0x4;
                    word(call, r[13].uw[0]) = r[4].uw[0];
                    r[4].ud[0] = 0x1d60000;
                    r[4].ud[0] = 0x1d5e468;
                    r[13].ud[0] = sx(r[4].uw[0] + r[14].uw[0]);
                    r[4].ud[0] = sx(r[12].uw[0] << 2);
                    r[4].ud[0] = sx(r[4].uw[0] + r[13].uw[0]);
                    word(call, r[4].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 0x1d60000;
                    r[3].ud[0] = 0x1d65b2c;
                    r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                    r[3].ud[0] = sx(word(call, r[3].uw[0]));
                    r[3].ud[0] = sx(r[9].uw[0] + r[3].uw[0]);
                    r[13].ud[0] = sx(r[8].uw[0] - r[3].uw[0]);
                    goto L1c6500;
                }
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65b28;
                r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                r[11].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[2].ud[0] = 0x1d60000;
                r[2].ud[0] = 0x1d65b2c;
                r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] - 0x1);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[4].ud[0] = sx(r[11].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[14].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = 0x1d60000;
                r[3].ud[0] = 0x1d5e4a8;
                r[4].ud[0] = sx(r[3].uw[0] + r[14].uw[0]);
                r[3].ud[0] = sx(word(call, r[4].uw[0]));
                r[3].ud[0] = r[3].ud[0] | 0x4;
                word(call, r[4].uw[0]) = r[3].uw[0];
                r[13].ud[0] = 1;
                r[3].ud[0] = 0x1d60000;
                r[3].ud[0] = 0x1d5e468;
                r[4].ud[0] = sx(r[3].uw[0] + r[14].uw[0]);
                r[3].ud[0] = sx(r[12].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[3].uw[0]) = r[13].uw[0];
                r[13].ud[0] = sx(r[9].uw[0] - r[2].uw[0]);
                goto L1c6500;
            }
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b28;
            r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[11].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b2c;
            r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = sx(r[11].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[14].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d5e45c;
            r[4].ud[0] = sx(r[3].uw[0] + r[14].uw[0]);
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = r[3].ud[0] | 0x4;
            word(call, r[4].uw[0]) = r[3].uw[0];
            r[13].ud[0] = 1;
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d5e41c;
            r[4].ud[0] = sx(r[3].uw[0] + r[14].uw[0]);
            r[3].ud[0] = sx(r[12].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[3].uw[0]) = r[13].uw[0];
            r[13].ud[0] = sx(r[10].uw[0] - r[11].uw[0]);
        }
        else
        {
            r[11].ud[0] = sx(r[4].uw[0] - 0x1);
            r[2].ud[0] = 0x1d60000;
            r[2].ud[0] = 0x1d65b2c;
            r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[13].ud[0] = sx(r[11].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[13].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[13].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[13].uw[0]);
            r[15].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d5e4f4;
            r[13].ud[0] = sx(r[3].uw[0] + r[15].uw[0]);
            r[3].ud[0] = sx(word(call, r[13].uw[0]));
            r[3].ud[0] = r[3].ud[0] | 0x4;
            word(call, r[13].uw[0]) = r[3].uw[0];
            r[14].ud[0] = 1;
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d5e4b4;
            r[13].ud[0] = sx(r[3].uw[0] + r[15].uw[0]);
            r[3].ud[0] = sx(r[12].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[13].uw[0]);
            word(call, r[3].uw[0]) = r[14].uw[0];
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d65b28;
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            r[3].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
            r[13].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        }
    L1c6500:
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b28;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
        r[4].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b2c;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[10].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[10].uw[0]) >> 1));
        r[5].ud[0] = sx(r[9].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[13].uw[0]) >> 1));
        r[13].ud[0] = sx(r[3].uw[0] + 0x1);
        r[3].ud[0] = sx(r[9].uw[0] + r[10].uw[0]);
        if (r[8].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[6].ud[0] != r[3].ud[0])
                    goto L1c656c;
            }
            r[1].ud[0] = sd(r[13].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[13].ud[0] = 2;
            }
        }
    L1c656c:
        r[3].ud[0] = 0x1d60000;
        r[3].ud[0] = 0x1d65b2c;
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
        if (r[9].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[6].ud[0] != r[3].ud[0])
                    goto L1c65b0;
            }
            r[1].ud[0] = sd(r[13].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[13].ud[0] = 2;
            }
        }
    L1c65b0:
        r[3] = {};
        goto L1c6a04;
    L1c65bc:
        if (r[13].ud[0] != 0)
        {
            r[7].ud[0] = sx(r[2].uw[0] << 2);
            r[7].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] << 2);
            r[8].ud[0] = sx(r[11].uw[0] + r[7].uw[0]);
            r[7].ud[0] = sx(r[8].uw[0] << 3);
            r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] << 1);
            r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] << 2);
            r[8].ud[0] = 0x1d60000;
            r[8].ud[0] = 0x1d5e460;
            r[10].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
            r[9].ud[0] = sx(word(call, r[10].uw[0]));
            r[8].ud[0] = sx(0xffffffff);
            if (r[9].ud[0] == r[8].ud[0])
            {
                word(call, r[10].uw[0]) = r[12].uw[0];
                r[10].ud[0] = 1;
                r[8].ud[0] = 0x1d60000;
                r[8].ud[0] = 0x1d5e468;
                r[9].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
                r[8].ud[0] = sx(r[12].uw[0] << 2);
                r[8].ud[0] = sx(r[8].uw[0] + r[9].uw[0]);
                word(call, r[8].uw[0]) = r[10].uw[0];
                r[8].ud[0] = 0x1d60000;
                r[8].ud[0] = 0x1d5e4a8;
                r[8].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
                r[7].ud[0] = sx(word(call, r[8].uw[0]));
                r[7].ud[0] = r[7].ud[0] | 0x2;
                word(call, r[8].uw[0]) = r[7].uw[0];
                r[13].ud[0] = sx(r[13].uw[0] - 0x1);
                if (r[13].ud[0] == 0)
                    goto L1c6a04;
                r[7].ud[0] = 4;
                if (r[6].ud[0] != r[7].ud[0])
                {
                    r[7].ud[0] = 2;
                    if (r[6].ud[0] != r[7].ud[0])
                    {
                        r[7].ud[0] = 8;
                        if (r[6].ud[0] != r[7].ud[0])
                        {
                            if (r[6].ud[0] != r[10].ud[0])
                            {
                                goto L1c6a04;
                            }
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            goto L1c6a04;
                        }
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        goto L1c6a04;
                    }
                    r[11].ud[0] = sx(r[11].uw[0] + 0x1);
                    goto L1c6a04;
                }
                r[11].ud[0] = sx(r[11].uw[0] - 0x1);
                goto L1c6a04;
            }
            r[3].ud[0] = 0x1d60000;
            r[3].ud[0] = 0x1d5e4a8;
            r[10].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[9].ud[0] = sx(word(call, r[10].uw[0]));
            r[3].ud[0] = r[9].ud[0] & 0x1;
            r[8].ud[0] = 1;
            if (r[3].ud[0] == r[8].ud[0])
            {
                r[3].ud[0] = r[9].ud[0] | 0x4;
                word(call, r[10].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0x1d60000;
                r[3].ud[0] = 0x1d5e468;
                r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                r[3].ud[0] = sx(r[12].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                word(call, r[3].uw[0]) = r[8].uw[0];
            }
            else
            {
                r[3].ud[0] = 0x1d60000;
                r[3].ud[0] = 0x1d5e468;
                r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                r[3].ud[0] = sx(r[12].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                word(call, r[3].uw[0]) = r[8].uw[0];
            }
            r[3].ud[0] = 1;
        }
        else
        {
            r[7].ud[0] = 4;
            if (r[6].ud[0] != r[7].ud[0])
            {
                r[7].ud[0] = 2;
                if (r[6].ud[0] != r[7].ud[0])
                {
                    r[7].ud[0] = 8;
                    if (r[6].ud[0] != r[7].ud[0])
                    {
                        r[7].ud[0] = 1;
                        if (r[6].ud[0] != r[7].ud[0])
                        {
                            goto L1c69a0;
                        }
                    }
                    r[7].ud[0] = sx(r[4].uw[0] - r[11].uw[0]);
                    if (sd(r[7].ud[0]) < 0)
                    {
                        r[7].ud[0] = sx(0 - r[7].uw[0]);
                        r[8].ud[0] = sx(0xffffffff);
                    }
                    else
                    {
                        r[8].ud[0] = 1;
                    }
                    r[9] = {};
                    goto L1c6868;
                L1c677c:
                    r[11].ud[0] = sx(r[11].uw[0] + r[8].uw[0]);
                    r[10].ud[0] = sx(r[2].uw[0] << 2);
                    r[10].ud[0] = sx(r[10].uw[0] + r[2].uw[0]);
                    r[10].ud[0] = sx(r[10].uw[0] << 2);
                    r[13].ud[0] = sx(r[11].uw[0] + r[10].uw[0]);
                    r[10].ud[0] = sx(r[13].uw[0] << 3);
                    r[10].ud[0] = sx(r[10].uw[0] + r[13].uw[0]);
                    r[10].ud[0] = sx(r[10].uw[0] << 1);
                    r[10].ud[0] = sx(r[10].uw[0] + r[13].uw[0]);
                    r[10].ud[0] = sx(r[10].uw[0] << 2);
                    r[13].ud[0] = 0x1d60000;
                    r[13].ud[0] = 0x1d5e460;
                    r[15].ud[0] = sx(r[13].uw[0] + r[10].uw[0]);
                    r[14].ud[0] = sx(word(call, r[15].uw[0]));
                    r[13].ud[0] = sx(0xffffffff);
                    if (r[14].ud[0] == r[13].ud[0])
                    {
                        word(call, r[15].uw[0]) = r[12].uw[0];
                        r[15].ud[0] = 1;
                        r[13].ud[0] = 0x1d60000;
                        r[13].ud[0] = 0x1d5e468;
                        r[14].ud[0] = sx(r[13].uw[0] + r[10].uw[0]);
                        r[13].ud[0] = sx(r[12].uw[0] << 2);
                        r[13].ud[0] = sx(r[13].uw[0] + r[14].uw[0]);
                        word(call, r[13].uw[0]) = r[15].uw[0];
                        r[13].ud[0] = 0x1d60000;
                        r[13].ud[0] = 0x1d5e4a8;
                        r[13].ud[0] = sx(r[13].uw[0] + r[10].uw[0]);
                        r[10].ud[0] = sx(word(call, r[13].uw[0]));
                        r[10].ud[0] = r[10].ud[0] | 0x2;
                        word(call, r[13].uw[0]) = r[10].uw[0];
                    }
                    else
                    {
                        r[3].ud[0] = 0x1d60000;
                        r[3].ud[0] = 0x1d5e4a8;
                        r[15].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                        r[14].ud[0] = sx(word(call, r[15].uw[0]));
                        r[3].ud[0] = r[14].ud[0] & 0x1;
                        r[13].ud[0] = 1;
                        if (r[3].ud[0] == r[13].ud[0])
                        {
                            r[3].ud[0] = r[14].ud[0] | 0x4;
                            word(call, r[15].uw[0]) = r[3].uw[0];
                            r[3].ud[0] = 0x1d60000;
                            r[3].ud[0] = 0x1d5e468;
                            r[10].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                            r[3].ud[0] = sx(r[12].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                            word(call, r[3].uw[0]) = r[13].uw[0];
                        }
                        else
                        {
                            r[3].ud[0] = 0x1d60000;
                            r[3].ud[0] = 0x1d5e468;
                            r[10].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                            r[3].ud[0] = sx(r[12].uw[0] << 2);
                            r[3].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                            word(call, r[3].uw[0]) = r[13].uw[0];
                        }
                        r[3].ud[0] = 1;
                    }
                    r[9].ud[0] = sx(r[9].uw[0] + 0x1);
                L1c6868:
                    r[10].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
                    if (r[10].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1c677c))
                            return;
                        goto L1c677c;
                    }
                    goto L1c69a0;
                }
            }
            r[7].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
            if (sd(r[7].ud[0]) < 0)
            {
                r[7].ud[0] = sx(0 - r[7].uw[0]);
                r[8].ud[0] = sx(0xffffffff);
            }
            else
            {
                r[8].ud[0] = 1;
            }
            r[9] = {};
            goto L1c6994;
        L1c68a8:
            r[2].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
            r[10].ud[0] = sx(r[2].uw[0] << 2);
            r[10].ud[0] = sx(r[10].uw[0] + r[2].uw[0]);
            r[10].ud[0] = sx(r[10].uw[0] << 2);
            r[13].ud[0] = sx(r[11].uw[0] + r[10].uw[0]);
            r[10].ud[0] = sx(r[13].uw[0] << 3);
            r[10].ud[0] = sx(r[10].uw[0] + r[13].uw[0]);
            r[10].ud[0] = sx(r[10].uw[0] << 1);
            r[10].ud[0] = sx(r[10].uw[0] + r[13].uw[0]);
            r[10].ud[0] = sx(r[10].uw[0] << 2);
            r[13].ud[0] = 0x1d60000;
            r[13].ud[0] = 0x1d5e460;
            r[15].ud[0] = sx(r[13].uw[0] + r[10].uw[0]);
            r[14].ud[0] = sx(word(call, r[15].uw[0]));
            r[13].ud[0] = sx(0xffffffff);
            if (r[14].ud[0] == r[13].ud[0])
            {
                word(call, r[15].uw[0]) = r[12].uw[0];
                r[15].ud[0] = 1;
                r[13].ud[0] = 0x1d60000;
                r[13].ud[0] = 0x1d5e468;
                r[14].ud[0] = sx(r[13].uw[0] + r[10].uw[0]);
                r[13].ud[0] = sx(r[12].uw[0] << 2);
                r[13].ud[0] = sx(r[13].uw[0] + r[14].uw[0]);
                word(call, r[13].uw[0]) = r[15].uw[0];
                r[13].ud[0] = 0x1d60000;
                r[13].ud[0] = 0x1d5e4a8;
                r[13].ud[0] = sx(r[13].uw[0] + r[10].uw[0]);
                r[10].ud[0] = sx(word(call, r[13].uw[0]));
                r[10].ud[0] = r[10].ud[0] | 0x2;
                word(call, r[13].uw[0]) = r[10].uw[0];
            }
            else
            {
                r[3].ud[0] = 0x1d60000;
                r[3].ud[0] = 0x1d5e4a8;
                r[15].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                r[14].ud[0] = sx(word(call, r[15].uw[0]));
                r[3].ud[0] = r[14].ud[0] & 0x1;
                r[13].ud[0] = 1;
                if (r[3].ud[0] == r[13].ud[0])
                {
                    r[3].ud[0] = r[14].ud[0] | 0x4;
                    word(call, r[15].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 0x1d60000;
                    r[3].ud[0] = 0x1d5e468;
                    r[10].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                    r[3].ud[0] = sx(r[12].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                    word(call, r[3].uw[0]) = r[13].uw[0];
                }
                else
                {
                    r[3].ud[0] = 0x1d60000;
                    r[3].ud[0] = 0x1d5e468;
                    r[10].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                    r[3].ud[0] = sx(r[12].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[10].uw[0]);
                    word(call, r[3].uw[0]) = r[13].uw[0];
                }
                r[3].ud[0] = 1;
            }
            r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        L1c6994:
            r[10].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
            if (r[10].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c68a8))
                    return;
                goto L1c68a8;
            }
        L1c69a0:
            r[7].ud[0] = 4;
            if (r[6].ud[0] != r[7].ud[0])
            {
                r[7].ud[0] = 2;
                if (r[6].ud[0] != r[7].ud[0])
                {
                    r[7].ud[0] = 8;
                    if (r[6].ud[0] != r[7].ud[0])
                    {
                        r[7].ud[0] = 1;
                        if (r[6].ud[0] != r[7].ud[0])
                        {
                            goto L1c6a00;
                        }
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        goto L1c6a00;
                    }
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    goto L1c6a00;
                }
                r[11].ud[0] = sx(r[11].uw[0] + 0x1);
            }
            else
            {
                r[11].ud[0] = sx(r[11].uw[0] - 0x1);
            }
        L1c6a00:
            r[13].ud[0] = 0x3e7;
        }
    L1c6a04:
        if (r[3].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1c65bc))
                return;
            goto L1c65bc;
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56da0;
        r[2].ud[0] = 0x1d60000;
        r[5].ud[0] = 0x1d5e460;
        if (call.callGuest(8, 0x1c6130, 0x1c6a24)) // copyMapInfo
            return;
    L1c6a24:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1c61c0, 0x1c61e8, 0x1c677c, 0x1c68a8, 0x1c65bc, 0x1c6a24);

    // setUnderDungeonStart(): it calls rand, fptosi, printf.
    DC_ROUTINE(0x1c72a0, "setUnderDungeonStart__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c72c8: goto L1c72c8;
        case 0x1c7300: goto L1c7300;
        case 0x1c72f4: goto L1c72f4;
        case 0x1c739c: goto L1c739c;
        case 0x1c73d0: goto L1c73d0;
        case 0x1c73e8: goto L1c73e8;
        case 0x1c7394: goto L1c7394;
        case 0x1c7510: goto L1c7510;
        default: break;
        }
        call.open(0x230, saves);
        r[16] = {};
        r[5] = {};
        goto L1c72dc;
    L1c72c8:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x50) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c72dc:
        r[3].ud[0] = sd(r[5].ud[0]) < 120 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c72c8))
                return;
            goto L1c72c8;
        }
        r[4] = {};
        goto L1c7378;
    L1c72f4:
        r[3] = {};
        goto L1c7368;
    L1c7300:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 2);
        r[6].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[5].ud[0] = sx(r[6].uw[0] << 3);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 1);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56de8;
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = r[5].ud[0] & 0x15;
        r[5].ud[0] = 1;
        if (r[6].ud[0] == r[5].ud[0])
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 60 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[16].uw[0] << 3);
                r[5].ud[0] = sx(r[5].uw[0] + call.sp());
                word(call, r[5].uw[0] + 0x50) = r[3].uw[0];
                word(call, r[5].uw[0] + 0x54) = r[4].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            }
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1c7368:
        r[5].ud[0] = sd(r[3].ud[0]) < 20 ? 1 : 0;
        if (r[5].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c7300))
                return;
            goto L1c7300;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1c7378:
        r[3].ud[0] = sd(r[4].ud[0]) < 20 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c72f4))
                return;
            goto L1c72f4;
        }
        r[17].ud[0] = 1;
        r[18] = {};
        goto L1c74e8;
    L1c7394:
        if (call.callGuest(8, 0x1046f8, 0x1c739c)) // rand
            return;
    L1c739c:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c73d0)) // fptosi
            return;
    L1c73d0:
        r[19] = r[2];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29be60;
        r[5] = r[19];
        if (call.callGuest(8, 0x104698, 0x1c73e8)) // printf
            return;
    L1c73e8:
        r[3].ud[0] = sx(r[19].uw[0] << 3);
        r[4].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x50));
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x54));
        r[6].ud[0] = sx(r[4].uw[0] - 0x1);
        r[5].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 2);
        r[6].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[5].ud[0] = sx(r[6].uw[0] << 3);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 1);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56de8;
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(word(call, r[5].uw[0]));
        if (r[5].ud[0] == 0)
        {
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d56e34;
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[4].uw[0]));
            r[4].ud[0] = r[4].ud[0] & 0x5;
            r[5].ud[0] = 1;
            if (r[4].ud[0] == r[5].ud[0])
            {
                r[4].ud[0] = 0x1d50000;
                r[4].ud[0] = 0x1d56d9c;
                r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(word(call, r[4].uw[0]));
                r[4].ud[0] = r[4].ud[0] & 0x5;
                if (r[4].ud[0] == r[5].ud[0])
                {
                    r[5].ud[0] = 0x201;
                    r[4].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d56de8;
                    r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    word(call, r[4].uw[0]) = r[5].uw[0];
                    r[5].ud[0] = 0x24;
                    r[4].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d56da0;
                    r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    word(call, r[4].uw[0]) = r[5].uw[0];
                    r[4].ud[0] = 0x1d50000;
                    r[4].ud[0] = 0x1d56da4;
                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    word(call, r[3].uw[0]) = 0;
                    r[17] = {};
                }
            }
        }
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[3].ud[0] = sd(r[18].ud[0]) < 5000 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[17] = {};
        }
    L1c74e8:
        if (r[17].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c7394))
                return;
            goto L1c7394;
        }
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29be70;
            r[5] = r[16];
            r[6] = r[18];
            if (call.callGuest(8, 0x104698, 0x1c7510)) // printf
                return;
        }
    L1c7510:
        goto out;
    out:
        call.close(0x230, saves);
    }
    DC_RESUMES(0x1c72a0, 0x1c72c8, 0x1c7300, 0x1c72f4, 0x1c739c, 0x1c73d0, 0x1c73e8, 0x1c7394, 0x1c7510);

    // setStair(): it calls rand, fptosi, printf.
    DC_ROUTINE(0x1c7530, "setStair__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c754c: goto L1c754c;
        case 0x1c7584: goto L1c7584;
        case 0x1c7578: goto L1c7578;
        case 0x1c7644: goto L1c7644;
        case 0x1c7678: goto L1c7678;
        case 0x1c7690: goto L1c7690;
        case 0x1c7774: goto L1c7774;
        case 0x1c77ac: goto L1c77ac;
        case 0x1c77a0: goto L1c77a0;
        case 0x1c786c: goto L1c786c;
        case 0x1c78a0: goto L1c78a0;
        case 0x1c78b8: goto L1c78b8;
        default: break;
        }
        call.open(0x200, saves);
        r[16] = {};
        r[4] = {};
        goto L1c7560;
    L1c754c:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x20) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1c7560:
        r[2].ud[0] = sd(r[4].ud[0]) < 120 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c754c))
                return;
            goto L1c754c;
        }
        r[4] = {};
        goto L1c7630;
    L1c7578:
        r[3] = {};
        goto L1c7620;
    L1c7584:
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d56de8;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = r[2].ud[0] & 0x2;
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[5].ud[0] = sx(r[4].uw[0] - 0x1);
            r[2].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[5].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56de8;
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                word(call, r[2].uw[0] + 0x20) = r[3].uw[0];
                word(call, r[2].uw[0] + 0x24) = r[4].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            }
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1c7620:
        r[2].ud[0] = sd(r[3].ud[0]) < 20 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c7584))
                return;
            goto L1c7584;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1c7630:
        r[2].ud[0] = sd(r[4].ud[0]) < 20 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c7578))
                return;
            goto L1c7578;
        }
        if (call.callGuest(8, 0x1046f8, 0x1c7644)) // rand
            return;
    L1c7644:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c7678)) // fptosi
            return;
    L1c7678:
        if (sd(r[16].ud[0]) <= 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29be90;
            if (call.callGuest(8, 0x104698, 0x1c7690)) // printf
                return;
        L1c7690:
            r[4].ud[0] = 1;
            r[3] = r[4];
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x20));
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
        }
        r[6].ud[0] = 0x80;
        r[5].ud[0] = sx(r[4].uw[0] - 0x1);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56de8;
        r[5].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        word(call, r[5].uw[0]) = r[6].uw[0];
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da0;
        r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[6].uw[0]));
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da0;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[5].ud[0] = 1;
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da8;
        r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[5].uw[0];
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da4;
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16] = {};
        r[4] = {};
        goto L1c7788;
    L1c7774:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x20) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1c7788:
        r[2].ud[0] = sd(r[4].ud[0]) < 120 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c7774))
                return;
            goto L1c7774;
        }
        r[4] = {};
        goto L1c7858;
    L1c77a0:
        r[3] = {};
        goto L1c7848;
    L1c77ac:
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d56de8;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = r[2].ud[0] & 0x2;
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[5].ud[0] = sx(r[4].uw[0] + 0x1);
            r[2].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[5].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[5].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1d50000;
            r[2].ud[0] = 0x1d56de8;
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                word(call, r[2].uw[0] + 0x20) = r[3].uw[0];
                word(call, r[2].uw[0] + 0x24) = r[4].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            }
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1c7848:
        r[2].ud[0] = sd(r[3].ud[0]) < 20 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c77ac))
                return;
            goto L1c77ac;
        }
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1c7858:
        r[2].ud[0] = sd(r[4].ud[0]) < 20 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c77a0))
                return;
            goto L1c77a0;
        }
        if (call.callGuest(8, 0x1046f8, 0x1c786c)) // rand
            return;
    L1c786c:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c78a0)) // fptosi
            return;
    L1c78a0:
        if (sd(r[16].ud[0]) <= 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29beb0;
            if (call.callGuest(8, 0x104698, 0x1c78b8)) // printf
                return;
        L1c78b8:
            r[4].ud[0] = 1;
            r[3] = r[4];
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[4].ud[0] = sx(r[3].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x20));
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x24));
        }
        r[7].ud[0] = 0x100;
        r[6].ud[0] = sx(r[4].uw[0] + 0x1);
        r[5].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 2);
        r[6].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[5].ud[0] = sx(r[6].uw[0] << 3);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 1);
        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] << 2);
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56de8;
        r[6].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        word(call, r[6].uw[0]) = r[7].uw[0];
        r[6].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da0;
        r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[7].uw[0]));
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da0;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[6].ud[0] = 1;
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da8;
        r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[6].uw[0];
        r[4].ud[0] = 2;
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56da4;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        goto out;
    out:
        call.close(0x200, saves);
    }
    DC_RESUMES(0x1c7530, 0x1c754c, 0x1c7584, 0x1c7578, 0x1c7644, 0x1c7678, 0x1c7690, 0x1c7774, 0x1c77ac, 0x1c77a0,
               0x1c786c, 0x1c78a0, 0x1c78b8);

    // CDungeonMap::initTrapCircle(): a leaf (no calls).
    DC_ROUTINE(0x1c79b0, "initTrapCircle__11CDungeonMapFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c79bc: goto L1c79bc;
        default: break;
        }
        r[5] = {};
        goto L1c79d4;
    L1c79bc:
        r[3].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0xac0) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1c79d4:
        r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c79bc))
                return;
            goto L1c79bc;
        }
        return;
    }
    DC_RESUMES(0x1c79b0, 0x1c79bc);

    // CDungeonMap::CheckTrapCircle(float *, float): it calls DistVector.
    DC_ROUTINE(0x1c79f0, "CheckTrapCircle__11CDungeonMapFPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1c7a5c: goto L1c7a5c;
        case 0x1c7a24: goto L1c7a24;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        f[20] = f[12];
        r[16] = {};
        goto L1c7a7c;
    L1c7a24:
        r[2].ud[0] = sx(r[16].uw[0] << 5);
        r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] + 0xac0));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xab0;
            r[17].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4] = r[17];
            r[5] = r[18];
            if (call.callGuest(8, 0x123590, 0x1c7a5c)) // DistVector
                return;
        L1c7a5c:
            {
                const bool c = bozo::ps2f::lt(f[0], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c7a78;
            }
            r[2] = r[17];
        }
        else
        {
        L1c7a78:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c7a7c:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c7a24))
                    return;
                goto L1c7a24;
            }
            r[2] = {};
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1c79f0, 0x1c7a5c, 0x1c7a24);

    // CDungeonMap::SetupTrapCircle(float *): it calls sceVu0CopyVector, rand, fptosi.
    DC_ROUTINE(0x1c7ab0, "SetupTrapCircle__11CDungeonMapFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c7b14: goto L1c7b14;
        case 0x1c7b24: goto L1c7b24;
        case 0x1c7b58: goto L1c7b58;
        case 0x1c7ad4: goto L1c7ad4;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[6] = {};
        goto L1c7ba0;
    L1c7ad4:
        r[16].ud[0] = sx(r[6].uw[0] << 5);
        r[4].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xac0;
        r[17].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = 0 < r[3].ud[0] ? 1 : 0;
        r[3].ud[0] = r[3].ud[0] ^ 0x1;
        r[3].ud[0] = r[3].ud[0] & 0xff;
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xab0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            if (call.callGuest(8, 0x121830, 0x1c7b14)) // sceVu0CopyVector
                return;
        L1c7b14:
            r[2].ud[0] = 1;
            word(call, r[17].uw[0]) = r[2].uw[0];
            if (call.callGuest(8, 0x1046f8, 0x1c7b24)) // rand
                return;
        L1c7b24:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x41200000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c7b58)) // fptosi
                return;
        L1c7b58:
            r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xac4;
            r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 9;
                word(call, r[4].uw[0]) = r[3].uw[0];
            }
            r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0xac8) = 0;
        }
        else
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1c7ba0:
            r[3].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c7ad4))
                    return;
                goto L1c7ad4;
            }
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1c7ab0, 0x1c7b14, 0x1c7b24, 0x1c7b58, 0x1c7ad4);

    // CDungeonMap::DrawTrapCircle(): it calls sceVu0CopyVector, DistVector, CTextureManager::ReloadTexture,
    // CCharacter::TextureAnime, sinf, CCharacter::SetScale, CCharacter::SetPosition, CCharacter::Draw.
    DC_ROUTINE(0x1c7bd0, "DrawTrapCircle__11CDungeonMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c7c0c: goto L1c7c0c;
        case 0x1c7c50: goto L1c7c50;
        case 0x1c7c94: goto L1c7c94;
        case 0x1c7ca8: goto L1c7ca8;
        case 0x1c7cc4: goto L1c7cc4;
        case 0x1c7ce0: goto L1c7ce0;
        case 0x1c7d18: goto L1c7d18;
        case 0x1c7d2c: goto L1c7d2c;
        case 0x1c7d3c: goto L1c7d3c;
        case 0x1c7c18: goto L1c7c18;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[20] = r[4];
        r[16] = {};
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1c7c0c)) // sceVu0CopyVector
            return;
    L1c7c0c:
        r[17] = {};
        goto L1c7d40;
    L1c7c18:
        r[18].ud[0] = sx(r[17].uw[0] << 5);
        r[4].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] + 0xac0));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xab0;
            r[19].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x123590, 0x1c7c50)) // DistVector
                return;
        L1c7c50:
            r[3].ud[0] = 0x43200000;
            f[2] = r[3].uw[0];
            f[1] = DC_FIELD(DngMap, viewLevel, call.ram, r[20].uw[0]);
            f[1] = bozo::fmul(call.ctx, f[2], f[1]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c7d3c;
            }
            if (r[16].ud[0] == 0)
            {
                r[16].ud[0] = 1;
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x47;
                if (call.callGuest(8, 0x133070, 0x1c7c94)) // CTextureManager::ReloadTexture
                    return;
            L1c7c94:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb11d0;
                r[5].ud[0] = 0x47;
                if (call.callGuest(8, 0x138050, 0x1c7ca8)) // CCharacter::TextureAnime
                    return;
            }
        L1c7ca8:
            r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xac8;
            r[18].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[12] = word(call, r[18].uw[0]);
            if (call.callGuest(8, 0x11d8a0, 0x1c7cc4)) // sinf
                return;
        L1c7cc4:
            r[2].ud[0] = 0x3f800000;
            f[1] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[1], f[0]);
            f[12] = word(call, r[18].uw[0]);
            if (call.callGuest(8, 0x11d8a0, 0x1c7ce0)) // sinf
                return;
        L1c7ce0:
            r[2].ud[0] = 0x40000000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x1eb0000;
            r[4].ud[0] = 0x1eb11d0;
            f[13] = f[20];
            f[14] = f[12];
            if (call.callGuest(8, 0x139250, 0x1c7d18)) // CCharacter::SetScale
                return;
        L1c7d18:
            r[2].ud[0] = 0x1eb0000;
            r[4].ud[0] = 0x1eb11d0;
            r[5] = r[19];
            if (call.callGuest(8, 0x1390e0, 0x1c7d2c)) // CCharacter::SetPosition
                return;
        L1c7d2c:
            r[2].ud[0] = 0x1eb0000;
            r[4].ud[0] = 0x1eb11d0;
            if (call.callGuest(8, 0x139310, 0x1c7d3c)) // CCharacter::Draw
                return;
        }
    L1c7d3c:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1c7d40:
        r[3].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c7c18))
                return;
            goto L1c7c18;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1c7bd0, 0x1c7c0c, 0x1c7c50, 0x1c7c94, 0x1c7ca8, 0x1c7cc4, 0x1c7ce0, 0x1c7d18, 0x1c7d2c, 0x1c7d3c,
               0x1c7c18);

    // CDungeonMap::DistTrapCircle(): it calls sceVu0CopyVector, DistVector.
    DC_ROUTINE(0x1c7d80, "DistTrapCircle__11CDungeonMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c7db0: goto L1c7db0;
        case 0x1c7dfc: goto L1c7dfc;
        case 0x1c7dbc: goto L1c7dbc;
        default: break;
        }
        call.open(0x60, saves);
        r[18] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1c7db0)) // sceVu0CopyVector
            return;
    L1c7db0:
        r[16] = {};
        goto L1c7e30;
    L1c7dbc:
        r[2].ud[0] = sx(r[16].uw[0] << 5);
        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xac0;
        r[17].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xab0;
            r[19].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x123590, 0x1c7dfc)) // DistVector
                return;
        L1c7dfc:
            r[2].ud[0] = 0x40a00000;
            f[1] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c7e2c;
            }
            r[2].ud[0] = 2;
            word(call, r[17].uw[0]) = r[2].uw[0];
            r[2] = r[19];
        }
        else
        {
        L1c7e2c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c7e30:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c7dbc))
                    return;
                goto L1c7dbc;
            }
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1c7d80, 0x1c7db0, 0x1c7dfc, 0x1c7dbc);

    // CDungeonMap::StepTrapCircle(): a leaf (no calls).
    DC_ROUTINE(0x1c7e60, "StepTrapCircle__11CDungeonMapFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1c7e6c: goto L1c7e6c;
        default: break;
        }
        r[7] = {};
        goto L1c7ec8;
    L1c7e6c:
        r[3].ud[0] = sx(r[7].uw[0] << 5);
        r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xac0;
        r[8].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[8].uw[0]));
        r[3].ud[0] = 2;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xac8;
            r[3].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[3].uw[0]);
            f[0] = gpWord(call, -0x7a58);
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[3].uw[0]) = f[1];
            f[0] = gpWord(call, -0x7a54);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1c7ec4;
            }
            word(call, r[8].uw[0]) = 0;
        }
    L1c7ec4:
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1c7ec8:
        r[3].ud[0] = sd(r[7].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c7e6c))
                return;
            goto L1c7e6c;
        }
        return;
    }
    DC_RESUMES(0x1c7e60, 0x1c7e6c);

    // CDungeonMap::CheckTreasureBox(float *, float): it calls DistVector.
    DC_ROUTINE(0x1c7ee0, "CheckTreasureBox__11CDungeonMapFPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c7f40: goto L1c7f40;
        case 0x1c7f10: goto L1c7f10;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        f[20] = f[12];
        r[16] = {};
        goto L1c7f60;
    L1c7f10:
        r[2].ud[0] = sx(r[16].uw[0] << 6);
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x49a0));
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[3].uw[0] + 0x3678);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
            r[5] = r[17];
            if (call.callGuest(8, 0x123590, 0x1c7f40)) // DistVector
                return;
        L1c7f40:
            {
                const bool c = bozo::ps2f::lt(f[0], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c7f5c;
            }
            r[2] = {};
        }
        else
        {
        L1c7f5c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c7f60:
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x43a0));
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c7f10))
                    return;
                goto L1c7f10;
            }
            r[2].ud[0] = 1;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c7ee0, 0x1c7f40, 0x1c7f10);

    // CDungeonMap::SetAtraBoll(float *, int): it calls sceVu0CopyVector, printf, exit.
    DC_ROUTINE(0x1c8080, "SetAtraBoll__11CDungeonMapFPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c80c8: goto L1c80c8;
        case 0x1c8138: goto L1c8138;
        case 0x1c818c: goto L1c818c;
        case 0x1c8198: goto L1c8198;
        case 0x1c81f0: goto L1c81f0;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x3c88);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        if (call.callGuest(8, 0x121830, 0x1c80c8)) // sceVu0CopyVector
            return;
    L1c80c8:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4368) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4370) = r[17].uw[0];
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x436c) = r[3].uw[0];
        r[4] = {};
        goto L1c8170;
    L1c8138:
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x72a8));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[16] = r[4];
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1c8170:
            r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c8138))
                    return;
                goto L1c8138;
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bec0;
            if (call.callGuest(8, 0x104698, 0x1c818c)) // printf
                return;
        L1c818c:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x101770, 0x1c8198)) // exit
                return;
        }
    L1c8198:
        r[4].ud[0] = 3;
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x72a8) = r[4].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x72a4) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x7288) = r[2].uw[0];
        r[4].ud[0] = sx(r[3].uw[0] + 0xd68);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x1c81f0)) // sceVu0CopyVector
            return;
    L1c81f0:
        r[4].ud[0] = 0x41500000;
        r[3].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x728c) = r[4].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4280) = r[3].uw[0];
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c8080, 0x1c80c8, 0x1c8138, 0x1c818c, 0x1c8198, 0x1c81f0);

    // CDungeonMap::SetTreasureBox(float *, int, int, int): it calls sceVu0CopyVector, printf, exit, fptosi.
    DC_ROUTINE(0x1c8240, "SetTreasureBox__11CDungeonMapFPfiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c8288: goto L1c8288;
        case 0x1c82f0: goto L1c82f0;
        case 0x1c834c: goto L1c834c;
        case 0x1c83a0: goto L1c83a0;
        case 0x1c83ac: goto L1c83ac;
        case 0x1c83e4: goto L1c83e4;
        case 0x1c8400: goto L1c8400;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[3].ud[0] = sx(0xffffffff);
        r[4] = {};
        goto L1c82b4;
    L1c8288:
        r[2].ud[0] = sx(r[4].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x49a0));
        if (r[2].ud[0] == 0)
        {
            r[3] = r[4];
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1c82b4:
            r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c8288))
                    return;
                goto L1c8288;
            }
        }
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
        }
        else
        {
            r[17].ud[0] = sx(r[3].uw[0] << 6);
            r[2].ud[0] = sx(r[22].uw[0] + r[17].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x3678);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
            r[5] = r[21];
            if (call.callGuest(8, 0x121830, 0x1c82f0)) // sceVu0CopyVector
                return;
        L1c82f0:
            r[3].ud[0] = 1;
            r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x49a0) = r[3].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x4974) = 0;
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x4978) = r[19].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x4980) = r[20].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x497c) = r[3].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x4970) = r[18].uw[0];
            r[6] = {};
            goto L1c8384;
        L1c834c:
            r[2].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x72a8));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[16] = r[6];
            }
            else
            {
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L1c8384:
                r[2].ud[0] = sd(r[6].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1c834c))
                        return;
                    goto L1c834c;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29bec0;
                if (call.callGuest(8, 0x104698, 0x1c83a0)) // printf
                    return;
            L1c83a0:
                r[4].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x101770, 0x1c83ac)) // exit
                    return;
            }
        L1c83ac:
            r[3].ud[0] = 2;
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x72a8) = r[3].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x72a4) = 0;
            f[12] = word(call, r[21].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x1c83e4)) // fptosi
                return;
        L1c83e4:
            r[3].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x72b0) = r[2].uw[0];
            f[12] = word(call, r[21].uw[0] + 0x8);
            if (call.callGuest(8, 0x1110b0, 0x1c8400)) // fptosi
                return;
        L1c8400:
            r[3].ud[0] = sx(r[17].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x72ac) = r[2].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[22].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x43a0));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x7288) = r[2].uw[0];
            r[2].ud[0] = 1;
            if (r[19].ud[0] != r[2].ud[0])
            {
                if (r[19].ud[0] != 0)
                {
                    goto L1c84e8;
                }
                f[0] = word(call, r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x72a0) = f[0];
                f[0] = word(call, r[21].uw[0] + 0x4);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x729c) = f[0];
                f[1] = word(call, r[21].uw[0] + 0x8);
                r[2].ud[0] = 0x41200000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x7298) = f[0];
                r[2].ud[0] = 0x41000000;
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x728c) = r[2].uw[0];
            }
            else
            {
                f[0] = word(call, r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x72a0) = f[0];
                f[0] = word(call, r[21].uw[0] + 0x4);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x729c) = f[0];
                f[1] = word(call, r[21].uw[0] + 0x8);
                r[2].ud[0] = 0x41000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x7298) = f[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x728c) = r[2].uw[0];
            }
        L1c84e8:
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[22].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x43a0));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[22].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x43a0) = r[2].uw[0];
            r[2] = r[16];
        }
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1c8240, 0x1c8288, 0x1c82f0, 0x1c834c, 0x1c83a0, 0x1c83ac, 0x1c83e4, 0x1c8400);

    // CDungeonMap::SetMimicEvent(float, float, float, int, int): it calls printf, exit, sceVu0CopyVector.
    DC_ROUTINE(0x1c8bc0, "SetMimicEvent__11CDungeonMapFfffii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c8c1c: goto L1c8c1c;
        case 0x1c8c6c: goto L1c8c6c;
        case 0x1c8cc0: goto L1c8cc0;
        case 0x1c8ccc: goto L1c8ccc;
        case 0x1c8d2c: goto L1c8d2c;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[20] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[19] = r[5];
        r[18] = r[6];
        word(call, call.sp() + 0x70) = f[12];
        word(call, call.sp() + 0x74) = f[13];
        word(call, call.sp() + 0x78) = f[14];
        r[16].ud[0] = sx(0xffffffff);
        r[4] = {};
        goto L1c8c48;
    L1c8c1c:
        r[3].ud[0] = sx(r[4].uw[0] << 6);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x49a0));
        if (r[3].ud[0] == 0)
        {
            r[16] = r[4];
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1c8c48:
            r[3].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c8c1c))
                    return;
                goto L1c8c1c;
            }
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] != r[3].ud[0])
        {
            r[5] = {};
            goto L1c8ca4;
        L1c8c6c:
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x72a8));
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[17] = r[5];
            }
            else
            {
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L1c8ca4:
                r[3].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1c8c6c))
                        return;
                    goto L1c8c6c;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29bec0;
                if (call.callGuest(8, 0x104698, 0x1c8cc0)) // printf
                    return;
            L1c8cc0:
                r[4].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x101770, 0x1c8ccc)) // exit
                    return;
            }
        L1c8ccc:
            r[3].ud[0] = sx(0xffffffff);
            if (r[17].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                r[2].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x72a8) = r[3].uw[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x72a4) = 0;
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x7288) = r[16].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] << 6);
                r[2].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x3678);
                r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x121830, 0x1c8d2c)) // sceVu0CopyVector
                    return;
            L1c8d2c:
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x49a0) = r[4].uw[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4974) = 0;
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4978) = r[18].uw[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4980) = r[19].uw[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x497c) = r[4].uw[0];
                if (r[18].ud[0] != r[4].ud[0])
                {
                    if (r[18].ud[0] != 0)
                    {
                        goto L1c8e1c;
                    }
                    r[4].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x72a0) = f[22];
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x729c) = f[21];
                    r[3].ud[0] = 0x41200000;
                    f[0] = r[3].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[0], f[20]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x7298) = f[0];
                    r[3].ud[0] = 0x41000000;
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x728c) = r[3].uw[0];
                    goto L1c8e1c;
                }
                r[4].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x72a0) = f[22];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x729c) = f[21];
                r[3].ud[0] = 0x41000000;
                f[0] = r[3].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[20]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x7298) = f[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x728c) = r[3].uw[0];
            }
        }
    L1c8e1c:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1c8bc0, 0x1c8c1c, 0x1c8c6c, 0x1c8cc0, 0x1c8ccc, 0x1c8d2c);

    // CDungeonMap::RsetMimicEvent(): a leaf (no calls).
    DC_ROUTINE(0x1c8e50, "RsetMimicEvent__11CDungeonMapFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c8e5c: goto L1c8e5c;
        default: break;
        }
        r[7] = {};
        goto L1c8eb8;
    L1c8e5c:
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[9].ud[0] = sx(r[6].uw[0] + 0xd60);
        r[9].ud[0] = sx(r[9].uw[0] + 0x7ff8);
        r[8].ud[0] = sx(word(call, r[9].uw[0]));
        r[5].ud[0] = sx(0xffffffff);
        if (r[8].ud[0] != r[5].ud[0])
        {
            r[3].ud[0] = 8;
            if (r[8].ud[0] == r[3].ud[0])
            {
                word(call, r[9].uw[0]) = r[5].uw[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x7288));
                r[3].ud[0] = sx(r[3].uw[0] << 6);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x49a0) = 0;
            }
        }
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1c8eb8:
        r[3].ud[0] = sd(r[7].ud[0]) < 48 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c8e5c))
                return;
            goto L1c8e5c;
        }
        return;
    }
    DC_RESUMES(0x1c8e50, 0x1c8e5c);

    // CDungeonMap::GetActiveIvent(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, DistVector.
    DC_ROUTINE(0x1c8ed0, "GetActiveIvent__11CDungeonMapFP9CFrameVu1", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c8ef8: goto L1c8ef8;
        case 0x1c8f10: goto L1c8f10;
        case 0x1c8f34: goto L1c8f34;
        case 0x1c8f4c: goto L1c8f4c;
        case 0x1c8f70: goto L1c8f70;
        case 0x1c8fb8: goto L1c8fb8;
        case 0x1c8f7c: goto L1c8f7c;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[5].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c8ef8)) // sceVu0CopyVector
            return;
    L1c8ef8:
        r[2].ud[0] = 0x42a00000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x40);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c8f10)) // fptosi
            return;
    L1c8f10:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43200000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c8f34)) // fptosi
            return;
    L1c8f34:
        r[2].ud[0] = 0x42a00000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x48);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c8f4c)) // fptosi
            return;
    L1c8f4c:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43200000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c8f70)) // fptosi
            return;
    L1c8f70:
        r[16] = {};
        goto L1c8fe8;
    L1c8f7c:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x72a8));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0xd68);
            r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x123590, 0x1c8fb8)) // DistVector
                return;
        L1c8fb8:
            r[2].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x728c);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c8fe4;
            }
            r[2] = r[16];
        }
        else
        {
        L1c8fe4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1c8fe8:
            r[2].ud[0] = sd(r[16].ud[0]) < 48 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c8f7c))
                    return;
                goto L1c8f7c;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c8ed0, 0x1c8ef8, 0x1c8f10, 0x1c8f34, 0x1c8f4c, 0x1c8f70, 0x1c8fb8, 0x1c8f7c);

    // CDungeonMap::buildDummyModel(): it calls rand, fptosi, DistVector, sceVu0CopyVector.
    DC_ROUTINE(0x1c9020, "buildDummyModel__11CDungeonMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c9060: goto L1c9060;
        case 0x1c9094: goto L1c9094;
        case 0x1c90a0: goto L1c90a0;
        case 0x1c90d4: goto L1c90d4;
        case 0x1c90e0: goto L1c90e0;
        case 0x1c9114: goto L1c9114;
        case 0x1c915c: goto L1c915c;
        case 0x1c9150: goto L1c9150;
        case 0x1c9238: goto L1c9238;
        case 0x1c922c: goto L1c922c;
        case 0x1c9308: goto L1c9308;
        case 0x1c92fc: goto L1c92fc;
        case 0x1c93f0: goto L1c93f0;
        case 0x1c93d8: goto L1c93d8;
        case 0x1c94dc: goto L1c94dc;
        case 0x1c944c: goto L1c944c;
        case 0x1c9440: goto L1c9440;
        case 0x1c956c: goto L1c956c;
        case 0x1c9058: goto L1c9058;
        default: break;
        }
        call.open(0x90, saves);
        r[21] = r[4];
        r[17] = {};
        r[18] = {};
        DC_FIELD(DngMap, dummyDraw, call.ram, r[4].uw[0]) = 0;
        goto L1c959c;
    L1c9058:
        if (call.callGuest(8, 0x1046f8, 0x1c9060)) // rand
            return;
    L1c9060:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41a80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c9094)) // fptosi
            return;
    L1c9094:
        r[19].ud[0] = sx(r[2].uw[0] - 0x1);
        if (call.callGuest(8, 0x1046f8, 0x1c90a0)) // rand
            return;
    L1c90a0:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41a80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c90d4)) // fptosi
            return;
    L1c90d4:
        r[20].ud[0] = sx(r[2].uw[0] - 0x1);
        if (call.callGuest(8, 0x1046f8, 0x1c90e0)) // rand
            return;
    L1c90e0:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1c9114)) // fptosi
            return;
    L1c9114:
        r[16].ud[0] = sx(0xffffffff);
        r[3].ud[0] = 2;
        if (r[2].ud[0] == r[3].ud[0])
            goto L1c92ec;
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (r[2].ud[0] != 0)
            {
                goto L1c93c0;
            }
            r[16] = {};
            r[4] = {};
            goto L1c91ac;
        L1c9150:
            r[3] = {};
            goto L1c919c;
        L1c915c:
            r[6].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
            r[5].ud[0] = sx(r[6].uw[0] << 2);
            r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] << 2);
            r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[19].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] << 4);
            r[5].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
            r[5].ud[0] = sx(0xffffffff);
            if (r[6].ud[0] != r[5].ud[0])
            {
                r[16] = r[5];
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1c919c:
            r[5].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[5].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c915c))
                    return;
                goto L1c915c;
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1c91ac:
            r[3].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c9150))
                    return;
                goto L1c9150;
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] == r[3].ud[0])
                goto L1c93c0;
            r[3].ud[0] = 0x43200000;
            f[2] = r[3].uw[0];
            f[0] = r[19].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fmul(call.ctx, f[2], f[0]);
            r[3].ud[0] = 0x42a00000;
            f[1] = r[3].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x70) = f[0];
            word(call, call.sp() + 0x74) = 0;
            f[0] = r[20].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fmul(call.ctx, f[2], f[0]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x78) = f[0];
            r[3].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x7c) = r[3].uw[0];
        }
        else
        {
            r[16] = r[3];
            r[4] = {};
            goto L1c9288;
        L1c922c:
            r[3] = {};
            goto L1c9278;
        L1c9238:
            r[6].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
            r[5].ud[0] = sx(r[6].uw[0] << 2);
            r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] << 2);
            r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[19].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] << 4);
            r[5].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
            r[5].ud[0] = sx(0xffffffff);
            if (r[6].ud[0] != r[5].ud[0])
            {
                r[16] = r[5];
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1c9278:
            r[5].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[5].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c9238))
                    return;
                goto L1c9238;
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1c9288:
            r[3].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c922c))
                    return;
                goto L1c922c;
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x43200000;
                f[1] = r[3].uw[0];
                f[0] = r[19].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x70) = f[0];
                word(call, call.sp() + 0x74) = 0;
                f[0] = r[20].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x78) = f[0];
                r[3].ud[0] = 0x3f800000;
                word(call, call.sp() + 0x7c) = r[3].uw[0];
                goto L1c93c0;
            L1c92ec:
                r[16] = r[3];
                r[4] = {};
                goto L1c9358;
            L1c92fc:
                r[3] = {};
                goto L1c9348;
            L1c9308:
                r[6].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
                r[5].ud[0] = sx(r[6].uw[0] << 2);
                r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                r[5].ud[0] = sx(r[5].uw[0] << 2);
                r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[5].ud[0] = sx(r[19].uw[0] + r[5].uw[0]);
                r[5].ud[0] = sx(r[5].uw[0] << 4);
                r[5].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
                r[5].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] != r[5].ud[0])
                {
                    r[16] = r[5];
                }
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L1c9348:
                r[5].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                if (r[5].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1c9308))
                        return;
                    goto L1c9308;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1c9358:
                r[3].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1c92fc))
                        return;
                    goto L1c92fc;
                }
                r[3].ud[0] = sx(0xffffffff);
                if (r[16].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 0x43200000;
                    f[2] = r[3].uw[0];
                    f[0] = r[19].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                    r[3].ud[0] = 0x43700000;
                    f[1] = r[3].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0x70) = f[0];
                    word(call, call.sp() + 0x74) = 0;
                    f[0] = r[20].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0x78) = f[0];
                    r[3].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0x7c) = r[3].uw[0];
                }
            }
        }
    L1c93c0:
        r[3].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] != r[3].ud[0])
        {
            r[19] = {};
            goto L1c9428;
        L1c93d8:
            r[2].ud[0] = sx(r[19].uw[0] << 4);
            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(r[2].uw[0] + 0x3c0);
            if (call.callGuest(8, 0x123590, 0x1c93f0)) // DistVector
                return;
        L1c93f0:
            r[3].ud[0] = 0x42200000;
            f[2] = r[3].uw[0];
            f[1] = r[16].uw[0];
            f[1] = bozo::ps2f::fromInt(f[1]);
            f[1] = bozo::fmul(call.ctx, f[2], f[1]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1c9424;
            }
            r[16].ud[0] = sx(0xffffffff);
            goto L1c9434;
        L1c9424:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1c9428:
            r[3].ud[0] = sd(r[19].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c93d8))
                    return;
                goto L1c93d8;
            }
        L1c9434:
            r[19] = {};
            goto L1c952c;
        L1c9440:
            r[20] = {};
            goto L1c951c;
        L1c944c:
            r[3].ud[0] = sx(r[19].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
            r[3].ud[0] = 0x28;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x43200000;
                f[2] = r[2].uw[0];
                f[0] = r[20].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                r[2].ud[0] = 0x42a00000;
                f[1] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x80) = f[0];
                word(call, call.sp() + 0x84) = 0;
                f[0] = r[19].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x88) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0x8c) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x123590, 0x1c94dc)) // DistVector
                    return;
            L1c94dc:
                r[3].ud[0] = sx(r[16].uw[0] + 0x2);
                f[1] = r[3].uw[0];
                f[2] = bozo::ps2f::fromInt(f[1]);
                r[3].ud[0] = 0x43200000;
                f[1] = r[3].uw[0];
                f[1] = bozo::fmul(call.ctx, f[1], f[2]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1c9518;
                }
                r[19].ud[0] = 0x15;
                r[20] = r[19];
                r[16].ud[0] = sx(0xffffffff);
            }
        L1c9518:
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L1c951c:
            r[3].ud[0] = sd(r[20].ud[0]) < 20 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c944c))
                    return;
                goto L1c944c;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1c952c:
            r[3].ud[0] = sd(r[19].ud[0]) < 20 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c9440))
                    return;
                goto L1c9440;
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(DngMap, dummyDraw, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] << 4);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x3c0);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x121830, 0x1c956c)) // sceVu0CopyVector
                        return;
                L1c956c:
                    r[3].ud[0] = sx(DC_FIELD(DngMap, dummyDraw, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    word(call, r[3].uw[0] + 0x440) = r[16].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(DngMap, dummyDraw, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    DC_FIELD(DngMap, dummyDraw, call.ram, r[21].uw[0]) = r[3].uw[0];
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            }
        }
        r[1].ud[0] = sd(r[18].ud[0]) < 10001 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1c959c:
            r[3].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1c9058))
                    return;
                goto L1c9058;
            }
        }
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1c9020, 0x1c9060, 0x1c9094, 0x1c90a0, 0x1c90d4, 0x1c90e0, 0x1c9114, 0x1c915c, 0x1c9150, 0x1c9238,
               0x1c922c, 0x1c9308, 0x1c92fc, 0x1c93f0, 0x1c93d8, 0x1c94dc, 0x1c944c, 0x1c9440, 0x1c956c, 0x1c9058);

    // CDungeonMap::SetUnderLoad(): a leaf (no calls).
    DC_ROUTINE(0x1ca240, "SetUnderLoad__11CDungeonMapFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1ca24c: goto L1ca24c;
        default: break;
        }
        r[6] = {};
        goto L1ca27c;
    L1ca24c:
        r[5].ud[0] = 0x2c;
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x6280) = r[5].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x627c) = 0;
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1ca27c:
        r[3].ud[0] = sd(r[6].ud[0]) < 20 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ca24c))
                return;
            goto L1ca24c;
        }
        return;
    }
    DC_RESUMES(0x1ca240, 0x1ca24c);

    // CDungeonMap::CreatPartsList(int *, int, int, int): a leaf (no calls).
    DC_ROUTINE(0x1ca290, "CreatPartsList__11CDungeonMapFPiiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1ca354: goto L1ca354;
        case 0x1ca2cc: goto L1ca2cc;
        case 0x1ca2c0: goto L1ca2c0;
        default: break;
        }
        call.open(0x20, saves);
        r[2] = {};
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x27a070;
        r[10].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[3].uw[0], &r[9]);
        lq(call.ram, (r[3].uw[0] + 0x10), &r[3]);
        sq(call.ram, r[10].uw[0], &r[9]);
        sq(call.ram, (r[10].uw[0] + 0x10), &r[3]);
        r[3].ud[0] = 1;
        goto L1ca45c;
    L1ca2c0:
        r[9].ud[0] = 1;
        goto L1ca44c;
    L1ca2cc:
        r[10].ud[0] = sx(0xffffffff);
        if (r[8].ud[0] != r[10].ud[0])
        {
            r[10].ud[0] = sx(r[3].uw[0] << 2);
            r[10].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
            r[10].ud[0] = sx(r[10].uw[0] << 2);
            r[10].ud[0] = sx(r[9].uw[0] + r[10].uw[0]);
            r[10].ud[0] = sx(r[10].uw[0] << 4);
            r[10].ud[0] = sx(r[10].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[10].uw[0] + r[1].uw[0]);
            r[11].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
            r[10].ud[0] = sd(r[11].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
            if (r[10].ud[0] != 0)
                goto L1ca448;
            r[1].ud[0] = sd(r[8].ud[0]) < sd(r[11].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1ca448;
            r[10].ud[0] = sx(r[2].uw[0] << 3);
            r[10].ud[0] = sx(r[5].uw[0] + r[10].uw[0]);
            word(call, r[10].uw[0]) = r[9].uw[0];
            word(call, r[10].uw[0] + 0x4) = r[3].uw[0];
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[10].ud[0] = sx(r[6].uw[0] - 0x1);
            r[10].ud[0] = sd(r[2].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
            if (r[10].ud[0] != 0)
                goto L1ca448;
            r[3].ud[0] = 0x10;
        }
        else
        {
            r[10].ud[0] = 1;
            r[11] = {};
            goto L1ca3d8;
        L1ca354:
            r[12].ud[0] = sx(r[11].uw[0] << 3);
            r[12].ud[0] = sx(r[12].uw[0] + call.sp());
            r[14].ud[0] = sx(word(call, r[12].uw[0]));
            r[12].ud[0] = sx(word(call, r[12].uw[0] + 0x4));
            r[13].ud[0] = sx(r[3].uw[0] + r[12].uw[0]);
            r[12].ud[0] = sx(r[13].uw[0] << 2);
            r[12].ud[0] = sx(r[12].uw[0] + r[13].uw[0]);
            r[12].ud[0] = sx(r[12].uw[0] << 2);
            r[12].ud[0] = sx(r[9].uw[0] + r[12].uw[0]);
            r[14].ud[0] = sx(r[14].uw[0] + r[12].uw[0]);
            r[12].ud[0] = sx(r[14].uw[0] << 4);
            r[12].ud[0] = sx(r[12].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[12].uw[0] + r[1].uw[0]);
            r[13].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
            r[12].ud[0] = sx(0xffffffff);
            if (r[13].ud[0] != r[12].ud[0])
            {
                r[12].ud[0] = sx(r[14].uw[0] << 3);
                r[12].ud[0] = sx(r[12].uw[0] + r[14].uw[0]);
                r[12].ud[0] = sx(r[12].uw[0] << 1);
                r[12].ud[0] = sx(r[12].uw[0] + r[14].uw[0]);
                r[13].ud[0] = sx(r[12].uw[0] << 2);
                r[12].ud[0] = 0x1d50000;
                r[12].ud[0] = 0x1d56de8;
                r[12].ud[0] = sx(r[12].uw[0] + r[13].uw[0]);
                r[12].ud[0] = sx(word(call, r[12].uw[0]));
                r[13].ud[0] = r[12].ud[0] & 0x400;
                r[12].ud[0] = 0x400;
                if (r[13].ud[0] == r[12].ud[0])
                {
                    r[10] = {};
                }
            }
            r[11].ud[0] = sx(r[11].uw[0] + 0x1);
        L1ca3d8:
            r[12].ud[0] = sd(r[11].ud[0]) < 4 ? 1 : 0;
            if (r[12].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ca354))
                    return;
                goto L1ca354;
            }
            r[11].ud[0] = sx(r[3].uw[0] << 2);
            r[11].ud[0] = sx(r[11].uw[0] + r[3].uw[0]);
            r[11].ud[0] = sx(r[11].uw[0] << 2);
            r[11].ud[0] = sx(r[9].uw[0] + r[11].uw[0]);
            r[11].ud[0] = sx(r[11].uw[0] << 4);
            r[11].ud[0] = sx(r[11].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[11].uw[0] + r[1].uw[0]);
            r[11].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
            if (r[11].ud[0] == r[7].ud[0])
            {
                if (r[10].ud[0] != 0)
                {
                    r[10].ud[0] = sx(r[2].uw[0] << 3);
                    r[10].ud[0] = sx(r[5].uw[0] + r[10].uw[0]);
                    word(call, r[10].uw[0]) = r[9].uw[0];
                    word(call, r[10].uw[0] + 0x4) = r[3].uw[0];
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[10].ud[0] = sx(r[6].uw[0] - 0x1);
                    r[10].ud[0] = sd(r[2].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
                    if (r[10].ud[0] == 0)
                    {
                        r[3].ud[0] = 0x10;
                        goto L1ca458;
                    }
                }
            }
        L1ca448:
            r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        L1ca44c:
            r[10].ud[0] = sd(r[9].ud[0]) < 15 ? 1 : 0;
            if (r[10].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ca2cc))
                    return;
                goto L1ca2cc;
            }
        }
    L1ca458:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1ca45c:
        r[9].ud[0] = sd(r[3].ud[0]) < 15 ? 1 : 0;
        if (r[9].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ca2c0))
                return;
            goto L1ca2c0;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1ca290, 0x1ca354, 0x1ca2cc, 0x1ca2c0);

    // CDungeonEventMan::SearchItemEventHold(int): a leaf (no calls).
    DC_ROUTINE(0x1cca60, "SearchItemEventHold__16CDungeonEventManFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1cca6c: goto L1cca6c;
        default: break;
        }
        r[6] = {};
        goto L1ccab0;
    L1cca6c:
        r[7].ud[0] = sx(r[6].uw[0] << 6);
        r[3].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        r[8].ud[0] = sx(word(call, r[3].uw[0] + 0x1000));
        if (r[8].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x1038));
        }
        else
        {
            r[3] = {};
        }
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[8].uw[0] + 0x20));
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
                word(call, r[3].uw[0] + 0x1030) = 0;
            }
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1ccab0:
        r[3].ud[0] = sd(r[6].ud[0]) < 96 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cca6c))
                return;
            goto L1cca6c;
        }
        return;
    }
    DC_RESUMES(0x1cca60, 0x1cca6c);

    // CDungeonEventMan::GetDataNum(): a leaf (no calls).
    DC_ROUTINE(0x1ccad0, "GetDataNum__16CDungeonEventManFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1ccae0: goto L1ccae0;
        default: break;
        }
        r[2] = {};
        r[6] = {};
        goto L1ccb14;
    L1ccae0:
        r[3].ud[0] = sx(r[6].uw[0] << 6);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x1000));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x1038));
        }
        else
        {
            r[3] = {};
        }
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1ccb14:
        r[3].ud[0] = sd(r[6].ud[0]) < 96 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ccae0))
                return;
            goto L1ccae0;
        }
        return;
    }
    DC_RESUMES(0x1ccad0, 0x1ccae0);

    // CDungeonEventMan::SearchDataSlot(): a leaf (no calls).
    DC_ROUTINE(0x1ccb30, "SearchDataSlot__16CDungeonEventManFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1ccb3c: goto L1ccb3c;
        default: break;
        }
        r[5] = {};
        goto L1ccb7c;
    L1ccb3c:
        r[6].ud[0] = sx(r[5].uw[0] << 6);
        r[3].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x1000));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x1038));
        }
        else
        {
            r[2] = {};
        }
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1000);
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1ccb7c:
            r[2].ud[0] = sd(r[5].ud[0]) < 96 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ccb3c))
                    return;
                goto L1ccb3c;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x1ccb30, 0x1ccb3c);

    // CDungeonEventMan::SearchDataSlotPos(float *): it calls CDungeonEventData::CheckSwitch, DistVector,
    // CDungeonEventMan::CheckCollisionDataHit.
    DC_ROUTINE(0x1cccd0, "SearchDataSlotPos__16CDungeonEventManFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1ccd20: goto L1ccd20;
        case 0x1ccd48: goto L1ccd48;
        case 0x1ccd88: goto L1ccd88;
        case 0x1ccd08: goto L1ccd08;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[16] = {};
        goto L1ccd9c;
    L1ccd08:
        r[20].ud[0] = sx(r[16].uw[0] << 6);
        r[21].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
        r[17].ud[0] = sx(r[21].uw[0] + 0x1000);
        r[4] = r[17];
        if (call.callGuest(8, 0x1cc880, 0x1ccd20)) // CDungeonEventData::CheckSwitch
            return;
    L1ccd20:
        if (r[2].ud[0] != 0)
        {
            r[2] = r[21];
            r[20] = r[17];
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1000));
            f[20] = word(call, r[2].uw[0] + 0x18);
            r[4].ud[0] = sx(r[21].uw[0] + 0x1010);
            r[5] = r[18];
            if (call.callGuest(8, 0x123590, 0x1ccd48)) // DistVector
                return;
        L1ccd48:
            {
                const bool c = bozo::ps2f::le(f[0], f[20]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ccd78;
            }
            r[2].ud[0] = sx(word(call, r[20].uw[0]));
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2] = r[17];
                goto L1ccdac;
            }
        L1ccd78:
            r[4] = r[19];
            r[5] = r[16];
            if (call.callGuest(8, 0x1ccba0, 0x1ccd88)) // CDungeonEventMan::CheckCollisionDataHit
                return;
        L1ccd88:
            if (r[2].ud[0] != 0)
            {
                goto L1ccdac;
            }
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1ccd9c:
        r[2].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1ccd08))
                return;
            goto L1ccd08;
        }
        r[2] = {};
    L1ccdac:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1cccd0, 0x1ccd20, 0x1ccd48, 0x1ccd88, 0x1ccd08);

    // CDungeonEventMan::SearchDataSlotPos2(float *): it calls sceVu0CopyVector, CDungeonEventData::CheckSwitch,
    // DistVector.
    DC_ROUTINE(0x1ccde0, "SearchDataSlotPos2__16CDungeonEventManFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1cce14: goto L1cce14;
        case 0x1cce44: goto L1cce44;
        case 0x1cce5c: goto L1cce5c;
        case 0x1ccec8: goto L1ccec8;
        case 0x1cce2c: goto L1cce2c;
        default: break;
        }
        call.open(0x90, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x1cce14)) // sceVu0CopyVector
            return;
    L1cce14:
        r[2].ud[0] = sx(call.sp() + 0x84);
        f[20] = word(call, r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16] = {};
        goto L1ccef8;
    L1cce2c:
        r[20].ud[0] = sx(r[16].uw[0] << 6);
        r[19].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        r[17].ud[0] = sx(r[19].uw[0] + 0x1000);
        r[4] = r[17];
        if (call.callGuest(8, 0x1cc880, 0x1cce44)) // CDungeonEventData::CheckSwitch
            return;
    L1cce44:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(r[19].uw[0] + 0x1010);
            if (call.callGuest(8, 0x121830, 0x1cce5c)) // sceVu0CopyVector
                return;
        L1cce5c:
            r[3].ud[0] = sx(call.sp() + 0x74);
            f[0] = word(call, r[3].uw[0]);
            f[1] = bozo::fsub(call.ctx, f[20], f[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1cce8c;
            }
            f[1] = f[1] ^ 0x80000000;
            goto L1cce8c;
        L1cce8c:
            r[2].ud[0] = 0x42200000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ccef4;
            }
            word(call, r[3].uw[0]) = 0;
            r[2].ud[0] = sx(r[20].uw[0] + r[18].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1000));
            f[21] = word(call, r[2].uw[0] + 0x18);
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x123590, 0x1ccec8)) // DistVector
                return;
        L1ccec8:
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fadd(call.ctx, f[1], f[21]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1ccef4;
            }
            r[2] = r[17];
        }
        else
        {
        L1ccef4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ccef8:
            r[2].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cce2c))
                    return;
                goto L1cce2c;
            }
            r[2] = {};
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1ccde0, 0x1cce14, 0x1cce44, 0x1cce5c, 0x1ccec8, 0x1cce2c);

    // CDungeonEventMan::SetupEvent(CDungeonMap *, int): it calls CDungeonEventMan::SearchPartsID,
    // CDungeonEventMan::SearchDataSlot, printf, CDungeonEventData::Set, CFrame::SetRotation, CFrame::GetLWMatrix,
    // atan2f, CFrame::SetPosition and others.
    DC_ROUTINE(0x1ccf40, "SetupEvent__16CDungeonEventManFP11CDungeonMapi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cd004: goto L1cd004;
        case 0x1cd01c: goto L1cd01c;
        case 0x1cd038: goto L1cd038;
        case 0x1cd050: goto L1cd050;
        case 0x1cd134: goto L1cd134;
        case 0x1cd144: goto L1cd144;
        case 0x1cd158: goto L1cd158;
        case 0x1cd1a0: goto L1cd1a0;
        case 0x1cd1b4: goto L1cd1b4;
        case 0x1ccff0: goto L1ccff0;
        case 0x1ccfac: goto L1ccfac;
        case 0x1ccfa0: goto L1ccfa0;
        case 0x1cd218: goto L1cd218;
        case 0x1cd230: goto L1cd230;
        case 0x1cd244: goto L1cd244;
        case 0x1cd300: goto L1cd300;
        case 0x1cd310: goto L1cd310;
        case 0x1cd324: goto L1cd324;
        case 0x1cd348: goto L1cd348;
        case 0x1cd204: goto L1cd204;
        case 0x1cd1f8: goto L1cd1f8;
        default: break;
        }
        call.open(0x140, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x27a0a0;
        r[4].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[3].ud[0] = 1;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[19] = {};
            goto L1cd1d8;
        L1ccfa0:
            r[18] = {};
            goto L1cd1c8;
        L1ccfac:
            r[3].ud[0] = sx(r[19].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
            r[30].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[30].uw[0] + r[20].uw[0]);
            r[23].ud[0] = sx(r[3].uw[0] + 0x1c58);
            r[23].ud[0] = sx(r[23].uw[0] + 0x7ff8);
            r[3].ud[0] = sx(word(call, r[23].uw[0]));
            word(call, call.sp() + 0xa0) = r[3].uw[0];
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(word(call, call.sp() + 0xa0));
            if (r[3].ud[0] != r[4].ud[0])
            {
                r[22] = {};
                goto L1cd1b8;
            L1ccff0:
                r[4] = r[21];
                r[5] = r[22];
                r[6].ud[0] = sx(word(call, call.sp() + 0xa0));
                if (call.callGuest(8, 0x1cc8f0, 0x1cd004)) // CDungeonEventMan::SearchPartsID
                    return;
            L1cd004:
                r[16] = r[2];
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[21];
                    if (call.callGuest(8, 0x1ccb30, 0x1cd01c)) // CDungeonEventMan::SearchDataSlot
                        return;
                L1cd01c:
                    r[17] = r[2];
                    if (r[17].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29bfb0;
                        if (call.callGuest(8, 0x104698, 0x1cd038)) // printf
                            return;
                    L1cd038:
                        if (call.checkpoint(32, 0x1cd038))
                            return;
                        goto L1cd038;
                    }
                    r[4] = r[17];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x1cc820, 0x1cd050)) // CDungeonEventData::Set
                        return;
                L1cd050:
                    r[2].ud[0] = sx(r[30].uw[0] + r[20].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[0] = word(call, r[1].uw[0] - 0x63ac);
                    f[13] = bozo::ps2f::fromInt(f[0]);
                    r[3].ud[0] = sx(word(call, r[23].uw[0]));
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2] = {};
                    }
                    else
                    {
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4a0)));
                    }
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[13] = bozo::fadd(call.ctx, f[13], f[0]);
                    r[2].ud[0] = 0x40400000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[13], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1cd0d0;
                    }
                    f[13] = bozo::fsub(call.ctx, f[13], f[0]);
                L1cd0d0:
                    r[2].ud[0] = 0x40400000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[13]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1cd0f4;
                    }
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    f[13] = r[2].uw[0];
                L1cd0f4:
                    r[2].ud[0] = 0xffffffffc2b40000ull;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[13]);
                    f[0] = gpWord(call, -0x7f50);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x43340000;
                    f[0] = r[2].uw[0];
                    f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[12] = 0;
                    f[14] = f[12];
                    r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
                    if (call.callGuest(8, 0x128dc0, 0x1cd134)) // CFrame::SetRotation
                        return;
                L1cd134:
                    r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x1281b0, 0x1cd144)) // C::GetLWMatrix
                        return;
                L1cd144:
                    word(call, r[17].uw[0] + 0x20) = 0;
                    f[12] = word(call, call.sp() + 0xe0);
                    f[13] = word(call, call.sp() + 0xe8);
                    if (call.callGuest(8, 0x11dd40, 0x1cd158)) // atan2f
                        return;
                L1cd158:
                    word(call, r[17].uw[0] + 0x24) = f[0];
                    word(call, r[17].uw[0] + 0x28) = 0;
                    r[2].ud[0] = 0x3f800000;
                    word(call, r[17].uw[0] + 0x2c) = r[2].uw[0];
                    r[2].ud[0] = 0x43200000;
                    f[1] = r[2].uw[0];
                    f[0] = r[18].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[13] = 0;
                    f[0] = r[19].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[14] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
                    if (call.callGuest(8, 0x127e80, 0x1cd1a0)) // CFrame::SetPosition
                        return;
                L1cd1a0:
                    r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
                    r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                    r[6].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x128d60, 0x1cd1b4)) // CFrame::GetWorldPosition
                        return;
                }
            L1cd1b4:
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            L1cd1b8:
                r[3].ud[0] = sd(r[22].ud[0]) < 64 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1ccff0))
                        return;
                    goto L1ccff0;
                }
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1cd1c8:
            r[3].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ccfac))
                    return;
                goto L1ccfac;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1cd1d8:
            r[3].ud[0] = sd(r[19].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1ccfa0))
                    return;
                goto L1ccfa0;
            }
        }
        else
        {
            r[18] = {};
            goto L1cd35c;
        L1cd1f8:
            r[19] = {};
            goto L1cd34c;
        L1cd204:
            r[4] = r[21];
            r[5] = r[19];
            r[6] = r[18];
            if (call.callGuest(8, 0x1cc8f0, 0x1cd218)) // CDungeonEventMan::SearchPartsID
                return;
        L1cd218:
            r[16] = r[2];
            if (r[2].ud[0] != 0)
            {
                r[4] = r[21];
                if (call.callGuest(8, 0x1ccb30, 0x1cd230)) // CDungeonEventMan::SearchDataSlot
                    return;
            L1cd230:
                r[17] = r[2];
                r[4] = r[17];
                r[5] = r[16];
                if (call.callGuest(8, 0x1cc820, 0x1cd244)) // CDungeonEventData::Set
                    return;
            L1cd244:
                r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
                f[1] = word(call, r[3].uw[0] + 0x600);
                r[2].ud[0] = sx(0xffffffff);
                if (r[18].ud[0] == r[2].ud[0])
                {
                    r[2] = {};
                }
                else
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4a0)));
                }
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40400000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1cd29c;
                }
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            L1cd29c:
                r[2].ud[0] = 0x40400000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::eq(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1cd2c0;
                }
                r[2].ud[0] = 0xffffffffbf800000ull;
                f[1] = r[2].uw[0];
            L1cd2c0:
                r[2].ud[0] = 0xffffffffc2b40000ull;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                f[0] = gpWord(call, -0x7f50);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x43340000;
                f[0] = r[2].uw[0];
                f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[12] = 0;
                f[14] = f[12];
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
                if (call.callGuest(8, 0x128dc0, 0x1cd300)) // CFrame::SetRotation
                    return;
            L1cd300:
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
                r[5].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x1281b0, 0x1cd310)) // C::GetLWMatrix
                    return;
            L1cd310:
                word(call, r[17].uw[0] + 0x20) = 0;
                f[12] = word(call, call.sp() + 0x120);
                f[13] = word(call, call.sp() + 0x128);
                if (call.callGuest(8, 0x11dd40, 0x1cd324)) // atan2f
                    return;
            L1cd324:
                word(call, r[17].uw[0] + 0x24) = f[0];
                word(call, r[17].uw[0] + 0x28) = 0;
                r[2].ud[0] = 0x3f800000;
                word(call, r[17].uw[0] + 0x2c) = r[2].uw[0];
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
                r[5].ud[0] = sx(r[17].uw[0] + 0x10);
                r[6].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x128d60, 0x1cd348)) // CFrame::GetWorldPosition
                    return;
            }
        L1cd348:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1cd34c:
            r[3].ud[0] = sd(r[19].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cd204))
                    return;
                goto L1cd204;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1cd35c:
            r[3].ud[0] = sx(r[18].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] - r[18].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[22].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x640));
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cd1f8))
                    return;
                goto L1cd1f8;
            }
        }
        goto out;
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x1ccf40, 0x1cd004, 0x1cd01c, 0x1cd038, 0x1cd050, 0x1cd134, 0x1cd144, 0x1cd158, 0x1cd1a0, 0x1cd1b4,
               0x1ccff0, 0x1ccfac, 0x1ccfa0, 0x1cd218, 0x1cd230, 0x1cd244, 0x1cd300, 0x1cd310, 0x1cd324, 0x1cd348,
               0x1cd204, 0x1cd1f8);
}
