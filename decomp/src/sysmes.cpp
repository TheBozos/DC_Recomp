// The system message: the one-line window the game shows over everything (a ClsMes at 0x1CFB630), its message, where
// it is drawn, how long it stays and whether it waits for a button. All of its state left guest RAM for the native
// world (world.h: systemMes...), so every routine that reads or writes it is here, resumable at every label after
// which it touches it.
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kWindow = 0x1cfb630;          // ClsMes: the window
        constexpr uint32_t kMakeMesWin = 0x150550;       // ClsMes::MakeMesWin(int message)
        constexpr uint32_t kMesStep = 0x14dd90;          // ClsMes::Step()
        constexpr uint32_t kPadDown = 0x12b870, kPad = 0x1cbc540; // CGamePad::Down(button), the first pad
        constexpr uint32_t kButton = 0x40;               // the button a waiting message waits for

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int SystemMesCheck(): whether a system message is up (frames left > 0).
    DC_ROUTINE(0x160110, "SystemMesCheck__Fv", leaf, v0) { call.ctx->r[2].ud[0] = world().systemMesLeft > 0 ? 1 : 0; }

    // void ClearSystemMes(): the window emptied (MakeMesWin(-1)), the message none, the timing cleared. v1 -1.
    DC_ROUTINE(0x1600d0, "ClearSystemMes__Fv", calls, none)
    {
        if (call.from != 0x1600ec)
        {
            call.open(0x10, {{31, 0}});
            call.ctx->r[2].ud[0] = 0x1d00000;
            call.leave(4, kWindow), call.leave(5, 0xffffffffu);
            if (call.callGuest(8, kMakeMesWin, 0x1600ec))
                return;
        }
        call.leave(3, 0xffffffffu);
        World &w = world();
        w.systemMes = -1;
        w.systemMesLeft = 0, w.systemMesWait = 0, w.systemMesDelay = 0;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1600d0, 0x1600ec);

    // void SystemMesStep(): a frame of the message. While delayed, the delay counts down and nothing else. Else: a
    // message at its last frame is cleared; the window steps (when there is a message); the frames left count down,
    // except a waiting message's last two, held until the button is pressed. v1 as the original leaves it.
    DC_ROUTINE(0x160120, "SystemMesStep__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x16015c: goto cleared;
        case 0x160178: goto stepped;
        case 0x1601a8: goto pressed;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMesDelay));
        if (sd(r[3].ud[0]) > 0)
        {
            world().systemMesDelay -= 1;
            r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMesDelay));
            goto done;
        }
        r[4].ud[0] = sx(static_cast<uint32_t>(world().systemMesLeft));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == 1)
        {
            if (call.callGuest(8, 0x1600d0, 0x16015c)) // ClearSystemMes
                return;
        }
    cleared:
        r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMes));
        if (sd(r[3].ud[0]) > 0)
        {
            r[2].ud[0] = 0x1d00000;
            call.leave(4, kWindow);
            if (call.callGuest(8, kMesStep, 0x160178))
                return;
        }
    stepped:
        r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMesWait));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(static_cast<uint32_t>(world().systemMesLeft));
            r[3].ud[0] = 2;
            if (r[4].ud[0] == 2)
            {
                r[2].ud[0] = 0x1cc0000;
                call.leave(4, kPad), call.leave(5, kButton);
                if (call.callGuest(8, kPadDown, 0x1601a8))
                    return;
            pressed:
                if (r[2].ud[0] == 0)
                    goto done;
            }
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMesLeft));
        if (sd(r[3].ud[0]) > 0)
        {
            world().systemMesLeft -= 1;
            r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMesLeft));
        }
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x160120, 0x16015c, 0x160178, 0x1601a8);

    // void SystemMesDraw(): the window drawn once its delay is over and while there is a message: the font texture
    // (0x133070 with the menu's texture list at 0x1C75870 and the font at 0x1CFCD7C), the filter off (setbilinear),
    // the window placed (x = 0x140 - 7 * its width (+ 0x18) halved... as the original's shifts, y 0x159, its
    // position), drawn (0x153310). s0 the x; at 0x1D00000 as the original leaves it.
    DC_ROUTINE(0x1601e0, "SystemMesDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x160220: goto font;
        case 0x16024c: goto filter;
        case 0x16027c: goto done;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMesDelay));
        if (sd(r[3].ud[0]) > 0)
            goto done;
        r[3].ud[0] = sx(static_cast<uint32_t>(world().systemMes));
        if (sd(r[3].ud[0]) <= 0)
            goto done;
        r[2].ud[0] = 0x1c70000;
        call.leave(4, 0x1c75870), call.leave(5, 0);
        r[1].ud[0] = 0x1d00000;
        r[6].ud[0] = sx(*Ptr<uint32_t>{call.ram, 0x1cfcd7c});
        if (call.callGuest(8, 0x133070, 0x160220))
            return;
    font:
        r[1].ud[0] = 0x1d00000;
        r[3].ud[0] = sx(*Ptr<uint32_t>{call.ram, kWindow + 0x18});
        r[16].ud[0] = 0x140;
        r[2].ud[0] = sx(r[3].uw[0] * 8 - r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 33) >> 33);
        r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x16024c)) // setbilinear(0)
            return;
    filter:
        r[1].ud[0] = 0x1d00000;
        *Ptr<uint32_t>{call.ram, kWindow} = r[16].uw[0];
        r[2].ud[0] = 0x159;
        *Ptr<uint32_t>{call.ram, kWindow + 4} = 0x159;
        r[2].ud[0] = sx(static_cast<uint32_t>(world().systemMesPos));
        *Ptr<uint32_t>{call.ram, kWindow + 0x54} = r[2].uw[0];
        r[2].ud[0] = 0x1d00000;
        call.leave(4, kWindow);
        if (call.callGuest(8, 0x153310, 0x16027c))
            return;
    done:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1601e0, 0x160220, 0x16024c, 0x16027c);

    // void SetSystemMes(int message, int frames, int pos, int wait, int *a, int *b): a message up: its two lists of 4
    // values copied (to 0x1CFCD10 and 0x1CFCD38, -1 for a negative one, when given), the window made, the state set.
    // s2 message, s1 frames, s0 pos; a1 the index, t0/t1 the lists; the loops' heads 0x160688 and 0x1606D8.
    DC_ROUTINE(0x160650, "SetSystemMes__FiiiiPiPi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        // One list's turn: slot = -1, then the value if it is >= 0; the list and the index move on.
        auto copy = [&](int list, uint32_t to) {
            r[4].ud[0] = sx(0xffffffffu);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = to;
            r[3].ud[0] = sx(to + r[3].uw[0]);
            *Ptr<uint32_t>{call.ram, r[3].uw[0]} = 0xffffffffu;
            r[2].ud[0] = sx(*Ptr<uint32_t>{call.ram, r[list].uw[0]});
            if (sd(r[2].ud[0]) >= 0)
                *Ptr<uint32_t>{call.ram, r[3].uw[0]} = r[2].uw[0];
            r[list].ud[0] = sx(r[list].uw[0] + 4);
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        };
        switch (call.from)
        {
        case 0x160688: goto first;
        case 0x1606d8: goto second;
        case 0x160728: goto made;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4], r[17] = r[5], r[16] = r[6];
        world().systemMesWait = static_cast<int32_t>(r[7].uw[0]);
        if (r[8].ud[0] != 0)
        {
            r[5] = {};
            for (;;)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x160688))
                    return;
            first:
                copy(8, 0x1cfcd10);
            }
        }
        if (r[9].ud[0] != 0)
        {
            r[5] = {};
            for (;;)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1606d8))
                    return;
            second:
                copy(9, 0x1cfcd38);
            }
        }
        r[2].ud[0] = 0x1d00000;
        call.leave(4, kWindow);
        r[5] = r[18];
        if (call.callGuest(8, kMakeMesWin, 0x160728))
            return;
    made:
        world().systemMes = static_cast<int32_t>(r[18].uw[0]);
        world().systemMesLeft = static_cast<int32_t>(r[17].uw[0]);
        world().systemMesPos = static_cast<int32_t>(r[16].uw[0]);
        call.close(0x40, saves);
    }
    DC_RESUMES(0x160650, 0x160688, 0x1606d8, 0x160728);

    // void LoadSystemMessage(): the system messages loaded (by the language) and set (InitSystemMes).
    DC_ROUTINE(0x140f70, "LoadSystemMessage__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x140f90: goto L140f90;
        case 0x140fbc: goto L140fbc;
        case 0x140ff8: goto L140ff8;
        case 0x14100c: goto L14100c;
        case 0x141024: goto L141024;
        case 0x141044: goto L141044;
        case 0x141060: goto L141060;
        case 0x141068: goto L141068;
        default: break;
        }
        call.open(0x60, saves);
        r[1].ud[0] = 0x1cd0000;
        word(call, 0x1cd4100) = 0;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbca00;
        if (call.callGuest(8, 0x143790, 0x140f90)) // CDataAlloc_1_6000_::Align64
            return;
    L140f90:
        r[1].ud[0] = 0x1cd0000;
        r[2].ud[0] = sx(word(call, 0x1cd4100));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1cc0000;
        r[2].ud[0] = 0x1cbca00;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.systemMesEntry = r[2].uw[0];
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251c10;
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[3].ud[0] = 4;
    L140fbc:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x140fbc))
                return;
            goto L140fbc;
        }
        r[6].ud[0] = sx(gpWord(call, -0x7968));
        if (sd(r[6].ud[0]) <= 0)
            goto L140ff8;
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2993a0;
        if (call.callGuest(8, 0x105058, 0x140ff8)) // sprintf
            return;
    L140ff8:
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2993b8;
        if (call.callGuest(8, 0x1052f0, 0x14100c)) // strcat
            return;
    L14100c:
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[5].ud[0] = sx(w.systemMesEntry);
        r[6].ud[0] = sx(call.sp() + 0x5c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x141024)) // LoadFile2
            return;
    L141024:
        if (r[2].ud[0] != 0)
            goto L141044;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2993c0;
        r[5].ud[0] = sx(w.systemMesEntry);
        r[6].ud[0] = sx(call.sp() + 0x5c);
        if (call.callGuest(8, 0x13f360, 0x141044)) // LoadFile
            return;
    L141044:
        r[2].ud[0] = sx(word(call, call.sp() + 0x5c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbca00;
        if (call.callGuest(8, 0x143720, 0x141060)) // CDataAlloc_1_6000_::Alloc
            return;
    L141060:
        if (call.callGuest(8, 0x15ff50, 0x141068)) // InitSystemMes
            return;
    L141068:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x140f70, 0x140f90, 0x140fbc, 0x140ff8, 0x14100c, 0x141024, 0x141044, 0x141060, 0x141068);

    // void InitSystemMes(): the system message's entry set (systemMesEntry) and its buffer.
    DC_ROUTINE(0x15ff50, "InitSystemMes__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15ff74: goto L15ff74;
        case 0x15ffb0: goto L15ffb0;
        case 0x15ffc4: goto L15ffc4;
        case 0x15ffdc: goto L15ffdc;
        case 0x15fffc: goto L15fffc;
        case 0x160010: goto L160010;
        case 0x1600a4: goto L1600a4;
        case 0x1600b8: goto L1600b8;
        default: break;
        }
        call.open(0x70, saves);
        r[2].ud[0] = 0x1d00000;
        r[16].ud[0] = 0x1cfce00;
        r[2].ud[0] = 0x260000;
        r[5].ud[0] = 0x266810;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 4;
    L15ff74:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x15ff74))
                return;
            goto L15ff74;
        }
        r[6].ud[0] = sx(gpWord(call, -0x7968));
        if (sd(r[6].ud[0]) <= 0)
            goto L15ffb0;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a060;
        if (call.callGuest(8, 0x105058, 0x15ffb0)) // sprintf
            return;
    L15ffb0:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a078;
        if (call.callGuest(8, 0x1052f0, 0x15ffc4)) // strcat
            return;
    L15ffc4:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x6c);
        r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x15ffdc)) // LoadFile2
            return;
    L15ffdc:
        if (r[2].ud[0] != 0)
            goto L15fffc;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29a080;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x6c);
        if (call.callGuest(8, 0x13f360, 0x15fffc)) // LoadFile
            return;
    L15fffc:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb630;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x160010)) // ClsMes::Preset
            return;
    L160010:
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfb664) = 0;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfb6c8) = r[4].uw[0];
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfb6d4) = 0;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfb6d8) = 0;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfccf0) = 0;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfccf4) = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfb6bc) = r[2].uw[0];
        r[3].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfb640) = r[3].uw[0];
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfb644) = r[4].uw[0];
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfccfc) = 0;
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfccf0) = r[2].uw[0];
        r[2].ud[0] = 0x1d10000;
        r[2].ud[0] = 0x1d08980;
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfcde0) = r[2].uw[0];
        r[1].ud[0] = 0x1d00000;
        word(call, 0x1cfcd7c) = r[3].uw[0];
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb630;
        r[5] = r[16];
        if (call.callGuest(8, 0x14da00, 0x1600a4)) // ClsMes::SetBuff
            return;
    L1600a4:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb630;
        r[5].ud[0] = sx(w.systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x1600b8)) // ClsMes::SetBuff_system
            return;
    L1600b8:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x15ff50, 0x15ff74, 0x15ffb0, 0x15ffc4, 0x15ffdc, 0x15fffc, 0x160010, 0x1600a4, 0x1600b8);

    // void ClsMes::SetBuff(short *): a message object's buffer set.
    DC_ROUTINE(0x14da00, "SetBuff__6ClsMesFPs", leaf, none)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0] + 0x17a0) = r[5].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x17a0));
        word(call, r[4].uw[0] + 0x17a8) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x17a0));
        r[5].ud[0] = half(call, r[3].uw[0] + 0x2);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x17a8));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[4].uw[0] + 0x17a8) = r[3].uw[0];
        return;
    }
}
