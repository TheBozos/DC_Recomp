// Event checks: the dungeon's event data, the town editor's time windows; MGSetAmbient (the scene's ambient light).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include "vector.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // int CDungeonEventData::CheckSwitch(): set (+ 0x00), on (+ 0x38) and armed (+ 0x34). v0 cleared whole when not.
    DC_ROUTINE(0x1cc880, "CheckSwitch__17CDungeonEventDataFv", leaf, v0)
    {
        const uint32_t self = call.arg(0);
        for (uint32_t o : {0x0u, 0x38u, 0x34u})
        {
            const uint32_t v = *Ptr<uint32_t>{call.ram, self + o};
            call.leave(2, v);
            if (v == 0)
            {
                call.ctx->r[2] = {};
                return;
            }
        }
        call.ret(1);
    }

    // int EdCheckTime(float now, float from, float to): the town clock against an event's hours (a window that may wrap past
    // midnight), 1 or 0 (v0 cleared whole) by the original's compares, each in the PS2's order. FCR31.C as the last leaves it.
    DC_ROUTINE(0x187dd0, "EdCheckTime__Ffff", leaf, v0)
    {
        const float now = call.farg(0), from = call.farg(1), to = call.farg(2);
        auto cmp = [&](bool c) { call.leaveCondition(c); return c; };
        bool in = true;
        if (!cmp(ps2::lessEqual(from, to)) && !cmp(ps2::lessEqual(from, now)) && cmp(ps2::lessEqual(to, now)))
            in = false;
        else if (cmp(ps2::less(from, to)) && (!cmp(ps2::lessEqual(from, now)) || cmp(ps2::lessEqual(to, now))))
            in = false;
        if (in)
            call.ret(1);
        else
            call.ctx->r[2] = {};
    }

    // void MGSetAmbient(float *color): the scene's ambient colour (0x01C756B0), as sceVu0CopyVector.
    DC_ROUTINE(0x12dd00, "MGSetAmbient__FPf", calls, none)
    {
        constexpr uint32_t kAmbient = 0x1c756b0;
        if (call.from == 0x12dd1c)
            return call.close(0x10, {{31, 0}});
        const uint32_t color = call.arg(0);
        call.open(0x10, {{31, 0}});
        call.leaveCopy(5, 4);
        call.leave64(2, 0x1c70000);
        call.leave(4, kAmbient);
        if (call.callSite(8, 0x121830, 0x12dd1c))
            return;
        copyVector(call, kAmbient, color);
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x12dd00, 0x12dd1c);

    // void MGSetPLight(float light[4][4], float color[4][4]): the parallel lights' directions (0x01C75630) and colours
    // (0x01C75670), as sceVu0CopyMatrix; the colour rows' w and the fourth colour cleared.
    DC_ROUTINE(0x12dc20, "MGSetPLight__FPA4_fPA4_f", calls, none)
    {
        constexpr uint32_t kLights = 0x1c75630, kColors = 0x1c75670;
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x12dc48: goto colors;
        case 0x12dc5c: goto cleared;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[3] = r[4], r[16] = r[5];
        call.leave64(2, 0x1c70000);
        call.leave(4, kLights);
        r[5] = r[3];
        if (call.callSite(8, 0x121840, 0x12dc48))
            return;
        copyMatrix(call, kLights, r[5].uw[0]);
    colors:
        call.leave64(2, 0x1c70000);
        call.leave(4, kColors);
        r[5] = r[16];
        if (call.callSite(8, 0x121840, 0x12dc5c))
            return;
        copyMatrix(call, kColors, r[5].uw[0]);
    cleared:
        for (uint32_t o : {0x567cu, 0x568cu, 0x569cu, 0x56acu, 0x5660u, 0x5664u, 0x5668u, 0x566cu})
            *Ptr<uint32_t>{call.ram, 0x1c70000 + o} = 0;
        call.leave64(1, 0x1c70000);
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x12dc20, 0x12dc48, 0x12dc5c);

    // void CHitPointMark::Step(): while shown (+ 0x18), blink (+ 0x14 toggled every fourth frame) and count down
    // (+ 0x10), hidden at zero.
    DC_ROUTINE(0x1b3710, "Step__13CHitPointMarkFv", leaf, none)
    {
        const uint32_t self = call.arg(0);
        uint32_t &shown = *Ptr<uint32_t>{call.ram, self + 0x18}, &blink = *Ptr<uint32_t>{call.ram, self + 0x14};
        uint32_t &timer = *Ptr<uint32_t>{call.ram, self + 0x10};
        call.leave(3, shown);
        if (!shown)
            return;
        const int32_t t = static_cast<int32_t>(timer);
        call.leave(5, timer);
        int32_t phase = static_cast<int32_t>(t & 3);
        if (t < 0 && phase != 0)
            phase -= 4;
        call.leave(3, static_cast<uint32_t>(phase));
        if (phase == 0)
        {
            blink ^= 1;
            call.leave(3, blink);
        }
        call.leave(3, timer);
        if (timer == 0)
            shown = 0;
        else
            timer -= 1, call.leave(3, timer);
    }

    // void MGGetAmbient(float *color): the scene's ambient colour copied out (sceVu0CopyVector).
    DC_ROUTINE(0x12dd30, "MGGetAmbient__FPf", calls, none)
    {
        if (call.from != 0x12dd48)
        {
            constexpr uint32_t kAmbient = 0x1c756b0;
            call.open(0x10, {{31, 0}});
            call.leave64(2, 0x1c70000);
            call.leave(5, kAmbient);
            if (call.callSite(8, 0x121830, 0x12dd48))
                return;
            copyVector(call, call.arg(0), kAmbient);
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x12dd30, 0x12dd48);

    // void MGGetPLight(float light[4][4], float color[4][4]): the parallel lights' directions and colours copied out
    // (sceVu0CopyMatrix each); s0 the colours' destination.
    DC_ROUTINE(0x12dcb0, "MGGetPLight__FPA4_fPA4_f", calls, none)
    {
        constexpr uint32_t kLights = 0x1c75630, kColors = 0x1c75670;
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x12dcd0: goto colors;
        case 0x12dce4: goto done;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[16] = r[5];
        call.leave64(2, 0x1c70000);
        call.leave(5, kLights);
        if (call.callSite(8, 0x121840, 0x12dcd0))
            return;
        copyMatrix(call, call.arg(0), kLights);
    colors:
        r[4] = r[16];
        call.leave64(2, 0x1c70000);
        call.leave(5, kColors);
        if (call.callSite(8, 0x121840, 0x12dce4))
            return;
        copyMatrix(call, call.arg(0), kColors);
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x12dcb0, 0x12dcd0, 0x12dce4);

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        constexpr int16_t kSaveData = -0x72e4, kCurrentMap = -0x72d8; // gp: CSaveData *, the map shown
        constexpr std::initializer_list<Call::Save> kEventSaves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
    }

    // int CheckEventPoint(ED_EVENT_POINT *point, float now): whether a town event point is live: set (+ 0x00), of a
    // kind > 0 (+ 0x10), its map flag (+ 0x08, when > 0) not yet set, its character (+ 0x18) present (+ 0xB0 bit 0),
    // the hour inside its window (+ 0x40, + 0x44, EdCheckTime); a kind-2 point also wants the dungeon reached far
    // enough: the map's dungeon (the map number folded to 0..4) floor count (GetDngStatus + 0x42BF + map) + 1 at
    // least the point's (+ 0x24, when > 0). 1, or v0 cleared whole. s1 the point, s0 the dungeon, f20 now.
    DC_ROUTINE(0x183a60, "CheckEventPoint__FP14ED_EVENT_POINTf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto word = [&](uint32_t o) { return sx(*Ptr<uint32_t>{call.ram, r[17].uw[0] + o}); };
        switch (call.from)
        {
        case 0x183ad4: goto mapFlag;
        case 0x183b24: goto timed;
        case 0x183be4: goto status;
        default: break;
        }
        call.open(0x40, kEventSaves);
        *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
        r[17] = r[4], call.ctx->fu[20] = call.ctx->fu[12];
        if (r[17].ud[0] == 0)
            goto no;
        r[2].ud[0] = word(0);
        if (r[2].ud[0] == 0)
            goto no;
        r[2].ud[0] = word(0x10);
        if (sd(r[2].ud[0]) <= 0)
            goto no;
        r[4].ud[0] = word(8);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.callGuest(8, 0x178050, 0x183ad4)) // EdGetMapFlag(flag)
                return;
        mapFlag:
            if (r[2].ud[0] != 0)
                goto no;
        }
        r[2].ud[0] = word(0x18);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[2].uw[0] + 0xb0})) & 1;
            if (r[2].ud[0] == 0)
                goto no;
        }
        call.ctx->fu[12] = call.ctx->fu[20];
        call.ctx->fu[13] = static_cast<uint32_t>(word(0x40));
        call.ctx->fu[14] = static_cast<uint32_t>(word(0x44));
        if (call.callGuest(8, 0x187dd0, 0x183b24)) // EdCheckTime(now, from, to)
            return;
    timed:
        if (r[2].ud[0] == 0)
            goto no;
        r[3].ud[0] = word(0x10);
        r[2].ud[0] = 2;
        if (r[3].ud[0] != 2)
            goto yes;
        r[16].ud[0] = sx(*Ptr<uint32_t>{call.ram, call.gpRelative(kCurrentMap)});
        using Fold = std::pair<uint32_t, uint32_t>; // map number, its dungeon
        for (const auto [map, dungeon] : {Fold{0xb, 1}, Fold{0xd, 1}, Fold{0x21, 1}, Fold{0x13, 2}, Fold{0x2a, 3},
                                          Fold{0x17, 4}, Fold{0x26, 5}, Fold{0x28, 5}})
        {
            r[2].ud[0] = map;
            if (r[16].ud[0] == map)
                r[16].ud[0] = dungeon;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto yes;
        r[4].ud[0] = sx(*Ptr<uint32_t>{call.ram, call.gpRelative(kSaveData)});
        if (call.callGuest(8, 0x1581e0, 0x183be4)) // GetDngStatus()
            return;
    status:
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x42bf}));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        r[3].ud[0] = word(0x24);
        if (sd(r[3].ud[0]) <= 0)
            goto yes;
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto yes;
    no:
        r[2] = {};
        goto done;
    yes:
        r[2].ud[0] = 1;
    done:
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x40, kEventSaves);
    }
    DC_RESUMES(0x183a60, 0x183ad4, 0x183b24, 0x183be4);
}
