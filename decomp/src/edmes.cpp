// The town editor's messages: its system message (a timed line, as the game's, sysmes.cpp) and its help message (the
// line of button hints the editor's modes show), both in one ClsMes window at 0x1D22C10. All their state left guest
// RAM for the native world (world.h: ed...), so every routine that reads or writes it is here, resumable at every
// label after which it touches it.
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x1733e0, "EdSetSystemMes__FiiiiPii", void, EdSetSystemMes, (int message, int frames, int pos, int wait, int values, int value))
    {
        World &w = world();
        w.edSystemMesWait = wait;
        w.edSystemMesPos = pos;
        if (values)
        {
            for (int i = 0; turn(i < 4); i++)
            {
                int n = (i << 2) + 0x1d242f0;
                Element(ClsMes, textVars, uint32_t(n)) = -1;
                int n2 = *Pointer<uint32_t>(values);
                if (n2 >= 0)
                    Element(ClsMes, textVars, uint32_t(n)) = n2;
                values += 4;
            }
        }
        if (value >= 0)
            editSystemMes().number = value;
        ClsMes_MakeMesWin(kWindow, message);
        w.edSystemMes = message;
        w.edSystemMesLeft = frames;
    }

    // void EdSetHelpMes(int message, int frames, int pos, int *values, int value): the help line, laid out by the
    // caller (world: edHelpX/Y, its two icons' offsets): message 0x78 (the build mode's) places its two button icons
    // after the text (its width (+ 0x18) times 16 - (+ 0x28 - 30), halved...), any other hides them (-1). Then as
    // EdSetSystemMes, whose message becomes the help (frames: the help's), the system message none again. t2 the
    // values, t1 value; at 0x1D20000 as the original leaves it.
    DC_FUNCTION(0x1734a0, "EdSetHelpMes__FiiiPii", void, EdSetHelpMes, (int message, int frames, int pos, int values, int value))
    {
        World &w = world();
        if (message == 120)
        {
            int n = 16 - (editSystemMes().cols - 30);
            if (n < 0)
                n = 0;
            int edHelpY = w.edHelpY;
            int edHelpX = w.edHelpX;
            editHelpPlaces().icon0X = edHelpX + ((int(n * editSystemMes().cellW)) >> 1);
            editHelpPlaces().icon0Y = edHelpY;
            editHelpPlaces().icon1X = edHelpX + 180;
            editHelpPlaces().icon1Y = edHelpY;
        }
        else
        {
            editHelpPlaces().icon0X = -1;
            editHelpPlaces().icon0Y = -1;
            editHelpPlaces().icon1X = -1;
            editHelpPlaces().icon1Y = -1;
        }
        int edSystemMesPos = w.edSystemMesPos;
        editSystemMes().anchorMode = edSystemMesPos;
        editSystemMes().x = w.edHelpX;
        editSystemMes().y = w.edHelpY;
        editSystemMes().minWidth = w.edHelpIconX;
        editSystemMes().minHeight = w.edHelpIconY;
        editSystemMes().anchorMode = edSystemMesPos;
        EdSetSystemMes(message, frames, pos, 0, values, value);
        editSystemMes().anchorMode = w.edSystemMesPos;
        w.edHelpMes = w.edSystemMes;
        w.edHelpMesLeft = w.edSystemMesLeft;
        w.edSystemMes = -1;
        w.edSystemMesLeft = 0;
    }

    // void EdClearSystemMes(): the game's system message cleared, the editor's window emptied, every message field
    // none or 0. v1 -1.
    DC_FUNCTION(0x1735e0, "EdClearSystemMes__Fv", void, EdClearSystemMes, ())
    {
        World &w = world();
        ClearSystemMes();
        ClsMes_MakeMesWin(kWindow, -1);
        w.edSystemMes = -1;
        w.edSystemMesLeft = 0;
        w.edSystemMesWait = 0;
        w.edHelpMes = -1;
        w.edHelpMesLeft = 0;
        w.edHelpDelay = 0;
        w.edHelpIconX = 0;
        w.edHelpIconY = 0;
        w.edHelpX = 0;
        w.edHelpY = 0;
    }

    // void EdSystemMesStep(): a frame of the editor's messages. While the help is delayed, the delay counts down and
    // nothing else. Else: the game's system message steps; either message at its last frame clears both; the window
    // steps while a message is up or the help stays (frames < 0); a waiting system message's last two frames hold
    // until the button; both frame counts count down.
    DC_FUNCTION(0x173660, "EdSystemMesStep__Fv", void, EdSystemMesStep, ())
    {
        World &w = world();
        if (w.edHelpDelay > 0)
        {
            w.edHelpDelay--;
            return;
        }
        SystemMesStep();
        if (w.edSystemMesLeft == 1 || w.edHelpMesLeft == 1)
            EdClearSystemMes();
        if (w.edSystemMes > 0 || w.edHelpMesLeft >= 0)
            ClsMes_Step(kWindow);
        if (w.edSystemMesWait && w.edSystemMesLeft == 2 && !CGamePad_Down(0x1cbc540, 64))
            return;
        if (w.edSystemMesLeft > 0)
            w.edSystemMesLeft--;
        if (w.edHelpMesLeft <= 0)
            return;
        w.edHelpMesLeft--;
    }

    // void EdSystemMesDraw(): once the help's delay is over, the game's system message drawn, then (while there is a
    // help message) the editor's window: the font texture (0x133070, the font at 0x1D2435C), the filter off, drawn.
    DC_FUNCTION(0x173750, "EdSystemMesDraw__Fv", void, EdSystemMesDraw, ())
    {
        World &w = world();
        if (w.edHelpDelay > 0)
            return;
        SystemMesDraw();
        if (w.edHelpMes <= 0)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, editSystemMes().fontTexture);
        setbilinear(0);
        ClsMes_DrawMesWin(kWindow);
    }

    // The editor's help lines: each lays the window out (world: x, y; the icons' offsets) and calls EdSetHelpMes.

    // void EdEditMainHelpMes(int on): the main mode's, centred (x 0x140 - 20 * width), message 0x64 or 0x65.
    DC_FUNCTION(0x1737c0, "EdEditMainHelpMes__Fi", void, EdEditMainHelpMes, (int on))
    {
        World &w = world();
        w.edHelpIconX = 0;
        w.edHelpIconY = 0;
        w.edHelpX = 320 - (int(editSystemMes().cellW * 40) >> 1);
        w.edHelpY = 380;
        EdSetHelpMes(on + 100, 2, -1, 0, -1);
    }

    // void EdWalkToEditMes(int delay): the walk-to-edit line (0x6E, 0x78 frames) after a delay.
    DC_FUNCTION(0x173830, "EdWalkToEditMes__Fi", void, EdWalkToEditMes, (int delay))
    {
        World &w = world();
        w.edHelpIconX = 0;
        w.edHelpIconY = 0;
        w.edHelpX = 40;
        w.edHelpY = 380;
        w.edHelpDelay = delay;
        EdSetHelpMes(110, 120, -1, 0, -1);
    }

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
    DC_FUNCTION(0x173930, "EdEditMoveHelpMes__Fv", void, EdEditMoveHelpMes, ())
    {
        World &w = world();
        if (w.edMoveHelpLeft > 0)
        {
            w.edMoveHelpLeft--;
            return;
        }
        w.edMoveHelpLeft = 0;
        w.edBuildHelpLeft = 1;
        w.edHelpIconX = 0;
        w.edHelpIconY = 0;
        w.edHelpX = 230;
        w.edHelpY = 380;
        EdSetHelpMes(130, 2, -1, 0, -1);
    }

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
        word(call, call.sp() + 0x10) = r[4].uw[0] + 0x64;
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
    DC_FUNCTION(0x173a30, "EdFishingLostEsaMes__Fv", void, EdFishingLostEsaMes, ())
    {
        World &w = world();
        w.edHelpIconX = 0;
        w.edHelpIconY = 0;
        EdSetHelpMes(210, 180, 8, 0, -1);
    }

    // EdDrawItem(): it calls GetVif1Packet, CTextureManager::ReloadTexture, MGDraw.
    DC_FUNCTION(0x173380, "EdDrawItem__Fv", void, EdDrawItem, ())
    {
        if (!edEventInfo().itemFrames[0])
            return;
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 40);
        MGDraw(edEventInfo().itemFrames[0]);
    }

    // EdFishingAngleHelpMEs(int): a leaf (no calls).
    DC_FUNCTION(0x173a20, "EdFishingAngleHelpMEs__Fi", void, EdFishingAngleHelpMEs, (int a0))
    {

    }
}
