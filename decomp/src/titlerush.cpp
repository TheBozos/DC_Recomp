// The title overlay's "rush" mode (the opening's attract run): RushInit sets the run up (the data buffers, the
// follow camera, the render info, the sound with its sets and music, the script, a fade in) and RushLoop runs a frame
// of it until START or the script ends it, then waits out the reads, fades to black and stops the sound. The ending
// flag, its frame count and a word RushInit sets left guest RAM for the native world (world.h: rush...); the other
// words it sets are read by the title's draw routines. SoundProcess plays the rush's sounds (its statics: world.h:
// rushBgmPlayed...), MotionProcess moves its characters (world.h: rushMotionCue, rushScriptFrames).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kWaitLoading = 0x153f70, kSetDataBuffer = 0x125a90, kCamera = 0x1e2e680, kFade = 0x1e2e970,
                           kScript = 0x1e2e9c0, kDataLoad = 0x1dcb2b0, kReadBGSync = 0x13ee30, kSndStep = 0x159350;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    // void RushInit(): wait_now_loading_vsync; InitializeDataBuffer; SetDataBuffer for 0x1E3D020 (0x77A10),
    // 0x1E50AC0 (30000), 0x1DEFEB0 (0x3F7A0), 0x1E50AD0 (30000), 0x1E50AE0 (10000), 0x2AB030 (250000);
    // SetPacketReadBuffer(50000, 0x57E40); the follow camera (distance 80, height 0, follow 0, 0, 0, a step);
    // MGSetRenderInfo(800, 6, 65535); a wait; SndInitialize(4, 30, 4, 5), the sound's read buffer (readBuffer),
    // sound set 0x135, no ambience, voice set 0, the music's start with tune 25; a wait; the reads started, 0x1E2E9DC
    // and 0x1E2E9E0 cleared, DataLoad; a wait; the script (0x1DDFE60) loaded; the fade at 128 going out. Then the
    // run's words: not ending, 0 frames, gp - 0x6444 set, the title's spin from gp - 0x7EEC (1.57), its menu shown,
    // the title's fade, its wait, Atla's light pulse and scene A's once-only thunder cleared.
    DC_OVERLAY_ROUTINE(title, 0x1dc8c50, "RushInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        // SetDataBuffer(alloc, size): the six buffers, their return sites, and v0 as the original leaves it (the
        // size's lui, else the address's).
        static constexpr uint32_t kBuffers[6][4] = {
            {0x1e3d020, 0x77a10, 0x1dc8c80, 0x70000},   {0x1e50ac0, 0x7530, 0x1dc8c94, 0x1e50000},
            {0x1defeb0, 0x3f7a0, 0x1dc8cac, 0x30000},   {0x1e50ad0, 0x7530, 0x1dc8cc0, 0x1e50000},
            {0x1e50ae0, 0x2710, 0x1dc8cd4, 0x1e50000}, {0x2ab030, 0x3d090, 0x1dc8cec, 0x30000}};
        uint32_t buffer = 0;
        switch (call.from)
        {
        case 0x1dc8c60: goto waited;
        case 0x1dc8c68: goto buffers;
        case 0x1dc8c80: buffer = 1; goto buffers;
        case 0x1dc8c94: buffer = 2; goto buffers;
        case 0x1dc8cac: buffer = 3; goto buffers;
        case 0x1dc8cc0: buffer = 4; goto buffers;
        case 0x1dc8cd4: buffer = 5; goto buffers;
        case 0x1dc8cec: goto packets;
        case 0x1dc8d00: goto distance;
        case 0x1dc8d18: goto height;
        case 0x1dc8d2c: goto follow;
        case 0x1dc8d4c: goto step;
        case 0x1dc8d60: goto render;
        case 0x1dc8d88: goto waited2;
        case 0x1dc8d90: goto sound;
        case 0x1dc8da8: goto soundBuffer;
        case 0x1dc8db4: goto soundSet;
        case 0x1dc8dc0: goto ambience;
        case 0x1dc8dcc: goto voices;
        case 0x1dc8dd8: goto music;
        case 0x1dc8de0: goto tune;
        case 0x1dc8dec: goto waited3;
        case 0x1dc8df4: goto reads;
        case 0x1dc8dfc: goto started;
        case 0x1dc8e14: goto loaded;
        case 0x1dc8e1c: goto script;
        case 0x1dc8e34: goto fade;
        case 0x1dc8e4c: goto fadeOut;
        case 0x1dc8e68: goto done;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, kWaitLoading, 0x1dc8c60))
            return;
    waited:
        if (call.callGuest(8, 0x125990, 0x1dc8c68)) // InitializeDataBuffer
            return;
    buffers:
        for (; buffer < 6; ++buffer)
        {
            r[4].ud[0] = sx(kBuffers[buffer][0]);
            r[5].ud[0] = kBuffers[buffer][1];
            r[2].ud[0] = kBuffers[buffer][3];
            if (call.callGuest(8, kSetDataBuffer, kBuffers[buffer][2]))
                return;
        }
    packets:
        r[4].ud[0] = 0xc350;
        r[2].ud[0] = 0x50000;
        r[5].ud[0] = 0x57e40;
        if (call.callGuest(8, 0x125ae0, 0x1dc8d00)) // SetPacketReadBuffer
            return;
    distance:
        r[2].ud[0] = 0x42a00000;
        f[12] = 0x42a00000; // 80
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        if (call.callGuest(8, 0x124b70, 0x1dc8d18)) // CCameraFollow::SetDistance
            return;
    height:
        f[12] = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        if (call.callGuest(8, 0x124bb0, 0x1dc8d2c)) // CCameraFollow::SetHeight
            return;
    follow:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        if (call.callGuest(8, 0x124ae0, 0x1dc8d4c)) // CCameraFollow::SetFollow
            return;
    step:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kCamera);
        r[5] = {};
        if (call.callGuest(8, 0x1247d0, 0x1dc8d60)) // CCameraFollow::Step
            return;
    render:
        r[2].ud[0] = 0x44480000;
        f[12] = 0x44480000; // 800
        r[2].ud[0] = 0x40c00000;
        f[13] = 0x40c00000; // 6
        r[2].ud[0] = 0xffff;
        f[0] = 0xffff;
        f[14] = bozo::ps2f::fromInt(f[0]);
        if (call.callGuest(8, 0x12d6e0, 0x1dc8d88)) // MGSetRenderInfo
            return;
    waited2:
        if (call.callGuest(8, kWaitLoading, 0x1dc8d90))
            return;
    sound:
        r[4].ud[0] = 4;
        r[5].ud[0] = 0x1e;
        r[6] = r[4];
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x159200, 0x1dc8da8)) // SndInitialize
            return;
    soundBuffer:
        r[4].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x159630, 0x1dc8db4)) // SndSetReadBuffer
            return;
    soundSet:
        r[4].ud[0] = 0x135;
        if (call.callGuest(8, 0x15a4f0, 0x1dc8dc0)) // SndSoundLoad
            return;
    ambience:
        r[4] = {};
        if (call.callGuest(8, 0x15b110, 0x1dc8dcc)) // SndAmbientPlay
            return;
    voices:
        r[4] = {};
        if (call.callGuest(8, 0x15b3f0, 0x1dc8dd8)) // SndVoiceLoad
            return;
    music:
        if (call.callGuest(8, 0x159930, 0x1dc8de0)) // SndBgmInit
            return;
    tune:
        r[4].ud[0] = 0x19;
        if (call.callGuest(8, 0x159960, 0x1dc8dec)) // SndBgmLoad
            return;
    waited3:
        if (call.callGuest(8, kWaitLoading, 0x1dc8df4))
            return;
    reads:
        if (call.callGuest(8, 0x13ecc0, 0x1dc8dfc)) // StartReadBG
            return;
    started:
        r[1].ud[0] = 0x1e30000;
        titleScript(call.ram).dataLoad = 0;
        r[1].ud[0] = 0x1e30000;
        titleScript(call.ram).initAct = 0;
        if (call.callGuest(8, kDataLoad, 0x1dc8e14))
            return;
    loaded:
        if (call.callGuest(8, kWaitLoading, 0x1dc8e1c))
            return;
    script:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kScript);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfe60);
        if (call.callGuest(8, 0x1dabd80, 0x1dc8e34)) // CScript::Load
            return;
    fade:
        r[2].ud[0] = 0x43000000;
        f[12] = 0x43000000; // 128
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kFade);
        if (call.callGuest(8, 0x1dad220, 0x1dc8e4c)) // CDispFade::FadeInit
            return;
    fadeOut:
        r[2].ud[0] = 0x43000000;
        f[12] = 0x43000000;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kFade);
        r[5] = {};
        if (call.callGuest(8, 0x1dad1e0, 0x1dc8e68)) // CDispFade::FadeOutStart
            return;
    done:
        w.rushEnding = 0;
        w.rushFrames = 0;
        r[3].ud[0] = 1;
        w.rushWord = 1;
        f[0] = gpWord(call, -0x7eec);
        w.titleSpin = f[0];
        w.titleMenuShown = 1;
        w.titleStartAlpha = 0;
        w.titleStartWait = 0;
        w.atraLightPhase = 0;
        w.titleThunderOnce = 0;
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc8c50, 0x1dc8c60, 0x1dc8c68, 0x1dc8c80, 0x1dc8c94, 0x1dc8cac, 0x1dc8cc0, 0x1dc8cd4,
                       0x1dc8cec, 0x1dc8d00, 0x1dc8d18, 0x1dc8d2c, 0x1dc8d4c, 0x1dc8d60, 0x1dc8d88, 0x1dc8d90,
                       0x1dc8da8, 0x1dc8db4, 0x1dc8dc0, 0x1dc8dcc, 0x1dc8dd8, 0x1dc8de0, 0x1dc8dec, 0x1dc8df4,
                       0x1dc8dfc, 0x1dc8e14, 0x1dc8e1c, 0x1dc8e34, 0x1dc8e4c, 0x1dc8e68);
    DC_OVERLAY_WAITS(title, 0x1dc8c50);

    // bool RushLoop(): the reads served, the script stepped, DataLoad, the motion, the draw, the fade's in and out,
    // the sound. START (unless already ending), once the reads are in, starts a fade out over 8 frames and the
    // music's fade (SndBgmFadeOut(32, 0)): ending. Ending, the frames count up by 8 to 128, then the reads waited
    // out, the screen black (0x12E090(0, 0, 0, 128)), the SEs, music and ambience stopped, a sound step, and true.
    // The script's end (0x1E2E9D0) does the same without the count. Else a sound step, and false.
    DC_OVERLAY_ROUTINE(title, 0x1dc8eb0, "RushLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        // The end's return sites (the reads' wait, its loop head, black, the SEs, the music, the ambience, the step):
        // after the frame count, or at the script's end.
        static constexpr uint32_t kEnd[7] = {0x1dc8fb8, 0x1dc8fb0, 0x1dc8fe0, 0x1dc8fe8, 0x1dc8ff0, 0x1dc8ff8,
                                             0x1dc9000};
        static constexpr uint32_t kScriptEnd[7] = {0x1dc9024, 0x1dc901c, 0x1dc904c, 0x1dc9054, 0x1dc905c, 0x1dc9064,
                                                   0x1dc906c};
        const uint32_t *end = kEnd;
        switch (call.from)
        {
        case 0x1dc8ec0: goto served;
        case 0x1dc8ed0: goto stepped;
        case 0x1dc8ed8: goto loaded;
        case 0x1dc8ee0: goto moved;
        case 0x1dc8ee8: goto drawn;
        case 0x1dc8efc: goto fadedIn;
        case 0x1dc8f10: goto fadedOut;
        case 0x1dc8f18: goto sounded;
        case 0x1dc8f38: goto start;
        case 0x1dc8f40: goto sync;
        case 0x1dc8f48: goto synced;
        case 0x1dc8f6c: goto fading;
        case 0x1dc8f84: goto ending;
        case 0x1dc8fb0: goto endSync;
        case 0x1dc8fb8: goto endSynced;
        case 0x1dc8fe0: goto black;
        case 0x1dc8fe8: goto silent;
        case 0x1dc8ff0: goto musicStopped;
        case 0x1dc8ff8: goto ambienceStopped;
        case 0x1dc9000: goto ended;
        case 0x1dc901c: end = kScriptEnd; goto endSync;
        case 0x1dc9024: end = kScriptEnd; goto endSynced;
        case 0x1dc904c: end = kScriptEnd; goto black;
        case 0x1dc9054: end = kScriptEnd; goto silent;
        case 0x1dc905c: end = kScriptEnd; goto musicStopped;
        case 0x1dc9064: end = kScriptEnd; goto ambienceStopped;
        case 0x1dc906c: goto ended;
        case 0x1dc9080: goto running;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x13ece0, 0x1dc8ec0)) // ReadBG
            return;
    served:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kScript);
        if (call.callGuest(8, 0x1dabee0, 0x1dc8ed0)) // CScript::Step
            return;
    stepped:
        if (call.callGuest(8, kDataLoad, 0x1dc8ed8))
            return;
    loaded:
        if (call.callGuest(8, 0x1dc90a0, 0x1dc8ee0)) // MotionProcess
            return;
    moved:
        if (call.callGuest(8, 0x1dc9e70, 0x1dc8ee8)) // DrawProcess
            return;
    drawn:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kFade);
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x1dad430, 0x1dc8efc)) // CDispFade::FadeIn
            return;
    fadedIn:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kFade);
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x1dad250, 0x1dc8f10)) // CDispFade::FadeOut
            return;
    fadedOut:
        if (call.callGuest(8, 0x1dca1c0, 0x1dc8f18)) // SoundProcess
            return;
    sounded:
        r[2].ud[0] = w.rushEnding;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = 0x800;
            if (call.callGuest(8, 0x12b870, 0x1dc8f38)) // CGamePad::Down
                return;
        start:
            if (r[2].ud[0] != 0)
            {
            sync:
                if (call.callGuest(8, kReadBGSync, 0x1dc8f48))
                    return;
            synced:
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dc8f40))
                        return;
                    goto sync;
                }
                r[2].ud[0] = 0x41000000;
                f[12] = 0x41000000; // 8
                r[2].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(kFade);
                r[5] = {};
                if (call.callGuest(8, 0x1dad1e0, 0x1dc8f6c)) // CDispFade::FadeOutStart
                    return;
            fading:
                r[2].ud[0] = 1;
                w.rushEnding = 1;
                r[4].ud[0] = 0x20;
                r[5] = {};
                if (call.callGuest(8, 0x159f10, 0x1dc8f84)) // SndBgmFadeOut
                    return;
            }
        }
    ending:
        r[2].ud[0] = w.rushEnding;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.rushFrames);
            r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 8);
                w.rushFrames = r[2].uw[0];
                goto scriptEnd;
            }
        }
        else
        {
        scriptEnd:
            r[1].ud[0] = 0x1e30000;
            r[2].ud[0] = titleScript(call.ram).halted;
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, kSndStep, 0x1dc9080))
                    return;
                goto running;
            }
            end = kScriptEnd;
        }
    endSync:
        if (call.callGuest(8, kReadBGSync, end[0]))
            return;
    endSynced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, end[1]))
                return;
            goto endSync;
        }
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x43000000;
        f[15] = 0x43000000; // 128
        if (call.callGuest(8, 0x12e090, end[2]))
            return;
    black:
        if (call.callGuest(8, 0x15a450, end[3])) // SndStopAllSe
            return;
    silent:
        if (call.callGuest(8, 0x159ba0, end[4])) // SndBgmStop
            return;
    musicStopped:
        if (call.callGuest(8, 0x15b190, end[5])) // SndAmbientStop
            return;
    ambienceStopped:
        if (call.callGuest(8, kSndStep, end[6]))
            return;
    ended:
        r[2].ud[0] = 1;
        goto out;
    running:
        r[2] = {};
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc8eb0, 0x1dc8ec0, 0x1dc8ed0, 0x1dc8ed8, 0x1dc8ee0, 0x1dc8ee8, 0x1dc8efc, 0x1dc8f10,
                       0x1dc8f18, 0x1dc8f38, 0x1dc8f40, 0x1dc8f48, 0x1dc8f6c, 0x1dc8f84, 0x1dc8fb0, 0x1dc8fb8,
                       0x1dc8fe0, 0x1dc8fe8, 0x1dc8ff0, 0x1dc8ff8, 0x1dc9000, 0x1dc901c, 0x1dc9024, 0x1dc904c,
                       0x1dc9054, 0x1dc905c, 0x1dc9064, 0x1dc906c, 0x1dc9080);
    DC_OVERLAY_WAITS(title, 0x1dc8eb0);

    // void SoundProcess(): the rush's sounds each frame. A pending fade (0x1E2EFA4) fades the music out (SndBgmFadeOut
    // 0x40). In mode 0 (0x1E2E9D8) the music starts once the script (0x1E2E9C0) reaches step 1 (SndBgmPlay 0); mode 9
    // stops the ambience once. Running (the character's speed at 0x1E4C6E0 above 10, mode 0 or 7): a step sound (0x15A
    // at its frame, every 33 frames) in mode 0, a foot sound (0x176) at its bone's frame 10 (mode 0) or 20 (mode 7),
    // five frames apart. Then by the script's step (4..19, the jump table 0x1DDFF60) the cues at the motion's frames
    // (SndSePlay, volumes, stops), five frames apart. The five statics and their guards left guest RAM for the native
    // world (world.h: rushBgmPlayed, rushAmbientStopped, rushStepTimer, rushFootWait, rushCueWait).
    DC_OVERLAY_ROUTINE(title, 0x1dca1c0, "SoundProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dca1ec: goto L1dca1ec;
        case 0x1dca248: goto L1dca248;
        case 0x1dca29c: goto L1dca29c;
        case 0x1dca33c: goto L1dca33c;
        case 0x1dca354: goto L1dca354;
        case 0x1dca38c: goto L1dca38c;
        case 0x1dca490: goto L1dca490;
        case 0x1dca4a4: goto L1dca4a4;
        case 0x1dca4d4: goto L1dca4d4;
        case 0x1dca514: goto L1dca514;
        case 0x1dca568: goto L1dca568;
        case 0x1dca57c: goto L1dca57c;
        case 0x1dca5ac: goto L1dca5ac;
        case 0x1dca5ec: goto L1dca5ec;
        case 0x1dca654: goto L1dca654;
        case 0x1dca68c: goto L1dca68c;
        case 0x1dca6d4: goto L1dca6d4;
        case 0x1dca970: goto L1dca970;
        case 0x1dcaea0: goto L1dcaea0;
        case 0x1dca9c4: goto L1dca9c4;
        case 0x1dcaabc: goto L1dcaabc;
        case 0x1dcab3c: goto L1dcab3c;
        case 0x1dcab94: goto L1dcab94;
        case 0x1dcabc4: goto L1dcabc4;
        case 0x1dcad0c: goto L1dcad0c;
        case 0x1dcada0: goto L1dcada0;
        case 0x1dcade4: goto L1dcade4;
        case 0x1dca6ac: goto L1dca6ac;
        case 0x1dca6c4: goto L1dca6c4;
        case 0x1dca6f4: goto L1dca6f4;
        case 0x1dca708: goto L1dca708;
        case 0x1dca730: goto L1dca730;
        case 0x1dca758: goto L1dca758;
        case 0x1dca780: goto L1dca780;
        case 0x1dca7a8: goto L1dca7a8;
        case 0x1dca7d0: goto L1dca7d0;
        case 0x1dca7e4: goto L1dca7e4;
        case 0x1dca80c: goto L1dca80c;
        case 0x1dca834: goto L1dca834;
        case 0x1dca85c: goto L1dca85c;
        case 0x1dca884: goto L1dca884;
        case 0x1dca8ac: goto L1dca8ac;
        case 0x1dca8c0: goto L1dca8c0;
        case 0x1dca8e8: goto L1dca8e8;
        case 0x1dca8fc: goto L1dca8fc;
        case 0x1dca910: goto L1dca910;
        case 0x1dca938: goto L1dca938;
        case 0x1dca960: goto L1dca960;
        case 0x1dca990: goto L1dca990;
        case 0x1dca9b4: goto L1dca9b4;
        case 0x1dca9e4: goto L1dca9e4;
        case 0x1dcaa0c: goto L1dcaa0c;
        case 0x1dcaa34: goto L1dcaa34;
        case 0x1dcaa5c: goto L1dcaa5c;
        case 0x1dcaa84: goto L1dcaa84;
        case 0x1dcaaac: goto L1dcaaac;
        case 0x1dcaadc: goto L1dcaadc;
        case 0x1dcab04: goto L1dcab04;
        case 0x1dcab2c: goto L1dcab2c;
        case 0x1dcab5c: goto L1dcab5c;
        case 0x1dcab84: goto L1dcab84;
        case 0x1dcabb4: goto L1dcabb4;
        case 0x1dcabe4: goto L1dcabe4;
        case 0x1dcabf8: goto L1dcabf8;
        case 0x1dcac20: goto L1dcac20;
        case 0x1dcac48: goto L1dcac48;
        case 0x1dcac70: goto L1dcac70;
        case 0x1dcac98: goto L1dcac98;
        case 0x1dcacc0: goto L1dcacc0;
        case 0x1dcacd4: goto L1dcacd4;
        case 0x1dcacfc: goto L1dcacfc;
        case 0x1dcad2c: goto L1dcad2c;
        case 0x1dcad54: goto L1dcad54;
        case 0x1dcad7c: goto L1dcad7c;
        case 0x1dcad90: goto L1dcad90;
        case 0x1dcadc0: goto L1dcadc0;
        case 0x1dcadd4: goto L1dcadd4;
        case 0x1dcae04: goto L1dcae04;
        case 0x1dcae2c: goto L1dcae2c;
        case 0x1dcae54: goto L1dcae54;
        case 0x1dcae78: goto L1dcae78;
        case 0x1dcae88: goto L1dcae88;
        default: break;
        }
        call.open(0x110, saves);
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).musicFadeOut);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = 0x40;
            r[5] = {};
            if (call.callGuest(8, 0x159f10, 0x1dca1ec))
                return;
        L1dca1ec:
            r[1].ud[0] = 0x1e30000;
            titleScript(call.ram).musicFadeOut = 0;
        }
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).act);
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sb(w.rushBgmPlayedSet);
            if (r[3].ud[0] == 0)
            {
                w.rushBgmPlayed = 0;
                r[3].ud[0] = 1;
                w.rushBgmPlayedSet = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[1].ud[0] = 0x1e30000;
            r[6].ud[0] = sx(titleScript(call.ram).step);
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
                goto L1dca258;
            r[3].ud[0] = sx(w.rushBgmPlayed);
            if (r[3].ud[0] == 0)
            {
                r[4] = {};
                if (call.callGuest(8, 0x159b30, 0x1dca248))
                    return;
            L1dca248:
                r[3].ud[0] = 1;
                w.rushBgmPlayed = r[3].uw[0];
                goto L1dca25c;
            L1dca258:
                w.rushBgmPlayed = 0;
            }
        }
    L1dca25c:
        r[3].ud[0] = sb(w.rushAmbientStoppedSet);
        if (r[3].ud[0] == 0)
        {
            w.rushAmbientStopped = 0;
            r[3].ud[0] = 1;
            w.rushAmbientStoppedSet = static_cast<uint8_t>(r[3].uw[0]);
        }
        r[1].ud[0] = 0x1e30000;
        r[6].ud[0] = sx(titleScript(call.ram).act);
        r[3].ud[0] = 9;
        if (r[6].ud[0] != r[3].ud[0])
            goto L1dca2ac;
        r[3].ud[0] = sx(w.rushAmbientStopped);
        if (r[3].ud[0] == 0)
        {
            if (call.callGuest(8, 0x15b190, 0x1dca29c))
                return;
        L1dca29c:
            r[3].ud[0] = 1;
            w.rushAmbientStopped = r[3].uw[0];
            goto L1dca2b0;
        L1dca2ac:
            w.rushAmbientStopped = 0;
        }
    L1dca2b0:
        r[3].ud[0] = sb(w.rushStepTimerSet);
        if (r[3].ud[0] == 0)
        {
            w.rushStepTimer = 0;
            r[3].ud[0] = 1;
            w.rushStepTimerSet = static_cast<uint8_t>(r[3].uw[0]);
        }
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).act);
        if (r[3].ud[0] != 0)
            goto L1dca3b4;
        r[6].ud[0] = sx(world().titleSceneSlot);
        r[3].ud[0] = 0x11b0;
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
        r[3].ud[0] = 0x1e50000;
        r[3].ud[0] = 0x1e4c6e0;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        f[1] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x41200000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dca3b4;
        }
        r[3].ud[0] = sx(w.rushStepTimer);
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = 0x1e4c4ac;
            r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddfea0;
            if (call.callGuest(8, 0x128700, 0x1dca33c))
                return;
        L1dca33c:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x20);
                if (call.callGuest(8, 0x1281b0, 0x1dca354))
                    return;
            L1dca354:
                f[0] = word(call, call.sp() + 0x50);
                word(call, call.sp() + 0x60) = f[0];
                f[0] = word(call, call.sp() + 0x54);
                word(call, call.sp() + 0x64) = f[0];
                f[0] = word(call, call.sp() + 0x58);
                word(call, call.sp() + 0x68) = f[0];
                r[2].ud[0] = 0x42c80000;
                f[12] = r[2].uw[0];
                r[2].ud[0] = 0x447a0000;
                f[13] = r[2].uw[0];
                r[4].ud[0] = 0x15a;
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x15a820, 0x1dca38c))
                    return;
            }
        }
    L1dca38c:
        r[3].ud[0] = sx(w.rushStepTimer);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        w.rushStepTimer = r[3].uw[0];
        r[3].ud[0] = sx(w.rushStepTimer);
        r[1].ud[0] = sd(r[3].ud[0]) < 33 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            w.rushStepTimer = 0;
            goto L1dca3b8;
        L1dca3b4:
            w.rushStepTimer = 0;
        }
    L1dca3b8:
        r[1].ud[0] = 0x1e30000;
        r[7].ud[0] = sx(titleScript(call.ram).act);
        if (r[7].ud[0] == 0)
        {
            r[6].ud[0] = sx(world().titleSceneSlot);
            r[3].ud[0] = 0x11b0;
            r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
            r[3].ud[0] = 0x1e50000;
            r[3].ud[0] = 0x1e4c6e0;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            f[1] = word(call, r[3].uw[0]);
            r[3].ud[0] = 0x41200000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dca444;
            }
        }
        r[3].ud[0] = 7;
        if (r[7].ud[0] == r[3].ud[0])
        {
            r[6].ud[0] = sx(world().titleSceneSlot);
            r[3].ud[0] = 0x11b0;
            r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[3].uw[0]);
            r[3].ud[0] = 0x1e50000;
            r[3].ud[0] = 0x1e4c6e0;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            f[1] = word(call, r[3].uw[0]);
            r[3].ud[0] = 0x41200000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dca60c;
            }
        L1dca444:
            r[2].ud[0] = sb(w.rushFootWaitSet);
            if (r[2].ud[0] == 0)
            {
                w.rushFootWait = 0;
                r[2].ud[0] = 1;
                w.rushFootWaitSet = static_cast<uint8_t>(r[2].uw[0]);
            }
            if (r[7].ud[0] == 0)
            {
                r[3].ud[0] = sx(world().titleSceneSlot);
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1e50000;
                r[2].ud[0] = 0x1e4c4ac;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1ddfe70;
                if (call.callGuest(8, 0x128700, 0x1dca490))
                    return;
            L1dca490:
                r[16] = r[2];
                r[1].ud[0] = 0x1df0000;
                f[12] = opChara(call.ram, 1).motionFrame;
                if (call.callGuest(8, 0x1110b0, 0x1dca4a4))
                    return;
            L1dca4a4:
                r[3].ud[0] = sx(w.rushFootWait);
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 0xa;
                    if (r[2].ud[0] != r[3].ud[0])
                        goto L1dca60c;
                    if (r[16].ud[0] != 0)
                    {
                        r[4] = r[16];
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x1281b0, 0x1dca4d4))
                            return;
                    L1dca4d4:
                        f[0] = word(call, call.sp() + 0xa0);
                        word(call, call.sp() + 0xb0) = f[0];
                        f[0] = word(call, call.sp() + 0xa4);
                        word(call, call.sp() + 0xb4) = f[0];
                        f[0] = word(call, call.sp() + 0xa8);
                        word(call, call.sp() + 0xb8) = f[0];
                        r[2].ud[0] = 0xbb8;
                        f[0] = r[2].uw[0];
                        f[13] = bozo::ps2f::fromInt(f[0]);
                        r[2].ud[0] = 0x43fa0000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = 0x176;
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x15a820, 0x1dca514))
                            return;
                    }
                L1dca514:
                    r[3].ud[0] = 5;
                    w.rushFootWait = r[3].uw[0];
                    goto L1dca60c;
                }
                if (sd(r[3].ud[0]) <= 0)
                    goto L1dca60c;
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                w.rushFootWait = r[3].uw[0];
                goto L1dca60c;
            }
            r[3].ud[0] = sx(world().titleSceneSlot);
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e50000;
            r[2].ud[0] = 0x1e4c4ac;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddfea8;
            if (call.callGuest(8, 0x128700, 0x1dca568))
                return;
        L1dca568:
            r[16] = r[2];
            r[1].ud[0] = 0x1df0000;
            f[12] = opChara(call.ram, 0).motionFrame;
            if (call.callGuest(8, 0x1110b0, 0x1dca57c))
                return;
        L1dca57c:
            r[3].ud[0] = sx(w.rushFootWait);
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 0x14;
                if (r[2].ud[0] != r[3].ud[0])
                    goto L1dca60c;
                if (r[16].ud[0] != 0)
                {
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x1281b0, 0x1dca5ac))
                        return;
                L1dca5ac:
                    f[0] = word(call, call.sp() + 0xf0);
                    word(call, call.sp() + 0x100) = f[0];
                    f[0] = word(call, call.sp() + 0xf4);
                    word(call, call.sp() + 0x104) = f[0];
                    f[0] = word(call, call.sp() + 0xf8);
                    word(call, call.sp() + 0x108) = f[0];
                    r[2].ud[0] = 0x43fa0000;
                    f[12] = r[2].uw[0];
                    r[2].ud[0] = 0xbb8;
                    f[0] = r[2].uw[0];
                    f[13] = bozo::ps2f::fromInt(f[0]);
                    r[4].ud[0] = 0x176;
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x15a820, 0x1dca5ec))
                        return;
                }
            L1dca5ec:
                r[3].ud[0] = 5;
                w.rushFootWait = r[3].uw[0];
                goto L1dca60c;
            }
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                w.rushFootWait = r[3].uw[0];
            }
        }
    L1dca60c:
        r[3].ud[0] = sb(w.rushCueWaitSet);
        if (r[3].ud[0] == 0)
        {
            w.rushCueWait = 0;
            r[3].ud[0] = 1;
            w.rushCueWaitSet = static_cast<uint8_t>(r[3].uw[0]);
        }
        r[3].ud[0] = sx(w.rushCueWait);
        if (r[3].ud[0] != 0)
            goto L1dcae98;
        r[3].ud[0] = sx(world().titleSceneSlot);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e50000;
        r[2].ud[0] = 0x1e4c6e0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1dca654))
            return;
    L1dca654:
        r[16] = r[2];
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).step);
        r[5].ud[0] = sx(r[3].uw[0] - 0x4);
        r[1].ud[0] = r[5].ud[0] < 0x10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1ddff60;
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dca68c: goto L1dca68c;
                case 0x1dca6d4: goto L1dca6d4;
                case 0x1dca970: goto L1dca970;
                case 0x1dcaea0: goto L1dcaea0;
                case 0x1dca9c4: goto L1dca9c4;
                case 0x1dcaabc: goto L1dcaabc;
                case 0x1dcab3c: goto L1dcab3c;
                case 0x1dcab94: goto L1dcab94;
                case 0x1dcabc4: goto L1dcabc4;
                case 0x1dcad0c: goto L1dcad0c;
                case 0x1dcada0: goto L1dcada0;
                case 0x1dcade4: goto L1dcade4;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dca68c:
            r[3].ud[0] = 0x1e;
            if (r[16].ud[0] == r[3].ud[0])
            {
                r[4].ud[0] = 0x36;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dca6ac))
                    return;
            L1dca6ac:
                r[2].ud[0] = 0x3f400000;
                f[12] = r[2].uw[0];
                r[4].ud[0] = 0x36;
                r[5] = {};
                if (call.callGuest(8, 0x15aab0, 0x1dca6c4))
                    return;
            L1dca6c4:
                r[3].ud[0] = 5;
                w.rushCueWait = r[3].uw[0];
                goto L1dcaea0;
            L1dca6d4:
                r[3].ud[0] = 0xa;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x36;
                    f[12] = gpWord(call, -0x7e08);
                    r[5] = {};
                    if (call.callGuest(8, 0x15aab0, 0x1dca6f4))
                        return;
                L1dca6f4:
                    r[4].ud[0] = 0x268;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca708))
                        return;
                L1dca708:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x11;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x269;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca730))
                        return;
                L1dca730:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x17;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x25e;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca758))
                        return;
                L1dca758:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x1f;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x25f;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca780))
                        return;
                L1dca780:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x2e;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x9b;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca7a8))
                        return;
                L1dca7a8:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x32;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x1a6;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca7d0))
                        return;
                L1dca7d0:
                    r[4].ud[0] = 0x193;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca7e4))
                        return;
                L1dca7e4:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x35;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x262;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca80c))
                        return;
                L1dca80c:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x3e;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x25f;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca834))
                        return;
                L1dca834:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x41;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x99;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca85c))
                        return;
                L1dca85c:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x61;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x25e;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca884))
                        return;
                L1dca884:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x71;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x190;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca8ac))
                        return;
                L1dca8ac:
                    r[4].ud[0] = 0x269;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca8c0))
                        return;
                L1dca8c0:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x77;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x191;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca8e8))
                        return;
                L1dca8e8:
                    r[4].ud[0] = 0x1a4;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca8fc))
                        return;
                L1dca8fc:
                    r[4].ud[0] = 0xa0;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca910))
                        return;
                L1dca910:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x7c;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x264;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca938))
                        return;
                L1dca938:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                }
                r[3].ud[0] = 0x82;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x26a;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1dca960))
                        return;
                L1dca960:
                    r[3].ud[0] = 5;
                    w.rushCueWait = r[3].uw[0];
                    goto L1dcaea0;
                L1dca970:
                    r[3].ud[0] = 0x2f;
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = 0x159;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1dca990))
                            return;
                    L1dca990:
                        r[3].ud[0] = 0xa;
                        w.rushCueWait = r[3].uw[0];
                    }
                    r[3].ud[0] = 0x7c;
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = 0x36;
                        r[5] = {};
                        if (call.callGuest(8, 0x15a8b0, 0x1dca9b4))
                            return;
                    L1dca9b4:
                        r[3].ud[0] = 5;
                        w.rushCueWait = r[3].uw[0];
                        goto L1dcaea0;
                    L1dca9c4:
                        r[3].ud[0] = 0x14;
                        if (r[16].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 0x18b;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dca9e4))
                                return;
                        L1dca9e4:
                            r[3].ud[0] = 5;
                            w.rushCueWait = r[3].uw[0];
                        }
                        r[3].ud[0] = 0x25;
                        if (r[16].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 0x9b;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dcaa0c))
                                return;
                        L1dcaa0c:
                            r[3].ud[0] = 5;
                            w.rushCueWait = r[3].uw[0];
                        }
                        r[3].ud[0] = 0x39;
                        if (r[16].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 0x190;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dcaa34))
                                return;
                        L1dcaa34:
                            r[3].ud[0] = 4;
                            w.rushCueWait = r[3].uw[0];
                        }
                        r[3].ud[0] = 0x3c;
                        if (r[16].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 0xa0;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dcaa5c))
                                return;
                        L1dcaa5c:
                            r[3].ud[0] = 5;
                            w.rushCueWait = r[3].uw[0];
                        }
                        r[3].ud[0] = 0x47;
                        if (r[16].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 0x9b;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dcaa84))
                                return;
                        L1dcaa84:
                            r[3].ud[0] = 5;
                            w.rushCueWait = r[3].uw[0];
                        }
                        r[3].ud[0] = 0x56;
                        if (r[16].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = 0x18c;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dcaaac))
                                return;
                        L1dcaaac:
                            r[3].ud[0] = 5;
                            w.rushCueWait = r[3].uw[0];
                            goto L1dcaea0;
                        L1dcaabc:
                            r[3].ud[0] = 0x8c;
                            if (r[16].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = 0x6d2;
                                r[5].ud[0] = sx(0xffffffff);
                                r[6] = {};
                                if (call.callGuest(8, 0x15a6b0, 0x1dcaadc))
                                    return;
                            L1dcaadc:
                                r[3].ud[0] = 0xa;
                                w.rushCueWait = r[3].uw[0];
                            }
                            r[3].ud[0] = 0x91;
                            if (r[16].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = 0x6d2;
                                r[5].ud[0] = sx(0xffffffff);
                                r[6] = {};
                                if (call.callGuest(8, 0x15a6b0, 0x1dcab04))
                                    return;
                            L1dcab04:
                                r[3].ud[0] = 0xa;
                                w.rushCueWait = r[3].uw[0];
                            }
                            r[3].ud[0] = 0x9e;
                            if (r[16].ud[0] == r[3].ud[0])
                            {
                                r[4].ud[0] = 0x6db;
                                r[5].ud[0] = sx(0xffffffff);
                                r[6] = {};
                                if (call.callGuest(8, 0x15a6b0, 0x1dcab2c))
                                    return;
                            L1dcab2c:
                                r[3].ud[0] = 0xa;
                                w.rushCueWait = r[3].uw[0];
                                goto L1dcaea0;
                            L1dcab3c:
                                r[3].ud[0] = 0x75;
                                if (r[16].ud[0] == r[3].ud[0])
                                {
                                    r[4].ud[0] = 0x6d3;
                                    r[5].ud[0] = sx(0xffffffff);
                                    r[6] = {};
                                    if (call.callGuest(8, 0x15a6b0, 0x1dcab5c))
                                        return;
                                L1dcab5c:
                                    r[3].ud[0] = 0xa;
                                    w.rushCueWait = r[3].uw[0];
                                }
                                r[3].ud[0] = 0xa0;
                                if (r[16].ud[0] == r[3].ud[0])
                                {
                                    r[4].ud[0] = 0x6d5;
                                    r[5].ud[0] = sx(0xffffffff);
                                    r[6] = {};
                                    if (call.callGuest(8, 0x15a6b0, 0x1dcab84))
                                        return;
                                L1dcab84:
                                    r[3].ud[0] = 0xa;
                                    w.rushCueWait = r[3].uw[0];
                                    goto L1dcaea0;
                                L1dcab94:
                                    r[3].ud[0] = 0x57;
                                    if (r[16].ud[0] == r[3].ud[0])
                                    {
                                        r[4].ud[0] = 0x168;
                                        r[5].ud[0] = sx(0xffffffff);
                                        r[6] = {};
                                        if (call.callGuest(8, 0x15a6b0, 0x1dcabb4))
                                            return;
                                    L1dcabb4:
                                        r[3].ud[0] = 3;
                                        w.rushCueWait = r[3].uw[0];
                                        goto L1dcaea0;
                                    L1dcabc4:
                                        r[3].ud[0] = 0xa;
                                        if (r[16].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = 0x16a;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcabe4))
                                                return;
                                        L1dcabe4:
                                            r[4].ud[0] = 0x16e;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcabf8))
                                                return;
                                        L1dcabf8:
                                            r[3].ud[0] = 5;
                                            w.rushCueWait = r[3].uw[0];
                                        }
                                        r[3].ud[0] = 0x12;
                                        if (r[16].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = 0x16c;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcac20))
                                                return;
                                        L1dcac20:
                                            r[3].ud[0] = 5;
                                            w.rushCueWait = r[3].uw[0];
                                        }
                                        r[3].ud[0] = 0x28;
                                        if (r[16].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = 0x16b;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcac48))
                                                return;
                                        L1dcac48:
                                            r[3].ud[0] = 5;
                                            w.rushCueWait = r[3].uw[0];
                                        }
                                        r[3].ud[0] = 0x34;
                                        if (r[16].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = 0x16c;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcac70))
                                                return;
                                        L1dcac70:
                                            r[3].ud[0] = 5;
                                            w.rushCueWait = r[3].uw[0];
                                        }
                                        r[3].ud[0] = 0x48;
                                        if (r[16].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = 0x171;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcac98))
                                                return;
                                        L1dcac98:
                                            r[3].ud[0] = 5;
                                            w.rushCueWait = r[3].uw[0];
                                        }
                                        r[3].ud[0] = 0x58;
                                        if (r[16].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = 0x16d;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcacc0))
                                                return;
                                        L1dcacc0:
                                            r[4].ud[0] = 0x172;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcacd4))
                                                return;
                                        L1dcacd4:
                                            r[3].ud[0] = 5;
                                            w.rushCueWait = r[3].uw[0];
                                        }
                                        r[3].ud[0] = 0x5e;
                                        if (r[16].ud[0] == r[3].ud[0])
                                        {
                                            r[4].ud[0] = 0x170;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1dcacfc))
                                                return;
                                        L1dcacfc:
                                            r[3].ud[0] = 5;
                                            w.rushCueWait = r[3].uw[0];
                                            goto L1dcaea0;
                                        L1dcad0c:
                                            r[3].ud[0] = 2;
                                            if (r[16].ud[0] == r[3].ud[0])
                                            {
                                                r[4].ud[0] = 0x6c9;
                                                r[5].ud[0] = sx(0xffffffff);
                                                r[6] = {};
                                                if (call.callGuest(8, 0x15a6b0, 0x1dcad2c))
                                                    return;
                                            L1dcad2c:
                                                r[3].ud[0] = 3;
                                                w.rushCueWait = r[3].uw[0];
                                            }
                                            r[3].ud[0] = 0x28;
                                            if (r[16].ud[0] == r[3].ud[0])
                                            {
                                                r[4].ud[0] = 0x6bf;
                                                r[5].ud[0] = sx(0xffffffff);
                                                r[6] = {};
                                                if (call.callGuest(8, 0x15a6b0, 0x1dcad54))
                                                    return;
                                            L1dcad54:
                                                r[3].ud[0] = 3;
                                                w.rushCueWait = r[3].uw[0];
                                            }
                                            r[3].ud[0] = 0x46;
                                            if (r[16].ud[0] == r[3].ud[0])
                                            {
                                                r[4].ud[0] = 0x6c9;
                                                r[5].ud[0] = sx(0xffffffff);
                                                r[6] = {};
                                                if (call.callGuest(8, 0x15a6b0, 0x1dcad7c))
                                                    return;
                                            L1dcad7c:
                                                r[4].ud[0] = 0x6c1;
                                                r[5].ud[0] = sx(0xffffffff);
                                                r[6] = {};
                                                if (call.callGuest(8, 0x15a6b0, 0x1dcad90))
                                                    return;
                                            L1dcad90:
                                                r[3].ud[0] = 3;
                                                w.rushCueWait = r[3].uw[0];
                                                goto L1dcaea0;
                                            L1dcada0:
                                                r[3].ud[0] = 2;
                                                if (r[16].ud[0] == r[3].ud[0])
                                                {
                                                    r[4].ud[0] = 0x12c;
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    r[6] = {};
                                                    if (call.callGuest(8, 0x15a6b0, 0x1dcadc0))
                                                        return;
                                                L1dcadc0:
                                                    r[4].ud[0] = 0x12e;
                                                    r[5].ud[0] = sx(0xffffffff);
                                                    r[6] = {};
                                                    if (call.callGuest(8, 0x15a6b0, 0x1dcadd4))
                                                        return;
                                                L1dcadd4:
                                                    r[3].ud[0] = 5;
                                                    w.rushCueWait = r[3].uw[0];
                                                    goto L1dcaea0;
                                                L1dcade4:
                                                    r[3].ud[0] = 0x1a;
                                                    if (r[16].ud[0] == r[3].ud[0])
                                                    {
                                                        r[4].ud[0] = 0x131;
                                                        r[5].ud[0] = sx(0xffffffff);
                                                        r[6] = {};
                                                        if (call.callGuest(8, 0x15a6b0, 0x1dcae04))
                                                            return;
                                                    L1dcae04:
                                                        r[3].ud[0] = 5;
                                                        w.rushCueWait = r[3].uw[0];
                                                    }
                                                    r[3].ud[0] = 0x38;
                                                    if (r[16].ud[0] == r[3].ud[0])
                                                    {
                                                        r[4].ud[0] = 0x131;
                                                        r[5].ud[0] = sx(0xffffffff);
                                                        r[6] = {};
                                                        if (call.callGuest(8, 0x15a6b0, 0x1dcae2c))
                                                            return;
                                                    L1dcae2c:
                                                        r[3].ud[0] = 5;
                                                        w.rushCueWait = r[3].uw[0];
                                                    }
                                                    r[3].ud[0] = 0x56;
                                                    if (r[16].ud[0] == r[3].ud[0])
                                                    {
                                                        r[4].ud[0] = 0x131;
                                                        r[5].ud[0] = sx(0xffffffff);
                                                        r[6] = {};
                                                        if (call.callGuest(8, 0x15a6b0, 0x1dcae54))
                                                            return;
                                                    L1dcae54:
                                                        r[3].ud[0] = 5;
                                                        w.rushCueWait = r[3].uw[0];
                                                    }
                                                    r[3].ud[0] = 0x78;
                                                    if (r[16].ud[0] == r[3].ud[0])
                                                    {
                                                        r[4].ud[0] = 0x12c;
                                                        r[5] = {};
                                                        if (call.callGuest(8, 0x15a8b0, 0x1dcae78))
                                                            return;
                                                    L1dcae78:
                                                        r[4].ud[0] = 0x12e;
                                                        r[5] = {};
                                                        if (call.callGuest(8, 0x15a8b0, 0x1dcae88))
                                                            return;
                                                    L1dcae88:
                                                        r[3].ud[0] = 5;
                                                        w.rushCueWait = r[3].uw[0];
                                                        goto L1dcaea0;
                                                    L1dcae98:
                                                        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                                        w.rushCueWait = r[3].uw[0];
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L1dcaea0:
        call.close(0x110, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dca1c0, 0x1dca1ec, 0x1dca248, 0x1dca29c, 0x1dca33c, 0x1dca354, 0x1dca38c, 0x1dca490,
                              0x1dca4a4, 0x1dca4d4, 0x1dca514, 0x1dca568, 0x1dca57c, 0x1dca5ac, 0x1dca5ec, 0x1dca654,
                              0x1dca68c, 0x1dca6d4, 0x1dca970, 0x1dcaea0, 0x1dca9c4, 0x1dcaabc, 0x1dcab3c, 0x1dcab94,
                              0x1dcabc4, 0x1dcad0c, 0x1dcada0, 0x1dcade4, 0x1dca6ac, 0x1dca6c4, 0x1dca6f4, 0x1dca708,
                              0x1dca730, 0x1dca758, 0x1dca780, 0x1dca7a8, 0x1dca7d0, 0x1dca7e4, 0x1dca80c, 0x1dca834,
                              0x1dca85c, 0x1dca884, 0x1dca8ac, 0x1dca8c0, 0x1dca8e8, 0x1dca8fc, 0x1dca910, 0x1dca938,
                              0x1dca960, 0x1dca990, 0x1dca9b4, 0x1dca9e4, 0x1dcaa0c, 0x1dcaa34, 0x1dcaa5c, 0x1dcaa84,
                              0x1dcaaac, 0x1dcaadc, 0x1dcab04, 0x1dcab2c, 0x1dcab5c, 0x1dcab84, 0x1dcabb4, 0x1dcabe4,
                              0x1dcabf8, 0x1dcac20, 0x1dcac48, 0x1dcac70, 0x1dcac98, 0x1dcacc0, 0x1dcacd4, 0x1dcacfc,
                              0x1dcad2c, 0x1dcad54, 0x1dcad7c, 0x1dcad90, 0x1dcadc0, 0x1dcadd4, 0x1dcae04, 0x1dcae2c,
                              0x1dcae54, 0x1dcae78, 0x1dcae88);

    // void MotionProcess(): one frame of the rush's motions. The fade by the script's request (CDispFade's fade in
    // or out), the characters' motions stepped by the script (0x1E2E9C0) and the scene's tables (0x1E4C6E0, 0x11B0
    // an entry, by titleSceneSlot), the models placed and framed; the motion's cue frame (rushMotionCue, a function
    // static): at frames 12, 17, 52 and 111 one set of the light's values, at 119 another, else the kept ones; while
    // the script is at step 19 its frames counted (rushScriptFrames, a static): at 0 and 330 the camera's light reset
    // (0x138FB0, 0x139150), at 330 and 331 the light's switch. Its statics left guest RAM for the native world
    // (world.h: rushMotionCue, rushScriptFrames and their guard bytes).
    DC_OVERLAY_ROUTINE(title, 0x1dc90a0, "MotionProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1dc9114: goto L1dc9114;
        case 0x1dc9140: goto L1dc9140;
        case 0x1dc916c: goto L1dc916c;
        case 0x1dc9198: goto L1dc9198;
        case 0x1dc91b0: goto L1dc91b0;
        case 0x1dc91bc: goto L1dc91bc;
        case 0x1dc91d0: goto L1dc91d0;
        case 0x1dc930c: goto L1dc930c;
        case 0x1dc92ec: goto L1dc92ec;
        case 0x1dc9330: goto L1dc9330;
        case 0x1dc9590: goto L1dc9590;
        case 0x1dc95ec: goto L1dc95ec;
        case 0x1dc961c: goto L1dc961c;
        case 0x1dc9638: goto L1dc9638;
        case 0x1dc9654: goto L1dc9654;
        case 0x1dc9670: goto L1dc9670;
        case 0x1dc968c: goto L1dc968c;
        case 0x1dc96a8: goto L1dc96a8;
        case 0x1dc96c4: goto L1dc96c4;
        case 0x1dc96e0: goto L1dc96e0;
        case 0x1dc96fc: goto L1dc96fc;
        case 0x1dc9718: goto L1dc9718;
        case 0x1dc9630: goto L1dc9630;
        case 0x1dc964c: goto L1dc964c;
        case 0x1dc9668: goto L1dc9668;
        case 0x1dc9684: goto L1dc9684;
        case 0x1dc96a0: goto L1dc96a0;
        case 0x1dc96bc: goto L1dc96bc;
        case 0x1dc96d8: goto L1dc96d8;
        case 0x1dc96f4: goto L1dc96f4;
        case 0x1dc9710: goto L1dc9710;
        case 0x1dc972c: goto L1dc972c;
        case 0x1dc9778: goto L1dc9778;
        case 0x1dc9788: goto L1dc9788;
        case 0x1dc97bc: goto L1dc97bc;
        case 0x1dc9858: goto L1dc9858;
        case 0x1dc9894: goto L1dc9894;
        case 0x1dc9908: goto L1dc9908;
        case 0x1dc9924: goto L1dc9924;
        case 0x1dc9940: goto L1dc9940;
        case 0x1dc9958: goto L1dc9958;
        case 0x1dc9968: goto L1dc9968;
        case 0x1dc9998: goto L1dc9998;
        case 0x1dc99b0: goto L1dc99b0;
        case 0x1dc97ec: goto L1dc97ec;
        case 0x1dc9a1c: goto L1dc9a1c;
        case 0x1dc9a40: goto L1dc9a40;
        case 0x1dc9a5c: goto L1dc9a5c;
        case 0x1dc9a6c: goto L1dc9a6c;
        case 0x1dc9a7c: goto L1dc9a7c;
        case 0x1dc9a8c: goto L1dc9a8c;
        case 0x1dc9aac: goto L1dc9aac;
        case 0x1dc9acc: goto L1dc9acc;
        case 0x1dc9ae0: goto L1dc9ae0;
        case 0x1dc9b30: goto L1dc9b30;
        case 0x1dc9b4c: goto L1dc9b4c;
        case 0x1dc9b5c: goto L1dc9b5c;
        case 0x1dc9b6c: goto L1dc9b6c;
        case 0x1dc9b7c: goto L1dc9b7c;
        case 0x1dc9b9c: goto L1dc9b9c;
        case 0x1dc9bbc: goto L1dc9bbc;
        case 0x1dc9bd0: goto L1dc9bd0;
        case 0x1dc9c0c: goto L1dc9c0c;
        case 0x1dc9d44: goto L1dc9d44;
        case 0x1dc9d64: goto L1dc9d64;
        case 0x1dc9db8: goto L1dc9db8;
        case 0x1dc9dd8: goto L1dc9dd8;
        default: break;
        }
        call.open(0x100, saves);
        r[1].ud[0] = 0x1e30000;
        r[3].ud[0] = sx(titleScript(call.ram).fadeRequest);
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 3;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L1dc91a0;
                    }
                    r[2].ud[0] = 0x1e30000;
                    r[4].ud[0] = 0x1e2e970;
                    r[1].ud[0] = 0x1e30000;
                    f[12] = titleScript(call.ram).fadeTime;
                    r[5] = {};
                    if (call.callGuest(8, 0x1dad200, 0x1dc9114)) // FadeInStart__9CDispFadeFfi
                        return;
                L1dc9114:
                    r[1].ud[0] = 0x1e30000;
                    titleScript(call.ram).fadeRequest = 0;
                    goto L1dc91a0;
                }
                r[2].ud[0] = 0x1e30000;
                r[4].ud[0] = 0x1e2e970;
                r[1].ud[0] = 0x1e30000;
                f[12] = titleScript(call.ram).fadeTime;
                r[5] = {};
                if (call.callGuest(8, 0x1dad1e0, 0x1dc9140)) // FadeOutStart__9CDispFadeFfi
                    return;
            L1dc9140:
                r[1].ud[0] = 0x1e30000;
                titleScript(call.ram).fadeRequest = 0;
                goto L1dc91a0;
            }
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = 0x1e2e970;
            r[1].ud[0] = 0x1e30000;
            f[12] = titleScript(call.ram).fadeTime;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x1dad200, 0x1dc916c)) // FadeInStart__9CDispFadeFfi
                return;
        L1dc916c:
            r[1].ud[0] = 0x1e30000;
            titleScript(call.ram).fadeRequest = 0;
        }
        else
        {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = 0x1e2e970;
            r[1].ud[0] = 0x1e30000;
            f[12] = titleScript(call.ram).fadeTime;
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x1dad1e0, 0x1dc9198)) // FadeOutStart__9CDispFadeFfi
                return;
        L1dc9198:
            r[1].ud[0] = 0x1e30000;
            titleScript(call.ram).fadeRequest = 0;
        }
    L1dc91a0:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2e970;
        if (call.callGuest(8, 0x1dad240, 0x1dc91b0)) // GetRate__9CDispFadeFv
            return;
    L1dc91b0:
        f[12] = f[0];
        if (call.callGuest(8, 0x111240, 0x1dc91bc))
            return;
    L1dc91bc:
        r[3].ud[0] = 0x40600000;
        r[4].ud[0] = r[3].ud[0] << 32;
        r[5] = r[2];
        if (call.callGuest(8, 0x1000c0, 0x1dc91d0))
            return;
    L1dc91d0:
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(titleScript(call.ram).act);
            r[3].ud[0] = 9;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[1].ud[0] = 0x1e30000;
                r[2].ud[0] = titleScript(call.ram).motionReading;
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1e30000;
                    r[4].ud[0] = sx(titleScript(call.ram).motionStart);
                    r[1].ud[0] = 0x1e50000;
                    titleMotionInfo(call.ram).firstFrame = r[4].uw[0];
                    r[1].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(titleScript(call.ram).motionEnd);
                    r[1].ud[0] = 0x1e50000;
                    titleMotionInfo(call.ram).length = r[2].uw[0];
                    r[1].ud[0] = 0x1e30000;
                    f[0] = titleScript(call.ram).motionSpeed;
                    r[1].ud[0] = 0x1e50000;
                    titleMotionInfo(call.ram).speed = f[0];
                    r[1].ud[0] = 0x1e30000;
                    r[3].ud[0] = sx(titleScript(call.ram).word04);
                    r[1].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(titleScript(call.ram).step);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(world().titleSceneSlot);
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        world().titleSceneSlot = r[2].uw[0];
                    }
                    f[0] = r[4].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    r[3].ud[0] = sx(world().titleSceneSlot);
                    r[2].ud[0] = 0x11b0;
                    r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1e50000;
                    r[2].ud[0] = 0x1e4c6e0;
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    word(call, r[2].uw[0]) = f[0];
                    r[2].ud[0] = 0x1e30000;
                    r[3].ud[0] = 0x1e2e680;
                    r[2].ud[0] = 0x1e50000;
                    r[2].ud[0] = 0x1e4c700;
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    word(call, r[2].uw[0]) = r[3].uw[0];
                    r[1].ud[0] = 0x1e30000;
                    titleScript(call.ram).motionReading = static_cast<uint8_t>(0);
                }
                r[3].ud[0] = sx(world().titleSceneSlot);
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1e50000;
                r[2].ud[0] = 0x1e4c6e0;
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                f[1] = word(call, r[3].uw[0]);
                r[1].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(titleScript(call.ram).motionEnd);
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc92e0;
                }
                word(call, r[3].uw[0]) = f[0];
            L1dc92e0:
                r[16] = {};
                goto L1dc9310;
            L1dc92ec:
                r[2].ud[0] = sx(r[16].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = 0x1e20000;
                r[2].ud[0] = 0x1e1c520;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1661e0, 0x1dc930c))
                    return;
            L1dc930c:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1dc9310:
                r[2].ud[0] = sx(world().opObjAnimeCount);
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dc92ec))
                        return;
                    goto L1dc92ec;
                }
                r[2] = {};
                goto L1dc953c;
            L1dc9330:
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[4].ud[0] = 0x1e30000;
                r[4].ud[0] = 0x1e2e9f0;
                r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[4].ud[0] = byte(call, r[4].uw[0]);
                if (r[4].ud[0] != 0)
                {
                    r[4].ud[0] = 0x1e30000;
                    r[4].ud[0] = 0x1e2e9f8;
                    r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[8].ud[0] = sx(word(call, r[4].uw[0]));
                    r[5].ud[0] = sx(0xffffffff);
                    if (r[8].ud[0] != r[5].ud[0])
                    {
                        r[5].ud[0] = 0x11b0;
                        r[7].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
                        r[5].ud[0] = 0x1df0000;
                        r[5].ud[0] = 0x1df0224;
                        r[5].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
                        r[6].ud[0] = sx(word(call, r[5].uw[0]));
                        r[5].ud[0] = 0x1e30000;
                        r[5].ud[0] = 0x1e2e9f4;
                        r[9].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                        r[5].ud[0] = sx(word(call, r[9].uw[0]));
                        r[5].ud[0] = sx(r[5].uw[0] << 4);
                        r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
                        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                        f[0] = r[5].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        r[5].ud[0] = 0x1df0000;
                        r[5].ud[0] = 0x1df01d0;
                        r[5].ud[0] = sx(r[5].uw[0] + r[7].uw[0]);
                        f[0] = word(call, r[5].uw[0]);
                        r[5].ud[0] = 1;
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dc93e0;
                        }
                        r[5] = {};
                    L1dc93e0:
                        if (r[5].ud[0] != 0)
                        {
                            word(call, r[9].uw[0]) = r[8].uw[0];
                            r[5].ud[0] = sx(0xffffffff);
                            word(call, r[4].uw[0]) = r[5].uw[0];
                        }
                    }
                    r[4].ud[0] = 0x1e30000;
                    r[4].ud[0] = 0x1e2ea20;
                    r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    f[1] = word(call, r[4].uw[0]);
                    r[4].ud[0] = 0x11b0;
                    r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
                    r[5].ud[0] = 0x1df0000;
                    r[5].ud[0] = 0x1df01d8;
                    r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                    word(call, r[5].uw[0]) = f[1];
                    r[5].ud[0] = 0x3f800000;
                    f[0] = r[5].uw[0];
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dc94f4;
                    }
                    r[5].ud[0] = 0x1e30000;
                    r[5].ud[0] = 0x1e2e9f4;
                    r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                    r[6].ud[0] = sx(word(call, r[3].uw[0]));
                    r[3].ud[0] = 0x1df0000;
                    r[3].ud[0] = 0x1df0b48;
                    r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(word(call, r[7].uw[0]));
                    if (r[6].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 0x1df0000;
                        r[3].ud[0] = 0x1df0224;
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[5].ud[0] = sx(r[6].uw[0] << 4);
                        r[3].ud[0] = sx(word(call, r[3].uw[0]));
                        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                        f[0] = word(call, r[3].uw[0]);
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        r[3].ud[0] = 0x1df0000;
                        r[3].ud[0] = 0x1df01d0;
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        word(call, r[3].uw[0]) = f[0];
                        word(call, r[7].uw[0]) = r[6].uw[0];
                        r[5].ud[0] = 4;
                        r[3].ud[0] = 0x1df0000;
                        r[3].ud[0] = 0x1df0b44;
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        word(call, r[3].uw[0]) = r[5].uw[0];
                        r[5].ud[0] = 0xffffffffbf800000ull;
                        r[3].ud[0] = 0x1df0000;
                        r[3].ud[0] = 0x1df0b40;
                        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        word(call, r[3].uw[0]) = r[5].uw[0];
                        goto L1dc9538;
                    }
                    word(call, r[7].uw[0]) = r[6].uw[0];
                    r[3].ud[0] = 0x1df0000;
                    r[3].ud[0] = 0x1df0b44;
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    word(call, r[3].uw[0]) = 0;
                    r[5].ud[0] = 0xffffffffbf800000ull;
                    r[3].ud[0] = 0x1df0000;
                    r[3].ud[0] = 0x1df0b40;
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    word(call, r[3].uw[0]) = r[5].uw[0];
                    goto L1dc9538;
                L1dc94f4:
                    r[5].ud[0] = 0x1e30000;
                    r[5].ud[0] = 0x1e2e9f4;
                    r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                    r[5].ud[0] = sx(word(call, r[3].uw[0]));
                    r[3].ud[0] = 0x1df0000;
                    r[3].ud[0] = 0x1df0b48;
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    word(call, r[3].uw[0]) = r[5].uw[0];
                    r[3].ud[0] = 0x1df0000;
                    r[3].ud[0] = 0x1df0b44;
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    word(call, r[3].uw[0]) = 0;
                    r[5].ud[0] = 0xffffffffbf800000ull;
                    r[3].ud[0] = 0x1df0000;
                    r[3].ud[0] = 0x1df0b40;
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    word(call, r[3].uw[0]) = r[5].uw[0];
                }
            L1dc9538:
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            L1dc953c:
                r[3].ud[0] = sd(r[2].ud[0]) < 9 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dc9330))
                        return;
                    goto L1dc9330;
                }
                r[3].ud[0] = sx(world().titleSceneSlot);
                r[2].ud[0] = 0x11b0;
                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1e50000;
                r[2].ud[0] = 0x1e4c3f0;
                r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = 0x1e50000;
                r[2].ud[0] = 0x1e4c4ac;
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                r[5].ud[0] = sx(r[3].uw[0] + 0x2e0);
                r[2].ud[0] = 0x1e50000;
                r[6].ud[0] = 0x1e50ab0;
                r[7].ud[0] = sx(r[3].uw[0] + 0x2f0);
                r[2].ud[0] = 0x1e40000;
                r[8].ud[0] = 0x1e3d030;
                if (call.callGuest(8, 0x148d00, 0x1dc9590))
                    return;
            L1dc9590:
                r[1].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(titleScript(call.ram).act);
                if (r[2].ud[0] == 0)
                {
                    f[0] = gpWord(call, -0x7f64);
                    word(call, call.sp() + 0x50) = f[0];
                    f[0] = gpWord(call, -0x7e34);
                    word(call, call.sp() + 0x58) = f[0];
                    word(call, call.sp() + 0x54) = 0;
                    word(call, call.sp() + 0x5c) = 0;
                }
                else
                {
                    f[0] = gpWord(call, -0x7e34);
                    word(call, call.sp() + 0x50) = f[0];
                    f[0] = gpWord(call, -0x7f64);
                    word(call, call.sp() + 0x58) = f[0];
                    word(call, call.sp() + 0x54) = 0;
                    word(call, call.sp() + 0x5c) = 0;
                }
                r[2].ud[0] = 0x1e40000;
                r[4].ud[0] = 0x1e3ccc0;
                r[5].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x13b480, 0x1dc95ec))
                    return;
            L1dc95ec:
                r[1].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(titleScript(call.ram).act);
                r[1].ud[0] = r[4].ud[0] < 0xa ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1de0000;
                    r[3].ud[0] = 0x1ddff00;
                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                    {
                        const uint32_t target = r[2].uw[0];
                        if (call.checkpoint(8, target))
                            return;
                        if (call.jump(target))
                            return;
                        switch (target)
                        {
                        case 0x1dc961c: goto L1dc961c;
                        case 0x1dc9638: goto L1dc9638;
                        case 0x1dc9654: goto L1dc9654;
                        case 0x1dc9670: goto L1dc9670;
                        case 0x1dc968c: goto L1dc968c;
                        case 0x1dc96a8: goto L1dc96a8;
                        case 0x1dc96c4: goto L1dc96c4;
                        case 0x1dc96e0: goto L1dc96e0;
                        case 0x1dc96fc: goto L1dc96fc;
                        case 0x1dc9718: goto L1dc9718;
                        default: break;
                        }
                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                        return;
                    }
                L1dc961c:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e30);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc9630))
                        return;
                L1dc9630:
                    goto L1dc972c;
                L1dc9638:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e2c);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc964c))
                        return;
                L1dc964c:
                    goto L1dc972c;
                L1dc9654:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e2c);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc9668))
                        return;
                L1dc9668:
                    goto L1dc972c;
                L1dc9670:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e2c);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc9684))
                        return;
                L1dc9684:
                    goto L1dc972c;
                L1dc968c:
                    f[12] = 0;
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    if (call.callGuest(8, 0x13b4b0, 0x1dc96a0))
                        return;
                L1dc96a0:
                    goto L1dc972c;
                L1dc96a8:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e2c);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc96bc))
                        return;
                L1dc96bc:
                    goto L1dc972c;
                L1dc96c4:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e2c);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc96d8))
                        return;
                L1dc96d8:
                    goto L1dc972c;
                L1dc96e0:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e2c);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc96f4))
                        return;
                L1dc96f4:
                    goto L1dc972c;
                L1dc96fc:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7e2c);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc9710))
                        return;
                L1dc9710:
                    goto L1dc972c;
                L1dc9718:
                    r[2].ud[0] = 0x1e40000;
                    r[4].ud[0] = 0x1e3ccc0;
                    f[12] = gpWord(call, -0x7f84);
                    if (call.callGuest(8, 0x13b4b0, 0x1dc972c))
                        return;
                }
            L1dc972c:
                r[1].ud[0] = 0x1e30000;
                r[3].ud[0] = sx(titleScript(call.ram).act);
                r[2].ud[0] = 7;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x1e40000;
                    r[2].ud[0] = 0x1e3ccc0;
                    r[1].ud[0] = 0x1df0000;
                    opChara(call.ram, 1).clothWind = r[2].uw[0];
                }
                else
                {
                    r[2].ud[0] = 0x1e40000;
                    r[2].ud[0] = 0x1e3ccc0;
                    r[1].ud[0] = 0x1df0000;
                    opChara(call.ram, 0).clothWind = r[2].uw[0];
                }
                r[2].ud[0] = 0x1e40000;
                r[4].ud[0] = 0x1e3ccc0;
                if (call.callGuest(8, 0x13b530, 0x1dc9778))
                    return;
            L1dc9778:
                r[3].ud[0] = 0x1de0000;
                r[6].ud[0] = 0x1ddb120;
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[4].ud[0] = 2;
            L1dc9788:
                lq(call.ram, r[6].uw[0], &r[3]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                sq(call.ram, r[5].uw[0], &r[3]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                if (sd(r[4].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1dc9788))
                        return;
                    goto L1dc9788;
                }
                f[3] = word(call, r[6].uw[0]);
                word(call, r[5].uw[0]) = f[3];
                r[3].ud[0] = 0x1de0000;
                r[6].ud[0] = 0x1ddb150;
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[4].ud[0] = 2;
            L1dc97bc:
                lq(call.ram, r[6].uw[0], &r[3]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                sq(call.ram, r[5].uw[0], &r[3]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                if (sd(r[4].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1dc97bc))
                        return;
                    goto L1dc97bc;
                }
                f[3] = word(call, r[6].uw[0]);
                word(call, r[5].uw[0]) = f[3];
                r[17] = {};
                goto L1dc99b4;
            L1dc97ec:
                r[3].ud[0] = sx(r[17].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = 0x1e30000;
                r[3].ud[0] = 0x1e2e9f0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = byte(call, r[3].uw[0]);
                if (r[3].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(titleScript(call.ram).act);
                    if (r[2].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(world().titleSceneSlot);
                        r[2].ud[0] = 0x11b0;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = 0x1e50000;
                        r[2].ud[0] = 0x1e4c4ac;
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[17].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[4].ud[0] = sx(word(call, r[3].uw[0]));
                        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
                        if (call.callGuest(8, 0x128700, 0x1dc9858))
                            return;
                    L1dc9858:
                        r[16] = r[2];
                    }
                    else
                    {
                        r[3].ud[0] = sx(world().titleSceneSlot);
                        r[2].ud[0] = 0x11b0;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = 0x1e50000;
                        r[2].ud[0] = 0x1e4c4ac;
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[17].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[4].ud[0] = sx(word(call, r[3].uw[0]));
                        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x90));
                        if (call.callGuest(8, 0x128700, 0x1dc9894))
                            return;
                    L1dc9894:
                        r[16] = r[2];
                    }
                    if (r[16].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1e30000;
                        r[2].ud[0] = sx(titleScript(call.ram).act);
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1e30000;
                            r[3].ud[0] = sx(titleScript(call.ram).step);
                            r[2].ud[0] = 0x10;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x11;
                                if (r[3].ud[0] != r[2].ud[0])
                                    goto L1dc9948;
                                if (r[17].ud[0] != 0)
                                    goto L1dc9948;
                            }
                        }
                        f[12] = 0;
                        f[13] = f[12];
                        f[14] = f[12];
                        r[2].ud[0] = 0x11b0;
                        r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                        r[2].ud[0] = 0x1df0000;
                        r[2].ud[0] = 0x1defee0;
                        r[19].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                        r[4] = r[19];
                        if (call.callGuest(8, 0x138fb0, 0x1dc9908))
                            return;
                    L1dc9908:
                        f[12] = 0;
                        f[13] = f[12];
                        f[14] = f[12];
                        r[4] = r[19];
                        if (call.callGuest(8, 0x139150, 0x1dc9924))
                            return;
                    L1dc9924:
                        r[2].ud[0] = 0x1df0000;
                        r[2].ud[0] = 0x1deff9c;
                        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0]));
                        r[5] = r[16];
                        if (call.callGuest(8, 0x128180, 0x1dc9940))
                            return;
                    L1dc9940:
                        goto L1dc99b0;
                    L1dc9948:
                        r[4] = r[16];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x1281b0, 0x1dc9958))
                            return;
                    L1dc9958:
                        f[12] = word(call, call.sp() + 0xe0);
                        f[13] = word(call, call.sp() + 0xe8);
                        if (call.callGuest(8, 0x11dd40, 0x1dc9968))
                            return;
                    L1dc9968:
                        r[2].ud[0] = 0x11b0;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                        r[2].ud[0] = 0x1df0000;
                        r[2].ud[0] = 0x1defee0;
                        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        f[12] = 0;
                        f[14] = f[12];
                        r[4] = r[16];
                        f[13] = f[0];
                        if (call.callGuest(8, 0x139150, 0x1dc9998))
                            return;
                    L1dc9998:
                        f[12] = word(call, call.sp() + 0xf0);
                        f[13] = word(call, call.sp() + 0xf4);
                        f[14] = word(call, call.sp() + 0xf8);
                        r[4] = r[16];
                        if (call.callGuest(8, 0x138fb0, 0x1dc99b0))
                            return;
                    }
                }
            L1dc99b0:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1dc99b4:
                r[3].ud[0] = sd(r[17].ud[0]) < 9 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dc97ec))
                        return;
                    goto L1dc97ec;
                }
                r[1].ud[0] = 0x1e30000;
                r[17].ud[0] = sx(titleScript(call.ram).act);
                r[3].ud[0] = 1;
                if (r[17].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 3;
                    if (r[17].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 5;
                        if (r[17].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 7;
                            if (r[17].ud[0] != r[3].ud[0])
                                goto L1dc9ae0;
                        }
                    }
                }
                r[2].ud[0] = 7;
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[1].ud[0] = 0x1df0000;
                    r[4].ud[0] = sx(opChara(call.ram, 0).rootFrame);
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1ddfef0;
                    if (call.callGuest(8, 0x128700, 0x1dc9a1c))
                        return;
                L1dc9a1c:
                    r[16] = r[2];
                }
                else
                {
                    r[1].ud[0] = 0x1df0000;
                    r[4].ud[0] = sx(opChara(call.ram, 1).rootFrame);
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1ddfef0;
                    if (call.callGuest(8, 0x128700, 0x1dc9a40))
                        return;
                L1dc9a40:
                    r[16] = r[2];
                }
                if (r[16].ud[0] != 0)
                {
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x1281b0, 0x1dc9a5c))
                        return;
                L1dc9a5c:
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1dc9a6c))
                        return;
                L1dc9a6c:
                    r[4].ud[0] = sx(call.sp() + 0xd0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1dc9a7c))
                        return;
                L1dc9a7c:
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1dc9a8c))
                        return;
                L1dc9a8c:
                    f[12] = 0;
                    f[13] = f[12];
                    f[14] = f[12];
                    r[2].ud[0] = 0x1e00000;
                    r[4].ud[0] = 0x1df8c60;
                    if (call.callGuest(8, 0x138fb0, 0x1dc9aac))
                        return;
                L1dc9aac:
                    f[12] = 0;
                    f[13] = f[12];
                    f[14] = f[12];
                    r[2].ud[0] = 0x1e00000;
                    r[4].ud[0] = 0x1df8c60;
                    if (call.callGuest(8, 0x139150, 0x1dc9acc))
                        return;
                L1dc9acc:
                    r[1].ud[0] = 0x1e00000;
                    r[4].ud[0] = sx(opChara(call.ram, 8).rootFrame);
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    if (call.callGuest(8, 0x128560, 0x1dc9ae0))
                        return;
                }
            L1dc9ae0:
                r[5].ud[0] = 1;
                if (r[17].ud[0] == r[5].ud[0])
                {
                    r[1].ud[0] = 0x1e30000;
                    r[4].ud[0] = sx(titleScript(call.ram).step);
                    r[3].ud[0] = 5;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[1].ud[0] = 0x1e30000;
                        titleScript(call.ram).entry7On = static_cast<uint8_t>(r[5].uw[0]);
                    }
                    r[1].ud[0] = 0x1e30000;
                    r[3].ud[0] = titleScript(call.ram).entry7On;
                    if (r[3].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1df0000;
                        r[4].ud[0] = sx(opChara(call.ram, 0).rootFrame);
                        r[2].ud[0] = 0x1de0000;
                        r[5].ud[0] = 0x1ddfef8;
                        if (call.callGuest(8, 0x128700, 0x1dc9b30))
                            return;
                    L1dc9b30:
                        r[16] = r[2];
                        if (r[16].ud[0] != 0)
                        {
                            r[4] = r[16];
                            r[5].ud[0] = sx(call.sp() + 0xc0);
                            if (call.callGuest(8, 0x1281b0, 0x1dc9b4c))
                                return;
                        L1dc9b4c:
                            r[4].ud[0] = sx(call.sp() + 0xc0);
                            r[5] = r[4];
                            if (call.callGuest(8, 0x121648, 0x1dc9b5c))
                                return;
                        L1dc9b5c:
                            r[4].ud[0] = sx(call.sp() + 0xd0);
                            r[5] = r[4];
                            if (call.callGuest(8, 0x121648, 0x1dc9b6c))
                                return;
                        L1dc9b6c:
                            r[4].ud[0] = sx(call.sp() + 0xe0);
                            r[5] = r[4];
                            if (call.callGuest(8, 0x121648, 0x1dc9b7c))
                                return;
                        L1dc9b7c:
                            f[12] = 0;
                            f[14] = f[12];
                            f[13] = f[12];
                            r[2].ud[0] = 0x1df0000;
                            r[4].ud[0] = 0x1df7ab0;
                            if (call.callGuest(8, 0x138fb0, 0x1dc9b9c))
                                return;
                        L1dc9b9c:
                            f[12] = 0;
                            f[13] = f[12];
                            f[14] = f[12];
                            r[2].ud[0] = 0x1df0000;
                            r[4].ud[0] = 0x1df7ab0;
                            if (call.callGuest(8, 0x139150, 0x1dc9bbc))
                                return;
                        L1dc9bbc:
                            r[1].ud[0] = 0x1df0000;
                            r[4].ud[0] = sx(opChara(call.ram, 7).rootFrame);
                            r[5].ud[0] = sx(call.sp() + 0xc0);
                            if (call.callGuest(8, 0x128560, 0x1dc9bd0))
                                return;
                        }
                    L1dc9bd0:
                        r[2].ud[0] = sb(w.rushMotionCueSet);
                        if (r[2].ud[0] == 0)
                        {
                            w.rushMotionCue = 0;
                            r[2].ud[0] = 1;
                            w.rushMotionCueSet = static_cast<uint8_t>(r[2].uw[0]);
                        }
                        r[3].ud[0] = sx(world().titleSceneSlot);
                        r[2].ud[0] = 0x11b0;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = 0x1e50000;
                        r[2].ud[0] = 0x1e4c6e0;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        f[12] = word(call, r[2].uw[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1dc9c0c))
                            return;
                    L1dc9c0c:
                        r[4].ud[0] = sx(w.rushMotionCue);
                        if (r[4].ud[0] != r[2].ud[0])
                        {
                            r[3].ud[0] = 0xc;
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 0x11;
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    r[3].ud[0] = 0x34;
                                    if (r[2].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 0x6f;
                                        if (r[2].ud[0] != r[3].ud[0])
                                            goto L1dc9c7c;
                                    }
                                }
                            }
                            r[1].ud[0] = 0x1e30000;
                            titleScript(call.ram).entry7Motion = 0;
                            r[1].ud[0] = 0x1e00000;
                            opChara(call.ram, 7).motionNo = 0;
                            r[3].ud[0] = 4;
                            r[1].ud[0] = 0x1e00000;
                            opChara(call.ram, 7).motionFlags = r[3].uw[0];
                            r[3].ud[0] = 0xffffffffbf800000ull;
                            r[1].ud[0] = 0x1e00000;
                            opChara(call.ram, 7).motionOverride = r[3].uw[0];
                            w.rushMotionCue = r[2].uw[0];
                            goto L1dc9cf0;
                        }
                    L1dc9c7c:
                        if (r[4].ud[0] != r[2].ud[0])
                        {
                            r[3].ud[0] = 0x77;
                            if (r[2].ud[0] == r[3].ud[0])
                            {
                                r[3].ud[0] = 1;
                                r[1].ud[0] = 0x1e30000;
                                titleScript(call.ram).entry7Motion = r[3].uw[0];
                                r[1].ud[0] = 0x1e00000;
                                opChara(call.ram, 7).motionNo = r[3].uw[0];
                                r[3].ud[0] = 4;
                                r[1].ud[0] = 0x1e00000;
                                opChara(call.ram, 7).motionFlags = r[3].uw[0];
                                r[3].ud[0] = 0xffffffffbf800000ull;
                                r[1].ud[0] = 0x1e00000;
                                opChara(call.ram, 7).motionOverride = r[3].uw[0];
                                w.rushMotionCue = r[2].uw[0];
                                goto L1dc9cf0;
                            }
                        }
                        r[1].ud[0] = 0x1e30000;
                        r[3].ud[0] = sx(titleScript(call.ram).entry7Motion);
                        r[1].ud[0] = 0x1e00000;
                        opChara(call.ram, 7).motionNo = r[3].uw[0];
                        r[3].ud[0] = 2;
                        r[1].ud[0] = 0x1e00000;
                        opChara(call.ram, 7).motionFlags = r[3].uw[0];
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x1e00000;
                        opChara(call.ram, 7).motionOverride = r[3].uw[0];
                    }
                }
            L1dc9cf0:
                r[3].ud[0] = sb(w.rushScriptFramesSet);
                if (r[3].ud[0] == 0)
                {
                    w.rushScriptFrames = 0;
                    r[3].ud[0] = 1;
                    w.rushScriptFramesSet = static_cast<uint8_t>(r[3].uw[0]);
                }
                r[1].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(titleScript(call.ram).step);
                r[3].ud[0] = 0x13;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(w.rushScriptFrames);
                    if (r[3].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1df0000;
                        r[4].ud[0] = 0x1df2240;
                        f[12] = gpWord(call, -0x7e28);
                        f[13] = gpWord(call, -0x7e24);
                        f[14] = gpWord(call, -0x7e20);
                        if (call.callGuest(8, 0x138fb0, 0x1dc9d44))
                            return;
                    L1dc9d44:
                        f[12] = 0;
                        f[14] = f[12];
                        r[2].ud[0] = 0x1df0000;
                        r[4].ud[0] = 0x1df2240;
                        f[13] = gpWord(call, -0x7e1c);
                        if (call.callGuest(8, 0x139150, 0x1dc9d64))
                            return;
                    L1dc9d64:
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionNo = 0;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionFlags = 0;
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionOverride = r[3].uw[0];
                        r[3].ud[0] = 0x40000000;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionFrame = r[3].uw[0];
                    }
                    r[4].ud[0] = sx(w.rushScriptFrames);
                    r[3].ud[0] = 0x14a;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = 0x1df0000;
                        r[4].ud[0] = 0x1df2240;
                        f[12] = gpWord(call, -0x7e28);
                        f[13] = gpWord(call, -0x7e24);
                        f[14] = gpWord(call, -0x7e20);
                        if (call.callGuest(8, 0x138fb0, 0x1dc9db8))
                            return;
                    L1dc9db8:
                        f[12] = 0;
                        f[14] = f[12];
                        r[2].ud[0] = 0x1df0000;
                        r[4].ud[0] = 0x1df2240;
                        f[13] = gpWord(call, -0x7e1c);
                        if (call.callGuest(8, 0x139150, 0x1dc9dd8))
                            return;
                    L1dc9dd8:
                        r[3].ud[0] = 1;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionNo = r[3].uw[0];
                        r[3].ud[0] = 4;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionFlags = r[3].uw[0];
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionOverride = r[3].uw[0];
                        r[3].ud[0] = 0x40000000;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionFrame = r[3].uw[0];
                    }
                    r[4].ud[0] = sx(w.rushScriptFrames);
                    r[3].ud[0] = 0x14b;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionNo = r[3].uw[0];
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionFlags = 0;
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x1df0000;
                        opChara(call.ram, 2).motionOverride = r[3].uw[0];
                    }
                    r[3].ud[0] = sx(w.rushScriptFrames);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    w.rushScriptFrames = r[3].uw[0];
                    goto L1dc9e50;
                }
                w.rushScriptFrames = 0;
            }
        }
    L1dc9e50:
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc90a0, 0x1dc9114, 0x1dc9140, 0x1dc916c, 0x1dc9198, 0x1dc91b0, 0x1dc91bc, 0x1dc91d0,
                              0x1dc930c, 0x1dc92ec, 0x1dc9330, 0x1dc9590, 0x1dc95ec, 0x1dc961c, 0x1dc9638, 0x1dc9654,
                              0x1dc9670, 0x1dc968c, 0x1dc96a8, 0x1dc96c4, 0x1dc96e0, 0x1dc96fc, 0x1dc9718, 0x1dc9630,
                              0x1dc964c, 0x1dc9668, 0x1dc9684, 0x1dc96a0, 0x1dc96bc, 0x1dc96d8, 0x1dc96f4, 0x1dc9710,
                              0x1dc972c, 0x1dc9778, 0x1dc9788, 0x1dc97bc, 0x1dc9858, 0x1dc9894, 0x1dc9908, 0x1dc9924,
                              0x1dc9940, 0x1dc9958, 0x1dc9968, 0x1dc9998, 0x1dc99b0, 0x1dc97ec, 0x1dc9a1c, 0x1dc9a40,
                              0x1dc9a5c, 0x1dc9a6c, 0x1dc9a7c, 0x1dc9a8c, 0x1dc9aac, 0x1dc9acc, 0x1dc9ae0, 0x1dc9b30,
                              0x1dc9b4c, 0x1dc9b5c, 0x1dc9b6c, 0x1dc9b7c, 0x1dc9b9c, 0x1dc9bbc, 0x1dc9bd0, 0x1dc9c0c,
                              0x1dc9d44, 0x1dc9d64, 0x1dc9db8, 0x1dc9dd8);

    // void HamonProcess(): the water rings stepped (unless paused, opPause).
    DC_OVERLAY_ROUTINE(title, 0x1dc8600, "HamonProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1dc862c: goto L1dc862c;
        case 0x1dc8718: goto L1dc8718;
        case 0x1dc8738: goto L1dc8738;
        case 0x1dc8758: goto L1dc8758;
        case 0x1dc8778: goto L1dc8778;
        case 0x1dc8798: goto L1dc8798;
        case 0x1dc87d0: goto L1dc87d0;
        case 0x1dc880c: goto L1dc880c;
        case 0x1dc885c: goto L1dc885c;
        case 0x1dc88d4: goto L1dc88d4;
        case 0x1dc88e0: goto L1dc88e0;
        case 0x1dc88f0: goto L1dc88f0;
        case 0x1dc8638: goto L1dc8638;
        case 0x1dc8910: goto L1dc8910;
        default: break;
        }
        call.open(0x70, saves);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x121830, 0x1dc862c)) // sceVu0CopyVector
            return;
    L1dc862c:
        r[16] = {};
        goto L1dc88f4;
    L1dc8638:
        r[2].ud[0] = sx(w.opPause);
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = 0x1e2d2c0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[1] = word(call, r[2].uw[0]);
            f[0] = gpWord(call, -0x7d38);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dc8678;
            }
            f[0] = gpWord(call, -0x7c14);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[2].uw[0]) = f[0];
        }
    L1dc8678:
        r[17].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2d2c0;
        r[19].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        f[1] = word(call, r[19].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc88f0;
        }
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1ddb0d0;
        r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 4;
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[16].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[16].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[16].ud[0] != r[2].ud[0])
                        {
                            if (r[16].ud[0] != 0)
                            {
                                goto L1dc8798;
                            }
                            r[2].ud[0] = 0x3f800000;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = 0xe;
                            r[5].ud[0] = 0x28;
                            r[6].ud[0] = 0x2e;
                            if (call.callGuest(8, 0x1db1210, 0x1dc8718)) // OpPlayVolSE
                                return;
                        L1dc8718:
                            goto L1dc8798;
                        }
                        r[4].ud[0] = 0xe;
                        r[5].ud[0] = 0x28;
                        r[6].ud[0] = 0x2e;
                        f[12] = gpWord(call, -0x7e90);
                        if (call.callGuest(8, 0x1db1210, 0x1dc8738)) // OpPlayVolSE
                            return;
                    L1dc8738:
                        goto L1dc8798;
                    }
                    r[4].ud[0] = 0xe;
                    r[5].ud[0] = 0x28;
                    r[6].ud[0] = 0x2e;
                    f[12] = gpWord(call, -0x7f60);
                    if (call.callGuest(8, 0x1db1210, 0x1dc8758)) // OpPlayVolSE
                        return;
                L1dc8758:
                    goto L1dc8798;
                }
                r[4].ud[0] = 0xe;
                r[5].ud[0] = 0x28;
                r[6].ud[0] = 0x2e;
                f[12] = gpWord(call, -0x7c00);
                if (call.callGuest(8, 0x1db1210, 0x1dc8778)) // OpPlayVolSE
                    return;
            L1dc8778:
            }
            else
            {
                r[4].ud[0] = 0xe;
                r[5].ud[0] = 0x28;
                r[6].ud[0] = 0x2e;
                f[12] = gpWord(call, -0x7d70);
                if (call.callGuest(8, 0x1db1210, 0x1dc8798)) // OpPlayVolSE
                    return;
            }
        L1dc8798:
            r[2].ud[0] = 1;
            word(call, r[18].uw[0]) = r[2].uw[0];
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            f[12] = word(call, r[19].uw[0]);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = 0x1e2d2b0;
            r[17].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            f[13] = f[12];
            f[14] = f[12];
            if (call.callGuest(8, 0x127f50, 0x1dc87d0)) // CFrame::SetScale
                return;
        L1dc87d0:
            f[0] = r[16].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[0] = gpWord(call, -0x7bfc);
            f[13] = bozo::fadd(call.ctx, f[0], f[1]);
            f[14] = 0;
            f[12] = f[14];
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            if (call.callGuest(8, 0x127e80, 0x1dc880c)) // CFrame::SetPosition
                return;
        L1dc880c:
            r[2].ud[0] = 0x42200000;
            f[1] = r[2].uw[0];
            f[0] = word(call, r[19].uw[0]);
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fsub(call.ctx, f[0], f[1]);
            r[2].ud[0] = sx(call.sp() + 0x5c);
            word(call, r[2].uw[0]) = f[1];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dc8850;
            }
            word(call, r[2].uw[0]) = 0;
        L1dc8850:
            r[4].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x12dd00, 0x1dc885c)) // MGSetAmbient
                return;
        L1dc885c:
            r[5].ud[0] = sx(call.sp() + 0x68);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
            DC_FIELD(GsAlphaReg, value, call.ram, r[5].uw[0]) = r[2].ud[0];
            r[3].ud[0] = byte(call, call.sp() + 0x68);
            r[6].ud[0] = 0 & 0x3;
            r[2].ud[0] = sx(0xfffffffc);
            r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = byte(call, call.sp() + 0x68);
            r[3].ud[0] = 0 + 0x8;
            r[2].ud[0] = sx(0xfffffff3);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = byte(call, call.sp() + 0x68);
            r[3].ud[0] = sx(r[6].uw[0] << 4);
            r[2].ud[0] = sx(0xffffffcf);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = byte(call, call.sp() + 0x68);
            r[3].ud[0] = 0 + 0x40;
            r[2].ud[0] = sx(0xffffff3f);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x68) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = 0;
            if (call.callGuest(8, 0x15bc20, 0x1dc88d4)) // setAlphaFlag
                return;
        L1dc88d4:
            r[4].ud[0] = sx(word(call, r[17].uw[0]));
            if (call.callGuest(8, 0x12ed80, 0x1dc88e0)) // MGDraw
                return;
        L1dc88e0:
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.gpRelative(-0x7408));
            if (call.callGuest(8, 0x15bc20, 0x1dc88f0)) // setAlphaFlag
                return;
        }
    L1dc88f0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc88f4:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc8638))
                return;
            goto L1dc8638;
        }
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x12dd00, 0x1dc8910)) // MGSetAmbient
            return;
    L1dc8910:
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc8600, 0x1dc862c, 0x1dc8718, 0x1dc8738, 0x1dc8758, 0x1dc8778, 0x1dc8798, 0x1dc87d0,
                              0x1dc880c, 0x1dc885c, 0x1dc88d4, 0x1dc88e0, 0x1dc88f0, 0x1dc8638, 0x1dc8910);

    // FaceChange(int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, CTextureManager::GetTexture, MoveImageTest.
    DC_OVERLAY_ROUTINE(title, 0x1dc8930, "FaceChange__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1dc8960: goto L1dc8960;
        case 0x1dc8970: goto L1dc8970;
        case 0x1dc8988: goto L1dc8988;
        case 0x1dc899c: goto L1dc899c;
        case 0x1dc89a8: goto L1dc89a8;
        case 0x1dc89b4: goto L1dc89b4;
        case 0x1dc89d8: goto L1dc89d8;
        case 0x1dc89f8: goto L1dc89f8;
        case 0x1dc8b2c: goto L1dc8b2c;
        case 0x1dc8bc4: goto L1dc8bc4;
        case 0x1dc8bd4: goto L1dc8bd4;
        case 0x1dc8be4: goto L1dc8be4;
        case 0x1dc8bfc: goto L1dc8bfc;
        case 0x1dc8c10: goto L1dc8c10;
        case 0x1dc8c1c: goto L1dc8c1c;
        case 0x1dc8c28: goto L1dc8c28;
        default: break;
        }
        call.open(0xa0, saves);
        r[20] = r[4];
        goto L1dc89b4;
        if (call.callGuest(8, 0x120c80, 0x1dc8960)) // sceVif1PkCnt
            return;
    L1dc8960:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1dc8970)) // sceVif1PkOpenDirectCode
            return;
    L1dc8970:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1dc8988)) // sceVif1PkOpenGifTag
            return;
    L1dc8988:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1dc899c)) // sceVif1PkAddGsAD
            return;
    L1dc899c:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1dc89a8)) // sceVif1PkCloseGifTag
            return;
    L1dc89a8:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1dc89b4)) // sceVif1PkCloseDirectCode
            return;
    L1dc89b4:
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(titleFace(call.ram).texIdA);
        if (r[5].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dc89d8)) // CTextureManager::GetTexture
                return;
        L1dc89d8:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[1].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(titleFace(call.ram).texIdB);
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dc89f8)) // CTextureManager::GetTexture
                return;
        L1dc89f8:
            if (r[16].ud[0] != 0)
            {
                if (r[2].ud[0] != 0)
                    goto L1dc8a10;
            }
            goto L1dc8c28;
        L1dc8a10:
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
            r[17].ud[0] = r[3].ud[0] & 0x3fff;
            r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x28));
            r[18].ud[0] = r[3].ud[0] & 0x3fff;
            r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
            r[2].ud[0] = r[2].ud[0] >> 14;
            r[2].ud[0] = r[2].ud[0] & 0x3f;
            r[19].ud[0] = r[2].ud[0] << 32;
            r[19].ud[0] = static_cast<uint64_t>(sd(r[19].ud[0]) >> 32);
            r[2].ud[0] = dword(call, r[16].uw[0] + 0x28);
            r[2].ud[0] = r[2].ud[0] >> 14;
            r[2].ud[0] = r[2].ud[0] & 0x3f;
            r[16].ud[0] = r[2].ud[0] << 32;
            r[16].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 32);
            r[2].ud[0] = sx(r[20].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[20].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = 0x1de1b44;
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[1].ud[0] = 0x1de0000;
            titleFace(call.ram).faceIndexA = r[2].uw[0];
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(titleFace(call.ram).faceIndexA);
            r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4] = {};
            }
            else
            {
                r[1].ud[0] = sd(r[2].ud[0]) < 18 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = 0x80;
                    r[2].ud[0] = sx(r[2].uw[0] - 0xa);
                    goto L1dc8ab8;
                }
                r[4].ud[0] = 0x100;
                r[2].ud[0] = sx(r[2].uw[0] - 0x12);
            }
        L1dc8ab8:
            r[1].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(titleFace(call.ram).cellHeightA);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(titleFace(call.ram).baseY);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            word(call, call.sp() + 0x80) = r[4].uw[0];
            word(call, call.sp() + 0x84) = r[2].uw[0];
            r[2].ud[0] = 0x80;
            word(call, call.sp() + 0x88) = r[2].uw[0];
            word(call, call.sp() + 0x8c) = r[5].uw[0];
            dword(call, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(titleFace(call.ram).offsetA);
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            dword(call, call.sp() + 0x8) = r[2].ud[0];
            dword(call, call.sp() + 0x10) = 0;
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6] = r[19];
            r[7].ud[0] = 0x13;
            r[8].ud[0] = sx(call.sp() + 0x80);
            r[9] = r[18];
            r[10] = r[16];
            r[11] = r[7];
            if (call.callGuest(8, 0x140660, 0x1dc8b2c)) // MoveImageTest
                return;
        L1dc8b2c:
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = 0x1de1b4c;
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[1].ud[0] = 0x1de0000;
            titleFace(call.ram).faceIndexB = r[2].uw[0];
            r[1].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(titleFace(call.ram).cellHeightB);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(titleFace(call.ram).faceIndexB);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(titleFace(call.ram).baseY);
            r[3].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = 0x180;
            word(call, call.sp() + 0x90) = r[2].uw[0];
            word(call, call.sp() + 0x94) = r[3].uw[0];
            r[2].ud[0] = 0x80;
            word(call, call.sp() + 0x98) = r[2].uw[0];
            word(call, call.sp() + 0x9c) = r[4].uw[0];
            dword(call, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(titleFace(call.ram).offsetB);
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            dword(call, call.sp() + 0x8) = r[2].ud[0];
            dword(call, call.sp() + 0x10) = 0;
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6] = r[19];
            r[7].ud[0] = 0x13;
            r[8].ud[0] = sx(call.sp() + 0x90);
            r[9] = r[18];
            r[10] = r[16];
            r[11] = r[7];
            if (call.callGuest(8, 0x140660, 0x1dc8bc4)) // MoveImageTest
                return;
        L1dc8bc4:
            goto L1dc8c28;
            if (call.callGuest(8, 0x120c80, 0x1dc8bd4)) // sceVif1PkCnt
                return;
        L1dc8bd4:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x1dc8be4)) // sceVif1PkOpenDirectCode
                return;
        L1dc8be4:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x1dc8bfc)) // sceVif1PkOpenGifTag
                return;
        L1dc8bfc:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x3f;
            r[6] = {};
            if (call.callGuest(8, 0x121028, 0x1dc8c10)) // sceVif1PkAddGsAD
                return;
        L1dc8c10:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120ed8, 0x1dc8c1c)) // sceVif1PkCloseGifTag
                return;
        L1dc8c1c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120e90, 0x1dc8c28)) // sceVif1PkCloseDirectCode
                return;
        }
    L1dc8c28:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc8930, 0x1dc8960, 0x1dc8970, 0x1dc8988, 0x1dc899c, 0x1dc89a8, 0x1dc89b4, 0x1dc89d8,
                              0x1dc89f8, 0x1dc8b2c, 0x1dc8bc4, 0x1dc8bd4, 0x1dc8be4, 0x1dc8bfc, 0x1dc8c10, 0x1dc8c1c,
                              0x1dc8c28);
}
