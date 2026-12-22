// The title overlay's "rush" mode (the opening's attract run): RushInit sets the run up (the data buffers, the
// follow camera, the render info, the sound with its sets and music, the script, a fade in) and RushLoop runs a frame
// of it until START or the script ends it, then waits out the reads, fades to black and stops the sound. The ending
// flag, its frame count and a word RushInit sets left guest RAM for the native world (world.h: rush...); the other
// words it sets are read by the title's draw routines. SoundProcess plays the rush's sounds (its statics: world.h:
// rushBgmPlayed...), MotionProcess moves its characters (world.h: rushMotionCue, rushScriptFrames).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
                for (;;)
                {
                sync:
                    if (call.callGuest(8, kReadBGSync, 0x1dc8f48))
                        return;
                synced:
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dc8f40))
                        return;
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
        for (;;)
        {
        endSync:
            if (call.callGuest(8, kReadBGSync, end[0]))
                return;
        endSynced:
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, end[1]))
                return;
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
    DC_OVERLAY_FUNCTION(title, 0x1dca1c0, "SoundProcess__Fv", void, SoundProcess_title, ())
    {
        Frame<0x110> frame;
        World &w = world();
        int n, frame2, act, frame3, fptosi2, rushFootWait, frame4, fptosi3, rushFootWait2, rushCueWait;
        int fptosi4, n2;
        if (titleScript().musicFadeOut)
        {
            SndBgmFadeOut(64, 0);
            titleScript().musicFadeOut = 0;
        }
        if (!titleScript().act)
        {
            if (!w.rushBgmPlayedSet)
            {
                w.rushBgmPlayed = 0;
                w.rushBgmPlayedSet = 1;
            }
            if (titleScript().step != 1)
                w.rushBgmPlayed = 0;
            else if (!w.rushBgmPlayed)
            {
                SndBgmPlay(0);
                w.rushBgmPlayed = 1;
            }
        }
        if (!w.rushAmbientStoppedSet)
        {
            w.rushAmbientStopped = 0;
            w.rushAmbientStoppedSet = 1;
        }
        if (titleScript().act != 9)
            w.rushAmbientStopped = 0;
        else if (!w.rushAmbientStopped)
        {
            SndAmbientStop();
            w.rushAmbientStopped = 1;
        }
        if (!w.rushStepTimerSet)
        {
            w.rushStepTimer = 0;
            w.rushStepTimerSet = 1;
        }
        if (!titleScript().act)
        {
            n = w.titleSceneSlot * 4528;
            if (asFloat(Member(CCharacter, motionFrame, uint32_t(n + 0x1e4c6e0))) > 10.0f)
            {
                if (!w.rushStepTimer)
                {
                    frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(n + 0x1e4c4ac)), 0x1ddfea0);
                    if (frame2)
                    {
                        CFrame_GetLWMatrix(frame2, frame + 0x20);
                        Pointer<FVector>(frame + 0x60)->x = Member(FMatrix, m30, frame + 0x50);
                        Member(FVector, y, frame + 0x64) = Member(FMatrix, m31, frame + 0x54);
                        Member(FVector, z, frame + 0x68) = Member(FMatrix, m32, frame + 0x58);
                        SndSePlay3(346, frame + 0x60, 100.0f, 1000.0f);
                    }
                }
                w.rushStepTimer++;
                if (int(w.rushStepTimer) < 33)
                    goto L1;
                w.rushStepTimer = 0;
                goto L1;
            }
        }
        w.rushStepTimer = 0;
    L1:
        act = titleScript().act;
        if ((!act && asFloat(Member(CCharacter, motionFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c6e0))) > 10.0f) || (act == 7 && asFloat(Member(CCharacter, motionFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c6e0))) > 10.0f))
        {
            if (!w.rushFootWaitSet)
            {
                w.rushFootWait = 0;
                w.rushFootWaitSet = 1;
            }
            if (!act)
            {
                frame3 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c4ac)), 0x1ddfe70);
                fptosi2 = fptosi(asFloat(opChara(g_machine.ram, 1).motionFrame));
                rushFootWait = w.rushFootWait;
                if (!rushFootWait)
                {
                    if (fptosi2 == 10)
                    {
                        if (frame3)
                        {
                            CFrame_GetLWMatrix(frame3, frame + 0x70);
                            Pointer<FVector>(frame + 0xb0)->x = Member(FMatrix, m30, frame + 0xa0);
                            Member(FVector, y, frame + 0xb4) = Member(FMatrix, m31, frame + 0xa4);
                            Member(FVector, z, frame + 0xb8) = Member(FMatrix, m32, frame + 0xa8);
                            SndSePlay3(374, frame + 0xb0, 500.0f, Float(3000));
                        }
                        w.rushFootWait = 5;
                    }
                }
                else if (rushFootWait > 0)
                    w.rushFootWait = rushFootWait - 1;
            }
            else
            {
                frame4 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c4ac)), 0x1ddfea8);
                fptosi3 = fptosi(asFloat(opChara(g_machine.ram, 0).motionFrame));
                rushFootWait2 = w.rushFootWait;
                if (!rushFootWait2)
                {
                    if (fptosi3 == 20)
                    {
                        if (frame4)
                        {
                            CFrame_GetLWMatrix(frame4, frame + 0xc0);
                            Pointer<FVector>(frame + 0x100)->x = Member(FMatrix, m30, frame + 0xf0);
                            Member(FVector, y, frame + 0x104) = Member(FMatrix, m31, frame + 0xf4);
                            Member(FVector, z, frame + 0x108) = Member(FMatrix, m32, frame + 0xf8);
                            SndSePlay3(374, frame + 0x100, 500.0f, Float(3000));
                        }
                        w.rushFootWait = 5;
                    }
                }
                else if (rushFootWait2 > 0)
                    w.rushFootWait = rushFootWait2 - 1;
            }
        }
        if (!w.rushCueWaitSet)
        {
            w.rushCueWait = 0;
            w.rushCueWaitSet = 1;
        }
        rushCueWait = w.rushCueWait;
        if (rushCueWait)
        {
            w.rushCueWait = rushCueWait - 1;
            return;
        }
        fptosi4 = fptosi(asFloat(Member(CCharacter, motionFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c6e0))));
        n2 = titleScript().step - 4;
        if (uint32_t(n2) >= 16)
            return;
        jumpTable();
        switch (n2)
        {
        case 0:
            if (fptosi4 != 30)
                return;
            SndSePlay(54, -1, 0);
            SndSetSeVolf(54, 0.75f, 0);
            w.rushCueWait = 5;
            return;
        case 1:
            if (fptosi4 == 10)
            {
                SndSetSeVolf(54, asFloat(*Pointer<uint32_t>(0x2a19e8)), 0);
                SndSePlay(616, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 17)
            {
                SndSePlay(617, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 23)
            {
                SndSePlay(606, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 31)
            {
                SndSePlay(607, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 46)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 50)
            {
                SndSePlay(422, -1, 0);
                SndSePlay(403, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 53)
            {
                SndSePlay(610, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 62)
            {
                SndSePlay(607, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 65)
            {
                SndSePlay(153, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 97)
            {
                SndSePlay(606, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 113)
            {
                SndSePlay(400, -1, 0);
                SndSePlay(617, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 119)
            {
                SndSePlay(401, -1, 0);
                SndSePlay(420, -1, 0);
                SndSePlay(160, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 124)
            {
                SndSePlay(612, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 != 130)
                return;
            SndSePlay(618, -1, 0);
            w.rushCueWait = 5;
            return;
        case 2:
            if (fptosi4 == 47)
            {
                SndSePlay(345, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi4 != 124)
                return;
            SndSeStop(54, 0);
            w.rushCueWait = 5;
            return;
        case 3:
        case 5:
        case 6:
        case 9:
        case 12:
            return;
        case 4:
            if (fptosi4 == 20)
            {
                SndSePlay(395, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 37)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 57)
            {
                SndSePlay(400, -1, 0);
                w.rushCueWait = 4;
            }
            if (fptosi4 == 60)
            {
                SndSePlay(160, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 71)
            {
                SndSePlay(155, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 != 86)
                return;
            SndSePlay(396, -1, 0);
            w.rushCueWait = 5;
            return;
        case 7:
            if (fptosi4 == 140)
            {
                SndSePlay(1746, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi4 == 145)
            {
                SndSePlay(1746, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi4 != 158)
                return;
            SndSePlay(1755, -1, 0);
            w.rushCueWait = 10;
            return;
        case 8:
            if (fptosi4 == 117)
            {
                SndSePlay(1747, -1, 0);
                w.rushCueWait = 10;
            }
            if (fptosi4 != 160)
                return;
            SndSePlay(1749, -1, 0);
            w.rushCueWait = 10;
            return;
        case 10:
            if (fptosi4 != 87)
                return;
            SndSePlay(360, -1, 0);
            w.rushCueWait = 3;
            return;
        case 11:
            if (fptosi4 == 10)
            {
                SndSePlay(362, -1, 0);
                SndSePlay(366, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 18)
            {
                SndSePlay(364, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 40)
            {
                SndSePlay(363, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 52)
            {
                SndSePlay(364, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 72)
            {
                SndSePlay(369, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 88)
            {
                SndSePlay(365, -1, 0);
                SndSePlay(370, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 != 94)
                return;
            SndSePlay(368, -1, 0);
            w.rushCueWait = 5;
            return;
        case 13:
            if (fptosi4 == 2)
            {
                SndSePlay(1737, -1, 0);
                w.rushCueWait = 3;
            }
            if (fptosi4 == 40)
            {
                SndSePlay(1727, -1, 0);
                w.rushCueWait = 3;
            }
            if (fptosi4 != 70)
                return;
            SndSePlay(1737, -1, 0);
            SndSePlay(1729, -1, 0);
            w.rushCueWait = 3;
            return;
        case 14:
            if (fptosi4 != 2)
                return;
            SndSePlay(300, -1, 0);
            SndSePlay(302, -1, 0);
            w.rushCueWait = 5;
            return;
        default:
            if (fptosi4 == 26)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 56)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 == 86)
            {
                SndSePlay(305, -1, 0);
                w.rushCueWait = 5;
            }
            if (fptosi4 != 120)
                return;
            SndSeStop(300, 0);
            SndSeStop(302, 0);
            w.rushCueWait = 5;
            return;
        }
    }

    // void MotionProcess(): one frame of the rush's motions. The fade by the script's request (CDispFade's fade in
    // or out), the characters' motions stepped by the script (0x1E2E9C0) and the scene's tables (0x1E4C6E0, 0x11B0
    // an entry, by titleSceneSlot), the models placed and framed; the motion's cue frame (rushMotionCue, a function
    // static): at frames 12, 17, 52 and 111 one set of the light's values, at 119 another, else the kept ones; while
    // the script is at step 19 its frames counted (rushScriptFrames, a static): at 0 and 330 the camera's light reset
    // (0x138FB0, 0x139150), at 330 and 331 the light's switch. Its statics left guest RAM for the native world
    // (world.h: rushMotionCue, rushScriptFrames and their guard bytes).
    DC_OVERLAY_FUNCTION(title, 0x1dc90a0, "MotionProcess__Fv", void, MotionProcess_title, ())
    {
        Frame<0x100> frame;
        World &w = world();
        int fadeRequest, motionStart, n, n2, i, i2, n3, n4, nextMotion, n5;
        int n6, n7, n8, motion, n9, n10, n11, act, i3, i4;
        int i5, i6, i7, i8, i9, frame2, step, n12, n13, n14;
        int act2, frame3, n15, n16, n17, frame4, n18, n19, n20, fptosi2;
        int rushMotionCue;
        Float f, motionSpeed, atan2f2;
        Quad quad, quad2;
        fadeRequest = titleScript().fadeRequest;
        if (fadeRequest != 4)
        {
            if (fadeRequest != 3)
            {
                if (fadeRequest != 2)
                {
                    if (fadeRequest == 1)
                    {
                        CDispFade_FadeInStart(0x1e2e970, asFloat(titleScript().fadeTime), 0);
                        titleScript().fadeRequest = 0;
                    }
                }
                else
                {
                    CDispFade_FadeOutStart(0x1e2e970, asFloat(titleScript().fadeTime), 0);
                    titleScript().fadeRequest = 0;
                }
            }
            else
            {
                CDispFade_FadeInStart(0x1e2e970, asFloat(titleScript().fadeTime), 1);
                titleScript().fadeRequest = 0;
            }
        }
        else
        {
            CDispFade_FadeOutStart(0x1e2e970, asFloat(titleScript().fadeTime), 1);
            titleScript().fadeRequest = 0;
        }
        if (game_dpfeq(0x4060000000000000, fptodp(CDispFade_GetRate(0x1e2e970))))
            return;
        if (titleScript().act == 9)
            return;
        if (titleScript().motionReading)
        {
            motionStart = titleScript().motionStart;
            titleMotionInfo().firstFrame = motionStart;
            titleMotionInfo().length = titleScript().motionEnd;
            titleMotionInfo().speed = titleScript().motionSpeed;
            if (titleScript().word04 != titleScript().step)
                w.titleSceneSlot++;
            n = w.titleSceneSlot * 4528;
            Member(CCharacter, motionFrame, uint32_t(n + 0x1e4c6e0)) = Float(motionStart).bits;
            Member(CCharacter, motionCamera, uint32_t(n + 0x1e4c700)) = 0x1e2e680;
            titleScript().motionReading = 0;
        }
        n2 = w.titleSceneSlot * 4528 + 0x1e4c6e0;
        f = Float(int(titleScript().motionEnd - 1));
        if (asFloat(Member(CCharacter, motionFrame, uint32_t(n2))) > f)
            Member(CCharacter, motionFrame, uint32_t(n2)) = f.bits;
        for (i = 0; turn(i < int(w.opObjAnimeCount - 1)); i++)
            ObjAnimePlay((((i << 3) + i) << 4) + 0x1e1c520);
        for (i2 = 0; turn(i2 < 9); i2++)
        {
            n3 = ((((i2 << 1) + i2) << 2) + i2) << 2;
            if (Pointer<CScriptActor>(n3 + 0x1e2e9f0)->on)
            {
                n4 = n3 + 0x1e2e9f8;
                nextMotion = Member(CScriptActor, nextMotion, uint32_t(n4));
                if (nextMotion != -1)
                {
                    n5 = i2 * 4528;
                    n6 = n3 + 0x1e2e9f4;
                    n7 = 1;
                    if (asFloat(Member(CCharacter, motionFrame, uint32_t(n5 + 0x1df01d0))) <= Float(int(Pointer<MotionInfo>((Member(CScriptActor, motion, uint32_t(n6)) << 4) + Member(CCharacter, keyData, uint32_t(n5 + 0x1df0224)))->endFrame - 1)))
                        n7 = 0;
                    if (n7)
                    {
                        Member(CScriptActor, motion, uint32_t(n6)) = nextMotion;
                        Member(CScriptActor, nextMotion, uint32_t(n4)) = -1;
                    }
                }
                motionSpeed = asFloat(Member(CScriptActor, motionSpeed, uint32_t(n3 + 0x1e2ea20)));
                n8 = i2 * 4528;
                Member(CCharacter, motionSpeed, uint32_t(n8 + 0x1df01d8)) = motionSpeed.bits;
                if (1.0f == motionSpeed)
                {
                    motion = Member(CScriptActor, motion, uint32_t(n3 + 0x1e2e9f4));
                    n9 = n8 + 0x1df0b48;
                    if (motion != Member(CCharacter, motionNo, uint32_t(n9)))
                    {
                        Member(CCharacter, motionFrame, uint32_t(n8 + 0x1df01d0)) = Float(int(*Pointer<uint32_t>(Member(CCharacter, keyData, uint32_t(n8 + 0x1df0224)) + (motion << 4)))).bits;
                        Member(CCharacter, motionNo, uint32_t(n9)) = motion;
                        Member(CCharacter, motionFlags, uint32_t(n8 + 0x1df0b44)) = 4;
                        Member(CCharacter, motionOverride, uint32_t(n8 + 0x1df0b40)) = Float(-1.0f).bits;
                    }
                    else
                    {
                        Member(CCharacter, motionNo, uint32_t(n9)) = motion;
                        Member(CCharacter, motionFlags, uint32_t(n8 + 0x1df0b44)) = 0;
                        Member(CCharacter, motionOverride, uint32_t(n8 + 0x1df0b40)) = Float(-1.0f).bits;
                    }
                }
                else
                {
                    Member(CCharacter, motionNo, uint32_t(n8 + 0x1df0b48)) = Member(CScriptActor, motion, uint32_t(n3 + 0x1e2e9f4));
                    Member(CCharacter, motionFlags, uint32_t(n8 + 0x1df0b44)) = 0;
                    Member(CCharacter, motionOverride, uint32_t(n8 + 0x1df0b40)) = Float(-1.0f).bits;
                }
            }
        }
        n10 = w.titleSceneSlot * 4528;
        n11 = n10 + 0x1e4c3f0;
        SetMotionEX(Member(CCharacter, rootFrame, uint32_t(n10 + 0x1e4c4ac)), n11 + 736, 0x1e50ab0, n11 + 752, 0x1e3d030);
        if (!titleScript().act)
        {
            Pointer<FVector>(frame + 0x50)->x = *Pointer<uint32_t>(0x2a188c);
            Member(FVector, z, frame + 0x58) = *Pointer<uint32_t>(0x2a19bc);
            Member(FVector, y, frame + 0x54) = 0;
            Member(FVector, w, frame + 0x5c) = 0;
        }
        else
        {
            Pointer<FVector>(frame + 0x50)->x = *Pointer<uint32_t>(0x2a19bc);
            Member(FVector, z, frame + 0x58) = *Pointer<uint32_t>(0x2a188c);
            Member(FVector, y, frame + 0x54) = 0;
            Member(FVector, w, frame + 0x5c) = 0;
        }
        CWind_SetDir(0x1e3ccc0, frame + 0x50);
        act = titleScript().act;
        if (uint32_t(act) < 10)
        {
            jumpTable();
            switch (act)
            {
            case 0:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c0)));
                break;
            case 1:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                break;
            case 2:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                break;
            case 3:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                break;
            case 4:
                CWind_SetVelocity(0x1e3ccc0, 0.0f);
                break;
            case 5:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                break;
            case 6:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                break;
            case 7:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                break;
            case 8:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a19c4)));
                break;
            default:
                CWind_SetVelocity(0x1e3ccc0, asFloat(*Pointer<uint32_t>(0x2a186c)));
                break;
            }
        }
        if (titleScript().act == 7)
            opChara(g_machine.ram, 1).clothWind = 0x1e3ccc0;
        else
            opChara(g_machine.ram, 0).clothWind = 0x1e3ccc0;
        CWind_Step(0x1e3ccc0);
        i3 = 0x1ddb120;
        i4 = frame + 0x60;
        i5 = 2;
        do
        {
            quad = *Pointer<Quad>(i3);
            i3 += 16;
            i5--;
            *Pointer<Quad>(i4) = quad;
            i4 += 16;
        } while (turn(i5 > 0));
        *Pointer<uint32_t>(i4) = *Pointer<uint32_t>(i3);
        i6 = 0x1ddb150;
        i7 = frame + 0x90;
        i8 = 2;
        do
        {
            quad2 = *Pointer<Quad>(i6);
            i6 += 16;
            i8--;
            *Pointer<Quad>(i7) = quad2;
            i7 += 16;
        } while (turn(i8 > 0));
        *Pointer<uint32_t>(i7) = *Pointer<uint32_t>(i6);
        for (i9 = 0; turn(i9 < 9); i9++)
        {
            if (Pointer<CScriptActor>((((((i9 << 1) + i9) << 2) + i9) << 2) + 0x1e2e9f0)->on)
            {
                if (!titleScript().act)
                    frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c4ac)), Pointer<RushMotionProcessFrame>(frame + 0)->frameNames[i9]);
                else
                    frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c4ac)), Pointer<RushMotionProcessFrame>(frame + 0)->frameNamesActing[i9]);
                if (frame2)
                {
                    if (titleScript().act)
                    {
                        step = titleScript().step;
                        if (step != 16 && (step != 17 || i9))
                        {
                            CFrame_GetLWMatrix(frame2, frame + 0xc0);
                            atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0xe0)->x), asFloat(Member(FVector, z, frame + 0xe8)));
                            n12 = i9 * 4528 + 0x1defee0;
                            CCharacter_SetRotation3(n12, 0.0f, atan2f2, 0.0f);
                            CCharacter_SetPosition3(n12, asFloat(Member(FMatrix, m30, frame + 0xf0)), asFloat(Member(FMatrix, m31, frame + 0xf4)), asFloat(Member(FMatrix, m32, frame + 0xf8)));
                            goto L1;
                        }
                    }
                    n13 = i9 * 4528;
                    n14 = n13 + 0x1defee0;
                    CCharacter_SetPosition3(n14, 0.0f, 0.0f, 0.0f);
                    CCharacter_SetRotation3(n14, 0.0f, 0.0f, 0.0f);
                    CFrame_SetReference(Member(CCharacter, rootFrame, uint32_t(n13 + 0x1deff9c)), frame2);
                }
            }
        L1:
            ;
        }
        act2 = titleScript().act;
        if (act2 == 1 || act2 == 3 || act2 == 5 || act2 == 7)
        {
            if (act2 != 7)
                frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 0).rootFrame, 0x1ddfef0);
            else
                frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 1).rootFrame, 0x1ddfef0);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, frame + 0xc0);
                n15 = frame + 0xc0;
                sceVu0Normalize(n15, n15);
                n16 = frame + 0xd0;
                sceVu0Normalize(n16, n16);
                n17 = frame + 0xe0;
                sceVu0Normalize(n17, n17);
                CCharacter_SetPosition3(0x1df8c60, 0.0f, 0.0f, 0.0f);
                CCharacter_SetRotation3(0x1df8c60, 0.0f, 0.0f, 0.0f);
                CFrame_SetTransMatrix(opChara(g_machine.ram, 8).rootFrame, frame + 0xc0);
            }
        }
        if (act2 == 1)
        {
            if (titleScript().step == 5)
                titleScript().actors[7].on = 1;
            if (titleScript().actors[7].on)
            {
                frame4 = CFrame_SearchFrame(opChara(g_machine.ram, 0).rootFrame, 0x1ddfef8);
                if (frame4)
                {
                    CFrame_GetLWMatrix(frame4, frame + 0xc0);
                    n18 = frame + 0xc0;
                    sceVu0Normalize(n18, n18);
                    n19 = frame + 0xd0;
                    sceVu0Normalize(n19, n19);
                    n20 = frame + 0xe0;
                    sceVu0Normalize(n20, n20);
                    CCharacter_SetPosition3(0x1df7ab0, 0.0f, 0.0f, 0.0f);
                    CCharacter_SetRotation3(0x1df7ab0, 0.0f, 0.0f, 0.0f);
                    CFrame_SetTransMatrix(opChara(g_machine.ram, 7).rootFrame, frame + 0xc0);
                }
                if (!w.rushMotionCueSet)
                {
                    w.rushMotionCue = 0;
                    w.rushMotionCueSet = 1;
                }
                fptosi2 = fptosi(asFloat(Member(CCharacter, motionFrame, uint32_t(w.titleSceneSlot * 4528 + 0x1e4c6e0))));
                rushMotionCue = w.rushMotionCue;
                if (rushMotionCue != fptosi2 && (fptosi2 == 12 || fptosi2 == 17 || fptosi2 == 52 || fptosi2 == 111))
                {
                    titleScript().actors[7].motion = 0;
                    opChara(g_machine.ram, 7).motionNo = 0;
                    opChara(g_machine.ram, 7).motionFlags = 4;
                    opChara(g_machine.ram, 7).motionOverride = Float(-1.0f).bits;
                    w.rushMotionCue = fptosi2;
                }
                else if (rushMotionCue != fptosi2 && fptosi2 == 119)
                {
                    titleScript().actors[7].motion = 1;
                    opChara(g_machine.ram, 7).motionNo = 1;
                    opChara(g_machine.ram, 7).motionFlags = 4;
                    opChara(g_machine.ram, 7).motionOverride = Float(-1.0f).bits;
                    w.rushMotionCue = fptosi2;
                }
                else
                {
                    opChara(g_machine.ram, 7).motionNo = titleScript().actors[7].motion;
                    opChara(g_machine.ram, 7).motionFlags = 2;
                    opChara(g_machine.ram, 7).motionOverride = Float(-1.0f).bits;
                }
            }
        }
        if (!w.rushScriptFramesSet)
        {
            w.rushScriptFrames = 0;
            w.rushScriptFramesSet = 1;
        }
        if (titleScript().step != 19)
        {
            w.rushScriptFrames = 0;
            return;
        }
        if (!w.rushScriptFrames)
        {
            CCharacter_SetPosition3(0x1df2240, asFloat(*Pointer<uint32_t>(0x2a19c8)), asFloat(*Pointer<uint32_t>(0x2a19cc)), asFloat(*Pointer<uint32_t>(0x2a19d0)));
            CCharacter_SetRotation3(0x1df2240, 0.0f, asFloat(*Pointer<uint32_t>(0x2a19d4)), 0.0f);
            opChara(g_machine.ram, 2).motionNo = 0;
            opChara(g_machine.ram, 2).motionFlags = 0;
            opChara(g_machine.ram, 2).motionOverride = Float(-1.0f).bits;
            opChara(g_machine.ram, 2).motionFrame = Float(2.0f).bits;
        }
        if (w.rushScriptFrames == 330)
        {
            CCharacter_SetPosition3(0x1df2240, asFloat(*Pointer<uint32_t>(0x2a19c8)), asFloat(*Pointer<uint32_t>(0x2a19cc)), asFloat(*Pointer<uint32_t>(0x2a19d0)));
            CCharacter_SetRotation3(0x1df2240, 0.0f, asFloat(*Pointer<uint32_t>(0x2a19d4)), 0.0f);
            opChara(g_machine.ram, 2).motionNo = 1;
            opChara(g_machine.ram, 2).motionFlags = 4;
            opChara(g_machine.ram, 2).motionOverride = Float(-1.0f).bits;
            opChara(g_machine.ram, 2).motionFrame = Float(2.0f).bits;
        }
        if (w.rushScriptFrames == 331)
        {
            opChara(g_machine.ram, 2).motionNo = 1;
            opChara(g_machine.ram, 2).motionFlags = 0;
            opChara(g_machine.ram, 2).motionOverride = Float(-1.0f).bits;
        }
        w.rushScriptFrames++;
    }

    // void HamonProcess(): the water rings stepped (unless paused, opPause).
    DC_OVERLAY_FUNCTION(title, 0x1dc8600, "HamonProcess__Fv", void, HamonProcess, ())
    {
        Frame<0x70> frame;
        sceVu0CopyVector(frame + 0x50, 2432000);
        int i = 0;
        for (;;)
        {
            if (i >= 5)
            {
                MGSetAmbient(2432000);
                return;
            }
            loopTurned();
            if (!world().opPause)
            {
                int n = (i << 2) + 0x1e2d2c0;
                Float f = asFloat(*Pointer<uint32_t>(n));
                if (f < asFloat(*Pointer<uint32_t>(0x2a1ab8)))
                    *Pointer<uint32_t>(n) = (f + asFloat(*Pointer<uint32_t>(0x2a1bdc))).bits;
            }
            int n2 = i << 2;
            int n3 = n2 + 0x1e2d2c0;
            if (asFloat(*Pointer<uint32_t>(n3)) > 0.0f)
            {
                int n4 = n2 + 0x1ddb0d0;
                if (!*Pointer<uint32_t>(n4))
                {
                    if (i != 4)
                    {
                        if (i != 3)
                        {
                            if (i != 2)
                            {
                                if (i != 1)
                                {
                                    if (!i)
                                        OpPlayVolSE(14, 40, 46, 1.0f);
                                }
                                else
                                    OpPlayVolSE(14, 40, 46, asFloat(*Pointer<uint32_t>(0x2a1960)));
                            }
                            else
                                OpPlayVolSE(14, 40, 46, asFloat(*Pointer<uint32_t>(0x2a1890)));
                        }
                        else
                            OpPlayVolSE(14, 40, 46, asFloat(*Pointer<uint32_t>(0x2a1bf0)));
                    }
                    else
                        OpPlayVolSE(14, 40, 46, asFloat(*Pointer<uint32_t>(0x2a1a80)));
                    *Pointer<uint32_t>(n4) = 1;
                }
                if (i < 4)
                {
                    Float f2 = asFloat(*Pointer<uint32_t>(n3));
                    int n5 = n2 + 0x1e2d2b0;
                    CFrame_SetScale2(*Pointer<uint32_t>(n5), f2, f2, f2);
                    CFrame_SetPosition2(*Pointer<uint32_t>(n5), 0.0f, asFloat(*Pointer<uint32_t>(0x2a1bf4)) + Float(i) / 100.0f, 0.0f);
                    Float f3 = 128.0f - 40.0f * asFloat(*Pointer<uint32_t>(n3));
                    int n6 = frame + 0x5c;
                    Member(FVector, w, uint32_t(n6)) = f3.bits;
                    if (f3 < 0.0f)
                        Member(FVector, w, uint32_t(n6)) = 0;
                    MGSetAmbient(frame + 0x50);
                    Pointer<GsAlphaReg> gsAlphaReg(frame + 0x68);
                    gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
                    Pointer<GsAlphaFields>(frame + 0x68)->blend &= -4;
                    Pointer<GsAlphaFields>(frame + 0x68)->blend = (Pointer<GsAlphaFields>(frame + 0x68)->blend & -13) | 8;
                    Pointer<GsAlphaFields>(frame + 0x68)->blend &= -49;
                    Pointer<GsAlphaFields>(frame + 0x68)->blend = (Pointer<GsAlphaFields>(frame + 0x68)->blend & -193) | 64;
                    setAlphaFlag(0, gsAlphaReg);
                    MGDraw(*Pointer<uint32_t>(n5));
                    setAlphaFlag(0, 0x2a23e8);
                }
            }
            i++;
        }
    }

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
            r[17].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]))) & 0x3fff;
            r[3].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0])));
            r[18].ud[0] = r[3].ud[0] & 0x3fff;
            r[19].ud[0] = static_cast<uint64_t>(sd(((DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]) >> 14) & 0x3f) << 32) >> 32);
            r[16].ud[0] = static_cast<uint64_t>(sd(((DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) >> 14) & 0x3f) << 32) >> 32);
            r[20].ud[0] = sx(((((r[20].uw[0] << 1) + r[20].uw[0]) << 2) + r[20].uw[0]) << 2);
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(0x1de1b44u + r[20].uw[0]);
            r[1].ud[0] = 0x1de0000;
            titleFace(call.ram).faceIndexA = DC_MEMBER(CScriptActor, eyeCell, call.ram, r[2].uw[0]);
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
            r[2].ud[0] = sx(titleFace(call.ram).baseY - r[3].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[4].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[2].uw[0];
            r[2].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[5].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(r[3].uw[0] - titleFace(call.ram).offsetA);
            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
            DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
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
            r[2].ud[0] = sx(0x1de1b4cu + r[20].uw[0]);
            r[1].ud[0] = 0x1de0000;
            titleFace(call.ram).faceIndexB = DC_MEMBER(CScriptActor, mouthCell, call.ram, r[2].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(titleFace(call.ram).cellHeightB);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(titleFace(call.ram).faceIndexB + 0x1);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(titleFace(call.ram).baseY - r[3].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0x180;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[3].uw[0];
            r[2].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[4].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(r[3].uw[0] - titleFace(call.ram).offsetB);
            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
            DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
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
    out:
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc8930, 0x1dc8960, 0x1dc8970, 0x1dc8988, 0x1dc899c, 0x1dc89a8, 0x1dc89b4, 0x1dc89d8,
                              0x1dc89f8, 0x1dc8b2c, 0x1dc8bc4, 0x1dc8bd4, 0x1dc8be4, 0x1dc8bfc, 0x1dc8c10, 0x1dc8c1c,
                              0x1dc8c28);
}
