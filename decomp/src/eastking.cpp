// The East King's event (the town's key steps): GetPrevEastKingSndVol keeps the music's volume before it, and
// EastKingEventKey steps the event: its textures, the music stopped, read and faded back in, the pad's answers to its
// messages. The kept volume (a half) left guest RAM for the native world (world.h: eastKingBgmVol); the event's
// state (0x1DAA840..0x1DAA86C) is the typed records world().eastKing and eastKingMsg.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(uint16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        // The event's records (0x1DAA840.., 0x1DAA860..) are the typed records world().eastKing and eastKingMsg.
        constexpr uint32_t kPad = 0x1cbc540,
                           kMes = 0x1da9080, kSndStep = 0x159350, kAlign = 0x22bc00;
    }

    // void GetPrevEastKingSndVol(): the music's volume kept.
    DC_FUNCTION(0x232e00, "GetPrevEastKingSndVol__Fv", void, GetPrevEastKingSndVol, ())
    {
        world().eastKingBgmVol = SndGetBgmVol();
    }

    // bool EastKingEventKey(): ReadBG, then by the event's state: 0 its textures, after 64 frames with the level up
    // and ready, state 2; 1 the music stopped (frame 50), its BG read started and loaded (frame 58), after 64 frames
    // once it is in, faded in over 60 to the kept volume and played: true; 2 the pad's 0x40 with the message waiting
    // (3): past 0x295648's answer for the record's + 0x4A (+ 100 a step), state 1 with the music faded out over 90,
    // else state 3; else its 0x20: state 1; 3 once the level is down, state 4, one more answer; 4 once it is up,
    // state 2. A sound step; false but for 1's.
    DC_FUNCTION(0x232fe0, "EastKingEventKey__Fv", int, EastKingEventKey, ())
    {
        Frame<0x30> frame;
        World &w = world();
        int n = 0;
        ReadBG();
        switch (uint64_t(int16_t(uint16_t(w.eastKing.state))))
        {
        case 4:
            w.eastKing.frames++;
            if (int16_t(uint16_t(w.eastKingMsg.level)) >= 128)
            {
                w.eastKing.state = 2;
                w.eastKing.frames = 0;
            }
            break;
        case 3:
            w.eastKing.frames++;
            if (int16_t(uint16_t(w.eastKingMsg.level)) <= 0)
            {
                w.eastKing.state = 4;
                w.eastKingMsg.level = 0;
                w.eastKingMsg.message++;
                w.eastKing.frames = 0;
                w.eastKingMsg.shown = 1;
            }
            break;
        case 2:
            if (CGamePad_Down(kPad, 64) && ClsMes_State(kMes) == 3)
            {
                int which = int16_t(uint16_t(w.eastKing.which));
                int n2 = (which << 2) + which;
                if (*Pointer<int8_t>(which + 0x295648) + (((n2 + (n2 << 2)) << 2) + 100) < int16_t(uint16_t(w.eastKingMsg.message)) + 1)
                {
                    w.eastKing.state = 1;
                    w.eastKing.frames = 0;
                    SndBgmFadeOut(90, 0);
                }
                else
                {
                    w.eastKing.state = 3;
                    w.eastKing.frames = 0;
                    w.eastKingMsg.shown = 0;
                }
            }
            else if (CGamePad_Down(kPad, 32))
            {
                w.eastKing.frames = 0;
                w.eastKing.state = 1;
            }
            break;
        case 1:
            if (w.eastKing.frames == 50)
                SndBgmStop();
            if (w.eastKing.frames == 58)
            {
                StartReadBG();
                SndBgmLoadBG(int16_t(w.eastKingPrevBgm), w.eastKingBgmBuffer, frame + 0x2c);
            }
            w.eastKing.frames++;
            if (w.eastKing.frames >= 65 && !SndBgmSyncBG())
            {
                n = 1;
                SndBgmFadeIn(60, int16_t(w.eastKingBgmVol), 0);
                SndBgmPlay(0);
            }
            break;
        case 0:
            w.eastKing.frames++;
            EastKingTextureEnter();
            if (w.eastKing.frames >= 65 && int16_t(uint16_t(w.eastKingMsg.level)) >= 128 && w.eastKing.ready)
            {
                w.eastKing.state = 2;
                w.eastKing.frames = 0;
                w.eastKingMsg.shown = 1;
            }
            break;
        }
        SndStep();
        return n;
    }

    // void InitEastKingEvent(int which, int *record, uchar *buffer): its pack (the language's eastk/st<which+1>.pak)
    // read whole into the buffer (aligned), the music's buffer after it (aligned, + 256), the music playing kept and
    // the event's music (22) loaded there from the pack. The event's record: not ready, the first word of record,
    // which, state 0 at count 0, the answers at 100 (which + 1), the rest 0; the game flag 230 + which set once.
    DC_FUNCTION(0x232e30, "InitEastKingEvent__FiPiP1", void, InitEastKingEvent, (int which, int record, int buffer))
    {
        Frame<0x90> frame;
        World &w = world();
        GetPathReadDifferntLang(frame + 0x40);
        strcat(frame + 0x40, 0x29f298 /* "eastk/st%d.pak" */);
        int n = frame + 0x40;
        at_105058(n, n);
        w.eastKing.buffer = buffer;
        w.eastKing.buffer = MenuCalcBufAlignment(w.eastKing.buffer);
        StartReadBG();
        LoadFileBG(frame + 0x40, w.eastKing.buffer, frame + 0x8c);
        ReadBG();
        w.eastKingBgmBuffer = w.eastKing.buffer + ((int(*Pointer<uint32_t>(frame + 0x8c)) >> 4) << 4) + 256;
        w.eastKingBgmBuffer = MenuCalcBufAlignment(w.eastKingBgmBuffer);
        w.eastKingPrevBgm = SndGetBgmNo();
        SndBgmLoadBG(22, w.eastKingBgmBuffer, frame + 0x8c);
        w.eastKing.ready = 0;
        w.eastKing.argument = *Pointer<uint32_t>(record);
        w.eastKing.which = which;
        w.eastKing.state = 0;
        w.eastKing.frames = 0;
        int which2 = int16_t(uint16_t(w.eastKing.which));
        int n2 = (which2 << 2) + which2;
        w.eastKingMsg.message = ((n2 + (n2 << 2)) << 2) + 100;
        w.eastKingMsg.half02 = 0;
        w.eastKingMsg.level = 0;
        w.eastKingMsg.shown = 0;
        if (CSaveData_GetGameFlag(w.saveDataPtr, which2 + 230))
            return;
        CSaveData_SetGameFlag(w.saveDataPtr, int16_t(uint16_t(w.eastKing.which)) + 230, 1);
    }

    // EastKingMsgDraw(): it calls ClsMes::MakeMesWin, MenuTextureReload, GetMenuCommonPutXY, ClsMes::Step,
    // ClsMes::DrawMesWin.
    DC_FUNCTION(0x232c60, "EastKingMsgDraw__Fv", void, EastKingMsgDraw, ())
    {
        World &w = world();
        if (w.eastKing.ready)
        {
            int message = w.eastKingMsg.message;
            if (eastKingMsgCls().mesId != message && w.eastKingMsg.shown)
                ClsMes_MakeMesWin(0x1da9080, message);
        }
        MenuTextureReload(eastKingMsgCls().fontTexture);
        int state = w.eastKing.state;
        if (state != 3 && state != 1)
        {
            if (state == 4 || state == 2 || (!state && w.eastKing.ready))
                w.eastKingMsg.level += 2;
        }
        else
            w.eastKingMsg.level -= 2;
        if (w.eastKingMsg.level < 0)
            w.eastKingMsg.level = 0;
        if (w.eastKingMsg.level >= 129)
            w.eastKingMsg.level = 128;
        if (!w.eastKing.ready)
            return;
        GetMenuCommonPutXY(0x1da9080, 332 - (int(eastKingMsgCls().cellW) >> 1));
        eastKingMsgCls().y = 306;
        eastKingMsgCls().alpha = w.eastKingMsg.level;
        ClsMes_Step(0x1da9080);
        ClsMes_DrawMesWin(0x1da9080);
    }
}
