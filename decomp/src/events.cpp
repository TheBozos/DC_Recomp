// Event checks: the dungeon's event data, the town editor's time windows; MGSetAmbient (the scene's ambient light).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

#include "vector.h"

#include <cstdint>
#include <initializer_list>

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

    // void MGSetPLight(float light[4][4], float color[4][4]): the parallel lights' directions (0x01C75630) and colours
    // (0x01C75670), as sceVu0CopyMatrix; the colour rows' w and the fourth colour cleared.
    DC_ROUTINE(0x12dc20, "MGSetPLight__FPA4_fPA4_f", calls, none)
    {
        constexpr uint32_t kLights = 0x1c75630, kColors = 0x1c75670;
        auto &r = call.ctx->r;
        call.open(0x20, {{31, 0x10}, {16, 0}});
        r[3] = r[4], r[16] = r[5];
        call.leave64(2, 0x1c70000);
        call.leave(4, kLights);
        r[5] = r[3];
        if (call.callSite(8, 0x121840, 0x12dc48))
            return;
        copyMatrix(call, kLights, r[5].uw[0]);
        call.leave64(2, 0x1c70000);
        call.leave(4, kColors);
        r[5] = r[16];
        if (call.callSite(8, 0x121840, 0x12dc5c))
            return;
        copyMatrix(call, kColors, r[5].uw[0]);
        for (uint32_t o : {0x567cu, 0x568cu, 0x569cu, 0x56acu, 0x5660u, 0x5664u, 0x5668u, 0x566cu})
            *Ptr<uint32_t>{call.ram, 0x1c70000 + o} = 0;
        call.leave64(1, 0x1c70000);
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }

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
}
