// Event checks: the dungeon's event data, the town editor's time windows; MGSetAmbient (the scene's ambient light).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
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
        if (r[3].ud[0] == 2)
        {
            r[16].ud[0] = sx(static_cast<uint32_t>(world().mapNo));
            using Fold = std::pair<uint32_t, uint32_t>; // map number, its dungeon
            for (const auto [map, dungeon] : {Fold{0xb, 1}, Fold{0xd, 1}, Fold{0x21, 1}, Fold{0x13, 2}, Fold{0x2a, 3},
                                              Fold{0x17, 4}, Fold{0x26, 5}, Fold{0x28, 5}})
            {
                r[2].ud[0] = map;
                if (r[16].ud[0] == map)
                    r[16].ud[0] = dungeon;
            }
            r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                if (call.callGuest(8, 0x1581e0, 0x183be4)) // GetDngStatus()
                    return;
            status:
                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x42bf}));
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                r[3].ud[0] = word(0x24);
                if (sd(r[3].ud[0]) > 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                    no:
                        r[2] = {};
                        goto done;
                    }
                }
            }
        }
        r[2].ud[0] = 1;
    done:
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x40, kEventSaves);
    }
    DC_RESUMES(0x183a60, 0x183ad4, 0x183b24, 0x183be4);

    // CDungeonMap::initalize(): it calls CDungeonParts::initalize.
    DC_ROUTINE(0x1cc490, "initalize__11CDungeonMapFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cc4b4: goto L1cc4b4;
        case 0x1cc4dc: goto L1cc4dc;
        case 0x1cc558: goto L1cc558;
        case 0x1cc588: goto L1cc588;
        case 0x1cc5f4: goto L1cc5f4;
        case 0x1cc5d0: goto L1cc5d0;
        case 0x1cc610: goto L1cc610;
        case 0x1cc674: goto L1cc674;
        case 0x1cc6c0: goto L1cc6c0;
        case 0x1cc69c: goto L1cc69c;
        case 0x1cc6f8: goto L1cc6f8;
        case 0x1cc740: goto L1cc740;
        case 0x1cc794: goto L1cc794;
        case 0x1cc7d0: goto L1cc7d0;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1cc4c4;
    L1cc4b4:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0x478) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc4c4:
        r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc4b4))
                return;
            goto L1cc4b4;
        }
        r[16] = {};
        goto L1cc4ec;
    L1cc4dc:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0x46c) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc4ec:
        r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc4dc))
                return;
            goto L1cc4dc;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x439c) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4398) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4394) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4390) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x438c) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4388) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4384) = 0;
        r[16] = {};
        goto L1cc570;
    L1cc558:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x49a0) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc570:
        r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc558))
                return;
            goto L1cc558;
        }
        r[16] = {};
        goto L1cc5a0;
    L1cc588:
        r[3].ud[0] = sx(r[16].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x436c) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc5a0:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc588))
                return;
            goto L1cc588;
        }
        DC_FIELD(DngMap, bgModelCount, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(DngMap, dummyModelCount, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(DngMap, dummyDraw, call.ram, r[17].uw[0]) = 0;
        r[16] = {};
        goto L1cc5f8;
    L1cc5d0:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x490);
        if (call.callGuest(8, 0x1c1ba0, 0x1cc5f4)) // CDungeonParts::initalize
            return;
    L1cc5f4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc5f8:
        r[3].ud[0] = sd(r[16].ud[0]) < 72 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc5d0))
                return;
            goto L1cc5d0;
        }
        r[16] = {};
        goto L1cc65c;
    L1cc610:
        r[3].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[16].uw[0] << 4);
        r[4].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63b0) = r[3].uw[0];
        r[3].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63a8) = r[3].uw[0];
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x78f0) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63a4) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc65c:
        r[3].ud[0] = sd(r[16].ud[0]) < 400 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc610))
                return;
            goto L1cc610;
        }
        r[16] = {};
        goto L1cc684;
    L1cc674:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0x8) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc684:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc674))
                return;
            goto L1cc674;
        }
        r[16] = {};
        goto L1cc6e0;
    L1cc69c:
        r[2].ud[0] = 0x1330;
        r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x3df8);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1cc6c0))
            return;
    L1cc6c0:
        r[3].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x303c) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x2ef0) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc6e0:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc69c))
                return;
            goto L1cc69c;
        }
        r[5] = {};
        goto L1cc728;
    L1cc6f8:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x72a8) = r[4].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x7284) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc728:
        r[3].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc6f8))
                return;
            goto L1cc6f8;
        }
        r[5] = {};
        goto L1cc770;
    L1cc740:
        r[3].ud[0] = sx(r[5].uw[0] << 6);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x49a0) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4974) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4970) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc770:
        r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc740))
                return;
            goto L1cc740;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x43a0) = 0;
        r[5] = {};
        goto L1cc7ac;
    L1cc794:
        r[3].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x436c) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc7ac:
        r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc794))
                return;
            goto L1cc794;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4280) = 0;
        r[5] = {};
        goto L1cc7f0;
    L1cc7d0:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4264) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc7f0:
        r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc7d0))
                return;
            goto L1cc7d0;
        }
        r[3].ud[0] = 0x40800000;
        DC_FIELD(DngMap, viewLevel, call.ram, r[17].uw[0]) = r[3].uw[0];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1cc490, 0x1cc4b4, 0x1cc4dc, 0x1cc558, 0x1cc588, 0x1cc5f4, 0x1cc5d0, 0x1cc610, 0x1cc674, 0x1cc6c0,
               0x1cc69c, 0x1cc6f8, 0x1cc740, 0x1cc794, 0x1cc7d0);

    // CDungeonEventData::Set(CDungeonEvent *): it calls printf.
    DC_ROUTINE(0x1cc820, "Set__17CDungeonEventDataFP13CDungeonEvent", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1cc840: goto L1cc840;
        default: break;
        }
        call.open(0x10, saves);
        if (r[5].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bf90;
            if (call.callGuest(8, 0x104698, 0x1cc840)) // printf
                return;
        L1cc840:
            if (call.checkpoint(32, 0x1cc840))
                return;
            goto L1cc840;
        }
        word(call, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x28));
        word(call, r[4].uw[0] + 0x30) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x34));
        word(call, r[4].uw[0] + 0x34) = r[3].uw[0];
        r[3].ud[0] = 1;
        word(call, r[4].uw[0] + 0x38) = r[3].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        word(call, r[4].uw[0] + 0x3c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1cc820, 0x1cc840);

    // CDungeonEventData::Stop(): a leaf (no calls).
    DC_ROUTINE(0x1cc8d0, "Stop__17CDungeonEventDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CDungeonEventData, active, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CDungeonEventData::Start(): a leaf (no calls).
    DC_ROUTINE(0x1cc8e0, "Start__17CDungeonEventDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 1;
        DC_FIELD(CDungeonEventData, active, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // CDungeonEventMan::SearchPartsID(int, int): a leaf (no calls).
    DC_ROUTINE(0x1cc8f0, "SearchPartsID__16CDungeonEventManFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = sx(r[5].uw[0] << 6);
        r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x3c));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x1c));
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        if (r[6].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        }
        else
        {
            r[2] = {};
        }
        return;
    }

    // CDungeonEventMan::SearchSlot(): a leaf (no calls).
    DC_ROUTINE(0x1cc940, "SearchSlot__16CDungeonEventManFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1cc94c: goto L1cc94c;
        default: break;
        }
        r[5] = {};
        goto L1cc96c;
    L1cc94c:
        r[2].ud[0] = sx(r[5].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x3c));
        if (r[3].ud[0] == 0)
        {
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1cc96c:
            r[2].ud[0] = sd(r[5].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1cc94c))
                    return;
                goto L1cc94c;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x1cc940, 0x1cc94c);

    // CDungeonEventMan::SearchDataSwitch(int, int): it calls CDungeonEventData::Start, CDungeonEventData::Stop.
    DC_ROUTINE(0x1cc990, "SearchDataSwitch__16CDungeonEventManFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cca14: goto L1cca14;
        case 0x1cca2c: goto L1cca2c;
        case 0x1cc9c4: goto L1cc9c4;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = {};
        goto L1cca30;
    L1cc9c4:
        r[20].ud[0] = sx(r[16].uw[0] << 6);
        r[3].ud[0] = sx(r[20].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x1000));
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x1038));
        }
        else
        {
            r[3] = {};
        }
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x20));
            if (r[18].ud[0] == r[3].ud[0])
            {
                if (r[17].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x1000);
                    if (call.callGuest(8, 0x1cc8e0, 0x1cca14)) // CDungeonEventData::Start
                        return;
                }
            L1cca14:
                if (r[17].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                    r[4].ud[0] = sx(r[2].uw[0] + 0x1000);
                    if (call.callGuest(8, 0x1cc8d0, 0x1cca2c)) // CDungeonEventData::Stop
                        return;
                }
            }
        }
    L1cca2c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cca30:
        r[3].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc9c4))
                return;
            goto L1cc9c4;
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1cc990, 0x1cca14, 0x1cca2c, 0x1cc9c4);

    // LoadMapObject(CMapParts *, char **): a leaf (no calls).
    DC_ROUTINE(0x1831c0, "LoadMapObject__FP9CMapPartsPPc", leaf, v0)
    {
        return;
    }

    // GetPosRot(CMapObject *, float *, float *): it calls sceVu0CopyVector, CFrame::SetPosition,
    // CFrame::GetWorldPosition, CFrame::GetRotation.
    DC_ROUTINE(0x1838f0, "GetPosRot__FP10CMapObjectPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18394c: goto L18394c;
        case 0x18395c: goto L18395c;
        case 0x183978: goto L183978;
        case 0x183988: goto L183988;
        default: break;
        }
        call.open(0x60, saves);
        r[2] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L1839ec;
            }
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            if (call.callGuest(8, 0x121830, 0x18394c)) // sceVu0CopyVector
                return;
        L18394c:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x127ee0, 0x18395c)) // CFrame::SetPosition
                return;
        L18395c:
            r[2].ud[0] = 0x3f800000;
            word(call, r[18].uw[0] + 0xc) = r[2].uw[0];
            r[4] = r[16];
            r[5] = r[18];
            r[6] = r[18];
            if (call.callGuest(8, 0x128d60, 0x183978)) // CFrame::GetWorldPosition
                return;
        L183978:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x128e30, 0x183988)) // CFrame::GetRotation
                return;
        L183988:
            word(call, r[17].uw[0]) = 0;
            f[1] = word(call, r[17].uw[0] + 0x4);
            f[0] = word(call, call.sp() + 0x54);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[17].uw[0] + 0x4) = f[0];
            word(call, r[17].uw[0] + 0x8) = 0;
            f[1] = word(call, r[17].uw[0] + 0x4);
            f[0] = gpWord(call, -0x7ed8);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1839c4;
            }
            f[0] = gpWord(call, -0x7e58);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0] + 0x4) = f[0];
        L1839c4:
            f[1] = word(call, r[17].uw[0] + 0x4);
            f[0] = gpWord(call, -0x7df0);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1839e8;
            }
            f[0] = gpWord(call, -0x7dec);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0] + 0x4) = f[0];
        L1839e8:
            r[2].ud[0] = 1;
        }
    L1839ec:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1838f0, 0x18394c, 0x18395c, 0x183978, 0x183988);

    // GetNewEventPoint(ED_EVENT_POINT *, int): a leaf (no calls).
    DC_ROUTINE(0x183a10, "GetNewEventPoint__FP14ED_EVENT_POINTi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x183a1c: goto L183a1c;
        default: break;
        }
        r[6].ud[0] = 1;
        goto L183a44;
    L183a1c:
        r[2].ud[0] = sx(r[6].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
        if (r[3].ud[0] == 0)
        {
        }
        else
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L183a44:
            r[2].ud[0] = sd(r[6].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x183a1c))
                    return;
                goto L183a1c;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x183a10, 0x183a1c);

    // GetNewEventPoint(CMapParts *, EPARTS_FUNC_DATA *, ED_EVENT_POINT *, int): it calls GetNewEventPoint, printf,
    // sceVu0CopyVector, ConvertTime, CFrame::SearchFrame.
    DC_ROUTINE(0x183c40, "GetNewEventPoint__FP9CMapPartsP16EPARTS_FUNC_DATAP14ED_EVENT_POINTi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x183c6c: goto L183c6c;
        case 0x183c88: goto L183c88;
        case 0x183cd8: goto L183cd8;
        case 0x183ce8: goto L183ce8;
        case 0x183cf4: goto L183cf4;
        case 0x183d04: goto L183d04;
        case 0x183d2c: goto L183d2c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[4] = r[6];
        r[5] = r[7];
        if (call.callGuest(8, 0x183a10, 0x183c6c)) // GetNewEventPoint
            return;
    L183c6c:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29b040;
            if (call.callGuest(8, 0x104698, 0x183c88)) // printf
                return;
        L183c88:
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
            word(call, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[18].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
            {
                word(call, r[16].uw[0] + 0x14) = 0;
                r[2].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[18].uw[0]));
                word(call, r[16].uw[0] + 0xc) = r[2].uw[0];
            }
            else
            {
                word(call, r[16].uw[0] + 0x14) = r[18].uw[0];
                r[2].ud[0] = sx(0xffffffff);
                word(call, r[16].uw[0] + 0xc) = r[2].uw[0];
            }
            r[4].ud[0] = sx(r[16].uw[0] + 0x50);
            r[5].ud[0] = sx(r[17].uw[0] + 0x40);
            if (call.callGuest(8, 0x121830, 0x183cd8)) // sceVu0CopyVector
                return;
        L183cd8:
            r[4].ud[0] = sx(r[16].uw[0] + 0x70);
            r[5].ud[0] = sx(r[17].uw[0] + 0x50);
            if (call.callGuest(8, 0x121830, 0x183ce8)) // sceVu0CopyVector
                return;
        L183ce8:
            f[12] = DC_FIELD(EditPartFunction, hourFrom, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1740f0, 0x183cf4)) // ConvertTime
                return;
        L183cf4:
            word(call, r[16].uw[0] + 0x40) = f[0];
            f[12] = DC_FIELD(EditPartFunction, hourTo, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x1740f0, 0x183d04)) // ConvertTime
                return;
        L183d04:
            word(call, r[16].uw[0] + 0x44) = f[0];
            r[2].ud[0] = sx(DC_FIELD(EditPartFunction, mapFlag, call.ram, r[17].uw[0]));
            word(call, r[16].uw[0] + 0x8) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CMapParts, frame, call.ram, r[18].uw[0]));
            word(call, r[16].uw[0] + 0x18) = 0;
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[17].uw[0] + 0x30);
                if (call.callGuest(8, 0x128700, 0x183d2c)) // CFrame::SearchFrame
                    return;
            L183d2c:
                word(call, r[16].uw[0] + 0x18) = r[2].uw[0];
            }
            r[2] = r[16];
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x183c40, 0x183c6c, 0x183c88, 0x183cd8, 0x183ce8, 0x183cf4, 0x183d04, 0x183d2c);

    // EdInitEventPoint(CMapParts *, short *, EPARTS_FUNC_DATA *, int, ED_EVENT_POINT *, int): it calls
    // sceVu0CopyVector, fptosi, ConvertTime, sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0ApplyMatrix, sceVu0AddVector,
    // GetNewEventPoint.
    DC_ROUTINE(0x183d50, "EdInitEventPoint__FP9CMapPartsPsP16EPARTS_FUNC_DATAiP14ED_EVENT_POINTi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x183e94: goto L183e94;
        case 0x183ea4: goto L183ea4;
        case 0x183ec0: goto L183ec0;
        case 0x183ed0: goto L183ed0;
        case 0x183ee0: goto L183ee0;
        case 0x183f18: goto L183f18;
        case 0x183f2c: goto L183f2c;
        case 0x183f40: goto L183f40;
        case 0x183f54: goto L183f54;
        case 0x183f74: goto L183f74;
        case 0x183fd4: goto L183fd4;
        case 0x183e24: goto L183e24;
        case 0x183da0: goto L183da0;
        case 0x184074: goto L184074;
        case 0x1840a4: goto L1840a4;
        case 0x1840b4: goto L1840b4;
        case 0x1840c4: goto L1840c4;
        case 0x1840d4: goto L1840d4;
        case 0x1840ec: goto L1840ec;
        case 0x18410c: goto L18410c;
        case 0x184130: goto L184130;
        case 0x18413c: goto L18413c;
        case 0x18414c: goto L18414c;
        case 0x184170: goto L184170;
        case 0x1841a8: goto L1841a8;
        case 0x1841f8: goto L1841f8;
        case 0x184204: goto L184204;
        case 0x1841b8: goto L1841b8;
        case 0x184240: goto L184240;
        case 0x184278: goto L184278;
        case 0x1842c8: goto L1842c8;
        case 0x1842d4: goto L1842d4;
        case 0x184288: goto L184288;
        case 0x18401c: goto L18401c;
        default: break;
        }
        call.open(0x130, saves);
        r[19] = r[4];
        word(call, call.sp() + 0xdc) = r[5].uw[0];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[23] = r[9];
        r[20] = {};
        goto L183ff0;
    L183da0:
        r[3].ud[0] = sx(r[20].uw[0] << 1);
        r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (sd(r[3].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[21].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(word(call, r[21].uw[0] + 0x10));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                word(call, r[21].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[19].uw[0]));
                if (sd(r[2].ud[0]) >= 0)
                {
                    word(call, r[21].uw[0] + 0x14) = 0;
                    r[2].ud[0] = sx(DC_FIELD(CMapParts, partsNo, call.ram, r[19].uw[0]));
                    word(call, r[21].uw[0] + 0xc) = r[2].uw[0];
                }
                else
                {
                    word(call, r[21].uw[0] + 0x14) = r[19].uw[0];
                    r[2].ud[0] = sx(0xffffffff);
                    word(call, r[21].uw[0] + 0xc) = r[2].uw[0];
                }
                word(call, call.sp() + 0xa0) = 0;
                r[22] = r[18];
                r[30] = {};
                goto L183fe0;
            L183e24:
                r[6].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
                r[2].ud[0] = 0x10;
                if (r[6].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0xb;
                    if (r[6].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0xa;
                        if (r[6].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            if (r[6].ud[0] != r[2].ud[0])
                            {
                                goto L183fd8;
                            }
                        }
                    }
                }
                r[3].ud[0] = sx(word(call, r[22].uw[0] + 0x20));
                r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[6].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
                        r[5].ud[0] = sx(r[22].uw[0] + 0x40);
                        if (call.callGuest(8, 0x121830, 0x183e94)) // sceVu0CopyVector
                            return;
                    L183e94:
                        r[4].ud[0] = sx(r[21].uw[0] + 0x70);
                        r[5].ud[0] = sx(r[22].uw[0] + 0x50);
                        if (call.callGuest(8, 0x121830, 0x183ea4)) // sceVu0CopyVector
                            return;
                    L183ea4:
                        r[2].ud[0] = 0x41200000;
                        word(call, r[21].uw[0] + 0x68) = r[2].uw[0];
                        word(call, r[21].uw[0] + 0x64) = r[2].uw[0];
                        word(call, r[21].uw[0] + 0x60) = r[2].uw[0];
                        f[12] = word(call, r[22].uw[0] + 0x70);
                        if (call.callGuest(8, 0x1110b0, 0x183ec0)) // fptosi
                            return;
                    L183ec0:
                        word(call, r[21].uw[0] + 0x24) = r[2].uw[0];
                        f[12] = word(call, r[22].uw[0] + 0x18);
                        if (call.callGuest(8, 0x1740f0, 0x183ed0)) // ConvertTime
                            return;
                    L183ed0:
                        word(call, r[21].uw[0] + 0x40) = f[0];
                        f[12] = word(call, r[22].uw[0] + 0x1c);
                        if (call.callGuest(8, 0x1740f0, 0x183ee0)) // ConvertTime
                            return;
                    L183ee0:
                        word(call, r[21].uw[0] + 0x44) = f[0];
                        r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x24));
                        word(call, r[21].uw[0] + 0x8) = r[2].uw[0];
                        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x270000;
                            r[2].ud[0] = 0x269930;
                            r[3].ud[0] = sx(call.sp() + 0xe0);
                            lq(call.ram, r[2].uw[0], &r[2]);
                            sq(call.ram, r[3].uw[0], &r[2]);
                            r[4].ud[0] = sx(call.sp() + 0xf0);
                            if (call.callGuest(8, 0x1218a8, 0x183f18)) // sceVu0UnitMatrix
                                return;
                        L183f18:
                            r[4].ud[0] = sx(call.sp() + 0xf0);
                            r[5] = r[4];
                            f[12] = word(call, r[21].uw[0] + 0x74);
                            if (call.callGuest(8, 0x121a98, 0x183f2c)) // sceVu0RotMatrixY
                                return;
                        L183f2c:
                            r[4].ud[0] = sx(call.sp() + 0xe0);
                            r[5].ud[0] = sx(call.sp() + 0xf0);
                            r[6] = r[4];
                            if (call.callGuest(8, 0x121588, 0x183f40)) // sceVu0ApplyMatrix
                                return;
                        L183f40:
                            r[4].ud[0] = sx(r[21].uw[0] + 0x80);
                            r[5].ud[0] = sx(call.sp() + 0xe0);
                            r[6].ud[0] = sx(r[21].uw[0] + 0x50);
                            if (call.callGuest(8, 0x1217a0, 0x183f54)) // sceVu0AddVector
                                return;
                        }
                    }
                L183f54:
                    r[3].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
                    r[2].ud[0] = 0x10;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = sx(r[21].uw[0] + 0x80);
                        r[5].ud[0] = sx(r[22].uw[0] + 0x40);
                        if (call.callGuest(8, 0x121830, 0x183f74)) // sceVu0CopyVector
                            return;
                    L183f74:
                        r[2].ud[0] = 1;
                        word(call, call.sp() + 0xa0) = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
                    r[2].ud[0] = 0xa;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        word(call, r[21].uw[0] + 0x1c) = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
                    r[2].ud[0] = 0xb;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        word(call, r[21].uw[0] + 0x1c) = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
                    r[2].ud[0] = 0xa;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0xb;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L183fd8;
                    }
                    f[12] = word(call, r[22].uw[0] + 0x70);
                    if (call.callGuest(8, 0x1110b0, 0x183fd4)) // fptosi
                        return;
                L183fd4:
                    word(call, r[21].uw[0] + 0x20) = r[2].uw[0];
                }
            L183fd8:
                r[30].ud[0] = sx(r[30].uw[0] + 0x1);
                r[22].ud[0] = sx(r[22].uw[0] + 0xc0);
            L183fe0:
                r[2].ud[0] = sd(r[30].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x183e24))
                        return;
                    goto L183e24;
                }
            }
        }
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L183ff0:
        r[1].ud[0] = sd(r[20].ud[0]) < 8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x183da0))
                    return;
                goto L183da0;
            }
        }
        word(call, call.sp() + 0xb0) = 0;
        r[20] = r[18];
        r[30] = {};
        goto L18430c;
    L18401c:
        r[21] = {};
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x10));
        r[2].ud[0] = 0x14;
        if (r[3].ud[0] == r[2].ud[0])
            goto L184228;
        r[2].ud[0] = 0x13;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0x12;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x11;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L1842f0;
                }
                r[4] = r[19];
                r[5] = r[20];
                r[6] = r[16];
                r[7] = r[23];
                if (call.callGuest(8, 0x183c40, 0x184074)) // GetNewEventPoint
                    return;
            L184074:
                r[21] = r[2];
                if (r[21].ud[0] == 0)
                    goto L1842f0;
                r[2].ud[0] = 2;
                word(call, r[21].uw[0] + 0x10) = r[2].uw[0];
                r[2].ud[0] = 0x41700000;
                word(call, r[21].uw[0] + 0x68) = r[2].uw[0];
                word(call, r[21].uw[0] + 0x64) = r[2].uw[0];
                word(call, r[21].uw[0] + 0x60) = r[2].uw[0];
                f[12] = word(call, r[20].uw[0] + 0x70);
                if (call.callGuest(8, 0x1110b0, 0x1840a4)) // fptosi
                    return;
            L1840a4:
                word(call, r[21].uw[0] + 0x1c) = r[2].uw[0];
                f[12] = word(call, r[20].uw[0] + 0x74);
                if (call.callGuest(8, 0x1110b0, 0x1840b4)) // fptosi
                    return;
            L1840b4:
                word(call, r[21].uw[0] + 0x20) = r[2].uw[0];
                f[12] = word(call, r[20].uw[0] + 0x78);
                if (call.callGuest(8, 0x1110b0, 0x1840c4)) // fptosi
                    return;
            L1840c4:
                word(call, r[21].uw[0] + 0x24) = r[2].uw[0];
                f[12] = word(call, r[20].uw[0] + 0x7c);
                if (call.callGuest(8, 0x1110b0, 0x1840d4)) // fptosi
                    return;
            L1840d4:
                word(call, r[21].uw[0] + 0x28) = r[2].uw[0];
                goto L1842f0;
            }
            f[12] = word(call, r[20].uw[0] + 0x70);
            if (call.callGuest(8, 0x1110b0, 0x1840ec)) // fptosi
                return;
        L1840ec:
            if (sd(r[2].ud[0]) <= 0)
                goto L1842f0;
            r[4] = r[19];
            r[5] = r[20];
            r[6] = r[16];
            r[7] = r[23];
            if (call.callGuest(8, 0x183c40, 0x18410c)) // GetNewEventPoint
                return;
        L18410c:
            r[21] = r[2];
            if (r[21].ud[0] == 0)
                goto L1842f0;
            r[2].ud[0] = 3;
            word(call, r[21].uw[0] + 0x10) = r[2].uw[0];
            r[4].ud[0] = sx(r[21].uw[0] + 0x60);
            r[5].ud[0] = sx(r[20].uw[0] + 0x60);
            if (call.callGuest(8, 0x121830, 0x184130)) // sceVu0CopyVector
                return;
        L184130:
            f[12] = word(call, r[20].uw[0] + 0x70);
            if (call.callGuest(8, 0x1110b0, 0x18413c)) // fptosi
                return;
        L18413c:
            word(call, r[21].uw[0] + 0x1c) = r[2].uw[0];
            f[12] = word(call, r[20].uw[0] + 0x74);
            if (call.callGuest(8, 0x1110b0, 0x18414c)) // fptosi
                return;
        L18414c:
            word(call, r[21].uw[0] + 0x20) = r[2].uw[0];
        }
        else
        {
            r[4] = r[19];
            r[5] = r[20];
            r[6] = r[16];
            r[7] = r[23];
            if (call.callGuest(8, 0x183c40, 0x184170)) // GetNewEventPoint
                return;
        L184170:
            r[21] = r[2];
            if (r[21].ud[0] != 0)
            {
                r[2].ud[0] = 4;
                word(call, r[21].uw[0] + 0x10) = r[2].uw[0];
                r[2].ud[0] = 0x40c00000;
                word(call, r[21].uw[0] + 0x68) = r[2].uw[0];
                word(call, r[21].uw[0] + 0x64) = r[2].uw[0];
                word(call, r[21].uw[0] + 0x60) = r[2].uw[0];
                f[0] = word(call, r[20].uw[0] + 0x70);
                word(call, r[21].uw[0] + 0x6c) = f[0];
                f[12] = word(call, r[20].uw[0] + 0x74);
                if (call.callGuest(8, 0x1110b0, 0x1841a8)) // fptosi
                    return;
            L1841a8:
                word(call, r[21].uw[0] + 0x1c) = r[2].uw[0];
                r[2] = {};
                goto L184214;
            L1841b8:
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 6);
                r[22].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                r[6].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
                r[3].ud[0] = 0x14;
                if (r[6].ud[0] == r[3].ud[0])
                {
                    r[6].ud[0] = sx(word(call, r[22].uw[0] + 0x20));
                    r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x20));
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = sx(r[21].uw[0] + 0x80);
                        r[5].ud[0] = sx(r[22].uw[0] + 0x40);
                        if (call.callGuest(8, 0x121830, 0x1841f8)) // sceVu0CopyVector
                            return;
                    L1841f8:
                        f[12] = word(call, r[22].uw[0] + 0x74);
                        if (call.callGuest(8, 0x1110b0, 0x184204)) // fptosi
                            return;
                    L184204:
                        word(call, r[21].uw[0] + 0x20) = r[2].uw[0];
                        goto L1842f0;
                    }
                }
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            L184214:
                r[3].ud[0] = sd(r[2].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1841b8))
                        return;
                    goto L1841b8;
                }
                goto L1842f0;
            L184228:
                r[4] = r[19];
                r[5] = r[20];
                r[6] = r[16];
                r[7] = r[23];
                if (call.callGuest(8, 0x183c40, 0x184240)) // GetNewEventPoint
                    return;
            L184240:
                r[21] = r[2];
                if (r[21].ud[0] != 0)
                {
                    r[2].ud[0] = 5;
                    word(call, r[21].uw[0] + 0x10) = r[2].uw[0];
                    r[2].ud[0] = 0x40c00000;
                    word(call, r[21].uw[0] + 0x68) = r[2].uw[0];
                    word(call, r[21].uw[0] + 0x64) = r[2].uw[0];
                    word(call, r[21].uw[0] + 0x60) = r[2].uw[0];
                    f[0] = word(call, r[20].uw[0] + 0x70);
                    word(call, r[21].uw[0] + 0x6c) = f[0];
                    f[12] = word(call, r[20].uw[0] + 0x74);
                    if (call.callGuest(8, 0x1110b0, 0x184278)) // fptosi
                        return;
                L184278:
                    word(call, r[21].uw[0] + 0x20) = r[2].uw[0];
                    r[2] = {};
                    goto L1842e4;
                L184288:
                    r[3].ud[0] = sx(r[2].uw[0] << 1);
                    r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 6);
                    r[22].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                    r[6].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
                    r[3].ud[0] = 0x13;
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        r[6].ud[0] = sx(word(call, r[22].uw[0] + 0x20));
                        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x20));
                        if (r[6].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = sx(r[21].uw[0] + 0x80);
                            r[5].ud[0] = sx(r[22].uw[0] + 0x40);
                            if (call.callGuest(8, 0x121830, 0x1842c8)) // sceVu0CopyVector
                                return;
                        L1842c8:
                            f[12] = word(call, r[22].uw[0] + 0x74);
                            if (call.callGuest(8, 0x1110b0, 0x1842d4)) // fptosi
                                return;
                        L1842d4:
                            word(call, r[21].uw[0] + 0x1c) = r[2].uw[0];
                            goto L1842f0;
                        }
                    }
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                L1842e4:
                    r[3].ud[0] = sd(r[2].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x184288))
                            return;
                        goto L184288;
                    }
                }
            }
        }
    L1842f0:
        if (r[21].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, call.sp() + 0xb0) = r[2].uw[0];
        }
        r[30].ud[0] = sx(r[30].uw[0] + 0x1);
        r[20].ud[0] = sx(r[20].uw[0] + 0xc0);
    L18430c:
        r[2].ud[0] = sd(r[30].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x18401c))
                return;
            goto L18401c;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        goto out;
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x183d50, 0x183e94, 0x183ea4, 0x183ec0, 0x183ed0, 0x183ee0, 0x183f18, 0x183f2c, 0x183f40, 0x183f54,
               0x183f74, 0x183fd4, 0x183e24, 0x183da0, 0x184074, 0x1840a4, 0x1840b4, 0x1840c4, 0x1840d4, 0x1840ec,
               0x18410c, 0x184130, 0x18413c, 0x18414c, 0x184170, 0x1841a8, 0x1841f8, 0x184204, 0x1841b8, 0x184240,
               0x184278, 0x1842c8, 0x1842d4, 0x184288, 0x18401c);

    // EdSetVillagerNextPos(CNPCharacter *, VILLAGER_INFO *, CEditGround *): it calls CNPCharacter::CheckSeq,
    // sceVu0SubVector, DistVector, CEditGround::GetParts, sceVu0AddVector, sceVu0InnerProduct, fptosi,
    // CEditGround::GetPartsBox and others.
    DC_ROUTINE(0x187710, "EdSetVillagerNextPos__FP12CNPCharacterP13VILLAGER_INFOP11CEditGround", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x187750: goto L187750;
        case 0x187768: goto L187768;
        case 0x18779c: goto L18779c;
        case 0x1877b4: goto L1877b4;
        case 0x18783c: goto L18783c;
        case 0x187858: goto L187858;
        case 0x187864: goto L187864;
        case 0x1877c4: goto L1877c4;
        case 0x18799c: goto L18799c;
        case 0x1879e4: goto L1879e4;
        case 0x187a20: goto L187a20;
        case 0x187a2c: goto L187a2c;
        case 0x187a08: goto L187a08;
        case 0x187aa0: goto L187aa0;
        case 0x187b58: goto L187b58;
        case 0x187b84: goto L187b84;
        case 0x1879ac: goto L1879ac;
        case 0x187c18: goto L187c18;
        case 0x187c70: goto L187c70;
        case 0x187ca8: goto L187ca8;
        case 0x187ce0: goto L187ce0;
        case 0x187d00: goto L187d00;
        case 0x187d64: goto L187d64;
        case 0x187d7c: goto L187d7c;
        case 0x187d94: goto L187d94;
        default: break;
        }
        call.open(0x310, saves);
        r[16] = r[4];
        word(call, call.sp() + 0xdc) = r[5].uw[0];
        r[30] = r[6];
        if (call.callGuest(8, 0x156450, 0x187750)) // CNPCharacter::CheckSeq
            return;
    L187750:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x270000;
            r[5].ud[0] = 0x2699f0;
            r[4].ud[0] = sx(call.sp() + 0x270);
            r[3].ud[0] = 4;
        L187768:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x187768))
                    return;
                goto L187768;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[25].ud[0] = sx(DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x18779c))
                return;
        L18779c:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[25].ud[0] = sx(DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x1877b4))
                return;
        L1877b4:
            r[18] = {};
            r[17] = {};
            goto L187898;
        L1877c4:
            r[2].ud[0] = sx(r[17].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = 0x1d25b90;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (r[16].ud[0] != r[4].ud[0])
            {
                r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x146c));
                r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x1470));
                    r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
                }
                r[2].ud[0] = r[2].ud[0] & 0xff;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x147c));
                    if (r[2].ud[0] != 0)
                    {
                        r[20].ud[0] = sx(r[18].uw[0] << 4);
                        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                        r[19].ud[0] = sx(r[2].uw[0] + 0x100);
                        r[5] = r[19];
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x18783c))
                            return;
                    L18783c:
                        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
                        r[20].ud[0] = sx(r[2].uw[0] + 0x1a0);
                        r[4] = r[20];
                        r[5] = r[19];
                        r[6].ud[0] = sx(call.sp() + 0xf0);
                        if (call.callGuest(8, 0x1217b8, 0x187858)) // sceVu0SubVector
                            return;
                    L187858:
                        r[4] = r[20];
                        if (call.callGuest(8, 0x123560, 0x187864)) // DistVector
                            return;
                    L187864:
                        r[2].ud[0] = sx(r[18].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[2].ud[0] = sx(r[2].uw[0] + 0x240);
                        word(call, r[2].uw[0]) = f[0];
                        r[2].ud[0] = 0x43520000;
                        f[1] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L187894;
                        }
                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                    }
                }
            }
        L187894:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187898:
            r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1877c4))
                    return;
                goto L1877c4;
            }
            r[19] = {};
            f[1] = word(call, call.sp() + 0xe4);
            f[0] = gpWord(call, -0x7cc4);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1878d4;
            }
            f[0] = gpWord(call, -0x7cc0);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1878d4;
            }
        L1878d4:
            f[0] = gpWord(call, -0x7cc0);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L187900;
            }
            f[0] = gpWord(call, -0x7cbc);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187900;
            }
            r[19].ud[0] = 1;
        L187900:
            f[0] = gpWord(call, -0x7cbc);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187928;
            }
            f[0] = gpWord(call, -0x7cb8);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L18792c;
            }
        L187928:
            r[19].ud[0] = 2;
        L18792c:
            f[0] = gpWord(call, -0x7cb8);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L187958;
            }
            f[0] = gpWord(call, -0x7cc4);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L187958;
            }
            r[19].ud[0] = 3;
        L187958:
            r[2].ud[0] = 0x28;
            word(call, call.sp() + 0x2b0) = r[2].uw[0];
            r[3].ud[0] = 0x14;
            word(call, call.sp() + 0x2b4) = r[3].uw[0];
            r[2].ud[0] = 5;
            word(call, call.sp() + 0x2b8) = r[2].uw[0];
            word(call, call.sp() + 0x2bc) = r[3].uw[0];
            r[2].ud[0] = 0xf;
            r[3].ud[0] = sx(call.sp() + 0x2c0);
            word(call, r[3].uw[0]) = r[2].uw[0];
            r[20].ud[0] = sx(word(call, r[3].uw[0]));
            r[4] = r[30];
            f[12] = word(call, call.sp() + 0xf0);
            f[13] = word(call, call.sp() + 0xf4);
            f[14] = word(call, call.sp() + 0xf8);
            if (call.callGuest(8, 0x1a1960, 0x18799c)) // CEditGround::GetParts
                return;
        L18799c:
            word(call, call.sp() + 0xac) = r[2].uw[0];
            r[17] = {};
            goto L187c00;
        L1879ac:
            r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x4);
            }
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(r[2].uw[0] + 0x270);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x2d0);
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = sx(word(call, call.sp() + 0xc0));
            if (call.callGuest(8, 0x1217a0, 0x1879e4)) // sceVu0AddVector
                return;
        L1879e4:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[22].ud[0] = sx(r[2].uw[0] + 0x2b0);
            r[21].ud[0] = sx(word(call, r[22].uw[0]));
            word(call, r[22].uw[0]) = 0;
            word(call, call.sp() + 0xb0) = 0;
            r[23] = {};
            goto L187a64;
        L187a08:
            r[2].ud[0] = sx(r[23].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x1a0);
            r[5].ud[0] = sx(word(call, call.sp() + 0xc0));
            if (call.callGuest(8, 0x121620, 0x187a20)) // sceVu0InnerProduct
                return;
        L187a20:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x187a2c)) // fptosi
                return;
        L187a2c:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L187a60;
            }
            r[2].ud[0] = 1;
            word(call, call.sp() + 0xb0) = r[2].uw[0];
            goto L187a70;
        L187a60:
            r[23].ud[0] = sx(r[23].uw[0] + 0x1);
        L187a64:
            r[2].ud[0] = sd(r[23].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x187a08))
                    return;
                goto L187a08;
            }
        L187a70:
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            if (r[2].ud[0] == 0)
            {
                r[4] = r[30];
                r[5].ud[0] = sx(call.sp() + 0x2e0);
                f[12] = word(call, call.sp() + 0x2d0);
                r[2].ud[0] = sx(call.sp() + 0x2d4);
                f[13] = word(call, r[2].uw[0]);
                r[2].ud[0] = sx(call.sp() + 0x2d8);
                f[14] = word(call, r[2].uw[0]);
                if (call.callGuest(8, 0x1a2c80, 0x187aa0)) // CEditGround::GetPartsBox
                    return;
            L187aa0:
                f[0] = word(call, call.sp() + 0x2e0);
                r[2].ud[0] = 0x43480000;
                f[1] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0x2e0) = f[0];
                r[3].ud[0] = sx(call.sp() + 0x2e8);
                f[0] = word(call, r[3].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[3].uw[0]) = f[0];
                r[2].ud[0] = sx(call.sp() + 0x2f0);
                f[0] = word(call, r[2].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                word(call, r[2].uw[0]) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x2f8);
                f[0] = word(call, r[4].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                word(call, r[4].uw[0]) = f[0];
                f[12] = word(call, call.sp() + 0x2d0);
                f[0] = word(call, call.sp() + 0x2e0);
                {
                    const bool c = bozo::ps2f::le(f[12], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L187bfc;
                }
                f[0] = word(call, r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[12], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L187bfc;
                }
                r[2].ud[0] = sx(call.sp() + 0x2d8);
                f[14] = word(call, r[2].uw[0]);
                f[0] = word(call, r[3].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[14], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L187bfc;
                }
                f[0] = word(call, r[4].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[14], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L187bfc;
                }
                r[4] = r[30];
                r[2].ud[0] = sx(call.sp() + 0x2d4);
                f[13] = word(call, r[2].uw[0]);
                if (call.callGuest(8, 0x1a1960, 0x187b58)) // CEditGround::GetParts
                    return;
            L187b58:
                r[23] = r[2];
                if (r[23].ud[0] == 0)
                {
                    r[4] = r[30];
                    f[12] = word(call, call.sp() + 0x2d0);
                    r[2].ud[0] = sx(call.sp() + 0x2d4);
                    f[13] = word(call, r[2].uw[0]);
                    r[2].ud[0] = sx(call.sp() + 0x2d8);
                    f[14] = word(call, r[2].uw[0]);
                    if (call.callGuest(8, 0x1a16b0, 0x187b84)) // CEditGround::GetAreaCode
                        return;
                L187b84:
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[2].ud[0] = 5;
                        bozo::div(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
                        if (r[2].ud[0] == 0)
                        {
                            call.ctx->pc = 0x187b9c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[21].ud[0] = call.ctx->lo;
                        if (sd(r[21].ud[0]) <= 0)
                        {
                            r[21].ud[0] = 1;
                        }
                        r[20].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                        word(call, r[22].uw[0]) = r[21].uw[0];
                    }
                }
                if (r[23].ud[0] != 0)
                {
                    r[4].ud[0] = sx(word(call, r[23].uw[0] + 0x118));
                    r[2].ud[0] = 1;
                    if (r[4].ud[0] == r[2].ud[0])
                        goto L187bf4;
                    r[2].ud[0] = sx(word(call, call.sp() + 0xac));
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x118));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            if (r[4].ud[0] == r[2].ud[0])
                            {
                            L187bf4:
                                r[20].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                                word(call, r[22].uw[0]) = r[21].uw[0];
                            }
                        }
                    }
                }
            }
        L187bfc:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187c00:
            r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1879ac))
                    return;
                goto L1879ac;
            }
            r[17] = {};
            goto L187c58;
        L187c18:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x2b0);
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[20].uw[0]);
            if (r[20].ud[0] == 0)
            {
                call.ctx->pc = 0x187c48; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[2].ud[0] = call.ctx->lo;
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187c58:
            r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x187c18))
                    return;
                goto L187c18;
            }
            r[17].ud[0] = 1;
            goto L187c90;
        L187c70:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x2b0);
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2ac));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187c90:
            r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x187c70))
                    return;
                goto L187c70;
            }
            r[17] = {};
            goto L187ccc;
        L187ca8:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[3].ud[0] = sx(r[2].uw[0] + 0x2b0);
            r[2].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                word(call, r[3].uw[0]) = r[2].uw[0];
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L187ccc:
            r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x187ca8))
                    return;
                goto L187ca8;
            }
            if (call.callGuest(8, 0x1046f8, 0x187ce0)) // rand
                return;
        L187ce0:
            r[3].ud[0] = 0x64;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[17] = {};
            goto L187d1c;
        L187d00:
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2b0));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L187d1c:
                r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x187d00))
                        return;
                    goto L187d00;
                }
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                }
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[4].ud[0] = sx(call.sp() + 0x300);
                r[5].ud[0] = sx(call.sp() + 0xf0);
                r[6].ud[0] = sx(r[2].uw[0] + 0x270);
                if (call.callGuest(8, 0x1217a0, 0x187d64)) // sceVu0AddVector
                    return;
            L187d64:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x300);
                r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
                f[12] = word(call, r[2].uw[0] + 0x58);
                if (call.callGuest(8, 0x1563a0, 0x187d7c)) // CNPCharacter::SetSeq
                    return;
            L187d7c:
                goto L187d94;
            }
            r[4] = r[16];
            r[5].ud[0] = 0x3c;
            if (call.callGuest(8, 0x156410, 0x187d94)) // CNPCharacter::SetWait
                return;
        }
    L187d94:
        goto out;
    out:
        call.close(0x310, saves);
    }
    DC_RESUMES(0x187710, 0x187750, 0x187768, 0x18779c, 0x1877b4, 0x18783c, 0x187858, 0x187864, 0x1877c4, 0x18799c,
               0x1879e4, 0x187a20, 0x187a2c, 0x187a08, 0x187aa0, 0x187b58, 0x187b84, 0x1879ac, 0x187c18, 0x187c70,
               0x187ca8, 0x187ce0, 0x187d00, 0x187d64, 0x187d7c, 0x187d94);

    // EdGetTime(float): it calls fptosi, EdCheckTime.
    DC_ROUTINE(0x187e60, "EdGetTime__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x187e8c: goto L187e8c;
        case 0x187eac: goto L187eac;
        case 0x187ed4: goto L187ed4;
        case 0x187efc: goto L187efc;
        case 0x187f24: goto L187f24;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp()) = f[20];
        f[20] = f[12];
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x187e8c)) // fptosi
            return;
    L187e8c:
        r[16] = r[2];
        r[2].ud[0] = 0x41380000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x40200000;
        f[14] = r[2].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x187dd0, 0x187eac)) // EdCheckTime
            return;
    L187eac:
        if (r[2].ud[0] != 0)
        {
            r[16] = {};
        }
        r[2].ud[0] = 0x40b00000;
        f[14] = r[2].uw[0];
        r[2].ud[0] = 0x40200000;
        f[13] = r[2].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x187dd0, 0x187ed4)) // EdCheckTime
            return;
    L187ed4:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = 1;
        }
        r[2].ud[0] = 0x40b00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x41080000;
        f[14] = r[2].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x187dd0, 0x187efc)) // EdCheckTime
            return;
    L187efc:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = 2;
        }
        r[2].ud[0] = 0x41080000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x41380000;
        f[14] = r[2].uw[0];
        f[12] = f[20];
        if (call.callGuest(8, 0x187dd0, 0x187f24)) // EdCheckTime
            return;
    L187f24:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = 3;
        }
        r[2] = r[16];
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x187e60, 0x187e8c, 0x187eac, 0x187ed4, 0x187efc, 0x187f24);

    // CDungeonMap::initSubmap(CDataAlloc2<1> *): it calls CWater::SetSize, CDungeonParts::initalize.
    DC_ROUTINE(0x1cc0f0, "initSubmap__11CDungeonMapFP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1cc118: goto L1cc118;
        case 0x1cc140: goto L1cc140;
        case 0x1cc1bc: goto L1cc1bc;
        case 0x1cc1ec: goto L1cc1ec;
        case 0x1cc23c: goto L1cc23c;
        case 0x1cc26c: goto L1cc26c;
        case 0x1cc248: goto L1cc248;
        case 0x1cc288: goto L1cc288;
        case 0x1cc2ec: goto L1cc2ec;
        case 0x1cc338: goto L1cc338;
        case 0x1cc314: goto L1cc314;
        case 0x1cc370: goto L1cc370;
        case 0x1cc3b8: goto L1cc3b8;
        case 0x1cc40c: goto L1cc40c;
        case 0x1cc448: goto L1cc448;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[7] = r[5];
        r[16] = {};
        goto L1cc128;
    L1cc118:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0] + 0x478) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc128:
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc118))
                return;
            goto L1cc118;
        }
        r[16] = {};
        goto L1cc150;
    L1cc140:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0] + 0x46c) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc150:
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc140))
                return;
            goto L1cc140;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x439c) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4398) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4394) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4390) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x438c) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4388) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4384) = 0;
        r[16] = {};
        goto L1cc1d4;
    L1cc1bc:
        r[2].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x49a0) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc1d4:
        r[2].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc1bc))
                return;
            goto L1cc1bc;
        }
        r[16] = {};
        goto L1cc204;
    L1cc1ec:
        r[2].ud[0] = sx(r[16].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x436c) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc204:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4280));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc1ec))
                return;
            goto L1cc1ec;
        }
        DC_FIELD(DngMap, bgModelCount, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(DngMap, dummyModelCount, call.ram, r[17].uw[0]) = 0;
        DC_FIELD(DngMap, dummyDraw, call.ram, r[17].uw[0]) = 0;
        r[4].ud[0] = sx(r[17].uw[0] + 0x90);
        r[5].ud[0] = 0x20;
        r[6] = r[5];
        if (call.callGuest(8, 0x161410, 0x1cc23c)) // CWater::SetSize
            return;
    L1cc23c:
        r[16] = {};
        goto L1cc270;
    L1cc248:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x490);
        if (call.callGuest(8, 0x1c1ba0, 0x1cc26c)) // CDungeonParts::initalize
            return;
    L1cc26c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc270:
        r[3].ud[0] = sd(r[16].ud[0]) < 72 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc248))
                return;
            goto L1cc248;
        }
        r[16] = {};
        goto L1cc2d4;
    L1cc288:
        r[3].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[16].uw[0] << 4);
        r[4].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63b0) = r[3].uw[0];
        r[3].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63a8) = r[3].uw[0];
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x78f0) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x63a4) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc2d4:
        r[3].ud[0] = sd(r[16].ud[0]) < 400 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc288))
                return;
            goto L1cc288;
        }
        r[16] = {};
        goto L1cc2fc;
    L1cc2ec:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0] + 0x8) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc2fc:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc2ec))
                return;
            goto L1cc2ec;
        }
        r[16] = {};
        goto L1cc358;
    L1cc314:
        r[2].ud[0] = 0x1330;
        r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x3df8);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x1cc338))
            return;
    L1cc338:
        r[3].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x303c) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x2ef0) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1cc358:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc314))
                return;
            goto L1cc314;
        }
        r[5] = {};
        goto L1cc3a0;
    L1cc370:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x72a8) = r[4].uw[0];
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x7284) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc3a0:
        r[3].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc370))
                return;
            goto L1cc370;
        }
        r[5] = {};
        goto L1cc3e8;
    L1cc3b8:
        r[3].ud[0] = sx(r[5].uw[0] << 6);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x49a0) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4974) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4970) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc3e8:
        r[3].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc3b8))
                return;
            goto L1cc3b8;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x43a0) = 0;
        r[5] = {};
        goto L1cc424;
    L1cc40c:
        r[3].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x436c) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc424:
        r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc40c))
                return;
            goto L1cc40c;
        }
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4280) = 0;
        r[5] = {};
        goto L1cc468;
    L1cc448:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4264) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1cc468:
        r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1cc448))
                return;
            goto L1cc448;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1cc0f0, 0x1cc118, 0x1cc140, 0x1cc1bc, 0x1cc1ec, 0x1cc23c, 0x1cc26c, 0x1cc248, 0x1cc288, 0x1cc2ec,
               0x1cc338, 0x1cc314, 0x1cc370, 0x1cc3b8, 0x1cc40c, 0x1cc448);

    // MGFlipWaitVSync(int): a leaf (no calls).
    DC_ROUTINE(0x12d6d0, "MGFlipWaitVSync__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        world().mgWaitVSync = r[4].uw[0];
        return;
    }

    // MGSetRenderInfo(float, float, float): it calls sceVu0UnitMatrix, sceVu0CopyMatrix.
    DC_ROUTINE(0x12d6e0, "MGSetRenderInfo__Ffff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x12d810: goto L12d810;
        case 0x12d8ac: goto L12d8ac;
        case 0x12d8bc: goto L12d8bc;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[1] = bozo::fmul(call.ctx, f[13], f[14]);
        r[2].ud[0] = 0xfe0000;
        r[3].ud[0] = r[2].ud[0] | 0xd25f;
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[1] = bozo::fsub(call.ctx, f[14], f[13]);
        f[2] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = r[2].ud[0] | 0xd260;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[13]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fmsub(call.ctx, call.ctx->facc, f[0], f[14]);
        f[0] = f[0] ^ 0x80000000;
        f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).projection = f[12];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).projScaleX = f[12];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).projScaleY = f[12];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).depthScale = f[2];
        r[2].ud[0] = 0x45000000;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screenCenterX = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screenCenterY = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).depthOffset = f[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).nearVecX = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).nearVecY = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).nearDist = f[13];
        f[1] = gpWord(call, -0x7f4c);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).farVecX = f[1];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).farVecY = f[1];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).farDist = f[14];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).nearVec2X = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).nearVec2Y = 0;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).nearVec2Z = 0;
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).nearDist;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).nearVec2W = f[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).farVec2X = f[1];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).farVec2Y = f[1];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).farVec2Z = 0;
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).farDist;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).farVec2W = f[0];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1218a8, 0x12d810)) // sceVu0UnitMatrix
            return;
    L12d810:
        r[1].ud[0] = 0x1c70000;
        f[20] = mgRenderInfo(call.ram).nearDist;
        r[1].ud[0] = 0x1c70000;
        f[1] = mgRenderInfo(call.ram).farDist;
        r[1].ud[0] = 0x1c70000;
        f[21] = mgRenderInfo(call.ram).projScaleX;
        r[2].ud[0] = 0x7ff;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        f[22] = bozo::fdiv(call.ctx, f[0], f[21]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[2] = bozo::fmul(call.ctx, f[0], f[20]);
        f[0] = bozo::fadd(call.ctx, f[22], f[22]);
        f[0] = bozo::fdiv(call.ctx, f[2], f[0]);
        word(call, call.sp() + 0x20) = f[0];
        word(call, call.sp() + 0x34) = f[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[20]);
        f[2] = bozo::fsub(call.ctx, f[1], f[20]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0x48) = f[0];
        f[1] = bozo::fmul(call.ctx, f[1], f[20]);
        r[2].ud[0] = 0xffffffffc0000000ull;
        f[0] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0x58) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        word(call, call.sp() + 0x5c) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75750;
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x121840, 0x12d8ac)) // sceVu0CopyMatrix
            return;
    L12d8ac:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75790;
        if (call.callGuest(8, 0x1218a8, 0x12d8bc)) // sceVu0UnitMatrix
            return;
    L12d8bc:
        r[4].ud[0] = 0x3f800000;
        f[1] = r[4].uw[0];
        f[0] = bozo::fmul(call.ctx, f[21], f[1]);
        f[0] = bozo::fmul(call.ctx, f[22], f[0]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screen00 = f[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screen11 = f[0];
        r[3].ud[0] = 0xfe0000;
        r[3].ud[0] = r[3].ud[0] | 0xd260;
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = f[0] ^ 0x80000000;
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x40000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screen22 = f[0];
        f[0] = gpWord(call, -0x7f48);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screen32 = f[0];
        r[3].ud[0] = 0x45000000;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screen30 = r[3].uw[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screen31 = r[3].uw[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).screen33 = r[4].uw[0];
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x12d6e0, 0x12d810, 0x12d8ac, 0x12d8bc);

    // MGSetProjection(float): it calls MGSetRenderInfo.
    DC_ROUTINE(0x12d960, "MGSetProjection__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12d980: goto L12d980;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1c70000;
        f[13] = mgRenderInfo(call.ram).nearDist;
        r[1].ud[0] = 0x1c70000;
        f[14] = mgRenderInfo(call.ram).farDist;
        if (call.callGuest(8, 0x12d6e0, 0x12d980)) // MGSetRenderInfo
            return;
    L12d980:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12d960, 0x12d980);

    // MGGetProjection(): a leaf (no calls).
    DC_ROUTINE(0x12d990, "MGGetProjection__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projection;
        return;
    }

    // MGSetViewMatrix_sub(float (*)[4], float, float): it calls sceVu0CopyMatrix, sceVu0UnitMatrix, MulMatrix,
    // sceVu0Normalize, atan2f, sqrtf.
    DC_ROUTINE(0x12dd60, "MGSetViewMatrix_sub__FPA4_fff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x12dda0: goto L12dda0;
        case 0x12ddd8: goto L12ddd8;
        case 0x12ddf8: goto L12ddf8;
        case 0x12de04: goto L12de04;
        case 0x12de60: goto L12de60;
        case 0x12de74: goto L12de74;
        case 0x12dee0: goto L12dee0;
        case 0x12def0: goto L12def0;
        case 0x12df10: goto L12df10;
        case 0x12df20: goto L12df20;
        case 0x12df40: goto L12df40;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        f[21] = f[12];
        f[20] = f[13];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c755b0;
        r[5] = r[16];
        if (call.callGuest(8, 0x121840, 0x12dda0)) // sceVu0CopyMatrix
            return;
    L12dda0:
        f[0] = word(call, r[16].uw[0] + 0x30);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeX = f[0];
        f[0] = word(call, r[16].uw[0] + 0x34);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeY = f[0];
        f[0] = word(call, r[16].uw[0] + 0x38);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeZ = f[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeW = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1218a8, 0x12ddd8)) // sceVu0UnitMatrix
            return;
    L12ddd8:
        word(call, call.sp() + 0x60) = f[21];
        word(call, call.sp() + 0x74) = f[20];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75530;
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[16];
        if (call.callGuest(8, 0x1235d0, 0x12ddf8)) // MulMatrix
            return;
    L12ddf8:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1218a8, 0x12de04)) // sceVu0UnitMatrix
            return;
    L12de04:
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleX;
        word(call, call.sp() + 0xb4) = f[0];
        word(call, call.sp() + 0xa0) = f[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthOffset;
        word(call, call.sp() + 0xc8) = f[0];
        word(call, call.sp() + 0xdc) = 0;
        r[2].ud[0] = 0x45000000;
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthScale;
        word(call, call.sp() + 0xd8) = f[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c755f0;
        r[5].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x1c70000;
        r[6].ud[0] = 0x1c75530;
        if (call.callGuest(8, 0x1235d0, 0x12de60)) // MulMatrix
            return;
    L12de60:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75570;
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121840, 0x12de74)) // sceVu0CopyMatrix
            return;
    L12de74:
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).viewMat02;
        f[0] = f[0] ^ 0x80000000;
        word(call, call.sp() + 0xe0) = f[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).viewMat12;
        f[0] = f[0] ^ 0x80000000;
        r[18].ud[0] = sx(call.sp() + 0xe4);
        word(call, r[18].uw[0]) = f[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).viewMat22;
        f[0] = f[0] ^ 0x80000000;
        r[16].ud[0] = sx(call.sp() + 0xe8);
        word(call, r[16].uw[0]) = f[0];
        r[19].ud[0] = sx(call.sp() + 0xec);
        word(call, r[19].uw[0]) = 0;
        f[0] = word(call, call.sp() + 0xe0);
        word(call, call.sp() + 0xf0) = f[0];
        word(call, call.sp() + 0xf4) = 0;
        f[0] = word(call, r[16].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0xf8);
        word(call, r[17].uw[0]) = f[0];
        word(call, call.sp() + 0xfc) = 0;
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x12dee0)) // sceVu0Normalize
            return;
    L12dee0:
        f[12] = word(call, call.sp() + 0xf0);
        f[13] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x11dd40, 0x12def0)) // atan2f
            return;
    L12def0:
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).cameraYaw = f[0];
        f[0] = word(call, call.sp() + 0xe0);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[0]);
        f[0] = word(call, r[16].uw[0]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, 0x11de68, 0x12df10)) // sqrtf
            return;
    L12df10:
        f[12] = word(call, r[18].uw[0]);
        f[13] = f[0];
        if (call.callGuest(8, 0x11dd40, 0x12df20)) // atan2f
            return;
    L12df20:
        f[0] = f[0] ^ 0x80000000;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).cameraPitch = f[0];
        word(call, r[19].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x12df40)) // sceVu0Normalize
            return;
    L12df40:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x12dd60, 0x12dda0, 0x12ddd8, 0x12ddf8, 0x12de04, 0x12de60, 0x12de74, 0x12dee0, 0x12def0, 0x12df10,
               0x12df20, 0x12df40);

    // MGSetViewMatrix(float (*)[4]): it calls MGSetViewMatrix_sub.
    DC_ROUTINE(0x12df70, "MGSetViewMatrix__FPA4_f", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12df8c: goto L12df8c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        f[13] = gpWord(call, -0x7ea4);
        if (call.callGuest(8, 0x12dd60, 0x12df8c)) // MGSetViewMatrix_sub
            return;
    L12df8c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12df70, 0x12df8c);

    // MGSetViewMatrix(float (*)[4], float *): it calls MGSetViewMatrix, sceVu0CopyVector.
    DC_ROUTINE(0x12dfa0, "MGSetViewMatrix__FPA4_fPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12dfb8: goto L12dfb8;
        case 0x12dfcc: goto L12dfcc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (call.callGuest(8, 0x12df70, 0x12dfb8)) // MGSetViewMatrix
            return;
    L12dfb8:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75710;
        r[5] = r[16];
        if (call.callGuest(8, 0x121830, 0x12dfcc)) // sceVu0CopyVector
            return;
    L12dfcc:
        f[0] = word(call, r[16].uw[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeX = f[0];
        f[0] = word(call, r[16].uw[0] + 0x4);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeY = f[0];
        f[0] = word(call, r[16].uw[0] + 0x8);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeZ = f[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).eyeW = 0;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12dfa0, 0x12dfb8, 0x12dfcc);

    // MGSetFogParm(float, float, unsigned char, unsigned char, unsigned char, float, float): a leaf (no calls).
    DC_ROUTINE(0x12e010, "MGSetFogParm__FffUcUcUcff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogMin = f[14];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogMax = f[15];
        f[2] = bozo::fsub(call.ctx, f[14], f[15]);
        f[0] = bozo::fadd(call.ctx, f[13], f[12]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[3] = bozo::fsub(call.ctx, f[13], f[12]);
        f[1] = bozo::fdiv(call.ctx, f[0], f[3]);
        f[0] = bozo::fadd(call.ctx, f[14], f[15]);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x40000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogOffset = f[0];
        f[0] = f[13] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[0], f[12]);
        f[0] = bozo::fmul(call.ctx, f[0], f[2]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[3]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogScale = f[0];
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogR = static_cast<uint8_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogG = static_cast<uint8_t>(r[5].uw[0]);
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).fogB = static_cast<uint8_t>(r[6].uw[0]);
        return;
    }

    // MGSetBGColor(float, float, float, float): a leaf (no calls).
    DC_ROUTINE(0x12e090, "MGSetBGColor__Fffff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e0e4;
        }
        {
            const bool c = bozo::ps2f::lt(f[13], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e0e4;
        }
        {
            const bool c = bozo::ps2f::lt(f[14], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e0e4;
        }
        {
            const bool c = bozo::ps2f::lt(f[15], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e0e4;
        }
        world().mgClearBackFlag = 0;
        goto L12e0ec;
    L12e0e4:
        r[3].ud[0] = 1;
        world().mgClearBackFlag = r[3].uw[0];
    L12e0ec:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e108;
        }
        f[12] = f[0];
    L12e108:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[13], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e124;
        }
        f[13] = f[0];
    L12e124:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[14], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e140;
        }
        f[14] = f[0];
    L12e140:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[15], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e15c;
        }
        f[15] = f[0];
    L12e15c:
        r[3].ud[0] = 0x437f0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e17c;
        }
        f[12] = f[0];
    L12e17c:
        r[3].ud[0] = 0x437f0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[13], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e19c;
        }
        f[13] = f[0];
    L12e19c:
        r[3].ud[0] = 0x437f0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[14], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e1bc;
        }
        f[14] = f[0];
    L12e1bc:
        r[3].ud[0] = 0x437f0000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[15], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e1dc;
        }
        f[15] = f[0];
    L12e1dc:
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).red = f[12];
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).green = f[13];
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).blue = f[14];
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).alpha = f[15];
        return;
    }

    // MGSetBGColor(float *): it calls MGSetBGColor.
    DC_ROUTINE(0x12e210, "MGSetBGColor__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12e230: goto L12e230;
        default: break;
        }
        call.open(0x10, saves);
        f[12] = word(call, r[4].uw[0]);
        f[13] = word(call, r[4].uw[0] + 0x4);
        f[14] = word(call, r[4].uw[0] + 0x8);
        f[15] = word(call, r[4].uw[0] + 0xc);
        if (call.callGuest(8, 0x12e090, 0x12e230)) // MGSetBGColor
            return;
    L12e230:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12e210, 0x12e230);

    // MGGetBGColor(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x12e240, "MGGetBGColor__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12e258: goto L12e258;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c75500;
        if (call.callGuest(8, 0x121830, 0x12e258)) // sceVu0CopyVector
            return;
    L12e258:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12e240, 0x12e258);

    // MGScisioringForce(int): a leaf (no calls).
    DC_ROUTINE(0x12e270, "MGScisioringForce__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).scissorForce = r[4].uw[0];
        return;
    }

    // MGRotTransPers(int *, float *, int): it calls sceVu0ApplyMatrix, fptosi.
    DC_ROUTINE(0x12e290, "MGRotTransPers__FPiPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x12e2d8: goto L12e2d8;
        case 0x12e3bc: goto L12e3bc;
        case 0x12e3d8: goto L12e3d8;
        case 0x12e3e8: goto L12e3e8;
        case 0x12e44c: goto L12e44c;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[3] = r[5];
        r[18] = r[6];
        r[16].ud[0] = 1;
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[2].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c75530;
        r[6] = r[3];
        if (call.callGuest(8, 0x121588, 0x12e2d8)) // sceVu0ApplyMatrix
            return;
    L12e2d8:
        r[17].ud[0] = sx(call.sp() + 0x78);
        f[1] = word(call, r[17].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e304;
        }
        r[16] = {};
        word(call, r[17].uw[0]) = r[2].uw[0];
    L12e304:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[17].uw[0]);
        f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x70);
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        word(call, call.sp() + 0x70) = f[0];
        r[20].ud[0] = sx(call.sp() + 0x74);
        f[0] = word(call, r[20].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        word(call, r[20].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x70);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleX;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x70) = f[0];
        f[1] = word(call, r[20].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleY;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthScale;
        f[0] = bozo::fmul(call.ctx, f[20], f[0]);
        word(call, r[17].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x70);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterX;
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x70) = f[0];
        f[1] = word(call, r[20].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterY;
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[0];
        f[1] = word(call, r[17].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthOffset;
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[2].ud[0] = 0x41800000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x70);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x12e3bc)) // fptosi
            return;
    L12e3bc:
        word(call, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x41800000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[20].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x12e3d8)) // fptosi
            return;
    L12e3d8:
        word(call, r[19].uw[0] + 0x4) = r[2].uw[0];
        f[12] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x12e3e8)) // fptosi
            return;
    L12e3e8:
        word(call, r[19].uw[0] + 0x8) = r[2].uw[0];
        if (r[18].ud[0] != 0)
        {
            r[1].ud[0] = 0x1c70000;
            f[1] = mgRenderInfo(call.ram).fogOffset;
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogScale;
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMin;
            {
                const bool c = bozo::ps2f::le(f[0], f[12]);
                call.leaveCondition(c);
                if (c)
                    goto L12e428;
            }
            f[12] = f[0];
        L12e428:
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMax;
            {
                const bool c = bozo::ps2f::lt(f[0], f[12]);
                call.leaveCondition(c);
                if (!c)
                    goto L12e444;
            }
            f[12] = f[0];
        L12e444:
            if (call.callGuest(8, 0x1110b0, 0x12e44c)) // fptosi
                return;
        L12e44c:
            word(call, r[19].uw[0] + 0xc) = r[2].uw[0];
        }
        f[1] = word(call, call.sp() + 0x70);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e4b0;
        }
        f[2] = word(call, r[20].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e4b0;
        }
        r[2].ud[0] = 0xfff;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e4b0;
        }
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e4b4;
        }
    L12e4b0:
        r[16] = {};
    L12e4b4:
        r[2] = r[16];
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x12e290, 0x12e2d8, 0x12e3bc, 0x12e3d8, 0x12e3e8, 0x12e44c);

    // MGRotTransPers2D(int *, float *, int): it calls sceVu0ApplyMatrix, fptosi.
    DC_ROUTINE(0x12e4e0, "MGRotTransPers2D__FPiPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x12e528: goto L12e528;
        case 0x12e610: goto L12e610;
        case 0x12e620: goto L12e620;
        case 0x12e630: goto L12e630;
        case 0x12e694: goto L12e694;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[3] = r[5];
        r[17] = r[6];
        r[16].ud[0] = 1;
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[2].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c75530;
        r[6] = r[3];
        if (call.callGuest(8, 0x121588, 0x12e528)) // sceVu0ApplyMatrix
            return;
    L12e528:
        r[19].ud[0] = sx(call.sp() + 0x78);
        f[1] = word(call, r[19].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e554;
        }
        r[16] = {};
        word(call, r[19].uw[0]) = r[2].uw[0];
    L12e554:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[19].uw[0]);
        f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x70);
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        word(call, call.sp() + 0x70) = f[0];
        r[20].ud[0] = sx(call.sp() + 0x74);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[20]);
        f[0] = word(call, r[20].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[20].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x70);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleX;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x70) = f[0];
        f[1] = word(call, r[20].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleY;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[0];
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthScale;
        f[0] = bozo::fmul(call.ctx, f[20], f[0]);
        word(call, r[19].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x70);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterX;
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x70) = f[0];
        f[1] = word(call, r[20].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterY;
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[0];
        f[1] = word(call, r[19].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).depthOffset;
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[19].uw[0]) = f[0];
        f[12] = word(call, call.sp() + 0x70);
        if (call.callGuest(8, 0x1110b0, 0x12e610)) // fptosi
            return;
    L12e610:
        word(call, r[18].uw[0]) = r[2].uw[0];
        f[12] = word(call, r[20].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x12e620)) // fptosi
            return;
    L12e620:
        word(call, r[18].uw[0] + 0x4) = r[2].uw[0];
        f[12] = word(call, r[19].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x12e630)) // fptosi
            return;
    L12e630:
        word(call, r[18].uw[0] + 0x8) = r[2].uw[0];
        if (r[17].ud[0] != 0)
        {
            r[1].ud[0] = 0x1c70000;
            f[1] = mgRenderInfo(call.ram).fogOffset;
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogScale;
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMin;
            {
                const bool c = bozo::ps2f::le(f[0], f[12]);
                call.leaveCondition(c);
                if (c)
                    goto L12e670;
            }
            f[12] = f[0];
        L12e670:
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMax;
            {
                const bool c = bozo::ps2f::lt(f[0], f[12]);
                call.leaveCondition(c);
                if (!c)
                    goto L12e68c;
            }
            f[12] = f[0];
        L12e68c:
            if (call.callGuest(8, 0x1110b0, 0x12e694)) // fptosi
                return;
        L12e694:
            word(call, r[18].uw[0] + 0xc) = r[2].uw[0];
        }
        f[1] = word(call, call.sp() + 0x70);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e6f8;
        }
        f[2] = word(call, r[20].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e6f8;
        }
        r[2].ud[0] = 0xfff;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12e6f8;
        }
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12e6fc;
        }
    L12e6f8:
        r[16] = {};
    L12e6fc:
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 0x6c0);
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] - 0x720);
        word(call, r[18].uw[0] + 0x4) = r[2].uw[0];
        r[2] = r[16];
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x12e4e0, 0x12e528, 0x12e610, 0x12e620, 0x12e630, 0x12e694);

    // MGRotTransPers3DSprite(int *, int *, float *, float, float, int): a leaf (no calls).
    DC_ROUTINE(0x12e740, "MGRotTransPers3DSprite__FPiPiPfffi", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x20, saves);
        r[2].ud[0] = 0x3f000000;
        f[2] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[2], f[12]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleX;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp()) = f[0];
        f[1] = bozo::fmul(call.ctx, f[2], f[13]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).projScaleY;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x4) = f[0];
        if (r[7].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[3].ud[0] = 0x1c755f0;
            r[2].ud[0] = sx(call.sp() + 0x0);
            lq(call.ram, r[3].uw[0], &vf[1]);
            lq(call.ram, (0x1c75600), &vf[2]);
            lq(call.ram, (0x1c75610), &vf[3]);
            lq(call.ram, (0x1c75620), &vf[4]);
            lq(call.ram, r[6].uw[0], &vf[5]);
            lq(call.ram, r[2].uw[0], &vf[6]);
            bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[5], 0), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[5], 1), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[5], 2), 15);
            bozo::vu0::madd(call.ctx, vf[10], acc, vf[4], bozo::vu0::bc(vf[5], 3), 15);
            call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[10].u[3]);
            /* vwaitq: Q is ready at once */
            bozo::vu0::mul(call.ctx, vf[10], vf[10], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
            bozo::vu0::mul(call.ctx, vf[6], vf[6], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
            bozo::vu0::move(vf[11], vf[10], 15);
            bozo::vu0::move(vf[12], vf[10], 15);
            bozo::vu0::sub(call.ctx, vf[11], vf[11], vf[6], 12);
            bozo::vu0::add(call.ctx, vf[12], vf[12], vf[6], 12);
            bozo::vu0::sub(call.ctx, vf[20], vf[0], vf[0], 15);
            r[2].ud[0] = 0x4580;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0x4580;
            r[2].ud[0] = r[2].ud[0] << 16;
            std::memcpy(&vf[21], &r[2], 16);
            bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
            bozo::vu0::sub(call.ctx, vf[25], vf[11], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[11], 12);
            bozo::vu0::sub(call.ctx, vf[25], vf[12], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[12], 12);
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
            r[2].ud[0] = r[2].ud[0] & 0xc0;
            bozo::vu0::ftoi(vf[11], vf[11], 12, 4);
            bozo::vu0::ftoi(vf[11], vf[11], 2, 0);
            bozo::vu0::ftoi(vf[12], vf[12], 12, 4);
            bozo::vu0::ftoi(vf[12], vf[12], 2, 0);
            sq(call.ram, r[4].uw[0], &vf[11]);
            sq(call.ram, r[5].uw[0], &vf[12]);
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            r[2].ud[0] = r[2].ud[0] & 0xff;
        }
        else
        {
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x250b60;
            r[3].ud[0] = sx(call.sp() + 0x10);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogOffset;
            word(call, call.sp() + 0x10) = f[0];
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMax;
            word(call, call.sp() + 0x14) = f[0];
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogMin;
            word(call, call.sp() + 0x18) = f[0];
            r[1].ud[0] = 0x1c70000;
            f[0] = mgRenderInfo(call.ram).fogScale;
            word(call, call.sp() + 0x1c) = f[0];
            r[2].ud[0] = 0x1c70000;
            r[7].ud[0] = 0x1c755f0;
            r[2].ud[0] = sx(call.sp() + 0x0);
            lq(call.ram, r[7].uw[0], &vf[1]);
            lq(call.ram, (0x1c75600), &vf[2]);
            lq(call.ram, (0x1c75610), &vf[3]);
            lq(call.ram, (0x1c75620), &vf[4]);
            lq(call.ram, r[6].uw[0], &vf[5]);
            lq(call.ram, r[2].uw[0], &vf[6]);
            lq(call.ram, r[3].uw[0], &vf[7]);
            bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[5], 0), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[5], 1), 15);
            bozo::vu0::madd(call.ctx, acc, acc, vf[3], bozo::vu0::bc(vf[5], 2), 15);
            bozo::vu0::madd(call.ctx, vf[10], acc, vf[4], bozo::vu0::bc(vf[5], 3), 15);
            call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[10].u[3]);
            /* vwaitq: Q is ready at once */
            bozo::vu0::mul(call.ctx, vf[10], vf[10], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
            bozo::vu0::mul(call.ctx, vf[6], vf[6], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 12);
            bozo::vu0::mul(call.ctx, acc, vf[0], bozo::vu0::bc(vf[7], 0), 1);
            bozo::vu0::madd(call.ctx, vf[31], acc, vf[7], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 1);
            bozo::vu0::mini(vf[31], vf[31], bozo::vu0::bc(vf[7], 1), 1);
            bozo::vu0::max(vf[31], vf[31], bozo::vu0::bc(vf[7], 2), 1);
            bozo::vu0::move(vf[11], vf[10], 15);
            bozo::vu0::move(vf[12], vf[10], 15);
            bozo::vu0::sub(call.ctx, vf[11], vf[11], vf[6], 12);
            bozo::vu0::add(call.ctx, vf[12], vf[12], vf[6], 12);
            bozo::vu0::sub(call.ctx, vf[20], vf[0], vf[0], 15);
            r[2].ud[0] = 0x4580;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] << 16;
            r[2].ud[0] = r[2].ud[0] | 0x4580;
            r[2].ud[0] = r[2].ud[0] << 16;
            std::memcpy(&vf[21], &r[2], 16);
            bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
            bozo::vu0::sub(call.ctx, vf[25], vf[11], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[11], 12);
            bozo::vu0::sub(call.ctx, vf[25], vf[12], vf[20], 13);
            bozo::vu0::sub(call.ctx, vf[25], vf[21], vf[12], 12);
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
            r[2].ud[0] = r[2].ud[0] & 0xc0;
            bozo::vu0::ftoi(vf[11], vf[11], 12, 4);
            bozo::vu0::ftoi(vf[11], vf[11], 2, 0);
            bozo::vu0::ftoi(vf[11], vf[31], 1, 0);
            bozo::vu0::ftoi(vf[12], vf[12], 12, 4);
            bozo::vu0::ftoi(vf[12], vf[12], 2, 0);
            bozo::vu0::ftoi(vf[12], vf[31], 1, 0);
            sq(call.ram, r[4].uw[0], &vf[11]);
            sq(call.ram, r[5].uw[0], &vf[12]);
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            r[2].ud[0] = r[2].ud[0] & 0xff;
        }
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto L12e984;
        }
    L12e984:
        goto out;
    out:
        call.close(0x20, saves);
    }

    // MGCalcColor(float *, float *): a leaf (no calls).
    DC_ROUTINE(0x12e990, "MGCalcColor__FPfPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x437f0000;
        word(call, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x1c70000;
        r[7].ud[0] = 0x1c75630;
        r[3].ud[0] = 0x1c70000;
        r[6].ud[0] = 0x1c75670;
        r[3].ud[0] = 0x1c70000;
        r[3].ud[0] = 0x1c756b0;
        lq(call.ram, r[4].uw[0], &vf[20]);
        lq(call.ram, r[5].uw[0], &vf[10]);
        lq(call.ram, r[7].uw[0], &vf[1]);
        lq(call.ram, (0x1c75640), &vf[2]);
        lq(call.ram, (0x1c75650), &vf[3]);
        lq(call.ram, r[6].uw[0], &vf[5]);
        lq(call.ram, (0x1c75680), &vf[6]);
        lq(call.ram, (0x1c75690), &vf[7]);
        lq(call.ram, (0x1c756a0), &vf[8]);
        lq(call.ram, r[3].uw[0], &vf[9]);
        bozo::vu0::mul(call.ctx, acc, vf[1], bozo::vu0::bc(vf[10], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[2], bozo::vu0::bc(vf[10], 1), 15);
        bozo::vu0::madd(call.ctx, vf[11], acc, vf[3], bozo::vu0::bc(vf[10], 2), 15);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::max(vf[12], vf[11], bozo::vu0::bc(vf[0], 0), 15);
        /* vnop */
        /* vnop */
        bozo::vu0::mul(call.ctx, acc, vf[9], bozo::vu0::bc(vf[0], 3), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[12], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[12], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[12], 2), 15);
        bozo::vu0::madd(call.ctx, vf[13], acc, vf[8], bozo::vu0::bc(vf[12], 3), 15);
        /* vnop */
        /* vnop */
        /* vnop */
        bozo::vu0::mini(vf[14], vf[13], bozo::vu0::bc(vf[20], 0), 15);
        /* vnop */
        /* vnop */
        /* vnop */
        sq(call.ram, r[4].uw[0], &vf[14]);
        return;
    }

    // MGClipBox(CBoxVu0 *): it calls MGClipVertex.
    DC_ROUTINE(0x12ec80, "MGClipBox__FP7CBoxVu0", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12ed1c: goto L12ed1c;
        case 0x12ecac: goto L12ecac;
        default: break;
        }
        call.open(0xc0, saves);
        r[2].ud[0] = sx(r[4].uw[0] + 0x10);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        word(call, call.sp() + 0xb4) = r[4].uw[0];
        r[17].ud[0] = 0x3f;
        r[16] = {};
        goto L12ed4c;
    L12ecac:
        r[2].ud[0] = 0x3f800000;
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x3c) = r[2].uw[0];
        r[2].ud[0] = r[16].ud[0] & 0x1;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
        f[0] = word(call, r[2].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x30);
        word(call, r[4].uw[0]) = f[0];
        r[2].ud[0] = r[16].ud[0] & 0x2;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
        f[0] = word(call, r[2].uw[0] + 0x4);
        word(call, r[3].uw[0] + 0x34) = f[0];
        r[2].ud[0] = r[16].ud[0] & 0x4;
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
        f[0] = word(call, r[2].uw[0] + 0x8);
        word(call, r[3].uw[0] + 0x38) = f[0];
        if (call.callGuest(8, 0x12ea40, 0x12ed1c)) // MGClipVertex
            return;
    L12ed1c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = r[17].ud[0] & r[2].ud[0];
            if (r[17].ud[0] == 0)
            {
                r[2] = {};
                goto L12ed5c;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L12ed4c:
            r[2].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x12ecac))
                    return;
                goto L12ecac;
            }
            r[2].ud[0] = 1;
        }
    L12ed5c:
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x12ec80, 0x12ed1c, 0x12ecac);

    // CopyCMapParts(CMapParts *, CMapParts *, CDataAlloc2<1> *): it calls CopyFrameVu1, CObjectFrame::SetFrame,
    // CMapObject::GetCollisionFrame, CopyFrame, CFrame::SetPosition, CFrame::SetRotation.
    DC_ROUTINE(0x1837a0, "CopyCMapParts__FP9CMapPartsP9CMapPartsP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1837e8: goto L1837e8;
        case 0x1837fc: goto L1837fc;
        case 0x1837d0: goto L1837d0;
        case 0x183818: goto L183818;
        case 0x183828: goto L183828;
        case 0x18383c: goto L18383c;
        case 0x183850: goto L183850;
        case 0x183880: goto L183880;
        case 0x183898: goto L183898;
        case 0x1838ac: goto L1838ac;
        case 0x1838c0: goto L1838c0;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = {};
        goto L183800;
    L1837d0:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
        r[5] = r[17];
        if (call.callGuest(8, 0x127610, 0x1837e8)) // CopyFrameVu1
            return;
    L1837e8:
        r[4] = r[19];
        r[5] = r[2];
        r[6] = r[16];
        if (call.callGuest(8, 0x1570c0, 0x1837fc)) // CObjectFrame::SetFrame
            return;
    L1837fc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L183800:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1837d0))
                return;
            goto L1837d0;
        }
        r[4] = r[18];
        if (call.callGuest(8, 0x1574f0, 0x183818)) // CMapObject::GetCollisionFrame
            return;
    L183818:
        r[4] = r[2];
        r[5] = r[17];
        if (call.callGuest(8, 0x127700, 0x183828)) // CopyFrame
            return;
    L183828:
        DC_FIELD(CMapParts, collisionFrame, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CMapParts, extraModelA, call.ram, r[18].uw[0]));
        r[5] = r[17];
        if (call.callGuest(8, 0x127610, 0x18383c)) // CopyFrameVu1
            return;
    L18383c:
        DC_FIELD(CMapParts, extraModelA, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CMapParts, extraModelB, call.ram, r[18].uw[0]));
        r[5] = r[17];
        if (call.callGuest(8, 0x127610, 0x183850)) // CopyFrameVu1
            return;
    L183850:
        DC_FIELD(CMapParts, extraModelB, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[18].uw[0]));
        if (r[4].ud[0] == 0)
        {
            r[4] = {};
        }
        else
        {
            f[12] = DC_FIELD(CMapParts, positionX, call.ram, r[18].uw[0]);
            f[13] = DC_FIELD(CMapParts, positionY, call.ram, r[18].uw[0]);
            f[14] = DC_FIELD(CMapParts, positionZ, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x127e80, 0x183880)) // CFrame::SetPosition
                return;
        L183880:
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[18].uw[0]));
            f[12] = DC_FIELD(CMapParts, rotationX, call.ram, r[18].uw[0]);
            f[13] = DC_FIELD(CMapParts, rotationY, call.ram, r[18].uw[0]);
            f[14] = DC_FIELD(CMapParts, rotationZ, call.ram, r[18].uw[0]);
            if (call.callGuest(8, 0x128dc0, 0x183898)) // CFrame::SetRotation
                return;
        L183898:
            r[4].ud[0] = sx(DC_FIELD(CMapParts, collisionFrame2, call.ram, r[18].uw[0]));
        }
        r[5] = r[17];
        if (call.callGuest(8, 0x127700, 0x1838ac)) // CopyFrame
            return;
    L1838ac:
        DC_FIELD(CMapParts, collisionFrame2, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CMapParts, subFrame, call.ram, r[18].uw[0]));
        r[5] = r[17];
        if (call.callGuest(8, 0x127610, 0x1838c0)) // CopyFrameVu1
            return;
    L1838c0:
        DC_FIELD(CMapParts, subFrame, call.ram, r[19].uw[0]) = r[2].uw[0];
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1837a0, 0x1837e8, 0x1837fc, 0x1837d0, 0x183818, 0x183828, 0x18383c, 0x183850, 0x183880, 0x183898,
               0x1838ac, 0x1838c0);

    // C3DSprite::C3DSprite(): it calls C3DSprite::Initialize.
    DC_ROUTINE(0x183760, "__ct__9C3DSpriteFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x183788: goto L183788;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(C3DSprite, texRectH, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(C3DSprite, texRectW, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(C3DSprite, texRectY, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(C3DSprite, texRectX, call.ram, r[4].uw[0]) = 0;
        if (call.callGuest(8, 0x163e90, 0x183788)) // C3DSprite::Initialize
            return;
    L183788:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x183760, 0x183788);

    // WaitVSync(int): it calls MGGetVSyncCount.
    DC_ROUTINE(0x12d070, "WaitVSync__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12d088: goto L12d088;
        case 0x12d094: goto L12d094;
        case 0x12d0c0: goto L12d0c0;
        case 0x12d080: goto L12d080;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
    L12d080:
        if (call.callGuest(8, 0x12c210, 0x12d088)) // MGGetVSyncCount
            return;
    L12d088:
        r[4] = {};
        goto L12d0a0;
    L12d094:
        r[4].ud[0] = sx(0 - r[4].uw[0]);
        r[4].ud[0] = sx(0 - r[4].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L12d0a0:
        r[3].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x12d094))
                return;
            goto L12d094;
        }
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[3] = {};
            goto L12d0cc;
        L12d0c0:
            r[3].ud[0] = sx(0 - r[3].uw[0]);
            r[3].ud[0] = sx(0 - r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L12d0cc:
            r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x12d0c0))
                    return;
                goto L12d0c0;
            }
            if (call.checkpoint(32, 0x12d080))
                return;
            goto L12d080;
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12d070, 0x12d088, 0x12d094, 0x12d0c0, 0x12d080);
    DC_REPLACED(0x12d070);

    // MGEndFrame(): it calls fptodp, sceVif1PkEnd, sceVif1PkTerminate, sceGsSyncPath, printf, Exit,
    // CDataAlloc2_1_::Alloc, FlushCache and others.
    DC_ROUTINE(0x12d100, "MGEndFrame__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12d1c8: goto L12d1c8;
        case 0x12d1ec: goto L12d1ec;
        case 0x12d1f8: goto L12d1f8;
        case 0x12d208: goto L12d208;
        case 0x12d220: goto L12d220;
        case 0x12d23c: goto L12d23c;
        case 0x12d25c: goto L12d25c;
        case 0x12d268: goto L12d268;
        case 0x12d330: goto L12d330;
        case 0x12d340: goto L12d340;
        case 0x12d39c: goto L12d39c;
        case 0x12d3a8: goto L12d3a8;
        case 0x12d3bc: goto L12d3bc;
        case 0x12d3cc: goto L12d3cc;
        case 0x12d3e4: goto L12d3e4;
        case 0x12d274: goto L12d274;
        case 0x12d494: goto L12d494;
        case 0x12d4ec: goto L12d4ec;
        case 0x12d568: goto L12d568;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().frameCountInit)));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            world().frameCount = r[2].uw[0];
            reinterpret_cast<uint8_t &>(world().frameCountInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().oldVCountInit)));
        if (r[2].ud[0] == 0)
        {
            world().oldVCount = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().oldVCountInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(world().frameCount);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x10000000;
            r[3].ud[0] = 0;
            r[2].ud[0] = sx(world().hCount);
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            if (sd(r[2].ud[0]) >= 0)
            {
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
            }
            else
            {
                r[3].ud[0] = sx(r[2].uw[0] >> 1);
                r[2].ud[0] = r[2].ud[0] & 0x1;
                r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fadd(call.ctx, f[1], f[1]);
            }
            r[2].ud[0] = 0x43830000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x111240, 0x12d1c8)) // fptodp
                return;
        L12d1c8:
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e48;
            r[5] = r[2];
        }
        r[5] = {};
        goto L12d268;
        if (call.callGuest(8, 0x120de0, 0x12d1ec)) // sceVif1PkEnd
            return;
    L12d1ec:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x12d1f8)) // sceVif1PkTerminate
            return;
    L12d1f8:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12d208)) // sceGsSyncPath
            return;
    L12d208:
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e58;
            if (call.callGuest(8, 0x104698, 0x12d220)) // printf
                return;
        L12d220:
            r[3].ud[0] = sx(gpWord(call, -0x742c));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e60;
            r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            r[6].ud[0] = sx(word(call, r[3].uw[0]));
            if (call.callGuest(8, 0x104698, 0x12d23c)) // printf
                return;
        L12d23c:
            r[2].ud[0] = sx(gpWord(call, -0x7464));
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
            r[5].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e78;
            if (call.callGuest(8, 0x104698, 0x12d25c)) // printf
                return;
        L12d25c:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x113f40, 0x12d268)) // Exit
                return;
        }
    L12d268:
        // the port's native site (its visibility query batch, dc_native.patches)
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x12d268))
            r[16] = bozo::mmi::paddub(r[0], r[0]); // (zero)
        goto L12d438;
    L12d274:
        r[18].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c751c0;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c751c4;
            r[20].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[3].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 637 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto L12d2d4;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c751cc;
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            goto L12d428;
        L12d2d4:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c751c8;
            r[19].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[3].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 445 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto L12d318;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c751cc;
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
            goto L12d428;
        L12d318:
            r[2].ud[0] = sx(world().workBuffer);
            DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(world().workBuffer);
            r[5].ud[0] = 0x800;
            if (call.callGuest(8, 0x1278a0, 0x12d330)) // CDataAlloc2_1_::Alloc
                return;
        L12d330:
            r[17] = r[2];
            r[4] = {};
            if (call.callGuest(8, 0x1145a0, 0x12d340)) // FlushCache
                return;
        L12d340:
            r[2].ud[0] = half(call, call.gpRelative(-0x7410));
            r[2].ud[0] = r[2].ud[0] & 0x1ff;
            r[2].ud[0] = sx(r[2].uw[0] << 11);
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[5].ud[0] = r[2].ud[0] << 48;
            r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
            r[2].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] - 0x4);
            r[8].ud[0] = r[2].ud[0] << 48;
            r[8].ud[0] = static_cast<uint64_t>(sd(r[8].ud[0]) >> 48);
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(r[2].uw[0] - 0x4);
            r[9].ud[0] = r[2].ud[0] << 48;
            r[9].ud[0] = static_cast<uint64_t>(sd(r[9].ud[0]) >> 48);
            r[2].ud[0] = 0x1c80000;
            r[4].ud[0] = 0x1c7a7c0;
            r[6].ud[0] = 0xa;
            r[7].ud[0] = 0x30;
            r[10].ud[0] = 8;
            r[11] = r[10];
            if (call.callGuest(8, 0x113498, 0x12d39c)) // sceGsSetDefStoreImage
                return;
        L12d39c:
            r[4] = {};
            if (call.callGuest(8, 0x1145a0, 0x12d3a8)) // FlushCache
                return;
        L12d3a8:
            r[2].ud[0] = 0x1c80000;
            r[4].ud[0] = 0x1c7a7c0;
            r[5] = r[17];
            if (call.callGuest(8, 0x113758, 0x12d3bc)) // sceGsExecStoreImage
                return;
        L12d3bc:
            r[4] = {};
            r[5] = {};
            if (call.callGuest(8, 0x112f98, 0x12d3cc)) // sceGsSyncPath
                return;
        L12d3cc:
            r[3].ud[0] = sx(word(call, r[17].uw[0]));
            r[3].ud[0] = r[3].ud[0] << 40;
            r[3].ud[0] = r[3].ud[0] >> 40;
            r[4] = {};
            goto L12d40c;
        L12d3e4:
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = r[2].ud[0] << 40;
            r[2].ud[0] = r[2].ud[0] >> 40;
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3] = r[2];
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L12d40c:
            r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x12d3e4))
                    return;
                goto L12d3e4;
            }
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c751cc;
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            word(call, r[2].uw[0]) = r[3].uw[0];
        }
    L12d428:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x12d274))
                return;
            goto L12d274;
        }
    L12d438:
        r[5].ud[0] = sx(gpWord(call, -0x7438));
        r[4].ud[0] = 0;
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[1].ud[0] = 0x10000000;
        r[16].ud[0] = 0;
        gpWord(call, -0x73ec) = 0;
        r[2].ud[0] = world().oldVCount;
        r[3].ud[0] = sx(world().vcount);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 1;
            gpWord(call, -0x73ec) = r[2].uw[0];
        }
        r[2].ud[0] = sx(world().mgWaitVSync);
        if (r[2].ud[0] != 0)
        {
            world().oldVCount = r[3].ud[0];
        }
        r[4].ud[0] = sx(static_cast<uint32_t>(world().oldVCount)); // lw: its low word
        if (call.callGuest(8, 0x12d070, 0x12d494)) // WaitVSync
            return;
    L12d494:
        r[2].ud[0] = sx(world().vcount);
        world().oldVCount = r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().captureInit)));
        if (r[2].ud[0] == 0)
        {
            world().capture = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().captureInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().captureStartInit)));
        if (r[2].ud[0] == 0)
        {
            world().captureStart = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().captureStartInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(world().capture);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(gpWord(call, -0x7428));
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x12c800, 0x12d4ec)) // StoreImage
                    return;
            L12d4ec:
                world().capture = 0;
            }
        }
        r[2].ud[0] = sx(world().frameCount);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x10000000;
            r[2].ud[0] = 0;
            r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
            if (sd(r[2].ud[0]) >= 0)
            {
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
            }
            else
            {
                r[3].ud[0] = sx(r[2].uw[0] >> 1);
                r[2].ud[0] = r[2].ud[0] & 0x1;
                r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fadd(call.ctx, f[1], f[1]);
            }
            r[2].ud[0] = 0x43830000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x111240, 0x12d568)) // fptodp
                return;
        L12d568:
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298e88;
            r[5] = r[2];
        }
        r[2].ud[0] = sx(world().frameCount);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        world().frameCount = r[2].uw[0];
        r[2].ud[0] = sx(world().frameCount);
        r[1].ud[0] = sd(r[2].ud[0]) < 61 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            world().frameCount = 0;
        }
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75420;
        }
        else
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75330;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7428))));
        r[2].ud[0] = sx(gpWord(call, -0x73ec));
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[7].ud[0] = r[2].ud[0] << 48;
        r[7].ud[0] = static_cast<uint64_t>(sd(r[7].ud[0]) >> 48);
        r[5].ud[0] = 0x800;
        r[6] = r[5];
        r[4] = {};
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c752d0;
        r[5].ud[0] = sx(gpWord(call, -0x7440));
        r[4].ud[0] = sx(world().dmaCh2);
        r[5] = {};
        r[6] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(reinterpret_cast<uint8_t &>(world().captureFrameInit)));
        if (r[2].ud[0] == 0)
        {
            world().captureFrame = 0;
            r[2].ud[0] = 1;
            reinterpret_cast<uint8_t &>(world().captureFrameInit) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(world().captureFrame);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        world().captureFrame = r[2].uw[0];
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(gpWord(call, -0x7438));
        r[4].ud[0] = 0;
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = {};
        r[4].ud[0] = sx(gpWord(call, -0x7438));
        r[5].ud[0] = 0;
        r[3].ud[0] = sx(gpWord(call, -0x7440));
        r[3].ud[0] = 0 < r[3].ud[0] ? 1 : 0;
        r[3].ud[0] = r[3].ud[0] ^ 0x1;
        r[3].ud[0] = r[3].ud[0] & 0xff;
        gpWord(call, -0x7440) = r[3].uw[0];
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x12d100, 0x12d1c8, 0x12d1ec, 0x12d1f8, 0x12d208, 0x12d220, 0x12d23c, 0x12d25c, 0x12d268, 0x12d330,
               0x12d340, 0x12d39c, 0x12d3a8, 0x12d3bc, 0x12d3cc, 0x12d3e4, 0x12d274, 0x12d494, 0x12d4ec, 0x12d568);
    DC_WAITS(0x12d100); // WaitVSync: the vblank's time, not its own

    // MGSetWindowRect(): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12d9a0, "MGSetWindowRect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12da5c: goto L12da5c;
        case 0x12da70: goto L12da70;
        case 0x12da80: goto L12da80;
        case 0x12da98: goto L12da98;
        case 0x12dab0: goto L12dab0;
        case 0x12dabc: goto L12dabc;
        case 0x12dac8: goto L12dac8;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).x = 0;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).y = 0;
        r[2].ud[0] = 0x280;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).width = r[2].uw[0];
        r[2].ud[0] = 0xe0;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).height = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(mgWindowRect(call.ram).x);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
        r[2].ud[0] = half(call, call.sp() + 0x28);
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[5].ud[0] = sx(0xfffff800);
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x28) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[2].ud[0] = sx(mgWindowRect(call.ram).width);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = half(call, call.sp() + 0x2a);
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x2a) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(mgWindowRect(call.ram).y);
        r[2].ud[0] = half(call, call.sp() + 0x2c);
        r[3].ud[0] = r[4].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x2c) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[2].ud[0] = sx(mgWindowRect(call.ram).height);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = half(call, call.sp() + 0x2e);
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x2e) = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12e280, 0x12da5c)) // GetVif1Packet
            return;
    L12da5c:
        r[16] = r[2];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12da70)) // sceVif1PkCnt
            return;
    L12da70:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12da80)) // sceVif1PkOpenDirectCode
            return;
    L12da80:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12da98)) // sceVif1PkOpenGifTag
            return;
    L12da98:
        r[2].ud[0] = sx(call.sp() + 0x28);
        r[4] = r[16];
        r[5].ud[0] = 0x40;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12dab0)) // sceVif1PkAddGsAD
            return;
    L12dab0:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12dabc)) // sceVif1PkCloseGifTag
            return;
    L12dabc:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12dac8)) // sceVif1PkCloseDirectCode
            return;
    L12dac8:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12d9a0, 0x12da5c, 0x12da70, 0x12da80, 0x12da98, 0x12dab0, 0x12dabc, 0x12dac8);
    DC_REPLACED(0x12d9a0);

    // MGSetWindowRect(CRect<i>): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12dae0, "MGSetWindowRect__F8CRect<i>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12db9c: goto L12db9c;
        case 0x12dbb0: goto L12dbb0;
        case 0x12dbc0: goto L12dbc0;
        case 0x12dbd8: goto L12dbd8;
        case 0x12dbf0: goto L12dbf0;
        case 0x12dbfc: goto L12dbfc;
        case 0x12dc08: goto L12dc08;
        default: break;
        }
        call.open(0x50, saves);
        r[5].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[4].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[3].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1c70000;
        r[3].ud[0] = 0x1c75510;
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(mgWindowRect(call.ram).x);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
        r[2].ud[0] = half(call, call.sp() + 0x48);
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[5].ud[0] = sx(0xfffff800);
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x48) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[2].ud[0] = sx(mgWindowRect(call.ram).width);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = half(call, call.sp() + 0x4a);
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x4a) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(mgWindowRect(call.ram).y);
        r[2].ud[0] = half(call, call.sp() + 0x4c);
        r[3].ud[0] = r[4].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x4c) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[2].ud[0] = sx(mgWindowRect(call.ram).height);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = half(call, call.sp() + 0x4e);
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        half(call, call.sp() + 0x4e) = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12e280, 0x12db9c)) // GetVif1Packet
            return;
    L12db9c:
        r[16] = r[2];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12dbb0)) // sceVif1PkCnt
            return;
    L12dbb0:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12dbc0)) // sceVif1PkOpenDirectCode
            return;
    L12dbc0:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12dbd8)) // sceVif1PkOpenGifTag
            return;
    L12dbd8:
        r[2].ud[0] = sx(call.sp() + 0x48);
        r[4] = r[16];
        r[5].ud[0] = 0x40;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12dbf0)) // sceVif1PkAddGsAD
            return;
    L12dbf0:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12dbfc)) // sceVif1PkCloseGifTag
            return;
    L12dbfc:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12dc08)) // sceVif1PkCloseDirectCode
            return;
    L12dc08:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x12dae0, 0x12db9c, 0x12dbb0, 0x12dbc0, 0x12dbd8, 0x12dbf0, 0x12dbfc, 0x12dc08);
    DC_REPLACED(0x12dae0);

    // GetVif1Packet(): a leaf (no calls).
    DC_ROUTINE(0x12e280, "GetVif1Packet__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0;
        return;
    }
    DC_REPLACED(0x12e280);

    // MGClipVertex(float *): it calls sceVu0ApplyMatrix.
    DC_ROUTINE(0x12ea40, "MGClipVertex__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12ea68: goto L12ea68;
        default: break;
        }
        call.open(0x30, saves);
        r[6] = r[4];
        r[16] = {};
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c755f0;
        if (call.callGuest(8, 0x121588, 0x12ea68)) // sceVu0ApplyMatrix
            return;
    L12ea68:
        f[1] = 0;
        r[3].ud[0] = sx(call.sp() + 0x2c);
        f[0] = word(call, r[3].uw[0]);
        {
            const bool c = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12ea8c;
        }
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0]) = r[2].uw[0];
    L12ea8c:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x20);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x20) = f[0];
        r[2].ud[0] = sx(call.sp() + 0x24);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[2].uw[0]) = f[0];
        f[1] = word(call, r[3].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).nearDist;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12ead8;
        }
        r[16].ud[0] = r[16].ud[0] | 0x20;
    L12ead8:
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).farDist;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12eaf4;
        }
        r[16].ud[0] = r[16].ud[0] | 0x10;
    L12eaf4:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12ebbc;
        }
        f[1] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterY;
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42e00000;
        f[0] = r[2].uw[0];
        f[0] = f[0] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12eb40;
        }
        r[16].ud[0] = r[16].ud[0] | 0x8;
    L12eb40:
        r[2].ud[0] = 0x42e00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12eb60;
        }
        r[16].ud[0] = r[16].ud[0] | 0x4;
    L12eb60:
        f[1] = word(call, call.sp() + 0x20);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterX;
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x43a00000;
        f[0] = r[2].uw[0];
        f[0] = f[0] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12eb94;
        }
        r[16].ud[0] = r[16].ud[0] | 0x2;
    L12eb94:
        r[2].ud[0] = 0x43a00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12ec64;
        }
        r[16].ud[0] = r[16].ud[0] | 0x1;
        goto L12ec64;
    L12ebbc:
        f[1] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterY;
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42e00000;
        f[0] = r[2].uw[0];
        f[0] = f[0] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12ebf0;
        }
        r[16].ud[0] = r[16].ud[0] | 0x8;
    L12ebf0:
        r[2].ud[0] = 0x42e00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12ec10;
        }
        r[16].ud[0] = r[16].ud[0] | 0x4;
    L12ec10:
        f[1] = word(call, call.sp() + 0x20);
        r[1].ud[0] = 0x1c70000;
        f[0] = mgRenderInfo(call.ram).screenCenterX;
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x43a00000;
        f[0] = r[2].uw[0];
        f[0] = f[0] ^ 0x80000000;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12ec44;
        }
        r[16].ud[0] = r[16].ud[0] | 0x2;
    L12ec44:
        r[2].ud[0] = 0x43a00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12ec64;
        }
        r[16].ud[0] = r[16].ud[0] | 0x1;
    L12ec64:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12ea40, 0x12ea68);
    DC_REPLACED(0x12ea40);

    // MGDraw(CFrame *): it calls sceVif1PkTerminate, sceVif1PkReserve.
    DC_ROUTINE(0x12ed80, "MGDraw__FP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12eda4: goto L12eda4;
        case 0x12edc8: goto L12edc8;
        case 0x12edd8: goto L12edd8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120c28, 0x12eda4)) // sceVif1PkTerminate
                return;
        L12eda4:
            r[2].ud[0] = sx(gpWord(call, -0x742c));
            r[4] = r[16];
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x1c70000;
            r[6].ud[0] = 0x1c75520;
            r[25].ud[0] = sx(DC_FIELD(CFrame, vtable, call.ram, r[16].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
            if (call.callGuest(8, r[25].uw[0], 0x12edc8))
                return;
        L12edc8:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = r[2];
            if (call.callGuest(8, 0x120f78, 0x12edd8)) // sceVif1PkReserve
                return;
        }
    L12edd8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12ed80, 0x12eda4, 0x12edc8, 0x12edd8);
    DC_REPLACED(0x12ed80);

    // MGSetGsTEST(sceGsTest *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12edf0, "MGSetGsTEST__FP9sceGsTest", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12ee0c: goto L12ee0c;
        case 0x12ee20: goto L12ee20;
        case 0x12ee30: goto L12ee30;
        case 0x12ee48: goto L12ee48;
        case 0x12ee64: goto L12ee64;
        case 0x12ee84: goto L12ee84;
        case 0x12ee90: goto L12ee90;
        case 0x12ee9c: goto L12ee9c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x12e280, 0x12ee0c)) // GetVif1Packet
            return;
    L12ee0c:
        r[16] = r[2];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12ee20)) // sceVif1PkCnt
            return;
    L12ee20:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12ee30)) // sceVif1PkOpenDirectCode
            return;
    L12ee30:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12ee48)) // sceVif1PkOpenGifTag
            return;
    L12ee48:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = DC_FIELD(GsTestReg, value, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12ee64)) // sceVif1PkAddGsAD
                return;
        L12ee64:
        }
        else
        {
            r[2].ud[0] = sx(call.gpRelative(-0x7418));
            r[4] = r[16];
            r[5].ud[0] = 0x47;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12ee84)) // sceVif1PkAddGsAD
                return;
        }
    L12ee84:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12ee90)) // sceVif1PkCloseGifTag
            return;
    L12ee90:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12ee9c)) // sceVif1PkCloseDirectCode
            return;
    L12ee9c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12edf0, 0x12ee0c, 0x12ee20, 0x12ee30, 0x12ee48, 0x12ee64, 0x12ee84, 0x12ee90, 0x12ee9c);
    DC_REPLACED(0x12edf0);

    // MGSetGsZBUF(sceGsZbuf *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12eec0, "MGSetGsZBUF__FP9sceGsZbuf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12eedc: goto L12eedc;
        case 0x12eef0: goto L12eef0;
        case 0x12ef00: goto L12ef00;
        case 0x12ef18: goto L12ef18;
        case 0x12ef34: goto L12ef34;
        case 0x12ef54: goto L12ef54;
        case 0x12ef60: goto L12ef60;
        case 0x12ef6c: goto L12ef6c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x12e280, 0x12eedc)) // GetVif1Packet
            return;
    L12eedc:
        r[16] = r[2];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12eef0)) // sceVif1PkCnt
            return;
    L12eef0:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12ef00)) // sceVif1PkOpenDirectCode
            return;
    L12ef00:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12ef18)) // sceVif1PkOpenGifTag
            return;
    L12ef18:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = DC_FIELD(GsZbufReg, value, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12ef34)) // sceVif1PkAddGsAD
                return;
        L12ef34:
        }
        else
        {
            r[2].ud[0] = sx(call.gpRelative(-0x7410));
            r[4] = r[16];
            r[5].ud[0] = 0x4e;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12ef54)) // sceVif1PkAddGsAD
                return;
        }
    L12ef54:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12ef60)) // sceVif1PkCloseGifTag
            return;
    L12ef60:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12ef6c)) // sceVif1PkCloseDirectCode
            return;
    L12ef6c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12eec0, 0x12eedc, 0x12eef0, 0x12ef00, 0x12ef18, 0x12ef34, 0x12ef54, 0x12ef60, 0x12ef6c);
    DC_REPLACED(0x12eec0);

    // MGSetGsALPHA(sceGsAlpha *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12ef90, "MGSetGsALPHA__FP10sceGsAlpha", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12efac: goto L12efac;
        case 0x12efc0: goto L12efc0;
        case 0x12efd0: goto L12efd0;
        case 0x12efe8: goto L12efe8;
        case 0x12f004: goto L12f004;
        case 0x12f024: goto L12f024;
        case 0x12f030: goto L12f030;
        case 0x12f03c: goto L12f03c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x12e280, 0x12efac)) // GetVif1Packet
            return;
    L12efac:
        r[16] = r[2];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12efc0)) // sceVif1PkCnt
            return;
    L12efc0:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12efd0)) // sceVif1PkOpenDirectCode
            return;
    L12efd0:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12efe8)) // sceVif1PkOpenGifTag
            return;
    L12efe8:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = 0x42;
            r[6].ud[0] = DC_FIELD(GsAlphaReg, value, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12f004)) // sceVif1PkAddGsAD
                return;
        L12f004:
        }
        else
        {
            r[2].ud[0] = sx(call.gpRelative(-0x7408));
            r[4] = r[16];
            r[5].ud[0] = 0x42;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12f024)) // sceVif1PkAddGsAD
                return;
        }
    L12f024:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12f030)) // sceVif1PkCloseGifTag
            return;
    L12f030:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12f03c)) // sceVif1PkCloseDirectCode
            return;
    L12f03c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12ef90, 0x12efac, 0x12efc0, 0x12efd0, 0x12efe8, 0x12f004, 0x12f024, 0x12f030, 0x12f03c);
    DC_REPLACED(0x12ef90);

    // MGSetGsTEXA(sceGsTexa *): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12f060, "MGSetGsTEXA__FP9sceGsTexa", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12f07c: goto L12f07c;
        case 0x12f090: goto L12f090;
        case 0x12f0a0: goto L12f0a0;
        case 0x12f0b8: goto L12f0b8;
        case 0x12f0d4: goto L12f0d4;
        case 0x12f0f4: goto L12f0f4;
        case 0x12f100: goto L12f100;
        case 0x12f10c: goto L12f10c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x12e280, 0x12f07c)) // GetVif1Packet
            return;
    L12f07c:
        r[16] = r[2];
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12f090)) // sceVif1PkCnt
            return;
    L12f090:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12f0a0)) // sceVif1PkOpenDirectCode
            return;
    L12f0a0:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12f0b8)) // sceVif1PkOpenGifTag
            return;
    L12f0b8:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = 0x3b;
            r[6].ud[0] = DC_FIELD(GsTexaReg, value, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12f0d4)) // sceVif1PkAddGsAD
                return;
        L12f0d4:
        }
        else
        {
            r[2].ud[0] = sx(call.gpRelative(-0x7400));
            r[4] = r[16];
            r[5].ud[0] = 0x3b;
            r[6].ud[0] = dword(call, r[2].uw[0]);
            if (call.callGuest(8, 0x121028, 0x12f0f4)) // sceVif1PkAddGsAD
                return;
        }
    L12f0f4:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12f100)) // sceVif1PkCloseGifTag
            return;
    L12f100:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12f10c)) // sceVif1PkCloseDirectCode
            return;
    L12f10c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12f060, 0x12f07c, 0x12f090, 0x12f0a0, 0x12f0b8, 0x12f0d4, 0x12f0f4, 0x12f100, 0x12f10c);
    DC_REPLACED(0x12f060);

    // MGGetFBuffTex(sceGsTex0 *): a leaf (no calls).
    DC_ROUTINE(0x12f130, "MGGetFBuffTex__FP9sceGsTex0", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(gpWord(call, -0x7440));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = 0x1c70000;
            r[6].ud[0] = 0x1c75420;
        }
        else
        {
            r[3].ud[0] = 0x1c70000;
            r[6].ud[0] = 0x1c75330;
        }
        r[3].ud[0] = byte(call, r[6].uw[0] + 0x2);
        r[3].ud[0] = r[3].ud[0] & 0x3f;
        r[5].ud[0] = r[3].ud[0] << 14;
        r[3].ud[0] = half(call, r[6].uw[0]);
        r[3].ud[0] = r[3].ud[0] & 0x1ff;
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[5].ud[0] = r[5].ud[0] | r[3].ud[0];
        r[3].ud[0] = byte(call, r[6].uw[0] + 0x3);
        r[3].ud[0] = r[3].ud[0] & 0x3f;
        r[3].ud[0] = r[3].ud[0] << 20;
        r[6].ud[0] = r[3].ud[0] | r[5].ud[0];
        r[3].ud[0] = 2;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = 0x28000000;
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        r[3].ud[0] = r[6].ud[0] | r[3].ud[0];
        dword(call, r[4].uw[0]) = r[3].ud[0];
        return;
    }
    DC_REPLACED(0x12f130);

    // MGGetFBuffBackTex(sceGsTex0 *): a leaf (no calls).
    DC_ROUTINE(0x12f1a0, "MGGetFBuffBackTex__FP9sceGsTex0", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(gpWord(call, -0x7440));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = 0x1c70000;
            r[6].ud[0] = 0x1c75330;
        }
        else
        {
            r[3].ud[0] = 0x1c70000;
            r[6].ud[0] = 0x1c75420;
        }
        r[3].ud[0] = byte(call, r[6].uw[0] + 0x2);
        r[3].ud[0] = r[3].ud[0] & 0x3f;
        r[5].ud[0] = r[3].ud[0] << 14;
        r[3].ud[0] = half(call, r[6].uw[0]);
        r[3].ud[0] = r[3].ud[0] & 0x1ff;
        r[3].ud[0] = sx(r[3].uw[0] << 5);
        r[5].ud[0] = r[5].ud[0] | r[3].ud[0];
        r[3].ud[0] = byte(call, r[6].uw[0] + 0x3);
        r[3].ud[0] = r[3].ud[0] & 0x3f;
        r[3].ud[0] = r[3].ud[0] << 20;
        r[6].ud[0] = r[3].ud[0] | r[5].ud[0];
        r[3].ud[0] = 2;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = 0x28000000;
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        r[3].ud[0] = r[6].ud[0] | r[3].ud[0];
        dword(call, r[4].uw[0]) = r[3].ud[0];
        return;
    }
    DC_REPLACED(0x12f1a0);

    // MGMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, int, int, int): it calls sceVif1PkCnt,
    // sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12f210, "MGMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0iii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12f260: goto L12f260;
        case 0x12f270: goto L12f270;
        case 0x12f288: goto L12f288;
        case 0x12f300: goto L12f300;
        case 0x12f350: goto L12f350;
        case 0x12f370: goto L12f370;
        case 0x12f384: goto L12f384;
        case 0x12f390: goto L12f390;
        case 0x12f39c: goto L12f39c;
        case 0x12f3ac: goto L12f3ac;
        case 0x12f3bc: goto L12f3bc;
        case 0x12f3d4: goto L12f3d4;
        case 0x12f3e8: goto L12f3e8;
        case 0x12f3f4: goto L12f3f4;
        case 0x12f400: goto L12f400;
        default: break;
        }
        call.open(0x80, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[16] = r[4];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12f260)) // sceVif1PkCnt
            return;
    L12f260:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12f270)) // sceVif1PkOpenDirectCode
            return;
    L12f270:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12f288)) // sceVif1PkOpenGifTag
            return;
    L12f288:
        r[2].ud[0] = static_cast<uint16_t>(DC_FIELD(GsTex0Reg, value, call.ram, r[22].uw[0]));
        r[3].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = DC_FIELD(GsTex0Reg, value, call.ram, r[22].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = half(call, r[22].uw[0] + 0x2);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = static_cast<uint16_t>(DC_FIELD(GsTex0Reg, value, call.ram, r[20].uw[0]));
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = DC_FIELD(GsTex0Reg, value, call.ram, r[20].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 48;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = half(call, r[20].uw[0] + 0x2);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 56;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 0x50;
        if (call.callGuest(8, 0x121028, 0x12f300)) // sceVif1PkAddGsAD
            return;
    L12f300:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[19].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[18].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 48;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[17].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 59;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 0x51;
        if (call.callGuest(8, 0x121028, 0x12f350)) // sceVif1PkAddGsAD
            return;
    L12f350:
        r[3].ud[0] = sx(word(call, r[21].uw[0] + 0x8));
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0xc));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 0x52;
        if (call.callGuest(8, 0x121028, 0x12f370)) // sceVif1PkAddGsAD
            return;
    L12f370:
        r[4] = r[16];
        r[5].ud[0] = 0x53;
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x121028, 0x12f384)) // sceVif1PkAddGsAD
            return;
    L12f384:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12f390)) // sceVif1PkCloseGifTag
            return;
    L12f390:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12f39c)) // sceVif1PkCloseDirectCode
            return;
    L12f39c:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12f3ac)) // sceVif1PkCnt
            return;
    L12f3ac:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12f3bc)) // sceVif1PkOpenDirectCode
            return;
    L12f3bc:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12f3d4)) // sceVif1PkOpenGifTag
            return;
    L12f3d4:
        r[4] = r[16];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x12f3e8)) // sceVif1PkAddGsAD
            return;
    L12f3e8:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12f3f4)) // sceVif1PkCloseGifTag
            return;
    L12f3f4:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12f400)) // sceVif1PkCloseDirectCode
            return;
    L12f400:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x12f210, 0x12f260, 0x12f270, 0x12f288, 0x12f300, 0x12f350, 0x12f370, 0x12f384, 0x12f390, 0x12f39c,
               0x12f3ac, 0x12f3bc, 0x12f3d4, 0x12f3e8, 0x12f3f4, 0x12f400);
    DC_REPLACED(0x12f210);

    // MGStretchMoveImage(sceGsTex0 *, const CRect<i> &, sceGsTex0 *, const CRect<i> &): it calls GetVif1Packet,
    // MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12f430, "MGStretchMoveImage__FP9sceGsTex0RC8CRect<i>P9sceGsTex0RC8CRect<i>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12f464: goto L12f464;
        case 0x12f474: goto L12f474;
        case 0x12f484: goto L12f484;
        case 0x12f494: goto L12f494;
        case 0x12f4ac: goto L12f4ac;
        case 0x12f604: goto L12f604;
        case 0x12f61c: goto L12f61c;
        case 0x12f630: goto L12f630;
        case 0x12f648: goto L12f648;
        case 0x12f660: goto L12f660;
        case 0x12f678: goto L12f678;
        case 0x12f690: goto L12f690;
        case 0x12f744: goto L12f744;
        case 0x12f758: goto L12f758;
        case 0x12f774: goto L12f774;
        case 0x12f794: goto L12f794;
        case 0x12f7d8: goto L12f7d8;
        case 0x12f818: goto L12f818;
        case 0x12f86c: goto L12f86c;
        case 0x12f880: goto L12f880;
        case 0x12f8cc: goto L12f8cc;
        case 0x12f8e4: goto L12f8e4;
        case 0x12f8fc: goto L12f8fc;
        case 0x12f914: goto L12f914;
        case 0x12f92c: goto L12f92c;
        case 0x12f938: goto L12f938;
        case 0x12f944: goto L12f944;
        default: break;
        }
        call.open(0x90, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        if (call.callGuest(8, 0x12e280, 0x12f464)) // GetVif1Packet
            return;
    L12f464:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x12f130, 0x12f474)) // MGGetFBuffTex
            return;
    L12f474:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12f484)) // sceVif1PkCnt
            return;
    L12f484:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12f494)) // sceVif1PkOpenDirectCode
            return;
    L12f494:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12f4ac)) // sceVif1PkOpenGifTag
            return;
    L12f4ac:
        r[3].ud[0] = sx(call.sp() + 0x68);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[2].ud[0] = byte(call, call.sp() + 0x68);
        r[3].ud[0] = 0 & 0x1;
        r[4].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x69);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        r[2].ud[0] = sx(0xffffffbf);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x69) = static_cast<uint8_t>(r[2].uw[0]);
        r[7].ud[0] = sx(call.sp() + 0x6a);
        r[2].ud[0] = byte(call, r[7].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = byte(call, r[7].uw[0]);
        r[2].ud[0] = 0 + 0x2;
        r[5].ud[0] = sx(0xfffffff9);
        r[5].ud[0] = r[6].ud[0] & r[5].ud[0];
        r[5].ud[0] = r[5].ud[0] | r[2].ud[0];
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = dword(call, call.gpRelative(-0x7400));
        dword(call, r[6].uw[0]) = r[5].ud[0];
        r[7].ud[0] = byte(call, call.sp() + 0x71);
        r[6].ud[0] = 0 + 0x80;
        r[5].ud[0] = sx(0xffffff7f);
        r[5].ud[0] = r[7].ud[0] & r[5].ud[0];
        r[5].ud[0] = r[5].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0x71) = static_cast<uint8_t>(r[5].uw[0]);
        r[5].ud[0] = 0x80;
        byte(call, call.sp() + 0x70) = static_cast<uint8_t>(r[5].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x78);
        r[5].ud[0] = dword(call, call.gpRelative(-0x7420));
        dword(call, r[6].uw[0]) = r[5].ud[0];
        r[7].ud[0] = half(call, call.sp() + 0x78);
        r[6].ud[0] = 0 + 0x40;
        r[5].ud[0] = sx(0xfffffe3f);
        r[5].ud[0] = r[7].ud[0] & r[5].ud[0];
        r[5].ud[0] = r[5].ud[0] | r[6].ud[0];
        half(call, call.sp() + 0x78) = static_cast<uint16_t>(r[5].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[6].uw[0]) = r[5].ud[0];
        r[6].ud[0] = byte(call, call.sp() + 0x80);
        r[5].ud[0] = sx(0xfffffffc);
        r[5].ud[0] = r[6].ud[0] & r[5].ud[0];
        r[2].ud[0] = r[5].ud[0] | r[2].ud[0];
        byte(call, call.sp() + 0x80) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = byte(call, call.sp() + 0x80);
        r[5].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        byte(call, call.sp() + 0x80) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = byte(call, call.sp() + 0x80);
        r[5].ud[0] = 0 + 0x20;
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        byte(call, call.sp() + 0x80) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = byte(call, call.sp() + 0x80);
        r[2].ud[0] = 0 & 0x3;
        r[5].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[6].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        byte(call, call.sp() + 0x80) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x88);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[5].uw[0]) = r[2].ud[0];
        r[2].ud[0] = byte(call, call.sp() + 0x8c);
        r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x8c) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x12f604)) // sceVif1PkAddGsAD
            return;
    L12f604:
        r[2].ud[0] = sx(call.sp() + 0x68);
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f61c)) // sceVif1PkAddGsAD
            return;
    L12f61c:
        r[4] = r[16];
        r[5].ud[0] = 6;
        r[6].ud[0] = DC_FIELD(GsTex0Reg, value, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f630)) // sceVif1PkAddGsAD
            return;
    L12f630:
        r[2].ud[0] = sx(call.sp() + 0x78);
        r[4] = r[16];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f648)) // sceVif1PkAddGsAD
            return;
    L12f648:
        r[2].ud[0] = sx(call.sp() + 0x70);
        r[4] = r[16];
        r[5].ud[0] = 0x3b;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f660)) // sceVif1PkAddGsAD
            return;
    L12f660:
        r[2].ud[0] = sx(call.sp() + 0x80);
        r[4] = r[16];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f678)) // sceVif1PkAddGsAD
            return;
    L12f678:
        r[2].ud[0] = sx(call.sp() + 0x88);
        r[4] = r[16];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f690)) // sceVif1PkAddGsAD
            return;
    L12f690:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.gpRelative(-0x73a0))));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xfffffff6);
            gpWord(call, -0x73a4) = r[2].uw[0];
            r[2].ud[0] = 1;
            byte(call, call.gpRelative(-0x73a0)) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.gpRelative(-0x7398))));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xfffffff8);
            gpWord(call, -0x739c) = r[2].uw[0];
            r[2].ud[0] = 1;
            byte(call, call.gpRelative(-0x7398)) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(gpWord(call, -0x7428));
        if (r[2].ud[0] != 0)
        {
            r[20].ud[0] = sx(gpWord(call, -0x73a4));
        }
        else
        {
            r[2].ud[0] = sx(gpWord(call, -0x73a4));
            r[20].ud[0] = sx(r[2].uw[0] + 0x10);
        }
        r[2].ud[0] = sx(gpWord(call, -0x73ec));
        if (r[2].ud[0] != 0)
        {
            r[20] = {};
        }
        r[2].ud[0] = static_cast<uint16_t>(DC_FIELD(GsTex0Reg, value, call.ram, r[18].uw[0]));
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5));
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = DC_FIELD(GsTex0Reg, value, call.ram, r[18].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = half(call, r[18].uw[0] + 0x2);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x12f744)) // sceVif1PkAddGsAD
            return;
    L12f744:
        r[4] = r[16];
        r[5] = {};
        r[6].ud[0] = 0x156;
        if (call.callGuest(8, 0x121028, 0x12f758)) // sceVif1PkAddGsAD
            return;
    L12f758:
        r[4] = r[16];
        r[5].ud[0] = 1;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[2].ud[0] | 0x8080;
        if (call.callGuest(8, 0x121028, 0x12f774)) // sceVif1PkAddGsAD
            return;
    L12f774:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x12f794)) // sceVif1PkAddGsAD
            return;
    L12f794:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = sx(gpWord(call, -0x739c));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x12f7d8)) // sceVif1PkAddGsAD
            return;
    L12f7d8:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x12f818)) // sceVif1PkAddGsAD
            return;
    L12f818:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(gpWord(call, -0x739c));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x12f86c)) // sceVif1PkAddGsAD
            return;
    L12f86c:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x12f880)) // sceVif1PkAddGsAD
            return;
    L12f880:
        r[2].ud[0] = half(call, call.sp() + 0x60);
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5));
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = dword(call, call.sp() + 0x60);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = half(call, call.sp() + 0x62);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[16];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x12f8cc)) // sceVif1PkAddGsAD
            return;
    L12f8cc:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f8e4)) // sceVif1PkAddGsAD
            return;
    L12f8e4:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f8fc)) // sceVif1PkAddGsAD
            return;
    L12f8fc:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4] = r[16];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f914)) // sceVif1PkAddGsAD
            return;
    L12f914:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[16];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12f92c)) // sceVif1PkAddGsAD
            return;
    L12f92c:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x12f938)) // sceVif1PkCloseGifTag
            return;
    L12f938:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x12f944)) // sceVif1PkCloseDirectCode
            return;
    L12f944:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x12f430, 0x12f464, 0x12f474, 0x12f484, 0x12f494, 0x12f4ac, 0x12f604, 0x12f61c, 0x12f630, 0x12f648,
               0x12f660, 0x12f678, 0x12f690, 0x12f744, 0x12f758, 0x12f774, 0x12f794, 0x12f7d8, 0x12f818, 0x12f86c,
               0x12f880, 0x12f8cc, 0x12f8e4, 0x12f8fc, 0x12f914, 0x12f92c, 0x12f938, 0x12f944);
    DC_REPLACED(0x12f430);
}
