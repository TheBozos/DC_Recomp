// The system message: the one-line window the game shows over everything (a ClsMes at 0x1CFB630), its message, where
// it is drawn, how long it stays and whether it waits for a button. All of its state left guest RAM for the native
// world (world.h: systemMes...), so every routine that reads or writes it is here, resumable at every label after
// which it touches it.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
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
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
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
        r[6].ud[0] = sx(systemMessage(call.ram).fontTexture);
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
        systemMesBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbca00;
        if (call.callGuest(8, 0x143790, 0x140f90)) // CDataAlloc_1_6000_::Align64
            return;
    L140f90:
        r[1].ud[0] = 0x1cd0000;
        r[2].ud[0] = sx(systemMesBuffer(call.ram).used);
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
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x140fbc))
                return;
            goto L140fbc;
        }
        r[6].ud[0] = sx(world().languageCode);
        if (sd(r[6].ud[0]) > 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x10);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x2993a0;
            if (call.callGuest(8, 0x105058, 0x140ff8)) // sprintf
                return;
        }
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
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x2993c0;
            r[5].ud[0] = sx(w.systemMesEntry);
            r[6].ud[0] = sx(call.sp() + 0x5c);
            if (call.callGuest(8, 0x13f360, 0x141044)) // LoadFile
                return;
        }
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
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x15ff74))
                return;
            goto L15ff74;
        }
        r[6].ud[0] = sx(world().languageCode);
        if (sd(r[6].ud[0]) > 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29a060;
            if (call.callGuest(8, 0x105058, 0x15ffb0)) // sprintf
                return;
        }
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
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29a080;
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x6c);
            if (call.callGuest(8, 0x13f360, 0x15fffc)) // LoadFile
                return;
        }
    L15fffc:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb630;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x160010)) // ClsMes::Preset
            return;
    L160010:
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).balloon = 0;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).fitToText = r[4].uw[0];
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).textSpeed = 0;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).textSpeedNormal = 0;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).endCursor = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).fadeStep = r[2].uw[0];
        r[3].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).maxCols = r[3].uw[0];
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).maxRows = r[4].uw[0];
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).centerText = 0;
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).frameStyle = r[2].uw[0];
        r[2].ud[0] = 0x1d10000;
        r[2].ud[0] = 0x1d08980;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).glyphBuf = r[2].uw[0];
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).fontTexture = r[3].uw[0];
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
        DC_FIELD(ClsMes, textBuf, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, textBuf, call.ram, r[4].uw[0]));
        DC_FIELD(ClsMes, messageData, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, textBuf, call.ram, r[4].uw[0]));
        r[5].ud[0] = half(call, r[3].uw[0] + 0x2);
        r[3].ud[0] = sx(DC_FIELD(ClsMes, messageData, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        DC_FIELD(ClsMes, messageData, call.ram, r[4].uw[0]) = r[3].uw[0];
        return;
    }

    // ItemGetMes(int, int, int, int): it calls GetCommonItemInfo, printf, SetSystemMes.
    DC_ROUTINE(0x160290, "ItemGetMes__Fiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x160354: goto L160354;
        case 0x160370: goto L160370;
        case 0x1603a4: goto L1603a4;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[19] = r[6];
        r[18] = r[7];
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266850;
        r[3].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266860;
        r[16].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[16].uw[0], &r[2]);
        word(call, call.sp() + 0x70) = r[5].uw[0];
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).numberZero = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d00000;
        systemMessage(call.ram).numberSigned = r[2].uw[0];
        if (sd(r[5].ud[0]) < 0)
        {
            word(call, call.sp() + 0x70) = 0;
            r[1].ud[0] = 0x1d00000;
            systemMessage(call.ram).numberSigned = 0;
        }
        r[2].ud[0] = sx(r[20].uw[0] + 0x64);
        word(call, call.sp() + 0x60) = r[2].uw[0];
        r[17].ud[0] = 0xa;
        r[2].ud[0] = sd(r[20].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = 0x14;
        }
        r[2].ud[0] = sd(r[20].ud[0]) < 145 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0xa);
        }
        r[2].ud[0] = sd(r[20].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = 0xa;
            r[4] = r[20];
            if (call.callGuest(8, 0x1d0dd0, 0x160354)) // GetCommonItemInfo
                return;
        L160354:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29a0a0;
                r[5] = r[20];
                if (call.callGuest(8, 0x104698, 0x160370)) // printf
                    return;
            L160370:
                goto L160384;
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
            r[2].ud[0] = sx(r[2].uw[0] + 0x64);
            word(call, call.sp() + 0x60) = r[2].uw[0];
        }
    L160384:
        r[4] = r[17];
        r[5] = r[19];
        r[6].ud[0] = 8;
        r[7] = r[18];
        r[8].ud[0] = sx(call.sp() + 0x60);
        r[9] = r[16];
        if (call.callGuest(8, 0x160650, 0x1603a4)) // SetSystemMes
            return;
    L1603a4:
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x160290, 0x160354, 0x160370, 0x1603a4);

    // AtraGetMes(int, int, int): it calls GetAtraMsgNo, SetSystemMes.
    DC_ROUTINE(0x1603d0, "AtraGetMes__Fiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1603fc: goto L1603fc;
        case 0x160420: goto L160420;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[6];
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266870;
        r[3].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        if (call.callGuest(8, 0x218cc0, 0x1603fc)) // GetAtraMsgNo
            return;
    L1603fc:
        word(call, call.sp() + 0x20) = r[2].uw[0];
        r[4].ud[0] = 0x28;
        r[5] = r[16];
        r[6].ud[0] = 8;
        r[7].ud[0] = 1;
        r[8].ud[0] = sx(call.sp() + 0x20);
        r[9] = {};
        if (call.callGuest(8, 0x160650, 0x160420)) // SetSystemMes
            return;
    L160420:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1603d0, 0x1603fc, 0x160420);

    // TecGetMes(int, int): it calls SetSystemMes.
    DC_ROUTINE(0x160440, "TecGetMes__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x16047c: goto L16047c;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266880;
        r[8].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[2].ud[0] = sx(r[4].uw[0] + 0x1f4);
        word(call, call.sp() + 0x10) = r[2].uw[0];
        r[4].ud[0] = 0x32;
        r[6].ud[0] = 8;
        r[7].ud[0] = 1;
        r[9] = {};
        if (call.callGuest(8, 0x160650, 0x16047c)) // SetSystemMes
            return;
    L16047c:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x160440, 0x16047c);

    // MaxUpMes(int, int): it calls SetSystemMes.
    DC_ROUTINE(0x160490, "MaxUpMes__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1604c8: goto L1604c8;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266890;
        r[9].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[9].uw[0], &r[2]);
        word(call, call.sp() + 0x10) = r[4].uw[0];
        r[4].ud[0] = 0x33;
        r[6].ud[0] = 8;
        r[7].ud[0] = 1;
        r[8] = {};
        if (call.callGuest(8, 0x160650, 0x1604c8)) // SetSystemMes
            return;
    L1604c8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x160490, 0x1604c8);

    // DeadMes(int, int): it calls SetSystemMes.
    DC_ROUTINE(0x1604e0, "DeadMes__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x160534: goto L160534;
        default: break;
        }
        call.open(0x20, saves);
        if (sd(r[4].ud[0]) < 0)
            goto L1604fc;
        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L1604fc:
            r[4] = {};
        }
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668a0;
        r[8].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[2].ud[0] = sx(r[4].uw[0] + 0x32);
        word(call, call.sp() + 0x10) = r[2].uw[0];
        r[4].ud[0] = 0x3c;
        r[6].ud[0] = 8;
        r[7].ud[0] = 1;
        r[9] = {};
        if (call.callGuest(8, 0x160650, 0x160534)) // SetSystemMes
            return;
    L160534:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1604e0, 0x160534);

    // AllDeadMes(int): it calls SetSystemMes.
    DC_ROUTINE(0x160550, "AllDeadMes__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x160578: goto L160578;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[4];
        r[4].ud[0] = 0x3d;
        r[6].ud[0] = 8;
        r[7].ud[0] = 1;
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x160650, 0x160578)) // SetSystemMes
            return;
    L160578:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x160550, 0x160578);

    // NotGetAtraMes(int, int): it calls SetSystemMes.
    DC_ROUTINE(0x160590, "NotGetAtraMes__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1605e4: goto L1605e4;
        default: break;
        }
        call.open(0x20, saves);
        if (sd(r[4].ud[0]) < 0)
            goto L1605ac;
        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L1605ac:
            r[4].ud[0] = 1;
        }
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668b0;
        r[8].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[2].ud[0] = sx(r[4].uw[0] + 0x32);
        word(call, call.sp() + 0x10) = r[2].uw[0];
        r[4].ud[0] = 0x46;
        r[6].ud[0] = 8;
        r[7] = {};
        r[9] = {};
        if (call.callGuest(8, 0x160650, 0x1605e4)) // SetSystemMes
            return;
    L1605e4:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x160590, 0x1605e4);

    // DontGetItemMes(int): it calls SetSystemMes.
    DC_ROUTINE(0x160600, "DontGetItemMes__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x16063c: goto L16063c;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = 0x48;
        r[2].ud[0] = 2;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = 0x51;
        }
        r[4] = r[3];
        r[5].ud[0] = 0x28;
        r[6].ud[0] = 8;
        r[7].ud[0] = 1;
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x160650, 0x16063c)) // SetSystemMes
            return;
    L16063c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x160600, 0x16063c);

    // pretest(float (*)[4], float *): a leaf (no calls).
    DC_ROUTINE(0x160750, "pretest__FPA4_fPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[4].uw[0], &vf[10]);
        lq(call.ram, (r[4].uw[0] + 0x10), &vf[11]);
        lq(call.ram, (r[4].uw[0] + 0x20), &vf[12]);
        lq(call.ram, (r[4].uw[0] + 0x30), &vf[13]);
        lq(call.ram, r[5].uw[0], &vf[14]);
        return;
    }

    // Trans_AddCell(float *, float *): a leaf (no calls).
    DC_ROUTINE(0x160770, "Trans_AddCell__FPfPf", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[16]);
        bozo::vu0::mul(call.ctx, acc, vf[10], bozo::vu0::bc(vf[16], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[11], bozo::vu0::bc(vf[16], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[12], bozo::vu0::bc(vf[16], 2), 15);
        bozo::vu0::madd(call.ctx, vf[17], acc, vf[13], bozo::vu0::bc(vf[16], 3), 15);
        bozo::vu0::add(call.ctx, vf[16], vf[16], vf[14], 10);
        sq(call.ram, r[4].uw[0], &vf[17]);
        sq(call.ram, r[5].uw[0], &vf[16]);
        return;
    }

    // CWater::SetParam(float, float, float, float): a leaf (no calls).
    DC_ROUTINE(0x1607a0, "SetParam__6CWaterFffff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CWater, ripple, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CWater, damping, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CWater, heightScale, call.ram, r[4].uw[0]) = f[14];
        DC_FIELD(CWater, slopeScale, call.ram, r[4].uw[0]) = f[15];
        return;
    }

    // CWater::SetColor(unsigned char, unsigned char, unsigned char, unsigned char): a leaf (no calls).
    DC_ROUTINE(0x1607c0, "SetColor__6CWaterFUcUcUcUc", leaf, v0)
    {
        auto &r = call.ctx->r;
        byte(call, r[4].uw[0] + 0x90) = static_cast<uint8_t>(r[5].uw[0]);
        byte(call, r[4].uw[0] + 0x91) = static_cast<uint8_t>(r[6].uw[0]);
        byte(call, r[4].uw[0] + 0x92) = static_cast<uint8_t>(r[7].uw[0]);
        byte(call, r[4].uw[0] + 0x93) = static_cast<uint8_t>(r[8].uw[0]);
        return;
    }

    // CWater::CreateVUData(unsigned int *, RenderInfo *): it calls CFrame::GetLWMatrix, sceVu0MulMatrix, pretest,
    // Trans_AddCell, CTextureManager::GetTextureHandle, CTextureManager::GetTexture, SetTEX0.
    DC_ROUTINE(0x1607e0, "CreateVUData__6CWaterFPUiP10RenderInfo", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x16098c: goto L16098c;
        case 0x1609a0: goto L1609a0;
        case 0x1609ac: goto L1609ac;
        case 0x160a38: goto L160a38;
        case 0x160b1c: goto L160b1c;
        case 0x160b00: goto L160b00;
        case 0x160a5c: goto L160a5c;
        case 0x160bcc: goto L160bcc;
        case 0x160be0: goto L160be0;
        case 0x160c34: goto L160c34;
        case 0x160d80: goto L160d80;
        case 0x160cb0: goto L160cb0;
        case 0x160c48: goto L160c48;
        default: break;
        }
        r[1].ud[0] = 0xfffffffffffd0000ull;
        r[1].ud[0] = r[1].ud[0] | 0xfe80;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        sq(call.ram, (call.sp() + 0x50), &r[31]);
        sq(call.ram, (call.sp() + 0x40), &r[20]);
        sq(call.ram, (call.sp() + 0x30), &r[19]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[19] = {};
        r[2].ud[0] = static_cast<uint8_t>(DC_FIELD(CWater, color, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x70) = f[0];
        r[2].ud[0] = byte(call, r[18].uw[0] + 0x91);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x74) = f[0];
        r[2].ud[0] = byte(call, r[18].uw[0] + 0x92);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x78) = f[0];
        r[2].ud[0] = byte(call, r[18].uw[0] + 0x93);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x7c) = f[0];
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668c0;
        r[3].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668d0;
        r[3].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668e0;
        r[3].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668f0;
        r[3].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266900;
        r[3].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_FIELD(CWater, visualVuData, call.ram, r[18].uw[0]) = r[17].uw[0];
        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1281b0, 0x16098c)) // CFrame::GetLWMatrix
            return;
    L16098c:
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5].ud[0] = sx(r[16].uw[0] + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1215b8, 0x1609a0)) // sceVu0MulMatrix
            return;
    L1609a0:
        r[2] = {};
        goto L160a08;
    L1609ac:
        r[4].ud[0] = sx(r[2].uw[0] << 2);
        r[5].ud[0] = sx(r[4].uw[0] + r[18].uw[0]);
        f[0] = word(call, r[5].uw[0] + 0x30);
        f[2] = word(call, r[5].uw[0] + 0x20);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[3].ud[0] = sx(DC_FIELD(CWater, rows, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(r[4].uw[0] + call.sp());
        word(call, r[4].uw[0] + 0xd0) = f[0];
        f[0] = word(call, r[5].uw[0] + 0x40);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[3].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0] + 0xe0) = f[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L160a08:
        r[3].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1609ac))
                return;
            goto L1609ac;
        }
        word(call, call.sp() + 0xec) = 0;
        word(call, call.sp() + 0xdc) = 0;
        word(call, call.sp() + 0xe4) = 0;
        r[10].ud[0] = sx(call.sp() + 0xd4);
        word(call, r[10].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x160750, 0x160a38)) // pretest
            return;
    L160a38:
        r[16] = {};
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(call.sp() + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x17c) = r[2].uw[0];
        r[2] = {};
        f[2] = 0;
        goto L160ba0;
    L160a5c:
        f[1] = DC_FIELD(CWater, cornerX, call.ram, r[18].uw[0]);
        f[0] = word(call, call.sp() + 0xd0);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(call.sp() + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x170) = f[0];
        f[1] = DC_FIELD(CWater, cornerY, call.ram, r[18].uw[0]);
        f[0] = word(call, r[10].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x174;
        r[11].ud[0] = sx(call.sp() + r[1].uw[0]);
        word(call, r[11].uw[0]) = f[0];
        f[1] = DC_FIELD(CWater, cornerZ, call.ram, r[18].uw[0]);
        f[0] = word(call, call.sp() + 0xd8);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(call.sp() + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x178) = f[0];
        r[5].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]));
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(DC_FIELD(CWater, heights, call.ram, r[18].uw[0]));
        r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[6].ud[0] = sx(r[7].uw[0] - r[3].uw[0]);
        if (r[2].ud[0] == 0)
        {
            r[6] = r[7];
        }
        r[3].ud[0] = sx(r[2].uw[0] << 10);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[8].ud[0] = sx(r[3].uw[0] + 0x170);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x170;
        r[9].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[25] = {};
        goto L160b7c;
    L160b00:
        r[4] = r[8];
        r[8].ud[0] = sx(r[4].uw[0] + 0x10);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x170;
        r[5].ud[0] = sx(call.sp() + r[1].uw[0]);
        if (call.callGuest(8, 0x160770, 0x160b1c)) // Trans_AddCell
            return;
    L160b1c:
        f[1] = word(call, r[7].uw[0]);
        f[0] = DC_FIELD(CWater, heightScale, call.ram, r[18].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[11].uw[0]) = f[0];
        f[1] = word(call, r[6].uw[0]);
        f[0] = word(call, r[7].uw[0]);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        f[0] = DC_FIELD(CWater, slopeScale, call.ram, r[18].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = word(call, call.sp() + 0x90);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[9].uw[0]) = f[0];
        f[1] = word(call, r[7].uw[0]);
        f[0] = word(call, r[7].uw[0] + 0x4);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        f[0] = DC_FIELD(CWater, slopeScale, call.ram, r[18].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        f[0] = word(call, call.sp() + 0x94);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[9].uw[0] + 0x4) = f[0];
        r[9].ud[0] = sx(r[9].uw[0] + 0x10);
        r[7].ud[0] = sx(r[7].uw[0] + 0x4);
        r[6].ud[0] = sx(r[6].uw[0] + 0x4);
        r[25].ud[0] = sx(r[25].uw[0] + 0x1);
    L160b7c:
        r[3].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]));
        r[3].ud[0] = sd(r[25].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x160b00))
                return;
            goto L160b00;
        }
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[2] = bozo::fadd(call.ctx, f[2], f[0]);
    L160ba0:
        r[3].ud[0] = sx(DC_FIELD(CWater, rows, call.ram, r[18].uw[0]));
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x160a5c))
                return;
            goto L160a5c;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a0b8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x131250, 0x160bcc)) // CTextureManager::GetTextureHandle
            return;
    L160bcc:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        if (call.callGuest(8, 0x131290, 0x160be0)) // CTextureManager::GetTexture
            return;
    L160be0:
        r[5].ud[0] = sx(call.sp() + 0x68);
        r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
        dword(call, r[5].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0x6c);
        r[2].ud[0] = 0 & 0x1;
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(0xfffffffb);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x6c) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x10);
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = dword(call, r[5].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x134dc0, 0x160c34)) // SetTEX0
                return;
        L160c34:
            r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        }
        r[2] = {};
        f[2] = 0;
        goto L160ed4;
    L160c48:
        r[25].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]));
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[25].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(DC_FIELD(CWater, heights, call.ram, r[18].uw[0]));
        r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[25].uw[0] << 2);
        r[4].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
        if (r[2].ud[0] == 0)
        {
            r[5] = r[6];
        }
        r[3].ud[0] = sx(r[2].uw[0] << 10);
        r[7].ud[0] = sx(r[3].uw[0] + call.sp());
        r[8].ud[0] = sx(r[7].uw[0] + 0x170);
        r[3].ud[0] = sx(r[2].uw[0] + 0x1);
        r[3].ud[0] = sx(r[3].uw[0] << 10);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[9].ud[0] = sx(r[3].uw[0] + 0x170);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x170;
        r[10].ud[0] = sx(r[7].uw[0] + r[1].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x170;
        r[11].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        goto L160e88;
    L160cb0:
        r[7].ud[0] = 0x1b;
        r[1].ud[0] = sd(r[25].ud[0]) < 27 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[7] = r[25];
        }
        r[3].ud[0] = sx(r[7].uw[0] << 1);
        r[12] = {};
        r[13].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
        if (r[13].ud[0] == 0)
        {
            r[13].ud[0] = sx(call.sp() + 0xc0);
            lq(call.ram, r[13].uw[0], &r[14]);
            r[13].ud[0] = sx(r[19].uw[0] << 2);
            r[13].ud[0] = sx(r[17].uw[0] + r[13].uw[0]);
            sq(call.ram, r[13].uw[0], &r[14]);
        }
        r[13].ud[0] = sx(r[19].uw[0] + 0x3);
        r[14].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
        if (r[14].ud[0] != 0)
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x8);
            r[12].ud[0] = sx(r[12].uw[0] + 0x1);
        }
        else
        {
            r[20].ud[0] = r[3].ud[0] | 0x8000;
            r[14].ud[0] = sx(r[19].uw[0] + 0x4);
            r[14].ud[0] = sx(r[14].uw[0] << 2);
            r[15].ud[0] = sx(r[17].uw[0] + r[14].uw[0]);
            word(call, r[15].uw[0]) = r[20].uw[0];
            r[14].ud[0] = 0x309e0000;
            r[14].ud[0] = r[14].ud[0] | 0x4000;
            word(call, r[15].uw[0] + 0x4) = r[14].uw[0];
            r[14].ud[0] = 0x413;
            word(call, r[15].uw[0] + 0x8) = r[14].uw[0];
            word(call, r[15].uw[0] + 0xc) = 0;
            r[19].ud[0] = sx(r[19].uw[0] + 0x8);
            r[12].ud[0] = sx(r[12].uw[0] + 0x1);
        }
        r[14].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
        if (r[14].ud[0] == 0)
        {
            r[14].ud[0] = sx(r[19].uw[0] << 2);
            r[14].ud[0] = sx(r[17].uw[0] + r[14].uw[0]);
            word(call, r[14].uw[0]) = r[3].uw[0];
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x4);
        r[12].ud[0] = sx(r[12].uw[0] + 0x1);
        r[14].ud[0] = sx(r[19].uw[0] << 2);
        r[14].ud[0] = sx(r[17].uw[0] + r[14].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[15].ud[0] = sx(r[14].uw[0] + r[3].uw[0]);
        r[24].ud[0] = sx(r[15].uw[0] + r[3].uw[0]);
        r[3] = {};
        goto L160dd4;
    L160d80:
        lq(call.ram, r[8].uw[0], &r[20]);
        sq(call.ram, r[14].uw[0], &r[20]);
        r[8].ud[0] = sx(r[8].uw[0] + 0x10);
        lq(call.ram, r[9].uw[0], &r[20]);
        sq(call.ram, (r[14].uw[0] + 0x10), &r[20]);
        r[9].ud[0] = sx(r[9].uw[0] + 0x10);
        r[14].ud[0] = sx(r[14].uw[0] + 0x20);
        r[20].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[20].uw[0], &r[31]);
        sq(call.ram, r[15].uw[0], &r[31]);
        lq(call.ram, r[20].uw[0], &r[31]);
        sq(call.ram, (r[15].uw[0] + 0x10), &r[31]);
        r[15].ud[0] = sx(r[15].uw[0] + 0x20);
        lq(call.ram, r[10].uw[0], &r[31]);
        sq(call.ram, r[24].uw[0], &r[31]);
        r[10].ud[0] = sx(r[10].uw[0] + 0x10);
        lq(call.ram, r[11].uw[0], &r[31]);
        sq(call.ram, (r[24].uw[0] + 0x10), &r[31]);
        r[11].ud[0] = sx(r[11].uw[0] + 0x10);
        r[24].ud[0] = sx(r[24].uw[0] + 0x20);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L160dd4:
        r[31].ud[0] = sd(r[3].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[31].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x160d80))
                return;
            goto L160d80;
        }
        r[6].ud[0] = sx(r[6].uw[0] - 0x4);
        r[4].ud[0] = sx(r[4].uw[0] - 0x4);
        r[5].ud[0] = sx(r[5].uw[0] - 0x4);
        r[8].ud[0] = sx(r[8].uw[0] - 0x10);
        r[9].ud[0] = sx(r[9].uw[0] - 0x10);
        r[10].ud[0] = sx(r[10].uw[0] - 0x10);
        r[11].ud[0] = sx(r[11].uw[0] - 0x10);
        r[3].ud[0] = sx(r[7].uw[0] << 1);
        r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[7].uw[0] << 3);
        r[19].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[7].uw[0] << 1);
        r[12].ud[0] = sx(r[12].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x4);
        }
        else
        {
            r[12].ud[0] = sx(r[12].uw[0] << 16);
            r[3].ud[0] = sx(r[13].uw[0] << 2);
            r[7].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = r[3].ud[0] | r[12].ud[0];
            word(call, r[7].uw[0]) = r[3].uw[0];
            if (r[16].ud[0] == 0)
            {
                r[3].ud[0] = sx(call.sp() + 0xa0);
                lq(call.ram, r[3].uw[0], &r[7]);
                r[3].ud[0] = sx(r[19].uw[0] << 2);
                r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                sq(call.ram, r[3].uw[0], &r[7]);
                r[16].ud[0] = 1;
            }
            else
            {
                r[3].ud[0] = sx(call.sp() + 0xb0);
                lq(call.ram, r[3].uw[0], &r[7]);
                r[3].ud[0] = sx(r[19].uw[0] << 2);
                r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                sq(call.ram, r[3].uw[0], &r[7]);
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x4);
        }
        r[25].ud[0] = sx(r[25].uw[0] - 0x1b);
    L160e88:
        if (sd(r[25].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x160cb0))
                return;
            goto L160cb0;
        }
        r[3].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x4);
        }
        else
        {
            r[3].ud[0] = sx(call.sp() + 0x80);
            lq(call.ram, r[3].uw[0], &r[4]);
            r[3].ud[0] = sx(r[19].uw[0] << 2);
            r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
            sq(call.ram, r[3].uw[0], &r[4]);
            r[19].ud[0] = sx(r[19].uw[0] + 0x4);
        }
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        f[2] = bozo::fadd(call.ctx, f[2], f[0]);
    L160ed4:
        r[3].ud[0] = sx(DC_FIELD(CWater, rows, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x160c48))
                return;
            goto L160c48;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[19].uw[0]) >> 2));
        DC_FIELD(CWater, visualVuDataSize, call.ram, r[18].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CWater, visualVuDataSize, call.ram, r[18].uw[0]));
        lq(call.ram, (call.sp() + 0x50), &r[31]);
        lq(call.ram, (call.sp() + 0x40), &r[20]);
        lq(call.ram, (call.sp() + 0x30), &r[19]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x180;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        return;
    }
    DC_RESUMES(0x1607e0, 0x16098c, 0x1609a0, 0x1609ac, 0x160a38, 0x160b1c, 0x160b00, 0x160a5c, 0x160bcc, 0x160be0,
               0x160c34, 0x160d80, 0x160cb0, 0x160c48);
    DC_REPLACED(0x1607e0);
}
