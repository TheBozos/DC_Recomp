// The dungeon's maps (CDungeonMap): the random floors (buildRandomMap, setRoomDivid, setRoomObject: the rooms
// divided, joined and furnished), their events, links and special parts, the floor's map drawn; the event manager's
// collision check. Their state left guest RAM for the native world (world.h: randomMapCount, dunNumber,
// dunCollision).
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
        if (r[1].ud[0] == 0)
            goto L1c6bc0;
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
        if (r[5].ud[0] != r[4].ud[0])
            goto L1c6afc;
        r[18].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[19] = r[3];
        r[17] = r[4];
    L1c6afc:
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
        if (r[17].ud[0] != r[2].ud[0])
            goto L1c6bc0;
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
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c6c54;
        r[18].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
        r[19] = r[4];
        r[17] = r[6];
    L1c6c54:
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
        if (r[17].ud[0] != r[3].ud[0])
            goto L1c6d38;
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
        if (r[8].ud[0] == r[7].ud[0])
            goto L1c6e24;
        r[3] = {};
    L1c6e24:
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
        if (r[3].ud[0] != r[4].ud[0])
            goto L1c6e90;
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
    L1c6e90:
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
        if (r[9].ud[0] == r[8].ud[0])
            goto L1c6f44;
        r[3] = {};
    L1c6f44:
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
        if (r[3].ud[0] != r[8].ud[0])
            goto L1c6fa0;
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
    L1c6fa0:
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
        if (r[17].ud[0] == 0)
            goto L1c7268;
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
        if (r[2].ud[0] != 0)
            goto L1c716c;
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
    L1c716c:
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
        if (r[20].ud[0] == 0)
            goto L1cb6f4;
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
        word(call, r[21].uw[0] + 0x468) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[21].uw[0] + 0x468));
        if (call.callGuest(8, 0x1046e8, 0x1cb6f4)) // srand
            return;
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
        if (r[2].ud[0] != r[3].ud[0])
            goto L1cba90;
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
        goto L1cbaa4;
    L1cba90:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[2].ud[0] = sd(r[19].ud[0]) < 64 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1cbaa4;
        r[18] = r[3];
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
        if (r[1].ud[0] == 0)
            goto L1cbac8;
        r[2].ud[0] = sd(r[19].ud[0]) < 64 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cb8ec))
                return;
            goto L1cb8ec;
        }
    L1cbac8:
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
        if (r[2].ud[0] != r[3].ud[0])
            goto L1cbdac;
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
        if (r[1].ud[0] == 0)
            goto L1cbd7c;
        r[23] = r[18];
        r[22] = r[2];
    L1cbd7c:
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
        goto L1cbdc0;
    L1cbdac:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[2].ud[0] = sd(r[19].ud[0]) < 512 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1cbdc0;
        r[18] = r[3];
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
        if (r[1].ud[0] != 0)
            goto L1cbde8;
        r[2].ud[0] = sd(r[19].ud[0]) < 512 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cbae0))
                return;
            goto L1cbae0;
        }
    L1cbde8:
        if (call.callGuest(8, 0x1c6a40, 0x1cbdf0)) // setRoomObject
            return;
    L1cbdf0:
        if (r[20].ud[0] == 0)
            goto L1cbe00;
        if (call.callGuest(8, 0x1c6d70, 0x1cbe00)) // setRoomDivid
            return;
    L1cbe00:
        if (r[20].ud[0] == 0)
            goto L1cbe18;
        if (call.callGuest(8, 0x1c72a0, 0x1cbe10)) // setUnderDungeonStart
            return;
    L1cbe10:
        goto L1cbe20;
    L1cbe18:
        if (call.callGuest(8, 0x1c72a0, 0x1cbe20)) // setUnderDungeonStart
            return;
    L1cbe20:
        if (r[20].ud[0] == 0)
            goto L1cbe30;
        if (call.callGuest(8, 0x1c7530, 0x1cbe30)) // setStair
            return;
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
        if (r[3].ud[0] != r[2].ud[0])
            goto L1cbf1c;
        r[4] = r[21];
        if (call.callGuest(8, 0x1c9020, 0x1cbf1c)) // CDungeonMap::buildDummyModel
            return;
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
        if (r[1].ud[0] == 0)
            goto L1cbf78;
        if (r[20].ud[0] == 0)
            goto L1cbf78;
        r[4] = r[21];
        if (call.callGuest(8, 0x1c95d0, 0x1cbf78)) // CDungeonMap::GetRoomLinkInfo
            return;
    L1cbf78:
        if (r[20].ud[0] == 0)
            goto L1cbf8c;
        r[4] = r[21];
        if (call.callGuest(8, 0x1ca480, 0x1cbf8c)) // CDungeonMap::BuildCharaSpecialParts
            return;
    L1cbf8c:
        r[4].ud[0] = sx(world().dunNumber);
        r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cc010;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29bf70;
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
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
            call.callGuest(8, target, 0);
            return;
        }
    L1cbfb8:
        r[2].ud[0] = 0xc3;
        word(call, r[21].uw[0] + 0x464) = r[2].uw[0];
        goto L1cc010;
    L1cbfc8:
        r[2].ud[0] = 0xc9;
        word(call, r[21].uw[0] + 0x464) = r[2].uw[0];
        goto L1cc010;
    L1cbfd8:
        r[2].ud[0] = 0xca;
        word(call, r[21].uw[0] + 0x464) = r[2].uw[0];
        goto L1cc010;
    L1cbfe8:
        r[2].ud[0] = 0xcb;
        word(call, r[21].uw[0] + 0x464) = r[2].uw[0];
        goto L1cc010;
    L1cbff8:
        r[2].ud[0] = 0xcc;
        word(call, r[21].uw[0] + 0x464) = r[2].uw[0];
        goto L1cc010;
    L1cc008:
        r[2].ud[0] = 0xce;
        word(call, r[21].uw[0] + 0x464) = r[2].uw[0];
    L1cc010:
        r[3].ud[0] = sx(world().dunNumber);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1cc0a0;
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
        f[0] = word(call, 0x27a098);
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[0];
        if (sd(r[2].ud[0]) < 0)
            goto L1cc08c;
        r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1cc090;
    L1cc08c:
        r[2] = {};
    L1cc090:
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
        word(call, r[21].uw[0] + 0x464) = r[2].uw[0];
    L1cc0a0:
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
        if (r[5].ud[0] != r[3].ud[0])
            goto L1c289c;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63a4) = 0;
        goto L1c2edc;
    L1c289c:
        r[3].ud[0] = 0x3b;
        if (r[5].ud[0] != r[3].ud[0])
            goto L1c28ec;
        r[3].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1c28ec;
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
    L1c28ec:
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[4].ud[0] = 0x4b;
        if (r[3].ud[0] != r[4].ud[0])
            goto L1c2928;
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
    L1c2928:
        r[3].ud[0] = 0x43200000;
        f[1] = r[3].uw[0];
        f[0] = word(call, r[21].uw[0] + 0x3b0);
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
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        r[3].ud[0] = 5;
        if (r[6].ud[0] != r[3].ud[0])
            goto L1c29d4;
        r[4].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = 0x2c;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1c29d4;
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
    L1c29d4:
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
        if (r[3].ud[0] != 0)
            goto L1c2a38;
        r[1].ud[0] = sd(r[4].ud[0]) < 44 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1c2a38;
        r[3].ud[0] = 5;
        if (r[6].ud[0] != r[3].ud[0])
            goto L1c2a38;
        r[5].ud[0] = 1;
    L1c2a38:
        r[4].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63a4) = r[5].uw[0];
        r[6].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[3].ud[0])
            goto L1c2edc;
        r[3].ud[0] = 1;
        if (r[5].ud[0] != r[3].ud[0])
            goto L1c2edc;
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
        if (r[3].ud[0] != r[2].ud[0])
            goto L1c2b18;
        f[13] = 0;
        r[4] = r[21];
        r[5] = r[17];
        f[12] = f[23];
        f[14] = f[24];
        r[2].ud[0] = sx(word(call, call.sp() + 0x100));
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x1c1eb0, 0x1c2b18)) // CDungeonMap::ReservNPC_Draw
            return;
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
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1c2bc4;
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
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        r[3].ud[0] = 4;
        if (r[6].ud[0] != r[3].ud[0])
            goto L1c2c0c;
        r[4].ud[0] = sx(call.sp() + 0x1a0);
        if (call.callGuest(8, 0x12dd00, 0x1c2c0c)) // MGSetAmbient
            return;
    L1c2c0c:
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(word(call, 0x1d56478));
        if (r[3].ud[0] == 0)
            goto L1c2edc;
        r[30] = {};
        goto L1c2eb0;
    L1c2c28:
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        if (r[3].ud[0] != r[6].ud[0])
            goto L1c2eac;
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
        if (r[1].ud[0] != 0)
            goto L1c2c7c;
        r[6].ud[0] = sx(r[6].uw[0] - 0x4);
    L1c2c7c:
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
        if (r[2].ud[0] != 0)
            goto L1c2e44;
        word(call, call.sp() + 0xf0) = 0;
    L1c2e44:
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
        if (r[3].ud[0] == 0)
            goto L1c2e90;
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
    L1c2eac:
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
    L1c2edc:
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
        if (r[2].ud[0] != 0)
            goto L1c7fe0;
        r[2].ud[0] = 1;
        goto L1c8058;
    L1c7fe0:
        r[18] = {};
        goto L1c803c;
    L1c7fec:
        r[2].ud[0] = sx(r[18].uw[0] << 5);
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x436c));
        if (r[2].ud[0] == 0)
            goto L1c8038;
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
        if (r[6].ud[0] != r[3].ud[0])
            goto L1c8b8c;
        r[19] = {};
        if (r[16].ud[0] != 0)
            goto L1c8594;
        r[19] = r[3];
    L1c8594:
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
        if (r[2].ud[0] != 0)
            goto L1c862c;
        r[21] = {};
    L1c862c:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1c7fa0, 0x1c8644)) // CDungeonMap::CheckAtra
            return;
    L1c8644:
        if (r[2].ud[0] != 0)
            goto L1c8650;
        r[21] = {};
    L1c8650:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1c79f0, 0x1c8668)) // CDungeonMap::CheckTrapCircle
            return;
    L1c8668:
        if (r[2].ud[0] == 0)
            goto L1c8674;
        r[21] = {};
    L1c8674:
        if (r[21].ud[0] == 0)
            goto L1c87e4;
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
        if (r[2].ud[0] != 0)
            goto L1c877c;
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
        if (r[3].ud[0] != 0)
            goto L1c8754;
    L1c8750:
        r[2].ud[0] = 1;
    L1c8754:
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
    L1c877c:
        r[4].ud[0] = sx(w.dunNumber);
        r[5] = r[17];
        r[6] = r[19];
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x1bfef0, 0x1c8794)) // PresetSmallItemNo_Get
            return;
    L1c8794:
        if (r[16].ud[0] == 0)
            goto L1c87b8;
        if (r[20].ud[0] != 0)
            goto L1c87a8;
        r[2].ud[0] = 0xe9;
    L1c87a8:
        r[3].ud[0] = 1;
        if (r[20].ud[0] != r[3].ud[0])
            goto L1c87b8;
        r[2].ud[0] = 0xea;
    L1c87b8:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] == r[3].ud[0])
            goto L1c87e4;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[6] = r[2];
        r[7].ud[0] = 1;
        r[8] = {};
        if (call.callGuest(8, 0x1c8240, 0x1c87e0)) // CDungeonMap::SetTreasureBox
            return;
    L1c87e0:
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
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
        if (r[1].ud[0] == 0)
            goto L1c8900;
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
        if (r[2].ud[0] != 0)
            goto L1c88a0;
        r[21] = {};
    L1c88a0:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1c7fa0, 0x1c88b8)) // CDungeonMap::CheckAtra
            return;
    L1c88b8:
        if (r[2].ud[0] != 0)
            goto L1c88c4;
        r[21] = {};
    L1c88c4:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1c79f0, 0x1c88dc)) // CDungeonMap::CheckTrapCircle
            return;
    L1c88dc:
        if (r[2].ud[0] == 0)
            goto L1c88e8;
        r[21] = {};
    L1c88e8:
        if (r[21].ud[0] == 0)
            goto L1c8900;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1c7ab0, 0x1c8900)) // CDungeonMap::SetupTrapCircle
            return;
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
        if (r[16].ud[0] == 0)
            goto L1c8b8c;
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
        if (r[2].ud[0] != 0)
            goto L1c8988;
        r[21] = {};
    L1c8988:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1c7fa0, 0x1c89a0)) // CDungeonMap::CheckAtra
            return;
    L1c89a0:
        if (r[2].ud[0] != 0)
            goto L1c89ac;
        r[21] = {};
    L1c89ac:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1c79f0, 0x1c89c4)) // CDungeonMap::CheckTrapCircle
            return;
    L1c89c4:
        if (r[2].ud[0] == 0)
            goto L1c89d0;
        r[21] = {};
    L1c89d0:
        if (r[21].ud[0] == 0)
            goto L1c8b80;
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
        if (r[3].ud[0] != r[2].ud[0])
            goto L1c8ab0;
        r[22] = r[4];
        goto L1c8adc;
    L1c8ab0:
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
    L1c8b80:
        r[3].ud[0] = sd(r[20].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c893c))
                return;
            goto L1c893c;
        }
    L1c8b8c:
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
        if (r[3].ud[0] != r[2].ud[0])
            goto L1c96c4;
        r[22] = r[8];
        r[16] = r[9];
        goto L1c96d4;
    L1c96c4:
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1c96c8:
        r[2].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9684))
                return;
            goto L1c9684;
        }
    L1c96d4:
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
        if (r[2].ud[0] == 0)
            goto L1c9768;
        r[2].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x80) = r[8].uw[0];
        word(call, r[2].uw[0] + 0x84) = r[9].uw[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        r[2].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1c9768;
        r[9].ud[0] = 0x10;
        goto L1c9778;
    L1c9768:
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
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c98a4;
        r[4].ud[0] = 1;
    L1c98a4:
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
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c98f0;
        r[4].ud[0] = 8;
    L1c98f0:
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56e34;
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[7].ud[0] = r[6].ud[0] & 0x2;
        r[6].ud[0] = 2;
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c9914;
        r[4] = r[6];
    L1c9914:
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56d9c;
        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = r[3].ud[0] & 0x2;
        r[3].ud[0] = 2;
        if (r[6].ud[0] != r[3].ud[0])
            goto L1c9938;
        r[4].ud[0] = 4;
    L1c9938:
        r[3].ud[0] = 4;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1c9a3c;
        r[3].ud[0] = 8;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1c99ec;
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1c99bc;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1c9970;
        goto L1c9a6c;
    L1c9970:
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
    L1c99bc:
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
    L1c99ec:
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
        goto L1c9a84;
    L1c9a3c:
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
        if (r[11].ud[0] == r[3].ud[0])
            goto L1c9eec;
        r[3].ud[0] = 9;
        if (r[11].ud[0] == r[3].ud[0])
            goto L1c9eec;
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
        if (r[10].ud[0] == r[7].ud[0])
            goto L1c9b5c;
        r[6].ud[0] = 1;
        if (r[10].ud[0] == r[6].ud[0])
            goto L1c9b50;
        r[6].ud[0] = 2;
        if (r[10].ud[0] == r[6].ud[0])
            goto L1c9b44;
        goto L1c9b68;
    L1c9b44:
        r[19].ud[0] = 0x86;
        goto L1c9b68;
    L1c9b50:
        r[19] = r[7];
        goto L1c9b68;
    L1c9b5c:
        r[19].ud[0] = 3;
        goto L1c9b68;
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
        if (r[10].ud[0] == r[6].ud[0])
            goto L1c9c60;
        r[7].ud[0] = sx(r[7].uw[0] << 4);
        r[7].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
        r[10].ud[0] = sx(r[7].uw[0] << 2);
        r[7].ud[0] = 0x1d50000;
        r[7].ud[0] = 0x1d569a0;
        r[14].ud[0] = sx(r[7].uw[0] + r[10].uw[0]);
        r[7].ud[0] = sx(word(call, r[14].uw[0]));
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c9c60;
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56de8;
        r[6].ud[0] = sx(r[6].uw[0] + r[12].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[6].ud[0] = r[19].ud[0] & r[6].ud[0];
        if (r[6].ud[0] == 0)
            goto L1c9c60;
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
        if (r[15].ud[0] != r[6].ud[0])
            goto L1c9c40;
        r[15].ud[0] = 0x1d50000;
        r[15].ud[0] = 0x1d56da8;
        r[15].ud[0] = sx(r[15].uw[0] + r[12].uw[0]);
        r[13].ud[0] = sx(r[13].uw[0] + r[15].uw[0]);
        r[13].ud[0] = sx(word(call, r[13].uw[0]));
        if (r[13].ud[0] != r[6].ud[0])
            goto L1c9c40;
        r[7] = r[6];
    L1c9c40:
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
    L1c9c44:
        r[6].ud[0] = sd(r[10].ud[0]) < 16 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9bfc))
                return;
            goto L1c9bfc;
        }
        if (r[7].ud[0] == 0)
            goto L1c9c60;
        word(call, r[14].uw[0]) = r[11].uw[0];
        r[20].ud[0] = 1;
    L1c9c60:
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
        if (r[7].ud[0] == r[10].ud[0])
            goto L1c9d5c;
        r[6].ud[0] = sx(r[6].uw[0] << 4);
        r[6].ud[0] = sx(r[8].uw[0] + r[6].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d569a0;
        r[13].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[6].ud[0] = sx(word(call, r[13].uw[0]));
        if (r[6].ud[0] != r[10].ud[0])
            goto L1c9d5c;
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56de8;
        r[6].ud[0] = sx(r[6].uw[0] + r[11].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[6].ud[0] = r[19].ud[0] & r[6].ud[0];
        if (r[6].ud[0] == 0)
            goto L1c9d5c;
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
        if (r[14].ud[0] != r[6].ud[0])
            goto L1c9d38;
        r[14].ud[0] = 0x1d50000;
        r[14].ud[0] = 0x1d56da8;
        r[14].ud[0] = sx(r[14].uw[0] + r[11].uw[0]);
        r[12].ud[0] = sx(r[12].uw[0] + r[14].uw[0]);
        r[12].ud[0] = sx(word(call, r[12].uw[0]));
        if (r[12].ud[0] != r[6].ud[0])
            goto L1c9d38;
        r[7] = r[6];
    L1c9d38:
        r[10].ud[0] = sx(r[10].uw[0] + 0x1);
    L1c9d3c:
        r[6].ud[0] = sd(r[10].ud[0]) < 16 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9cf4))
                return;
            goto L1c9cf4;
        }
        if (r[7].ud[0] == 0)
            goto L1c9d5c;
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        word(call, r[13].uw[0]) = r[6].uw[0];
        r[20].ud[0] = 1;
    L1c9d5c:
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56d54;
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[7].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[7].ud[0])
            goto L1c9e24;
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d5699c;
        r[11].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        r[6].ud[0] = sx(word(call, r[11].uw[0]));
        if (r[6].ud[0] != r[7].ud[0])
            goto L1c9e24;
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56d9c;
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[6].ud[0] = r[19].ud[0] & r[6].ud[0];
        if (r[6].ud[0] == 0)
            goto L1c9e24;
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
        if (r[12].ud[0] != r[13].ud[0])
            goto L1c9e00;
        r[12].ud[0] = 0x1d50000;
        r[12].ud[0] = 0x1d56d5c;
        r[12].ud[0] = sx(r[12].uw[0] + r[3].uw[0]);
        r[10].ud[0] = sx(r[10].uw[0] + r[12].uw[0]);
        r[10].ud[0] = sx(word(call, r[10].uw[0]));
        if (r[10].ud[0] != r[13].ud[0])
            goto L1c9e00;
        r[6] = r[13];
    L1c9e00:
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1c9e04:
        r[10].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
        if (r[10].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9dbc))
                return;
            goto L1c9dbc;
        }
        if (r[6].ud[0] == 0)
            goto L1c9e24;
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        word(call, r[11].uw[0]) = r[6].uw[0];
        r[20].ud[0] = 1;
    L1c9e24:
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d56dec;
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        r[10].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] == r[10].ud[0])
            goto L1c9eec;
        r[6].ud[0] = 0x1d50000;
        r[6].ud[0] = 0x1d569a4;
        r[7].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        r[5].ud[0] = sx(word(call, r[7].uw[0]));
        if (r[5].ud[0] != r[10].ud[0])
            goto L1c9eec;
        r[5].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56e34;
        r[5].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[5].uw[0]));
        r[5].ud[0] = r[19].ud[0] & r[5].ud[0];
        if (r[5].ud[0] == 0)
            goto L1c9eec;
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
        if (r[10].ud[0] != r[11].ud[0])
            goto L1c9ec8;
        r[10].ud[0] = 0x1d50000;
        r[10].ud[0] = 0x1d56df4;
        r[10].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
        r[10].ud[0] = sx(r[12].uw[0] + r[10].uw[0]);
        r[10].ud[0] = sx(word(call, r[10].uw[0]));
        if (r[10].ud[0] != r[11].ud[0])
            goto L1c9ec8;
        r[5] = r[11];
    L1c9ec8:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1c9ecc:
        r[10].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
        if (r[10].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c9e84))
                return;
            goto L1c9e84;
        }
        if (r[5].ud[0] == 0)
            goto L1c9eec;
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        word(call, r[7].uw[0]) = r[3].uw[0];
        r[20].ud[0] = 1;
    L1c9eec:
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
        if (r[5].ud[0] != r[3].ud[0])
            goto L1c9fa0;
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x180) = r[7].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1c9fa0:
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
        if (r[16].ud[0] != 0)
            goto L1ca20c;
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
        if (r[1].ud[0] == 0)
            goto L1ca034;
    L1ca030:
        r[2] = {};
    L1ca034:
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
        if (r[2].ud[0] != 0)
            goto L1ca0b4;
        r[19] = {};
    L1ca0b4:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0x200);
        if (call.callGuest(8, 0x1c7fa0, 0x1ca0cc)) // CDungeonMap::CheckAtra
            return;
    L1ca0cc:
        if (r[2].ud[0] != 0)
            goto L1ca0d8;
        r[19] = {};
    L1ca0d8:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0x200);
        if (call.callGuest(8, 0x1c79f0, 0x1ca0f0)) // CDungeonMap::CheckTrapCircle
            return;
    L1ca0f0:
        if (r[2].ud[0] == 0)
            goto L1ca0fc;
        r[19] = {};
    L1ca0fc:
        if (r[19].ud[0] == 0)
            goto L1ca20c;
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
        if (r[2].ud[0] != r[3].ud[0])
            goto L1ca138;
        goto L1ca214;
    L1ca138:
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
        if (r[1].ud[0] == 0)
            goto L1cb204;
        r[2].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
        if (sd(r[5].ud[0]) < 0)
            goto L1ca564;
        r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ca564;
        r[2].ud[0] = 1;
        if (r[5].ud[0] != r[2].ud[0])
            goto L1ca554;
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
        if (r[2].ud[0] != 0)
            goto L1ca53c;
        r[4] = r[18];
        r[5] = {};
        if (call.callGuest(8, 0x1cb230, 0x1ca534)) // CDungeonMap::SetCharaDoor
            return;
    L1ca534:
        goto L1ca54c;
    L1ca53c:
        r[4] = r[18];
        r[5] = {};
        if (call.callGuest(8, 0x1cb230, 0x1ca54c)) // CDungeonMap::SetCharaDoor
            return;
    L1ca54c:
        goto L1cb204;
    L1ca554:
        if (call.callGuest(8, 0x1cb230, 0x1ca55c)) // CDungeonMap::SetCharaDoor
            return;
    L1ca55c:
        goto L1cb204;
    L1ca564:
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
        if (r[2].ud[0] != 0)
            goto L1ca5c8;
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x2)));
        r[1].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ca5c8;
        r[16] = {};
    L1ca5c8:
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1ca684;
        r[1].ud[0] = sd(r[16].ud[0]) < 51 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1ca684;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7] = {};
        r[8].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1ca290, 0x1ca604)) // CDungeonMap::CreatPartsList
            return;
    L1ca604:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1ca684;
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
    L1ca684:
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
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x2)));
        r[4].ud[0] = sx(w.dunNumber);
        r[3].ud[0] = 5;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1caef8;
        r[3].ud[0] = 4;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1cabd8;
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1ca97c;
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1ca7e4;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1ca714;
        goto L1cb204;
    L1ca714:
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
    L1ca7e4:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1ca8a8;
        r[1].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1ca8a8;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7].ud[0] = 9;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1ca290, 0x1ca81c)) // CDungeonMap::CreatPartsList
            return;
    L1ca81c:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1ca8a8;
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
    L1ca8a8:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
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
    L1ca97c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1caa40;
        r[1].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1caa40;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7].ud[0] = 9;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1ca290, 0x1ca9b4)) // CDungeonMap::CreatPartsList
            return;
    L1ca9b4:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1caa40;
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
    L1caa40:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cab08;
        r[1].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cab08;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7].ud[0] = 9;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1ca290, 0x1caa7c)) // CDungeonMap::CreatPartsList
            return;
    L1caa7c:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cab08;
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
    L1cab08:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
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
    L1cabd8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cac9c;
        r[1].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cac9c;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7].ud[0] = 9;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1ca290, 0x1cac10)) // CDungeonMap::CreatPartsList
            return;
    L1cac10:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cac9c;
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
    L1cac9c:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cad64;
        r[1].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cad64;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7].ud[0] = 9;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1ca290, 0x1cacd8)) // CDungeonMap::CreatPartsList
            return;
    L1cacd8:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cad64;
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
    L1cad64:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cae28;
        r[1].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cae28;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7] = {};
        r[8].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1ca290, 0x1cada0)) // CDungeonMap::CreatPartsList
            return;
    L1cada0:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cae28;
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
    L1cae28:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cb204;
        r[1].ud[0] = sd(r[16].ud[0]) < 41 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1cb204;
        r[3].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cb204;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7] = {};
        r[8].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1ca290, 0x1cae70)) // CDungeonMap::CreatPartsList
            return;
    L1cae70:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cb204;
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
        if (r[3].ud[0] != 0)
            goto L1cafbc;
        r[1].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cafbc;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7].ud[0] = 9;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1ca290, 0x1caf30)) // CDungeonMap::CreatPartsList
            return;
    L1caf30:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cafbc;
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
    L1cafbc:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cb084;
        r[1].ud[0] = sd(r[16].ud[0]) < 20 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cb084;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7].ud[0] = 9;
        r[8].ud[0] = 0xc;
        if (call.callGuest(8, 0x1ca290, 0x1caff8)) // CDungeonMap::CreatPartsList
            return;
    L1caff8:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cb084;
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
    L1cb084:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cb148;
        r[1].ud[0] = sd(r[16].ud[0]) < 30 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1cb148;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7] = {};
        r[8].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1ca290, 0x1cb0c0)) // CDungeonMap::CreatPartsList
            return;
    L1cb0c0:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cb148;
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
    L1cb148:
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1cb204;
        r[1].ud[0] = sd(r[16].ud[0]) < 41 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1cb204;
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 0x40;
        r[7] = {};
        r[8].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1ca290, 0x1cb184)) // CDungeonMap::CreatPartsList
            return;
    L1cb184:
        r[19] = r[2];
        if (sd(r[19].ud[0]) <= 0)
            goto L1cb204;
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
        if (r[2].ud[0] != r[3].ud[0])
            goto L1c0714;
        r[19] = {};
        goto L1c06fc;
    L1c049c:
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x2)));
        r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1c04c0;
        r[3].ud[0] = sx(r[3].uw[0] - 0x4);
    L1c04c0:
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
        if (r[1].ud[0] == 0)
            goto L1c06d8;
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
    L1c06d8:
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
        if (r[1].ud[0] == 0)
            goto L1c0714;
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
    L1c0714:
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
        if (r[3].ud[0] == r[2].ud[0])
            goto L1c0750;
        r[2].ud[0] = sd(r[16].ud[0]) < 196 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c0484))
                return;
            goto L1c0484;
        }
    L1c0750:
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
        if (r[17].ud[0] == r[2].ud[0])
            goto L1ccc9c;
        r[16] = {};
        goto L1ccc90;
    L1ccbfc:
        r[4].ud[0] = sx(w.dunCollision);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x3c00));
        if (r[2].ud[0] == 0)
            goto L1ccc8c;
        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] << 5);
        r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x58));
        if (r[17].ud[0] != r[2].ud[0])
            goto L1ccc8c;
        r[2].ud[0] = sx(0xffffffff);
        if (r[18].ud[0] == r[2].ud[0])
            goto L1ccc44;
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x60));
        if (r[18].ud[0] != r[2].ud[0])
            goto L1ccc8c;
    L1ccc44:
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
    L1ccc9c:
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
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x433c));
        r[3].ud[0] = 3;
        if (r[5].ud[0] == r[3].ud[0])
            goto L1c3984;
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
        r[2].ud[0] = sx(gpWord(call, -0x6250));
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(word(call, 0x1d5646c));
        if (r[2].ud[0] == 0)
            goto L1c3250;
        r[2].ud[0] = 1;
        w.dunMapReady = r[2].uw[0];
        gpWord(call, -0x6250) = r[2].uw[0];
    L1c3250:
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
        if (r[21].ud[0] != 0)
            goto L1c3300;
        if (r[3].ud[0] != 0)
            goto L1c3300;
        r[3].ud[0] = 1;
        r[2].ud[0] = byte(call, call.sp() + 0xb0);
        r[8] = r[2];
        goto L1c3304;
    L1c3300:
        r[8].ud[0] = r[30].ud[0] & 0xff;
    L1c3304:
        r[2].ud[0] = sx(r[6].uw[0] << 4);
        r[6].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[2].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] == r[2].ud[0])
            goto L1c33d8;
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1c33d8;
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
        if (sd(r[3].ud[0]) >= 0)
            goto L1c3374;
        if (r[2].ud[0] == 0)
            goto L1c3374;
        r[2].ud[0] = sx(r[2].uw[0] - 0x8);
    L1c3374:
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
        if (r[3].ud[0] == 0)
            goto L1c3648;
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
        r[7].ud[0] = sx(gpWord(call, -0x6250));
        r[6].ud[0] = 1;
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c35cc;
        r[3] = r[6];
    L1c35cc:
        r[6].ud[0] = sx(r[8].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[6].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] == r[6].ud[0])
            goto L1c3648;
        r[6].ud[0] = 1;
        if (r[3].ud[0] != r[6].ud[0])
            goto L1c3648;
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
        if (r[3].ud[0] == 0)
            goto L1c37e0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x497c));
        if (r[3].ud[0] == 0)
            goto L1c37e0;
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
        r[7].ud[0] = sx(gpWord(call, -0x6250));
        r[6].ud[0] = 1;
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c3764;
        r[3] = r[6];
    L1c3764:
        r[6].ud[0] = sx(r[8].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[6].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] == r[6].ud[0])
            goto L1c37e0;
        r[6].ud[0] = 1;
        if (r[3].ud[0] != r[6].ud[0])
            goto L1c37e0;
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
        if (r[3].ud[0] == 0)
            goto L1c3964;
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
        r[7].ud[0] = sx(gpWord(call, -0x6250));
        r[6].ud[0] = 1;
        if (r[7].ud[0] != r[6].ud[0])
            goto L1c38e8;
        r[3] = r[6];
    L1c38e8:
        r[6].ud[0] = sx(r[8].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[6].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] == r[6].ud[0])
            goto L1c3964;
        r[6].ud[0] = 1;
        if (r[3].ud[0] != r[6].ud[0])
            goto L1c3964;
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
        gpWord(call, -0x6250) = r[3].uw[0];
    L1c3984:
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
        if (r[1].ud[0] == 0)
            goto L1cb64c;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29bf30;
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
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
            call.callGuest(8, target, 0);
            return;
        }
    L1cb270:
        r[2].ud[0] = sx(w.dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1cb64c;
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = 0x40;
        r[7] = {};
        r[8].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1ca290, 0x1cb2a0)) // CDungeonMap::CreatPartsList
            return;
    L1cb2a0:
        r[16] = r[2];
        if (sd(r[16].ud[0]) <= 0)
            goto L1cb64c;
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
        if (sd(r[16].ud[0]) <= 0)
            goto L1cb64c;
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
        if (sd(r[16].ud[0]) <= 0)
            goto L1cb64c;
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
        if (sd(r[16].ud[0]) <= 0)
            goto L1cb64c;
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
        if (sd(r[16].ud[0]) <= 0)
            goto L1cb64c;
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
        if (sd(r[16].ud[0]) <= 0)
            goto L1cb64c;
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
    L1cb64c:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x230, saves);
    }
    DC_RESUMES(0x1cb230, 0x1cb270, 0x1cb328, 0x1cb3cc, 0x1cb470, 0x1cb514, 0x1cb5b4, 0x1cb2a0, 0x1cb2b4, 0x1cb2e8,
               0x1cb340, 0x1cb354, 0x1cb388, 0x1cb3e4, 0x1cb3f8, 0x1cb42c, 0x1cb488, 0x1cb49c, 0x1cb4d0, 0x1cb52c,
               0x1cb540, 0x1cb574, 0x1cb5cc, 0x1cb5e0, 0x1cb614);
}
