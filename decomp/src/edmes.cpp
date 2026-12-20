// The town editor's messages: its system message (a timed line, as the game's, sysmes.cpp) and its help message (the
// line of button hints the editor's modes show), both in one ClsMes window at 0x1D22C10. All their state left guest
// RAM for the native world (world.h: ed...), so every routine that reads or writes it is here, resumable at every
// label after which it touches it.
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kWindow = 0x1d22c10;     // ClsMes: x + 0x00, y + 0x04, width + 0x08 (0x1D22C18)...
        constexpr uint32_t kMakeMesWin = 0x150550, kMesStep = 0x14dd90;
        constexpr uint32_t kSetSystemMes = 0x1733e0, kSetHelpMes = 0x1734a0;
        constexpr uint32_t kHelpPlaces = 0x1d24360; // the help's two button icons: x, y each

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        // The world's fields as the original's guest words: 32 bits, read sign-extended.
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }

        // EdSetHelpMes(message, frames, pos, list, last) with the layout already in the world: a2, a3 and t0 as the
        // callers set them (t0 a 128-bit copy of a2, as their por).
        void helpArgs(const Call &call, uint32_t message, uint32_t frames, uint32_t pos, uint32_t list)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = message, r[5].ud[0] = frames;
            r[6].ud[0] = sx(pos);
            if (list)
                r[7].ud[0] = sx(list);
            else
                r[7] = {};
        }
    }

    // void EdSetSystemMes(int message, int frames, int pos, int wait, int *values, int value): its values copied (4,
    // to 0x1D242F0, -1 for a negative one, when given; one more to 0x1D24338 when >= 0), the window made, the state
    // set. s1 message, s0 frames; a1 the index, t0 the list; the loop's head 0x173414.
    DC_ROUTINE(0x1733e0, "EdSetSystemMes__FiiiiPii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x173414: goto value;
        case 0x173474: goto made;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4], r[16] = r[5];
        world().edSystemMesWait = static_cast<int32_t>(r[7].uw[0]);
        world().edSystemMesPos = static_cast<int32_t>(r[6].uw[0]);
        if (r[8].ud[0] != 0)
        {
            r[5] = {};
            for (;;)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x173414))
                    return;
            value:
                r[4].ud[0] = sx(0xffffffffu);
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = 0x1d242f0;
                r[3].ud[0] = sx(0x1d242f0 + r[3].uw[0]);
                word(call, r[3].uw[0]) = 0xffffffffu;
                r[2].ud[0] = sx(word(call, r[8].uw[0]));
                if (sd(r[2].ud[0]) >= 0)
                    word(call, r[3].uw[0]) = r[2].uw[0];
                r[8].ud[0] = sx(r[8].uw[0] + 4);
                r[5].ud[0] = sx(r[5].uw[0] + 1);
            }
        }
        if (sd(r[9].ud[0]) >= 0)
        {
            r[1].ud[0] = 0x1d20000;
            editSystemMes(call.ram).number = r[9].uw[0];
        }
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = kWindow;
        r[5] = r[17];
        if (call.callGuest(8, kMakeMesWin, 0x173474))
            return;
    made:
        world().edSystemMes = static_cast<int32_t>(r[17].uw[0]);
        world().edSystemMesLeft = static_cast<int32_t>(r[16].uw[0]);
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1733e0, 0x173414, 0x173474);

    // void EdSetHelpMes(int message, int frames, int pos, int *values, int value): the help line, laid out by the
    // caller (world: edHelpX/Y, its two icons' offsets): message 0x78 (the build mode's) places its two button icons
    // after the text (its width (+ 0x18) times 16 - (+ 0x28 - 30), halved...), any other hides them (-1). Then as
    // EdSetSystemMes, whose message becomes the help (frames: the help's), the system message none again. t2 the
    // values, t1 value; at 0x1D20000 as the original leaves it.
    DC_ROUTINE(0x1734a0, "EdSetHelpMes__FiiiPii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        if (call.from != 0x17359c)
        {
            call.open(0x10, {{31, 0}});
            r[10] = r[7], r[9] = r[8];
            r[2].ud[0] = 0x78;
            if (r[4].ud[0] == 0x78)
            {
                r[1].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(word(call, kWindow + 0x18));
                r[3].ud[0] = sx(r[2].uw[0] - 30);
                r[2].ud[0] = 0x10;
                r[3].ud[0] = sx(0x10 - r[3].uw[0]);
                if (sd(r[3].ud[0]) < 0)
                    r[3] = {};
                r[7].ud[0] = get(w.edHelpY);
                r[2].ud[0] = sx(word(call, kWindow + 8));
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                r[3].ud[0] = get(w.edHelpX);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                word(call, kHelpPlaces) = r[2].uw[0];
                word(call, kHelpPlaces + 4) = r[7].uw[0];
                r[2].ud[0] = sx(r[3].uw[0] + 0xb4);
                word(call, kHelpPlaces + 8) = r[2].uw[0];
                word(call, kHelpPlaces + 12) = r[7].uw[0];
            }
            else
            {
                r[2].ud[0] = sx(0xffffffffu);
                r[1].ud[0] = 0x1d20000;
                for (uint32_t i = 0; i < 4; ++i)
                    word(call, kHelpPlaces + 4 * i) = 0xffffffffu;
            }
            r[1].ud[0] = 0x1d20000;
            r[3].ud[0] = get(w.edSystemMesPos);
            word(call, kWindow + 0x54) = r[3].uw[0];
            r[2].ud[0] = get(w.edHelpX);
            word(call, kWindow) = r[2].uw[0];
            r[2].ud[0] = get(w.edHelpY);
            word(call, kWindow + 4) = r[2].uw[0];
            r[2].ud[0] = get(w.edHelpIconX);
            word(call, kWindow + 0x9c) = r[2].uw[0];
            r[2].ud[0] = get(w.edHelpIconY);
            word(call, kWindow + 0xa0) = r[2].uw[0];
            word(call, kWindow + 0x54) = r[3].uw[0];
            r[7] = {}, r[8] = r[10];
            if (call.callGuest(8, kSetSystemMes, 0x17359c))
                return;
        }
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = get(w.edSystemMesPos);
        word(call, kWindow + 0x54) = r[3].uw[0];
        w.edHelpMes = w.edSystemMes;
        w.edHelpMesLeft = w.edSystemMesLeft;
        r[3].ud[0] = sx(0xffffffffu);
        w.edSystemMes = -1, w.edSystemMesLeft = 0;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1734a0, 0x17359c);

    // void EdClearSystemMes(): the game's system message cleared, the editor's window emptied, every message field
    // none or 0. v1 -1.
    DC_ROUTINE(0x1735e0, "EdClearSystemMes__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1735f0: goto cleared;
        case 0x173604: goto emptied;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        if (call.callGuest(8, 0x1600d0, 0x1735f0)) // ClearSystemMes
            return;
    cleared:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = kWindow, r[5].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kMakeMesWin, 0x173604))
            return;
    emptied:
        r[3].ud[0] = sx(0xffffffffu);
        {
            World &w = world();
            w.edSystemMes = -1, w.edSystemMesLeft = 0, w.edSystemMesWait = 0;
            w.edHelpMes = -1, w.edHelpMesLeft = 0, w.edHelpDelay = 0;
            w.edHelpIconX = 0, w.edHelpIconY = 0, w.edHelpX = 0, w.edHelpY = 0;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1735e0, 0x1735f0, 0x173604);

    // void EdSystemMesStep(): a frame of the editor's messages. While the help is delayed, the delay counts down and
    // nothing else. Else: the game's system message steps; either message at its last frame clears both; the window
    // steps while a message is up or the help stays (frames < 0); a waiting system message's last two frames hold
    // until the button; both frame counts count down.
    DC_ROUTINE(0x173660, "EdSystemMesStep__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        switch (call.from)
        {
        case 0x17368c: goto stepped;
        case 0x1736b0: goto cleared;
        case 0x1736d8: goto window;
        case 0x173708: goto pressed;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(w.edHelpDelay);
        if (sd(r[3].ud[0]) > 0)
        {
            w.edHelpDelay -= 1;
            r[3].ud[0] = get(w.edHelpDelay);
            goto done;
        }
        if (call.callGuest(8, 0x160120, 0x17368c)) // SystemMesStep
            return;
    stepped:
        r[3].ud[0] = get(w.edSystemMesLeft);
        r[4].ud[0] = 1;
        if (r[3].ud[0] != 1)
        {
            r[3].ud[0] = get(w.edHelpMesLeft);
            if (r[3].ud[0] != 1)
                goto cleared;
        }
        if (call.callGuest(8, 0x1735e0, 0x1736b0)) // EdClearSystemMes
            return;
    cleared:
        r[3].ud[0] = get(w.edSystemMes);
        if (sd(r[3].ud[0]) <= 0)
        {
            r[3].ud[0] = get(w.edHelpMesLeft);
            if (sd(r[3].ud[0]) < 0)
                goto window;
        }
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = kWindow;
        if (call.callGuest(8, kMesStep, 0x1736d8))
            return;
    window:
        r[3].ud[0] = get(w.edSystemMesWait);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = get(w.edSystemMesLeft);
            r[3].ud[0] = 2;
            if (r[4].ud[0] == 2)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540, r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x173708)) // CGamePad::Down
                    return;
            pressed:
                if (r[2].ud[0] == 0)
                    goto done;
            }
        }
        r[3].ud[0] = get(w.edSystemMesLeft);
        if (sd(r[3].ud[0]) > 0)
        {
            w.edSystemMesLeft -= 1;
            r[3].ud[0] = get(w.edSystemMesLeft);
        }
        r[3].ud[0] = get(w.edHelpMesLeft);
        if (sd(r[3].ud[0]) > 0)
        {
            w.edHelpMesLeft -= 1;
            r[3].ud[0] = get(w.edHelpMesLeft);
        }
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173660, 0x17368c, 0x1736b0, 0x1736d8, 0x173708);

    // void EdSystemMesDraw(): once the help's delay is over, the game's system message drawn, then (while there is a
    // help message) the editor's window: the font texture (0x133070, the font at 0x1D2435C), the filter off, drawn.
    DC_ROUTINE(0x173750, "EdSystemMesDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x17376c: goto game;
        case 0x173794: goto font;
        case 0x1737a0: goto filter;
        case 0x1737b0: goto done;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(world().edHelpDelay);
        if (sd(r[3].ud[0]) > 0)
            goto done;
        if (call.callGuest(8, 0x1601e0, 0x17376c)) // SystemMesDraw
            return;
    game:
        r[3].ud[0] = get(world().edHelpMes);
        if (sd(r[3].ud[0]) <= 0)
            goto done;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870, r[5].ud[0] = 0;
        r[1].ud[0] = 0x1d20000;
        r[6].ud[0] = sx(editSystemMes(call.ram).fontTexture);
        if (call.callGuest(8, 0x133070, 0x173794))
            return;
    font:
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1737a0)) // setbilinear(0)
            return;
    filter:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = kWindow;
        if (call.callGuest(8, 0x153310, 0x1737b0))
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173750, 0x17376c, 0x173794, 0x1737a0, 0x1737b0);

    // The editor's help lines: each lays the window out (world: x, y; the icons' offsets) and calls EdSetHelpMes.

    // void EdEditMainHelpMes(int on): the main mode's, centred (x 0x140 - 20 * width), message 0x64 or 0x65.
    DC_ROUTINE(0x1737c0, "EdEditMainHelpMes__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x17381c)
            return call.close(0x10, {{31, 0}});
        call.open(0x10, {{31, 0}});
        World &w = world();
        w.edHelpIconX = 0, w.edHelpIconY = 0;
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(word(call, kWindow + 8));
        r[2].ud[0] = sx(r[3].uw[0] * 40);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = sx(0x140 - r[3].uw[0]);
        w.edHelpX = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = 0x17c;
        w.edHelpY = 0x17c;
        r[2].ud[0] = r[4].ud[0] != 0 ? 1 : 0;
        helpArgs(call, r[2].uw[0] + 0x64, 2, 0xffffffffu, 0);
        r[8] = r[6];
        if (call.callGuest(8, kSetHelpMes, 0x17381c))
            return;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1737c0, 0x17381c);

    // void EdWalkToEditMes(int delay): the walk-to-edit line (0x6E, 0x78 frames) after a delay.
    DC_ROUTINE(0x173830, "EdWalkToEditMes__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x173870)
            return call.close(0x10, {{31, 0}});
        call.open(0x10, {{31, 0}});
        World &w = world();
        w.edHelpIconX = 0, w.edHelpIconY = 0;
        r[2].ud[0] = 0x28;
        w.edHelpX = 0x28;
        r[2].ud[0] = 0x17c;
        w.edHelpY = 0x17c;
        w.edHelpDelay = static_cast<int32_t>(r[4].uw[0]);
        helpArgs(call, 0x6e, 0x78, 0xffffffffu, 0);
        r[8] = r[6];
        if (call.callGuest(8, kSetHelpMes, 0x173870))
            return;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173830, 0x173870);

    // void EdEditBuildHelpMes(int show): the build mode's line (0x78) with the part's name (GetAtraMsgNo for the
    // current map), shown once per switch from the move mode (edBuildHelpLeft counts the frames it waits); none for a
    // negative show. Its value list is a copy of 0x266F90 on the stack (sp + 0x10), its first the name.
    DC_ROUTINE(0x173880, "EdEditBuildHelpMes__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        switch (call.from)
        {
        case 0x1738dc: goto named;
        case 0x17391c: goto done;
        default: break;
        }
        call.open(0x20, {{31, 0}});
        r[5] = r[4];
        if (sd(r[5].ud[0]) < 0)
            goto done;
        r[3].ud[0] = get(w.edBuildHelpLeft);
        if (sd(r[3].ud[0]) > 0)
        {
            w.edBuildHelpLeft -= 1;
            r[3].ud[0] = get(w.edBuildHelpLeft);
            goto done;
        }
        w.edBuildHelpLeft = 0;
        r[2].ud[0] = 1;
        w.edMoveHelpLeft = 1;
        r[3].ud[0] = sx(call.sp() + 0x10);
        std::memcpy(&r[2], at(call.ram, 0x266f90, 16), 16);
        std::memcpy(at(call.ram, call.sp() + 0x10, 16), &r[2], 16);
        r[4].ud[0] = sx(static_cast<uint32_t>(world().mapNo));
        if (call.callGuest(8, 0x218cc0, 0x1738dc)) // GetAtraMsgNo(map, part)
            return;
    named:
        word(call, call.sp() + 0x10) = r[2].uw[0];
        w.edHelpIconX = 0x230, w.edHelpIconY = 0x32, w.edHelpX = 0x28, w.edHelpY = 0x17c;
        r[2].ud[0] = 0x17c;
        helpArgs(call, 0x78, 2, 0xffffffffu, call.sp() + 0x10);
        r[8] = r[6];
        if (call.callGuest(8, kSetHelpMes, 0x17391c))
            return;
    done:
        call.close(0x20, {{31, 0}});
    }
    DC_RESUMES(0x173880, 0x1738dc, 0x17391c);

    // void EdEditMoveHelpMes(): the move mode's line (0x82), once per switch from the build mode.
    DC_ROUTINE(0x173930, "EdEditMoveHelpMes__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        if (call.from == 0x173994)
            return call.close(0x10, {{31, 0}});
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(w.edMoveHelpLeft);
        if (sd(r[3].ud[0]) > 0)
        {
            w.edMoveHelpLeft -= 1;
            r[3].ud[0] = get(w.edMoveHelpLeft);
            return call.close(0x10, {{31, 0}});
        }
        w.edMoveHelpLeft = 0;
        r[2].ud[0] = 1;
        w.edBuildHelpLeft = 1;
        w.edHelpIconX = 0, w.edHelpIconY = 0, w.edHelpX = 0xe6, w.edHelpY = 0x17c;
        r[2].ud[0] = 0x17c;
        helpArgs(call, 0x82, 2, 0xffffffffu, 0);
        r[8] = r[6];
        if (call.callGuest(8, kSetHelpMes, 0x173994))
            return;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173930, 0x173994);

    // void EdFishingWalkHelpMes(int bait): the fishing walk's line (0xC8, or 0xC9 with bait >= 0) with the bait's
    // name (bait + 0x64) first in a copy of 0x266FA0 on the stack; 9 frames... as passed (a1 2, a2 9).
    DC_ROUTINE(0x1739b0, "EdFishingWalkHelpMes__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x173a08)
            return call.close(0x20, {{31, 0}});
        call.open(0x20, {{31, 0}});
        world().edHelpIconX = 0, world().edHelpIconY = 0;
        r[3].ud[0] = sx(call.sp() + 0x10);
        std::memcpy(&r[2], at(call.ram, 0x266fa0, 16), 16);
        std::memcpy(at(call.ram, call.sp() + 0x10, 16), &r[2], 16);
        r[2].ud[0] = sx(r[4].uw[0] + 0x64);
        word(call, call.sp() + 0x10) = r[2].uw[0];
        r[2].ud[0] = 0xc8;
        if (sd(r[4].ud[0]) >= 0)
            r[2].ud[0] = 0xc9;
        r[4] = r[2];
        r[5].ud[0] = 2, r[6].ud[0] = 9;
        r[7].ud[0] = sx(call.sp() + 0x10);
        r[8].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kSetHelpMes, 0x173a08))
            return;
        call.close(0x20, {{31, 0}});
    }
    DC_RESUMES(0x1739b0, 0x173a08);

    // void EdFishingLostEsaMes(): the "bait lost" line (0xD2, 0xB4 frames, 8).
    DC_ROUTINE(0x173a30, "EdFishingLostEsaMes__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x173a5c)
            return call.close(0x10, {{31, 0}});
        call.open(0x10, {{31, 0}});
        world().edHelpIconX = 0, world().edHelpIconY = 0;
        r[4].ud[0] = 0xd2, r[5].ud[0] = 0xb4, r[6].ud[0] = 8;
        r[7] = {};
        r[8].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, kSetHelpMes, 0x173a5c))
            return;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x173a30, 0x173a5c);

    // EdDrawItem(): it calls GetVif1Packet, CTextureManager::ReloadTexture, MGDraw.
    DC_ROUTINE(0x173380, "EdDrawItem__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1733a0: goto L1733a0;
        case 0x1733b8: goto L1733b8;
        case 0x1733c8: goto L1733c8;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(edEventInfo(call.ram).itemFrame0);
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, 0x12e280, 0x1733a0)) // GetVif1Packet
                return;
        L1733a0:
            r[3].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[2];
            r[6].ud[0] = 0x28;
            if (call.callGuest(8, 0x133070, 0x1733b8)) // CTextureManager::ReloadTexture
                return;
        L1733b8:
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).itemFrame0);
            if (call.callGuest(8, 0x12ed80, 0x1733c8)) // MGDraw
                return;
        }
    L1733c8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x173380, 0x1733a0, 0x1733b8, 0x1733c8);

    // EdFishingAngleHelpMEs(int): a leaf (no calls).
    DC_ROUTINE(0x173a20, "EdFishingAngleHelpMEs__Fi", leaf, v0)
    {
        return;
    }
}
