// The East King's event (the town's key steps): GetPrevEastKingSndVol keeps the music's volume before it, and
// EastKingEventKey steps the event: its textures, the music stopped, read and faded back in, the pad's answers to its
// messages. The kept volume (a half) left guest RAM for the native world (world.h: eastKingBgmVol); the event's
// state (0x1DAA840..0x1DAA86C) is the typed records world().eastKing and eastKingMsg.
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
    DC_ROUTINE(0x232e00, "GetPrevEastKingSndVol__Fv", calls, none)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x232e10: goto got;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x159de0, 0x232e10)) // SndGetBgmVol
            return;
    got:
        world().eastKingBgmVol = static_cast<uint16_t>(call.ctx->r[2].uw[0]);
        call.close(0x10, saves);
    }
    DC_RESUMES(0x232e00, 0x232e10);

    // bool EastKingEventKey(): ReadBG, then by the event's state: 0 its textures, after 64 frames with the level up
    // and ready, state 2; 1 the music stopped (frame 50), its BG read started and loaded (frame 58), after 64 frames
    // once it is in, faded in over 60 to the kept volume and played: true; 2 the pad's 0x40 with the message waiting
    // (3): past 0x295648's answer for the record's + 0x4A (+ 100 a step), state 1 with the music faded out over 90,
    // else state 3; else its 0x20: state 1; 3 once the level is down, state 4, one more answer; 4 once it is up,
    // state 2. A sound step; false but for 1's.
    DC_ROUTINE(0x232fe0, "EastKingEventKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x232ff8: goto read;
        case 0x23305c: goto textures;
        case 0x2330d8: goto stopped;
        case 0x2330f4: goto started;
        case 0x233108: goto loaded;
        case 0x233138: goto synced;
        case 0x233158: goto faded;
        case 0x233164: goto end;
        case 0x233180: goto answer;
        case 0x233198: goto waiting;
        case 0x233214: goto end;
        case 0x233250: goto back;
        case 0x23331c: goto out;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        if (call.callGuest(8, 0x13ece0, 0x232ff8)) // ReadBG
            return;
    read:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sh(world().eastKing.state);
        r[3].ud[0] = 4;
        switch (static_cast<int64_t>(r[4].ud[0]))
        {
        case 4: goto state4;
        case 3: r[2].ud[0] = 3; goto state3;
        case 2: r[2].ud[0] = 2; goto state2;
        case 1: r[2].ud[0] = 1; goto state1;
        case 0: r[2].ud[0] = 1; goto state0;
        default: r[2].ud[0] = 1; goto end;
        }
    state0:
        world().eastKing.frames += 1;
        r[2].ud[0] = sx(world().eastKing.frames);
        if (call.callGuest(8, 0x232830, 0x23305c)) // EastKingTextureEnter
            return;
    textures:
        r[2].ud[0] = sx(world().eastKing.frames);
        if (!(static_cast<int64_t>(r[2].ud[0]) < 65))
        {
            r[2].ud[0] = sh(world().eastKingMsg.level);
            r[2].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 128 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sh(world().eastKing.ready);
                if (r[2].ud[0] != 0)
                {
                    world().eastKing.state = 2;
                    world().eastKing.frames = 0;
                    r[2].ud[0] = 1;
                    world().eastKingMsg.shown = 1;
                    goto end;
                state1:
                    r[3].ud[0] = sx(world().eastKing.frames);
                    r[2].ud[0] = 0x32;
                    if (r[3].ud[0] == 0x32)
                        if (call.callGuest(8, 0x159ba0, 0x2330d8)) // SndBgmStop
                            return;
                stopped:
                    r[3].ud[0] = sx(world().eastKing.frames);
                    r[2].ud[0] = 0x3a;
                    if (r[3].ud[0] == 0x3a)
                    {
                        if (call.callGuest(8, 0x13ecc0, 0x2330f4)) // StartReadBG
                            return;
                    started:
                        r[4].ud[0] = sh(world().eastKingPrevBgm);
                        r[5].ud[0] = sx(world().eastKingBgmBuffer);
                        r[6].ud[0] = sx(call.sp() + 0x2c);
                        if (call.callGuest(8, 0x1599f0, 0x233108)) // SndBgmLoadBG
                            return;
                    }
                loaded:
                    world().eastKing.frames += 1;
                    r[2].ud[0] = sx(world().eastKing.frames);
                    r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 65 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x159ab0, 0x233138)) // SndBgmSyncBG
                            return;
                    synced:
                        if (r[2].ud[0] == 0)
                        {
                            r[16].ud[0] = 1;
                            r[5].ud[0] = sh(world().eastKingBgmVol);
                            r[4].ud[0] = 0x3c;
                            r[6] = {};
                            if (call.callGuest(8, 0x159e40, 0x233158)) // SndBgmFadeIn
                                return;
                        faded:
                            r[4] = {};
                            if (call.callGuest(8, 0x159b30, 0x233164)) // SndBgmPlay
                                return;
                            goto end;
                        state2:
                            r[4].ud[0] = sx(kPad);
                            r[5].ud[0] = 0x40;
                            if (call.callGuest(8, 0x12b870, 0x233180)) // CGamePad::Down
                                return;
                        answer:
                            if (r[2].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(kMes);
                                if (call.callGuest(8, 0x14e080, 0x233198)) // ClsMes::State
                                    return;
                            waiting:
                                r[6].ud[0] = 3;
                                if (r[2].ud[0] == 3)
                                {
                                    r[2].ud[0] = sh(world().eastKingMsg.message);
                                    r[5].ud[0] = sx(r[2].uw[0] + 1);
                                    r[3].ud[0] = sh(world().eastKing.which);
                                    r[2].ud[0] = sx(0x295648 + r[3].uw[0]);
                                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0]}));
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x64);
                                    r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                    r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < static_cast<int64_t>(r[5].ud[0]) ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 1;
                                        world().eastKing.state = 1;
                                        world().eastKing.frames = 0;
                                        r[4].ud[0] = 0x5a;
                                        r[5] = {};
                                        if (call.callGuest(8, 0x159f10, 0x233214)) // SndBgmFadeOut
                                            return;
                                        goto end;
                                    }
                                    world().eastKing.state = 3;
                                    world().eastKing.frames = 0;
                                    world().eastKingMsg.shown = 0;
                                    goto end;
                                }
                            }
                            r[4].ud[0] = sx(kPad);
                            r[5].ud[0] = 0x20;
                            if (call.callGuest(8, 0x12b870, 0x233250))
                                return;
                        back:
                            if (r[2].ud[0] != 0)
                            {
                                world().eastKing.frames = 0;
                                r[2].ud[0] = 1;
                                world().eastKing.state = 1;
                                goto end;
                            state3:
                                world().eastKing.frames += 1;
                                r[2].ud[0] = sh(world().eastKingMsg.level);
                                if (!(static_cast<int64_t>(r[2].ud[0]) > 0))
                                {
                                    world().eastKing.state = 4;
                                    world().eastKingMsg.level = 0;
                                    world().eastKingMsg.message += 1;
                                    r[2].ud[0] = sh(world().eastKingMsg.message);
                                    world().eastKing.frames = 0;
                                    r[2].ud[0] = 1;
                                    world().eastKingMsg.shown = 1;
                                    goto end;
                                state4:
                                    world().eastKing.frames += 1;
                                    r[2].ud[0] = sh(world().eastKingMsg.level);
                                    r[2].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 128 ? 1 : 0;
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 2;
                                        world().eastKing.state = 2;
                                        world().eastKing.frames = 0;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    end:
        if (call.callGuest(8, kSndStep, 0x23331c))
            return;
    out:
        r[2] = r[16];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x232fe0, 0x232ff8, 0x23305c, 0x2330d8, 0x2330f4, 0x233108, 0x233138, 0x233158, 0x233164, 0x233180,
               0x233198, 0x233214, 0x233250, 0x23331c);

    // void InitEastKingEvent(int which, int *record, uchar *buffer): its pack (the language's eastk/st<which+1>.pak)
    // read whole into the buffer (aligned), the music's buffer after it (aligned, + 256), the music playing kept and
    // the event's music (22) loaded there from the pack. The event's record: not ready, the first word of record,
    // which, state 0 at count 0, the answers at 100 (which + 1), the rest 0; the game flag 230 + which set once.
    DC_ROUTINE(0x232e30, "InitEastKingEvent__FiPiP1", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x232e5c: goto path;
        case 0x232e70: goto joined;
        case 0x232e84: goto named;
        case 0x232e9c: goto aligned;
        case 0x232eac: goto started;
        case 0x232ec4: goto loading;
        case 0x232ecc: goto read;
        case 0x232ef8: goto bgmAligned;
        case 0x232f04: goto playing;
        case 0x232f1c: goto bgmLoaded;
        case 0x232f98: goto flag;
        case 0x232fbc: goto out;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[18] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x22ba50, 0x232e5c)) // GetPathReadDifferntLang
            return;
    path:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29f298); // "eastk/st%d.pak"
        if (call.callGuest(8, 0x1052f0, 0x232e70)) // strcat
            return;
    joined:
        r[6].ud[0] = sx(r[17].uw[0] + 1);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        if (call.callGuest(8, 0x105058, 0x232e84)) // sprintf over its own format
            return;
    named:
        world().eastKing.buffer = r[18].uw[0];
        r[4].ud[0] = sx(world().eastKing.buffer);
        if (call.callGuest(8, kAlign, 0x232e9c)) // MenuCalcBufAlignment
            return;
    aligned:
        world().eastKing.buffer = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x232eac)) // StartReadBG
            return;
    started:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(world().eastKing.buffer);
        r[6].ud[0] = sx(call.sp() + 0x8c);
        if (call.callGuest(8, 0x13eab0, 0x232ec4)) // LoadFileBG
            return;
    loading:
        if (call.callGuest(8, 0x13ece0, 0x232ecc)) // ReadBG
            return;
    read:
        r[2].ud[0] = sx(word(call, call.sp() + 0x8c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(world().eastKing.buffer);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x100);
        w.eastKingBgmBuffer = r[2].uw[0];
        r[4].ud[0] = sx(w.eastKingBgmBuffer);
        if (call.callGuest(8, kAlign, 0x232ef8))
            return;
    bgmAligned:
        w.eastKingBgmBuffer = r[2].uw[0];
        if (call.callGuest(8, 0x159d10, 0x232f04)) // SndGetBgmNo
            return;
    playing:
        w.eastKingPrevBgm = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 0x16;
        r[5].ud[0] = sx(w.eastKingBgmBuffer);
        r[6].ud[0] = sx(call.sp() + 0x8c);
        if (call.callGuest(8, 0x1599f0, 0x232f1c)) // SndBgmLoadBG
            return;
    bgmLoaded:
        world().eastKing.ready = 0;
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        world().eastKing.argument = r[2].uw[0];
        world().eastKing.which = static_cast<uint16_t>(r[17].uw[0]);
        world().eastKing.state = 0;
        world().eastKing.frames = 0;
        r[4].ud[0] = sh(world().eastKing.which);
        r[3].ud[0] = sx((r[4].uw[0] << 2) + r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + 0x64);
        world().eastKingMsg.message = static_cast<uint16_t>(r[2].uw[0]);
        world().eastKingMsg.half02 = 0;
        world().eastKingMsg.level = 0;
        world().eastKingMsg.shown = 0;
        r[1].ud[0] = 0x1db0000; // the record's page, as the original leaves it (at)
        r[5].ud[0] = sx(r[4].uw[0] + 0xe6);
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x158200, 0x232f98)) // CSaveData::GetGameFlag
            return;
    flag:
        if (r[2].ud[0] != 0)
            goto out;
        r[2].ud[0] = sh(world().eastKing.which);
        r[5].ud[0] = sx(r[2].uw[0] + 0xe6);
        r[4].ud[0] = sx(world().saveDataPtr);
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x158280, 0x232fbc)) // CSaveData::SetGameFlag
            return;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x232e30, 0x232e5c, 0x232e70, 0x232e84, 0x232e9c, 0x232eac, 0x232ec4, 0x232ecc, 0x232ef8, 0x232f04,
               0x232f1c, 0x232f98, 0x232fbc);

    // EastKingMsgDraw(): it calls ClsMes::MakeMesWin, MenuTextureReload, GetMenuCommonPutXY, ClsMes::Step,
    // ClsMes::DrawMesWin.
    DC_ROUTINE(0x232c60, "EastKingMsgDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x232cb0: goto L232cb0;
        case 0x232cc0: goto L232cc0;
        case 0x232db4: goto L232db4;
        case 0x232de0: goto L232de0;
        case 0x232df0: goto L232df0;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.ready));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(eastKingMsgCls(call.ram).mesId);
            r[1].ud[0] = 0x1db0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.message));
            if (r[2].ud[0] != r[5].ud[0])
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.shown));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da9080;
                    if (call.callGuest(8, 0x150550, 0x232cb0)) // ClsMes::MakeMesWin
                        return;
                }
            }
        }
    L232cb0:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(eastKingMsgCls(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x232cc0)) // MenuTextureReload
            return;
    L232cc0:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.state));
        r[3].ud[0] = 3;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 4;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        if (r[4].ud[0] != 0)
                        {
                            goto L232d48;
                        }
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.ready));
                        if (r[3].ud[0] == 0)
                            goto L232d48;
                    }
                }
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.level));
                r[3].ud[0] = sx(r[3].uw[0] + 0x2);
                r[1].ud[0] = 0x1db0000;
                world().eastKingMsg.level = static_cast<uint16_t>(r[3].uw[0]);
                goto L232d48;
            }
        }
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.level));
        r[3].ud[0] = sx(r[3].uw[0] - 0x2);
        r[1].ud[0] = 0x1db0000;
        world().eastKingMsg.level = static_cast<uint16_t>(r[3].uw[0]);
    L232d48:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.level));
        if (sd(r[3].ud[0]) < 0)
        {
            r[1].ud[0] = 0x1db0000;
            world().eastKingMsg.level = static_cast<uint16_t>(0);
        }
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.level));
        r[1].ud[0] = sd(r[3].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x80;
            r[1].ud[0] = 0x1db0000;
            world().eastKingMsg.level = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.ready));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(eastKingMsgCls(call.ram).cellW);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = 0x14c;
            r[5].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da9080;
            if (call.callGuest(8, 0x22c0d0, 0x232db4)) // GetMenuCommonPutXY
                return;
        L232db4:
            r[2].ud[0] = 0x132;
            r[1].ud[0] = 0x1db0000;
            eastKingMsgCls(call.ram).y = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.level));
            r[1].ud[0] = 0x1db0000;
            eastKingMsgCls(call.ram).alpha = r[2].uw[0];
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da9080;
            if (call.callGuest(8, 0x14dd90, 0x232de0)) // ClsMes::Step
                return;
        L232de0:
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da9080;
            if (call.callGuest(8, 0x153310, 0x232df0)) // ClsMes::DrawMesWin
                return;
        }
    L232df0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x232c60, 0x232cb0, 0x232cc0, 0x232db4, 0x232de0, 0x232df0);
}
