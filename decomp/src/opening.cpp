// The title overlay's opening (the story's prologue before the title): OpeningInit sets it up, MotionProcess steps its
// scenes' motion (OpeningInit: the data buffers, the packet buffer, the camera, the render info, the script, messages
// and scene, the opening's process, its words and the fade out from black), DrawMess draws its subtitles, OpBgmPlay
// starts its music (the sound queue's first piece, or its second form) and takes the next cue from its table,
// OpB_SoundProcess plays scene B's sounds. The music's mode, the cue and its index left guest RAM for the native world
// (world.h: opBgm...), and so did the scenes' furthest end (opMotionEnd), the subtitles' last message and blink
// (opMess...) and scene B's two rests (opB...). OpeningLoop runs a frame of it, LoadMessage loads the subtitles and
// LoadSceneBG the scenes' backgrounds: the message and scene buffers, the scenes' load (its scene, slot and state), the
// end's byte and frames left too (world.h: opMessages, opScene..., opEnding, opEndFrames). OpB_MotionProcess moves
// scene B's characters, bones, cloths and object animations; its frame last seen left too (world.h: opBMotionFrame).
// OpA_InitProcess sets scene A up and LoadMotionData steps its dancers' motions; their index and end mark left too
// (world.h: opAMotion, opAMotionEnd); OpA_MotionProcess moves scene A's characters and shakes its camera (world.h:
// opAShake, opALift, and the title cloud's byte titleCloudUp). OpB_InitProcess2 finishes scene B's set-up; its map
// object's model left too (world.h: opBModel). OpD_InitProcess and OpD_InitProcess2 set scene D up (the sky's ambient
// native: opDAmbient), OpD_DrawProcess draws it (its sprite fades left: world.h: opDFade) and LensFreaProcess draws its
// lens flare (through the guest LensFlare); the flare's model left too (world.h: opDFlareModel). OpC_InitProcess3 and
// OpC_InitProcess5 load scene C's third and fifth parts (the sound frame and effect buffer left: world.h:
// opCSoundFrame, opCEffectBuffer), OpC_SoundProcess plays scene C's sounds and OpC_MotionProcess moves its characters,
// cloth, wind and camera; their statics left too (world.h: opCSound..., opCMotion...). The opening's other words stay.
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        // OpeningInit's calls in order: the callee and its return address.
        struct Step
        {
            uint32_t callee, site;
        };
        constexpr uint32_t kWait = 0x153f70, kSetDataBuffer = 0x125a90, kAlloc = 0x1278a0, kCamera = 0x1e095e0,
                           kFade = 0x1e0e5b0;
        constexpr Step kOpening[] = {
            {kWait, 0x1daf1d0},          {0x125990, 0x1daf1d8},       {kSetDataBuffer, 0x1daf1ec},
            {kAlloc, 0x1daf200},         {kSetDataBuffer, 0x1daf21c}, {kSetDataBuffer, 0x1daf230},
            {kSetDataBuffer, 0x1daf248}, {kSetDataBuffer, 0x1daf25c}, {kSetDataBuffer, 0x1daf270},
            {kSetDataBuffer, 0x1daf284}, {kSetDataBuffer, 0x1daf298}, {kAlloc, 0x1daf2ac},
            {kSetDataBuffer, 0x1daf2c8}, {kSetDataBuffer, 0x1daf2dc}, {kSetDataBuffer, 0x1daf2f4},
            {0x125ae0, 0x1daf308},       {0x1242f0, 0x1daf32c},       {0x124260, 0x1daf350},
            {0x124b70, 0x1daf368},       {0x124bb0, 0x1daf37c},       {0x124ae0, 0x1daf39c},
            {0x1247d0, 0x1daf3b0},       {0x124650, 0x1daf3c4},       {0x12d6e0, 0x1daf3ec},
            {kWait, 0x1daf3f4},          {0x1dabd80, 0x1daf40c},      {kWait, 0x1daf414},
            {0x1daf4c0, 0x1daf41c},      {kWait, 0x1daf424},          {0x1daf6c0, 0x1daf42c},
            {kWait, 0x1daf434},          {0x1db4ec0, 0x1daf43c},      {0x1dad220, 0x1daf490},
            {0x1dad1e0, 0x1daf4ac},
        };
        // The data buffers' calls: r2 as the original leaves it, the buffer and the size.
        struct Buffer
        {
            uint32_t site, r2, buffer, size;
        };
        constexpr Buffer kBuffers[] = {
            {0x1daf1ec, 0x2b0000, 0x2ab010, 0x1d4c},    {0x1daf200, 0x2b0000, 0x2ab010, 0x10d8},
            {0x1daf21c, 0x30000, 0x1defe00, 0x3dc48},   {0x1daf230, 0x1df0000, 0x1defe40, 0xfde8},
            {0x1daf248, 0x40000, 0x1defe60, 0x4fd58},   {0x1daf25c, 0x1df0000, 0x1defe80, 0x3a98},
            {0x1daf270, 0x1df0000, 0x1defe90, 0x3a98},  {0x1daf284, 0x1df0000, 0x1defea0, 0x3a98},
            {0x1daf298, 0x1df0000, 0x1defed0, 0x3a98},  {0x1daf2ac, 0x1df0000, 0x1defed0, 0x3a98},
            {0x1daf2c8, 0x20000, 0x1defeb0, 0x26f0c},   {0x1daf2dc, 0x1df0000, 0x1defec0, 0x7530},
            {0x1daf2f4, 0x50000, 0x2ab030, 0x56ab8},    {0x1daf308, 0x40000, 0x9c40, 0x42a68},
        };

        // The registers OpeningInit gives the call returning at `site`.
        void openingArgs(const Call &call, uint32_t site)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            for (const Buffer &b : kBuffers)
                if (b.site == site)
                {
                    r[2].ud[0] = b.r2;
                    r[4].ud[0] = sx(b.buffer);
                    r[5].ud[0] = b.size;
                    return;
                }
            const auto camera = [&] {
                r[2].ud[0] = 0x1e10000;
                r[4].ud[0] = sx(kCamera);
            };
            switch (site)
            {
            case 0x1daf32c: // CCamera::SetRef(frame 0, 0, 0, 0)
            case 0x1daf350: // CCamera::SetPos(frame 0, 0, 0, 0)
                f[12] = f[13] = f[14] = 0;
                camera();
                r[5] = {};
                break;
            case 0x1daf368: // CCameraFollow::SetDistance(80)
                r[2].ud[0] = 0x42a00000;
                f[12] = 0x42a00000;
                camera();
                break;
            case 0x1daf37c: // CCameraFollow::SetHeight(0)
            case 0x1daf3c4: // CCamera::SetSpeed(0)
                f[12] = 0;
                camera();
                break;
            case 0x1daf39c: // CCameraFollow::SetFollow(0, 0, 0)
                f[12] = f[13] = f[14] = 0;
                camera();
                break;
            case 0x1daf3b0: // CCameraFollow::Step(0)
                camera();
                r[5] = {};
                break;
            case 0x1daf3ec: // MGSetRenderInfo(800, 6, 65535)
                r[2].ud[0] = 0x44480000;
                f[12] = 0x44480000;
                r[2].ud[0] = 0x40c00000;
                f[13] = 0x40c00000;
                r[2].ud[0] = 0xffff;
                f[0] = 0xffff;
                f[14] = bozo::ps2f::fromInt(f[0]);
                break;
            case 0x1daf40c: // CScript::Load(0x1DE1B00, its file name)
                r[2].ud[0] = 0x1de0000;
                r[4].ud[0] = sx(0x1de1b00);
                r[5].ud[0] = sx(0x1ddbf90);
                break;
            case 0x1daf490: // CDispFade::FadeInit(128)
                r[2].ud[0] = 0x43000000;
                f[12] = 0x43000000;
                r[2].ud[0] = 0x1e10000;
                r[4].ud[0] = sx(kFade);
                break;
            case 0x1daf4ac: // CDispFade::FadeOutStart(128, 0)
                r[2].ud[0] = 0x43000000;
                f[12] = 0x43000000;
                r[2].ud[0] = 0x1e10000;
                r[4].ud[0] = sx(kFade);
                r[5] = {};
                break;
            default:
                break;
            }
        }

        // What OpeningInit does with the call's return at `site`.
        void openingAfter(const Call &call, uint32_t site)
        {
            auto &r = call.ctx->r;
            World &w = world();
            switch (site)
            {
            case 0x1daf200:
                w.opMessages = r[2].uw[0];
                break;
            case 0x1daf2ac:
                w.opSceneBuffer = r[2].uw[0];
                break;
            case 0x1daf43c:
                w.opMotionPaused = 0;
                world().opDancerScene = 0;
                w.opSceneSlot = 0;
                r[2].ud[0] = 3;
                w.opSceneIndex = 3;
                r[2].ud[0] = 2;
                w.opSceneState = 2;
                w.opSceneRead = 0;
                world().opPause = 0;
                w.opEnding = 0;
                w.opEndFrames = 0;
                w.opBgmMode = 0;
                w.opBgmIndex = 0;
                r[2].ud[0] = 0x7f;
                w.opBgmCue = 0x7f;
                break;
            default:
                break;
            }
        }
    }

    // void OpeningInit(): the calls of kOpening in order, each given its registers (openingArgs) and its return used
    // (openingAfter): the buffers (two of them allocated: the messages' and the scenes', world.h: opMessages,
    // opSceneBuffer), the camera on nothing at 80, the render info, the script, the messages, the scene and
    // OpA_InitProcess, each after a frame (wait_now_loading_vsync); the opening's words cleared (the steps at 3 and 2,
    // the music's cue 127) and the fade from 128.
    DC_OVERLAY_ROUTINE(title, 0x1daf1c0, "OpeningInit__Fv", calls, none)
    {
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr size_t kCount = sizeof kOpening / sizeof kOpening[0];
        size_t i = 0;
        if (call.from)
        {
            while (i < kCount && kOpening[i].site != call.from)
                ++i;
            openingAfter(call, kOpening[i].site);
            ++i;
        }
        else
            call.open(0x10, saves);
        for (; i < kCount; ++i)
        {
            openingArgs(call, kOpening[i].site);
            if (call.callGuest(8, kOpening[i].callee, kOpening[i].site))
                return;
            openingAfter(call, kOpening[i].site);
        }
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1daf1c0, 0x1daf1d0, 0x1daf1d8, 0x1daf1ec, 0x1daf200, 0x1daf21c, 0x1daf230, 0x1daf248,
                       0x1daf25c, 0x1daf270, 0x1daf284, 0x1daf298, 0x1daf2ac, 0x1daf2c8, 0x1daf2dc, 0x1daf2f4,
                       0x1daf308, 0x1daf32c, 0x1daf350, 0x1daf368, 0x1daf37c, 0x1daf39c, 0x1daf3b0, 0x1daf3c4,
                       0x1daf3ec, 0x1daf3f4, 0x1daf40c, 0x1daf414, 0x1daf41c, 0x1daf424, 0x1daf42c, 0x1daf434,
                       0x1daf43c, 0x1daf490, 0x1daf4ac);
    DC_OVERLAY_WAITS(title, 0x1daf1c0);

    // void OpBgmPlay(): the sound queue (gp - 0x72C4) plays its first piece (SQ_Play(0, 0); SQ_Play(0, 0, 0) when
    // the mode is set); the next cue from the table at 0x1DD5C10 (eight words, copied to the frame) by the index,
    // which moves on.
    DC_OVERLAY_FUNCTION(title, 0x1db0eb0, "OpBgmPlay__Fv", void, OpBgmPlay, ())
    {
        Frame<0x30> frame;
        World &w = world();
        int n = frame + 0x10;
        Quad quad = *Pointer<Quad>(0x1dd5c20);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dd5c10);
        *Pointer<Quad>(n + 16) = quad;
        if (!w.opBgmMode)
            CSound_SQ_Play(0x2a252c, 0, 0);
        else
            CSound_SQ_Play2(0x2a252c, 0, 0, 0);
        int opBgmIndex = w.opBgmIndex;
        w.opBgmCue = Pointer<OpBgmPlayFrame>(frame + 0)->cues[opBgmIndex];
        w.opBgmIndex = opBgmIndex + 1;
    }

    // void MotionProcess() (the opening's, 0x1DB0090): the fade the script asks for (0x1DE1B08: 1 in, 2 out, 3 and 4
    // the same at once; asked once) started. A scene's motion being read (0x1DE1FE8) once read in (ReadBGSync, waited
    // out when busy): its frames, end and speed kept (0x1E0CDE0), the scene (opDancerScene: 0..2) moved on after the
    // first (opSceneRead), its background's load let go on (opSceneState 0), its frame count set. The scene's frame
    // held at its last; unless paused (opMotionPaused, which only OpeningInit sets: 0): the camera given, the furthest
    // end held (the last frame, kept natively), the frame set back by the speed when stopped (opPause) or on the
    // script's word 0x1DE1B24, SetMotionEX and the scene's background loaded. Then, unless stopped, the act's motion
    // (0x1DE1B18: 0..9, through the table at 0x1DDD7A0: OpA, OpB, OpC, OpD). The furthest end left guest RAM for the
    // native world (world.h: opMotionEnd).
    DC_OVERLAY_ROUTINE(title, 0x1db0090, "MotionProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kFade = 0x1e0e5b0, kScenes = 0x1e09bc0, kSync = 0x13ee30;
        struct Act
        {
            uint32_t target, callee, site;
        };
        static constexpr Act kActs[] = {
            {0x1db03a8, 0x1db6bf0, 0x1db03b0}, {0x1db03b8, 0x1dba8c0, 0x1db03c0}, {0x1db03c8, 0x1dba8c0, 0x1db03d0},
            {0x1db03d8, 0x1dbf300, 0x1db03e0}, {0x1db03e8, 0x1dbf300, 0x1db03f0}, {0x1db03f8, 0x1dbf300, 0x1db0400},
            {0x1db0408, 0x1dbf300, 0x1db0410}, {0x1db0418, 0x1dbf300, 0x1db0420}, {0x1db0428, 0x1dc50d0, 0x1db0430},
            {0x1db0438, 0x1dc50d0, 0x1db0440}};
        uint32_t target = 0;
        switch (call.from)
        {
        case 0x1db00f4:
        case 0x1db0120:
        case 0x1db014c:
        case 0x1db0178: goto faded;
        case 0x1db0198: goto synced;
        case 0x1db0244: goto busy;
        case 0x1db024c: goto busySynced;
        case 0x1db0364: goto motionSet;
        case 0x1db036c: goto loaded;
        case 0x1db03a8:
        case 0x1db03b8:
        case 0x1db03c8:
        case 0x1db03d8:
        case 0x1db03e8:
        case 0x1db03f8:
        case 0x1db0408:
        case 0x1db0418:
        case 0x1db0428:
        case 0x1db0438: target = call.from; goto act;
        case 0x1db03b0:
        case 0x1db03c0:
        case 0x1db03d0:
        case 0x1db03e0:
        case 0x1db03f0:
        case 0x1db0400:
        case 0x1db0410:
        case 0x1db0420:
        case 0x1db0430:
        case 0x1db0440: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).fadeRequest);
        {
            int fade = 0;
            for (int k = 4; k >= 1; --k)
            {
                r[3].ud[0] = static_cast<uint64_t>(k);
                if (r[4].ud[0] == static_cast<uint64_t>(k))
                {
                    fade = k;
                    break;
                }
            }
            if (fade == 0)
                goto read;
            r[2].ud[0] = 0x1e10000;
            r[4].ud[0] = sx(kFade);
            r[1].ud[0] = 0x1de0000;
            f[12] = opScript(call.ram).fadeTime;
            r[5].ud[0] = fade >= 3 ? 1 : 0;
            static constexpr uint32_t kCallee[5] = {0, 0x1dad200, 0x1dad1e0, 0x1dad200, 0x1dad1e0};
            static constexpr uint32_t kSite[5] = {0, 0x1db00f4, 0x1db0120, 0x1db014c, 0x1db0178};
            if (call.callGuest(8, kCallee[fade], kSite[fade])) // CDispFade::FadeInStart / FadeOutStart
                return;
        }
    faded:
        r[1].ud[0] = 0x1de0000;
        opScript(call.ram).fadeRequest = 0;
    read:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).motionReading;
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, kSync, 0x1db0198)) // ReadBGSync
                return;
        synced:
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1de0000;
                opMotionInfo(call.ram).firstFrame = opScript(call.ram).motionStart;
                opMotionInfo(call.ram).length = opScript(call.ram).motionEnd;
                f[0] = opScript(call.ram).motionSpeed;
                opMotionInfo(call.ram).speed = f[0];
                opScript(call.ram).motionReading = 0;
                r[4].ud[0] = sx(w.opSceneRead);
                r[3].ud[0] = 1;
                if (r[4].ud[0] == 1)
                {
                    r[3].ud[0] = sx(world().opDancerScene + 1);
                    world().opDancerScene = r[3].uw[0];
                    r[3].ud[0] = sx(world().opDancerScene);
                    r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 3 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        world().opDancerScene = 0;
                    w.opSceneState = 0;
                }
                r[3].ud[0] = 1;
                w.opSceneRead = 1;
                r[1].ud[0] = 0x1de0000;
                f[0] = bozo::ps2f::fromInt(opScript(call.ram).motionStart);
                r[4].ud[0] = sx(world().opDancerScene);
                r[3].ud[0] = 0x11b0;
                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                r[3].ud[0] = sx(kScenes + r[4].uw[0]);
                word(call, r[3].uw[0]) = f[0];
                goto frame;
            }
            for (;;)
            {
            busy:
                if (call.callGuest(8, kSync, 0x1db024c))
                    return;
            busySynced:
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1db0244))
                    return;
            }
        }
    frame:
    {
        r[4].ud[0] = sx(world().opDancerScene);
        r[3].ud[0] = 0x11b0;
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(kScenes);
        r[5].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        f[1] = word(call, r[5].uw[0]);
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).motionEnd);
        r[4].ud[0] = sx(r[3].uw[0] - 1);
        f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
        const bool le = bozo::ps2f::le(f[1], f[0]);
        call.leaveCondition(le);
        if (!le)
            word(call, r[5].uw[0]) = f[0];
        r[3].ud[0] = sx(w.opMotionPaused);
        if (r[3].ud[0] != 0)
            goto loaded;
        r[3].ud[0] = sx(0x1e095e0);
        r[2].ud[0] = sx(0x1e09be0 + r[6].uw[0]);
        DC_MEMBER(CCharacter, motionCamera, call.ram, r[2].uw[0]) = r[3].uw[0];
        f[1] = w.opMotionEnd;
        f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
        const bool le2 = bozo::ps2f::le(f[1], f[0]);
        call.leaveCondition(le2);
        if (!le2)
            w.opMotionEnd = f[0];
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
        {
            f[1] = w.opMotionEnd;
            r[1].ud[0] = 0x1de0000;
            f[0] = bozo::fsub(call.ctx, f[1], opScript(call.ram).motionSpeed);
            word(call, r[5].uw[0]) = f[0];
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).waiting);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1)
        {
            f[1] = w.opMotionEnd;
            f[0] = bozo::fsub(call.ctx, f[1], opScript(call.ram).motionSpeed);
            word(call, r[5].uw[0]) = f[0];
        }
        r[3].ud[0] = sx(0x1e098d0u + r[6].uw[0]);
        r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, 0x1e0998c + r[6].uw[0]));
        r[5].ud[0] = sx(r[3].uw[0] + 0x2e0);
        r[2].ud[0] = 0x1e10000;
        r[6].ud[0] = sx(0x1e0cde0);
        r[7].ud[0] = sx(r[3].uw[0] + 0x2f0);
        r[8].ud[0] = sx(gpWord(call, -0x6800));
        if (call.callGuest(8, 0x148d00, 0x1db0364)) // SetMotionEX
            return;
    }
    motionSet:
        if (call.callGuest(8, 0x1daf7e0, 0x1db036c)) // LoadSceneBG
            return;
    loaded:
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] != 0)
            goto out;
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(opScript(call.ram).act);
        r[1].ud[0] = r[5].ud[0] < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddd7a0);
        r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
        target = r[3].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
            return;
    act:
        for (const Act &a : kActs)
            if (a.target == target)
            {
                if (call.callGuest(8, a.callee, a.site)) // OpA..OpD_MotionProcess
                    return;
                goto out;
            }
        // (the table is the overlay's own, 0x1DDD7A0: these ten targets)
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db0090, 0x1db00f4, 0x1db0120, 0x1db014c, 0x1db0178, 0x1db0198, 0x1db0244, 0x1db024c,
                       0x1db0364, 0x1db036c, 0x1db03a8, 0x1db03b0, 0x1db03b8, 0x1db03c0, 0x1db03c8, 0x1db03d0,
                       0x1db03d8, 0x1db03e0, 0x1db03e8, 0x1db03f0, 0x1db03f8, 0x1db0400, 0x1db0408, 0x1db0410,
                       0x1db0418, 0x1db0420, 0x1db0428, 0x1db0430, 0x1db0438, 0x1db0440);

    // void DrawMess(): the opening's subtitles (the window at 0x1E0CDF0). Before act 7 its + 0xB0 cleared. With a
    // message (0x1DE1FEC) its textures sent again; a new message (the last kept natively, 0 at first) remakes the
    // window; otherwise, unless stopped, its time (0x1DE1FF0) runs down by the speed and ends it. On the script's
    // word 0x1DE1B24 the time is twice the speed and, the window waiting (state 3, or 5 when its + 0xB0 is clear),
    // the "next" mark blinks (16 frames on of 32, its counter kept natively). The window's place from the script
    // (centred, a pointer's tail when 0x1DE2000 is set, leaning by a third of its offset), its alpha 0.1, remade if
    // asked (mesWinRemake), stepped, popped in and drawn. The last message, the blink counter and their first-call
    // bytes left guest RAM for the native world (world.h: opMess...).
    DC_OVERLAY_FUNCTION(title, 0x1db0ae0, "DrawMess__Fv", void, DrawMess, ())
    {
        World &w = world();
        if (int(opScript().act) >= 7)
            opMes1().autoPage = 0;
        if (!opScript().message)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, opMes1().fontTexture);
        if (!w.opMessStarted)
        {
            w.opMessLast = 0;
            w.opMessStarted = 1;
        }
        int message = opScript().message;
        if (message != w.opMessLast)
        {
            w.opMessLast = message;
            w.mesWinRemake = 1;
        }
        else
        {
            if (!w.opPause)
            {
                Float messageTime = asFloat(opScript().messageTime);
                Float motionSpeed = asFloat(opScript().motionSpeed);
                if (messageTime <= motionSpeed)
                    opScript().message = 0;
                else
                    opScript().messageTime = (messageTime - motionSpeed).bits;
            }
            opMes1().bottomMark = 0;
            if (opScript().waiting)
            {
                opScript().messageTime = (2.0f * asFloat(opScript().motionSpeed)).bits;
                if (ClsMes_State(0x1e0cdf0) != 3 && (opMes1().autoPage || ClsMes_State(0x1e0cdf0) != 5))
                    opMes1().bottomMark = 0;
                else
                {
                    if (!w.opMessBlinkStarted)
                    {
                        w.opMessBlink = 0;
                        w.opMessBlinkStarted = 1;
                    }
                    if (int(w.opMessBlink) < 16)
                        opMes1().bottomMark = 1;
                    else
                        opMes1().bottomMark = 0;
                    w.opMessBlink++;
                    if (int(w.opMessBlink) >= 32)
                        w.opMessBlink = 0;
                }
            }
        }
        opMes1().pageAutoFrames = opScript().messageAutoFrames;
        int messageX = opScript().messageX;
        opMes1().x = messageX;
        int messageY = opScript().messageY;
        opMes1().y = messageY;
        int pointerX = opScript().pointerX;
        if (!pointerX)
            opMes1().tailLength = 0;
        else
        {
            opMes1().tailLength = 64;
            opMes1().tailTargetX = pointerX;
            opMes1().tailTargetY = opScript().pointerY;
        }
        opMes1().centerX = messageX;
        opMes1().centerY = messageY;
        int n = opMes1().frameX + (int(opMes1().frameWidth) >> 1);
        int n2 = (int(n - opMes1().tailTargetX)) >> 2;
        opMes1().tailBaseX = n - n2;
        if (pointerX)
        {
            int n3 = n2 / 3;
            int tailLength = opMes1().tailLength;
            opMes1().tailLength = n2 > 0 ? uint32_t(tailLength + n3) : uint32_t(tailLength - n3);
        }
        if (int(opMes1().tailTargetY) < int(opMes1().centerY))
            opMes1().tailBaseY = opMes1().frameY + 20;
        else
            opMes1().tailBaseY = opMes1().frameY + opMes1().frameHeight - 20;
        opMes1().fadeStep = *Pointer<uint32_t>(0x2a1870);
        if (w.mesWinRemake)
            w.mesWinRemake = ClsMes_MakeMesWin(0x1e0cdf0, opScript().message);
        ClsMes_Step(0x1e0cdf0);
        ClsMes_AbsFukidashiIn(0x1e0cdf0);
        ClsMes_DrawMesWin(0x1e0cdf0);
    }

    // void OpB_SoundProcess(): scene B's sounds. In its first part (0x1DE1B18 1), unless 0x1DE1D08: the sword's
    // swings (its point 0x1DF9E20, the frame count at 0x1DFA100 at 29 and at 39: SE 0x14 / 0x15 by the scene's frame
    // below 387, else 0x20 / 0x21 at 10, 400; then 4 frames' rest), and the wind's pan (0x1DD77A0's point, 100, 400,
    // SE 15 / 16 / 21); in its second (2): the music's two volumes eased (x0.95 (gp - 0x7FB8) when 0x1DE1B14 is 1;
    // x0.5 then x(gp - 0x7FC0) at kind 0x37), at kind 0x37 and step 6 the creature's cries (its point 0x1DF9E20, the
    // count at 0x1DFB2B0 at 135 / 145: SE 0x20 / 0x21 at 50, 300; 5 frames' rest), and the fire's pan (0x1DFAFD0, 100,
    // 200, SE 14 / 40 / 39). The two rests (function statics, each with its started byte) left guest RAM for the
    // native world (world.h: opBSwingRest, opBCryRest).
    DC_OVERLAY_ROUTINE(title, 0x1dbad20, "OpB_SoundProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        constexpr uint32_t kOpPlayVolPanSE = 0x1db0f40, kOpSetVolPanSE = 0x1db10a0, kOpGetVolSQ = 0x1db12f0,
                           kLitodp = 0x1103f0, kDpmul = 0x10fe78, kDptofp = 0x110648, kFptosi = 0x1110b0,
                           kSetVol = 0x146960, kCopy = 0x121830;
        // f12, f13 (the first set first), the point and the three ints (a3 ~0: a copy of a2's whole register).
        const auto se = [&](uint32_t first, uint32_t second, bool f12First, uint32_t point, uint32_t a1, uint32_t a2,
                            uint32_t a3, uint32_t callee, uint32_t site) {
            r[2].ud[0] = sx(first);
            (f12First ? f[12] : f[13]) = first;
            r[2].ud[0] = sx(second);
            (f12First ? f[13] : f[12]) = second;
            r[4].ud[0] = sx(call.sp() + point);
            r[5].ud[0] = a1;
            r[6].ud[0] = a2;
            if (a3 == ~0u)
                r[7] = r[6];
            else
                r[7].ud[0] = a3;
            return call.callGuest(8, callee, site);
        };
        const auto loadDouble = [&](int16_t off) { r[4].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(off)}; };
        switch (call.from)
        {
        case 0x1dbad94: goto swingPoint;
        case 0x1dbada4: goto swingCount;
        case 0x1dbae10: case 0x1dbae40: goto swingRest;
        case 0x1dbaeb0: case 0x1dbaee0: goto swingRest2;
        case 0x1dbaf30: goto out;
        case 0x1dbaf60: goto vol0;
        case 0x1dbaf6c: goto vol0d;
        case 0x1dbaf78: goto vol0f;
        case 0x1dbaf84: goto vol0i;
        case 0x1dbaf98: goto vol1Get;
        case 0x1dbafa4: goto vol1;
        case 0x1dbafb0: goto vol1d;
        case 0x1dbafc0: goto vol1m;
        case 0x1dbafcc: goto vol1f;
        case 0x1dbafd8: goto vol1i;
        case 0x1dbafec: goto kind;
        case 0x1dbb00c: goto half0;
        case 0x1dbb018: goto half0d;
        case 0x1dbb02c: goto half0m;
        case 0x1dbb038: goto half0f;
        case 0x1dbb044: goto half0i;
        case 0x1dbb058: goto half1Get;
        case 0x1dbb064: goto half1;
        case 0x1dbb070: goto half1d;
        case 0x1dbb080: goto half1m;
        case 0x1dbb08c: goto half1f;
        case 0x1dbb098: goto half1i;
        case 0x1dbb0ac: goto cries;
        case 0x1dbb100: goto cryPoint;
        case 0x1dbb110: goto cryCount;
        case 0x1dbb15c: case 0x1dbb1ac: goto cryRest;
        case 0x1dbb1d8: goto firePoint;
        case 0x1dbb200: goto out;
        default: break;
        }
        call.open(0x60, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(opScript(call.ram).act);
        r[4].ud[0] = 1;
        if (r[5].ud[0] != 1)
            goto second;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        f[20] = DC_MEMBER(CCharacter, motionFrame, call.ram, 0x1e09bc0 + r[3].uw[0]);
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(opScript(call.ram).actors[9].motion);
        if (r[2].ud[0] != 0)
            goto wind;
        r[2].ud[0] = sx(w.opBSwingRestStarted);
        if (r[2].ud[0] == 0)
        {
            w.opBSwingRest = 0;
            w.opBSwingRestStarted = 1;
        }
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1e00000;
        r[5].ud[0] = sx(0x1df9e20);
        if (call.callGuest(8, kCopy, 0x1dbad94)) // sceVu0CopyVector
            return;
    swingPoint:
        r[1].ud[0] = 0x1e00000;
        f[12] = opChara(call.ram, 9).motionFrame;
        if (call.callGuest(8, kFptosi, 0x1dbada4))
            return;
    swingCount:
    {
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opBSwingRest));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[3].uw[0] - 1);
            w.opBSwingRest = static_cast<int32_t>(r[2].uw[0]);
            goto wind;
        }
        const int64_t n = static_cast<int64_t>(r[2].ud[0]);
        r[1].ud[0] = n < 29 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = n < 30 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x183;
                f[0] = bozo::ps2f::fromInt(0x183);
                const bool lt = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(lt);
                if (lt)
                {
                    if (se(0x41200000, 0x43c80000, true, 0x20, 0xe, 0x15, 0x14, kOpPlayVolPanSE, 0x1dbae10))
                        return;
                }
                else if (se(0x43c80000, 0x41200000, false, 0x20, 0xe, 0x15, 0x20, kOpPlayVolPanSE, 0x1dbae40))
                    return;
                goto swingRest;
            }
        }
        r[1].ud[0] = n < 39 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto wind;
        r[1].ud[0] = n < 40 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto wind;
        r[2].ud[0] = 0x183;
        f[0] = bozo::ps2f::fromInt(0x183);
        const bool lt = bozo::ps2f::lt(f[20], f[0]);
        call.leaveCondition(lt);
        if (lt)
        {
            if (se(0x41200000, 0x43c80000, true, 0x20, 0xe, 0x15, ~0u, kOpPlayVolPanSE, 0x1dbaeb0))
                return;
        }
        else if (se(0x43c80000, 0x41200000, false, 0x20, 0xe, 0x15, 0x21, kOpPlayVolPanSE, 0x1dbaee0))
            return;
        goto swingRest2;
    }
    swingRest:
    swingRest2:
        r[2].ud[0] = 4;
        w.opBSwingRest = 4;
    wind:
        r[2].ud[0] = sx(0x1dd77a0);
        r[4].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        if (se(0x42c80000, 0x43c80000, true, 0x30, 0xf, 0x10, 0x15, kOpSetVolPanSE, 0x1dbaf30))
            return;
        goto out;
    second:
        r[3].ud[0] = 2;
        if (r[5].ud[0] != 2)
            goto out;
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(opScript(call.ram).cue);
        if (r[2].ud[0] != r[4].ud[0])
            goto kind;
        r[4] = {};
        if (call.callGuest(8, kOpGetVolSQ, 0x1dbaf60))
            return;
    vol0:
        r[4] = r[2];
        if (call.callGuest(8, kLitodp, 0x1dbaf6c))
            return;
    vol0d:
        r[4] = r[2];
        if (call.callGuest(8, kDptofp, 0x1dbaf78))
            return;
    vol0f:
        f[12] = f[0];
        if (call.callGuest(8, kFptosi, 0x1dbaf84))
            return;
    vol0i:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        r[6] = r[2];
        if (call.callGuest(8, kSetVol, 0x1dbaf98)) // CSound::SetVol
            return;
    vol1Get:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kOpGetVolSQ, 0x1dbafa4))
            return;
    vol1:
        r[4] = r[2];
        if (call.callGuest(8, kLitodp, 0x1dbafb0))
            return;
    vol1d:
        loadDouble(-0x7fb8);
        r[5] = r[2];
        if (call.callGuest(8, kDpmul, 0x1dbafc0))
            return;
    vol1m:
        r[4] = r[2];
        if (call.callGuest(8, kDptofp, 0x1dbafcc))
            return;
    vol1f:
        f[12] = f[0];
        if (call.callGuest(8, kFptosi, 0x1dbafd8))
            return;
    vol1i:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6] = r[2];
        if (call.callGuest(8, kSetVol, 0x1dbafec))
            return;
    kind:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).step);
        r[2].ud[0] = 0x37;
        if (r[3].ud[0] == 0x37)
        {
            r[4] = {};
            if (call.callGuest(8, kOpGetVolSQ, 0x1dbb00c))
                return;
        half0:
            r[4] = r[2];
            if (call.callGuest(8, kLitodp, 0x1dbb018))
                return;
        half0d:
            r[3].ud[0] = 0x3fe00000;
            r[4].ud[0] = r[3].ud[0] << 32; // 0.5
            r[5] = r[2];
            if (call.callGuest(8, kDpmul, 0x1dbb02c))
                return;
        half0m:
            r[4] = r[2];
            if (call.callGuest(8, kDptofp, 0x1dbb038))
                return;
        half0f:
            f[12] = f[0];
            if (call.callGuest(8, kFptosi, 0x1dbb044))
                return;
        half0i:
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5] = {};
            r[6] = r[2];
            if (call.callGuest(8, kSetVol, 0x1dbb058))
                return;
        half1Get:
            r[4].ud[0] = 1;
            if (call.callGuest(8, kOpGetVolSQ, 0x1dbb064))
                return;
        half1:
            r[4] = r[2];
            if (call.callGuest(8, kLitodp, 0x1dbb070))
                return;
        half1d:
            loadDouble(-0x7fc0);
            r[5] = r[2];
            if (call.callGuest(8, kDpmul, 0x1dbb080))
                return;
        half1m:
            r[4] = r[2];
            if (call.callGuest(8, kDptofp, 0x1dbb08c))
                return;
        half1f:
            f[12] = f[0];
            if (call.callGuest(8, kFptosi, 0x1dbb098))
                return;
        half1i:
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5].ud[0] = 1;
            r[6] = r[2];
            if (call.callGuest(8, kSetVol, 0x1dbb0ac))
                return;
        }
    cries:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).step);
        r[2].ud[0] = 0x37;
        if (r[3].ud[0] != 0x37)
            goto fire;
        r[3].ud[0] = sx(opScript(call.ram).actors[10].motion);
        r[2].ud[0] = 6;
        if (r[3].ud[0] != 6)
            goto fire;
        r[2].ud[0] = sx(w.opBCryRestStarted);
        if (r[2].ud[0] == 0)
        {
            w.opBCryRest = 0;
            r[2].ud[0] = 1;
            w.opBCryRestStarted = 1;
        }
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1e00000;
        r[5].ud[0] = sx(0x1df9e20);
        if (call.callGuest(8, kCopy, 0x1dbb100))
            return;
    cryPoint:
        r[1].ud[0] = 0x1e00000;
        f[12] = opChara(call.ram, 10).motionFrame;
        if (call.callGuest(8, kFptosi, 0x1dbb110))
            return;
    cryCount:
    {
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opBCryRest));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[3].uw[0] - 1);
            w.opBCryRest = static_cast<int32_t>(r[2].uw[0]);
            goto fire;
        }
        const int64_t n = static_cast<int64_t>(r[2].ud[0]);
        r[1].ud[0] = n < 135 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = n < 136 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (se(0x42480000, 0x43960000, true, 0x40, 0xe, 0x15, 0x20, kOpPlayVolPanSE, 0x1dbb15c))
                    return;
                goto cryRest;
            }
        }
        r[1].ud[0] = n < 145 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto fire;
        r[1].ud[0] = n < 146 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto fire;
        if (se(0x43960000, 0x42480000, false, 0x40, 0xe, 0x15, 0x21, kOpPlayVolPanSE, 0x1dbb1ac))
            return;
    }
    cryRest:
        r[2].ud[0] = 5;
        w.opBCryRest = 5;
    fire:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x1e00000;
        r[5].ud[0] = sx(0x1dfafd0);
        if (call.callGuest(8, kCopy, 0x1dbb1d8))
            return;
    firePoint:
        if (se(0x42c80000, 0x43480000, true, 0x50, 0xe, 0x28, 0x27, kOpSetVolPanSE, 0x1dbb200))
            return;
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbad20, 0x1dbad94, 0x1dbada4, 0x1dbae10, 0x1dbae40, 0x1dbaeb0, 0x1dbaee0, 0x1dbaf30,
                       0x1dbaf60, 0x1dbaf6c, 0x1dbaf78, 0x1dbaf84, 0x1dbaf98, 0x1dbafa4, 0x1dbafb0, 0x1dbafc0,
                       0x1dbafcc, 0x1dbafd8, 0x1dbafec, 0x1dbb00c, 0x1dbb018, 0x1dbb02c, 0x1dbb038, 0x1dbb044,
                       0x1dbb058, 0x1dbb064, 0x1dbb070, 0x1dbb080, 0x1dbb08c, 0x1dbb098, 0x1dbb0ac, 0x1dbb100,
                       0x1dbb110, 0x1dbb15c, 0x1dbb1ac, 0x1dbb1d8, 0x1dbb200);

    // void LoadMessage(): the subtitles' window (0x1E0CDF0) preset (ClsMes::Preset, 2) and placed (90, 350; scale
    // 1; 26 lines; font 0x1CF8B40; ...), its file for the language (gp - 0x7968, 0..6: a jump table at 0x1DDC040
    // naming one of five files) loaded into the message buffer (world.h: opMessages), which then is the window's
    // text, its first message at the offset its second half-word gives.
    DC_OVERLAY_ROUTINE(title, 0x1daf4c0, "LoadMessage__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        struct Language
        {
            uint32_t target, name;
        };
        static constexpr Language kLanguages[] = {{0x1daf5a0, 0x1ddbfb0}, {0x1daf5c0, 0x1ddbfc0}, {0x1daf5e0, 0x1ddbfc0},
                                                  {0x1daf600, 0x1ddbfe0}, {0x1daf620, 0x1ddc000}, {0x1daf640, 0x1ddc020},
                                                  {0x1daf660, 0x1ddbfc0}};
        uint32_t target = 0;
        switch (call.from)
        {
        case 0x1daf4dc: goto preset;
        case 0x1daf5a0: case 0x1daf5c0: case 0x1daf5e0: case 0x1daf600: case 0x1daf620: case 0x1daf640:
        case 0x1daf660:
            target = call.from;
            goto jump;
        case 0x1daf5b8: case 0x1daf5d8: case 0x1daf5f8: case 0x1daf618: case 0x1daf638: case 0x1daf658:
        case 0x1daf678:
            goto loaded;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(0x1e0cdf0);
        r[5].ud[0] = 2;
        if (call.callGuest(8, 0x14da60, 0x1daf4dc)) // ClsMes::Preset
            return;
    preset:
        for (const auto [a, v] : {std::pair{0x1e0cdf0u, 0x5au}, {0x1e0cdf4u, 0x15eu}, {0x1e0ce94u, 0x3f800000u},
                                  {0x1e0ce98u, 0x3f800000u}, {0x1e0e4b8u, 0u}, {0x1e0e53cu, 0x1au},
                                  {0x1e0e5a0u, 0x1cf8b40u}, {0x1e0ce4cu, 0x140u}, {0x1e0ce50u, 0xeau}, {0x1e0ce5cu, 8u},
                                  {0x1e0ce60u, 0x40u}, {0x1e0ce2cu, 0x136u}, {0x1e0ce30u, 0xd2u}})
            word(call, a) = v;
        r[3].ud[0] = 0xd2;
        r[1].ud[0] = 0x1e10000;
        r[5].ud[0] = sx(world().languageCode);
        r[1].ud[0] = r[5].ud[0] < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto loaded;
        r[4].ud[0] = sx(0x1ddc040);
        r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
        target = r[3].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
            return;
    jump:
        for (const Language &l : kLanguages)
            if (l.target == target)
            {
                r[2].ud[0] = 0x1de0000;
                r[4].ud[0] = sx(l.name);
                r[5].ud[0] = sx(w.opMessages);
                r[6] = {};
                if (call.callGuest(8, 0x13f360, l.target + 0x18)) // LoadFile
                    return;
                break;
            }
        // (the table is the overlay's own, 0x1DDC040: these seven targets)
    loaded:
        r[3].ud[0] = sx(w.opMessages);
        r[1].ud[0] = 0x1e10000;
        opMes1(call.ram).textBuf = r[3].uw[0];
        opMes1(call.ram).messageData = r[3].uw[0];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0] + 2}));
        r[3].ud[0] = sx(opMes1(call.ram).messageData + r[4].uw[0]);
        opMes1(call.ram).messageData = r[3].uw[0];
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1daf4c0, 0x1daf4dc, 0x1daf5a0, 0x1daf5b8, 0x1daf5c0, 0x1daf5d8, 0x1daf5e0, 0x1daf5f8,
                       0x1daf600, 0x1daf618, 0x1daf620, 0x1daf638, 0x1daf640, 0x1daf658, 0x1daf660, 0x1daf678);

    // void LoadSceneBG(): the scenes' background files (0x1DD5820: 63 name and size pairs, copied to the frame) read
    // one after another, until the end name (0x1DDD738): state 0 (once the reads are idle; every fifth scene the
    // background read restarted) starts the scene's file into the scene buffer, state 1 (once read) loads it as the
    // slot's pack data (three slots of 0x11B0 at 0x1E098D0, each one's + 8 at 0x1DEFE80 cleared) and moves on to the
    // next scene and slot, state 2 waits (MotionProcess sets 0 again). Its state left guest RAM for the native world
    // (world.h: opScene...).
    DC_OVERLAY_FUNCTION(title, 0x1daf7e0, "LoadSceneBG__Fv", void, LoadSceneBG, ())
    {
        Frame<0x400> frame;
        World &w = world();
        int i = 0x1dd5820;
        int i2 = frame + 0x10;
        int i3 = 63;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        if (*Pointer<uint32_t>((w.opSceneIndex << 3) + (frame + 0) + 16) == 0x1ddd738)
            return;
        int opSceneState = w.opSceneState;
        if (opSceneState == 2)
            return;
        if (opSceneState != 1)
        {
            if (opSceneState)
                return;
            do
            {
            } while (turn(ReadBGSync()));
            if (!(w.opSceneIndex % 5))
                StartReadBG();
            LoadFileBG(*Pointer<uint32_t>((w.opSceneIndex << 3) + (frame + 0) + 16), w.opSceneBuffer, 0);
            w.opSceneState = 1;
            return;
        }
        if (ReadBGSync())
            return;
        int opSceneSlot = w.opSceneSlot;
        int n = (opSceneSlot << 4) + 0x1defe80;
        *Pointer<uint32_t>(n + 8) = 0;
        CCharacter_LoadPackData(opSceneSlot * 4528 + 0x1e098d0, w.opSceneBuffer, *Pointer<uint32_t>((w.opSceneIndex << 3) + (frame + 0) + 20), n, 0);
        w.opSceneIndex++;
        w.opSceneSlot++;
        if (w.opSceneSlot >= 3)
            w.opSceneSlot = 0;
        w.opSceneState = 2;
    }

    // int OpeningLoop(): one frame of the opening: the background read, the pause; unless paused (opPause) the
    // script's step, the key wait and the scene change; the motion, sound and draw. Once ending (opEnding), 128
    // frames counted, then the sound stopped, the background black (alpha 128), the fade cancelled and 1; or 1 the
    // same way when the script's skip byte (0x1DE1B10) is set; else the sound's step and 0.
    DC_OVERLAY_ROUTINE(title, 0x1daf970, "OpeningLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        auto black = [&](uint32_t ret) {
            f[12] = 0;
            f[13] = f[12];
            r[2].ud[0] = 0x43000000;
            f[15] = 0x43000000; // 128.0f
            f[14] = f[12];
            return call.callGuest(8, 0x12e090, ret); // MGSetBGColor
        };
        switch (call.from)
        {
        case 0x1daf980: goto read;
        case 0x1daf988: goto paused;
        case 0x1daf9a4: goto stepped;
        case 0x1daf9ac: goto keyed;
        case 0x1daf9b4: goto changed;
        case 0x1daf9bc: goto moved;
        case 0x1daf9c4: goto sounded;
        case 0x1daf9cc: goto drawn;
        case 0x1dafa00: goto stopped;
        case 0x1dafa20: goto endBlack;
        case 0x1dafa28: goto ended;
        case 0x1dafa64: goto skipBlack;
        case 0x1dafa6c: goto ended;
        case 0x1dafa84: goto soundStepped;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x13ece0, 0x1daf980)) // ReadBG
            return;
    read:
        if (call.callGuest(8, 0x1dafc50, 0x1daf988)) // PauseProcess
            return;
    paused:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(0x1de1b00);
            if (call.callGuest(8, 0x1dabee0, 0x1daf9a4)) // CScript::Step
                return;
        stepped:
            if (call.callGuest(8, 0x1daff10, 0x1daf9ac)) // WaitKeyProcess
                return;
        keyed:
            if (call.callGuest(8, 0x1dafaa0, 0x1daf9b4)) // SceneChange
                return;
        }
    changed:
        if (call.callGuest(8, 0x1db0090, 0x1daf9bc)) // MotionProcess
            return;
    moved:
        if (call.callGuest(8, 0x1db0450, 0x1daf9c4)) // SoundProcess
            return;
    sounded:
        if (call.callGuest(8, 0x1db0780, 0x1daf9cc)) // DrawProcess
            return;
    drawn:
        r[2].ud[0] = w.opEnding;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.opEndFrames));
            r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                w.opEndFrames = static_cast<int32_t>(r[2].uw[0]);
                goto skip;
            }
            if (call.callGuest(8, 0x1dafed0, 0x1dafa00)) // SoundStop
                return;
        stopped:
            if (black(0x1dafa20))
                return;
        endBlack:
            if (call.callGuest(8, 0x1db1360, 0x1dafa28)) // FadeCansel
                return;
        }
        else
        {
        skip:
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = opScript(call.ram).halted;
            if (r[2].ud[0] == 0)
                goto step;
            if (black(0x1dafa64))
                return;
        skipBlack:
            if (call.callGuest(8, 0x1db1360, 0x1dafa6c)) // FadeCansel
                return;
        }
    ended:
        r[2].ud[0] = 1;
        goto out;
    step:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x145f20, 0x1dafa84)) // CSound::Step
            return;
    soundStepped:
        r[2] = {};
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1daf970, 0x1daf980, 0x1daf988, 0x1daf9a4, 0x1daf9ac, 0x1daf9b4, 0x1daf9bc, 0x1daf9c4,
                       0x1daf9cc, 0x1dafa00, 0x1dafa20, 0x1dafa28, 0x1dafa64, 0x1dafa6c, 0x1dafa84);
    DC_OVERLAY_WAITS(title, 0x1daf970);

    // void OpB_MotionProcess(): scene B's motion. Characters 8..11 (0x11B0 bytes each from 0x1DEFEE0): one with a
    // queued motion (0x1DE1B38, 0x34 apart) takes it at its current one's end; each gets its speed (0x1DE1B60) and
    // its motion afresh. The four bones named at 0x1DD7790 face the camera's characters (atan2 of their matrix's z
    // and x) and stand at their place; the wind is still. The scene's frame (0x1DE1B00) at 0x33 and 0x39 settles
    // two cloths (11 cloth steps each); its first part (0x1DE1B18 1) plays fourteen object animations, its second
    // the fire's (its speed by 0x1DE1B14). The frame last seen (a function static with its started byte) left guest
    // RAM for the native world (world.h: opBMotionFrame).
    DC_OVERLAY_FUNCTION(title, 0x1dba8c0, "OpB_MotionProcess__Fv", void, OpB_MotionProcess, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        int n5;
        for (int i = 8; turn(i < 12); i++)
        {
            int n = i * 52;
            if (Pointer<CScriptActor>(n + 0x1de1b30)->on)
            {
                int n2 = n + 0x1de1b38;
                int nextMotion = Member(CScriptActor, nextMotion, uint32_t(n2));
                if (nextMotion != -1)
                {
                    int n3 = i * 4528;
                    int n4 = n + 0x1de1b34;
                    if (asFloat(Member(CCharacter, motionFrame, uint32_t(n3 + 0x1df01d0))) <= Float(int(Pointer<MotionInfo>((Member(CScriptActor, motion, uint32_t(n4)) << 4) + Member(CCharacter, keyData, uint32_t(n3 + 0x1df0224)))->endFrame - 1)))
                        n5 = 0;
                    else
                        n5 = 1;
                    if (n5)
                    {
                        Member(CScriptActor, motion, uint32_t(n4)) = nextMotion;
                        Member(CScriptActor, nextMotion, uint32_t(n2)) = -1;
                    }
                }
                int n6 = i * 4528;
                Member(CCharacter, motionSpeed, uint32_t(n6 + 0x1df01d8)) = Member(CScriptActor, motionSpeed, uint32_t(n + 0x1de1b60));
                Member(CCharacter, motionNo, uint32_t(n6 + 0x1df0b48)) = Member(CScriptActor, motion, uint32_t(n + 0x1de1b34));
                Member(CCharacter, motionFlags, uint32_t(n6 + 0x1df0b44)) = 0;
                Member(CCharacter, motionOverride, uint32_t(n6 + 0x1df0b40)) = Float(-1.0f).bits;
            }
        }
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x1dd7790);
        for (int i2 = 0; turn(i2 < 4); i2++)
        {
            int frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c)), *Pointer<uint32_t>((i2 << 2) + (frame + 0) + 64));
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, frame + 0x50);
                Float atan2f2 = atan2f(asFloat(*Pointer<uint32_t>(frame + 0x70)), asFloat(*Pointer<uint32_t>(frame + 0x78)));
                int n7 = (i2 + 8) * 4528 + 0x1defee0;
                CCharacter_SetRotation3(n7, 0.0f, atan2f2, 0.0f);
                CCharacter_SetPosition3(n7, asFloat(*Pointer<uint32_t>(frame + 0x80)), asFloat(*Pointer<uint32_t>(frame + 0x84)), asFloat(*Pointer<uint32_t>(frame + 0x88)));
            }
        }
        *Pointer<uint32_t>(frame + 0x90) = 0;
        *Pointer<uint32_t>(frame + 0x98) = 0;
        *Pointer<uint32_t>(frame + 0x94) = 0;
        *Pointer<uint32_t>(frame + 0x9c) = 0;
        CWind_SetDir(0x1e2a320, frame + 0x90);
        CWind_SetVelocity(0x1e2a320, 0.0f);
        if (!w.opBMotionStarted)
        {
            w.opBMotionFrame = 0;
            w.opBMotionStarted = 1;
        }
        int step = opScript().step;
        if (w.opBMotionFrame != step)
        {
            w.opBMotionFrame = step;
            if (step == 51)
            {
                CCharacter_ClothStep(0x1df8c60, -1);
                for (int i3 = 0; turn(i3 < 10); i3++)
                    CCharacter_ClothStep(0x1df8c60, 0);
            }
            if (w.opBMotionFrame == 57)
            {
                CCharacter_ClothStep(0x1dfc170, -1);
                for (int i4 = 0; turn(i4 < 10); i4++)
                    CCharacter_ClothStep(0x1dfc170, 0);
            }
        }
        if (opScript().act == 1 && !w.opPause)
        {
            ObjAnimePlay(0x1e2a200);
            ObjAnimePlay(0x1e2a290);
            for (int i5 = 0; turn(i5 < 12); i5++)
                ObjAnimePlay((((i5 << 3) + i5) << 4) + 0x1e2a380);
        }
        if (opScript().act != 2)
            return;
        int cue = opScript().cue;
        if (cue == 1)
        {
            opDoor().end[1] = Float(-85.0f).bits;
            opDoor().speed[1] = *Pointer<uint32_t>(0x2a1bb8);
        }
        if (cue == 2)
        {
            opDoor().end[1] = 0;
            opDoor().speed[1] = *Pointer<uint32_t>(0x2a1af8);
        }
        if (w.opPause)
            return;
        ObjAnimePlay(0x1e2a170);
    }

    // void OpA_InitProcess(): scene A's set-up: two maps cleared, its script read (OPAnalyz), its textures and
    // models loaded, its data file, its data (LoadData), the sound's two reverbs, its sound file, four volumes and
    // the wind's sound, its dance's motion, two more files (the packs at the load buffer + 0x10C900 and at it) and the
    // background's read started; then its words: the motion index 1 and its end flag 0 (world.h: opAMotion,
    // opAMotionEnd), the others guest.
    DC_OVERLAY_ROUTINE(title, 0x1db4ec0, "OpA_InitProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kLoadFile = 0x13f360, kWait = 0x153f70, kSetReverb = 0x143c50, kSetVol = 0x146960;
        constexpr int16_t kSound = -0x72c4;
        // CSound::SetVol(&sound, se, 0x100).
        const auto volume = [&](uint32_t se, uint32_t ret) {
            r[4].ud[0] = sx(call.gpRelative(kSound));
            r[5].ud[0] = se;
            r[6].ud[0] = 0x100;
            return call.callGuest(8, kSetVol, ret);
        };
        switch (call.from)
        {
        case 0x1db4ee0: goto map1;
        case 0x1db4ef0: goto map2;
        case 0x1db4f00: goto analyzed;
        case 0x1db4f08: goto textured;
        case 0x1db4f10: goto modelled;
        case 0x1db4f28: goto fileLoaded;
        case 0x1db4f30: goto waited;
        case 0x1db4f38: goto dataLoaded;
        case 0x1db4f50: goto reverb1;
        case 0x1db4f68: goto reverb2;
        case 0x1db4f80: goto soundLoaded;
        case 0x1db4f94: goto volume1;
        case 0x1db4fa8: goto volume2;
        case 0x1db4fbc: goto volume3;
        case 0x1db4fd0: goto volume4;
        case 0x1db4ff0: goto played;
        case 0x1db4ff8: goto waited2;
        case 0x1db5000: goto danced;
        case 0x1db5024: goto pack1;
        case 0x1db503c: goto pack2;
        case 0x1db5044: goto reading;
        default: break;
        }
        call.open(0x10, saves);
        world().opObjCount = 0;
        world().opObjAnimeCount = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(0x1e1ba30);
        if (call.callGuest(8, 0x143aa0, 0x1db4ee0)) // CMap::Initialize
            return;
    map1:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(0x1e1a450);
        if (call.callGuest(8, 0x143aa0, 0x1db4ef0))
            return;
    map2:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddda10);
        if (call.callGuest(8, 0x1db1400, 0x1db4f00)) // OPAnalyz
            return;
    analyzed:
        if (call.callGuest(8, 0x1db5070, 0x1db4f08)) // LoadTexture
            return;
    textured:
        if (call.callGuest(8, 0x1db2930, 0x1db4f10)) // OPMdsLoad
            return;
    modelled:
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddda30);
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, kLoadFile, 0x1db4f28)) // LoadFile
            return;
    fileLoaded:
        if (call.callGuest(8, kWait, 0x1db4f30)) // wait_now_loading_vsync
            return;
    waited:
        if (call.callGuest(8, 0x1db5420, 0x1db4f38)) // LoadData
            return;
    dataLoaded:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5] = {};
        r[6].ud[0] = 4;
        r[7].ud[0] = 0x50;
        if (call.callGuest(8, kSetReverb, 0x1db4f50)) // CSound::SetReverb
            return;
    reverb1:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = 1;
        r[6].ud[0] = 4;
        r[7].ud[0] = 0x3c;
        if (call.callGuest(8, kSetReverb, 0x1db4f68))
            return;
    reverb2:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddda50);
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1db4f80)) // CSound::LoadSoundFileFromPack
            return;
    soundLoaded:
        if (volume(0xf, 0x1db4f94))
            return;
    volume1:
        if (volume(0xe, 0x1db4fa8))
            return;
    volume2:
        if (volume(0xd, 0x1db4fbc))
            return;
    volume3:
        if (volume(0xc, 0x1db4fd0))
            return;
    volume4:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x14;
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x145820, 0x1db4ff0)) // CSound::SE_Play
            return;
    played:
        if (call.callGuest(8, kWait, 0x1db4ff8))
            return;
    waited2:
        if (call.callGuest(8, 0x1db5750, 0x1db5000)) // SetDanceMotion
            return;
    danced:
        r[1].ud[0] = 0x10c900;
        r[5].ud[0] = sx(world().readBuffer + 0x10c900);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddda60);
        r[6] = {};
        if (call.callGuest(8, kLoadFile, 0x1db5024))
            return;
    pack1:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddda80);
        r[6] = {};
        if (call.callGuest(8, kLoadFile, 0x1db503c))
            return;
    pack2:
        if (call.callGuest(8, 0x13ecc0, 0x1db5044)) // StartReadBG
            return;
    reading:
        w.opAExtraFrames = 0;
        r[3].ud[0] = 1;
        w.opAMotion = 1;
        w.opAMotionEnd = 0;
        w.titleCloudUp = 0;
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db4ec0, 0x1db4ee0, 0x1db4ef0, 0x1db4f00, 0x1db4f08, 0x1db4f10, 0x1db4f28, 0x1db4f30,
                       0x1db4f38, 0x1db4f50, 0x1db4f68, 0x1db4f80, 0x1db4f94, 0x1db4fa8, 0x1db4fbc, 0x1db4fd0,
                       0x1db4ff0, 0x1db4ff8, 0x1db5000, 0x1db5024, 0x1db503c, 0x1db5044);
    DC_OVERLAY_WAITS(title, 0x1db4ec0);

    // void LoadMotionData(): scene A's next motion. While the index is under 10 and the dancer's motion (0x1DF6C44)
    // has reached its end: (but for motion 2) both dancers' packs loaded from the names at 0x1DD6980 + index * 8; the
    // two motions' first frames and lengths from 0x1DD6140 / 0x1DD61E0 (16 apart) set; the index on, and (but for 3)
    // the next packs' background reads started. Then the motion's wait cleared, and 0x1DF8718 set: 1, or 0 once the
    // dancer's frame has passed 225 (that mark kept: world.h: opAMotionEnd).
    DC_OVERLAY_FUNCTION(title, 0x1db90e0, "LoadMotionData__Fv", void, LoadMotionData, ())
    {
        Frame<0xb0> frame;
        World &w = world();
        int i = 0x1dd6980;
        int i2 = frame + 0x10;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        int opAMotion = w.opAMotion;
        if (opAMotion >= 10)
            return;
        if (asFloat(opChara(g_machine.ram, 6).motionFrame) > Float(int(*Pointer<uint32_t>(opChara(g_machine.ram, 6).keyData + 4) - 1)))
        {
            if (opAMotion != 2)
            {
                opCharaDataBuffer(g_machine.ram, 6).used = 0;
                CCharacter_LoadPackData2(0x1df6900, w.readBuffer + 0x10c900, Pointer<LoadMotionDataFrame>(frame + 0)->dancerFiles[opAMotion * 2 + 1], 0x1defe40, 0x1defe60, 0);
                CCharacter_LoadPackData2(0x1df7ab0, w.readBuffer, Pointer<LoadMotionDataFrame>(frame + 0)->partnerFiles[w.opAMotion * 2 + 1], 0x1defe40, 0x1defe60, 0);
            }
            *Pointer<uint32_t>(*Pointer<uint32_t>(0x1df6c44)) = *Pointer<uint32_t>((w.opAMotion << 4) + 0x1dd6140);
            *Pointer<uint32_t>(*Pointer<uint32_t>(0x1df6c44) + 4) = *Pointer<uint32_t>((w.opAMotion << 4) + 0x1dd6144);
            *Pointer<uint32_t>(0x1df6bf0) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1df6c44)))).bits;
            *Pointer<uint32_t>(*Pointer<uint32_t>(0x1df7df4)) = *Pointer<uint32_t>((w.opAMotion << 4) + 0x1dd61e0);
            *Pointer<uint32_t>(*Pointer<uint32_t>(0x1df7df4) + 4) = *Pointer<uint32_t>((w.opAMotion << 4) + 0x1dd61e4);
            *Pointer<uint32_t>(0x1df7da0) = Float(int(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1df7df4)))).bits;
            w.opAMotion++;
            int opAMotion2 = w.opAMotion;
            if (opAMotion2 != 3 && opAMotion2 < 10)
            {
                LoadFileBG(Pointer<LoadMotionDataFrame>(frame + 0)->dancerFiles[opAMotion2 * 2], w.readBuffer + 0x10c900, 0);
                LoadFileBG(Pointer<LoadMotionDataFrame>(frame + 0)->partnerFiles[w.opAMotion * 2], w.readBuffer, 0);
            }
        }
        opChara(g_machine.ram, 6).motionNo = 0;
        opChara(g_machine.ram, 6).motionFlags = 0;
        opChara(g_machine.ram, 6).motionOverride = Float(-1.0f).bits;
        if (asFloat(opChara(g_machine.ram, 6).motionFrame) > 225.0f)
            w.opAMotionEnd = 1;
        opChara(g_machine.ram, 7).motionNo = w.opAMotionEnd != 1;
        opChara(g_machine.ram, 7).motionFlags = 0;
        opChara(g_machine.ram, 7).motionOverride = Float(-1.0f).bits;
    }

    // void OpD_SoundProcess(): scene D's sounds, by the script's step (0x1DE1B00), each once while the step lasts
    // (world.h: opDSound..., a word and its static's guard each): at 111 seven sounds of the scene's bank (0xE, 0x28:
    // 42, 44, 49, 51, 45, 47, 48); at 101 (with the message, 0x1DE1FEC, at 101 too) and 115 the opening music played
    // and sequence 1 started; at 110 and 118 the sequence faded out; at 123 every sound stopped, the sequence and
    // voice 0 stopped, two reverbs, the sound file (readBuffer's buffer) loaded, four volumes, the background synced
    // and music 0 and sequence 1 played. With the dancer shown (0x1DE1F74): a step sound (0x15, pan 0x14 or 0x15)
    // as its frame (0x1E07540) passes 44 or 54, then 4 frames' rest.
    DC_OVERLAY_ROUTINE(title, 0x1dc5600, "OpD_SoundProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kOpPlayVolSE = 0x1db1210, kOpBgmPlay = 0x1db0eb0, kSqPlay = 0x145220, kFade = 0x145bf0,
                           kSetReverb = 0x143c50, kSetVol = 0x146960, kOpPlayVolPanSE = 0x1db0f40;
        constexpr int16_t kSound = -0x72c4;
        const auto frame = [&] {
            r[1].ud[0] = 0x1de0000;
            return sx(opScript(call.ram).step);
        };
        // A static's first use: its word 0, its guard 1.
        const auto guard = [&](uint32_t &value, uint8_t &started) {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(started)));
            if (r[3].ud[0] == 0)
            {
                value = 0;
                r[3].ud[0] = 1;
                started = 1;
            }
        };
        // OpPlayVolSE(0xE, 0x28, se, 1.0f).
        const auto play = [&](uint32_t se, uint32_t ret) {
            r[2].ud[0] = 0x3f800000;
            f[12] = 0x3f800000;
            r[4].ud[0] = 0xe;
            r[5].ud[0] = 0x28;
            r[6].ud[0] = se;
            return call.callGuest(8, kOpPlayVolSE, ret);
        };
        const auto sqPlay = [&](uint32_t ret) {
            r[4].ud[0] = sx(call.gpRelative(kSound));
            r[5].ud[0] = 1;
            r[6] = {};
            return call.callGuest(8, kSqPlay, ret);
        };
        const auto fade = [&](uint32_t ret) {
            r[2].ud[0] = sx(0xbf800000);
            f[12] = 0xbf800000; // -1.0f
            r[4].ud[0] = sx(call.gpRelative(kSound));
            r[5] = {};
            r[6] = {};
            return call.callGuest(8, kFade, ret);
        };
        const auto volume = [&](uint32_t se, uint32_t ret) {
            r[4].ud[0] = sx(call.gpRelative(kSound));
            r[5].ud[0] = se;
            r[6].ud[0] = 0x100;
            return call.callGuest(8, kSetVol, ret);
        };
        const auto step = [&](bool copyPan, uint32_t ret) {
            r[2].ud[0] = 0x42480000;
            f[12] = 0x42480000; // 50.0f
            r[2].ud[0] = 0x43960000;
            f[13] = 0x43960000; // 300.0f
            r[4].ud[0] = sx(call.sp() + 0x10);
            r[5].ud[0] = 0xe;
            r[6].ud[0] = 0x15;
            if (copyPan)
                r[7] = r[6];
            else
                r[7].ud[0] = 0x14;
            return call.callGuest(8, kOpPlayVolPanSE, ret);
        };
        const auto between = [&](uint32_t low, uint32_t high) {
            r[3].ud[0] = low;
            f[0] = low;
            const bool le = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(le);
            if (le)
                return false;
            r[3].ud[0] = high;
            f[0] = high;
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            return lt;
        };
        switch (call.from)
        {
        case 0x1dc565c: goto se1;
        case 0x1dc5678: goto se2;
        case 0x1dc5694: goto se3;
        case 0x1dc56b0: goto se4;
        case 0x1dc56cc: goto se5;
        case 0x1dc56e8: goto se6;
        case 0x1dc5704: goto se7;
        case 0x1dc5768: goto bgm;
        case 0x1dc577c: goto sq;
        case 0x1dc57e4: goto faded1;
        case 0x1dc5838: goto bgm2;
        case 0x1dc584c: goto sq2;
        case 0x1dc58b4: goto faded2;
        case 0x1dc5908: goto stopped;
        case 0x1dc5918: goto sqStopped;
        case 0x1dc5928: goto voiceStopped;
        case 0x1dc5940: goto reverb1;
        case 0x1dc5958: goto reverb2;
        case 0x1dc5970: goto loaded;
        case 0x1dc5984: goto vol1;
        case 0x1dc5998: goto vol2;
        case 0x1dc59ac: goto vol3;
        case 0x1dc59c0: goto sync;
        case 0x1dc59c8: goto synced;
        case 0x1dc59dc: goto music;
        case 0x1dc59f0: goto sq3;
        case 0x1dc5a40: goto copied;
        case 0x1dc5a50: goto dancer;
        case 0x1dc5ac8: case 0x1dc5b38: goto stepped;
        default: break;
        }
        call.open(0x20, saves);
        guard(w.opDSoundSe, w.opDSoundSeStarted);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x6f;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundSe = 0;
        }
        else
        {
            r[3].ud[0] = sx(w.opDSoundSe);
            if (r[3].ud[0] == 0)
            {
                if (play(0x2a, 0x1dc565c))
                    return;
            se1:
                if (play(0x2c, 0x1dc5678))
                    return;
            se2:
                if (play(0x31, 0x1dc5694))
                    return;
            se3:
                if (play(0x33, 0x1dc56b0))
                    return;
            se4:
                if (play(0x2d, 0x1dc56cc))
                    return;
            se5:
                if (play(0x2f, 0x1dc56e8))
                    return;
            se6:
                if (play(0x30, 0x1dc5704))
                    return;
            se7:
                r[3].ud[0] = 1;
                w.opDSoundSe = 1;
            }
        }
        guard(w.opDSoundBgm, w.opDSoundBgmStarted);
        r[3].ud[0] = frame();
        r[4].ud[0] = 0x65;
        if (r[3].ud[0] != r[4].ud[0])
        {
            w.opDSoundBgm = 0;
        }
        else
        {
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(opScript(call.ram).message);
            if (r[3].ud[0] == r[4].ud[0])
            {
                r[3].ud[0] = sx(w.opDSoundBgm);
                if (r[3].ud[0] == 0)
                {
                    if (call.callGuest(8, kOpBgmPlay, 0x1dc5768))
                        return;
                bgm:
                    if (sqPlay(0x1dc577c))
                        return;
                sq:
                    r[3].ud[0] = 1;
                    w.opDSoundBgm = 1;
                }
            }
        }
        guard(w.opDSoundFade, w.opDSoundFadeStarted);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x6e;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundFade = 0;
        }
        else
        {
            r[3].ud[0] = sx(w.opDSoundFade);
            if (r[3].ud[0] == 0)
            {
                if (fade(0x1dc57e4))
                    return;
            faded1:
                r[3].ud[0] = 1;
                w.opDSoundFade = 1;
            }
        }
        guard(w.opDSoundBgm2, w.opDSoundBgm2Started);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x73;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundBgm2 = 0;
        }
        else
        {
            r[3].ud[0] = sx(w.opDSoundBgm2);
            if (r[3].ud[0] == 0)
            {
                if (call.callGuest(8, kOpBgmPlay, 0x1dc5838))
                    return;
            bgm2:
                if (sqPlay(0x1dc584c))
                    return;
            sq2:
                r[3].ud[0] = 1;
                w.opDSoundBgm2 = 1;
            }
        }
        guard(w.opDSoundFade2, w.opDSoundFade2Started);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x76;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundFade2 = 0;
        }
        else
        {
            r[3].ud[0] = sx(w.opDSoundFade2);
            if (r[3].ud[0] == 0)
            {
                if (fade(0x1dc58b4))
                    return;
            faded2:
                r[3].ud[0] = 1;
                w.opDSoundFade2 = 1;
            }
        }
        guard(w.opDSoundStop, w.opDSoundStopStarted);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x7b;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundStop = 0;
        }
        else
        {
            r[3].ud[0] = sx(w.opDSoundStop);
            if (r[3].ud[0] == 0)
            {
                if (call.callGuest(8, 0x15a450, 0x1dc5908)) // SndStopAllSe
                    return;
            stopped:
                r[4].ud[0] = sx(call.gpRelative(kSound));
                r[5] = {};
                if (call.callGuest(8, 0x146910, 0x1dc5918)) // CSound::Stop
                    return;
            sqStopped:
                r[4].ud[0] = sx(call.gpRelative(kSound));
                r[5] = {};
                if (call.callGuest(8, 0x143bf0, 0x1dc5928)) // CSound::StopVoice
                    return;
            voiceStopped:
                r[4].ud[0] = sx(call.gpRelative(kSound));
                r[5] = {};
                r[6].ud[0] = 4;
                r[7].ud[0] = 0x1e;
                if (call.callGuest(8, kSetReverb, 0x1dc5940))
                    return;
            reverb1:
                r[4].ud[0] = sx(call.gpRelative(kSound));
                r[5].ud[0] = 1;
                r[6].ud[0] = 2;
                r[7].ud[0] = 5;
                if (call.callGuest(8, kSetReverb, 0x1dc5958))
                    return;
            reverb2:
                r[4].ud[0] = sx(call.gpRelative(kSound));
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = sx(0x1ddfdd8);
                r[6].ud[0] = sx(world().readBuffer);
                if (call.callGuest(8, 0x1440d0, 0x1dc5970)) // CSound::LoadSoundFileFromPack
                    return;
            loaded:
                if (volume(0xf, 0x1dc5984))
                    return;
            vol1:
                if (volume(0xe, 0x1dc5998))
                    return;
            vol2:
                if (volume(0xd, 0x1dc59ac))
                    return;
            vol3:
                if (volume(0xc, 0x1dc59c0))
                    return;
            sync:
                if (call.callGuest(8, 0x159670, 0x1dc59c8)) // SndSyncBG
                    return;
            synced:
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dc59c0))
                        return;
                    goto sync;
                }
                r[4] = {};
                if (call.callGuest(8, 0x159b30, 0x1dc59dc)) // SndBgmPlay
                    return;
            music:
                if (sqPlay(0x1dc59f0))
                    return;
            sq3:
                r[3].ud[0] = 1;
                w.opDSoundStop = 1;
            }
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).actors[21].on;
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opDStepRestStarted)));
        if (r[2].ud[0] == 0)
        {
            w.opDStepRest = 0;
            r[2].ud[0] = 1;
            w.opDStepRestStarted = 1;
        }
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x1e00000;
        r[5].ud[0] = sx(0x1e07260);
        if (call.callGuest(8, 0x121830, 0x1dc5a40)) // sceVu0CopyVector
            return;
    copied:
        r[1].ud[0] = 0x1e00000;
        f[12] = opChara(call.ram, 21).motionFrame;
        if (call.callGuest(8, 0x1110b0, 0x1dc5a50)) // __fixsfsi
            return;
    dancer:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opDStepRest));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            w.opDStepRest = static_cast<int32_t>(r[3].uw[0]);
            goto out;
        }
        if (between(0x422c0000, 0x42340000)) // 43.0f, 45.0f
        {
            if (step(false, 0x1dc5ac8))
                return;
            goto stepped;
        }
        if (!between(0x42540000, 0x425c0000)) // 53.0f, 55.0f
            goto out;
        if (step(true, 0x1dc5b38))
            return;
    stepped:
        r[3].ud[0] = 4;
        w.opDStepRest = 4;
    out:
        call.close(0x20, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc5600, 0x1dc565c, 0x1dc5678, 0x1dc5694, 0x1dc56b0, 0x1dc56cc, 0x1dc56e8, 0x1dc5704,
                       0x1dc5768, 0x1dc577c, 0x1dc57e4, 0x1dc5838, 0x1dc584c, 0x1dc58b4, 0x1dc5908, 0x1dc5918,
                       0x1dc5928, 0x1dc5940, 0x1dc5958, 0x1dc5970, 0x1dc5984, 0x1dc5998, 0x1dc59ac, 0x1dc59c0,
                       0x1dc59c8, 0x1dc59dc, 0x1dc59f0, 0x1dc5a40, 0x1dc5a50, 0x1dc5ac8, 0x1dc5b38);

    // void OpD_MotionProcess(): scene D's motion. Its 23 characters (0x11B0 bytes each from 0x1DEFEE0): one with a
    // queued motion (0x1DE1B38, 0x34 apart) takes it at its current one's end; each shown one gets its speed
    // (0x1DE1B60) and its motion afresh, then faces and stands at its bone (the names at 0x1DDB060) of the camera's
    // character. The wind (0x1E2D280) still before the script's step 115, then from (-0.1, 0, 0.1) at 0.2; it blows
    // on character 8 (11 from step 112) and steps. A new step (the last seen a function static with its started byte,
    // world.h: opDMotionStep) of 125, 115, 112, 109 or 106 settles that character's cloth (10 cloth steps), of 123,
    // 104 or 101 more (20).
    DC_OVERLAY_FUNCTION(title, 0x1dc50d0, "OpD_MotionProcess__Fv", void, OpD_MotionProcess, ())
    {
        Frame<0xf0> frame;
        World &w = world();
        int n5;
        for (int i = 0; turn(i < 23); i++)
        {
            int n = i * 52;
            if (Pointer<CScriptActor>(n + 0x1de1b30)->on)
            {
                int n2 = n + 0x1de1b38;
                int nextMotion = Member(CScriptActor, nextMotion, uint32_t(n2));
                if (nextMotion != -1)
                {
                    int n3 = i * 4528;
                    int n4 = n + 0x1de1b34;
                    if (asFloat(Member(CCharacter, motionFrame, uint32_t(n3 + 0x1df01d0))) <= Float(int(Pointer<MotionInfo>((Member(CScriptActor, motion, uint32_t(n4)) << 4) + Member(CCharacter, keyData, uint32_t(n3 + 0x1df0224)))->endFrame - 1)))
                        n5 = 0;
                    else
                        n5 = 1;
                    if (n5)
                    {
                        Member(CScriptActor, motion, uint32_t(n4)) = nextMotion;
                        Member(CScriptActor, nextMotion, uint32_t(n2)) = -1;
                    }
                }
                Float motionSpeed = asFloat(Member(CScriptActor, motionSpeed, uint32_t(n + 0x1de1b60)));
                int n6 = i * 4528;
                Member(CCharacter, motionSpeed, uint32_t(n6 + 0x1df01d8)) = motionSpeed.bits;
                if (1.0f == motionSpeed)
                {
                    int motion = Member(CScriptActor, motion, uint32_t(n + 0x1de1b34));
                    if (motion != Member(CCharacter, motionNo, uint32_t(n6 + 0x1df0b48)))
                        Member(CCharacter, motionFrame, uint32_t(n6 + 0x1df01d0)) = Float(int(*Pointer<uint32_t>(Member(CCharacter, keyData, uint32_t(n6 + 0x1df0224)) + (motion << 4)))).bits;
                }
                Member(CCharacter, motionNo, uint32_t(n6 + 0x1df0b48)) = Member(CScriptActor, motion, uint32_t(n + 0x1de1b34));
                Member(CCharacter, motionFlags, uint32_t(n6 + 0x1df0b44)) = 0;
                Member(CCharacter, motionOverride, uint32_t(n6 + 0x1df0b40)) = Float(-1.0f).bits;
            }
        }
        int i2 = 0x1ddb060;
        int i3 = frame + 0x40;
        int i4 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        Float f = asFloat(*Pointer<uint32_t>(i2 + 8));
        *Pointer<uint64_t>(i3) = *Pointer<uint64_t>(i2);
        *Pointer<uint32_t>(i3 + 8) = f.bits;
        for (int i5 = 0; turn(i5 < 23); i5++)
        {
            if (Pointer<CScriptActor>(i5 * 52 + 0x1de1b30)->on)
            {
                int frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c)), *Pointer<uint32_t>((i5 << 2) + (frame + 0) + 64));
                if (frame2)
                {
                    CFrame_GetLWMatrix(frame2, frame + 0xa0);
                    Float atan2f2 = atan2f(asFloat(*Pointer<uint32_t>(frame + 0xc0)), asFloat(*Pointer<uint32_t>(frame + 0xc8)));
                    int n7 = i5 * 4528 + 0x1defee0;
                    CCharacter_SetRotation3(n7, 0.0f, atan2f2, 0.0f);
                    CCharacter_SetPosition3(n7, asFloat(*Pointer<uint32_t>(frame + 0xd0)), asFloat(*Pointer<uint32_t>(frame + 0xd4)), asFloat(*Pointer<uint32_t>(frame + 0xd8)));
                }
            }
        }
        if (int(opScript().step) < 115)
        {
            *Pointer<uint32_t>(frame + 0xe0) = 0;
            *Pointer<uint32_t>(frame + 0xe8) = 0;
            *Pointer<uint32_t>(frame + 0xe4) = 0;
            *Pointer<uint32_t>(frame + 0xec) = 0;
            CWind_SetDir(0x1e2d280, frame + 0xe0);
            CWind_SetVelocity(0x1e2d280, 0.0f);
        }
        else
        {
            *Pointer<uint32_t>(frame + 0xe0) = *Pointer<uint32_t>(0x2a1bbc);
            *Pointer<uint32_t>(frame + 0xe8) = *Pointer<uint32_t>(0x2a1870);
            *Pointer<uint32_t>(frame + 0xe4) = 0;
            *Pointer<uint32_t>(frame + 0xec) = 0;
            CWind_SetDir(0x1e2d280, frame + 0xe0);
            CWind_SetVelocity(0x1e2d280, asFloat(*Pointer<uint32_t>(0x2a1a8c)));
        }
        int n8 = (int(opScript().step) < 112 ? 8 : 11) * 4528;
        Member(CCharacter, clothWind, uint32_t(n8 + 0x1df0b78)) = 0x1e2d280;
        CWind_Step(0x1e2d280);
        if (!w.opDMotionStarted)
        {
            w.opDMotionStep = 0;
            w.opDMotionStarted = 1;
        }
        int step = opScript().step;
        if (w.opDMotionStep == step)
            return;
        w.opDMotionStep = step;
        uint32_t n9;
        if (step == 125)
            n9 = 10;
        else if (step == 115)
            n9 = 10;
        else if (step == 112)
            n9 = 10;
        else if (step == 109)
            n9 = 10;
        else if (step == 106)
            n9 = 10;
        else if (step == 123)
            n9 = 20;
        else if (step == 104)
            n9 = 20;
        else
        {
            if (step != 101)
                return;
            n9 = 20;
        }
        int n10 = n8 + 0x1defee0;
        CCharacter_ClothStep(n10, -1);
        int i6 = 0;
        for (;;)
        {
            if (int64_t(i6) >= int64_t(n9))
                return;
            loopTurned();
            CCharacter_ClothStep(n10, 0);
            i6++;
        }
    }

    // void OpA_SoundProcess(): scene A's sounds. Ten function statics (each a word and its started byte: world.h:
    // opASound, opASoundStarted): 0 the music played once the scene's frames (opAExtraFrames) is above 5; the camera's
    // point (0x1DF3400) and position; at the script's steps 1, 4 and 10 (0x1DE1BD0) a dancer's step sounds (SE 0x15,
    // pan 0x1C / 0x1D at 100, 500) as its frame (0x1DF36E0) reaches 39 / 49, 99 / 109 and 229 / 239, and at step 14 of
    // the other script (0x1DE1B9C) the frame at 0x1DF2530 at 296, 299 and 302, each then resting (1..3: 10 frames, 4:
    // 5); the wind's pan (0x1DD67A0: 200, 500, SE 15 / 16 / 20); with the cloud up (world.h: titleCloudUp) a sound (15
    // / 16 / 28) played once (5), else at kind 44 (0x1DE1B00) the fire's pan (0x1DD67B0: 100, 400); 6 and 7 (a 128.0f)
    // only reset; at kind 44, once the dancer's frame (by opDancerScene) passes 249, the next scene's file read once
    // (8: the file named at 0x1DDDF50 into readBuffer's buffer, the background synced first); at kind 14 once (9) the
    // sound stopped, a reverb, the next sound file (0x1DDDF70) loaded and the music played.
    DC_OVERLAY_ROUTINE(title, 0x1db7b90, "OpA_SoundProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kOpPlayVolPanSE = 0x1db0f40, kOpSetVolPanSE = 0x1db10a0, kOpBgmPlay = 0x1db0eb0,
                           kFptosi = 0x1110b0, kStep = 0x1de1bd0;
        constexpr int16_t kSound = -0x72c4;
        // A static's first use (its word 0, or init; its guard 1) through register reg.
        const auto guard = [&](int i, int reg, uint32_t init = 0) {
            r[reg].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opASoundStarted[i])));
            if (r[reg].ud[0] == 0)
            {
                if (init != 0)
                    r[reg].ud[0] = init;
                w.opASound[i] = init;
                r[reg].ud[0] = 1;
                w.opASoundStarted[i] = 1;
            }
        };
        // OpPlayVolPanSE(sp + 0x30, 100, 500 (f13 first when !f12First), 0xE, 0x15, pan).
        const auto step = [&](bool f12First, uint32_t pan, uint32_t ret) {
            if (f12First)
            {
                r[2].ud[0] = 0x42c80000;
                f[12] = 0x42c80000; // 100.0f
                r[2].ud[0] = 0x43fa0000;
                f[13] = 0x43fa0000; // 500.0f
            }
            else
            {
                r[2].ud[0] = 0x43fa0000;
                f[13] = 0x43fa0000;
                r[2].ud[0] = 0x42c80000;
                f[12] = 0x42c80000;
            }
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5].ud[0] = 0xe;
            r[6].ud[0] = 0x15;
            r[7].ud[0] = pan;
            return call.callGuest(8, kOpPlayVolPanSE, ret);
        };
        // The frame (r2) at the given step (at): the float at frame truncated.
        const auto atStep = [&](uint32_t at, uint32_t value) {
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(word(call, at));
            r[2].ud[0] = value;
            return r[3].ud[0] == r[2].ud[0];
        };
        const auto frame = [&](uint32_t at, uint32_t ret) {
            r[1].ud[0] = 0x1df0000;
            f[12] = word(call, at);
            return call.callGuest(8, kFptosi, ret);
        };
        // r2 == value (r1 the second slti).
        const auto at = [&](int64_t value) {
            r[1].ud[0] = sd(r[2].ud[0]) < value ? 1 : 0;
            if (r[1].ud[0] != 0)
                return false;
            r[1].ud[0] = sd(r[2].ud[0]) < value + 1 ? 1 : 0;
            return r[1].ud[0] != 0;
        };
        // The rest counted down: true when it is still resting.
        const auto resting = [&](int i) {
            r[3].ud[0] = sx(w.opASound[i]);
            if (r[3].ud[0] == 0)
                return false;
            r[2].ud[0] = sx(r[3].uw[0] - 1);
            w.opASound[i] = r[2].uw[0];
            return true;
        };
        const auto rest = [&](int i, uint32_t frames) {
            r[2].ud[0] = frames;
            w.opASound[i] = frames;
        };
        const auto copyPoint = [&](uint32_t from, uint32_t to) {
            r[2].ud[0] = 0x1dd0000;
            r[2].ud[0] = sx(from);
            r[4].ud[0] = sx(call.sp() + to);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[4].uw[0], &r[2]);
        };
        switch (call.from)
        {
        case 0x1db7bec: goto played;
        case 0x1db7c14: goto pointCopied;
        case 0x1db7c28: goto position;
        case 0x1db7c4c: goto frameA;
        case 0x1db7cb0: case 0x1db7d00: goto steppedA;
        case 0x1db7d3c: goto frameB;
        case 0x1db7da0: case 0x1db7df0: goto steppedB;
        case 0x1db7e2c: goto frameC;
        case 0x1db7e90: case 0x1db7ee0: goto steppedC;
        case 0x1db7f1c: goto frameD;
        case 0x1db7f80: case 0x1db7fd0: case 0x1db8020: goto steppedD;
        case 0x1db8070: goto wind;
        case 0x1db80f0: goto sePlayed;
        case 0x1db814c: goto fire;
        case 0x1db81b4: goto fixed;
        case 0x1db81c4: goto limit;
        case 0x1db81d4: goto compared;
        case 0x1db81e8: goto sync;
        case 0x1db81f0: goto synced;
        case 0x1db8210: goto read;
        case 0x1db826c: goto stopped;
        case 0x1db8284: goto reverb;
        case 0x1db829c: goto soundLoaded;
        case 0x1db82a8: goto bgm;
        default: break;
        }
        call.open(0x60, saves);
        guard(0, 2);
        f[1] = w.opAExtraFrames;
        r[2].ud[0] = 0x40a00000;
        f[0] = 0x40a00000; // 5.0f
        {
            const bool le = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(le);
            if (le)
            {
                w.opASound[0] = 0;
                goto point;
            }
        }
        r[2].ud[0] = sx(w.opASound[0]);
        if (r[2].ud[0] == 0)
        {
            w.opBgmStop = 0;
            if (call.callGuest(8, kOpBgmPlay, 0x1db7bec)) // OpBgmPlay
                return;
        played:
            r[2].ud[0] = 1;
            w.opASound[0] = 1;
        }
    point:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = sx(0x1df3400);
        if (call.callGuest(8, 0x121830, 0x1db7c14)) // sceVu0CopyVector
            return;
    pointCopied:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(0x1e095e0);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x124670, 0x1db7c28)) // CCamera::GetPos
            return;
    position:
        if (atStep(kStep, 1))
        {
            if (frame(0x1df36e0, 0x1db7c4c))
                return;
        frameA:
            guard(1, 3);
            if (!resting(1))
            {
                if (at(39))
                {
                    if (step(false, 0x1c, 0x1db7cb0))
                        return;
                    goto steppedA;
                }
                if (at(49))
                {
                    if (step(true, 0x1d, 0x1db7d00))
                        return;
                steppedA:
                    rest(1, 0xa);
                }
            }
        }
        if (atStep(kStep, 4))
        {
            if (frame(0x1df36e0, 0x1db7d3c))
                return;
        frameB:
            guard(2, 3);
            if (!resting(2))
            {
                if (at(99))
                {
                    if (step(true, 0x1c, 0x1db7da0))
                        return;
                    goto steppedB;
                }
                if (at(109))
                {
                    if (step(false, 0x1d, 0x1db7df0))
                        return;
                steppedB:
                    rest(2, 0xa);
                }
            }
        }
        if (atStep(kStep, 0xa))
        {
            if (frame(0x1df36e0, 0x1db7e2c))
                return;
        frameC:
            guard(3, 3);
            if (!resting(3))
            {
                if (at(229))
                {
                    if (step(true, 0x1c, 0x1db7e90))
                        return;
                    goto steppedC;
                }
                if (at(239))
                {
                    if (step(true, 0x1d, 0x1db7ee0))
                        return;
                steppedC:
                    rest(3, 0xa);
                }
            }
        }
        if (atStep(0x1de1b9c, 0xe))
        {
            if (frame(0x1df2530, 0x1db7f1c))
                return;
        frameD:
            guard(4, 3);
            if (!resting(4))
            {
                if (at(296))
                {
                    if (step(true, 0x1c, 0x1db7f80))
                        return;
                    goto steppedD;
                }
                if (at(299))
                {
                    if (step(true, 0x1d, 0x1db7fd0))
                        return;
                    goto steppedD;
                }
                if (at(302))
                {
                    if (step(true, 0x1c, 0x1db8020))
                        return;
                steppedD:
                    rest(4, 5);
                }
            }
        }
        copyPoint(0x1dd67a0, 0x40);
        r[2].ud[0] = 0x43480000;
        f[12] = 0x43480000; // 200.0f
        r[2].ud[0] = 0x43fa0000;
        f[13] = 0x43fa0000; // 500.0f
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x14;
        if (call.callGuest(8, kOpSetVolPanSE, 0x1db8070)) // OpSetVolPanSE
            return;
    wind:
        guard(5, 3);
        guard(6, 3);
        guard(7, 3, 0x43000000); // 128.0f
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleCloudUp)));
        r[3].ud[0] = 1;
        if (r[6].ud[0] != r[3].ud[0])
        {
            w.opASound[5] = 0;
            w.opASound[6] = 0;
            r[3].ud[0] = 0x43000000;
            w.opASound[7] = 0x43000000;
        }
        else
        {
            r[3].ud[0] = sx(w.opASound[5]);
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0xf;
                r[5].ud[0] = 0x10;
                r[6].ud[0] = 0x1c;
                f[12] = gpWord(call, -0x7c24);
                if (call.callGuest(8, 0x1db1210, 0x1db80f0)) // OpPlayVolSE
                    return;
                goto sePlayed;
            }
            r[1].ud[0] = 0x1de0000;
            r[6].ud[0] = sx(opScript(call.ram).step);
            r[3].ud[0] = 0x2c;
            if (r[6].ud[0] != r[3].ud[0])
            {
                copyPoint(0x1dd67b0, 0x50);
                r[2].ud[0] = 0x42c80000;
                f[12] = 0x42c80000; // 100.0f
                r[2].ud[0] = 0x43c80000;
                f[13] = 0x43c80000; // 400.0f
                r[5].ud[0] = 0xf;
                r[6].ud[0] = 0x10;
                r[7].ud[0] = 0x1c;
                if (call.callGuest(8, kOpSetVolPanSE, 0x1db814c))
                    return;
            fire:
                goto scene;
            sePlayed:
                r[3].ud[0] = 1;
                w.opASound[5] = 1;
            }
        }
    scene:
        guard(8, 3);
        r[1].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(opScript(call.ram).step);
        r[3].ud[0] = 0x2c;
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(world().opDancerScene);
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e10000;
            r[2].ud[0] = sx(0x1e09bc0u + r[3].uw[0]);
            f[12] = DC_MEMBER(CCharacter, motionFrame, call.ram, r[2].uw[0]);
            if (call.callGuest(8, 0x111240, 0x1db81b4)) // __fptodp
                return;
        fixed:
            r[16] = r[2];
            r[4].ud[0] = 0xf9;
            if (call.callGuest(8, 0x1103f0, 0x1db81c4)) // __litodp (249)
                return;
        limit:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x100160, 0x1db81d4)) // __dpfgt
                return;
        compared:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(w.opASound[8]);
                if (r[3].ud[0] != 0)
                    goto kind;
            sync:
                if (call.callGuest(8, 0x13ee30, 0x1db81f0)) // ReadBGSync
                    return;
            synced:
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db81e8))
                        return;
                    goto sync;
                }
                r[5].ud[0] = sx(world().readBuffer);
                r[2].ud[0] = 0x1de0000;
                r[4].ud[0] = sx(0x1dddf50);
                r[6] = {};
                if (call.callGuest(8, 0x13eab0, 0x1db8210)) // LoadFileBG
                    return;
            read:
                r[3].ud[0] = 1;
                w.opASound[8] = 1;
                goto kind;
            }
        }
        w.opASound[8] = 0;
    kind:
        guard(9, 3);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).step);
        r[3].ud[0] = 0xe;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opASound[9] = 0;
            goto out;
        }
        r[3].ud[0] = sx(w.opASound[9]);
        if (r[3].ud[0] != 0)
            goto out;
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5] = {};
        if (call.callGuest(8, 0x146910, 0x1db826c)) // CSound::Stop
            return;
    stopped:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5] = {};
        r[6].ud[0] = 4;
        r[7].ud[0] = 0x32;
        if (call.callGuest(8, 0x143c50, 0x1db8284)) // CSound::SetReverb
            return;
    reverb:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1dddf70);
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1db829c)) // CSound::LoadSoundFileFromPack
            return;
    soundLoaded:
        w.opBgmStop = 0;
        if (call.callGuest(8, kOpBgmPlay, 0x1db82a8))
            return;
    bgm:
        r[3].ud[0] = 1;
        w.opASound[9] = 1;
    out:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db7b90, 0x1db7bec, 0x1db7c14, 0x1db7c28, 0x1db7c4c, 0x1db7cb0, 0x1db7d00, 0x1db7d3c,
                       0x1db7da0, 0x1db7df0, 0x1db7e2c, 0x1db7e90, 0x1db7ee0, 0x1db7f1c, 0x1db7f80, 0x1db7fd0,
                       0x1db8020, 0x1db8070, 0x1db80f0, 0x1db814c, 0x1db81b4, 0x1db81c4, 0x1db81d4, 0x1db81e8,
                       0x1db81f0, 0x1db8210, 0x1db826c, 0x1db8284, 0x1db829c, 0x1db82a8);

    // void OpB_InitProcess2(): scene B's set-up once its first part is read: the 15 texture entries (0x1DD76A0)
    // with 14 of their files from the pack (GetPackFile, readBuffer) and the textures loaded (block 0x3FE0); the
    // scene's script (OPAnalyz) and models; the map object's model (its file loaded, LoadMDSFile) set into the map
    // object (0x1E2AA40), two words cleared; three characters (0x1E28FC0, 0x1DFAFC0, 0x1DF8C60) loaded from their
    // packs with their frames' attributes (10 and 0.05 at + 0x2B0.., two cleared; the second's named frame hidden),
    // the wind (0x1E2A320, no direction, no speed) set into the third and its cloth stepped; a fourth (0x1DFC170) with
    // 160 and 0.1; the object animation (0x1E2A170) set up and started on the model; two sounds stopped and two
    // volumes set from OpGetVolSQ x 0.5 and x gp - 0x7FC0 (doubles, through the soft float); 0x1DE1B20 cleared.
    // The map object's model left guest RAM (world.h: opBModel).
    DC_OVERLAY_ROUTINE(title, 0x1dba1c0, "OpB_InitProcess2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kLoadFile = 0x13f360, kLoadPack = 0x1397f0, kAttrCtor = 0x127d40, kSetAttr = 0x128b50,
                           kSetVol = 0x146960, kStop = 0x145af0, kVolSQ = 0x1db12f0, kLitodp = 0x1103f0,
                           kDpmul = 0x10fe78, kDptofp = 0x110648, kFtoi = 0x1110b0,
                           kObjAnime = 0x1e2a170;
        constexpr int16_t kSound = -0x72c4;
        // The pack's files: their names and where their entries' file words are (sp + at).
        static constexpr uint32_t kFiles[14][3] = {
            {0x1dde8e8, 0x5c, 0x1dba220}, {0x1dde8f8, 0x68, 0x1dba23c}, {0x1dde908, 0x74, 0x1dba258},
            {0x1dde9d8, 0x80, 0x1dba274}, {0x1dde848, 0x8c, 0x1dba290}, {0x1dde9e8, 0x98, 0x1dba2ac},
            {0x1dde9f8, 0xa4, 0x1dba2c8}, {0x1ddea08, 0xb0, 0x1dba2e4}, {0x1ddea18, 0xbc, 0x1dba300},
            {0x1dde918, 0xc8, 0x1dba31c}, {0x1dde928, 0xd4, 0x1dba338}, {0x1dde938, 0xe0, 0x1dba354},
            {0x1dde948, 0xec, 0x1dba370}, {0x1dde958, 0xf8, 0x1dba38c}};
        uint32_t n = 0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // LoadFile(name, the load buffer, 0).
        const auto load = [&](uint32_t name, uint32_t ret) {
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kLoadFile, ret);
        };
        // CCharacter::LoadPackData(chara, the load buffer, name, allocator).
        const auto pack = [&](uint32_t chara, uint32_t name, uint32_t alloc, uint32_t ret) {
            r[2].ud[0] = sx(chara & 0xffff0000u);
            r[4].ud[0] = sx(chara);
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[6].ud[0] = sx(name);
            r[2].ud[0] = 0x1df0000;
            r[7].ud[0] = sx(alloc);
            r[8] = {};
            return call.callGuest(8, kLoadPack, ret);
        };
        // CFrame::SetAttr(frame, the attribute at sp + at, 1, 4).
        const auto attr = [&](uint32_t frame, uint32_t at, uint32_t ret) {
            r[1].ud[0] = sx(frame & 0xffff0000u) + ((frame & 0x8000u) ? 0x10000u : 0u);
            r[4].ud[0] = sx(word(call, frame));
            r[5].ud[0] = sx(call.sp() + at);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            return call.callGuest(8, kSetAttr, ret);
        };
        // The character's motion words: its rate (bits), its blend (gp float), two cleared.
        const auto motion = [&](uint32_t base, uint32_t rate, int16_t blend) {
            r[2].ud[0] = rate;
            r[1].ud[0] = sx(base & 0xffff0000u) + ((base & 0x8000u) ? 0x10000u : 0u);
            word(call, base) = rate;
            f[0] = gpWord(call, blend);
            word(call, base + 8) = f[0];
            word(call, base + 0x14) = 0;
            word(call, base + 0x18) = 0;
        };
        switch (call.from)
        {
        case 0x1dba1dc: goto copy;
        case 0x1dba1f8: goto sync;
        case 0x1dba200: goto synced;
        case 0x1dba220: case 0x1dba23c: case 0x1dba258: case 0x1dba274: case 0x1dba290: case 0x1dba2ac:
        case 0x1dba2c8: case 0x1dba2e4: case 0x1dba300: case 0x1dba31c: case 0x1dba338: case 0x1dba354:
        case 0x1dba370: case 0x1dba38c:
            while (kFiles[n][2] != call.from)
                ++n;
            goto file;
        case 0x1dba3a4: goto texInit;
        case 0x1dba3bc: goto texLoaded;
        case 0x1dba3d0: goto analyzed;
        case 0x1dba3d8: goto modelled;
        case 0x1dba3f0: goto modelFile;
        case 0x1dba418: goto mds;
        case 0x1dba42c: goto objectInit;
        case 0x1dba444: goto objectSet;
        case 0x1dba46c: goto pack1File;
        case 0x1dba494: goto pack1;
        case 0x1dba4a0: goto attr1;
        case 0x1dba4c0: goto set1;
        case 0x1dba500: goto pack2File;
        case 0x1dba528: goto pack2;
        case 0x1dba534: goto attr2;
        case 0x1dba554: goto set2;
        case 0x1dba594: goto searched;
        case 0x1dba5b8: goto pack3File;
        case 0x1dba5e0: goto pack3;
        case 0x1dba5ec: goto attr3;
        case 0x1dba610: goto set3;
        case 0x1dba65c: goto windDir;
        case 0x1dba670: goto windSpeed;
        case 0x1dba694: goto clothed;
        case 0x1dba6ac: goto pack4File;
        case 0x1dba6d4: goto pack4;
        case 0x1dba6f4: goto set4;
        case 0x1dba72c: goto animeInit;
        case 0x1dba7a0: goto animeNamed;
        case 0x1dba7b4: goto animeSet;
        case 0x1dba7d0: goto stopped1;
        case 0x1dba7ec: goto stopped2;
        case 0x1dba7f8: goto vol1;
        case 0x1dba804: goto vol1d;
        case 0x1dba818: goto vol1m;
        case 0x1dba824: goto vol1f;
        case 0x1dba830: goto vol1i;
        case 0x1dba844: goto set1Vol;
        case 0x1dba850: goto vol2;
        case 0x1dba85c: goto vol2d;
        case 0x1dba86c: goto vol2m;
        case 0x1dba878: goto vol2f;
        case 0x1dba884: goto vol2i;
        case 0x1dba898: goto out;
        default: break;
        }
        call.open(0x240, saves);
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = sx(0x1dd76a0);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 0xf;
    copy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dba1dc))
                return;
            goto copy;
        }
    sync:
        if (call.callGuest(8, 0x13ee30, 0x1dba200)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dba1f8))
                return;
            goto sync;
        }
        for (n = 0; n < 14; ++n)
        {
            r[4].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(kFiles[n][0]);
            r[6] = {};
            if (call.callGuest(8, 0x13f720, kFiles[n][2])) // GetPackFile
                return;
        file:
            word(call, call.sp() + kFiles[n][1]) = r[2].uw[0];
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dba3a4)) // CTextureManager::Initialize
            return;
    texInit:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x133f20, 0x1dba3bc)) // CTextureManager::LoadTextureBlock
            return;
    texLoaded:
        world().opObjCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddea28);
        if (call.callGuest(8, 0x1db1400, 0x1dba3d0)) // OPAnalyz
            return;
    analyzed:
        if (call.callGuest(8, 0x1db2930, 0x1dba3d8)) // OPMdsLoad
            return;
    modelled:
        if (load(0x1ddea40, 0x1dba3f0))
            return;
    modelFile:
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = sx(0x1defeb0);
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dba418)) // LoadMDSFile
            return;
    mds:
        w.opBModel = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2aa40);
        if (call.callGuest(8, 0x157910, 0x1dba42c)) // CMapObject::Initialize
            return;
    objectInit:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2aa40);
        r[5].ud[0] = sx(w.opBModel);
        r[6] = {};
        if (call.callGuest(8, 0x1570c0, 0x1dba444)) // CObjectFrame::SetFrame
            return;
    objectSet:
        r[1].ud[0] = 0x1e30000;
        opToanMapObj(call.ram).index = 0;
        opToanMapObj(call.ram).category = 0;
        if (load(0x1ddea60, 0x1dba46c))
            return;
    pack1File:
        if (pack(0x1e28fc0, 0x1ddea78, 0x1defeb0, 0x1dba494))
            return;
    pack1:
        r[4].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, kAttrCtor, 0x1dba4a0)) // CFrameAttr::CFrameAttr
            return;
    attr1:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x118) = 0;
        if (attr(0x1e2907c, 0x110, 0x1dba4c0))
            return;
    set1:
        motion(0x1e292b0, 0x41200000, -0x7d6c); // 10.0f, 0.05f
        if (load(0x1ddea90, 0x1dba500))
            return;
    pack2File:
        if (pack(0x1dfafc0, 0x1ddeaa8, 0x1defe60, 0x1dba528))
            return;
    pack2:
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, kAttrCtor, 0x1dba534))
            return;
    attr2:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x178) = 0;
        if (attr(0x1dfb07c, 0x170, 0x1dba554))
            return;
    set2:
        motion(0x1dfb2b0, 0x41200000, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 10).rootFrame);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddeab8);
        if (call.callGuest(8, 0x128700, 0x1dba594)) // CFrame::SearchFrame
            return;
    searched:
        if (r[2].ud[0] != 0)
            DC_FIELD(CFrame, attr.drawFlags, call.ram, r[2].uw[0]) = 0;
        if (load(0x1ddead0, 0x1dba5b8))
            return;
    pack3File:
        if (pack(0x1df8c60, 0x1ddeae8, 0x1defe60, 0x1dba5e0))
            return;
    pack3:
        r[4].ud[0] = sx(call.sp() + 0x1d0);
        if (call.callGuest(8, kAttrCtor, 0x1dba5ec))
            return;
    attr3:
        r[16].ud[0] = sx(call.sp() + 0x1d8);
        byte(call, r[16].uw[0]) = 0;
        if (attr(0x1df8d1c, 0x1d0, 0x1dba610))
            return;
    set3:
        motion(0x1df8f50, 0x41200000, -0x7d6c);
        local(0x23c) = 0;
        local(0x234) = 0;
        local(0x238) = 0;
        local(0x230) = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2a320);
        r[5].ud[0] = sx(call.sp() + 0x230);
        if (call.callGuest(8, 0x13b480, 0x1dba65c)) // CWind::SetDir
            return;
    windDir:
        f[12] = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2a320);
        if (call.callGuest(8, 0x13b4b0, 0x1dba670)) // CWind::SetVelocity
            return;
    windSpeed:
        r[2].ud[0] = 0x1e30000;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).clothWind = 0x1e2a320;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(0x1df8c60);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x138e50, 0x1dba694)) // CCharacter::ClothStep
            return;
    clothed:
        if (load(0x1ddeb00, 0x1dba6ac))
            return;
    pack4File:
        if (pack(0x1dfc170, 0x1ddeb18, 0x1defe60, 0x1dba6d4))
            return;
    pack4:
        byte(call, r[16].uw[0]) = 0;
        if (attr(0x1dfc22c, 0x1d0, 0x1dba6f4))
            return;
    set4:
        motion(0x1dfc460, 0x43200000, -0x7f80); // 160.0f, 0.1f
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kObjAnime);
        if (call.callGuest(8, 0x165c90, 0x1dba72c)) // OBJ_ANIME_SEQ::Initialize
            return;
    animeInit:
        r[1].ud[0] = 0x1e30000;
        opDoor(call.ram).type = 0;
        r[2].ud[0] = 3;
        opDoor(call.ram).mode = 3;
        for (const uint32_t at : {0x20u, 0x24u, 0x28u, 0x30u, 0x34u, 0x38u, 0x40u, 0x44u, 0x48u})
            word(call, kObjAnime + at) = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kObjAnime);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddeb28);
        if (call.callGuest(8, 0x105568, 0x1dba7a0)) // strcpy
            return;
    animeNamed:
        r[4].ud[0] = sx(w.opBModel);
        r[2].ud[0] = 0x1e30000;
        r[5].ud[0] = sx(kObjAnime);
        if (call.callGuest(8, 0x165d00, 0x1dba7b4)) // InitObjAnime
            return;
    animeSet:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x16;
        r[8] = {};
        if (call.callGuest(8, kStop, 0x1dba7d0)) // CSound::SE_Stop
            return;
    stopped1:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x15;
        r[8] = {};
        if (call.callGuest(8, kStop, 0x1dba7ec))
            return;
    stopped2:
        r[4] = {};
        if (call.callGuest(8, kVolSQ, 0x1dba7f8)) // OpGetVolSQ
            return;
    vol1:
        r[4] = r[2];
        if (call.callGuest(8, kLitodp, 0x1dba804)) // litodp
            return;
    vol1d:
        r[3].ud[0] = 0x3fe00000;
        r[4].ud[0] = r[3].ud[0] << 32; // 0.5
        r[5] = r[2];
        if (call.callGuest(8, kDpmul, 0x1dba818)) // dpmul
            return;
    vol1m:
        r[4] = r[2];
        if (call.callGuest(8, kDptofp, 0x1dba824)) // dptofp
            return;
    vol1f:
        f[12] = f[0];
        if (call.callGuest(8, kFtoi, 0x1dba830)) // fptosi
            return;
    vol1i:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5] = {};
        r[6] = r[2];
        if (call.callGuest(8, kSetVol, 0x1dba844)) // CSound::SetVol
            return;
    set1Vol:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kVolSQ, 0x1dba850))
            return;
    vol2:
        r[4] = r[2];
        if (call.callGuest(8, kLitodp, 0x1dba85c))
            return;
    vol2d:
        r[4].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7fc0)};
        r[5] = r[2];
        if (call.callGuest(8, kDpmul, 0x1dba86c))
            return;
    vol2m:
        r[4] = r[2];
        if (call.callGuest(8, kDptofp, 0x1dba878))
            return;
    vol2f:
        f[12] = f[0];
        if (call.callGuest(8, kFtoi, 0x1dba884))
            return;
    vol2i:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = 1;
        r[6] = r[2];
        if (call.callGuest(8, kSetVol, 0x1dba898))
            return;
    out:
        r[1].ud[0] = 0x1de0000;
        opScript(call.ram).initAct = 0;
        call.close(0x240, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dba1c0, 0x1dba1dc, 0x1dba1f8, 0x1dba200, 0x1dba220, 0x1dba23c, 0x1dba258, 0x1dba274,
                       0x1dba290, 0x1dba2ac, 0x1dba2c8, 0x1dba2e4, 0x1dba300, 0x1dba31c, 0x1dba338, 0x1dba354,
                       0x1dba370, 0x1dba38c, 0x1dba3a4, 0x1dba3bc, 0x1dba3d0, 0x1dba3d8, 0x1dba3f0, 0x1dba418,
                       0x1dba42c, 0x1dba444, 0x1dba46c, 0x1dba494, 0x1dba4a0, 0x1dba4c0, 0x1dba500, 0x1dba528,
                       0x1dba534, 0x1dba554, 0x1dba594, 0x1dba5b8, 0x1dba5e0, 0x1dba5ec, 0x1dba610, 0x1dba65c,
                       0x1dba670, 0x1dba694, 0x1dba6ac, 0x1dba6d4, 0x1dba6f4, 0x1dba72c, 0x1dba7a0, 0x1dba7b4,
                       0x1dba7d0, 0x1dba7ec, 0x1dba7f8, 0x1dba804, 0x1dba818, 0x1dba824, 0x1dba830, 0x1dba844,
                       0x1dba850, 0x1dba85c, 0x1dba86c, 0x1dba878, 0x1dba884, 0x1dba898);

    // void OpD_InitProcess2(): scene D's set-up once its first part is read: 8 texture files from the pack (gp -
    // 0x746C) into the texture entries (0x1DDAE90) and loaded; then its 10 map objects (the table at 0x1DDAF00: a
    // file, a scale and a rotation in degrees): each model loaded (LoadMDSFile), the 7th hidden (attribute 0x200),
    // the first 7 with attribute 0x40 and their frames' attribute 1, the 8th's sky colour, the 10th kept for the
    // lens flare; set into its map object (0x1E1F6B0 + 240 each), two words cleared, the 7th's named part set, scaled
    // by 10 and rotated (degrees to radians as doubles, through the soft float). Two characters (0x1E08400, 0x1DF5750)
    // loaded with their frames' attribute 4 and their motion words (1.0, gp - 0x7D6C); the reverbs, the sound file
    // and four volumes set; 0x1DE1B20 cleared. The lens flare's model left guest RAM (world.h: opDFlareModel).
    DC_OVERLAY_ROUTINE(title, 0x1dc48e0, "OpD_InitProcess2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kGetPackFile = 0x13f720, kLoadPack = 0x1397f0, kAttrCtor = 0x127d40, kSetAttr = 0x128b50,
                           kSetVol = 0x146960, kReverb = 0x143c50, kFptodp = 0x111240, kDpmul = 0x10fe78,
                           kLitodp = 0x1103f0, kDpdiv = 0x110120, kDptofp = 0x110648;
        constexpr int16_t kSound = -0x72c4;
        // The volumes' calls: the channel and its return.
        static constexpr uint32_t kVolumes[4][2] = {
            {0xf, 0x1dc4ec8}, {0xe, 0x1dc4edc}, {0xd, 0x1dc4ef0}, {0xc, 0x1dc4f04}};
        uint32_t n = 0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto copy32 = [&] {
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, r[6].uw[0] + 0x10, &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, r[5].uw[0] + 0x10, &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        };
        // The map object's virtual at + off, s2 its this.
        const auto virt = [&](uint32_t off, uint32_t ret) {
            r[25].ud[0] = sx(word(call, word(call, r[18].uw[0] + 0xa0) + off));
            return call.callGuest(8, r[25].uw[0], ret);
        };
        // A rotation's degrees (float at the entry's + at) times pi (gp - 0x7FE8) as a double, then over 180.
        const auto degrees = [&](uint32_t at, uint32_t ret) {
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = word(call, r[2].uw[0] + at);
            return call.callGuest(8, kFptodp, ret);
        };
        const auto times = [&](uint32_t ret) {
            r[4].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7fe8)};
            r[5] = r[2];
            return call.callGuest(8, kDpmul, ret);
        };
        const auto by180 = [&](uint32_t ret) {
            r[4].ud[0] = 0xb4;
            return call.callGuest(8, kLitodp, ret);
        };
        // CCharacter::LoadPackData(chara, the load buffer, its name, its allocator, 0).
        const auto pack = [&](uint32_t ret) {
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[6].ud[0] = sx(0x1ddfd90);
            r[2].ud[0] = 0x1df0000;
            r[7].ud[0] = sx(0x1defe60);
            r[8] = {};
            return call.callGuest(8, kLoadPack, ret);
        };
        // CFrame::SetAttr(the character's frame, the attribute at sp + 0x270, 1, 4).
        const auto attr = [&](uint32_t frame, uint32_t ret) {
            r[1].ud[0] = sx(frame & 0xffff0000u) + ((frame & 0x8000u) ? 0x10000u : 0u);
            r[4].ud[0] = sx(word(call, frame));
            r[5].ud[0] = sx(call.sp() + 0x270);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            return call.callGuest(8, kSetAttr, ret);
        };
        // The character's motion words: its rate 1.0, its blend (gp - 0x7D6C), two cleared.
        const auto motion = [&](uint32_t base, uint32_t hi) {
            r[2].ud[0] = 0x3f800000;
            r[1].ud[0] = hi;
            word(call, base) = 0x3f800000;
            f[0] = gpWord(call, -0x7d6c);
            word(call, base + 8) = f[0];
            word(call, base + 0x14) = 0;
            word(call, base + 0x18) = 0;
        };
        switch (call.from)
        {
        case 0x1dc48fc: goto sync;
        case 0x1dc4904: goto synced;
        case 0x1dc491c: goto copyTex;
        case 0x1dc4968: case 0x1dc4984: case 0x1dc49a0: case 0x1dc49bc: case 0x1dc49d8: case 0x1dc49f4:
        case 0x1dc4a10: case 0x1dc4a2c:
            n = (call.from - 0x1dc4968) / 0x1c;
            goto texFile;
        case 0x1dc4a48: goto texLoaded;
        case 0x1dc4a58: goto copyObjects;
        case 0x1dc4a88: goto attrMade;
        case 0x1dc4a98: goto object;
        case 0x1dc4ab4: goto objectFile;
        case 0x1dc4ad4: goto mds;
        case 0x1dc4b04: goto hidden;
        case 0x1dc4b28: goto attrSet;
        case 0x1dc4b38: goto frameAttr;
        case 0x1dc4b50: goto sky;
        case 0x1dc4b84: goto mapInit;
        case 0x1dc4b98: goto framed;
        case 0x1dc4be4: goto named;
        case 0x1dc4c2c: goto scaled;
        case 0x1dc4c3c: goto zDouble;
        case 0x1dc4c4c: goto zTimes;
        case 0x1dc4c5c: goto z180;
        case 0x1dc4c6c: goto zOver;
        case 0x1dc4c7c: goto zFloat;
        case 0x1dc4c8c: goto yDouble;
        case 0x1dc4c9c: goto yTimes;
        case 0x1dc4cac: goto y180;
        case 0x1dc4cbc: goto yOver;
        case 0x1dc4ccc: goto yFloat;
        case 0x1dc4cdc: goto xDouble;
        case 0x1dc4cec: goto xTimes;
        case 0x1dc4cfc: goto x180;
        case 0x1dc4d0c: goto xOver;
        case 0x1dc4d18: goto xFloat;
        case 0x1dc4d28: goto yFloat2;
        case 0x1dc4d38: goto zFloat2;
        case 0x1dc4d54: goto rotated;
        case 0x1dc4d8c: goto chara1;
        case 0x1dc4d98: goto attr2Made;
        case 0x1dc4dbc: goto chara1Attr;
        case 0x1dc4e18: goto chara2;
        case 0x1dc4e38: goto chara2Attr;
        case 0x1dc4e84: goto reverb1;
        case 0x1dc4e9c: goto reverb2;
        case 0x1dc4eb4: goto soundLoaded;
        case 0x1dc4ec8: case 0x1dc4edc: case 0x1dc4ef0: case 0x1dc4f04:
            while (kVolumes[n][1] != call.from)
                ++n;
            goto volume;
        default: break;
        }
        call.open(0x2f0, saves);
    sync:
        if (call.callGuest(8, 0x13ee30, 0x1dc4904)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc48fc))
                return;
            goto sync;
        }
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(0x1ddae90);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[4].ud[0] = 3;
        for (;;)
        {
        copyTex:
            copy32();
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dc491c))
                return;
        }
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[6].uw[0]};
        f[2] = word(call, r[6].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[5].uw[0]} = r[3].ud[0];
        word(call, r[5].uw[0] + 8) = f[2];
    texNext:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfd08 + n * 0x10);
        r[6] = {};
        if (call.callGuest(8, kGetPackFile, 0x1dc4968 + n * 0x1c))
            return;
    texFile:
        local(0x60 + n * 0xc) = r[2].uw[0];
        if (++n < 8)
            goto texNext;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x133f20, 0x1dc4a48)) // CTextureManager::LoadTextureBlock
            return;
    texLoaded:
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(0x1ddaf00);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[4].ud[0] = 0xa;
        for (;;)
        {
        copyObjects:
            copy32();
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dc4a58))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0x210);
        if (call.callGuest(8, kAttrCtor, 0x1dc4a88)) // CFrameAttr::CFrameAttr
            return;
    attrMade:
        r[17].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x21c) = 1;
        goto test;
        for (;;)
        {
        object:
            r[20].ud[0] = sx(r[17].uw[0] << 5);
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[4].ud[0] = sx(world().readBuffer);
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
            r[6] = {};
            if (call.callGuest(8, kGetPackFile, 0x1dc4ab4))
                return;
        objectFile:
            r[4] = r[2];
            r[2].ud[0] = 0x1df0000;
            r[5].ud[0] = sx(0x1defeb0);
            r[6].ud[0] = 2;
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x1dc4ad4)) // LoadMDSFile
                return;
        mds:
            r[16] = r[2];
            r[2].ud[0] = 7;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 1;
                DC_MEMBER(FrameAttributes, ownLight, call.ram, call.sp() + 0x224) = 1;
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x210);
                r[6].ud[0] = 0x200;
                r[7] = {};
                if (call.callGuest(8, kSetAttr, 0x1dc4b04))
                    return;
            }
        hidden:
            r[1].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x210);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, kSetAttr, 0x1dc4b28))
                    return;
            attrSet:
                r[4] = r[16];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x125ef0, 0x1dc4b38)) // SetFrameAttr
                    return;
            }
        frameAttr:
            r[2].ud[0] = 8;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x1dc4f30, 0x1dc4b50)) // SkyColor
                    return;
            }
        sky:
            r[2].ud[0] = 0xa;
            if (r[17].ud[0] == r[2].ud[0])
                w.opDFlareModel = r[16].uw[0];
            r[19].ud[0] = sx(((r[17].uw[0] << 4) - r[17].uw[0]) << 4);
            r[2].ud[0] = sx(0x1e1f6b0);
            r[18].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[4] = r[18];
            if (call.callGuest(8, 0x157910, 0x1dc4b84)) // CMapObject::Initialize
                return;
        mapInit:
            r[4] = r[18];
            r[5] = r[16];
            r[6] = {};
            if (call.callGuest(8, 0x1570c0, 0x1dc4b98)) // CObjectFrame::SetFrame
                return;
        framed:
            DC_MEMBER(CMapObject, index, call.ram, 0x1e1f798 + r[19].uw[0]) = 0;
            DC_MEMBER(CMapObject, category, call.ram, 0x1e1f794 + r[19].uw[0]) = 0;
            r[2].ud[0] = 7;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = sx(0x1ddfd88);
                r[6] = {};
                if (virt(0x90, 0x1dc4be4))
                    return;
            }
        named:
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            r[2].ud[0] = 0x41200000;
            f[1] = 0x41200000; // 10.0f
            f[3] = bozo::fmul(call.ctx, f[1], word(call, r[3].uw[0] + 0xc0));
            f[2] = bozo::fmul(call.ctx, f[1], word(call, r[3].uw[0] + 0xbc));
            f[0] = bozo::fmul(call.ctx, f[1], word(call, r[3].uw[0] + 0xb8));
            local(0x2d0) = f[0];
            local(0x2d4) = f[2];
            local(0x2d8) = f[3];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x2d0);
            if (virt(0x10, 0x1dc4c2c)) // the scale
                return;
        scaled:
            if (degrees(0xcc, 0x1dc4c3c))
                return;
        zDouble:
            if (times(0x1dc4c4c))
                return;
        zTimes:
            r[16] = r[2];
            if (by180(0x1dc4c5c))
                return;
        z180:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, kDpdiv, 0x1dc4c6c))
                return;
        zOver:
            r[19] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, kDptofp, 0x1dc4c7c))
                return;
        zFloat:
            if (degrees(0xc8, 0x1dc4c8c))
                return;
        yDouble:
            if (times(0x1dc4c9c))
                return;
        yTimes:
            r[16] = r[2];
            if (by180(0x1dc4cac))
                return;
        y180:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, kDpdiv, 0x1dc4cbc))
                return;
        yOver:
            r[16] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, kDptofp, 0x1dc4ccc))
                return;
        yFloat:
            if (degrees(0xc4, 0x1dc4cdc))
                return;
        xDouble:
            if (times(0x1dc4cec))
                return;
        xTimes:
            r[20] = r[2];
            if (by180(0x1dc4cfc))
                return;
        x180:
            r[4] = r[20];
            r[5] = r[2];
            if (call.callGuest(8, kDpdiv, 0x1dc4d0c))
                return;
        xOver:
            r[4] = r[2];
            if (call.callGuest(8, kDptofp, 0x1dc4d18))
                return;
        xFloat:
            local(0x2e0) = f[0];
            r[4] = r[16];
            if (call.callGuest(8, kDptofp, 0x1dc4d28))
                return;
        yFloat2:
            local(0x2e4) = f[0];
            r[4] = r[19];
            if (call.callGuest(8, kDptofp, 0x1dc4d38))
                return;
        zFloat2:
            local(0x2e8) = f[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x2e0);
            if (virt(0x2c, 0x1dc4d54)) // the rotation
                return;
        rotated:
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        test:
            r[2].ud[0] = sd(r[17].ud[0]) < 11 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dc4a98))
                return;
        }
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(0x1e08400);
        if (pack(0x1dc4d8c))
            return;
    chara1:
        r[4].ud[0] = sx(call.sp() + 0x270);
        if (call.callGuest(8, kAttrCtor, 0x1dc4d98))
            return;
    attr2Made:
        r[16].ud[0] = sx(call.sp() + 0x278);
        byte(call, r[16].uw[0]) = 0;
        if (attr(0x1e084bc, 0x1dc4dbc))
            return;
    chara1Attr:
        motion(0x1e086f0, 0x1e10000);
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[22] = 3;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df5750);
        if (pack(0x1dc4e18))
            return;
    chara2:
        byte(call, r[16].uw[0]) = 0;
        if (attr(0x1df580c, 0x1dc4e38))
            return;
    chara2Attr:
        motion(0x1df5a40, 0x1df0000);
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[5] = 3;
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5] = {};
        r[6].ud[0] = 4;
        r[7].ud[0] = 0x1e;
        if (call.callGuest(8, kReverb, 0x1dc4e84)) // CSound::SetReverb
            return;
    reverb1:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = 1;
        r[6].ud[0] = 2;
        r[7].ud[0] = 5;
        if (call.callGuest(8, kReverb, 0x1dc4e9c))
            return;
    reverb2:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfda0);
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1dc4eb4)) // CSound::LoadSoundFileFromPack
            return;
    soundLoaded:
        n = 0;
    volumeNext:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = kVolumes[n][0];
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, kSetVol, kVolumes[n][1])) // CSound::SetVol
            return;
    volume:
        if (++n < 4)
            goto volumeNext;
        r[1].ud[0] = 0x1de0000;
        opScript(call.ram).initAct = 0;
        call.close(0x2f0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc48e0, 0x1dc48fc, 0x1dc4904, 0x1dc491c, 0x1dc4968, 0x1dc4984, 0x1dc49a0, 0x1dc49bc,
                       0x1dc49d8, 0x1dc49f4, 0x1dc4a10, 0x1dc4a2c, 0x1dc4a48, 0x1dc4a58, 0x1dc4a88, 0x1dc4a98,
                       0x1dc4ab4, 0x1dc4ad4, 0x1dc4b04, 0x1dc4b28, 0x1dc4b38, 0x1dc4b50, 0x1dc4b84, 0x1dc4b98,
                       0x1dc4be4, 0x1dc4c2c, 0x1dc4c3c, 0x1dc4c4c, 0x1dc4c5c, 0x1dc4c6c, 0x1dc4c7c, 0x1dc4c8c,
                       0x1dc4c9c, 0x1dc4cac, 0x1dc4cbc, 0x1dc4ccc, 0x1dc4cdc, 0x1dc4cec, 0x1dc4cfc, 0x1dc4d0c,
                       0x1dc4d18, 0x1dc4d28, 0x1dc4d38, 0x1dc4d54, 0x1dc4d8c, 0x1dc4d98, 0x1dc4dbc, 0x1dc4e18,
                       0x1dc4e38, 0x1dc4e84, 0x1dc4e9c, 0x1dc4eb4, 0x1dc4ec8, 0x1dc4edc, 0x1dc4ef0, 0x1dc4f04);

    // void LensFreaProcess(): the lens flare: the named part (0x1DDFE20) of scene D's 10th map object found, its
    // world place (from 0x1DDB0C0) put on the screen (MGRotTransPers2D); when it is on it, LensFlare (a guest
    // routine; it draws) with the flare texture (0x1DDFE28) at that place, 255 each colour.
    DC_OVERLAY_FUNCTION(title, 0x1dc6d90, "LensFreaProcess__Fv", void, LensFreaProcess, ())
    {
        Frame<0x40> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1ddb0c0);
        int frame2 = CFrame_SearchFrame(world().opDFlareModel, 0x1ddfe20);
        if (!frame2)
            return;
        CFrame_GetWorldPosition(frame2, frame + 0x10, frame + 0x30);
        if (!MGRotTransPers2D(frame + 0x20, frame + 0x10, 0))
            return;
        if (!CTextureManager_GetTexture2(0x1c75870, 0x1ddfe28, -1))
            return;
        LensFlare(CTextureManager_GetTexture2(0x1c75870, 0x1ddfe28, -1), frame + 0x10, 255, 255, 255);
    }

    // void OpC_SoundProcess(): scene C's sounds. Seven function statics (each a word and its started byte: world.h:
    // opCSound, opCSoundStarted): 0 a 40.0f only set (again unless opCMusicStarted); 1 only reset; until
    // opCMusicStarted the music's count (opCMusicCount) from kind 58 (0x1DE1B00), the music played at 63; at kind 70
    // the sound played once (2); below kind 69 three pans (0x1DDA510 / 20 / 30: 50, 500, SE 15 / 16 / 21, 22, 24); the
    // script's frame (world.h: opCSoundFrame, from kind 70 unless opPause) and its 43 cues (0x1DDA540) each played
    // at 1.0; the step sounds' kind 0x28 or 0x2C by the dancer's frame (opDancerScene's, 0x1E09BC0 + 0x11B0 each) at
    // kinds 58 and 67; then four step sounds (3..6: the point and frame of 0x1DFC180 at steps 2 / 7, of the same at
    // step 5, of 0x1DFE4E0 with 0x1DE1DD4, of 0x1DFD330 at part 6 with 0x1DE1DA0), each played (10, 400 or 300, 0xE,
    // 0x15, SE 0x14 then 0x15, or 0x20 / 0x21 for the first by kind) as the frame crosses two windows, then resting 4
    // frames.
    DC_OVERLAY_ROUTINE(title, 0x1dbfc20, "OpC_SoundProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kOpPlayVolPanSE = 0x1db0f40, kOpSetVolPanSE = 0x1db10a0, kOpPlayVolSE = 0x1db1210,
                           kFptosi = 0x1110b0, kCopy = 0x121830;
        // The step sounds: sp + at, the point, the frame, two windows (lo < frame < hi), f13, and the calls' returns.
        struct Steps
        {
            uint32_t at, point, frame, lo1, hi1, lo2, hi2, f13, copied, framed, play1, play2;
        };
        static constexpr Steps kSteps[4] = {
            {0x50, 0x1dfc180, 0x1dfc460, 0x42920000, 0x42960000, 0x42a60000, 0x42aa0000, 0x43c80000, 0x1dbffac,
             0x1dbffbc, 0x1dc0040, 0x1dc00ec},
            {0x60, 0x1dfc180, 0x1dfc460, 0x43810000, 0x43820000, 0x43860000, 0x43870000, 0x43c80000, 0x1dc0174,
             0x1dc0184, 0x1dc01fc, 0x1dc026c},
            {0x70, 0x1dfe4e0, 0x1dfe7c0, 0x42f60000, 0x42fa0000, 0x43050000, 0x43070000, 0x43960000, 0x1dc02c0,
             0x1dc02d0, 0x1dc0348, 0x1dc03b8},
            {0x80, 0x1dfd330, 0x1dfd610, 0x42040000, 0x420c0000, 0x422c0000, 0x42340000, 0x43960000, 0x1dc0420,
             0x1dc0430, 0x1dc04a8, 0x1dc0518}};
        int k = 0;
        // A static's first use (its word 0, or init; its guard 1) through register reg.
        const auto guard = [&](int i, int reg, uint32_t init = 0) {
            r[reg].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opCSoundStarted[i])));
            if (r[reg].ud[0] == 0)
            {
                if (init != 0)
                    r[reg].ud[0] = init;
                w.opCSound[i] = init;
                r[reg].ud[0] = 1;
                w.opCSoundStarted[i] = 1;
            }
        };
        // OpSetVolPanSE(the point copied from `from` to sp + to, f12, f13 (f12 first or not), 15, 16, se).
        const auto pan = [&](uint32_t from, uint32_t to, uint32_t v12, uint32_t v13, bool f12First, uint32_t se,
                             uint32_t ret) {
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(from);
            r[4].ud[0] = sx(call.sp() + to);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[4].uw[0], &r[2]);
            if (f12First)
            {
                r[2].ud[0] = v12;
                f[12] = v12;
                r[2].ud[0] = v13;
                f[13] = v13;
            }
            else
            {
                r[2].ud[0] = v13;
                f[13] = v13;
                r[2].ud[0] = v12;
                f[12] = v12;
            }
            r[5].ud[0] = 0xf;
            r[6].ud[0] = 0x10;
            r[7].ud[0] = se;
            return call.callGuest(8, kOpSetVolPanSE, ret);
        };
        // The dancer's frame (gp - 0x67FC's) compared: true when it is below (lt) or at most (le) the limit.
        const auto dancer = [&](uint32_t limit, bool lt) {
            r[4].ud[0] = sx(world().opDancerScene);
            r[3].ud[0] = 0x11b0;
            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[3].ud[0] = 0x1e10000;
            f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, 0x1e09bc0 + r[4].uw[0]);
            r[3].ud[0] = limit;
            f[0] = limit;
            const bool c = lt ? bozo::ps2f::lt(f[1], f[0]) : bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            return c;
        };
        // f1 inside (lo, hi): its fcompares.
        const auto inside = [&](uint32_t lo, uint32_t hi) {
            r[3].ud[0] = lo;
            f[0] = lo;
            bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                return false;
            r[3].ud[0] = hi;
            f[0] = hi;
            c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            return c;
        };
        // OpPlayVolPanSE(sp + at, 10, f13, 0xE, 0x15, se; se ~0: a copy of a2's whole register).
        const auto play = [&](uint32_t se, uint32_t ret) {
            r[2].ud[0] = 0x41200000;
            f[12] = 0x41200000; // 10.0f
            r[2].ud[0] = kSteps[k].f13;
            f[13] = kSteps[k].f13;
            r[4].ud[0] = sx(call.sp() + kSteps[k].at);
            r[5].ud[0] = 0xe;
            r[6].ud[0] = 0x15;
            if (se == ~0u)
                r[7] = r[6];
            else
                r[7].ud[0] = se;
            return call.callGuest(8, kOpPlayVolPanSE, ret);
        };
        switch (call.from)
        {
        case 0x1dbfcb0: goto bgm;
        case 0x1dbfcfc: goto sqPlayed;
        case 0x1dbfd5c: goto pan1;
        case 0x1dbfd94: goto pan2;
        case 0x1dbfdcc: goto pan3;
        case 0x1dbfe04: goto cue;
        case 0x1dbfe6c: goto cued;
        case 0x1dbffac: case 0x1dc0174: case 0x1dc02c0: case 0x1dc0420:
            while (kSteps[k].copied != call.from)
                ++k;
            goto copied;
        case 0x1dbffbc: case 0x1dc0184: case 0x1dc02d0: case 0x1dc0430:
            while (kSteps[k].framed != call.from)
                ++k;
            goto framed;
        case 0x1dc0040: case 0x1dc0070: case 0x1dc00ec: case 0x1dc011c: goto played;
        case 0x1dc01fc: case 0x1dc026c: k = 1; goto played;
        case 0x1dc0348: case 0x1dc03b8: k = 2; goto played;
        case 0x1dc04a8: case 0x1dc0518: k = 3; goto played;
        default: break;
        }
        call.open(0x90, saves);
        guard(0, 3, 0x42200000);
        guard(1, 3);
        r[3].ud[0] = sx(w.opCMusicStarted);
        if (r[3].ud[0] != 0)
            goto bgm;
        r[3].ud[0] = 0x42200000;
        w.opCSound[0] = 0x42200000; // 40.0f
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sd(sx(opScript(call.ram).step)) < 58 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(w.opCMusicCount + 1);
            w.opCMusicCount = r[3].uw[0];
        }
        r[4].ud[0] = sx(w.opCMusicCount);
        r[3].ud[0] = 0x3f;
        if (r[4].ud[0] != r[3].ud[0])
            goto bgm;
        w.opBgmStop = 0;
        if (call.callGuest(8, 0x1db0eb0, 0x1dbfcb0)) // OpBgmPlay
            return;
    bgm:
        guard(2, 3);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).step);
        r[3].ud[0] = 0x46;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opCSound[2] = 0;
        }
        else
        {
            r[3].ud[0] = sx(w.opCSound[2]);
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                r[5].ud[0] = 1;
                r[6] = {};
                if (call.callGuest(8, 0x145220, 0x1dbfcfc)) // CSound::SQ_Play
                    return;
            sqPlayed:
                r[3].ud[0] = 1;
                w.opCSound[2] = 1;
            }
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).step);
        r[1].ud[0] = sd(r[3].ud[0]) < 69 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (pan(0x1dda510, 0x20, 0x42480000, 0x43fa0000, true, 0x15, 0x1dbfd5c))
                return;
        pan1:
            if (pan(0x1dda520, 0x30, 0x42480000, 0x43fa0000, false, 0x16, 0x1dbfd94))
                return;
        pan2:
            if (pan(0x1dda530, 0x40, 0x42c80000, 0x43960000, false, 0x18, 0x1dbfdcc))
                return;
        }
    pan3:
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sd(sx(opScript(call.ram).step)) < 70 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(w.opCSoundFrame + 1);
                w.opCSoundFrame = r[3].uw[0];
            }
        }
        r[16] = {};
        goto cueTest;
        for (;;)
        {
        cue:
            r[4].ud[0] = sx(w.opCSoundFrame);
            r[5].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 3);
            r[3].ud[0] = sx(word(call, 0x1dda54c + r[5].uw[0]));
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x3f800000;
                f[12] = 0x3f800000; // 1.0f
                r[3].ud[0] = sx(0x1dda544 + r[5].uw[0]);
                r[2].ud[0] = sx(0x1dda548 + r[5].uw[0]);
                r[4].ud[0] = sx(word(call, 0x1dda540 + r[5].uw[0]));
                r[5].ud[0] = sx(word(call, r[3].uw[0]));
                r[6].ud[0] = sx(word(call, r[2].uw[0]));
                if (call.callGuest(8, kOpPlayVolSE, 0x1dbfe6c))
                    return;
            }
        cued:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        cueTest:
            r[3].ud[0] = sd(r[16].ud[0]) < 43 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbfe04))
                return;
        }
        // The first step sound's kind (s0): 0x2C by the dancer's frame at kinds 58 and 67, else 0x28.
        r[16].ud[0] = 0x28;
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(opScript(call.ram).step);
        r[3].ud[0] = 0x3a;
        if (r[5].ud[0] == r[3].ud[0] && dancer(0x42a00000, true)) // below 80
            r[16].ud[0] = 0x2c;
        r[3].ud[0] = 0x43;
        if (r[5].ud[0] == r[3].ud[0] && !dancer(0x42340000, false)) // above 45
            r[16].ud[0] = 0x2c;
        r[3].ud[0] = 0x43;
        if (r[5].ud[0] == r[3].ud[0] && !dancer(0x428c0000, false)) // above 70
            r[16].ud[0] = 0x28;
        // The step sounds' conditions, each in turn.
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).actors[11].motion);
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 7;
            if (r[4].ud[0] != r[3].ud[0])
                goto step1;
        }
        k = 0;
        goto step;
    step1:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).actors[11].motion);
        r[3].ud[0] = 5;
        if (r[4].ud[0] != r[3].ud[0])
            goto step2;
        k = 1;
        goto step;
    step2:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).actors[13].on;
        if (r[3].ud[0] != 0)
        {
            k = 2;
            goto step;
        }
    step3:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).act);
        r[3].ud[0] = 6;
        if (r[4].ud[0] != r[3].ud[0])
            goto out;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).actors[12].on;
        if (r[3].ud[0] == 0)
            goto out;
        k = 3;
    step:
        guard(3 + k, 2);
        r[4].ud[0] = sx(call.sp() + kSteps[k].at);
        r[2].ud[0] = 0x1e00000;
        r[5].ud[0] = sx(kSteps[k].point);
        if (call.callGuest(8, kCopy, kSteps[k].copied)) // sceVu0CopyVector
            return;
    copied:
        r[1].ud[0] = 0x1e00000;
        f[12] = word(call, kSteps[k].frame);
        if (call.callGuest(8, kFptosi, kSteps[k].framed))
            return;
    framed:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = sx(w.opCSound[3 + k]);
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            w.opCSound[3 + k] = r[3].uw[0];
            goto next;
        }
        if (inside(kSteps[k].lo1, kSteps[k].hi1))
        {
            if (k == 0)
            {
                r[2].ud[0] = 0x28;
                if (r[16].ud[0] != r[2].ud[0])
                {
                    if (play(0x20, 0x1dc0070))
                        return;
                }
                else if (play(0x14, 0x1dc0040))
                    return;
            }
            else if (play(0x14, kSteps[k].play1))
                return;
            goto played;
        }
        if (!inside(kSteps[k].lo2, kSteps[k].hi2))
            goto next;
        if (k == 0)
        {
            r[2].ud[0] = 0x28;
            if (r[16].ud[0] != r[2].ud[0])
            {
                if (play(0x21, 0x1dc011c))
                    return;
            }
            else if (play(~0u, 0x1dc00ec))
                return;
        }
        else if (play(~0u, kSteps[k].play2))
            return;
    played:
        r[3].ud[0] = 4;
        w.opCSound[3 + k] = 4;
    next:
        switch (k)
        {
        case 0: goto step1;
        case 1: goto step2;
        case 2: goto step3;
        default: break;
        }
    out:
        call.close(0x90, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbfc20, 0x1dbfcb0, 0x1dbfcfc, 0x1dbfd5c, 0x1dbfd94, 0x1dbfdcc, 0x1dbfe04, 0x1dbfe6c,
                       0x1dbffac, 0x1dbffbc, 0x1dc0040, 0x1dc0070, 0x1dc00ec, 0x1dc011c, 0x1dc0174, 0x1dc0184,
                       0x1dc01fc, 0x1dc026c, 0x1dc02c0, 0x1dc02d0, 0x1dc0348, 0x1dc03b8, 0x1dc0420, 0x1dc0430,
                       0x1dc04a8, 0x1dc0518);

    // void OpC_MotionProcess(): scene C's motion. Its 23 characters (0x1DE1B30, 52 bytes each; on at + 0): a
    // pending motion (+ 8, -1 none) switched to once the frame (0x1DF01D0 + 0x11B0 each) passes the motion's last
    // (its count at the motion table's + 4, the table at 0x1DF0224), the speed (+ 0x30) set, the motion (+ 4) set,
    // its blend from -1.0; each on one faces and stands at its named part (0x1DDA4B0's names) of the dancer's model
    // (opDancerScene's, 0x1E0998C), facing by atan2 of the part's matrix. With 0x1DE1B64 the cloth character
    // (0x1DF33F0) moved to the named part (0x1DDF900) of 0x1DF114C's model (its matrix normalised); the wind
    // (0x1E2AC90) set and stepped. Three function statics (each a word and its started byte: world.h: opCMotion,
    // opCMotionStarted): 0 the last kind seen (0x1DE1B00), on a change the cloth stepped (kinds 0x5F, 0x3B: once
    // and ten times) or two speeds set (0x4B..0x4D); the object animations played (unless opPause); 1 and 2 the
    // camera's sway: at kinds 0x60, 0x61 and 0x64 the wind's speed (opCAnimes' second's z speed), at 0x64 by the dancer's frame the
    // reference point shaken (rand % 10 over 2's scale, which grows by 0.5 to 100) and the glow (1) set into three
    // places; then the majin loaded while 0x1DE1C28 is not -1.
    DC_OVERLAY_ROUTINE(title, 0x1dbf300, "OpC_MotionProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kSearch = 0x128700, kMatrix = 0x1281b0, kNormalize = 0x121648, kPosition = 0x138fb0,
                           kRotation = 0x139150, kCloth = 0x138e50, kObjAnime = 0x1661e0,
                           kWind = 0x1e2ac90;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // A static's first use (its word 0, or init; its guard 1) through r3.
        const auto guard = [&](int i, uint32_t init = 0) {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opCMotionStarted[i])));
            if (r[3].ud[0] == 0)
            {
                if (init != 0)
                    r[3].ud[0] = init;
                w.opCMotion[i] = init;
                r[3].ud[0] = 1;
                w.opCMotionStarted[i] = 1;
            }
        };
        // r[to] = 52 x r[i] (shifts and adds through r[tmp], as the original).
        const auto stride = [&](int tmp, int i, int to) {
            r[tmp].ud[0] = sx(r[i].uw[0] << 1);
            r[tmp].ud[0] = sx(r[tmp].uw[0] + r[i].uw[0]);
            r[tmp].ud[0] = sx(r[tmp].uw[0] << 2);
            r[tmp].ud[0] = sx(r[tmp].uw[0] + r[i].uw[0]);
            r[to].ud[0] = sx(r[tmp].uw[0] << 2);
        };
        const auto anime = [&](uint32_t seq, uint32_t ret) {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(seq);
            return call.callGuest(8, kObjAnime, ret);
        };
        // The object animation s0 (0x1E2ACF0, 144 bytes each) played.
        const auto objects = [&](uint32_t ret) {
            r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2acf0);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            return call.callGuest(8, kObjAnime, ret);
        };
        const auto cloth = [&](uint64_t arg, uint32_t ret) {
            r[2].ud[0] = 0x1e00000;
            r[4].ud[0] = sx(0x1dfc170);
            r[5].ud[0] = arg;
            return call.callGuest(8, kCloth, ret); // CCharacter::ClothStep
        };
        const auto normalize = [&](uint32_t at, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + at);
            r[5] = r[4];
            return call.callGuest(8, kNormalize, ret); // sceVu0Normalize
        };
        switch (call.from)
        {
        case 0x1dbf320: goto motion;
        case 0x1dbf470: goto copy;
        case 0x1dbf4a0: goto chara;
        case 0x1dbf4fc: goto found;
        case 0x1dbf514: goto matrix;
        case 0x1dbf528: goto angle;
        case 0x1dbf554: goto rotated;
        case 0x1dbf56c: goto charaNext;
        case 0x1dbf5a4: goto clothFound;
        case 0x1dbf5bc: goto clothMatrix;
        case 0x1dbf5cc: goto norm1;
        case 0x1dbf5dc: goto norm2;
        case 0x1dbf5ec: goto norm3;
        case 0x1dbf60c: goto clothPlaced;
        case 0x1dbf62c: goto clothRotated;
        case 0x1dbf640: goto wind;
        case 0x1dbf66c: goto windDir;
        case 0x1dbf680: goto windSpeed;
        case 0x1dbf6a0: goto windStepped;
        case 0x1dbf728: goto clothed;
        case 0x1dbf734: goto clothLoop;
        case 0x1dbf748: goto clothNext;
        case 0x1dbf7bc: goto anime1;
        case 0x1dbf7e0: goto animes;
        case 0x1dbf80c: goto animes;
        case 0x1dbf838: goto obj5;
        case 0x1dbf858: goto obj5Next;
        case 0x1dbf878: goto sway;
        case 0x1dbf88c: goto obj9;
        case 0x1dbf8ac: goto obj9Next;
        case 0x1dbfa10: goto refGot;
        case 0x1dbfa4c: goto randed;
        case 0x1dbfa94: goto refSet;
        case 0x1dbfaec: goto out;
        default: break;
        }
        call.open(0x140, saves);
        local(0) = f[20];
        r[2] = {};
        goto motionTest;
    motion:
        stride(3, 2, 3);
        r[4].ud[0] = 0x1de0000;
        r[4].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, 0x1de1b30 + r[3].uw[0]);
        if (r[4].ud[0] != 0)
        {
            r[4].ud[0] = sx(0x1de1b38 + r[3].uw[0]);
            r[8].ud[0] = sx(DC_MEMBER(CScriptActor, nextMotion, call.ram, r[4].uw[0]));
            r[5].ud[0] = sx(0xffffffff);
            if (r[8].ud[0] != r[5].ud[0])
            {
                r[5].ud[0] = 0x11b0;
                r[7].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
                r[6].ud[0] = sx(DC_MEMBER(CCharacter, keyData, call.ram, 0x1df0224 + r[7].uw[0]));
                r[9].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
                f[1] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, endFrame, call.ram, ((DC_MEMBER(CScriptActor, motion, call.ram, r[9].uw[0]) << 4) + r[6].uw[0]) + 4) - 1);
                r[5].ud[0] = sx(0x1df01d0 + r[7].uw[0]);
                f[0] = DC_MEMBER(CCharacter, motionFrame, call.ram, r[5].uw[0]);
                const bool le = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(le);
                r[5].ud[0] = 1;
                if (le)
                    r[5] = {};
                if (r[5].ud[0] != 0)
                {
                    word(call, r[9].uw[0]) = r[8].uw[0];
                    r[5].ud[0] = sx(0xffffffff);
                    word(call, r[4].uw[0]) = 0xffffffff;
                }
            }
            f[0] = DC_MEMBER(CScriptActor, motionSpeed, call.ram, 0x1de1b60 + r[3].uw[0]);
            r[4].ud[0] = 0x11b0;
            r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
            DC_MEMBER(CCharacter, motionSpeed, call.ram, 0x1df01d8 + r[5].uw[0]) = f[0];
            r[4].ud[0] = sx(DC_MEMBER(CScriptActor, motion, call.ram, 0x1de1b34 + r[3].uw[0]));
            DC_MEMBER(CCharacter, motionNo, call.ram, 0x1df0b48 + r[5].uw[0]) = r[4].uw[0];
            DC_MEMBER(CCharacter, motionFlags, call.ram, 0x1df0b44 + r[5].uw[0]) = 0;
            r[4].ud[0] = sx(0xbf800000);
            r[3].ud[0] = sx(0x1df0b40 + r[5].uw[0]);
            DC_MEMBER(CCharacter, motionOverride, call.ram, r[3].uw[0]) = 0xbf800000; // -1.0f
        }
        r[2].ud[0] = sx(r[2].uw[0] + 1);
    motionTest:
        r[3].ud[0] = sd(r[2].ud[0]) < 23 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbf320))
                return;
            goto motion;
        }
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1dda4b0);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[3].ud[0] = 5;
    copy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbf470))
                return;
            goto copy;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[16] = {};
        goto charaTest;
        for (;;)
        {
        chara:
            stride(2, 16, 3);
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, 0x1de1b30 + r[3].uw[0]);
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(world().opDancerScene);
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1e10000;
                r[3].ud[0] = sx(0x1e0998cu + r[3].uw[0]);
                r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
                r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[3].uw[0]));
                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
                if (call.callGuest(8, kSearch, 0x1dbf4fc)) // CFrame::SearchFrame
                    return;
            found:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, kMatrix, 0x1dbf514)) // CFrame::GetLWMatrix
                        return;
                matrix:
                    f[20] = 0;
                    f[12] = local(0xc0);
                    f[13] = local(0xc8);
                    if (call.callGuest(8, 0x11dd40, 0x1dbf528)) // atan2f
                        return;
                angle:
                    f[14] = f[20];
                    r[2].ud[0] = 0x11b0;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(0x1defee0);
                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    f[12] = f[20];
                    f[13] = f[0];
                    if (call.callGuest(8, kRotation, 0x1dbf554)) // CCharacter::SetRotation
                        return;
                rotated:
                    f[12] = local(0xd0);
                    f[13] = local(0xd4);
                    f[14] = local(0xd8);
                    r[4] = r[17];
                    if (call.callGuest(8, kPosition, 0x1dbf56c)) // CCharacter::SetPosition
                        return;
                }
            }
        charaNext:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        charaTest:
            r[2].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbf4a0))
                return;
        }
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de1b64);
        if (r[2].ud[0] == 0)
            goto wind;
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 1).rootFrame);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddf900);
        if (call.callGuest(8, kSearch, 0x1dbf5a4))
            return;
    clothFound:
        if (r[2].ud[0] == 0)
            goto wind;
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, kMatrix, 0x1dbf5bc))
            return;
    clothMatrix:
        if (normalize(0xe0, 0x1dbf5cc))
            return;
    norm1:
        if (normalize(0xf0, 0x1dbf5dc))
            return;
    norm2:
        if (normalize(0x100, 0x1dbf5ec))
            return;
    norm3:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df33f0);
        if (call.callGuest(8, kPosition, 0x1dbf60c))
            return;
    clothPlaced:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df33f0);
        if (call.callGuest(8, kRotation, 0x1dbf62c))
            return;
    clothRotated:
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(opChara(call.ram, 3).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x128560, 0x1dbf640)) // CFrame::SetTransMatrix
            return;
    wind:
        local(0x120) = gpWord(call, -0x7c34);
        f[0] = gpWord(call, -0x7f80);
        local(0x128) = f[0];
        local(0x124) = 0;
        local(0x12c) = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        r[5].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x13b480, 0x1dbf66c)) // CWind::SetDir
            return;
    windDir:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        f[12] = gpWord(call, -0x7d64);
        if (call.callGuest(8, 0x13b4b0, 0x1dbf680)) // CWind::SetVelocity
            return;
    windSpeed:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = sx(kWind);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).clothWind = kWind;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        if (call.callGuest(8, 0x13b530, 0x1dbf6a0)) // CWind::Step
            return;
    windStepped:
        guard(0);
        r[3].ud[0] = sx(w.opCMotion[0]);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).step);
        if (r[3].ud[0] != r[4].ud[0])
        {
            w.opCMotion[0] = r[4].uw[0];
            r[3].ud[0] = 0x4d;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x420c0000;
                r[1].ud[0] = 0x1df0000;
                opChara(call.ram, 1).motionFrame = 0x420c0000; // 35.0f
                goto objectsStart;
            }
            r[3].ud[0] = 0x4c;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x40a00000;
                r[1].ud[0] = 0x1df0000;
                opChara(call.ram, 4).motionFrame = 0x40a00000; // 5.0f
                r[3].ud[0] = 0x420c0000;
                r[1].ud[0] = 0x1df0000;
                opChara(call.ram, 1).motionFrame = 0x420c0000;
                goto objectsStart;
            }
            r[3].ud[0] = 0x4b;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x40a00000;
                r[1].ud[0] = 0x1df0000;
                opChara(call.ram, 4).motionFrame = 0x40a00000;
                goto objectsStart;
            }
            r[3].ud[0] = 0x5f;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x3b;
                if (r[4].ud[0] != r[3].ud[0])
                    goto objectsStart;
            }
            if (cloth(0xffffffffffffffffull, 0x1dbf728))
                return;
        clothed:
            r[16] = {};
            goto clothTest;
            for (;;)
            {
            clothLoop:
                if (cloth(0, 0x1dbf748))
                    return;
            clothNext:
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            clothTest:
                r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1dbf734))
                    return;
            }
        }
    objectsStart:
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] != 0)
            goto animes;
        if (anime(0x1e2ab70, 0x1dbf7bc))
            return;
    anime1:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).act);
        r[3].ud[0] = 7;
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (anime(0x1e2ac00, 0x1dbf7e0))
                return;
            goto animes;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).step);
        r[1].ud[0] = sd(r[3].ud[0]) < 35 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (anime(0x1e2ac00, 0x1dbf80c))
                return;
        }
    animes:
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(opScript(call.ram).act);
            r[3].ud[0] = 7;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[16] = {};
            }
            else
            {
                r[16] = {};
                goto obj5Test;
                for (;;)
                {
                obj5:
                    if (objects(0x1dbf858))
                        return;
                obj5Next:
                    r[16].ud[0] = sx(r[16].uw[0] + 1);
                obj5Test:
                    r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dbf838))
                        return;
                }
                if (anime(0x1e2b170, 0x1dbf878))
                    return;
                goto sway;
            obj9:
                if (objects(0x1dbf8ac))
                    return;
            obj9Next:
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            }
            r[3].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1dbf88c))
                    return;
                goto obj9;
            }
        }
    sway:
        guard(1, 0x3f000000);
        guard(2, 0x40000000);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).step);
        r[3].ud[0] = 0x64;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0x61;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x40000000;
                w.opCMotion[2] = 0x40000000; // 2.0f
                f[0] = gpWord(call, -0x7c2c);
                r[1].ud[0] = 0x1e30000;
                opCAnimes(call.ram, 1).speed[2] = f[0];
                goto majin;
            }
            r[3].ud[0] = 0x60;
            if (r[4].ud[0] != r[3].ud[0])
                goto majin;
            f[0] = gpWord(call, -0x7c30);
            r[1].ud[0] = 0x1e30000;
            opCAnimes(call.ram, 1).speed[2] = f[0];
        }
        else
        {
            r[4].ud[0] = sx(world().opDancerScene);
            r[3].ud[0] = 0x11b0;
            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[3].ud[0] = 0x1e10000;
            f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, 0x1e09bc0 + r[4].uw[0]);
            r[3].ud[0] = 0x43810000;
            f[0] = 0x43810000; // 258.0f
            {
                const bool lt = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(lt);
                if (!lt)
                    goto late;
            }
            w.opCMotion[1] = gpWord(call, -0x7d98);
            r[1].ud[0] = 0x1e30000;
            opCAnimes(call.ram, 1).speed[2] = gpWord(call, -0x7c28);
            f[1] = w.opCGlow;
            r[3].ud[0] = 0x3f800000;
            f[0] = 0x3f800000; // 1.0f
            {
                const bool lt = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(lt);
                if (!lt)
                    w.opCGlow = 0;
            }
            f[1] = w.opCGlow;
            f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7f80));
            w.opCGlow = f[0];
            goto glow;
        late:
            r[3].ud[0] = 0x43870000;
            f[0] = 0x43870000; // 270.0f
            {
                const bool lt = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(lt);
                if (!lt)
                    goto refSet;
            }
            r[2].ud[0] = 0x1e10000;
            r[4].ud[0] = sx(0x1e095e0);
            r[5].ud[0] = sx(call.sp() + 0x130);
            if (call.callGuest(8, 0x1246a0, 0x1dbfa10)) // CCamera::GetRef
                return;
        refGot:
            f[1] = w.opCMotion[2];
            r[2].ud[0] = 0x42c80000;
            f[0] = 0x42c80000; // 100.0f
            {
                const bool lt = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(lt);
                if (lt)
                {
                    r[2].ud[0] = 0x3f000000;
                    f[0] = 0x3f000000; // 0.5f
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    w.opCMotion[2] = f[0];
                }
            }
            if (call.callGuest(8, 0x1046f8, 0x1dbfa4c)) // rand
                return;
        randed:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            f[0] = w.opCMotion[2];
            f[1] = bozo::fdiv(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[0]);
            f[0] = local(0x134);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            local(0x134) = f[0];
            r[2].ud[0] = 0x1e10000;
            r[4].ud[0] = sx(0x1e095e0);
            r[5].ud[0] = sx(call.sp() + 0x130);
            if (call.callGuest(8, 0x124310, 0x1dbfa94)) // CCamera::SetRef
                return;
        refSet:
            r[3].ud[0] = 0x3f000000;
            w.opCMotion[1] = 0x3f000000; // 0.5f
            r[3].ud[0] = sx(0xc1200000);
            r[1].ud[0] = 0x1e30000;
            opCAnimes(call.ram, 1).speed[2] = 0xc1200000; // -10.0f
            r[3].ud[0] = 0x3f800000;
            w.opCGlow = 0x3f800000;
        glow:
            f[0] = w.opCMotion[1];
            r[1].ud[0] = 0x1e10000;
            opMotionInfo(call.ram).speed = f[0];
            r[1].ud[0] = 0x1de0000;
            opScript(call.ram).motionSpeed = f[0];
            r[1].ud[0] = 0x1e00000;
            r[3].ud[0] = sx(opChara(call.ram, 11).keyData);
            word(call, r[3].uw[0] + 0x58) = f[0];
        }
    majin:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).actors[4].loadPack);
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (call.callGuest(8, 0x1dbfb10, 0x1dbfaec)) // LoadCharaMajin
                return;
        }
    out:
        f[20] = local(0);
        call.close(0x140, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbf300, 0x1dbf320, 0x1dbf470, 0x1dbf4a0, 0x1dbf4fc, 0x1dbf514, 0x1dbf528, 0x1dbf554,
                       0x1dbf56c, 0x1dbf5a4, 0x1dbf5bc, 0x1dbf5cc, 0x1dbf5dc, 0x1dbf5ec, 0x1dbf60c, 0x1dbf62c,
                       0x1dbf640, 0x1dbf66c, 0x1dbf680, 0x1dbf6a0, 0x1dbf728, 0x1dbf734, 0x1dbf748, 0x1dbf7bc,
                       0x1dbf7e0, 0x1dbf80c, 0x1dbf838, 0x1dbf858, 0x1dbf878, 0x1dbf88c, 0x1dbf8ac, 0x1dbfa10,
                       0x1dbfa4c, 0x1dbfa94, 0x1dbfaec);

    // void OpD_DrawProcess(): scene D's draw. The dancer's model (0x1E0998C + 0x11B0 x gp - 0x67FC) kept at gp -
    // 0x673C; the render info's depth by the kind (0x1DE1B00: 20.0 / 1.0 / 8.0). Before kind 115 the fog texture (11)
    // and the sky (0x1E1F6B0's draw, under an ambient grown to 127 while 0x1DE1B14 is 1: world.h, opDAmbient); after it
    // the background colour, texture 10 and the map objects 1..10 (but 7; 8 lit) and, before kind 120, the sky's part
    // (0x1DDFD88) drawn twice and lit by 70.0. Then the lens flare (kind 0x7C), the ripples (below kind 106), the depth
    // of field, the 23 characters' shadows (not 5 and 22) and the characters themselves (stepped unless opPause; 8
    // and 11 change faces; kinds 111..113 roll their light); the king's and the prism's effects by kind; three
    // fullscreen sprites (0x1DDFDF8, 0x1DDFE00, 0x1DDFE08) by their fades (world.h: opDFade, three function statics: 0
    // set to 128 in step 2 else down by 2, 1 up by 2 to 128 in step 3, 2 up by 2 in step 4, both else down by 2 / 1);
    // in steps 5 and 6 the explanation (Setsumei).
    DC_OVERLAY_FUNCTION(title, 0x1dc5b60, "OpD_DrawProcess__Fv", void, OpD_DrawProcess, ())
    {
        Frame<0xe0> frame;
        World &w = world();
        int step, opDAmbient, i, n, frame2, n2, i2, texture2, i3, n3;
        int step2, step3, cue, opDFade, i4, opDFade2, opDFade3, vif1Packet, texture22, vif1Packet2;
        int texture23, vif1Packet3, texture24, cue2;
        Float f;
        // A virtual call: entry off of obj's table (+ 0xA0).
        // r[4] = 52 x r[16]; r[3] = the character's on byte.
        // r[to] = the character r[16] (0x1DEFEE0 + 0x11B0 each).
        // A static's first use (word 0; its guard 1).
        // The fullscreen rects (at, at + 0x10: 0, 0, 640, 448) and the vif1 packet.
        w.opBScene = Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c));
        step = opScript().step;
        if (step == 126)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 20.0f, Float(65535));
        else if (step == 118)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 20.0f, Float(65535));
        else if (step == 115)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 20.0f, Float(65535));
        else if (step == 125)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else if (step == 123)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else if (step == 121)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else if (step == 113)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else if (step == 112)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else if (step == 108)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else if (step == 107)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else if (step == 106)
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 1.0f, Float(65535));
        else
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 8.0f, Float(65535));
        if (int(opScript().step) < 115)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 11);
            if (opScript().cue == 1)
            {
                opDAmbient = w.opDAmbient;
                if (opDAmbient < 127)
                    w.opDAmbient = opDAmbient + 1;
            }
            sceVu0CopyVector(frame + 0x40, 2432000);
            *Pointer<uint32_t>(frame + 0x4c) = Float(w.opDAmbient).bits;
            MGSetAmbient(frame + 0x40);
            callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1e1f750) + 148), int(0x1e1f6b0));
            MGSetAmbient(2432000);
        }
        else
        {
            MGSetBGColor2(50.0f, 100.0f, 255.0f, 128.0f);
            CTextureManager_ReloadTexture(0x1c75870, 0, 10);
            for (i = 1; turn(i < 11); i++)
            {
                if (i != 8)
                    mgRenderInfo().skyFlag = 0;
                else
                    mgRenderInfo().skyFlag = 1;
                if (i != 7)
                {
                    n = (((i << 4) - i) << 4) + 0x1e1f6b0;
                    callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(n + 160) + 148), n);
                }
            }
            if (int(opScript().step) >= 120)
            {
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1e1fde0) + 144), int(0x1e1fd40), int(0x1ddfd88), 0);
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1e1fde0) + 148), int(0x1e1fd40));
                callAt<void>(*Pointer<uint32_t>(*Pointer<uint32_t>(0x1e1fde0) + 144), int(0x1e1fd40), int(0x1ddfd88), 1);
                frame2 = CFrame_SearchFrame(Pointer<CMapObject>(0x1e1fd40)->frames[0], 0x1ddfd88);
                sceVu0CopyVector(frame + 0x50, 2432000);
                *Pointer<uint32_t>(frame + 0x5c) = 0x428c0000;
                MGSetAmbient(frame + 0x50);
                MGDraw(frame2);
                MGSetAmbient(2432000);
            }
            if (opScript().step == 124)
                LensFreaProcess();
        }
        if (int(opScript().step) < 106)
            HamonProcess();
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        n2 = frame + 0xd8;
        *Pointer<uint64_t>(n2) = *Pointer<uint64_t>(0x2a2278);
        DepthOfField(n2, 2, 64, 0);
        for (i2 = 0; turn(i2 < 23); i2++)
        {
            if (i2 != 22 && i2 != 5 && Pointer<CScriptActor>((((((i2 << 1) + i2) << 2) + i2) << 2) + 0x1de1b30)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 23);
                texture2 = CTextureManager_GetTexture2(0x1c75870, 0x1ddfde8, -1);
                MGBeginDrawShadow(int(*Pointer<uint64_t>(texture2 + 40)));
                if (!w.opPause)
                    CCharacter_ShadowStep(i2 * 4528 + 0x1defee0);
                CCharacter_DrawShadow(i2 * 4528 + 0x1defee0);
                MGEndDrawShadow(52);
            }
        }
        for (i3 = 0; turn(i3 < 23); i3++)
        {
            if (Pointer<CScriptActor>((((((i3 << 1) + i3) << 2) + i3) << 2) + 0x1de1b30)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(Element(CharaTexOp, texSlot, uint32_t(i3 + 0x1e095b0))));
                if (!w.opPause)
                {
                    n3 = i3 * 4528 + 0x1defee0;
                    CCharacter_Step(n3);
                    CCharacter_ClothStep(n3, 0);
                }
                if (i3 == 8 || i3 == 11)
                    FaceChange4(i3);
                step2 = opScript().step;
                if (step2 >= 111 && step2 < 114)
                {
                    sceVu0CopyVector(frame + 0x60, Member(CCharacter, rootFrame, uint32_t(i3 * 4528 + 0x1deff9c)) + 544);
                    RollLight(frame + 0x60);
                }
                CCharacter_Draw(i3 * 4528 + 0x1defee0);
                MGSetPLight(0x251b80, 0x251bc0);
            }
        }
        step3 = opScript().step;
        if (step3 != 113 && step3 != 112)
        {
            if (step3 != 119 && step3 != 118)
            {
                if (step3 != 111)
                    goto L1;
                f = 2.0f;
            }
            else
            {
                if (opScript().waiting)
                    goto L1;
                f = 4.0f;
            }
            EffectSeireiKing(f);
        }
        else
            EffectAtraPrizum();
    L1:
        if (!w.opDFadeStarted[0])
        {
            w.opDFade[0] = 0;
            w.opDFadeStarted[0] = 1;
        }
        if (!w.opDFadeStarted[1])
        {
            w.opDFade[1] = 0;
            w.opDFadeStarted[1] = 1;
        }
        if (!w.opDFadeStarted[2])
        {
            w.opDFade[2] = 0;
            w.opDFadeStarted[2] = 1;
        }
        cue = opScript().cue;
        if (cue == 2)
            w.opDFade[0] = 128;
        else
        {
            opDFade = w.opDFade[0];
            if (opDFade > 0)
                w.opDFade[0] = opDFade - 2;
        }
        for (i4 = 1; i4 < 3; i4++)
        {
            if (uint64_t(cue) == uint64_t(uint32_t(i4 + 2)))
            {
                opDFade2 = w.opDFade[i4];
                if (opDFade2 < 128)
                    w.opDFade[i4] = opDFade2 + 2;
            }
            else
            {
                opDFade3 = w.opDFade[i4];
                if (opDFade3 > 0)
                    w.opDFade[i4] = opDFade3 - (i4 == 1 ? 2 : 1);
            }
        }
        if (w.opDFade[0])
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 5);
            *Pointer<uint32_t>(frame + 0x80) = 0;
            *Pointer<uint32_t>(frame + 0x84) = 0;
            *Pointer<uint32_t>(frame + 0x88) = 640;
            *Pointer<uint32_t>(frame + 0x8c) = 448;
            *Pointer<uint32_t>(frame + 0x70) = 0;
            *Pointer<uint32_t>(frame + 0x74) = 0;
            *Pointer<uint32_t>(frame + 0x78) = 640;
            *Pointer<uint32_t>(frame + 0x7c) = 448;
            vif1Packet = GetVif1Packet();
            texture22 = CTextureManager_GetTexture2(0x1c75870, 0x1ddfdf8, -1);
            set2DSprite3(vif1Packet, texture22, frame + 0x70, frame + 0x80, uint8_t(w.opDFade[0]));
        }
        if (w.opDFade[1])
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 5);
            *Pointer<uint32_t>(frame + 0xa0) = 0;
            *Pointer<uint32_t>(frame + 0xa4) = 0;
            *Pointer<uint32_t>(frame + 0xa8) = 640;
            *Pointer<uint32_t>(frame + 0xac) = 448;
            *Pointer<uint32_t>(frame + 0x90) = 0;
            *Pointer<uint32_t>(frame + 0x94) = 0;
            *Pointer<uint32_t>(frame + 0x98) = 640;
            *Pointer<uint32_t>(frame + 0x9c) = 448;
            vif1Packet2 = GetVif1Packet();
            texture23 = CTextureManager_GetTexture2(0x1c75870, 0x1ddfe00, -1);
            set2DSprite3(vif1Packet2, texture23, frame + 0x90, frame + 0xa0, uint8_t(w.opDFade[1]));
        }
        if (w.opDFade[2])
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 6);
            *Pointer<uint32_t>(frame + 0xc0) = 0;
            *Pointer<uint32_t>(frame + 0xc4) = 0;
            *Pointer<uint32_t>(frame + 0xc8) = 640;
            *Pointer<uint32_t>(frame + 0xcc) = 448;
            *Pointer<uint32_t>(frame + 0xb0) = 0;
            *Pointer<uint32_t>(frame + 0xb4) = 0;
            *Pointer<uint32_t>(frame + 0xb8) = 640;
            *Pointer<uint32_t>(frame + 0xbc) = 448;
            vif1Packet3 = GetVif1Packet();
            texture24 = CTextureManager_GetTexture2(0x1c75870, 0x1ddfe08, -1);
            set2DSprite3(vif1Packet3, texture24, frame + 0xb0, frame + 0xc0, uint8_t(w.opDFade[2]));
        }
        cue2 = opScript().cue;
        if (cue2 != 6 && cue2 != 5)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, 7);
        Setsumei();
    }

    // void OpC_InitProcess3(): scene C's third set-up, once the background read is done: texture blocks 7, 5, 6,
    // 4, 9 and 10 dropped and the buffer cleaned; textures 10 (three files), 15, 16 and 17 loaded from the pack
    // (readBuffer); the cloth characters (0x1DF1090, 0x1DF33F0) loaded, their frames set and their cloth set
    // (10.0, 0.5); four map objects (0x1E2B6D0, 0x1E2B7C0, 0x1E2B8B0, 0x1E2B9A0) loaded from their models, framed,
    // placed and turned (the third by gp - 0x7C74..); the sound's reverb, scene C's sounds and four volumes set;
    // the bomb cue (world.h: opCCuePlayed), the sound frame (world.h: opCSoundFrame) and 0x1DE1B20 cleared.
    DC_OVERLAY_ROUTINE(title, 0x1dbd2e0, "OpC_InitProcess3__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kPackFile = 0x13f720, kLoadBlock = 0x133f20, kAttr = 0x127d40,
                           kSetAttr = 0x128b50, kSound = 0x2a252c, kMds = 0x1262b0, kAlloc = 0x1defeb0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto drop = [&](uint32_t block, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = block;
            return call.callGuest(8, 0x133700, ret); // CTextureManager::DeleteTextureBlock
        };
        const auto pack = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kPackFile, ret); // GetPackFile
        };
        const auto loadBlock = [&](uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[6].ud[0] = sx(call.sp() + 0x40);
            return call.callGuest(8, kLoadBlock, ret); // CTextureManager::LoadTextureBlock
        };
        // A one-file block: the file (r[2]) and its number into the info (sp + 0x40..).
        const auto single = [&](uint32_t n) {
            local(0x40) = r[2].uw[0];
            r[5].ud[0] = n;
            word(call, r[16].uw[0]) = r[5].uw[0];
            word(call, r[17].uw[0]) = 0;
            word(call, r[18].uw[0]) = 0;
        };
        const auto chara = [&](uint32_t c, uint32_t name, uint32_t ret) {
            r[2].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(c);
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[6].ud[0] = sx(name);
            r[2].ud[0] = 0x1df0000;
            r[7].ud[0] = sx(0x1defe60);
            r[8] = {};
            return call.callGuest(8, 0x1397f0, ret); // CCharacter::LoadPackData
        };
        const auto attr = [&](uint32_t at, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + at);
            return call.callGuest(8, kAttr, ret); // CFrameAttr::CFrameAttr
        };
        const auto setAttr = [&](uint32_t frame, uint32_t at, uint32_t ret) {
            r[1].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(word(call, frame));
            r[5].ud[0] = sx(call.sp() + at);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            return call.callGuest(8, kSetAttr, ret); // CFrame::SetAttr
        };
        const auto cloth = [&](uint32_t base) {
            r[2].ud[0] = 0x41200000;
            r[1].ud[0] = 0x1df0000;
            word(call, base) = 0x41200000; // 10.0f
            r[2].ud[0] = 0x3f000000;
            r[1].ud[0] = 0x1df0000;
            word(call, base + 8) = 0x3f000000; // 0.5f
            r[1].ud[0] = 0x1df0000;
            word(call, base + 0x14) = 0;
            r[1].ud[0] = 0x1df0000;
            word(call, base + 0x18) = 0;
        };
        const auto mds = [&](uint32_t ret) {
            r[4] = r[2];
            r[2].ud[0] = 0x1df0000;
            r[5].ud[0] = sx(kAlloc);
            r[6].ud[0] = 2;
            r[7] = {};
            r[8] = {};
            return call.callGuest(8, kMds, ret); // LoadMDSFile
        };
        const auto modelAttr = [&](uint32_t ret) {
            r[16] = r[2];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x130);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x1200;
            return call.callGuest(8, kSetAttr, ret);
        };
        const auto initialize = [&](uint32_t object, uint32_t ret) {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(object);
            return call.callGuest(8, 0x157910, ret); // CMapObject::Initialize
        };
        const auto setFrame = [&](uint32_t object, uint32_t ret) {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(object);
            r[5] = r[16];
            r[6] = {};
            return call.callGuest(8, 0x1570c0, ret); // CObjectFrame::SetFrame
        };
        const auto clear = [&](uint32_t object) {
            r[1].ud[0] = 0x1e30000;
            word(call, object + 0xe8) = 0;
            r[1].ud[0] = 0x1e30000;
            word(call, object + 0xe4) = 0;
        };
        // A vector (at) through the object's (r[4]) entry off.
        const auto place = [&](uint32_t at, uint32_t off, uint32_t ret) {
            r[5].ud[0] = sx(call.sp() + at);
            r[25].ud[0] = sx(word(call, word(call, r[4].uw[0] + 0xa0) + off));
            return call.callGuest(8, r[25].uw[0], ret);
        };
        const auto zero = [&](uint32_t at) {
            local(at) = 0;
            local(at + 4) = 0;
            local(at + 8) = 0;
        };
        const auto gpVector = [&](uint32_t at, int32_t from) {
            for (int i = 0; i < 3; ++i)
            {
                f[0] = gpWord(call, from + 4 * i);
                local(at + 4 * i) = f[0];
            }
        };
        const auto reverb = [&](uint32_t a, uint32_t b, uint32_t c, uint32_t ret) {
            r[4].ud[0] = sx(kSound);
            r[5].ud[0] = a;
            r[6].ud[0] = b;
            r[7].ud[0] = c;
            return call.callGuest(8, 0x143c50, ret); // CSound::SetReverb
        };
        const auto volume = [&](uint32_t n, uint32_t ret) {
            r[4].ud[0] = sx(kSound);
            r[5].ud[0] = n;
            r[6].ud[0] = 0x100;
            return call.callGuest(8, 0x146960, ret); // CSound::SetVol
        };
        switch (call.from)
        {
        case 0x1dbd2f4: goto sync;
        case 0x1dbd2fc: goto synced;
        case 0x1dbd318: goto d318;
        case 0x1dbd32c: goto d32c;
        case 0x1dbd340: goto d340;
        case 0x1dbd354: goto d354;
        case 0x1dbd368: goto d368;
        case 0x1dbd37c: goto d37c;
        case 0x1dbd38c: goto d38c;
        case 0x1dbd3a4: goto d3a4;
        case 0x1dbd3d4: goto d3d4;
        case 0x1dbd400: goto d400;
        case 0x1dbd428: goto d428;
        case 0x1dbd440: goto d440;
        case 0x1dbd468: goto d468;
        case 0x1dbd480: goto d480;
        case 0x1dbd4a8: goto d4a8;
        case 0x1dbd4c0: goto d4c0;
        case 0x1dbd4e8: goto d4e8;
        case 0x1dbd518: goto d518;
        case 0x1dbd524: goto d524;
        case 0x1dbd544: goto d544;
        case 0x1dbd594: goto d594;
        case 0x1dbd5a0: goto d5a0;
        case 0x1dbd5c0: goto d5c0;
        case 0x1dbd5f4: goto d5f4;
        case 0x1dbd618: goto d618;
        case 0x1dbd638: goto d638;
        case 0x1dbd654: goto d654;
        case 0x1dbd664: goto d664;
        case 0x1dbd67c: goto d67c;
        case 0x1dbd6b4: goto d6b4;
        case 0x1dbd6dc: goto d6dc;
        case 0x1dbd6f4: goto d6f4;
        case 0x1dbd714: goto d714;
        case 0x1dbd730: goto d730;
        case 0x1dbd740: goto d740;
        case 0x1dbd758: goto d758;
        case 0x1dbd794: goto d794;
        case 0x1dbd7b8: goto d7b8;
        case 0x1dbd7d0: goto d7d0;
        case 0x1dbd7f0: goto d7f0;
        case 0x1dbd804: goto d804;
        case 0x1dbd81c: goto d81c;
        case 0x1dbd864: goto d864;
        case 0x1dbd894: goto d894;
        case 0x1dbd8ac: goto d8ac;
        case 0x1dbd8cc: goto d8cc;
        case 0x1dbd8e0: goto d8e0;
        case 0x1dbd8f8: goto d8f8;
        case 0x1dbd934: goto d934;
        case 0x1dbd958: goto d958;
        case 0x1dbd970: goto d970;
        case 0x1dbd988: goto d988;
        case 0x1dbd9a0: goto d9a0;
        case 0x1dbd9b4: goto d9b4;
        case 0x1dbd9c8: goto d9c8;
        case 0x1dbd9dc: goto d9dc;
        case 0x1dbd9f0: goto d9f0;
        default: break;
        }
        call.open(0x210, saves);
    sync:
        if (call.callGuest(8, 0x13ee30, 0x1dbd2fc)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbd2f4))
                return;
            goto sync;
        }
        if (drop(7, 0x1dbd318))
            return;
    d318:
        if (drop(5, 0x1dbd32c))
            return;
    d32c:
        if (drop(6, 0x1dbd340))
            return;
    d340:
        if (drop(4, 0x1dbd354))
            return;
    d354:
        if (drop(9, 0x1dbd368))
            return;
    d368:
        if (drop(0xa, 0x1dbd37c))
            return;
    d37c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x1337f0, 0x1dbd38c)) // CTextureManager::CleanUpBuffer
            return;
    d38c:
        if (pack(0x1ddf018, 0x1dbd3a4))
            return;
    d3a4:
        local(0x40) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        r[16].ud[0] = sx(call.sp() + 0x44);
        DC_MEMBER(OpCInitProcess3Frame, textures[0].slot, call.ram, r[16].uw[0]) = 0xa;
        r[17].ud[0] = sx(call.sp() + 0x48);
        DC_MEMBER(OpCInitProcess3Frame, textures[0].value, call.ram, r[17].uw[0]) = 0;
        if (pack(0x1ddf028, 0x1dbd3d4))
            return;
    d3d4:
        r[18].ud[0] = sx(call.sp() + 0x4c);
        DC_MEMBER(OpCInitProcess3Frame, textures[1].name, call.ram, r[18].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        local(0x50) = 0xa;
        local(0x54) = 0;
        if (pack(0x1ddf038, 0x1dbd400))
            return;
    d400:
        local(0x58) = r[2].uw[0];
        r[5].ud[0] = 0xa;
        local(0x5c) = 0xa;
        local(0x60) = 0;
        local(0x64) = 0;
        if (loadBlock(0x1dbd428))
            return;
    d428:
        if (pack(0x1ddf048, 0x1dbd440))
            return;
    d440:
        single(0xf);
        if (loadBlock(0x1dbd468))
            return;
    d468:
        if (pack(0x1ddf058, 0x1dbd480))
            return;
    d480:
        single(0x10);
        if (loadBlock(0x1dbd4a8))
            return;
    d4a8:
        if (pack(0x1ddf068, 0x1dbd4c0))
            return;
    d4c0:
        single(0x11);
        if (loadBlock(0x1dbd4e8))
            return;
    d4e8:
        r[1].ud[0] = 0x1df0000;
        opCharaDataBuffer(call.ram, 6).used = 0;
        if (chara(0x1df1090, 0x1ddf078, 0x1dbd518))
            return;
    d518:
        if (attr(0x70, 0x1dbd524))
            return;
    d524:
        *Ptr<uint8_t>{call.ram, call.sp() + 0x78} = 0;
        if (setAttr(0x1df114c, 0x70, 0x1dbd544))
            return;
    d544:
        cloth(0x1df1380);
        if (chara(0x1df33f0, 0x1ddf088, 0x1dbd594))
            return;
    d594:
        if (attr(0xd0, 0x1dbd5a0))
            return;
    d5a0:
        *Ptr<uint8_t>{call.ram, call.sp() + 0xd8} = 0;
        if (setAttr(0x1df34ac, 0xd0, 0x1dbd5c0))
            return;
    d5c0:
        cloth(0x1df36e0);
        if (attr(0x130, 0x1dbd5f4))
            return;
    d5f4:
        r[2].ud[0] = 1;
        *Ptr<uint8_t>{call.ram, call.sp() + 0x144} = 1;
        *Ptr<uint8_t>{call.ram, call.sp() + 0x184} = 0;
        if (pack(0x1ddf098, 0x1dbd618))
            return;
    d618:
        if (mds(0x1dbd638))
            return;
    d638:
        if (modelAttr(0x1dbd654))
            return;
    d654:
        if (initialize(0x1e2b6d0, 0x1dbd664))
            return;
    d664:
        if (setFrame(0x1e2b6d0, 0x1dbd67c))
            return;
    d67c:
        clear(0x1e2b6d0);
        zero(0x190);
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2b6d0);
        if (place(0x190, 0x10, 0x1dbd6b4))
            return;
    d6b4:
        zero(0x1a0);
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2b6d0);
        if (place(0x1a0, 0x2c, 0x1dbd6dc))
            return;
    d6dc:
        if (pack(0x1ddf0a8, 0x1dbd6f4))
            return;
    d6f4:
        if (mds(0x1dbd714))
            return;
    d714:
        if (modelAttr(0x1dbd730))
            return;
    d730:
        if (initialize(0x1e2b7c0, 0x1dbd740))
            return;
    d740:
        if (setFrame(0x1e2b7c0, 0x1dbd758))
            return;
    d758:
        clear(0x1e2b7c0);
        r[2].ud[0] = 0x1e30000;
        r[16].ud[0] = sx(0x1e2b7c0);
        zero(0x1b0);
        r[4] = r[16];
        if (place(0x1b0, 0x10, 0x1dbd794))
            return;
    d794:
        zero(0x1c0);
        r[4] = r[16];
        if (place(0x1c0, 0x2c, 0x1dbd7b8))
            return;
    d7b8:
        if (pack(0x1ddf0b8, 0x1dbd7d0))
            return;
    d7d0:
        if (mds(0x1dbd7f0))
            return;
    d7f0:
        r[16] = r[2];
        if (initialize(0x1e2b8b0, 0x1dbd804))
            return;
    d804:
        if (setFrame(0x1e2b8b0, 0x1dbd81c))
            return;
    d81c:
        clear(0x1e2b8b0);
        r[2].ud[0] = 0x1e30000;
        r[16].ud[0] = sx(0x1e2b8b0);
        gpVector(0x1d0, -0x7c74);
        r[4] = r[16];
        if (place(0x1d0, 0x10, 0x1dbd864))
            return;
    d864:
        gpVector(0x1e0, -0x7c68);
        r[4] = r[16];
        if (place(0x1e0, 0x2c, 0x1dbd894))
            return;
    d894:
        if (pack(0x1ddf0c8, 0x1dbd8ac))
            return;
    d8ac:
        if (mds(0x1dbd8cc))
            return;
    d8cc:
        r[16] = r[2];
        if (initialize(0x1e2b9a0, 0x1dbd8e0))
            return;
    d8e0:
        if (setFrame(0x1e2b9a0, 0x1dbd8f8))
            return;
    d8f8:
        clear(0x1e2b9a0);
        r[2].ud[0] = 0x1e30000;
        r[16].ud[0] = sx(0x1e2b9a0);
        zero(0x1f0);
        r[4] = r[16];
        if (place(0x1f0, 0x10, 0x1dbd934))
            return;
    d934:
        zero(0x200);
        r[4] = r[16];
        if (place(0x200, 0x2c, 0x1dbd958))
            return;
    d958:
        if (reverb(0, 4, 0x32, 0x1dbd970))
            return;
    d970:
        if (reverb(1, 4, 5, 0x1dbd988))
            return;
    d988:
        r[4].ud[0] = sx(kSound);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddf0d8);
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1dbd9a0)) // CSound::LoadSoundFileFromPack
            return;
    d9a0:
        if (volume(0xf, 0x1dbd9b4))
            return;
    d9b4:
        if (volume(0xe, 0x1dbd9c8))
            return;
    d9c8:
        if (volume(0xd, 0x1dbd9dc))
            return;
    d9dc:
        if (volume(0xc, 0x1dbd9f0))
            return;
    d9f0:
        world().opCCuePlayed = 0;
        world().opCSoundFrame = 0;
        r[1].ud[0] = 0x1de0000;
        opScript(call.ram).initAct = 0;
        call.close(0x210, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbd2e0, 0x1dbd2f4, 0x1dbd2fc, 0x1dbd318, 0x1dbd32c, 0x1dbd340, 0x1dbd354, 0x1dbd368,
                       0x1dbd37c, 0x1dbd38c, 0x1dbd3a4, 0x1dbd3d4, 0x1dbd400, 0x1dbd428, 0x1dbd440, 0x1dbd468,
                       0x1dbd480, 0x1dbd4a8, 0x1dbd4c0, 0x1dbd4e8, 0x1dbd518, 0x1dbd524, 0x1dbd544, 0x1dbd594,
                       0x1dbd5a0, 0x1dbd5c0, 0x1dbd5f4, 0x1dbd618, 0x1dbd638, 0x1dbd654, 0x1dbd664, 0x1dbd67c,
                       0x1dbd6b4, 0x1dbd6dc, 0x1dbd6f4, 0x1dbd714, 0x1dbd730, 0x1dbd740, 0x1dbd758, 0x1dbd794,
                       0x1dbd7b8, 0x1dbd7d0, 0x1dbd7f0, 0x1dbd804, 0x1dbd81c, 0x1dbd864, 0x1dbd894, 0x1dbd8ac,
                       0x1dbd8cc, 0x1dbd8e0, 0x1dbd8f8, 0x1dbd934, 0x1dbd958, 0x1dbd970, 0x1dbd988, 0x1dbd9a0,
                       0x1dbd9b4, 0x1dbd9c8, 0x1dbd9dc, 0x1dbd9f0);

    // void OpA_MotionProcess(): scene A's motion. The render info's depth by the kind (0x1DE1B00: 18.0, 16.0,
    // 10.0 or 6.0); at kinds 14..18 and 44 (the latter once the cloud is up: world.h: titleCloudUp, below kind 56
    // of the dancer's frame for 18) the camera's reference shaken by rand % n / 10 (world.h: opAShake: 3, 10, 15
    // or 5); the object animations played; six characters' pending motions switched in (as scene C's, the speed
    // of 1.0 restarting a changed motion from its start frame); the motions loaded (0x1DE1C68); eight
    // characters on (0x1DE1B30, 0x1DE1B40) stood at their named parts (0x1DD66A0) of the dancer's model and turned
    // by atan2 (6: + 0.0 through double; 5 limited to -pi..pi); the third at kind 36 lifted (world.h: opALift:
    // 1.5 between frames 345 and 350, then down by gp - 0x7F80 to 0); then the dancers moved and the 23
    // characters' pending loads (0x1DE1B58) made.
    DC_OVERLAY_ROUTINE(title, 0x1db6bf0, "OpA_MotionProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kCamera = 0x1e095e0, kRand = 0x1046f8, kAtan2 = 0x11dd40,
                           kRotation = 0x139150, kPosition = 0x138fb0, kCharas = 0x1defee0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // MGSetRenderInfo(the far clip, depth, 65535): depthFirst as the original orders the loads.
        const auto renderInfo = [&](uint32_t depth, bool depthFirst, uint32_t ret) {
            if (depthFirst)
            {
                r[2].ud[0] = depth;
                f[13] = depth;
            }
            r[2].ud[0] = 0xffff;
            f[0] = 0xffff;
            f[14] = bozo::ps2f::fromInt(f[0]);
            if (!depthFirst)
            {
                r[2].ud[0] = depth;
                f[13] = depth;
            }
            r[1].ud[0] = 0x1c70000;
            f[12] = mgRenderInfo(call.ram).projScaleX;
            return call.callGuest(8, 0x12d6e0, ret);
        };
        // The reference's coordinate at += rand (r[2]) % the shake / 10.0; a zero shake breaks (break 7) at pc.
        const auto shake = [&](uint32_t at, uint32_t pc) {
            r[3].ud[0] = sx(w.opAShake);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = pc;
                bozo_break(call.ram, call.ctx, call.rt, 7);
            }
            r[2].ud[0] = call.ctx->hi;
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x41200000;
            f[0] = 0x41200000; // 10.0f
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[0] = local(at);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            local(at) = f[0];
        };
        // r[4] = the character r[16] (0x1DEFEE0 + 0x11B0 each), r[3] its offset.
        const auto chara = [&] {
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(kCharas);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        // r[reg] = 52 x r[i] through r[tmp] (as the original's shifts and adds).
        const auto times52 = [&](int tmp, int i, int reg) {
            r[tmp].ud[0] = sx(r[i].uw[0] << 1);
            r[tmp].ud[0] = sx(r[tmp].uw[0] + r[i].uw[0]);
            r[tmp].ud[0] = sx(r[tmp].uw[0] << 2);
            r[tmp].ud[0] = sx(r[tmp].uw[0] + r[i].uw[0]);
            r[reg].ud[0] = sx(r[tmp].uw[0] << 2);
        };
        // The motion's (r[5] its 0x11B0 offset) blend from -1.0, its frame (+ 0xB44) at.
        const auto blend = [&](uint32_t frame) {
            r[4].ud[0] = 0x1df0000;
            word(call, 0x1df0b44 + r[5].uw[0]) = frame;
            r[6].ud[0] = 0xffffffffbf800000ull;
            r[4].ud[0] = 0x1df0000;
            r[4].ud[0] = sx(0x1df0b40 + r[5].uw[0]);
            word(call, r[4].uw[0]) = r[6].uw[0];
        };
        uint32_t ret = 0;
        switch (call.from)
        {
        case 0x1db6cb0: goto d70;
        case 0x1db6ce0: goto d70;
        case 0x1db6d10: goto d70;
        case 0x1db6d40: goto d70;
        case 0x1db6d70: goto d70;
        case 0x1db6e78: goto refGot;
        case 0x1db6e80: goto rand1;
        case 0x1db6ec8: goto rand2;
        case 0x1db6f10: goto rand3;
        case 0x1db6f64: goto f64;
        case 0x1db6f70: goto f70;
        case 0x1db6f90: goto f90;
        case 0x1db6fb0: goto fb0;
        case 0x1db71e0: goto e1e0;
        case 0x1db71f0: goto copy;
        case 0x1db7228: goto e228;
        case 0x1db729c: goto e29c;
        case 0x1db72b4: goto e2b4;
        case 0x1db72d0: goto e2d0;
        case 0x1db72dc: goto e2dc;
        case 0x1db72ec: goto e2ec;
        case 0x1db72f8: goto e2f8;
        case 0x1db7324: goto e408;
        case 0x1db7350: goto e350;
        case 0x1db739c: goto e39c;
        case 0x1db73c4: goto e408;
        case 0x1db73dc: goto e3dc;
        case 0x1db7408: goto e408;
        case 0x1db7504: goto e534;
        case 0x1db7534: goto e534;
        case 0x1db755c: goto e55c;
        case 0x1db7568: goto e568;
        case 0x1db75a4: goto e5a4;
        default: break;
        }
        call.open(0xf0, saves);
        local(0) = f[20];
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).step);
        for (const uint32_t k : {0x30u, 0x2au, 0x29u, 0x28u})
        {
            r[2].ud[0] = k;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (renderInfo(0x41900000, false, 0x1db6d40)) // 18.0f
                    return;
                goto d70;
            }
        }
        r[2].ud[0] = 0x27;
        if (r[3].ud[0] == r[2].ud[0] || r[3].ud[0] == 0)
        {
            if (renderInfo(0x41800000, true, 0x1db6d10)) // 16.0f
                return;
        }
        else
        {
            r[2].ud[0] = 0x25;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (renderInfo(0x41200000, true, 0x1db6ce0)) // 10.0f
                    return;
                goto d70;
            }
            for (const uint32_t k : {0xfu, 3u, 2u})
            {
                r[2].ud[0] = k;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    if (renderInfo(0x41200000, false, 0x1db6cb0))
                        return;
                    goto d70;
                }
            }
            if (renderInfo(0x40c00000, true, 0x1db6d70)) // 6.0f
                return;
        }
    d70:
        r[5] = {};
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).step);
        r[3].ud[0] = 0x2c;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleCloudUp)));
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = 1;
                r[3].ud[0] = 5;
                w.opAShake = 5;
            }
        }
        else
        {
            r[3].ud[0] = 0x12;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[4].ud[0] = sx(world().opDancerScene);
                r[3].ud[0] = 0x11b0;
                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                r[3].ud[0] = 0x1e10000;
                f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, 0x1e09bc0 + r[4].uw[0]);
                r[3].ud[0] = 0x42600000;
                f[0] = 0x42600000; // 56.0f
                const bool lt = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(lt);
                if (lt)
                {
                    r[5].ud[0] = 1;
                    r[3].ud[0] = 0xf;
                    w.opAShake = 0xf;
                }
                goto e5c;
            }
            for (const uint32_t k : {0x11u, 0x10u, 0xeu})
            {
                r[3].ud[0] = k;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[5].ud[0] = 1;
                    r[3].ud[0] = 0xa;
                    w.opAShake = 0xa;
                    goto e5c;
                }
            }
            r[3].ud[0] = 0xf;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = 1;
                r[3].ud[0] = 3;
                w.opAShake = 3;
            }
        }
    e5c:
        if (r[5].ud[0] != 0)
        {
            r[2].ud[0] = 0x1e10000;
            r[4].ud[0] = sx(kCamera);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1246a0, 0x1db6e78)) // CCamera::GetRef
                return;
        refGot:
            if (call.callGuest(8, kRand, 0x1db6e80))
                return;
        rand1:
            shake(0x40, 0x1db6e90);
            if (call.callGuest(8, kRand, 0x1db6ec8))
                return;
        rand2:
            shake(0x44, 0x1db6ed8);
            if (call.callGuest(8, kRand, 0x1db6f10))
                return;
        rand3:
            shake(0x48, 0x1db6f20);
            r[2].ud[0] = 0x1e10000;
            r[4].ud[0] = sx(kCamera);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x124310, 0x1db6f64)) // CCamera::SetRef
                return;
        }
    f64:
        r[16] = {};
        goto f94;
        for (;;)
        {
        f70:
            r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1c520);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1661e0, 0x1db6f90)) // ObjAnimePlay
                return;
        f90:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        f94:
            r[3].ud[0] = sd(r[16].ud[0]) < sd(sx(world().opObjAnimeCount)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db6f70))
                return;
        }
        r[3] = {};
        goto e1bc;
        for (;;)
        {
        fb0:
            times52(4, 3, 4);
            r[5].ud[0] = 0x1de0000;
            r[5].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, 0x1de1b30 + r[4].uw[0]);
            if (r[5].ud[0] != 0)
            {
                r[5].ud[0] = 0x1de0000;
                r[5].ud[0] = sx(0x1de1b38 + r[4].uw[0]);
                r[9].ud[0] = sx(DC_MEMBER(CScriptActor, nextMotion, call.ram, r[5].uw[0]));
                r[6].ud[0] = sx(0xffffffff);
                if (r[9].ud[0] != r[6].ud[0])
                {
                    r[6].ud[0] = 0x11b0;
                    r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[6].uw[0]);
                    r[6].ud[0] = 0x1df0000;
                    r[7].ud[0] = sx(DC_MEMBER(CCharacter, keyData, call.ram, 0x1df0224 + r[8].uw[0]));
                    r[6].ud[0] = 0x1de0000;
                    r[10].ud[0] = sx(0x1de1b34u + r[4].uw[0]);
                    f[1] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, endFrame, call.ram, ((DC_MEMBER(CScriptActor, motion, call.ram, r[10].uw[0]) << 4) + r[7].uw[0]) + 4) - 1);
                    r[6].ud[0] = 0x1df0000;
                    r[6].ud[0] = sx(0x1df01d0 + r[8].uw[0]);
                    f[0] = DC_MEMBER(CCharacter, motionFrame, call.ram, r[6].uw[0]);
                    const bool le = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(le);
                    r[6].ud[0] = 1;
                    if (le)
                        r[6] = {};
                    if (r[6].ud[0] != 0)
                    {
                        word(call, r[10].uw[0]) = r[9].uw[0];
                        r[6].ud[0] = sx(0xffffffff);
                        word(call, r[5].uw[0]) = 0xffffffff;
                    }
                }
                r[5].ud[0] = 0x1de0000;
                f[1] = DC_MEMBER(CScriptActor, motionSpeed, call.ram, 0x1de1b60 + r[4].uw[0]);
                r[5].ud[0] = 0x11b0;
                r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
                r[6].ud[0] = 0x1df0000;
                DC_MEMBER(CCharacter, motionSpeed, call.ram, 0x1df01d8 + r[5].uw[0]) = f[1];
                r[6].ud[0] = 0x3f800000;
                f[0] = 0x3f800000; // 1.0f
                {
                    const bool eq = bozo::ps2f::eq(f[0], f[1]);
                    call.leaveCondition(eq);
                    r[6].ud[0] = 0x1de0000;
                    r[6].ud[0] = sx(0x1de1b34);
                    r[4].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
                    if (!eq)
                    {
                        r[6].ud[0] = sx(word(call, r[4].uw[0]));
                        r[4].ud[0] = 0x1df0000;
                        r[4].ud[0] = sx(0x1df0b48 + r[5].uw[0]);
                        DC_MEMBER(CCharacter, motionNo, call.ram, r[4].uw[0]) = r[6].uw[0];
                        blend(0);
                        goto e1b8;
                    }
                }
                r[7].ud[0] = sx(word(call, r[4].uw[0]));
                r[4].ud[0] = 0x1df0000;
                r[8].ud[0] = sx(0x1df0b48u + r[5].uw[0]);
                r[4].ud[0] = sx(DC_MEMBER(CCharacter, motionNo, call.ram, r[8].uw[0]));
                if (r[7].ud[0] == r[4].ud[0])
                {
                    DC_MEMBER(CCharacter, motionNo, call.ram, r[8].uw[0]) = r[7].uw[0];
                    blend(0);
                    goto e1b8;
                }
                r[4].ud[0] = 0x1df0000;
                f[0] = bozo::ps2f::fromInt(word(call, DC_MEMBER(CCharacter, keyData, call.ram, 0x1df0224 + r[5].uw[0]) + (r[7].uw[0] << 4)));
                r[4].ud[0] = 0x1df0000;
                r[4].ud[0] = sx(0x1df01d0 + r[5].uw[0]);
                DC_MEMBER(CCharacter, motionFrame, call.ram, r[4].uw[0]) = f[0];
                DC_MEMBER(CCharacter, motionNo, call.ram, r[8].uw[0]) = r[7].uw[0];
                r[6].ud[0] = 4;
                blend(4);
            }
        e1b8:
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        e1bc:
            r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[4].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db6fb0))
                return;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).actors[6].on;
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1db90e0, 0x1db71e0)) // LoadMotionData
                return;
        }
    e1e0:
        r[3].ud[0] = 0x1dd0000;
        r[6].ud[0] = sx(0x1dd66a0);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[4].ud[0] = 5;
    copy:
        lq(call.ram, r[6].uw[0], &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[4].ud[0] = sx(r[4].uw[0] - 1);
        sq(call.ram, r[5].uw[0], &r[3]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db71f0))
                return;
            goto copy;
        }
        r[4].ud[0] = *Ptr<uint64_t>{call.ram, r[6].uw[0]};
        f[3] = word(call, r[6].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[5].uw[0]} = r[4].ud[0];
        word(call, r[5].uw[0] + 8) = f[3];
        r[16] = {};
        goto e538;
        for (;;)
        {
        e228:
            times52(3, 16, 4);
            r[3].ud[0] = 0x1de0000;
            r[3].ud[0] = DC_MEMBER(CScriptActor, on, call.ram, 0x1de1b30 + r[4].uw[0]);
            if (r[3].ud[0] == 0)
                goto e534;
            r[3].ud[0] = 0x1de0000;
            r[3].ud[0] = DC_MEMBER(CScriptActor, onDancer, call.ram, 0x1de1b40 + r[4].uw[0]);
            if (r[3].ud[0] == 0)
                goto e534;
            r[3].ud[0] = sx(world().opDancerScene);
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1e10000;
            r[3].ud[0] = sx(0x1e0998cu + r[3].uw[0]);
            r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
            r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[3].uw[0]));
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
            if (call.callGuest(8, 0x128700, 0x1db729c)) // CFrame::SearchFrame
                return;
        e29c:
            r[4] = r[2];
            if (r[4].ud[0] == 0)
                goto e534;
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x1281b0, 0x1db72b4)) // CFrame::GetLWMatrix
                return;
        e2b4:
            r[2].ud[0] = 6;
            if (r[16].ud[0] == r[2].ud[0])
            {
                f[12] = local(0xd0);
                f[13] = local(0xd8);
                if (call.callGuest(8, kAtan2, 0x1db72d0))
                    return;
            e2d0:
                f[12] = f[0];
                if (call.callGuest(8, 0x111240, 0x1db72dc)) // fptodp
                    return;
            e2dc:
                r[4].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7fe8)};
                r[5] = r[2];
                if (call.callGuest(8, 0x10fdb8, 0x1db72ec)) // dpadd
                    return;
            e2ec:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x1db72f8)) // dptofp
                    return;
            e2f8:
                chara();
                f[12] = 0;
                f[14] = f[12];
                f[13] = f[0];
                if (call.callGuest(8, kRotation, 0x1db7324)) // CCharacter::SetRotation
                    return;
            }
            else
            {
                r[2].ud[0] = 5;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    f[0] = local(0xd4);
                    f[12] = f[0] ^ 0x80000000u;
                    r[17].ud[0] = sx(call.sp() + 0xd8);
                    f[13] = word(call, r[17].uw[0]);
                    if (call.callGuest(8, kAtan2, 0x1db7350))
                        return;
                e350:
                    f[20] = f[0];
                    f[0] = gpWord(call, -0x7c48);
                    {
                        const bool le = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(le);
                        if (!le)
                        {
                            f[0] = gpWord(call, -0x7c44);
                            f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                        }
                    }
                    f[0] = gpWord(call, -0x7c40);
                    {
                        const bool lt = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(lt);
                        if (lt)
                        {
                            f[0] = gpWord(call, -0x7c3c);
                            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                        }
                    }
                    f[12] = local(0xd0);
                    f[13] = word(call, r[17].uw[0]);
                    if (call.callGuest(8, kAtan2, 0x1db739c))
                        return;
                e39c:
                    chara();
                    f[14] = 0;
                    f[12] = f[20];
                    f[13] = f[0];
                    ret = 0x1db73c4;
                }
                else
                {
                    f[12] = local(0xd0);
                    f[13] = local(0xd8);
                    if (call.callGuest(8, kAtan2, 0x1db73dc))
                        return;
                e3dc:
                    chara();
                    f[12] = 0;
                    f[14] = f[12];
                    f[13] = f[0];
                    ret = 0x1db7408;
                }
                if (call.callGuest(8, kRotation, ret))
                    return;
            }
        e408:
            r[2].ud[0] = 2;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1de0000;
                r[3].ud[0] = sx(opScript(call.ram).step);
                r[2].ud[0] = 0x24;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x11b0;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1df0000;
                    f[1] = DC_MEMBER(CCharacter, motionFrame, call.ram, 0x1df01d0 + r[3].uw[0]);
                    r[2].ud[0] = 0x159;
                    f[0] = bozo::ps2f::fromInt(0x159u);
                    {
                        const bool le = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(le);
                        if (!le)
                        {
                            r[2].ud[0] = 0x43af0000;
                            f[0] = 0x43af0000; // 350.0f
                            const bool lt = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(lt);
                            if (lt)
                            {
                                r[2].ud[0] = 0x3fc00000;
                                w.opALift = 0x3fc00000; // 1.5f
                                goto e4dc;
                            }
                        }
                    }
                    r[2].ud[0] = 0x43af0000;
                    f[0] = 0x43af0000;
                    {
                        const bool lt = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(lt);
                        if (lt)
                        {
                            w.opALift = 0;
                            goto e4dc;
                        }
                    }
                    f[1] = w.opALift;
                    f[0] = 0;
                    {
                        const bool le = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(le);
                        if (!le)
                        {
                            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f80));
                            w.opALift = f[0];
                        }
                    }
                e4dc:
                    f[12] = local(0xe0);
                    f[1] = local(0xe4);
                    f[0] = w.opALift;
                    f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                    f[14] = local(0xe8);
                    r[2].ud[0] = 0x1df0000;
                    r[2].ud[0] = sx(kCharas);
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    if (call.callGuest(8, kPosition, 0x1db7504)) // CCharacter::SetPosition
                        return;
                    goto e534;
                }
            }
            f[12] = local(0xe0);
            f[13] = local(0xe4);
            f[14] = local(0xe8);
            chara();
            if (call.callGuest(8, kPosition, 0x1db7534))
                return;
        e534:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        e538:
            r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db7228))
                return;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).actors[6].on;
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1db75d0, 0x1db755c)) // MoveDancers
                return;
        }
    e55c:
        r[16] = {};
        goto e5a8;
        for (;;)
        {
        e568:
            times52(3, 16, 4);
            r[3].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(DC_MEMBER(CScriptActor, loadPack, call.ram, 0x1de1b58 + r[4].uw[0]));
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[5] = r[16];
                if (call.callGuest(8, 0x1db8f00, 0x1db75a4)) // LoadCharaData
                    return;
            }
        e5a4:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        e5a8:
            r[3].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db7568))
                return;
        }
        f[20] = local(0);
        call.close(0xf0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db6bf0, 0x1db6cb0, 0x1db6ce0, 0x1db6d10, 0x1db6d40, 0x1db6d70, 0x1db6e78, 0x1db6e80,
                       0x1db6ec8, 0x1db6f10, 0x1db6f64, 0x1db6f70, 0x1db6f90, 0x1db6fb0, 0x1db71e0, 0x1db71f0,
                       0x1db7228, 0x1db729c, 0x1db72b4, 0x1db72d0, 0x1db72dc, 0x1db72ec, 0x1db72f8, 0x1db7324,
                       0x1db7350, 0x1db739c, 0x1db73c4, 0x1db73dc, 0x1db7408, 0x1db7504, 0x1db7534, 0x1db755c,
                       0x1db7568, 0x1db75a4);

    // void OpC_InitProcess5(): scene C's fifth set-up, once the background read is done: texture blocks 13, 17
    // and 0 dropped and the buffer cleaned; the textures (0x1DD7E70's table, then four files of block 17, two of 3
    // and one of 14) loaded from the pack (readBuffer); the map (MapLoad2); six cloth characters (0x1DFC170,
    // 0x1DF9E10, 0x1DFE4D0, 0x1E03D40, 0x1DF1090, 0x1DF33F0) loaded, framed and clothed (10.0 / 5.0, 0.5 / 1.0),
    // the first's wind 0x1E2AC90; the object animations (0x1E2AB70, 0x1E2AC00, five at 0x1E2ACF0, 0x1E2B170) set
    // up with their names and frames; the effect buffer allocated (0x3200 bytes: world.h: opCEffectBuffer) for
    // the effect group (gp - 0x6618, 50) and cleared; 0x1DE1B20 cleared.
    DC_OVERLAY_ROUTINE(title, 0x1dbdcf0, "OpC_InitProcess5__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                     {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kPackFile = 0x13f720, kLoadBlock = 0x133f20, kSetAttr = 0x128b50,
                           kInit = 0x165c90, kStrcpy = 0x105568, kInitAnime = 0x165d00, kAnimes = 0x1e2acf0;
        const auto hi = [](uint32_t a) -> uint64_t { return (a + 0x8000) & 0xffff0000u; };
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto drop = [&](uint32_t block, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = block;
            return call.callGuest(8, 0x133700, ret); // CTextureManager::DeleteTextureBlock
        };
        const auto pack = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kPackFile, ret); // GetPackFile
        };
        const auto loadBlock = [&](uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[6].ud[0] = sx(call.sp() + 0x70);
            return call.callGuest(8, kLoadBlock, ret); // CTextureManager::LoadTextureBlock
        };
        const auto chara = [&](uint32_t c, uint32_t name, uint32_t alloc, uint32_t ret) {
            r[2].ud[0] = hi(c);
            r[4].ud[0] = sx(c);
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[6].ud[0] = sx(name);
            r[2].ud[0] = 0x1df0000;
            r[7].ud[0] = sx(alloc);
            r[8] = {};
            return call.callGuest(8, 0x1397f0, ret); // CCharacter::LoadPackData
        };
        const auto attr = [&](uint32_t at, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + at);
            return call.callGuest(8, 0x127d40, ret); // CFrameAttr::CFrameAttr
        };
        const auto setAttr = [&](uint32_t frame, uint32_t at, uint32_t ret) {
            *Ptr<uint8_t>{call.ram, call.sp() + at + 8} = 0;
            r[1].ud[0] = hi(frame);
            r[4].ud[0] = sx(word(call, frame));
            r[5].ud[0] = sx(call.sp() + at);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            return call.callGuest(8, kSetAttr, ret); // CFrame::SetAttr
        };
        const auto cloth = [&](uint32_t base, uint32_t a, uint32_t b) {
            r[2].ud[0] = a;
            r[1].ud[0] = hi(base);
            word(call, base) = a;
            r[2].ud[0] = b;
            r[1].ud[0] = hi(base);
            word(call, base + 8) = b;
            r[1].ud[0] = hi(base);
            word(call, base + 0x14) = 0;
            r[1].ud[0] = hi(base);
            word(call, base + 0x18) = 0;
        };
        // A run of zero (or v) words in the animations' area (0x1E30000 - ...).
        const auto put = [&](uint32_t a, uint32_t v) {
            r[1].ud[0] = 0x1e30000;
            word(call, a) = v;
        };
        const auto initialize = [&](uint32_t seq, uint32_t ret) {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(seq);
            return call.callGuest(8, kInit, ret); // OBJ_ANIME_SEQ::Initialize
        };
        const auto name = [&](uint32_t seq, uint32_t text, uint32_t ret) {
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(seq);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(text);
            return call.callGuest(8, kStrcpy, ret); // strcpy
        };
        const auto initAnime = [&](uint32_t seq, uint32_t ret) {
            r[2].ud[0] = 0x1e30000;
            r[5].ud[0] = sx(seq);
            return call.callGuest(8, kInitAnime, ret); // InitObjAnime
        };
        // The loop's animation r[16] (0x1E2ACF0 + 144 each, r[17] its offset): word at (its + off) = v.
        const auto seqWord = [&](uint32_t off, uint32_t v) {
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(kAnimes + off);
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            word(call, r[2].uw[0]) = v;
        };
        switch (call.from)
        {
        case 0x1dbdd10: goto sync;
        case 0x1dbdd18: goto synced;
        case 0x1dbdd34: goto dd34;
        case 0x1dbdd48: goto dd48;
        case 0x1dbdd5c: goto dd5c;
        case 0x1dbdd6c: goto dd6c;
        case 0x1dbdd7c: goto copy;
        case 0x1dbddb8: goto ddb8;
        case 0x1dbddf0: goto ddf0;
        case 0x1dbde08: goto de08;
        case 0x1dbde38: goto de38;
        case 0x1dbde60: goto de60;
        case 0x1dbde88: goto de88;
        case 0x1dbdeb0: goto deb0;
        case 0x1dbdec0: goto dec0;
        case 0x1dbdee8: goto dee8;
        case 0x1dbdef4: goto def4;
        case 0x1dbdf14: goto df14;
        case 0x1dbdf64: goto df64;
        case 0x1dbdf8c: goto df8c;
        case 0x1dbdfb4: goto dfb4;
        case 0x1dbdfdc: goto dfdc;
        case 0x1dbdfe8: goto dfe8;
        case 0x1dbe008: goto e008;
        case 0x1dbe048: goto e048;
        case 0x1dbe070: goto e070;
        case 0x1dbe098: goto e098;
        case 0x1dbe0a4: goto e0a4;
        case 0x1dbe0c4: goto e0c4;
        case 0x1dbe114: goto e114;
        case 0x1dbe120: goto e120;
        case 0x1dbe140: goto e140;
        case 0x1dbe190: goto e190;
        case 0x1dbe19c: goto e19c;
        case 0x1dbe1bc: goto e1bc;
        case 0x1dbe20c: goto e20c;
        case 0x1dbe218: goto e218;
        case 0x1dbe238: goto e238;
        case 0x1dbe270: goto e270;
        case 0x1dbe2e4: goto e2e4;
        case 0x1dbe2f8: goto e2f8;
        case 0x1dbe308: goto e308;
        case 0x1dbe384: goto e384;
        case 0x1dbe398: goto e398;
        case 0x1dbe3a4: goto e3a4;
        case 0x1dbe3c8: goto e3c8;
        case 0x1dbe46c: goto e46c;
        case 0x1dbe48c: goto e48c;
        case 0x1dbe4ac: goto e4ac;
        case 0x1dbe51c: goto e51c;
        case 0x1dbe534: goto e534;
        case 0x1dbe548: goto e548;
        case 0x1dbe560: goto e560;
        case 0x1dbe56c: goto e56c;
        default: break;
        }
        call.open(0x370, saves);
    sync:
        if (call.callGuest(8, 0x13ee30, 0x1dbdd18)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbdd10))
                return;
            goto sync;
        }
        if (drop(0xd, 0x1dbdd34))
            return;
    dd34:
        if (drop(0x11, 0x1dbdd48))
            return;
    dd48:
        if (drop(0, 0x1dbdd5c))
            return;
    dd5c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x1337f0, 0x1dbdd6c)) // CTextureManager::CleanUpBuffer
            return;
    dd6c:
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = sx(0x1dd7e70);
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[3].ud[0] = 0xb;
    copy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbdd7c))
                return;
            goto copy;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        if (pack(0x1dded08, 0x1dbddb8))
            return;
    ddb8:
        r[16].ud[0] = sx(call.sp() + 0x7c);
        DC_MEMBER(OpCInitProcess5Frame, textures[1].name, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[17].ud[0] = sx(call.sp() + 0x80);
        DC_MEMBER(OpCInitProcess5Frame, textures[1].slot, call.ram, r[17].uw[0]) = 0;
        r[18].ud[0] = sx(call.sp() + 0x84);
        DC_MEMBER(OpCInitProcess5Frame, textures[1].value, call.ram, r[18].uw[0]) = 0;
        r[19].ud[0] = sx(call.sp() + 0x88);
        DC_MEMBER(OpCInitProcess5Frame, textures[2].name, call.ram, r[19].uw[0]) = 0;
        r[5] = {};
        if (loadBlock(0x1dbddf0))
            return;
    ddf0:
        if (pack(0x1ddf108, 0x1dbde08))
            return;
    de08:
        local(0x70) = r[2].uw[0];
        r[2].ud[0] = 0x11;
        r[20].ud[0] = sx(call.sp() + 0x74);
        DC_MEMBER(OpCInitProcess5Frame, textures[0].slot, call.ram, r[20].uw[0]) = 0x11;
        r[21].ud[0] = sx(call.sp() + 0x78);
        DC_MEMBER(OpCInitProcess5Frame, textures[0].value, call.ram, r[21].uw[0]) = 0;
        if (pack(0x1ddf068, 0x1dbde38))
            return;
    de38:
        DC_MEMBER(OpCInitProcess5Frame, textures[1].name, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x11;
        DC_MEMBER(OpCInitProcess5Frame, textures[1].slot, call.ram, r[17].uw[0]) = 0x11;
        DC_MEMBER(OpCInitProcess5Frame, textures[1].value, call.ram, r[18].uw[0]) = 0;
        if (pack(0x1ddf0e8, 0x1dbde60))
            return;
    de60:
        DC_MEMBER(OpCInitProcess5Frame, textures[2].name, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x11;
        local(0x8c) = 0x11;
        local(0x90) = 0;
        if (pack(0x1ddf0f8, 0x1dbde88))
            return;
    de88:
        local(0x94) = r[2].uw[0];
        r[5].ud[0] = 0x11;
        local(0x98) = 0x11;
        local(0x9c) = 0;
        local(0xa0) = 0;
        if (loadBlock(0x1dbdeb0))
            return;
    deb0:
        r[1].ud[0] = 0x1df0000;
        opCharaDataBuffer(call.ram, 6).used = 0;
        if (call.callGuest(8, 0x1dbec60, 0x1dbdec0)) // MapLoad2
            return;
    dec0:
        if (chara(0x1dfc170, 0x1ddeee8, 0x1defe00, 0x1dbdee8))
            return;
    dee8:
        if (attr(0x130, 0x1dbdef4))
            return;
    def4:
        if (setAttr(0x1dfc22c, 0x130, 0x1dbdf14))
            return;
    df14:
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).motionFrame = 0x41200000; // 10.0f
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).lastMotion = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = sx(0x1e2ac90);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).clothWind = 0x1e2ac90; // its wind
        if (pack(0x1ddf118, 0x1dbdf64))
            return;
    df64:
        local(0x70) = r[2].uw[0];
        r[2].ud[0] = 3;
        DC_MEMBER(OpCInitProcess5Frame, textures[0].slot, call.ram, r[20].uw[0]) = 3;
        DC_MEMBER(OpCInitProcess5Frame, textures[0].value, call.ram, r[21].uw[0]) = 0;
        if (pack(0x1ddf128, 0x1dbdf8c))
            return;
    df8c:
        DC_MEMBER(OpCInitProcess5Frame, textures[1].name, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[5].ud[0] = 3;
        DC_MEMBER(OpCInitProcess5Frame, textures[1].slot, call.ram, r[17].uw[0]) = 3;
        DC_MEMBER(OpCInitProcess5Frame, textures[1].value, call.ram, r[18].uw[0]) = 0;
        DC_MEMBER(OpCInitProcess5Frame, textures[2].name, call.ram, r[19].uw[0]) = 0;
        if (loadBlock(0x1dbdfb4))
            return;
    dfb4:
        if (chara(0x1df9e10, 0x1ddf138, 0x1defe60, 0x1dbdfdc))
            return;
    dfdc:
        if (attr(0x190, 0x1dbdfe8))
            return;
    dfe8:
        if (setAttr(0x1df9ecc, 0x190, 0x1dbe008))
            return;
    e008:
        cloth(0x1dfa100, 0x40a00000, 0x3f800000); // 5.0f, 1.0f
        if (pack(0x1ddee88, 0x1dbe048))
            return;
    e048:
        local(0x70) = r[2].uw[0];
        r[5].ud[0] = 0xe;
        DC_MEMBER(OpCInitProcess5Frame, textures[0].slot, call.ram, r[20].uw[0]) = 0xe;
        DC_MEMBER(OpCInitProcess5Frame, textures[0].value, call.ram, r[21].uw[0]) = 0;
        DC_MEMBER(OpCInitProcess5Frame, textures[1].name, call.ram, r[16].uw[0]) = 0;
        if (loadBlock(0x1dbe070))
            return;
    e070:
        if (chara(0x1dfe4d0, 0x1ddef28, 0x1defe60, 0x1dbe098))
            return;
    e098:
        if (attr(0x1f0, 0x1dbe0a4))
            return;
    e0a4:
        if (setAttr(0x1dfe58c, 0x1f0, 0x1dbe0c4))
            return;
    e0c4:
        cloth(0x1dfe7c0, 0x40a00000, 0x3f800000);
        if (chara(0x1e03d40, 0x1ddef08, 0x1defe60, 0x1dbe114))
            return;
    e114:
        if (attr(0x250, 0x1dbe120))
            return;
    e120:
        if (setAttr(0x1e03dfc, 0x250, 0x1dbe140))
            return;
    e140:
        cloth(0x1e04030, 0x41200000, 0x3f000000); // 10.0f, 0.5f
        if (chara(0x1df1090, 0x1ddf078, 0x1defe60, 0x1dbe190))
            return;
    e190:
        if (attr(0x2b0, 0x1dbe19c))
            return;
    e19c:
        if (setAttr(0x1df114c, 0x2b0, 0x1dbe1bc))
            return;
    e1bc:
        cloth(0x1df1380, 0x41200000, 0x3f000000);
        if (chara(0x1df33f0, 0x1ddf088, 0x1defe60, 0x1dbe20c))
            return;
    e20c:
        if (attr(0x310, 0x1dbe218))
            return;
    e218:
        if (setAttr(0x1df34ac, 0x310, 0x1dbe238))
            return;
    e238:
        cloth(0x1df36e0, 0x41200000, 0x3f000000);
        if (initialize(0x1e2ab70, 0x1dbe270))
            return;
    e270:
        for (const uint32_t a : {0x1e2ab80u, 0x1e2ab84u, 0x1e2ab98u, 0x1e2ab94u, 0x1e2ab90u, 0x1e2aba8u, 0x1e2aba4u,
                                 0x1e2aba0u, 0x1e2abb4u, 0x1e2abb0u})
            put(a, 0);
        r[2].ud[0] = 0xffffffffbf000000ull;
        put(0x1e2abb8, 0xbf000000); // -0.5f
        if (name(0x1e2ab70, 0x1ddef50, 0x1dbe2e4))
            return;
    e2e4:
        r[4].ud[0] = sx(world().opMapModels[0]);
        if (initAnime(0x1e2ab70, 0x1dbe2f8))
            return;
    e2f8:
        if (initialize(0x1e2ac00, 0x1dbe308))
            return;
    e308:
        put(0x1e2ac10, 0);
        r[2].ud[0] = 3;
        put(0x1e2ac14, 3);
        for (const uint32_t a : {0x1e2ac28u, 0x1e2ac24u, 0x1e2ac20u, 0x1e2ac30u, 0x1e2ac34u})
            put(a, 0);
        r[2].ud[0] = 0xffffffffc2b40000ull;
        put(0x1e2ac38, 0xc2b40000); // -90.0f
        put(0x1e2ac40, 0);
        put(0x1e2ac44, 0);
        f[0] = gpWord(call, -0x7c5c);
        put(0x1e2ac48, f[0]);
        if (name(0x1e2ac00, 0x1ddf148, 0x1dbe384))
            return;
    e384:
        r[4].ud[0] = sx(world().opMapModels[1]);
        if (initAnime(0x1e2ac00, 0x1dbe398))
            return;
    e398:
        r[16] = {};
        goto e490;
        for (;;)
        {
        e3a4:
            r[17].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(kAnimes);
            r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4] = r[18];
            if (call.callGuest(8, kInit, 0x1dbe3c8))
                return;
        e3c8:
            r[3].ud[0] = 3;
            seqWord(0x10, 3);
            r[3].ud[0] = 4;
            seqWord(0x14, 4);
            r[3].ud[0] = 0x42a00000;
            for (const uint32_t off : {0x28u, 0x24u, 0x20u})
                seqWord(off, 0x42a00000); // 80.0f
            r[3].ud[0] = 0x43000000;
            for (const uint32_t off : {0x38u, 0x34u, 0x30u})
                seqWord(off, 0x43000000); // 128.0f
            r[4] = r[18];
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(0x1ddef58);
            if (call.callGuest(8, kStrcpy, 0x1dbe46c))
                return;
        e46c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2acc0u + r[3].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(TaimatsuFrames, frames, call.ram, r[2].uw[0]));
            r[5] = r[18];
            if (call.callGuest(8, kInitAnime, 0x1dbe48c))
                return;
        e48c:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        e490:
            r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbe3a4))
                return;
        }
        if (initialize(0x1e2b170, 0x1dbe4ac))
            return;
    e4ac:
        r[2].ud[0] = 3;
        put(0x1e2b180, 3);
        r[2].ud[0] = 4;
        put(0x1e2b184, 4);
        r[2].ud[0] = 0x42dc0000;
        put(0x1e2b190, 0x42dc0000); // 110.0f
        r[2].ud[0] = 0x42f00000;
        put(0x1e2b198, 0x42f00000); // 120.0f
        put(0x1e2b194, 0x42f00000);
        r[2].ud[0] = 0x43000000;
        put(0x1e2b1a0, 0x43000000); // 128.0f
        r[2].ud[0] = 0x42fa0000;
        put(0x1e2b1a8, 0x42fa0000); // 125.0f
        put(0x1e2b1a4, 0x42fa0000);
        if (name(0x1e2b170, 0x1ddef60, 0x1dbe51c))
            return;
    e51c:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(taimatsuFrames(call.ram).frames[8]);
        if (initAnime(0x1e2b170, 0x1dbe534))
            return;
    e534:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1defe00);
        r[5].ud[0] = 0x3200;
        if (call.callGuest(8, 0x1278a0, 0x1dbe548)) // CDataAlloc2_1::Alloc
            return;
    e548:
        world().opCEffectBuffer = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x6618));
        r[5].ud[0] = sx(world().opCEffectBuffer);
        r[6].ud[0] = 0x32;
        if (call.callGuest(8, 0x164b20, 0x1dbe560)) // CEffectGroup::Initialize
            return;
    e560:
        r[4].ud[0] = sx(call.gpRelative(-0x6618));
        if (call.callGuest(8, 0x164ac0, 0x1dbe56c)) // CEffectGroup::Clear
            return;
    e56c:
        r[1].ud[0] = 0x1de0000;
        opScript(call.ram).initAct = 0;
        call.close(0x370, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbdcf0, 0x1dbdd10, 0x1dbdd18, 0x1dbdd34, 0x1dbdd48, 0x1dbdd5c, 0x1dbdd6c, 0x1dbdd7c,
                       0x1dbddb8, 0x1dbddf0, 0x1dbde08, 0x1dbde38, 0x1dbde60, 0x1dbde88, 0x1dbdeb0, 0x1dbdec0,
                       0x1dbdee8, 0x1dbdef4, 0x1dbdf14, 0x1dbdf64, 0x1dbdf8c, 0x1dbdfb4, 0x1dbdfdc, 0x1dbdfe8,
                       0x1dbe008, 0x1dbe048, 0x1dbe070, 0x1dbe098, 0x1dbe0a4, 0x1dbe0c4, 0x1dbe114, 0x1dbe120,
                       0x1dbe140, 0x1dbe190, 0x1dbe19c, 0x1dbe1bc, 0x1dbe20c, 0x1dbe218, 0x1dbe238, 0x1dbe270,
                       0x1dbe2e4, 0x1dbe2f8, 0x1dbe308, 0x1dbe384, 0x1dbe398, 0x1dbe3a4, 0x1dbe3c8, 0x1dbe46c,
                       0x1dbe48c, 0x1dbe4ac, 0x1dbe51c, 0x1dbe534, 0x1dbe548, 0x1dbe560, 0x1dbe56c);
    DC_OVERLAY_WAITS(title, 0x1dbdcf0);

    // void OpD_InitProcess(): scene D's set-up. The background read waited out (ReadBGSync), the 17 texture blocks
    // deleted and the buffer cleaned; 9 texture entries (0x1DDAD60) with 7 of their files from the pack (readBuffer)
    // loaded together, then two more blocks (1 and 2) of one file each; the sky's model (LoadMDSFile, 0x1DEFEB0's
    // allocator) set into its map object (0x1E1F6B0: two words cleared, no position, no rotation); the ground's model
    // (0x1E2D2B0, its three copies and four words); the scene's script (OPAnalyz) and models; four characters
    // (0x1DF8C60, 0x1DFC170, 0x1E07250, 0x1E2D2E0) loaded from their packs with their frames' attribute 4 and their
    // motion words (60, 75 (two words 1), 1.0, 1.0); the reverbs, the sound file and four volumes set; 11 more
    // texture entries (0x1DDADD0) loaded; 20 ripple words (0x1E2E5D0: -i; 0x1E2E620: 128 - i x gp - 0x7C4C) and
    // 128.0 at 0x1E2E66C; the sky's ambient (world.h: opDAmbient) and 0x1DE1B20 cleared.
    DC_OVERLAY_ROUTINE(title, 0x1dc4180, "OpD_InitProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                     {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kGetPackFile = 0x13f720, kLoadBlock = 0x133f20, kMds = 0x1262b0,
                           kLoadPack = 0x1397f0, kAttrCtor = 0x127d40, kSetAttr = 0x128b50, kReverb = 0x143c50,
                           kSetVol = 0x146960, kSky = 0x1e1f6b0, kAlloc = 0x1defe60;
        constexpr int16_t kSound = -0x72c4, kBlend = -0x7d6c;
        // The pack's first seven files: their names and where their entries' file words are (sp + at).
        static constexpr uint32_t kFiles[7][3] = {{0x1ddfb38, 0x5c, 0x1dc4244}, {0x1ddfb48, 0x68, 0x1dc4264},
                                                  {0x1ddfb58, 0x74, 0x1dc4284}, {0x1ddfb68, 0x80, 0x1dc42a0},
                                                  {0x1ddfb78, 0x8c, 0x1dc42bc}, {0x1ddfb88, 0x98, 0x1dc42d8},
                                                  {0x1ddfb98, 0xa4, 0x1dc42f4}};
        uint32_t n = 0;
        const auto hi = [](uint32_t a) -> uint32_t { return (a + 0x8000) & 0xffff0000u; };
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // GetPackFile(the load buffer, name, 0).
        const auto packFile = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kGetPackFile, ret);
        };
        // CTextureManager::LoadTextureBlock(the textures, block, sp + 0x50).
        const auto block = [&](uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[6].ud[0] = sx(call.sp() + 0x50);
            return call.callGuest(8, kLoadBlock, ret);
        };
        // LoadMDSFile(the file in r2, alloc, 2, 0, 0).
        const auto mds = [&](uint32_t alloc, uint32_t ret) {
            r[4] = r[2];
            r[2].ud[0] = 0x1df0000;
            r[5].ud[0] = sx(alloc);
            r[6].ud[0] = 2;
            r[7] = {};
            r[8] = {};
            return call.callGuest(8, kMds, ret);
        };
        // CCharacter::LoadPackData(chara, the load buffer, name, the allocator).
        const auto pack = [&](uint32_t chara, uint32_t name, uint32_t ret) {
            r[2].ud[0] = sx(hi(chara));
            r[4].ud[0] = sx(chara);
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x1de0000;
            r[6].ud[0] = sx(name);
            r[2].ud[0] = 0x1df0000;
            r[7].ud[0] = sx(kAlloc);
            r[8] = {};
            return call.callGuest(8, kLoadPack, ret);
        };
        // CFrame::SetAttr(the frame at frame, the attribute at sp + at, 1, 4).
        const auto attr = [&](uint32_t frame, uint32_t at, uint32_t ret) {
            r[1].ud[0] = sx(hi(frame));
            r[4].ud[0] = sx(word(call, frame));
            r[5].ud[0] = sx(call.sp() + at);
            r[6].ud[0] = 1;
            r[7].ud[0] = 4;
            return call.callGuest(8, kSetAttr, ret);
        };
        const auto at = [&](uint32_t a) -> uint32_t & {
            r[1].ud[0] = sx(hi(a));
            return word(call, a);
        };
        const auto vcall = [&](uint32_t slot, uint32_t ret) {
            r[25].ud[0] = sx(word(call, word(call, r[4].uw[0] + 0xa0) + slot));
            return call.callGuest(8, r[25].uw[0], ret);
        };
        // CSound::SetVol(the sound, n, 0x100).
        const auto volume = [&](uint32_t which, uint32_t ret) {
            r[4].ud[0] = sx(call.gpRelative(kSound));
            r[5].ud[0] = which;
            r[6].ud[0] = 0x100;
            return call.callGuest(8, kSetVol, ret);
        };
        switch (call.from)
        {
        case 0x1dc4198: goto sync;
        case 0x1dc41a0: goto synced;
        case 0x1dc41b4: goto del;
        case 0x1dc41c8: goto deleted;
        case 0x1dc41e8: goto cleaned;
        case 0x1dc41f8: goto copy;
        case 0x1dc4244: case 0x1dc4264: case 0x1dc4284: case 0x1dc42a0: case 0x1dc42bc: case 0x1dc42d8:
        case 0x1dc42f4:
            while (kFiles[n][2] != call.from)
                ++n;
            goto file;
        case 0x1dc4310: goto loaded0;
        case 0x1dc4328: goto file1;
        case 0x1dc4358: goto file1b;
        case 0x1dc4380: goto loaded1;
        case 0x1dc4398: goto file2;
        case 0x1dc43c0: goto loaded2;
        case 0x1dc43e0: goto skyFile;
        case 0x1dc4400: goto skyModel;
        case 0x1dc4414: goto skyInit;
        case 0x1dc442c: goto skyFrame;
        case 0x1dc4464: goto skyPlaced;
        case 0x1dc448c: goto skyTurned;
        case 0x1dc44a4: goto groundFile;
        case 0x1dc44c4: goto ground;
        case 0x1dc4538: goto analyzed;
        case 0x1dc4540: goto models;
        case 0x1dc4570: goto chara1;
        case 0x1dc457c: goto attr1;
        case 0x1dc45a0: goto set1;
        case 0x1dc45fc: goto chara2;
        case 0x1dc461c: goto set2;
        case 0x1dc4678: goto chara3;
        case 0x1dc4684: goto attr3;
        case 0x1dc46a4: goto set3;
        case 0x1dc4700: goto chara4;
        case 0x1dc470c: goto attr4;
        case 0x1dc472c: goto set4;
        case 0x1dc4768: goto reverb1;
        case 0x1dc4780: goto reverb2;
        case 0x1dc4798: goto sound;
        case 0x1dc47ac: goto vol15;
        case 0x1dc47c0: goto vol14;
        case 0x1dc47d4: goto vol13;
        case 0x1dc47e8: goto vol12;
        case 0x1dc47f8: goto copy2;
        case 0x1dc4838: goto loaded3;
        case 0x1dc4844: goto ripple;
        default: break;
        }
        call.open(0x2c0, saves);
    sync:
        if (call.callGuest(8, 0x13ee30, 0x1dc41a0)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc4198))
                return;
            goto sync;
        }
        r[16] = {};
        goto delTest;
        for (;;)
        {
        del:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5] = r[16];
            if (call.callGuest(8, 0x133700, 0x1dc41c8)) // CTextureManager::DeleteTextureBlock
                return;
        deleted:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        delTest:
            r[2].ud[0] = sd(r[16].ud[0]) < 17 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dc41b4))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x1337f0, 0x1dc41e8)) // CTextureManager::CleanUpBuffer
            return;
    cleaned:
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(0x1ddad60);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[4].ud[0] = 3;
    copy:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, r[6].uw[0] + 0x10, &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0] + 0x10, &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dc41f8))
                return;
            goto copy;
        }
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[6].uw[0]};
        f[2] = word(call, r[6].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[5].uw[0]} = r[3].ud[0];
        word(call, r[5].uw[0] + 8) = f[2];
    next:
        if (packFile(kFiles[n][0], kFiles[n][2]))
            return;
    file:
        if (n == 0)
            r[16].ud[0] = sx(call.sp() + 0x5c);
        else if (n == 1)
            r[17].ud[0] = sx(call.sp() + 0x68);
        local(kFiles[n][1]) = r[2].uw[0];
        if (++n < 7)
            goto next;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kLoadBlock, 0x1dc4310))
            return;
    loaded0:
        if (packFile(0x1ddfba8, 0x1dc4328))
            return;
    file1:
        local(0x50) = r[2].uw[0];
        r[2].ud[0] = 1;
        r[18].ud[0] = sx(call.sp() + 0x54);
        DC_MEMBER(OpDInitProcessFrame, textures[0].slot, call.ram, r[18].uw[0]) = 1;
        r[19].ud[0] = sx(call.sp() + 0x58);
        DC_MEMBER(OpDInitProcessFrame, textures[0].value, call.ram, r[19].uw[0]) = 0;
        if (packFile(0x1ddfbb8, 0x1dc4358))
            return;
    file1b:
        DC_MEMBER(OpDInitProcessFrame, textures[1].name, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[5].ud[0] = 1;
        local(0x60) = 1;
        local(0x64) = 0;
        DC_MEMBER(OpDInitProcessFrame, textures[2].name, call.ram, r[17].uw[0]) = 0;
        if (block(0x1dc4380))
            return;
    loaded1:
        if (packFile(0x1ddfbc8, 0x1dc4398))
            return;
    file2:
        local(0x50) = r[2].uw[0];
        r[5].ud[0] = 2;
        DC_MEMBER(OpDInitProcessFrame, textures[0].slot, call.ram, r[18].uw[0]) = 2;
        DC_MEMBER(OpDInitProcessFrame, textures[0].value, call.ram, r[19].uw[0]) = 0;
        DC_MEMBER(OpDInitProcessFrame, textures[1].name, call.ram, r[16].uw[0]) = 0;
        if (block(0x1dc43c0))
            return;
    loaded2:
        at(0x1defeb8) = 0;
        if (packFile(0x1ddfbd8, 0x1dc43e0))
            return;
    skyFile:
        if (mds(0x1defeb0, 0x1dc4400))
            return;
    skyModel:
        r[16] = r[2];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(kSky);
        if (call.callGuest(8, 0x157910, 0x1dc4414)) // CMapObject::Initialize
            return;
    skyInit:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(kSky);
        r[5] = r[16];
        r[6] = {};
        if (call.callGuest(8, 0x1570c0, 0x1dc442c)) // CObjectFrame::SetFrame
            return;
    skyFrame:
        r[1].ud[0] = 0x1e20000;
        opMapObjects(call.ram, 0).index = 0;
        r[1].ud[0] = 0x1e20000;
        opMapObjects(call.ram, 0).category = 0;
        local(0x2a0) = 0;
        local(0x2a4) = 0;
        local(0x2a8) = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(kSky);
        r[5].ud[0] = sx(call.sp() + 0x2a0);
        if (vcall(0x10, 0x1dc4464)) // SetPosition
            return;
    skyPlaced:
        local(0x2b0) = 0;
        local(0x2b4) = 0;
        local(0x2b8) = 0;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(kSky);
        r[5].ud[0] = sx(call.sp() + 0x2b0);
        if (vcall(0x2c, 0x1dc448c)) // SetRotation
            return;
    skyTurned:
        if (packFile(0x1ddfbe8, 0x1dc44a4))
            return;
    groundFile:
        if (mds(kAlloc, 0x1dc44c4))
            return;
    ground:
        at(0x1e2d2b0) = r[2].uw[0];
        r[2].ud[0] = sx(at(0x1e2d2b0));
        at(0x1e2d2bc) = r[2].uw[0];
        at(0x1e2d2b8) = r[2].uw[0];
        at(0x1e2d2b4) = r[2].uw[0];
        at(0x1e2d2c0) = 0;
        at(0x1e2d2c4) = gpWord(call, -0x7d74);
        at(0x1e2d2c8) = gpWord(call, -0x7c58);
        at(0x1e2d2cc) = gpWord(call, -0x7c54);
        f[0] = gpWord(call, -0x7c50);
        at(0x1e2d2d0) = f[0];
        world().opObjCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddfc00);
        if (call.callGuest(8, 0x1db1400, 0x1dc4538)) // OPAnalyz
            return;
    analyzed:
        if (call.callGuest(8, 0x1db2930, 0x1dc4540)) // OPMdsLoad
            return;
    models:
        at(0x1defe68) = 0;
        if (pack(0x1df8c60, 0x1ddfc18, 0x1dc4570))
            return;
    chara1:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, kAttrCtor, 0x1dc457c)) // CFrameAttr::CFrameAttr
            return;
    attr1:
        r[16].ud[0] = sx(call.sp() + 0xc8);
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = 0;
        if (attr(0x1df8d1c, 0xc0, 0x1dc45a0))
            return;
    set1:
        r[2].ud[0] = 0x42700000;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).motionFrame = 0x42700000; // 60.0f
        f[0] = gpWord(call, kBlend);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 8).lastMotion = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = sx(hi(0x1e095b8));
        opCharaTex(call.ram).texSlot[8] = 1;
        if (pack(0x1dfc170, 0x1ddfc28, 0x1dc45fc))
            return;
    chara2:
        DC_MEMBER(FrameAttributes, scissor, call.ram, r[16].uw[0]) = 0;
        if (attr(0x1dfc22c, 0xc0, 0x1dc461c))
            return;
    set2:
        r[2].ud[0] = 0x42960000;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).motionFrame = 0x42960000; // 75.0f
        f[0] = gpWord(call, kBlend);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).motionSpeed = f[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).stepMotion = 1;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).lastMotion = 1;
        r[1].ud[0] = sx(hi(0x1e095bb));
        opCharaTex(call.ram).texSlot[11] = 1;
        if (pack(0x1e07250, 0x1ddfc38, 0x1dc4678))
            return;
    chara3:
        r[4].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, kAttrCtor, 0x1dc4684))
            return;
    attr3:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x128) = 0;
        if (attr(0x1e0730c, 0x120, 0x1dc46a4))
            return;
    set3:
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 21).motionFrame = 0x3f800000; // 1.0f
        f[0] = gpWord(call, kBlend);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 21).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 21).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 21).lastMotion = 0;
        r[2].ud[0] = 2;
        r[1].ud[0] = sx(hi(0x1e095c5));
        opCharaTex(call.ram).texSlot[21] = 2;
        if (pack(0x1e2d2e0, 0x1ddfc48, 0x1dc4700))
            return;
    chara4:
        r[4].ud[0] = sx(call.sp() + 0x180);
        if (call.callGuest(8, kAttrCtor, 0x1dc470c))
            return;
    attr4:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x188) = 0;
        if (attr(0x1e2d39c, 0x180, 0x1dc472c))
            return;
    set4:
        r[2].ud[0] = 0x3f800000;
        at(0x1e2d5d0) = 0x3f800000;
        at(0x1e2d5d8) = 0x3f800000;
        at(0x1e2d5e4) = 0;
        at(0x1e2d5e8) = 0;
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5] = {};
        r[6].ud[0] = 4;
        r[7].ud[0] = 0x32;
        if (call.callGuest(8, kReverb, 0x1dc4768)) // CSound::SetReverb
            return;
    reverb1:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[5].ud[0] = 1;
        r[6].ud[0] = 2;
        r[7].ud[0] = 5;
        if (call.callGuest(8, kReverb, 0x1dc4780))
            return;
    reverb2:
        r[4].ud[0] = sx(call.gpRelative(kSound));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfc58);
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1dc4798)) // CSound::LoadSoundFileFromPack
            return;
    sound:
        if (volume(0xf, 0x1dc47ac))
            return;
    vol15:
        if (volume(0xe, 0x1dc47c0))
            return;
    vol14:
        if (volume(0xd, 0x1dc47d4))
            return;
    vol13:
        if (volume(0xc, 0x1dc47e8))
            return;
    vol12:
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddadd0);
        r[4].ud[0] = sx(call.sp() + 0x1e0);
        r[3].ud[0] = 0xb;
        for (;;)
        {
        copy2:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dc47f8))
                return;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x1e0);
        r[7].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x133d60, 0x1dc4838)) // CTextureManager::LoadTextureBlock (info, buffer)
            return;
    loaded3:
        r[5] = {};
        goto rippleTest;
        for (;;)
        {
        ripple:
            r[4].ud[0] = sx(0u - r[5].uw[0]);
            r[6].ud[0] = sx(r[5].uw[0] << 2);
            word(call, 0x1e2e5d0 + r[6].uw[0]) = r[4].uw[0];
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7c4c), bozo::ps2f::fromInt(r[5].uw[0]));
            r[3].ud[0] = 0x43000000;
            f[0] = 0x43000000; // 128.0f
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            r[3].ud[0] = sx(0x1e2e620 + r[6].uw[0]);
            word(call, r[3].uw[0]) = f[0];
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        rippleTest:
            r[3].ud[0] = sd(r[5].ud[0]) < 20 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dc4844))
                return;
        }
        r[3].ud[0] = 0x43000000;
        at(0x1e2e66c) = 0x43000000;
        w.opDAmbient = 0;
        at(0x1de1b20) = 0;
        call.close(0x2c0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc4180, 0x1dc4198, 0x1dc41a0, 0x1dc41b4, 0x1dc41c8, 0x1dc41e8, 0x1dc41f8, 0x1dc4244,
                       0x1dc4264, 0x1dc4284, 0x1dc42a0, 0x1dc42bc, 0x1dc42d8, 0x1dc42f4, 0x1dc4310, 0x1dc4328,
                       0x1dc4358, 0x1dc4380, 0x1dc4398, 0x1dc43c0, 0x1dc43e0, 0x1dc4400, 0x1dc4414, 0x1dc442c,
                       0x1dc4464, 0x1dc448c, 0x1dc44a4, 0x1dc44c4, 0x1dc4538, 0x1dc4540, 0x1dc4570, 0x1dc457c,
                       0x1dc45a0, 0x1dc45fc, 0x1dc461c, 0x1dc4678, 0x1dc4684, 0x1dc46a4, 0x1dc4700, 0x1dc470c,
                       0x1dc472c, 0x1dc4768, 0x1dc4780, 0x1dc4798, 0x1dc47ac, 0x1dc47c0, 0x1dc47d4, 0x1dc47e8,
                       0x1dc47f8, 0x1dc4838, 0x1dc4844);

    // void OpA_DrawProcess(): scene A's frame drawn. The characters' lights and motions (FaceChange, the shadows of
    // Shisai and Shogun), the fog: at step 0x2C (0x1DE1B00) the fog waits 700 frames (opAFogWait) then thickens; at
    // step 0x11 the light (opALight) and fog (opAFog) rise by 0.5 to 128 once 180 frames passed (opALightWait), else
    // they reset; at step 0x2C the shade (opAShade, 127) falls once the character's height passes 249; the two extra
    // characters run while 0x1DE1C68 is set (opAExtraFrames to 10000); the title's sprite pulses in and out
    // (opATitleScale from 1024, opATitleGrowing). The statics and their guard bytes left guest RAM (world.h: opA...).
    DC_OVERLAY_FUNCTION(title, 0x1db59d0, "OpA_DrawProcess__Fv", void, OpA_DrawProcess, ())
    {
        Frame<0xd0> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        CMap_Draw(0x1e1ba30);
        CTextureManager_ReloadTexture(0x1c75870, 0, 11);
        if (!world().opPause)
            setTexScroll();
        int step = opScript().step;
        if (step != 44)
        {
            if (step < 15 || step >= 39)
                CMap_Draw(0x1e1a450);
            opAmbient().w = 0;
            world().opAFogWait = 0;
        }
        else
        {
            MGGetAmbient(frame + 0x60);
            int opAFogWait = world().opAFogWait;
            if (opAFogWait >= 701)
            {
                Float w = asFloat(opAmbient().w);
                if (w < 128.0f)
                    opAmbient().w = (w + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
            }
            else
                world().opAFogWait = opAFogWait + 1;
            MGSetAmbient(0x1dd6640);
            CMap_Draw(0x1e1a450);
            MGSetAmbient(frame + 0x60);
        }
        for (int i = 0; turn(i < 6); i++)
        {
            if (i != 1 && Pointer<CScriptActor>((((((i << 1) + i) << 2) + i) << 2) + 0x1de1b30)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(Element(CharaTexOp, texSlot, uint32_t(i + 0x1e095b0))));
                FaceChange(i);
                if (!world().opPause)
                    CCharacter_Step(i * 4528 + 0x1defee0);
                CCharacter_Draw(i * 4528 + 0x1defee0);
                if (i == 2)
                    ShisaiShadow();
                if (i == 3)
                    ShogunShadow();
            }
        }
        if (opScript().actors[1].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(opCharaTex().texSlot[1]));
            if (!world().opPause)
                CCharacter_Step(0x1df1090);
            if (!world().opALightSet)
            {
                world().opALight = 0;
                world().opALightSet = 1;
            }
            if (!world().opAFogSet)
            {
                world().opAFog = 0;
                world().opAFogSet = 1;
            }
            if (!world().opALightWaitSet)
            {
                world().opALightWait = 0;
                world().opALightWaitSet = 1;
            }
            if (opScript().step == 17)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    int n = i2 << 4;
                    Float opALight = asFloat(world().opALight);
                    if (asFloat(Member(TitleLightSet, colours[0].x, uint32_t(n + 0x251bc0))) > opALight)
                        Pointer<FVector>(n + 0x1e1f670)->x = opALight.bits;
                    if (asFloat(Member(TitleLightSet, colours[0].y, uint32_t(n + 0x251bc4))) > opALight)
                        Member(FVector, y, uint32_t(n + 0x1e1f674)) = opALight.bits;
                    if (asFloat(Member(TitleLightSet, colours[0].z, uint32_t(n + 0x251bc8))) > opALight)
                        Member(FVector, z, uint32_t(n + 0x1e1f678)) = opALight.bits;
                }
                int opALightWait = world().opALightWait;
                if (opALightWait >= 181)
                {
                    Float opALight2 = asFloat(world().opALight);
                    if (opALight2 < 128.0f)
                        world().opALight = (opALight2 + 0.5f).bits;
                }
                else
                    world().opALightWait = opALightWait + 1;
                MGSetPLight(0x251b80, 0x1e1f670);
                *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd6650);
                Float opAFog = asFloat(world().opAFog);
                *Pointer<uint32_t>(frame + 0x7c) = opAFog.bits;
                if (opAFog < 128.0f)
                    world().opAFog = (opAFog + 0.5f).bits;
                MGSetAmbient(frame + 0x70);
            }
            else
            {
                world().opAFog = 0;
                world().opALight = 0;
                world().opALightWait = 0;
            }
            CCharacter_Draw(0x1df1090);
        }
        MGSetAmbient(2432000);
        MGSetPLight(0x251b80, 0x251bc0);
        sceVu0CopyVector(frame + 0x80, 2432000);
        if (opScript().step == 44)
        {
            if (asFloat(Member(CCharacter, motionFrame, uint32_t(world().opDancerScene * 4528 + 0x1e09bc0))) > 249.0f)
            {
                Float f = asFloat(world().opAShade) - asFloat(*Pointer<uint32_t>(0x2a1a8c));
                world().opAShade = f.bits;
                if (f < 0.0f)
                    world().opAShade = 0;
                Member(FVector, w, frame + 0x8c) = world().opAShade;
            }
        }
        else
            world().opAShade = Float(127.0f).bits;
        if (opScript().actors[6].on && !world().opPause)
        {
            Float opAExtraFrames = asFloat(world().opAExtraFrames);
            if (opAExtraFrames < 2.0f || opAExtraFrames > 480.0f)
            {
                CCharacter_Step(0x1df6900);
                CCharacter_Step(0x1df7ab0);
            }
            Float f2 = asFloat(world().opAExtraFrames) + 1.0f;
            world().opAExtraFrames = f2.bits;
            Float f3 = Float(10000);
            if (f2 > f3)
                world().opAExtraFrames = f3.bits;
        }
        if (opScript().actors[6].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(opCharaTex().texSlot[6]));
            FaceChange(6);
            MGSetAmbient(frame + 0x80);
            CCharacter_Draw(0x1df6900);
            ReaderShadow();
        }
        if (opScript().actors[7].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 6);
            CCharacter_SetPosition3(0x1df7ab0, asFloat(opDancerPos(g_machine.ram, 0).x), asFloat(opDancerPos(g_machine.ram, 0).y), asFloat(opDancerPos(g_machine.ram, 0).z));
            CCharacter_SetRotation3(0x1df7ab0, asFloat(opDancerRot(g_machine.ram, 0).x), asFloat(opDancerRot(g_machine.ram, 0).y), asFloat(opDancerRot(g_machine.ram, 0).z));
            MGSetAmbient(frame + 0x80);
            CCharacter_Draw(0x1df7ab0);
            DancerShadow();
            int step2 = opScript().step;
            int n2;
            if (step2 != 45)
            {
                if (step2 != 43)
                {
                    if (step2 != 39)
                    {
                        if (step2 != 10)
                        {
                            if (step2 != 9)
                            {
                                if (step2 != 8)
                                {
                                    if (step2 != 7)
                                    {
                                        if (step2 != 3)
                                        {
                                            if (step2)
                                                n2 = 35;
                                            else
                                                n2 = 28;
                                        }
                                        else
                                            n2 = 30;
                                    }
                                    else
                                        n2 = 30;
                                }
                                else
                                    n2 = 30;
                            }
                            else
                                n2 = 25;
                        }
                        else
                            n2 = 15;
                    }
                    else
                        n2 = 30;
                }
                else
                    n2 = 30;
            }
            else
                n2 = 14;
            for (int i3 = 1; turn(i3 < n2); i3++)
            {
                int rootFrame = opChara(g_machine.ram, 7).rootFrame;
                int n3 = i3 << 4;
                CFrame_SetPosition2(rootFrame, asFloat(Pointer<TitleVec4>(n3 + 0x1e1e060)->x), asFloat(Member(TitleVec4, y, uint32_t(n3 + 0x1e1e064))), asFloat(Member(TitleVec4, z, uint32_t(n3 + 0x1e1e068))));
                CFrame_SetRotation(rootFrame, asFloat(Pointer<TitleVec4>(n3 + 0x1e1e290)->x), asFloat(Member(TitleVec4, y, uint32_t(n3 + 0x1e1e294))), asFloat(Member(TitleVec4, z, uint32_t(n3 + 0x1e1e298))));
                MGSetAmbient(frame + 0x80);
                MGDraw(rootFrame);
                DancerShadow();
            }
        }
        MGSetAmbient(2432000);
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        world().opBScene = Member(CCharacter, rootFrame, uint32_t(world().opDancerScene * 4528 + 0x1e0998c));
        sceVu0CopyVector(frame + 0x90, world().opBScene + 544);
        if (!world().opPause)
            CFireOmni_FireStep(0x1e1e020);
        CFireOmni_FireCreate(0x1e1e020);
        for (int i4 = 0; turn(i4 < int(world().opObjCount)); i4++)
        {
            int n4 = i4 << 4;
            Float z = asFloat(Member(FVector, z, uint32_t(n4 + 0x1e1d728)));
            Float y = asFloat(Member(FVector, y, uint32_t(n4 + 0x1e1d724)));
            opFireC().posX = (10.0f * asFloat(Pointer<FVector>(n4 + 0x1e1d720)->x)).bits;
            opFireC().posY = (10.0f * y).bits;
            opFireC().posZ = (10.0f * z).bits;
            opFireC().posW = 0x3f800000;
            CFireOmni_DrawFire(0x1e1e020, 1, 1, 0x1e095e0, frame + 0x90, asFloat(Element(OpFires, size, uint32_t((i4 << 2) + 0x1e1dd20))), 15, 15.0f);
        }
        DrawCloud();
        if (!world().opATitleScaleSet)
        {
            world().opATitleScale = Float(1024.0f).bits;
            world().opATitleScaleSet = 1;
        }
        if (!world().opATitleGrowingSet)
        {
            world().opATitleGrowing = 0;
            world().opATitleGrowingSet = 1;
        }
        if (opScript().cue == 1)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 7);
            Float opATitleScale = asFloat(world().opATitleScale);
            int fptosi2 = fptosi(128.0f - opATitleScale / 4.0f);
            if (fptosi2 < 0)
                fptosi2 = 0;
            Pointer<IntRect>(frame + 0xb0)->x = 0;
            Member(IntRect, y, frame + 0xb4) = 0;
            Member(IntRect, w, frame + 0xb8) = 128;
            Member(IntRect, h, frame + 0xbc) = 128;
            Float f4 = 128.0f + opATitleScale;
            fptosi(f4);
            fptosi(f4);
            Float f5 = opATitleScale / 2.0f;
            Float f6 = 10.0f - f5;
            fptosi(f6);
            Pointer<IntRect>(frame + 0xa0)->x = fptosi(272.0f - f5);
            Member(IntRect, y, frame + 0xa4) = fptosi(f6);
            Member(IntRect, w, frame + 0xa8) = fptosi(f4);
            Member(IntRect, h, frame + 0xac) = fptosi(f4);
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(0x1c75870, 0x1ddddb0, -1), frame + 0xa0, frame + 0xb0, fptosi2 & 255);
            if (!world().opATitleGrowing)
            {
                Float opATitleScale2 = asFloat(world().opATitleScale);
                Float f7 = opATitleScale2 - opATitleScale2 / 2.0f;
                world().opATitleScale = f7.bits;
                if (f7 < 2.0f)
                    world().opATitleGrowing = 1;
            }
            else
            {
                Float opATitleScale3 = asFloat(world().opATitleScale);
                Float f8 = opATitleScale3 + opATitleScale3 / 2.0f;
                world().opATitleScale = f8.bits;
                if (f8 > 16.0f)
                    world().opATitleGrowing = 0;
            }
        }
        else
        {
            world().opATitleScale = Float(1024.0f).bits;
            world().opATitleGrowing = 0;
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        int step3 = opScript().step;
        if (step3 != 25 && step3 != 24 && step3 != 10 && step3 != 3)
        {
            if (step3 != 47 && step3 != 45 && step3 != 43 && step3)
            {
                int n5 = frame + 0xc0;
                *Pointer<uint64_t>(n5) = *Pointer<uint64_t>(0x2a2250);
                DepthOfField(n5, 2, 40, 0);
            }
        }
        else
        {
            int n6 = frame + 0xcc;
            *Pointer<uint32_t>(n6) = *Pointer<uint32_t>(0x2a2248);
            DepthOfField(n6, 1, 56, 0);
        }
    }

    // void OPMdsLoad(): the opening's scene list (0x1E12440, 256 bytes an entry, its first float the tag) read: each
    // tag (the ids at 0x1DD5DD8.., gp - 0x75B8) sets its values: the camera, the screen, the fog and its colour, the
    // lights, the characters and objects loaded (0x125EF0 into the lists at 0x1E1A450 and 0x1E1AF40), their
    // motions, the frame tables (0x1E0E610, 0x1E0E710), the effects and the light table (0x1E1DEA0). The words it
    // alone writes left guest RAM for the native world (world.h: opMds...); most of them nothing ever reads.
    DC_OVERLAY_FUNCTION(title, 0x1db2930, "OPMdsLoad__Fv", void, OPMdsLoad, ())
    {
        Frame<0x430> frame;
        World &w = world();
        CFrameAttr_construct(frame + 0xb0);
        CFrameAttr_construct(frame + 0x110);
        Member(FrameAttributes, attrFloat, frame + 0x114) = 0x41a00000;
        Member(FrameAttributes, scissor, frame + 0x118) = 1;
        int n = frame + 0x11b;
        Member(FrameAttributes, renderBit, uint32_t(n)) = 0;
        w.opMdsListA = 0;
        w.opMdsListB = 0;
        int i = 0;
        Float f5;
        Float f7;
        Float f9;
        Float f11;
        Float f13;
        Float f15;
        int loadMDSFile2 = 0;
        int n10 = 0;
        Pointer<OpArgText> opArgText;
        int n11;
        int n12;
        int n13;
        int n14;
        int frame2;
        Pointer<OpArgText> opArgText2;
        int n15;
        int n16;
        int n17;
        int n18;
        int frame3;
        for (;;)
        {
            if (i >= int(w.opScriptArgs))
                return;
            loopTurned();
            int n2 = i << 8;
            Pointer<OpDefEntry> opDefEntry(n2 + 0x1e12440);
            Float values = asFloat(opDefEntry->values[0]);
            if (teigiAnimeSpeed().tagId == fptosi(values))
            {
                w.opMdsTagED0[0] = fptosi(asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))));
                w.opMdsTagED0[1] = fptosi(asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))));
            }
            if (teigiDebugFlag().tagId == fptosi(values))
                w.opMdsTagEB8 = fptosi(asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))));
            if (teigiLevelFar().tagId == fptosi(values))
            {
                opLevelOfDetailZ().x = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
                opLevelOfDetailZ().y = Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448));
                opLevelOfDetailZ().z = Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c));
                opLevelOfDetailZ().w = Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450));
            }
            if (teigiWaterParam().tagId == fptosi(values))
            {
                w.opMdsTagE70[0] = fptosi(asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))));
                w.opMdsTagE70[1] = fptosi(asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))));
                w.opMdsTagE70[2] = Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c));
                w.opMdsTagE70[3] = Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450));
                w.opMdsTagE70[4] = Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454));
                w.opMdsTagE70[5] = Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458));
                w.opMdsTagE70[6] = Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c));
            }
            if (teigiWaterSet().tagId == fptosi(values))
            {
                Float f = asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))) / 2.0f;
                Float f2 = asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))) / 2.0f;
                Float f3 = -f;
                opWaterV1().x = f3.bits;
                Float f4 = -f2;
                opWaterV1().z = f4.bits;
                opWaterV2().x = f.bits;
                opWaterV2().z = f4.bits;
                opWaterV3().x = f3.bits;
                opWaterV3().z = f2.bits;
                opWaterV4().x = f.bits;
                opWaterV4().z = f2.bits;
                opWaterPos().x = Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c));
                opWaterPos().y = Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450));
                opWaterPos().z = Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454));
                w.opMdsTagE30Set = 1;
            }
            if (teigiWaterRgb().tagId == fptosi(values))
            {
                w.opMdsTagE50[0] = uint8_t(uint32_t(fptoui(asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))))));
                w.opMdsTagE50[1] = uint8_t(uint32_t(fptoui(asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))))));
                w.opMdsTagE50[2] = uint8_t(uint32_t(fptoui(asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c))))));
            }
            if (teigiRunSpeed().tagId == fptosi(values))
                w.opMdsTagDE8 = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
            if (teigiNormalClipOff().tagId == fptosi(values))
            {
                if (0.0f == asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))))
                    Member(FrameAttributes, renderBit, uint32_t(n)) = 0;
                else
                    Member(FrameAttributes, renderBit, uint32_t(n)) = 1;
            }
            if (teigiBgCol2().tagId == fptosi(values))
            {
                int fptoui2 = fptoui(asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))));
                if (fptoui2 >= 0)
                    f5 = Float(fptoui2);
                else
                {
                    Float f6 = Float(int((uint32_t(fptoui2) >> 1) | (fptoui2 & 1)));
                    f5 = f6 + f6;
                }
                int fptoui3 = fptoui(asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))));
                if (fptoui3 >= 0)
                    f7 = Float(fptoui3);
                else
                {
                    Float f8 = Float(int((uint32_t(fptoui3) >> 1) | (fptoui3 & 1)));
                    f7 = f8 + f8;
                }
                int fptoui4 = fptoui(asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c))));
                if (fptoui4 >= 0)
                    f9 = Float(fptoui4);
                else
                {
                    Float f10 = Float(int((uint32_t(fptoui4) >> 1) | (fptoui4 & 1)));
                    f9 = f10 + f10;
                }
                MGSetBGColor2(f5, f7, f9, 128.0f);
            }
            if (teigiBgCol().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                int fptoui5 = fptoui(asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444))));
                if (fptoui5 >= 0)
                    f11 = Float(fptoui5);
                else
                {
                    Float f12 = Float(int((uint32_t(fptoui5) >> 1) | (fptoui5 & 1)));
                    f11 = f12 + f12;
                }
                int fptoui6 = fptoui(asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))));
                if (fptoui6 >= 0)
                    f13 = Float(fptoui6);
                else
                {
                    Float f14 = Float(int((uint32_t(fptoui6) >> 1) | (fptoui6 & 1)));
                    f13 = f14 + f14;
                }
                int fptoui7 = fptoui(asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c))));
                if (fptoui7 >= 0)
                    f15 = Float(fptoui7);
                else
                {
                    Float f16 = Float(int((uint32_t(fptoui7) >> 1) | (fptoui7 & 1)));
                    f15 = f16 + f16;
                }
                MGSetBGColor2(f11, f13, f15, 128.0f);
            }
            Float values2 = asFloat(opDefEntry->values[0]);
            if (teigiFarClip().tagId == fptosi(values2))
            {
                Member(FrameAttributes, byte0D, frame + 0x11d) = 1;
                Member(FrameAttributes, word10, frame + 0x120) = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
            }
            if (teigiLightCol().tagId == fptosi(values2))
            {
                int fptosi2 = fptosi(asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))));
                Pointer<FVector>(frame + 0x380)->x = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
                int n3 = frame + 0x384;
                Member(FVector, y, uint32_t(n3)) = Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448));
                int n4 = frame + 0x388;
                Member(FVector, z, uint32_t(n4)) = Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c));
                int n5 = frame + 0x380;
                sceVu0Normalize(n5, n5);
                int n6 = fptosi2 - 1;
                int n7 = n6 << 2;
                Element(TitleLightSet, dirX, uint32_t(n7 + 0x251b80)) = Pointer<FVector>(frame + 0x380)->x;
                Element(TitleLightSet, dirY, uint32_t(n7 + 0x251b90)) = Member(FVector, y, uint32_t(n3));
                Element(TitleLightSet, dirZ, uint32_t(n7 + 0x251ba0)) = Member(FVector, z, uint32_t(n4));
                int n8 = n6 << 4;
                Member(TitleLightSet, colours[0].x, uint32_t(n8 + 0x251bc0)) = Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450));
                Member(TitleLightSet, colours[0].y, uint32_t(n8 + 0x251bc4)) = Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454));
                Member(TitleLightSet, colours[0].z, uint32_t(n8 + 0x251bc8)) = Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458));
                MGSetPLight(0x251b80, 0x251bc0);
            }
            if (teigiAmbient().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                ambientLight().x = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
                ambientLight().y = Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448));
                ambientLight().z = Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c));
                MGSetAmbient(2432000);
            }
            if (teigiCrd().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                at_105568(frame + 0x170);
                strcat(frame + 0x170, (i << 6) + 0x1e10440);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                w.opMdsBuffer = LoadCollisionFile(w.readBuffer);
            }
            if (teigiFog().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                opFogRate().fogNear = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
                opFogRate().fogFar = Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448));
                opFogRate().fogParam2 = Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458));
                opFogRate().fogParam3 = Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c));
                w.opFogColour[0] = fptoui(asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c))));
                w.opFogColour[1] = fptoui(asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450))));
                w.opFogColour[2] = fptoui(asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))));
                MGSetFogParm(asFloat(opFogRate().fogNear), asFloat(opFogRate().fogFar), w.opFogColour[0], w.opFogColour[1], w.opFogColour[2], asFloat(opFogRate().fogParam2), asFloat(opFogRate().fogParam3));
                Member(FrameAttributes, renderByte, frame + 0x11c) = 1;
            }
            Float values3 = asFloat(opDefEntry->values[0]);
            if (teigiEditFog().tagId == fptosi(values3))
            {
                opEditFogRate().x = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
                opEditFogRate().y = Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448));
                opEditFogRate().z = Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458));
                opEditFogRate().w = Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c));
                w.opMdsTagE00[0] = fptoui(asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c))));
                w.opMdsTagE00[1] = fptoui(asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450))));
                w.opMdsTagE00[2] = fptoui(asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))));
                Member(FrameAttributes, renderByte, frame + 0x11c) = 1;
            }
            if (teigiPLight().tagId == fptosi(values3))
            {
                int n9 = w.opScriptEntries << 5;
                Pointer<OpPLight>(n9 + 0x1e0e810)->used = 1;
                Member(OpPLight, x, uint32_t(n9 + 0x1e0e814)) = (10.0f * asFloat(Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444)))).bits;
                Member(OpPLight, y, uint32_t(n9 + 0x1e0e818)) = (10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448)))).bits;
                Member(OpPLight, z, uint32_t(n9 + 0x1e0e81c)) = (10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c)))).bits;
                Member(OpPLight, red, uint32_t(n9 + 0x1e0e820)) = fptoui(asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450))));
                Member(OpPLight, green, uint32_t(n9 + 0x1e0e821)) = fptoui(asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))));
                Member(OpPLight, blue, uint32_t(n9 + 0x1e0e822)) = fptoui(asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))));
                Member(OpPLight, value7, uint32_t(n9 + 0x1e0e824)) = fptoui(asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))));
                Member(OpPLight, value8, uint32_t(n9 + 0x1e0e828)) = fptoui(asFloat(Member(OpDefEntry, values[8], uint32_t(n2 + 0x1e12460))));
                Member(OpPLight, value9, uint32_t(n9 + 0x1e0e82c)) = Member(OpDefEntry, values[9], uint32_t(n2 + 0x1e12464));
                w.opScriptEntries++;
            }
            if (teigiGrd().tagId == fptosi(values3))
            {
                at_105568(frame + 0x170);
                strcat(frame + 0x170, (i << 6) + 0x1e10440);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                loadMDSFile2 = LoadMDSFile2(w.readBuffer, 0x1defeb0, 2, 0, 0);
                n10 = loadMDSFile2;
                CFrame_SetAttr(loadMDSFile2, frame + 0x110, 1, 64);
                SetFrameAttr(loadMDSFile2, 1);
                Pointer<CMapObject> setObject(CMap_SetObject(0x1e1ba30, loadMDSFile2, 0, 0));
                Float f17 = 10.0f * asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450)));
                Float f18 = 10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c)));
                Pointer<FVector3>(frame + 0x390)->x = (10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448)))).bits;
                Member(FVector3, y, frame + 0x394) = f18.bits;
                Member(FVector3, z, frame + 0x398) = f17.bits;
                callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setPositionVec, int(setObject.address), int(frame + 0x390));
                Float f19 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                Float f20 = f19 * asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))) / 180.0f;
                Float f21 = f19 * asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))) / 180.0f;
                Float f22 = f19 * asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))) / 180.0f;
                Pointer<FVector3>(frame + 0x3a0)->x = f20.bits;
                Member(FVector3, y, frame + 0x3a4) = f21.bits;
                Member(FVector3, z, frame + 0x3a8) = f22.bits;
                callAt<void>(Pointer<CObjectFrameVtbl>(setObject->vtable)->setRotationVec, int(setObject.address), int(frame + 0x3a0), Float(f20), Float(f21), Float(f22));
            }
            if (teigiSky().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                at_105568(frame + 0x170);
                strcat(frame + 0x170, (i << 6) + 0x1e10440);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                w.opMdsModel = LoadMDSFile2(w.readBuffer, 0x1defeb0, 2, 0, 0);
                if (1.0f == asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))))
                    CFrame_SetAttr(w.opMdsModel, frame + 0x110, 1, 64);
            }
            if (teigiBld().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                int i2 = frame + 0x110;
                int i3 = frame + 0xb0;
                int i4 = 3;
                do
                {
                    Quad quad = *Pointer<Quad>(i2);
                    Quad quad2 = *Pointer<Quad>(i2 + 16);
                    i2 += 32;
                    i4--;
                    *Pointer<Quad>(i3) = quad;
                    *Pointer<Quad>(i3 + 16) = quad2;
                    i3 += 32;
                } while (turn(i4 > 0));
                if (0.0f == asFloat(Member(OpDefEntry, values[8], uint32_t(n2 + 0x1e12460))))
                {
                    at_105568(frame + 0x170);
                    strcat(frame + 0x170, (i << 6) + 0x1e10440);
                    LoadFile(frame + 0x170, w.readBuffer, 0);
                    loadMDSFile2 = LoadMDSFile2(w.readBuffer, 0x1defeb0, 2, 0, 0);
                    n10 = loadMDSFile2;
                    CFrame_SetAttr(loadMDSFile2, frame + 0x110, 1, 64);
                    SetFrameAttr(loadMDSFile2, 1);
                    int opMdsListA = w.opMdsListA;
                    w.opMdsListA = opMdsListA + 1;
                    Pointer<CMapObject> setObject2(CMap_SetObject2(0x1e1a450, opMdsListA, loadMDSFile2, 0, 0));
                    setObject2->index = 1;
                    setObject2->category = 5;
                    Float f23 = 10.0f * asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450)));
                    Float f24 = 10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c)));
                    Pointer<FVector3>(frame + 0x3b0)->x = (10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448)))).bits;
                    Member(FVector3, y, frame + 0x3b4) = f24.bits;
                    Member(FVector3, z, frame + 0x3b8) = f23.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(Pointer<CObjectFrame>(setObject2.address)->vtable)->setPositionVec, int(setObject2.address), int(frame + 0x3b0));
                    Float f25 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f26 = f25 * asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))) / 180.0f;
                    Float f27 = f25 * asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))) / 180.0f;
                    Float f28 = f25 * asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))) / 180.0f;
                    Pointer<FVector3>(frame + 0x3c0)->x = f26.bits;
                    Member(FVector3, y, frame + 0x3c4) = f27.bits;
                    Member(FVector3, z, frame + 0x3c8) = f28.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(Pointer<CObjectFrame>(setObject2.address)->vtable)->setRotationVec, int(setObject2.address), int(frame + 0x3c0), Float(f26), Float(f27), Float(f28));
                }
                else
                {
                    for (int i5 = 0; turn(i5 < 4); i5++)
                    {
                        opArgText = Pointer<OpArgText>(((i + i5) << 6) + 0x1e10440);
                        if (opArgText->text[0])
                        {
                            n11 = (i5 << 7) + (frame + 0) + 368;
                            at_105568(n11);
                            strcat(n11, opArgText.address);
                            Element(OpMdsLodNames, names, uint32_t((i5 << 2) + 0x1e1a440)) = n11;
                        }
                        else
                            Element(OpMdsLodNames, names, uint32_t((i5 << 2) + 0x1e1a440)) = 0;
                    }
                    LoadLODData(frame + 0x370, 0x1e1a440, w.readBuffer, 0);
                    int opMdsListA2 = w.opMdsListA;
                    w.opMdsListA = opMdsListA2 + 1;
                    Pointer<CMapObject> object(CMap_GetObject(0x1e1a450, opMdsListA2));
                    object->index = 1;
                    object->category = 1;
                    for (int i6 = 0; turn(i6 < 4); i6++)
                    {
                        n12 = i6 << 2;
                        *Pointer<uint32_t>(n12 + 0x1e1a468) = *Pointer<uint32_t>(n12 + 0x1dd6130);
                    }
                    Member(CategoryAttr, lodFirst, 0x1e1a478) = 0;
                    Member(CategoryAttr, lodLast, 0x1e1a47c) = 3;
                    for (int i7 = 0; turn(i7 < 4); i7++)
                    {
                        n13 = (i7 << 2) + (frame + 0) + 880;
                        CObjectFrame_SetFrame(object, *Pointer<uint32_t>(n13), i7);
                        n14 = *Pointer<uint32_t>(n13);
                        if (n14)
                        {
                            CFrame_SetAttr(n14, frame + 0x110, 1, 64);
                            SetFrameAttr(*Pointer<uint32_t>(n13), 1);
                            frame2 = CFrame_SearchFrame(loadMDSFile2, 0x1ddd9e8);
                            if (frame2)
                            {
                                Member(FrameAttributes, alphaRef, frame + 0x160) = 1;
                                CFrame_SetAttr(frame2, frame + 0x110, 1, 64);
                                SetFrameAttr(frame2, 1);
                            }
                        }
                    }
                    Float f29 = 10.0f * asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450)));
                    Float f30 = 10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c)));
                    Pointer<FVector3>(frame + 0x3d0)->x = (10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448)))).bits;
                    Member(FVector3, y, frame + 0x3d4) = f30.bits;
                    Member(FVector3, z, frame + 0x3d8) = f29.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(object->vtable)->setPositionVec, int(object.address), int(frame + 0x3d0));
                    Float f31 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f32 = f31 * asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))) / 180.0f;
                    Float f33 = f31 * asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))) / 180.0f;
                    Float f34 = f31 * asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))) / 180.0f;
                    Pointer<FVector3>(frame + 0x3e0)->x = f32.bits;
                    Member(FVector3, y, frame + 0x3e4) = f33.bits;
                    Member(FVector3, z, frame + 0x3e8) = f34.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(object->vtable)->setRotationVec, int(object.address), int(frame + 0x3e0), Float(f32), Float(f33), Float(f34));
                }
                int i8 = frame + 0xb0;
                int i9 = frame + 0x110;
                int i10 = 3;
                do
                {
                    Quad quad3 = *Pointer<Quad>(i8);
                    Quad quad4 = *Pointer<Quad>(i8 + 16);
                    i8 += 32;
                    i10--;
                    *Pointer<Quad>(i9) = quad3;
                    *Pointer<Quad>(i9 + 16) = quad4;
                    i9 += 32;
                } while (turn(i10 > 0));
            }
            if (teigiUper().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                int i11 = frame + 0x110;
                int i12 = frame + 0xb0;
                int i13 = 3;
                do
                {
                    Quad quad5 = *Pointer<Quad>(i11);
                    Quad quad6 = *Pointer<Quad>(i11 + 16);
                    i11 += 32;
                    i13--;
                    *Pointer<Quad>(i12) = quad5;
                    *Pointer<Quad>(i12 + 16) = quad6;
                    i12 += 32;
                } while (turn(i13 > 0));
                if (0.0f == asFloat(Member(OpDefEntry, values[8], uint32_t(n2 + 0x1e12460))))
                {
                    at_105568(frame + 0x170);
                    strcat(frame + 0x170, (i << 6) + 0x1e10440);
                    LoadFile(frame + 0x170, w.readBuffer, 0);
                    loadMDSFile2 = LoadMDSFile2(w.readBuffer, 0x1defeb0, 2, 0, 0);
                    CFrame_SetAttr(loadMDSFile2, frame + 0x110, 1, 64);
                    SetFrameAttr(loadMDSFile2, 1);
                    int opMdsListB = w.opMdsListB;
                    w.opMdsListB = opMdsListB + 1;
                    Pointer<CMapObject> setObject22(CMap_SetObject2(0x1e1af40, opMdsListB, loadMDSFile2, 0, 0));
                    setObject22->index = 1;
                    setObject22->category = 5;
                    Float f35 = 10.0f * asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450)));
                    Float f36 = 10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c)));
                    Pointer<FVector3>(frame + 0x3f0)->x = (10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448)))).bits;
                    Member(FVector3, y, frame + 0x3f4) = f36.bits;
                    Member(FVector3, z, frame + 0x3f8) = f35.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(Pointer<CObjectFrame>(setObject22.address)->vtable)->setPositionVec, int(setObject22.address), int(frame + 0x3f0));
                    Float f37 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f38 = f37 * asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))) / 180.0f;
                    Float f39 = f37 * asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))) / 180.0f;
                    Float f40 = f37 * asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))) / 180.0f;
                    Pointer<FVector3>(frame + 0x400)->x = f38.bits;
                    Member(FVector3, y, frame + 0x404) = f39.bits;
                    Member(FVector3, z, frame + 0x408) = f40.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(Pointer<CObjectFrame>(setObject22.address)->vtable)->setRotationVec, int(setObject22.address), int(frame + 0x400), Float(f38), Float(f39), Float(f40));
                }
                else
                {
                    for (int i14 = 0; turn(i14 < 4); i14++)
                    {
                        opArgText2 = Pointer<OpArgText>(((i + i14) << 6) + 0x1e10440);
                        if (opArgText2->text[0])
                        {
                            n15 = (i14 << 7) + (frame + 0) + 368;
                            at_105568(n15);
                            strcat(n15, opArgText2.address);
                            Element(OpMdsLodNames, names, uint32_t((i14 << 2) + 0x1e1a440)) = n15;
                        }
                        else
                            Element(OpMdsLodNames, names, uint32_t((i14 << 2) + 0x1e1a440)) = 0;
                    }
                    LoadLODData(frame + 0x370, 0x1e1a440, w.readBuffer, 0);
                    int opMdsListA3 = w.opMdsListA;
                    w.opMdsListA = opMdsListA3 + 1;
                    Pointer<CMapObject> object2(CMap_GetObject(0x1e1af40, opMdsListA3));
                    object2->index = 1;
                    object2->category = 1;
                    for (int i15 = 0; turn(i15 < 4); i15++)
                    {
                        n16 = i15 << 2;
                        *Pointer<uint32_t>(n16 + 0x1e1af58) = *Pointer<uint32_t>(n16 + 0x1dd6130);
                    }
                    Member(CategoryAttr, lodFirst, 0x1e1af68) = 0;
                    Member(CategoryAttr, lodLast, 0x1e1af6c) = 3;
                    for (int i16 = 0; turn(i16 < 4); i16++)
                    {
                        n17 = (i16 << 2) + (frame + 0) + 880;
                        CObjectFrame_SetFrame(object2, *Pointer<uint32_t>(n17), i16);
                        n18 = *Pointer<uint32_t>(n17);
                        if (n18)
                        {
                            CFrame_SetAttr(n18, frame + 0x110, 1, 64);
                            SetFrameAttr(*Pointer<uint32_t>(n17), 1);
                            frame3 = CFrame_SearchFrame(loadMDSFile2, 0x1ddd9e8);
                            if (frame3)
                            {
                                Member(FrameAttributes, alphaRef, frame + 0x160) = 1;
                                CFrame_SetAttr(frame3, frame + 0x110, 1, 64);
                                SetFrameAttr(frame3, 1);
                            }
                        }
                    }
                    Float f41 = 10.0f * asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450)));
                    Float f42 = 10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c)));
                    Pointer<FVector3>(frame + 0x410)->x = (10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448)))).bits;
                    Member(FVector3, y, frame + 0x414) = f42.bits;
                    Member(FVector3, z, frame + 0x418) = f41.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(object2->vtable)->setPositionVec, int(object2.address), int(frame + 0x410));
                    Float f43 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                    Float f44 = f43 * asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))) / 180.0f;
                    Float f45 = f43 * asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))) / 180.0f;
                    Float f46 = f43 * asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))) / 180.0f;
                    Pointer<FVector3>(frame + 0x420)->x = f44.bits;
                    Member(FVector3, y, frame + 0x424) = f45.bits;
                    Member(FVector3, z, frame + 0x428) = f46.bits;
                    callAt<void>(Pointer<CObjectFrameVtbl>(object2->vtable)->setRotationVec, int(object2.address), int(frame + 0x420), Float(f44), Float(f45), Float(f46));
                }
                int i17 = frame + 0xb0;
                int i18 = frame + 0x110;
                int i19 = 3;
                do
                {
                    Quad quad7 = *Pointer<Quad>(i17);
                    Quad quad8 = *Pointer<Quad>(i17 + 16);
                    i17 += 32;
                    i19--;
                    *Pointer<Quad>(i18) = quad7;
                    *Pointer<Quad>(i18 + 16) = quad8;
                    i18 += 32;
                } while (turn(i19 > 0));
            }
            if (teigiSVolume().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                at_105568(frame + 0x170);
                strcat(frame + 0x170, (i << 6) + 0x1e10440);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                int loadMDSFile = LoadMDSFile(w.readBuffer, 14, 0);
                int n19 = (w.opMdsCount710 << 2) + 0x1e0e710;
                Element(OpMdsFrames, frames2, uint32_t(n19)) = loadMDSFile;
                CFrame_SetPosition2(Element(OpMdsFrames, frames2, uint32_t(n19)), 10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))), 10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c))), 10.0f * asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450))));
                Float f47 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                CFrame_SetRotation(Element(OpMdsFrames, frames2, uint32_t((w.opMdsCount710 << 2) + 0x1e0e710)), f47 * asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))) / 180.0f, f47 * asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))) / 180.0f, f47 * asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))) / 180.0f);
                w.opMdsCount710++;
            }
            if (teigiAddCrd().tagId == fptosi(asFloat(opDefEntry->values[0])))
            {
                at_105568(frame + 0x170);
                strcat(frame + 0x170, (i << 6) + 0x1e10440);
                LoadFile(frame + 0x170, w.readBuffer, 0);
                int loadCollisionFile = LoadCollisionFile(w.readBuffer);
                Pointer<OpMdsFrames> opMdsFrames((w.opMdsCount610 << 2) + 0x1e0e610);
                opMdsFrames->frames[0] = loadCollisionFile;
                CFrame_SetPosition2(opMdsFrames->frames[0], 10.0f * asFloat(Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448))), 10.0f * asFloat(Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c))), 10.0f * asFloat(Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450))));
                Float f48 = asFloat(*Pointer<uint32_t>(0x2a18a0));
                CFrame_SetRotation(Element(OpMdsFrames, frames, uint32_t((w.opMdsCount610 << 2) + 0x1e0e610)), f48 * asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))) / 180.0f, f48 * asFloat(Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458))) / 180.0f, f48 * asFloat(Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c))) / 180.0f);
                w.opMdsCount610++;
            }
            Float values4 = asFloat(opDefEntry->values[0]);
            if (teigiProjection().tagId == fptosi(values4))
                w.opMdsTagFA8 = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
            if (teigiObjRot().tagId == fptosi(values4))
            {
                int opObjAnimeCount = w.opObjAnimeCount;
                OBJ_ANIME_SEQ_Initialize((((opObjAnimeCount << 3) + opObjAnimeCount) << 4) + 0x1e1c520);
                int opObjAnimeCount2 = w.opObjAnimeCount;
                int n20 = ((opObjAnimeCount2 << 3) + opObjAnimeCount2) << 4;
                Member(ObjAnimeSeq, type, uint32_t(n20 + 0x1e1c530)) = 0;
                Member(ObjAnimeSeq, mode, uint32_t(n20 + 0x1e1c534)) = 0;
                Member(ObjAnimeSeq, start[0], uint32_t(n20 + 0x1e1c540)) = Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448));
                Member(ObjAnimeSeq, start[1], uint32_t(n20 + 0x1e1c544)) = Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c));
                Member(ObjAnimeSeq, start[2], uint32_t(n20 + 0x1e1c548)) = Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450));
                Member(ObjAnimeSeq, speed[0], uint32_t(n20 + 0x1e1c560)) = Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454));
                Member(ObjAnimeSeq, speed[1], uint32_t(n20 + 0x1e1c564)) = Member(OpDefEntry, values[6], uint32_t(n2 + 0x1e12458));
                Member(ObjAnimeSeq, speed[2], uint32_t(n20 + 0x1e1c568)) = Member(OpDefEntry, values[7], uint32_t(n2 + 0x1e1245c));
                at_105568(n20 + 0x1e1c520);
                int opObjAnimeCount3 = w.opObjAnimeCount;
                InitObjAnime(n10, (((opObjAnimeCount3 << 3) + opObjAnimeCount3) << 4) + 0x1e1c520);
                w.opObjAnimeCount++;
            }
            Float values5 = asFloat(opDefEntry->values[0]);
            if (teigiFire().tagId == fptosi(values5))
            {
                int opObjCount = w.opObjCount;
                int n21 = opObjCount << 4;
                Pointer<FVector>(n21 + 0x1e1d720)->x = Member(OpDefEntry, values[1], uint32_t(n2 + 0x1e12444));
                Member(FVector, y, uint32_t(n21 + 0x1e1d724)) = Member(OpDefEntry, values[2], uint32_t(n2 + 0x1e12448));
                Member(FVector, z, uint32_t(n21 + 0x1e1d728)) = Member(OpDefEntry, values[3], uint32_t(n2 + 0x1e1244c));
                int n22 = opObjCount << 2;
                Element(OpFires, size, uint32_t(n22 + 0x1e1dd20)) = Member(OpDefEntry, values[4], uint32_t(n2 + 0x1e12450));
                Element(OpFires, kind, uint32_t(n22 + 0x1e1dea0)) = fptosi(asFloat(Member(OpDefEntry, values[5], uint32_t(n2 + 0x1e12454))));
                w.opObjCount++;
            }
            if (*Pointer<uint32_t>(0x2a2238) == fptosi(values5))
                w.opMdsTagCount++;
            i++;
        }
    }

    // void OpC_DrawProcess(): one frame of opening scene C's drawing. The render info and the fog (its colour:
    // opFogColour, which OPMdsLoad sets), the lights by the scene's frame (LightSet), the shadows (KageCheck), the
    // models and their motions, the faces (FaceChange), the dancer's shadow and the dancer (InchikiShadow,
    // DrawDancer), the water (WaterProcess), the effects; a white flash when 0x1DE1B14 is 1 (opCFlash, its level
    // opCFlashLevel from 255 down by 4 a frame, the fog's colour raised to it until it reaches it all: both function
    // statics with their guard bytes); past frame 37.5 of the camera's table once (opCCuePlayed) OpBgmPlay; the
    // fade, MajinBeemProcess, the bomb effect (CBombEffect::Step and Draw). Its words left guest RAM for the native
    // world (world.h: opFogColour, opC...).
    DC_OVERLAY_FUNCTION(title, 0x1dc0550, "OpC_DrawProcess__Fv", void, OpC_DrawProcess, ())
    {
        Frame<0x250> frame;
        World &w = world();
        sceVu0CopyMatrix(frame + 0x60, 0x251b80);
        sceVu0CopyVector(frame + 0xa0, 2432000);
        Float fogFar = asFloat(opFogRate().fogFar);
        int step = opScript().step;
        if (step != 99 && step != 97 && step != 92 && step != 91 && step != 74)
        {
            if (step != 64)
            {
                if (step != 61 && step != 59)
                {
                    if (step != 90 && step != 62 && step != 58)
                        MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 8.0f, Float(65535));
                    else
                        fogFar = Float(10000);
                }
                else
                    fogFar = 600.0f;
            }
            else
                MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 6.0f, Float(65535));
        }
        else
            MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 4.0f, Float(65535));
        MGSetFogParm(asFloat(opFogRate().fogNear), fogFar, w.opFogColour[0], w.opFogColour[1], w.opFogColour[2], asFloat(opFogRate().fogParam2), asFloat(opFogRate().fogParam3));
        int act = opScript().act;
        if (act != 7)
        {
            if (act != 5)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 10);
                for (int i = 0; turn(i < 75); i++)
                {
                    Pointer<CMapObject> mapObject((((i << 4) - i) << 4) + 0x1e1f6b0);
                    sceVu0CopyVector(frame + 0x100, mapObject.address + 16);
                    LightSet(asFloat(Pointer<FVector>(frame + 0x100)->x), asFloat(Member(FVector, y, frame + 0x104)), asFloat(Member(FVector, z, frame + 0x108)), 0);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->draw, int(mapObject.address));
                }
                CTextureManager_ReloadTexture(0x1c75870, 0, 11);
                for (int i2 = 0; turn(i2 < 41); i2++)
                {
                    Pointer<CMapObject> mapObject2((((i2 << 4) - i2) << 4) + 0x1e23df0);
                    sceVu0CopyVector(frame + 0x110, mapObject2.address + 16);
                    LightSet(asFloat(Pointer<FVector>(frame + 0x110)->x), asFloat(Member(FVector, y, frame + 0x114)), asFloat(Member(FVector, z, frame + 0x118)), 0);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject2->vtable)->draw, int(mapObject2.address));
                }
                CTextureManager_ReloadTexture(0x1c75870, 0, 12);
                for (int i3 = 41; turn(i3 < 87); i3++)
                {
                    Pointer<CMapObject> mapObject3((((i3 << 4) - i3) << 4) + 0x1e23df0);
                    sceVu0CopyVector(frame + 0x120, mapObject3.address + 16);
                    LightSet(asFloat(Pointer<FVector>(frame + 0x120)->x), asFloat(Member(FVector, y, frame + 0x124)), asFloat(Member(FVector, z, frame + 0x128)), 0);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject3->vtable)->draw, int(mapObject3.address));
                }
            }
            else
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 10);
                for (int i4 = 0; turn(i4 < 3); i4++)
                {
                    Pointer<CMapObject> mapObject4((((i4 << 4) - i4) << 4) + 0x1e2b6d0);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject4->vtable)->draw, int(mapObject4.address));
                }
                if (int(opScript().step) < 72)
                    callAt<void>(*Pointer<uint32_t>(opNornMapObj(g_machine.ram, 3).vtable + 148), int(0x1e2b9a0));
            }
        }
        else
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 10);
            for (int i5 = 0; turn(i5 < 74); i5++)
            {
                Pointer<CMapObject> mapObject5((((i5 << 4) - i5) << 4) + 0x1e1f6b0);
                sceVu0CopyVector(frame + 0xb0, mapObject5.address + 16);
                LightSet(asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, y, frame + 0xb4)), asFloat(Member(FVector, z, frame + 0xb8)), 0);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapObject5->vtable)->draw, int(mapObject5.address));
            }
            if (opScript().step == 100 && asFloat(Member(CCharacter, motionFrame, uint32_t(w.opDancerScene * 4528 + 0x1e09bc0))) > 262.0f)
            {
                sceVu0CopyVector(frame + 0xc0, 0x1e23d10);
                LightSet(asFloat(Pointer<FVector>(frame + 0xc0)->x), asFloat(Member(FVector, y, frame + 0xc4)), asFloat(Member(FVector, z, frame + 0xc8)), 0);
                callAt<void>(Pointer<CObjectFrameVtbl>(Member(CMapObject, vtable, 0x1e23da0))->draw, int(0x1e23d00));
            }
            else
            {
                sceVu0CopyVector(frame + 0xd0, 0x1e23c20);
                LightSet(asFloat(Pointer<FVector>(frame + 0xd0)->x), asFloat(Member(FVector, y, frame + 0xd4)), asFloat(Member(FVector, z, frame + 0xd8)), 0);
                callAt<void>(Pointer<CObjectFrameVtbl>(Member(CMapObject, vtable, 0x1e23cb0))->draw, int(0x1e23c10));
            }
            CTextureManager_ReloadTexture(0x1c75870, 0, 11);
            for (int i6 = 0; turn(i6 < 26); i6++)
            {
                Pointer<CMapObject> mapObject6((((i6 << 4) - i6) << 4) + 0x1e23df0);
                sceVu0CopyVector(frame + 0xe0, mapObject6.address + 16);
                LightSet(asFloat(Pointer<FVector>(frame + 0xe0)->x), asFloat(Member(FVector, y, frame + 0xe4)), asFloat(Member(FVector, z, frame + 0xe8)), 0);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapObject6->vtable)->draw, int(mapObject6.address));
            }
            CTextureManager_ReloadTexture(0x1c75870, 0, 12);
            for (int i7 = 26; turn(i7 < 62); i7++)
            {
                Pointer<CMapObject> mapObject7((((i7 << 4) - i7) << 4) + 0x1e23df0);
                sceVu0CopyVector(frame + 0xf0, mapObject7.address + 16);
                LightSet(asFloat(Pointer<FVector>(frame + 0xf0)->x), asFloat(Member(FVector, y, frame + 0xf4)), asFloat(Member(FVector, z, frame + 0xf8)), 0);
                callAt<void>(Pointer<CObjectFrameVtbl>(mapObject7->vtable)->draw, int(mapObject7.address));
            }
        }
        if (!w.opCFlashSet)
        {
            w.opCFlash = 0;
            w.opCFlashSet = 1;
        }
        if (!w.opCFlashLevelSet)
        {
            w.opCFlashLevel = 255;
            w.opCFlashLevelSet = 1;
        }
        if (opScript().cue == 1)
        {
            opScript().cue = 0;
            w.opCFlash = 1;
            w.opCFlashLevel = 255;
        }
        if (w.opCFlash != 1)
            w.opCFlashLevel = 255;
        else
        {
            sceVu0CopyMatrix(frame + 0x130, 0x251bc0);
            int n = 0;
            int opCFlashLevel = w.opCFlashLevel;
            Float f = Float(opCFlashLevel);
            if (asFloat(Pointer<FMatrix>(frame + 0x130)->m00) < f)
            {
                Pointer<FMatrix>(frame + 0x130)->m00 = f.bits;
                n = 1;
            }
            int n2 = frame + 0x134;
            Float f2 = Float(opCFlashLevel);
            if (asFloat(Member(FMatrix, m01, uint32_t(n2))) < f2)
            {
                Member(FMatrix, m01, uint32_t(n2)) = f2.bits;
                n = 1;
            }
            int n3 = frame + 0x138;
            Float f3 = Float(opCFlashLevel);
            if (asFloat(Member(FMatrix, m02, uint32_t(n3))) < f3)
            {
                Member(FMatrix, m02, uint32_t(n3)) = f3.bits;
                n = 1;
            }
            w.opCFlashLevel -= 4;
            MGSetPLight(0x251b80, frame + 0x130);
            if (!n)
                w.opCFlash = 0;
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 22);
        int step2 = opScript().step;
        if (step2 != 66 && step2 != 65 && step2 != 64 && step2 != 63)
        {
            if (step2 != 62)
            {
                if (step2 != 71 && step2 != 70 && step2 != 60 && step2 != 58)
                {
                    int n4 = frame + 0x240;
                    *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a2270);
                    DepthOfField(n4, 2, 48, 0);
                }
            }
            else
            {
                int n5 = frame + 0x230;
                *Pointer<uint64_t>(n5) = *Pointer<uint64_t>(0x2a2260);
                DepthOfField(n5, 2, 32, 0);
            }
        }
        else
        {
            int n6 = frame + 0x238;
            *Pointer<uint64_t>(n6) = *Pointer<uint64_t>(0x2a2268);
            DepthOfField(n6, 2, 64, 0);
        }
        if (opScript().act == 5)
        {
            int step3 = opScript().step;
            if (step3 >= 77 && step3 < 86)
            {
                MGGetFBuffBackTex(frame + 0x248);
                CTexture_construct(frame + 0x170);
                Member(CTexture, tex0, frame + 0x198) = Pointer<GsTex0Reg>(frame + 0x248)->value;
                Pointer<IntRect>(frame + 0x220)->x = 0;
                Member(IntRect, y, frame + 0x224) = 0;
                Member(IntRect, w, frame + 0x228) = 640;
                Member(IntRect, h, frame + 0x22c) = 224;
                Pointer<IntRect>(frame + 0x210)->x = 0;
                Member(IntRect, y, frame + 0x214) = 0;
                Member(IntRect, w, frame + 0x218) = 640;
                Member(IntRect, h, frame + 0x21c) = 448;
                set2DSprite6(0, frame + 0x170, frame + 0x210, frame + 0x220, 128, 128, 128, 105);
            }
        }
        for (int i8 = 0; turn(i8 < 23); i8++)
        {
            if (KageCheck(i8) && Pointer<CScriptActor>((((((i8 << 1) + i8) << 2) + i8) << 2) + 0x1de1b30)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, 23);
                Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1ddf938, -1));
                MGBeginDrawShadow(int(texture2->tex0));
                if (!w.opPause)
                    CCharacter_ShadowStep(i8 * 4528 + 0x1defee0);
                if (opScript().act != 5)
                {
                    sceVu0CopyVector(frame + 0x1c0, i8 * 4528 + 0x1defef0);
                    LightSet(asFloat(Pointer<FVector>(frame + 0x1c0)->x), asFloat(Member(FVector, y, frame + 0x1c4)), asFloat(Member(FVector, z, frame + 0x1c8)), 1);
                }
                CCharacter_DrawShadow(i8 * 4528 + 0x1defee0);
                MGEndDrawShadow(52);
            }
        }
        for (int i9 = 0; turn(i9 < 23); i9++)
        {
            if (Pointer<CScriptActor>((((((i9 << 1) + i9) << 2) + i9) << 2) + 0x1de1b30)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(Element(CharaTexOp, texSlot, uint32_t(i9 + 0x1e095b0))));
                if (!w.opPause)
                {
                    int n7 = i9 * 4528 + 0x1defee0;
                    CCharacter_Step(n7);
                    CCharacter_ClothStep(n7, 0);
                }
                if (opScript().act != 5)
                {
                    sceVu0CopyVector(frame + 0x1d0, i9 * 4528 + 0x1defef0);
                    LightSet(asFloat(Pointer<FVector>(frame + 0x1d0)->x), asFloat(Member(FVector, y, frame + 0x1d4)), asFloat(Member(FVector, z, frame + 0x1d8)), 0);
                }
                FaceChange3(i9);
                CCharacter_Draw(i9 * 4528 + 0x1defee0);
            }
        }
        if (opScript().act == 4)
        {
            InchikiShadow();
            DrawDancer();
        }
        int step4 = opScript().step;
        if (step4 >= 67 && step4 < 69)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 10);
            WaterProcess();
        }
        if (opScript().act != 5 && int(opScript().step) < 60)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 23);
            Pointer<CTexture> texture22(CTextureManager_GetTexture2(0x1c75870, 0x1ddf938, -1));
            MGBeginDrawShadow(int(texture22->tex0));
            if (opScript().act != 7)
            {
                for (int i10 = 0; turn(i10 < 75); i10++)
                {
                    int n8 = (((i10 << 4) - i10) << 4) + 0x1e1f6b0;
                    sceVu0CopyVector(frame + 0x1e0, n8 + 16);
                    LightSet(asFloat(Pointer<FVector>(frame + 0x1e0)->x), asFloat(Member(FVector, y, frame + 0x1e4)), asFloat(Member(FVector, z, frame + 0x1e8)), 0);
                    CMapObject_DrawShadow(n8, 0);
                }
            }
            else
            {
                for (int i11 = 0; turn(i11 < 76); i11++)
                {
                    int n9 = (((i11 << 4) - i11) << 4) + 0x1e1f6b0;
                    sceVu0CopyVector(frame + 0x1f0, n9 + 16);
                    LightSet(asFloat(Pointer<FVector>(frame + 0x1f0)->x), asFloat(Member(FVector, y, frame + 0x1f4)), asFloat(Member(FVector, z, frame + 0x1f8)), 0);
                    CMapObject_DrawShadow(n9, 0);
                }
            }
            MGEndDrawShadow(52);
        }
        if (opScript().act != 5 && int(w.opObjCount) > 0)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
            if (!w.opPause && asFloat(w.opCGlow) >= 1.0f)
                CFireOmni_FireStep(0x1e2ab30);
            CFireOmni_FireCreate(0x1e2ab30);
            w.opBScene = Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c));
            sceVu0CopyVector(frame + 0x200, w.opBScene + 544);
            if (opScript().act != 7)
            {
                for (int i12 = 0; turn(i12 < 22); i12++)
                {
                    int n10 = i12 << 4;
                    Float z = asFloat(Member(FVector, z, uint32_t(n10 + 0x1e1d728)));
                    Float y = asFloat(Member(FVector, y, uint32_t(n10 + 0x1e1d724)));
                    opFireA().posX = (10.0f * asFloat(Pointer<FVector>(n10 + 0x1e1d720)->x)).bits;
                    opFireA().posY = (10.0f * y).bits;
                    opFireA().posZ = (10.0f * z).bits;
                    opFireA().posW = 0x3f800000;
                    int n11 = i12 << 2;
                    if (Element(OpFires, kind, uint32_t(n11 + 0x1e1dea0)) == 1)
                    {
                        Float size = asFloat(Element(OpFires, size, uint32_t(n11 + 0x1e1dd20)));
                        CFireOmni_DrawFire(0x1e2ab30, 1, 1, 0x1e095e0, frame + 0x200, size, 3, dptofp(dpmul(0x402e000000000000, fptodp(size))));
                    }
                    else
                        CFireOmni_DrawFire(0x1e2ab30, 1, 1, 0x1e095e0, frame + 0x200, asFloat(Element(OpFires, size, uint32_t(n11 + 0x1e1dd20))), 2, 15.0f);
                }
            }
            else
            {
                for (int i13 = 0; turn(i13 < int(w.opObjCount)); i13++)
                {
                    if (i13 < 22)
                        Member(FVector, y, uint32_t((i13 << 4) + 0x1e1d724)) = Float(-100.0f).bits;
                    int n12 = i13 << 4;
                    Float z2 = asFloat(Member(FVector, z, uint32_t(n12 + 0x1e1d728)));
                    Float y2 = asFloat(Member(FVector, y, uint32_t(n12 + 0x1e1d724)));
                    opFireA().posX = (10.0f * asFloat(Pointer<FVector>(n12 + 0x1e1d720)->x)).bits;
                    opFireA().posY = (10.0f * y2).bits;
                    opFireA().posZ = (10.0f * z2).bits;
                    opFireA().posW = 0x3f800000;
                    int n13 = i13 << 2;
                    if (Element(OpFires, kind, uint32_t(n13 + 0x1e1dea0)) == 1)
                        CFireOmni_DrawFire(0x1e2ab30, 1, 1, 0x1e095e0, frame + 0x200, asFloat(Element(OpFires, size, uint32_t(n13 + 0x1e1dd20))), 3, 15.0f);
                    else
                        CFireOmni_DrawFire(0x1e2ab30, 1, 1, 0x1e095e0, frame + 0x200, asFloat(Element(OpFires, size, uint32_t(n13 + 0x1e1dd20))), 2, 15.0f);
                }
            }
        }
        if (int(opScript().act) >= 5)
        {
            if (opScript().step == 77 && asFloat(Member(CCharacter, motionFrame, uint32_t(w.opDancerScene * 4528 + 0x1e09bc0))) > 37.5f && !w.opCCuePlayed)
            {
                w.opCCuePlayed = 1;
                w.opBgmStop = 0;
                OpBgmPlay();
                CSound_Fade(0x2a252c, 1, -1.0f, 0);
            }
            MajinBeemProcess();
        }
        if (opScript().act == 7)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 17);
            SmokeProcess_title();
        }
        if (int(opScript().act) >= 6)
        {
            if (opScript().clearPending)
            {
                int clearIndex = opScript().clearIndex;
                Float bombArg = asFloat(Element(CScript, bombArg, uint32_t((clearIndex << 2) + 0x1de2050)));
                for (int i14 = 0; turn(i14 < 8); i14++)
                {
                    int n14 = ((clearIndex << 3) + clearIndex) << 5;
                    sceVu0CopyVector((i14 << 4) + (n14 + 0x1e2ba90), (clearIndex << 4) + 0x1de2020);
                    int n15 = i14 << 2;
                    Element(CBombEffect, phase, uint32_t(n15 + (n14 + 0x1e2bb10))) = 0;
                    Element(CBombEffect, timer, uint32_t(n15 + (n14 + 0x1e2bb30))) = 0 - ((i14 << 1) + i14);
                    Element(CBombEffect, alpha, uint32_t(n15 + (n14 + 0x1e2bb70))) = Float(128.0f).bits;
                    Element(CBombEffect, size, uint32_t(n15 + (n14 + 0x1e2bb50))) = bombArg.bits;
                    Element(CBombEffect, active, uint32_t(n15 + (n14 + 0x1e2bb90))) = 1;
                }
                int n16 = ((clearIndex << 3) + clearIndex) << 5;
                Member(CBombEffect, phase[0], uint32_t(n16 + 0x1e2bb10)) = 2;
                Member(CBombEffect, phase[1], uint32_t(n16 + 0x1e2bb14)) = 1;
                Member(CBombEffect, alpha[5], uint32_t(n16 + 0x1e2bb84)) = Float(32.0f).bits;
                Member(CBombEffect, alpha[6], uint32_t(n16 + 0x1e2bb88)) = Float(32.0f).bits;
                Member(CBombEffect, alpha[7], uint32_t(n16 + 0x1e2bb8c)) = Float(32.0f).bits;
                opScript().clearPending = 0;
            }
            CTextureManager_ReloadTexture(0x1c75870, 0, 17);
            int n17;
            if (opScript().step == 100)
                n17 = 1;
            else
                n17 = 0;
            for (int i15 = 0; turn(i15 < 3); i15++)
            {
                if (!w.opPause)
                    CBombEffect_Step((((i15 << 3) + i15) << 5) + 0x1e2ba90);
                CBombEffect_Draw((((i15 << 3) + i15) << 5) + 0x1e2ba90, 0x1e095e0, n17);
            }
        }
        sceVu0CopyMatrix(0x251b80, frame + 0x60);
        sceVu0CopyVector(2432000, frame + 0xa0);
        MGSetPLight(0x251b80, 0x251bc0);
        MGSetAmbient(2432000);
    }

    // void OpB_InitProcess(): opening scene B's set-up. The scene's table (0x1DD6A20, 9 x 32 bytes) copied to the
    // frame; the background reads waited out (ReadBGSync), the scene's pack read (0x1DDE848), the camera and the sound
    // (four channels to volume 0, the music's stop word cleared: opBgmStop; OpBgmPlay, the scene's sounds and
    // OpPlayVolSE), the scene's list read (OPAnalyz, OPMdsLoad); its models loaded (0x1262B0; the fifth and sixth:
    // opBEntryModel) and their objects made, the characters' motions, the map's models; the effects (0x165C90,
    // 0x165D00) for the scene's twelve entries; a word (opBClearedWord) and 0x1DE1B20 cleared. Its words left guest RAM
    // for the native world (world.h: opBgmStop, opBEntryModel, opBClearedWord).
    DC_OVERLAY_FUNCTION(title, 0x1db9470, "OpB_InitProcess__Fv", void, OpB_InitProcess, ())
    {
        Frame<0xe10> frame;
        World &w = world();
        int i = 0x1dd6a20;
        int i2 = frame + 0x80;
        int i3 = 9;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        do
        {
        } while (turn(ReadBGSync()));
        Member(OpBInitProcessFrame, textures[5].name, frame + 0xbc) = GetPackFile2(w.readBuffer, 0x1dde848, 0);
        Member(OpBInitProcessFrame, textures[6].name, frame + 0xc8) = GetPackFile2(w.readBuffer, 0x1dde858, 0);
        Member(OpBInitProcessFrame, textures[7].name, frame + 0xd4) = GetPackFile2(w.readBuffer, 0x1dde868, 0);
        Member(OpBInitProcessFrame, textures[8].name, frame + 0xe0) = GetPackFile2(w.readBuffer, 0x1dde878, 0);
        Member(OpBInitProcessFrame, textures[9].name, frame + 0xec) = GetPackFile2(w.readBuffer, 0x1dde888, 0);
        Member(OpBInitProcessFrame, textures[10].name, frame + 0xf8) = GetPackFile2(w.readBuffer, 0x1dde898, 0);
        Member(OpBInitProcessFrame, textures[11].name, frame + 0x104) = GetPackFile2(w.readBuffer, 0x1dde8a8, 0);
        Member(OpBInitProcessFrame, textures[12].name, frame + 0x110) = GetPackFile2(w.readBuffer, 0x1dde8b8, 0);
        Member(OpBInitProcessFrame, textures[13].name, frame + 0x11c) = GetPackFile2(w.readBuffer, 0x1dde8c8, 0);
        Member(OpBInitProcessFrame, textures[14].name, frame + 0x128) = GetPackFile2(w.readBuffer, 0x1dde8d8, 0);
        Member(OpBInitProcessFrame, textures[15].name, frame + 0x134) = GetPackFile2(w.readBuffer, 0x1dde8e8, 0);
        Member(OpBInitProcessFrame, textures[16].name, frame + 0x140) = GetPackFile2(w.readBuffer, 0x1dde8f8, 0);
        Member(OpBInitProcessFrame, textures[17].name, frame + 0x14c) = GetPackFile2(w.readBuffer, 0x1dde908, 0);
        Member(OpBInitProcessFrame, textures[18].name, frame + 0x158) = GetPackFile2(w.readBuffer, 0x1dde918, 0);
        Member(OpBInitProcessFrame, textures[19].name, frame + 0x164) = GetPackFile2(w.readBuffer, 0x1dde928, 0);
        Member(OpBInitProcessFrame, textures[20].name, frame + 0x170) = GetPackFile2(w.readBuffer, 0x1dde938, 0);
        Member(OpBInitProcessFrame, textures[21].name, frame + 0x17c) = GetPackFile2(w.readBuffer, 0x1dde948, 0);
        Member(OpBInitProcessFrame, textures[22].name, frame + 0x188) = GetPackFile2(w.readBuffer, 0x1dde958, 0);
        CTextureManager_Initialize(0x1c75870, 16352);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x80);
        opCharaTex().texSlot[9] = 2;
        opCharaTex().texSlot[11] = 22;
        opCharaTex().texSlot[8] = 22;
        opCharaTex().texSlot[10] = 22;
        CSound_SetReverb(0x2a252c, 0, 4, 30);
        CSound_SetReverb(0x2a252c, 1, 4, 5);
        CSound_LoadSoundFileFromPack(0x2a252c, 0x1dde968, w.readBuffer);
        CSound_SetVol(0x2a252c, 15, 256);
        CSound_SetVol(0x2a252c, 14, 256);
        CSound_SetVol(0x2a252c, 13, 256);
        CSound_SetVol(0x2a252c, 12, 256);
        w.opBgmStop = 0;
        OpBgmPlay();
        CSound_SQ_Play(0x2a252c, 1, 0);
        OpPlayVolSE(15, 16, 22, asFloat(*Pointer<uint32_t>(0x2a1890)));
        CSound_Step(0x2a252c);
        CSound_SE_Play2(0x2a252c, 15, 16, 21, 0);
        w.opObjCount = 0;
        OPAnalyz(0x1dde978);
        OPMdsLoad();
        int i4 = 0x1dd6b40;
        int i5 = frame + 0x1a0;
        int i6 = 68;
        do
        {
            Quad quad3 = *Pointer<Quad>(i4);
            Quad quad4 = *Pointer<Quad>(i4 + 16);
            i4 += 32;
            i6--;
            *Pointer<Quad>(i5) = quad3;
            *Pointer<Quad>(i5 + 16) = quad4;
            i5 += 32;
        } while (turn(i6 > 0));
        CFrameAttr_construct(frame + 0xa20);
        Member(FrameAttributes, renderByte, frame + 0xa2c) = 1;
        mapDataBuffer().used = 0;
        int loadMDSFile2 = 0;
        for (int i7 = 0; turn(i7 < 68); i7++)
        {
            int n = i7 << 5;
            int model = Pointer<OpBInitProcessFrame>(n + (frame + 0))->models[0].model;
            if (model)
            {
                LoadFile(model, w.readBuffer, 0);
                loadMDSFile2 = LoadMDSFile2(w.readBuffer, 0x1defeb0, 2, 0, 0);
            }
            if (i7 == 4)
                w.opBEntryModel[0] = loadMDSFile2;
            if (i7 == 5)
                w.opBEntryModel[1] = loadMDSFile2;
            if (i7 >= 54 && i7 < 66)
                Element(ObjAnimeSeq, frames, uint32_t((i7 << 2) + 0x1e2a278)) = loadMDSFile2;
            CFrame_SetAttr(loadMDSFile2, frame + 0xa20, 1, 64);
            SetFrameAttr(loadMDSFile2, 1);
            int n2 = ((i7 << 4) - i7) << 4;
            Pointer<CMapObject> mapObject(n2 + 0x1e1f6b0);
            CMapObject_Initialize(mapObject);
            CObjectFrame_SetFrame(mapObject, loadMDSFile2, 0);
            Member(CMapObject, index, uint32_t(n2 + 0x1e1f798)) = 0;
            Member(CMapObject, category, uint32_t(n2 + 0x1e1f794)) = 0;
            Pointer<OpBInitProcessFrame> opBInitProcessFrame(n + (frame + 0));
            Float f = 10.0f * asFloat(opBInitProcessFrame->models[0].posZ);
            Float f2 = 10.0f * asFloat(opBInitProcessFrame->models[0].posY);
            Pointer<FVector3>(frame + 0xdd0)->x = (10.0f * asFloat(opBInitProcessFrame->models[0].posX)).bits;
            Member(FVector3, y, frame + 0xdd4) = f2.bits;
            Member(FVector3, z, frame + 0xdd8) = f.bits;
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->setPositionVec, int(mapObject.address), int(frame + 0xdd0), 0);
            uint64_t fptodp2 = fptodp(asFloat(Pointer<OpBInitProcessFrame>(n + (frame + 0))->models[0].rotZ));
            uint64_t dpmul2 = dpmul(*Pointer<uint64_t>(0x2a1808), fptodp2);
            uint64_t dpdiv2 = dpdiv(dpmul2, litodp(180));
            dptofp(dpdiv2);
            uint64_t fptodp3 = fptodp(asFloat(Pointer<OpBInitProcessFrame>(n + (frame + 0))->models[0].rotY));
            uint64_t dpmul3 = dpmul(*Pointer<uint64_t>(0x2a1808), fptodp3);
            uint64_t dpdiv3 = dpdiv(dpmul3, litodp(180));
            dptofp(dpdiv3);
            Float rotX = asFloat(Pointer<OpBInitProcessFrame>(n + (frame + 0))->models[0].rotX);
            uint64_t fptodp4 = fptodp(rotX);
            uint64_t dpmul4 = dpmul(*Pointer<uint64_t>(0x2a1808), fptodp4);
            Pointer<FVector3>(frame + 0xde0)->x = dptofp(dpdiv(dpmul4, litodp(180))).bits;
            Member(FVector3, y, frame + 0xde4) = dptofp(dpdiv3).bits;
            Member(FVector3, z, frame + 0xde8) = dptofp(dpdiv2).bits;
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->setRotationVec, int(mapObject.address), int(frame + 0xde0), Float(rotX));
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->frameObjectOnOff, int(mapObject.address), int(0x1dde988), 0);
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->frameObjectOnOff, int(mapObject.address), int(0x1dde990), 0);
            int shadowModel = Pointer<OpBInitProcessFrame>(n + (frame + 0))->models[0].shadowModel;
            if (shadowModel)
            {
                LoadFile(shadowModel, w.readBuffer, 0);
                mapObject->shadowFrame = LoadMDSFile2(w.readBuffer, 0x1defeb0, 14, 0, 0);
                mapObject->shadowY = Float(-20.0f).bits;
            }
        }
        int i8 = 0x1dd73c0;
        int i9 = frame + 0xa80;
        int i10 = 23;
        do
        {
            Quad quad5 = *Pointer<Quad>(i8);
            Quad quad6 = *Pointer<Quad>(i8 + 16);
            i8 += 32;
            i10--;
            *Pointer<Quad>(i9) = quad5;
            *Pointer<Quad>(i9 + 16) = quad6;
            i9 += 32;
        } while (turn(i10 > 0));
        for (int i11 = 0; turn(i11 < 23); i11++)
        {
            int n3 = i11 << 5;
            int model2 = Pointer<OpBInitProcessFrame>(n3 + (frame + 0))->models2[0].model;
            if (model2)
            {
                LoadFile(model2, w.readBuffer, 0);
                loadMDSFile2 = LoadMDSFile2(w.readBuffer, 0x1defeb0, 2, 0, 0);
            }
            if (i11 > 0)
            {
                CFrame_SetAttr(loadMDSFile2, frame + 0xa20, 1, 64);
                SetFrameAttr(loadMDSFile2, 1);
            }
            if (!i11)
            {
                int frame2 = CFrame_SearchFrame(loadMDSFile2, 0x1dde998);
                sceVu0CopyVector(frame + 0xd60, frame2 + 544);
                Member(FVector, y, frame + 0xd64) = (asFloat(Member(FVector, y, frame + 0xd64)) + 30.0f).bits;
                Member(FVector, z, frame + 0xd68) = (asFloat(Member(FVector, z, frame + 0xd68)) - 300.0f).bits;
                CFrame_SetPosition(frame2, frame + 0xd60);
            }
            int n4 = ((i11 << 4) - i11) << 4;
            Pointer<CMapObject> mapObject2(n4 + 0x1e23df0);
            CMapObject_Initialize(mapObject2);
            CObjectFrame_SetFrame(mapObject2, loadMDSFile2, 0);
            Member(CMapObject, index, uint32_t(n4 + 0x1e23ed8)) = 0;
            Member(CMapObject, category, uint32_t(n4 + 0x1e23ed4)) = 0;
            Pointer<OpBInitProcessFrame> opBInitProcessFrame2(n3 + (frame + 0));
            Float f3 = 10.0f * asFloat(opBInitProcessFrame2->models2[0].posZ);
            Float f4 = 10.0f * asFloat(opBInitProcessFrame2->models2[0].posY);
            Pointer<FVector3>(frame + 0xdf0)->x = (10.0f * asFloat(opBInitProcessFrame2->models2[0].posX)).bits;
            Member(FVector3, y, frame + 0xdf4) = f4.bits;
            Member(FVector3, z, frame + 0xdf8) = f3.bits;
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject2->vtable)->setPositionVec, int(mapObject2.address), int(frame + 0xdf0), 0);
            uint64_t fptodp5 = fptodp(asFloat(Pointer<OpBInitProcessFrame>(n3 + (frame + 0))->models2[0].rotZ));
            uint64_t dpmul5 = dpmul(*Pointer<uint64_t>(0x2a1808), fptodp5);
            uint64_t dpdiv4 = dpdiv(dpmul5, litodp(180));
            dptofp(dpdiv4);
            uint64_t fptodp6 = fptodp(asFloat(Pointer<OpBInitProcessFrame>(n3 + (frame + 0))->models2[0].rotY));
            uint64_t dpmul6 = dpmul(*Pointer<uint64_t>(0x2a1808), fptodp6);
            uint64_t dpdiv5 = dpdiv(dpmul6, litodp(180));
            dptofp(dpdiv5);
            Float rotX2 = asFloat(Pointer<OpBInitProcessFrame>(n3 + (frame + 0))->models2[0].rotX);
            uint64_t fptodp7 = fptodp(rotX2);
            uint64_t dpmul7 = dpmul(*Pointer<uint64_t>(0x2a1808), fptodp7);
            Pointer<FVector3>(frame + 0xe00)->x = dptofp(dpdiv(dpmul7, litodp(180))).bits;
            Member(FVector3, y, frame + 0xe04) = dptofp(dpdiv5).bits;
            Member(FVector3, z, frame + 0xe08) = dptofp(dpdiv4).bits;
            callAt<void>(Pointer<CObjectFrameVtbl>(mapObject2->vtable)->setRotationVec, int(mapObject2.address), int(frame + 0xe00), Float(rotX2));
        }
        LoadFile(0x1dde9a0, w.readBuffer, 0);
        opCharaDataBuffer(g_machine.ram, 6).used = 0;
        CCharacter_LoadPackData(0x1df9e10, w.readBuffer, 0x1dde9b8, 0x1defe60, 0);
        CFrameAttr_construct(frame + 0xd70);
        Member(FrameAttributes, scissor, frame + 0xd78) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 9).rootFrame, frame + 0xd70, 1, 4);
        opChara(g_machine.ram, 9).motionFrame = Float(10.0f).bits;
        opChara(g_machine.ram, 9).motionSpeed = *Pointer<uint32_t>(0x2a1a84);
        opChara(g_machine.ram, 9).stepMotion = 0;
        opChara(g_machine.ram, 9).lastMotion = 0;
        OBJ_ANIME_SEQ_Initialize(0x1e2a200);
        opFuusya(g_machine.ram, 0).type = 0;
        opFuusya(g_machine.ram, 0).mode = 0;
        opFuusya(g_machine.ram, 0).start[2] = 0;
        opFuusya(g_machine.ram, 0).start[1] = 0;
        opFuusya(g_machine.ram, 0).start[0] = 0;
        opFuusya(g_machine.ram, 0).end[2] = 0;
        opFuusya(g_machine.ram, 0).end[1] = 0;
        opFuusya(g_machine.ram, 0).end[0] = 0;
        opFuusya(g_machine.ram, 0).speed[1] = 0;
        opFuusya(g_machine.ram, 0).speed[0] = 0;
        opFuusya(g_machine.ram, 0).speed[2] = Float(-0.5f).bits;
        at_105568(0x1e2a200);
        InitObjAnime(w.opBEntryModel[0], 0x1e2a200);
        OBJ_ANIME_SEQ_Initialize(0x1e2a290);
        opFuusya(g_machine.ram, 1).type = 0;
        opFuusya(g_machine.ram, 1).mode = 0;
        opFuusya(g_machine.ram, 1).start[2] = 0;
        opFuusya(g_machine.ram, 1).start[1] = 0;
        opFuusya(g_machine.ram, 1).start[0] = 0;
        opFuusya(g_machine.ram, 1).end[2] = 0;
        opFuusya(g_machine.ram, 1).end[1] = 0;
        opFuusya(g_machine.ram, 1).end[0] = 0;
        opFuusya(g_machine.ram, 1).speed[1] = 0;
        opFuusya(g_machine.ram, 1).speed[0] = 0;
        opFuusya(g_machine.ram, 1).speed[2] = Float(-0.5f).bits;
        at_105568(0x1e2a290);
        InitObjAnime(w.opBEntryModel[1], 0x1e2a290);
        int i12 = 0;
        for (;;)
        {
            if (i12 >= 12)
            {
                w.opBClearedWord = 0;
                opScript().initAct = 0;
                return;
            }
            loopTurned();
            int n5 = ((i12 << 3) + i12) << 4;
            int n6 = n5 + 0x1e2a380;
            OBJ_ANIME_SEQ_Initialize(n6);
            Member(ObjAnimeSeq, type, uint32_t(n5 + 0x1e2a390)) = 3;
            Member(ObjAnimeSeq, mode, uint32_t(n5 + 0x1e2a394)) = 4;
            Member(ObjAnimeSeq, start[2], uint32_t(n5 + 0x1e2a3a8)) = Float(80.0f).bits;
            Member(ObjAnimeSeq, start[1], uint32_t(n5 + 0x1e2a3a4)) = Float(80.0f).bits;
            Member(ObjAnimeSeq, start[0], uint32_t(n5 + 0x1e2a3a0)) = Float(80.0f).bits;
            Member(ObjAnimeSeq, end[2], uint32_t(n5 + 0x1e2a3b8)) = Float(128.0f).bits;
            Member(ObjAnimeSeq, end[1], uint32_t(n5 + 0x1e2a3b4)) = Float(128.0f).bits;
            Member(ObjAnimeSeq, end[0], uint32_t(n5 + 0x1e2a3b0)) = Float(128.0f).bits;
            at_105568(n6);
            InitObjAnime(*Pointer<uint32_t>((i12 << 2) + 0x1e2a350), n6);
            i12++;
        }
    }

    // void OpC_InitProcess(): the opening's scene C set-up: its script analysed (OPAnalyz), the textures (Initialize,
    // LoadTextureBlock), the map (MapLoad) and the models (OPMdsLoad), the characters' packs, the water (CWater:
    // size, vertices, colour, parameters), the object animations, the sound file from the pack with its reverb and
    // volume, the music's count and started flag cleared (opCMusicCount, opCMusicStarted), the beam's point and the
    // glow (opCBeamPoint 0, opCGlow 1.0). It loads files (LoadFile), which waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_ROUTINE(title, 0x1dbc030, "OpC_InitProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dbc054: goto L1dbc054;
        case 0x1dbc04c: goto L1dbc04c;
        case 0x1dbc06c: goto L1dbc06c;
        case 0x1dbc0a8: goto L1dbc0a8;
        case 0x1dbc0c8: goto L1dbc0c8;
        case 0x1dbc0e8: goto L1dbc0e8;
        case 0x1dbc108: goto L1dbc108;
        case 0x1dbc128: goto L1dbc128;
        case 0x1dbc148: goto L1dbc148;
        case 0x1dbc164: goto L1dbc164;
        case 0x1dbc180: goto L1dbc180;
        case 0x1dbc19c: goto L1dbc19c;
        case 0x1dbc1b8: goto L1dbc1b8;
        case 0x1dbc1d4: goto L1dbc1d4;
        case 0x1dbc1f0: goto L1dbc1f0;
        case 0x1dbc20c: goto L1dbc20c;
        case 0x1dbc228: goto L1dbc228;
        case 0x1dbc244: goto L1dbc244;
        case 0x1dbc260: goto L1dbc260;
        case 0x1dbc27c: goto L1dbc27c;
        case 0x1dbc294: goto L1dbc294;
        case 0x1dbc2ac: goto L1dbc2ac;
        case 0x1dbc2c4: goto L1dbc2c4;
        case 0x1dbc2dc: goto L1dbc2dc;
        case 0x1dbc304: goto L1dbc304;
        case 0x1dbc32c: goto L1dbc32c;
        case 0x1dbc354: goto L1dbc354;
        case 0x1dbc37c: goto L1dbc37c;
        case 0x1dbc3a4: goto L1dbc3a4;
        case 0x1dbc3cc: goto L1dbc3cc;
        case 0x1dbc3f4: goto L1dbc3f4;
        case 0x1dbc41c: goto L1dbc41c;
        case 0x1dbc444: goto L1dbc444;
        case 0x1dbc478: goto L1dbc478;
        case 0x1dbc550: goto L1dbc550;
        case 0x1dbc568: goto L1dbc568;
        case 0x1dbc580: goto L1dbc580;
        case 0x1dbc594: goto L1dbc594;
        case 0x1dbc5a8: goto L1dbc5a8;
        case 0x1dbc5bc: goto L1dbc5bc;
        case 0x1dbc5d0: goto L1dbc5d0;
        case 0x1dbc5e4: goto L1dbc5e4;
        case 0x1dbc61c: goto L1dbc61c;
        case 0x1dbc654: goto L1dbc654;
        case 0x1dbc68c: goto L1dbc68c;
        case 0x1dbc698: goto L1dbc698;
        case 0x1dbc6d0: goto L1dbc6d0;
        case 0x1dbc6dc: goto L1dbc6dc;
        case 0x1dbc6fc: goto L1dbc6fc;
        case 0x1dbc74c: goto L1dbc74c;
        case 0x1dbc758: goto L1dbc758;
        case 0x1dbc778: goto L1dbc778;
        case 0x1dbc7c8: goto L1dbc7c8;
        case 0x1dbc7d4: goto L1dbc7d4;
        case 0x1dbc7f4: goto L1dbc7f4;
        case 0x1dbc844: goto L1dbc844;
        case 0x1dbc850: goto L1dbc850;
        case 0x1dbc870: goto L1dbc870;
        case 0x1dbc8c8: goto L1dbc8c8;
        case 0x1dbc8d4: goto L1dbc8d4;
        case 0x1dbc8f4: goto L1dbc8f4;
        case 0x1dbc930: goto L1dbc930;
        case 0x1dbc938: goto L1dbc938;
        case 0x1dbc940: goto L1dbc940;
        case 0x1dbc970: goto L1dbc970;
        case 0x1dbca38: goto L1dbca38;
        case 0x1dbca54: goto L1dbca54;
        case 0x1dbc94c: goto L1dbc94c;
        case 0x1dbca94: goto L1dbca94;
        case 0x1dbcb38: goto L1dbcb38;
        case 0x1dbcb58: goto L1dbcb58;
        case 0x1dbca70: goto L1dbca70;
        case 0x1dbcb78: goto L1dbcb78;
        case 0x1dbcbe8: goto L1dbcbe8;
        case 0x1dbcc00: goto L1dbcc00;
        case 0x1dbcc60: goto L1dbcc60;
        case 0x1dbcc84: goto L1dbcc84;
        case 0x1dbcca4: goto L1dbcca4;
        case 0x1dbccc8: goto L1dbccc8;
        case 0x1dbcce8: goto L1dbcce8;
        case 0x1dbcd00: goto L1dbcd00;
        case 0x1dbccf4: goto L1dbccf4;
        case 0x1dbcd50: goto L1dbcd50;
        default: break;
        }
        call.open(0x3d0, saves);
        for (;;)
        {
        L1dbc04c:
            if (call.callGuest(8, 0x13ee30, 0x1dbc054)) // ReadBGSync
                return;
        L1dbc054:
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbc04c))
                return;
        }
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd7b60;
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[4].ud[0] = 9;
        for (;;)
        {
        L1dbc06c:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dbc06c))
                return;
        }
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded08;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc0a8)) // GetPackFile
            return;
    L1dbc0a8:
        r[16].ud[0] = sx(call.sp() + 0xa8);
        DC_MEMBER(TextureFileEntry, name, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded18;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc0c8)) // GetPackFile
            return;
    L1dbc0c8:
        r[17].ud[0] = sx(call.sp() + 0xb4);
        DC_MEMBER(TextureFileEntry, name, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded28;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc0e8)) // GetPackFile
            return;
    L1dbc0e8:
        r[18].ud[0] = sx(call.sp() + 0xc0);
        DC_MEMBER(TextureFileEntry, name, call.ram, r[18].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded38;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc108)) // GetPackFile
            return;
    L1dbc108:
        r[19].ud[0] = sx(call.sp() + 0xcc);
        DC_MEMBER(TextureFileEntry, name, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc128)) // GetPackFile
            return;
    L1dbc128:
        r[20].ud[0] = sx(call.sp() + 0xd8);
        DC_MEMBER(TextureFileEntry, name, call.ram, r[20].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc148)) // GetPackFile
            return;
    L1dbc148:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0xe4) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc164)) // GetPackFile
            return;
    L1dbc164:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0xf0) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc180)) // GetPackFile
            return;
    L1dbc180:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0xfc) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc19c)) // GetPackFile
            return;
    L1dbc19c:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x108) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc1b8)) // GetPackFile
            return;
    L1dbc1b8:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x114) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeda8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc1d4)) // GetPackFile
            return;
    L1dbc1d4:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x120) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedb8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc1f0)) // GetPackFile
            return;
    L1dbc1f0:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x12c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedc8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc20c)) // GetPackFile
            return;
    L1dbc20c:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x138) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedd8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc228)) // GetPackFile
            return;
    L1dbc228:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x144) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddede8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc244)) // GetPackFile
            return;
    L1dbc244:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x150) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedf8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc260)) // GetPackFile
            return;
    L1dbc260:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x15c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee08;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc27c)) // GetPackFile
            return;
    L1dbc27c:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x168) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1dbc294)) // CTextureManager::Initialize
            return;
    L1dbc294:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x133f20, 0x1dbc2ac)) // CTextureManager::LoadTextureBlock
            return;
    L1dbc2ac:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddee20;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dbc2c4)) // LoadFile
            return;
    L1dbc2c4:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee38;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc2dc)) // GetPackFile
            return;
    L1dbc2dc:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x60) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x64) = 0xc;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x68) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc304)) // GetPackFile
            return;
    L1dbc304:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x70) = 0xc;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x74) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc32c)) // GetPackFile
            return;
    L1dbc32c:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x78) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x7c) = 2;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x80) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc354)) // GetPackFile
            return;
    L1dbc354:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x84) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x88) = 2;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x8c) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc37c)) // GetPackFile
            return;
    L1dbc37c:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x90) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x94) = 0xd;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x98) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc3a4)) // GetPackFile
            return;
    L1dbc3a4:
        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xa0) = 0xe;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0xa4) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc3cc)) // GetPackFile
            return;
    L1dbc3cc:
        DC_MEMBER(TextureFileEntry, name, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xac) = 7;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0xb0) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeea8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc3f4)) // GetPackFile
            return;
    L1dbc3f4:
        DC_MEMBER(TextureFileEntry, name, call.ram, r[17].uw[0]) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xb8) = 7;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0xbc) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeeb8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc41c)) // GetPackFile
            return;
    L1dbc41c:
        DC_MEMBER(TextureFileEntry, name, call.ram, r[18].uw[0]) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xc4) = 8;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0xc8) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeec8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc444)) // GetPackFile
            return;
    L1dbc444:
        DC_MEMBER(TextureFileEntry, name, call.ram, r[19].uw[0]) = r[2].uw[0];
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xd0) = 8;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0xd4) = 0;
        DC_MEMBER(TextureFileEntry, name, call.ram, r[20].uw[0]) = 0;
        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0xdc) = 0;
        DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0xe0) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x133f20, 0x1dbc478)) // CTextureManager::LoadTextureBlock
            return;
    L1dbc478:
        r[4].ud[0] = 2;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[11] = static_cast<uint8_t>(r[4].uw[0]);
        r[3].ud[0] = 0xd;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[12] = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[13] = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = 3;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[9] = static_cast<uint8_t>(r[6].uw[0]);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[11] = static_cast<uint8_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[12] = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[13] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[14] = static_cast<uint8_t>(4);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[15] = static_cast<uint8_t>(5);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[16] = static_cast<uint8_t>(6);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[17] = static_cast<uint8_t>(7);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[18] = static_cast<uint8_t>(8);
        r[2].ud[0] = 9;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[19] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[20] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0xf;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[1] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[4] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[3] = static_cast<uint8_t>(0x10);
        r[2].ud[0] = 0x11;
        r[1].ud[0] = 0x1e10000;
        opCharaTex(call.ram).texSlot[5] = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        r[7].ud[0] = 0x14;
        if (call.callGuest(8, 0x143c50, 0x1dbc550)) // CSound::SetReverb
            return;
    L1dbc550:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6].ud[0] = 4;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x143c50, 0x1dbc568)) // CSound::SetReverb
            return;
    L1dbc568:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeed8;
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1dbc580)) // CSound::LoadSoundFileFromPack
            return;
    L1dbc580:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dbc594)) // CSound::SetVol
            return;
    L1dbc594:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xe;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dbc5a8)) // CSound::SetVol
            return;
    L1dbc5a8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xd;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dbc5bc)) // CSound::SetVol
            return;
    L1dbc5bc:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xc;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1dbc5d0)) // CSound::SetVol
            return;
    L1dbc5d0:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6] = {};
        if (call.callGuest(8, 0x145220, 0x1dbc5e4)) // CSound::SQ_Play
            return;
    L1dbc5e4:
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd7c80;
        r[4].ud[0] = sx(call.sp() + 0x180);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        f[12] = 0x42480000;
        r[2].ud[0] = 0x43fa0000;
        f[13] = r[2].uw[0];
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x15;
        if (call.callGuest(8, 0x1db0f40, 0x1dbc61c)) // OpPlayVolPanSE
            return;
    L1dbc61c:
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd7c90;
        r[4].ud[0] = sx(call.sp() + 0x190);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        f[12] = 0x42480000;
        r[2].ud[0] = 0x43fa0000;
        f[13] = r[2].uw[0];
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x16;
        if (call.callGuest(8, 0x1db0f40, 0x1dbc654)) // OpPlayVolPanSE
            return;
    L1dbc654:
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd7ca0;
        r[4].ud[0] = sx(call.sp() + 0x1a0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[4].uw[0], &r[2]);
        f[12] = 0x42c80000;
        r[2].ud[0] = 0x43960000;
        f[13] = r[2].uw[0];
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x18;
        if (call.callGuest(8, 0x1db0f40, 0x1dbc68c)) // OpPlayVolPanSE
            return;
    L1dbc68c:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x145f20, 0x1dbc698)) // CSound::Step
            return;
    L1dbc698:
        w.opCMusicStarted = 0;
        w.opCMusicCount = 0;
        r[1].ud[0] = 0x1df0000;
        opCharaDataBuffer(call.ram, 0).used = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1dfc170;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddeee8;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe00;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbc6d0)) // CCharacter::LoadPackData
            return;
    L1dbc6d0:
        r[4].ud[0] = sx(call.sp() + 0x1b0);
        if (call.callGuest(8, 0x127d40, 0x1dbc6dc)) // CFrameAttr::CFrameAttr
            return;
    L1dbc6dc:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x1b8) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 11).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc6fc)) // CFrame::SetAttr
            return;
    L1dbc6fc:
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).motionFrame = 0x41200000;
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 11).lastMotion = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1e02b90;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddeef8;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe00;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbc74c)) // CCharacter::LoadPackData
            return;
    L1dbc74c:
        r[4].ud[0] = sx(call.sp() + 0x210);
        if (call.callGuest(8, 0x127d40, 0x1dbc758)) // CFrameAttr::CFrameAttr
            return;
    L1dbc758:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x218) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 17).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x210);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc778)) // CFrame::SetAttr
            return;
    L1dbc778:
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 17).motionFrame = 0x41200000;
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 17).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 17).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 17).lastMotion = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1e03d40;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddef08;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe00;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbc7c8)) // CCharacter::LoadPackData
            return;
    L1dbc7c8:
        r[4].ud[0] = sx(call.sp() + 0x270);
        if (call.callGuest(8, 0x127d40, 0x1dbc7d4)) // CFrameAttr::CFrameAttr
            return;
    L1dbc7d4:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x278) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 18).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x270);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc7f4)) // CFrame::SetAttr
            return;
    L1dbc7f4:
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 18).motionFrame = 0x41200000;
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 18).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 18).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 18).lastMotion = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1dfd320;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddef18;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe00;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbc844)) // CCharacter::LoadPackData
            return;
    L1dbc844:
        r[4].ud[0] = sx(call.sp() + 0x2d0);
        if (call.callGuest(8, 0x127d40, 0x1dbc850)) // CFrameAttr::CFrameAttr
            return;
    L1dbc850:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x2d8) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 12).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x2d0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc870)) // CFrame::SetAttr
            return;
    L1dbc870:
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 12).motionFrame = 0x41200000;
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 12).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 12).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 12).lastMotion = 0;
        r[1].ud[0] = 0x1df0000;
        opCharaDataBuffer(call.ram, 6).used = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1dfe4d0;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddef28;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbc8c8)) // CCharacter::LoadPackData
            return;
    L1dbc8c8:
        r[4].ud[0] = sx(call.sp() + 0x330);
        if (call.callGuest(8, 0x127d40, 0x1dbc8d4)) // CFrameAttr::CFrameAttr
            return;
    L1dbc8d4:
        DC_MEMBER(FrameAttributes, scissor, call.ram, call.sp() + 0x338) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(opChara(call.ram, 13).rootFrame);
        r[5].ud[0] = sx(call.sp() + 0x330);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc8f4)) // CFrame::SetAttr
            return;
    L1dbc8f4:
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 13).motionFrame = 0x41200000;
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 13).motionSpeed = f[0];
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 13).stepMotion = 0;
        r[1].ud[0] = 0x1e00000;
        opChara(call.ram, 13).lastMotion = 0;
        world().opObjCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddef40;
        if (call.callGuest(8, 0x1db1400, 0x1dbc930)) // OPAnalyz
            return;
    L1dbc930:
        if (call.callGuest(8, 0x1db2930, 0x1dbc938)) // OPMdsLoad
            return;
    L1dbc938:
        if (call.callGuest(8, 0x1dbe5a0, 0x1dbc940)) // MapLoad
            return;
    L1dbc940:
        r[16] = {};
        goto L1dbca58;
        for (;;)
        {
        L1dbc94c:
            r[17].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = 0x1e2ab70;
            r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4] = r[18];
            if (call.callGuest(8, 0x165c90, 0x1dbc970)) // OBJ_ANIME_SEQ::Initialize
                return;
        L1dbc970:
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ab80u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, type, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ab84u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, mode, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ab98u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, start[2], call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ab94u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, start[1], call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ab90u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2aba8u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, end[2], call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2aba4u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, end[1], call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2aba0u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, end[0], call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2abb4u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, speed[1], call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2abb0u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, speed[0], call.ram, r[2].uw[0]) = 0;
            r[3].ud[0] = 0xffffffffbf000000ull;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2abb8u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, speed[2], call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4] = r[18];
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddef50;
            if (call.callGuest(8, 0x105568, 0x1dbca38)) // strcpy
                return;
        L1dbca38:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[4].ud[0] = sx(world().opMapModels[r[16].uw[0]]); // r2, the old home's address, is the callee's to set
            r[5] = r[18];
            if (call.callGuest(8, 0x165d00, 0x1dbca54)) // InitObjAnime
                return;
        L1dbca54:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dbca58:
            r[2].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbc94c))
                return;
        }
        r[16] = {};
        goto L1dbcb5c;
        for (;;)
        {
        L1dbca70:
            r[17].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = 0x1e2acf0;
            r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[4] = r[18];
            if (call.callGuest(8, 0x165c90, 0x1dbca94)) // OBJ_ANIME_SEQ::Initialize
                return;
        L1dbca94:
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad00u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, type, call.ram, r[2].uw[0]) = 3;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad04u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, mode, call.ram, r[2].uw[0]) = 4;
            r[3].ud[0] = 0x42a00000;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad18u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, start[2], call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad14u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, start[1], call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad10u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, start[0], call.ram, r[2].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0x43000000;
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad28u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, end[2], call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad24u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, end[1], call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2ad20u + r[17].uw[0]);
            DC_MEMBER(ObjAnimeSeq, end[0], call.ram, r[2].uw[0]) = r[3].uw[0];
            r[4] = r[18];
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddef58;
            if (call.callGuest(8, 0x105568, 0x1dbcb38)) // strcpy
                return;
        L1dbcb38:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1e30000;
            r[2].ud[0] = sx(0x1e2acc0u + r[3].uw[0]);
            r[4].ud[0] = sx(DC_ELEMENT(TaimatsuFrames, frames, call.ram, r[2].uw[0]));
            r[5] = r[18];
            if (call.callGuest(8, 0x165d00, 0x1dbcb58)) // InitObjAnime
                return;
        L1dbcb58:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dbcb5c:
            r[2].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbca70))
                return;
        }
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b170;
        if (call.callGuest(8, 0x165c90, 0x1dbcb78)) // OBJ_ANIME_SEQ::Initialize
            return;
    L1dbcb78:
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).type = 3;
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).mode = 4;
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).start[0] = 0x42dc0000;
        r[2].ud[0] = 0x42f00000;
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).start[2] = r[2].uw[0];
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).start[1] = r[2].uw[0];
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).end[0] = 0x43000000;
        r[2].ud[0] = 0x42fa0000;
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).end[2] = r[2].uw[0];
        r[1].ud[0] = 0x1e30000;
        opTaimatsu(call.ram, 8).end[1] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b170;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddef60;
        if (call.callGuest(8, 0x105568, 0x1dbcbe8)) // strcpy
            return;
    L1dbcbe8:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(taimatsuFrames(call.ram).frames[8]);
        r[2].ud[0] = 0x1e30000;
        r[5].ud[0] = 0x1e2b170;
        if (call.callGuest(8, 0x165d00, 0x1dbcc00)) // InitObjAnime
            return;
    L1dbcc00:
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd7cb0;
        r[5].ud[0] = sx(call.sp() + 0x390);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd7cc0;
        r[6].ud[0] = sx(call.sp() + 0x3a0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[6].uw[0], &r[2]);
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd7cd0;
        r[7].ud[0] = sx(call.sp() + 0x3b0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[7].uw[0], &r[2]);
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd7ce0;
        r[8].ud[0] = sx(call.sp() + 0x3c0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[8].uw[0], &r[2]);
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        if (call.callGuest(8, 0x1612e0, 0x1dbcc60)) // CWater::SetVertex
            return;
    L1dbcc60:
        f[12] = 0;
        r[2].ud[0] = 0xffffffffc1200000ull;
        f[13] = r[2].uw[0];
        f[14] = f[12];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b460;
        if (call.callGuest(8, 0x127e80, 0x1dbcc84)) // CFrame::SetPosition
            return;
    L1dbcc84:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        r[5].ud[0] = 0x20;
        r[6] = r[5];
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defec0;
        if (call.callGuest(8, 0x161410, 0x1dbcca4)) // CWater::SetSize
            return;
    L1dbcca4:
        f[14] = 0;
        f[15] = 0x40000000;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        f[12] = gpWord(call, -0x7f80);
        f[13] = gpWord(call, -0x7c78);
        if (call.callGuest(8, 0x1607a0, 0x1dbccc8)) // CWater::SetParam
            return;
    L1dbccc8:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        r[5].ud[0] = 0x80;
        r[6] = r[5];
        r[7] = r[5];
        r[8] = r[5];
        if (call.callGuest(8, 0x1607c0, 0x1dbcce8)) // CWater::SetColor
            return;
    L1dbcce8:
        r[5] = {};
        goto L1dbcd38;
        for (;;)
        {
        L1dbccf4:
            r[6] = {};
            goto L1dbcd28;
            for (;;)
            {
            L1dbcd00:
                r[3].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(0x1e2bb90u + (((r[5].uw[0] << 3) + r[5].uw[0]) << 5));
                r[3].ud[0] = sx((r[6].uw[0] << 2) + r[4].uw[0]);
                DC_ELEMENT(CBombEffect, active, call.ram, r[3].uw[0]) = 0;
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L1dbcd28:
                r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1dbcd00))
                    return;
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1dbcd38:
            r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbccf4))
                return;
        }
        r[5] = {};
        goto L1dbcd88;
        for (;;)
        {
        L1dbcd50:
            r[4].ud[0] = sx((r[5].uw[0] << 3) + r[5].uw[0]);
            r[4].ud[0] = sx(((r[4].uw[0] << 2) - r[4].uw[0]) << 6);
            r[3].ud[0] = 0x1e30000;
            r[3].ud[0] = sx(0x1e2c494u + r[4].uw[0]);
            DC_MEMBER(CMajinBeem, active, call.ram, r[3].uw[0]) = 0;
            r[3].ud[0] = 0x1e30000;
            r[3].ud[0] = sx(0x1e2c490u + r[4].uw[0]);
            DC_MEMBER(CMajinBeem, glowAlpha, call.ram, r[3].uw[0]) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1dbcd88:
            r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbcd50))
                return;
        }
        w.opCBeamPoint = 0;
        r[3].ud[0] = 0x3f800000;
        w.opCGlow = r[3].uw[0];
        r[1].ud[0] = 0x1de0000;
        opScript(call.ram).initAct = 0;
        call.close(0x3d0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbc030, 0x1dbc054, 0x1dbc04c, 0x1dbc06c, 0x1dbc0a8, 0x1dbc0c8, 0x1dbc0e8, 0x1dbc108,
                              0x1dbc128, 0x1dbc148, 0x1dbc164, 0x1dbc180, 0x1dbc19c, 0x1dbc1b8, 0x1dbc1d4, 0x1dbc1f0,
                              0x1dbc20c, 0x1dbc228, 0x1dbc244, 0x1dbc260, 0x1dbc27c, 0x1dbc294, 0x1dbc2ac, 0x1dbc2c4,
                              0x1dbc2dc, 0x1dbc304, 0x1dbc32c, 0x1dbc354, 0x1dbc37c, 0x1dbc3a4, 0x1dbc3cc, 0x1dbc3f4,
                              0x1dbc41c, 0x1dbc444, 0x1dbc478, 0x1dbc550, 0x1dbc568, 0x1dbc580, 0x1dbc594, 0x1dbc5a8,
                              0x1dbc5bc, 0x1dbc5d0, 0x1dbc5e4, 0x1dbc61c, 0x1dbc654, 0x1dbc68c, 0x1dbc698, 0x1dbc6d0,
                              0x1dbc6dc, 0x1dbc6fc, 0x1dbc74c, 0x1dbc758, 0x1dbc778, 0x1dbc7c8, 0x1dbc7d4, 0x1dbc7f4,
                              0x1dbc844, 0x1dbc850, 0x1dbc870, 0x1dbc8c8, 0x1dbc8d4, 0x1dbc8f4, 0x1dbc930, 0x1dbc938,
                              0x1dbc940, 0x1dbc970, 0x1dbca38, 0x1dbca54, 0x1dbc94c, 0x1dbca94, 0x1dbcb38, 0x1dbcb58,
                              0x1dbca70, 0x1dbcb78, 0x1dbcbe8, 0x1dbcc00, 0x1dbcc60, 0x1dbcc84, 0x1dbcca4, 0x1dbccc8,
                              0x1dbcce8, 0x1dbcd00, 0x1dbccf4, 0x1dbcd50);
    DC_OVERLAY_WAITS(title, 0x1dbc030);

    // void MajinBeemProcess(): the opening's demon beam: while on (0x1DE2064), from the next of the six body points
    // (opCBeamPoint into "yubi", "heso", "l_asi", "r_asi", "kuti", "toutyou": CFrame::SearchFrame, GetLWMatrix) its
    // place, the beam stepped and drawn (CMajinBeem::Step, Draw, Draw2) with its texture group reloaded.
    DC_OVERLAY_ROUTINE(title, 0x1dc24a0, "MajinBeemProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc24cc: goto L1dc24cc;
        case 0x1dc2564: goto L1dc2564;
        case 0x1dc2588: goto L1dc2588;
        case 0x1dc25d8: goto L1dc25d8;
        case 0x1dc25f0: goto L1dc25f0;
        case 0x1dc2668: goto L1dc2668;
        case 0x1dc269c: goto L1dc269c;
        case 0x1dc2684: goto L1dc2684;
        case 0x1dc2794: goto L1dc2794;
        case 0x1dc2824: goto L1dc2824;
        case 0x1dc2858: goto L1dc2858;
        case 0x1dc2840: goto L1dc2840;
        case 0x1dc2950: goto L1dc2950;
        case 0x1dc29ec: goto L1dc29ec;
        case 0x1dc2a1c: goto L1dc2a1c;
        case 0x1dc2a08: goto L1dc2a08;
        case 0x1dc2b14: goto L1dc2b14;
        case 0x1dc2b84: goto L1dc2b84;
        case 0x1dc2bc4: goto L1dc2bc4;
        case 0x1dc2bf4: goto L1dc2bf4;
        case 0x1dc2b90: goto L1dc2b90;
        case 0x1dc2c68: goto L1dc2c68;
        case 0x1dc2c80: goto L1dc2c80;
        case 0x1dc2ccc: goto L1dc2ccc;
        case 0x1dc2d0c: goto L1dc2d0c;
        default: break;
        }
        call.open(0x130, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dda960;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 2;
        for (;;)
        {
        L1dc24cc:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dc24cc))
                return;
        }
        dword(call, r[4].uw[0]) = dword(call, r[5].uw[0]);
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = opScript(call.ram).beamOn;
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(opScript(call.ram).act);
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x40900000;
                f[20] = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = 0x41000000;
                f[20] = r[2].uw[0];
            }
            r[1].ud[0] = 0x1de0000;
            r[16].ud[0] = sx(opScript(call.ram).beamPoint);
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = opScript(call.ram).byte565;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.opCBeamPoint);
                r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                r[1].ud[0] = 0x1df0000;
                r[4].ud[0] = sx(opChara(call.ram, 1).rootFrame);
                r[5].ud[0] = sx(DC_ELEMENT(MajinBeemProcessFrame, beamFrames, call.ram, r[2].uw[0] + 0x60));
                if (call.callGuest(8, 0x128700, 0x1dc2564)) // CFrame::SearchFrame
                    return;
            L1dc2564:
                r[3].ud[0] = sx(w.opCBeamPoint);
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                w.opCBeamPoint = r[3].uw[0];
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1281b0, 0x1dc2588)) // CFrame::GetLWMatrix
                        return;
                L1dc2588:
                    r[1].ud[0] = 0x1de0000;
                    beemPos(call.ram).x = DC_MEMBER(FMatrix, m30, call.ram, call.sp() + 0xc0);
                    r[1].ud[0] = 0x1de0000;
                    beemPos(call.ram).y = DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0xc4);
                    f[0] = DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0xc8);
                    r[1].ud[0] = 0x1de0000;
                    beemPos(call.ram).z = f[0];
                }
                r[3].ud[0] = sx(world().opDancerScene);
                r[2].ud[0] = 0x11b0;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1e10000;
                r[2].ud[0] = sx(0x1e0998cu + r[3].uw[0]);
                r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1ddf9b0;
                if (call.callGuest(8, 0x128700, 0x1dc25d8)) // CFrame::SearchFrame
                    return;
            L1dc25d8:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1281b0, 0x1dc25f0)) // CFrame::GetLWMatrix
                        return;
                L1dc25f0:
                    r[1].ud[0] = 0x1de0000;
                    beemPos2(call.ram).x = DC_MEMBER(FMatrix, m30, call.ram, call.sp() + 0xc0);
                    r[1].ud[0] = 0x1de0000;
                    beemPos2(call.ram).y = DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0xc4);
                    f[0] = DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0xc8);
                    r[1].ud[0] = 0x1de0000;
                    beemPos2(call.ram).z = f[0];
                }
                r[2].ud[0] = sx(w.opCBeamPoint);
                r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L1dc27f0;
                }
                r[3].ud[0] = sx((r[16].uw[0] << 3) + r[16].uw[0]);
                r[17].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 6);
                r[2].ud[0] = 0x1e30000;
                r[18].ud[0] = sx(0x1e2bdf0u + r[17].uw[0]);
                r[4].ud[0] = sx(r[18].uw[0] + 0x3c0);
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1dda9a0;
                if (call.callGuest(8, 0x121830, 0x1dc2668)) // sceVu0CopyVector
                    return;
            L1dc2668:
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c4a0u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, speed, call.ram, r[2].uw[0]) = f[20];
                r[16] = {};
                goto L1dc277c;
                for (;;)
                {
                L1dc2684:
                    r[4].ud[0] = sx(r[18].uw[0] + (r[16].uw[0] << 4));
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1dda990;
                    if (call.callGuest(8, 0x121830, 0x1dc269c)) // sceVu0CopyVector
                        return;
                L1dc269c:
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c1c0u + r[17].uw[0]);
                    DC_MEMBER(CMajinBeem, phase, call.ram, r[2].uw[0]) = 0;
                    r[3].ud[0] = sx(0 - r[16].uw[0]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c1c4u + r[17].uw[0]);
                    r[4].ud[0] = sx(r[16].uw[0] << 2);
                    DC_ELEMENT(CMajinBeem, ages, call.ram, r[4].uw[0] + r[2].uw[0]) = r[3].uw[0];
                    f[1] = bozo::ps2f::fromInt(r[16].uw[0] << 1);
                    f[0] = bozo::fsub(call.ctx, 0x43000000u, f[1]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c3a4u + r[17].uw[0]);
                    DC_ELEMENT(CMajinBeem, alphas, call.ram, r[4].uw[0] + r[2].uw[0]) = f[0];
                    r[2].ud[0] = 3;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1dc270c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[2].ud[0] = call.ctx->lo;
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fsub(call.ctx, 0x41a00000u, f[1]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c2b4u + r[17].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[3].uw[0]) = f[1];
                    r[2].ud[0] = 0x41000000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dc2764;
                    }
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[3].uw[0]) = r[2].uw[0];
                L1dc2764:
                    r[3].ud[0] = 1;
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c494u + r[17].uw[0]);
                    DC_MEMBER(CMajinBeem, active, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1dc277c:
                    r[2].ud[0] = sd(r[16].ud[0]) < 60 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dc2684))
                        return;
                }
                r[5] = {};
                goto L1dc27b4;
                for (;;)
                {
                L1dc2794:
                    r[4].ud[0] = 0x41a00000;
                    r[2].ud[0] = 0x1e30000;
                    r[3].ud[0] = sx(0x1e2c2b4u + r[17].uw[0]);
                    r[2].ud[0] = sx((r[5].uw[0] << 2) + r[3].uw[0]);
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[2].uw[0]) = r[4].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L1dc27b4:
                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dc2794))
                        return;
                }
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c490u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, glowAlpha, call.ram, r[2].uw[0]) = 0x43000000;
                r[3].ud[0] = 0x42400000;
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c3a0u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, glowSize, call.ram, r[2].uw[0]) = r[3].uw[0];
                goto L1dc2b64;
            L1dc27f0:
                r[3].ud[0] = sx((r[16].uw[0] << 3) + r[16].uw[0]);
                r[17].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 6);
                r[2].ud[0] = 0x1e30000;
                r[18].ud[0] = sx(0x1e2bdf0u + r[17].uw[0]);
                r[4].ud[0] = sx(r[18].uw[0] + 0x3c0);
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1dda9a0;
                if (call.callGuest(8, 0x121830, 0x1dc2824)) // sceVu0CopyVector
                    return;
            L1dc2824:
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c4a0u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, speed, call.ram, r[2].uw[0]) = f[20];
                r[16] = {};
                goto L1dc2938;
                for (;;)
                {
                L1dc2840:
                    r[4].ud[0] = sx(r[18].uw[0] + (r[16].uw[0] << 4));
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1dda990;
                    if (call.callGuest(8, 0x121830, 0x1dc2858)) // sceVu0CopyVector
                        return;
                L1dc2858:
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c1c0u + r[17].uw[0]);
                    DC_MEMBER(CMajinBeem, phase, call.ram, r[2].uw[0]) = 0;
                    r[3].ud[0] = sx(0 - r[16].uw[0]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c1c4u + r[17].uw[0]);
                    r[4].ud[0] = sx(r[16].uw[0] << 2);
                    DC_ELEMENT(CMajinBeem, ages, call.ram, r[4].uw[0] + r[2].uw[0]) = r[3].uw[0];
                    f[1] = bozo::ps2f::fromInt(r[16].uw[0] << 1);
                    f[0] = bozo::fsub(call.ctx, 0x43000000u, f[1]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c3a4u + r[17].uw[0]);
                    DC_ELEMENT(CMajinBeem, alphas, call.ram, r[4].uw[0] + r[2].uw[0]) = f[0];
                    r[2].ud[0] = 3;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1dc28c8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[2].ud[0] = call.ctx->lo;
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fsub(call.ctx, 0x41a00000u, f[1]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c2b4u + r[17].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[3].uw[0]) = f[1];
                    r[2].ud[0] = 0x41000000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dc2920;
                    }
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[3].uw[0]) = r[2].uw[0];
                L1dc2920:
                    r[3].ud[0] = 1;
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c494u + r[17].uw[0]);
                    DC_MEMBER(CMajinBeem, active, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1dc2938:
                    r[2].ud[0] = sd(r[16].ud[0]) < 60 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dc2840))
                        return;
                }
                r[5] = {};
                goto L1dc2970;
                for (;;)
                {
                L1dc2950:
                    r[4].ud[0] = 0x41a00000;
                    r[2].ud[0] = 0x1e30000;
                    r[3].ud[0] = sx(0x1e2c2b4u + r[17].uw[0]);
                    r[2].ud[0] = sx((r[5].uw[0] << 2) + r[3].uw[0]);
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[2].uw[0]) = r[4].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L1dc2970:
                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dc2950))
                        return;
                }
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c490u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, glowAlpha, call.ram, r[2].uw[0]) = 0x43000000;
                r[3].ud[0] = 0x42000000;
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c3a0u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, glowSize, call.ram, r[2].uw[0]) = r[3].uw[0];
            }
            else
            {
                r[3].ud[0] = sx((r[16].uw[0] << 3) + r[16].uw[0]);
                r[17].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 6);
                r[2].ud[0] = 0x1e30000;
                r[19].ud[0] = sx(0x1e2bdf0u + r[17].uw[0]);
                r[3].ud[0] = sx(r[16].uw[0] << 4);
                r[2].ud[0] = 0x1de0000;
                r[2].ud[0] = 0x1de1b00;
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[19].uw[0] + 0x3c0);
                r[5].ud[0] = sx(r[18].uw[0] + 0x5a0);
                if (call.callGuest(8, 0x121830, 0x1dc29ec)) // sceVu0CopyVector
                    return;
            L1dc29ec:
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c4a0u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, speed, call.ram, r[2].uw[0]) = f[20];
                r[16] = {};
                goto L1dc2afc;
                for (;;)
                {
                L1dc2a08:
                    r[2].ud[0] = sx(r[16].uw[0] << 4);
                    r[4].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[5].ud[0] = sx(r[18].uw[0] + 0x570);
                    if (call.callGuest(8, 0x121830, 0x1dc2a1c)) // sceVu0CopyVector
                        return;
                L1dc2a1c:
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c1c0u + r[17].uw[0]);
                    DC_MEMBER(CMajinBeem, phase, call.ram, r[2].uw[0]) = 0;
                    r[3].ud[0] = sx(0 - r[16].uw[0]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c1c4u + r[17].uw[0]);
                    r[4].ud[0] = sx(r[16].uw[0] << 2);
                    DC_ELEMENT(CMajinBeem, ages, call.ram, r[4].uw[0] + r[2].uw[0]) = r[3].uw[0];
                    f[1] = bozo::ps2f::fromInt(r[16].uw[0] << 1);
                    f[0] = bozo::fsub(call.ctx, 0x43000000u, f[1]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c3a4u + r[17].uw[0]);
                    DC_ELEMENT(CMajinBeem, alphas, call.ram, r[4].uw[0] + r[2].uw[0]) = f[0];
                    r[2].ud[0] = 3;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1dc2a8c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[2].ud[0] = call.ctx->lo;
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fsub(call.ctx, 0x41a00000u, f[1]);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c2b4u + r[17].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[3].uw[0]) = f[1];
                    r[2].ud[0] = 0x41000000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dc2ae4;
                    }
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[3].uw[0]) = r[2].uw[0];
                L1dc2ae4:
                    r[3].ud[0] = 1;
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2c494u + r[17].uw[0]);
                    DC_MEMBER(CMajinBeem, active, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1dc2afc:
                    r[2].ud[0] = sd(r[16].ud[0]) < 60 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dc2a08))
                        return;
                }
                r[5] = {};
                goto L1dc2b34;
                for (;;)
                {
                L1dc2b14:
                    r[4].ud[0] = 0x41a00000;
                    r[2].ud[0] = 0x1e30000;
                    r[3].ud[0] = sx(0x1e2c2b4u + r[17].uw[0]);
                    r[2].ud[0] = sx((r[5].uw[0] << 2) + r[3].uw[0]);
                    DC_ELEMENT(CMajinBeem, sizes, call.ram, r[2].uw[0]) = r[4].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L1dc2b34:
                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1dc2b14))
                        return;
                }
                r[3].ud[0] = 0x43000000;
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c490u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, glowAlpha, call.ram, r[2].uw[0]) = r[3].uw[0];
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = sx(0x1e2c3a0u + r[17].uw[0]);
                DC_MEMBER(CMajinBeem, glowSize, call.ram, r[2].uw[0]) = 0;
            }
        L1dc2b64:
            r[1].ud[0] = 0x1de0000;
            opScript(call.ram).beamOn = static_cast<uint8_t>(0);
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x11;
        if (call.callGuest(8, 0x133070, 0x1dc2b84)) // CTextureManager::ReloadTexture
            return;
    L1dc2b84:
        r[16] = {};
        goto L1dc2bf8;
        for (;;)
        {
        L1dc2b90:
            r[2].ud[0] = sx(world().opPause);
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = sx((r[16].uw[0] << 3) + r[16].uw[0]);
                r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 6);
                r[2].ud[0] = 0x1e30000;
                r[2].ud[0] = 0x1e2bdf0;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1dae340, 0x1dc2bc4)) // CMajinBeem::Step
                    return;
            }
        L1dc2bc4:
            r[3].ud[0] = sx((r[16].uw[0] << 3) + r[16].uw[0]);
            r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 6);
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(0x1e2bdf0u + r[3].uw[0]);
            r[2].ud[0] = 0x1e10000;
            r[5].ud[0] = 0x1e095e0;
            if (call.callGuest(8, 0x1dadd50, 0x1dc2bf4)) // CMajinBeem::Draw
                return;
        L1dc2bf4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dc2bf8:
            r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dc2b90))
                return;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = opScript(call.ram).actors[1].on;
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(opScript(call.ram).act);
            r[3].ud[0] = 5;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(w.opCBeamPoint);
                r[2].ud[0] = (r[3].ud[0] ^ 0) < 0x1 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    r[2] = {};
                }
                else
                {
                    r[2].ud[0] = sx(r[3].uw[0] - 0x1);
                }
                r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                r[1].ud[0] = 0x1df0000;
                r[4].ud[0] = sx(opChara(call.ram, 1).rootFrame);
                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
                if (call.callGuest(8, 0x128700, 0x1dc2c68)) // CFrame::SearchFrame
                    return;
            L1dc2c68:
                r[4] = r[2];
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x1281b0, 0x1dc2c80)) // CFrame::GetLWMatrix
                        return;
                L1dc2c80:
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0) = DC_MEMBER(FMatrix, m30, call.ram, call.sp() + 0x110);
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0x114);
                    f[0] = DC_MEMBER(FMatrix, m32, call.ram, call.sp() + 0x118);
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8) = f[0];
                    r[3].ud[0] = sx(world().opDancerScene);
                    r[2].ud[0] = 0x11b0;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = 0x1e10000;
                    r[2].ud[0] = sx(0x1e0998cu + r[3].uw[0]);
                    world().opBScene = DC_MEMBER(CCharacter, rootFrame, call.ram, r[2].uw[0]);
                    r[2].ud[0] = sx(world().opBScene);
                    r[4].ud[0] = sx(call.sp() + 0x120);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1dc2ccc)) // sceVu0CopyVector
                        return;
                L1dc2ccc:
                    r[1].ud[0] = 0x1de0000;
                    r[3].ud[0] = sx(opScript(call.ram).beamPoint);
                    r[3].ud[0] = sx((r[3].uw[0] << 3) + r[3].uw[0]);
                    r[3].ud[0] = sx(((r[3].uw[0] << 2) - r[3].uw[0]) << 6);
                    r[2].ud[0] = 0x1e30000;
                    r[4].ud[0] = sx(0x1e2bdf0u + r[3].uw[0]);
                    r[2].ud[0] = 0x1e10000;
                    r[5].ud[0] = 0x1e095e0;
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    r[7].ud[0] = sx(call.sp() + 0x120);
                    if (call.callGuest(8, 0x1dadfa0, 0x1dc2d0c)) // CMajinBeem::Draw2
                        return;
                }
            }
        }
    L1dc2d0c:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x130, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc24a0, 0x1dc24cc, 0x1dc2564, 0x1dc2588, 0x1dc25d8, 0x1dc25f0, 0x1dc2668, 0x1dc269c,
                              0x1dc2684, 0x1dc2794, 0x1dc2824, 0x1dc2858, 0x1dc2840, 0x1dc2950, 0x1dc29ec, 0x1dc2a1c,
                              0x1dc2a08, 0x1dc2b14, 0x1dc2b84, 0x1dc2bc4, 0x1dc2bf4, 0x1dc2b90, 0x1dc2c68, 0x1dc2c80,
                              0x1dc2ccc, 0x1dc2d0c);

    // void OpB_DrawProcess(): the opening's second part drawn: its scene (opBScene), the dancers, the map.
    DC_OVERLAY_FUNCTION(title, 0x1dbb220, "OpB_DrawProcess__Fv", void, OpB_DrawProcess, ())
    {
        Frame<0x60> frame;
        World &w = world();
        MGSetRenderInfo(asFloat(mgRenderInfo().projScaleX), 0.5f, Float(65535));
        CTextureManager_ReloadTexture(0x1c75870, 0, 10);
        int act = opScript().act;
        if (act != 2)
        {
            if (act == 1)
            {
                for (int i = 0; turn(i < 68); i++)
                {
                    Pointer<CMapObject> mapObject((((i << 4) - i) << 4) + 0x1e1f6b0);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject->vtable)->draw, int(mapObject.address));
                }
                CTextureManager_ReloadTexture(0x1c75870, 0, 11);
                for (int i2 = 0; turn(i2 < 23); i2++)
                {
                    Pointer<CMapObject> mapObject2((((i2 << 4) - i2) << 4) + 0x1e23df0);
                    callAt<void>(Pointer<CObjectFrameVtbl>(mapObject2->vtable)->draw, int(mapObject2.address));
                }
            }
        }
        else
        {
            setTexAnime();
            CMapObject_Draw(0x1e2aa40);
        }
        if (int(w.opObjCount) > 0)
        {
            CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
            w.opBScene = Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c));
            sceVu0CopyVector(frame + 0x40, w.opBScene + 544);
            if (!w.opPause)
                CFireOmni_FireStep(0x1e28f80);
            CFireOmni_FireCreate(0x1e28f80);
            for (int i3 = 0; turn(i3 < int(w.opObjCount)); i3++)
            {
                int n = i3 << 4;
                Float z = asFloat(Member(FVector, z, uint32_t(n + 0x1e1d728)));
                Float y = asFloat(Member(FVector, y, uint32_t(n + 0x1e1d724)));
                opFireB().posX = (10.0f * asFloat(Pointer<FVector>(n + 0x1e1d720)->x)).bits;
                opFireB().posY = (10.0f * y).bits;
                opFireB().posZ = (10.0f * z).bits;
                opFireB().posW = 0x3f800000;
                int n2 = i3 << 2;
                if (Element(OpFires, kind, uint32_t(n2 + 0x1e1dea0)) == 1)
                    CFireOmni_DrawFire(0x1e28f80, 1, 1, 0x1e095e0, frame + 0x40, asFloat(Element(OpFires, size, uint32_t(n2 + 0x1e1dd20))), 3, 15.0f);
                else
                    CFireOmni_DrawFire(0x1e28f80, 1, 1, 0x1e095e0, frame + 0x40, asFloat(Element(OpFires, size, uint32_t(n2 + 0x1e1dd20))), 2, 15.0f);
            }
        }
        if (opScript().cue == 3)
        {
            Pointer<CFrame> frame2(CFrame_SearchFrame(opChara(g_machine.ram, 8).rootFrame, 0x1ddeb48));
            if (frame2)
                frame2->attr.drawFlags = 0;
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 23);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1ddeb58, -1));
        MGBeginDrawShadow(int(texture2->tex0));
        for (int i4 = 8; turn(i4 < 12); i4++)
        {
            if (Pointer<CScriptActor>((((((i4 << 1) + i4) << 2) + i4) << 2) + 0x1de1b30)->on)
            {
                if (!w.opPause)
                    CCharacter_ShadowStep(i4 * 4528 + 0x1defee0);
                CCharacter_DrawShadow(i4 * 4528 + 0x1defee0);
            }
        }
        MGEndDrawShadow(52);
        for (int i5 = 8; turn(i5 < 12); i5++)
        {
            if (Pointer<CScriptActor>((((((i5 << 1) + i5) << 2) + i5) << 2) + 0x1de1b30)->on)
            {
                CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(Element(CharaTexOp, texSlot, uint32_t(i5 + 0x1e095b0))));
                if (!w.opPause)
                {
                    int n3 = i5 * 4528 + 0x1defee0;
                    CCharacter_Step(n3);
                    CCharacter_ClothStep(n3, 0);
                }
                if (i5 == 9)
                    FaceChange_title(i5);
                CCharacter_Draw(i5 * 4528 + 0x1defee0);
            }
        }
        if (opScript().act == 2)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 22);
            if (!w.opPause)
                CCharacter_Step(0x1e28fc0);
            CCharacter_Draw(0x1e28fc0);
        }
        if (opScript().act == 1)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, 23);
            Pointer<CTexture> texture22(CTextureManager_GetTexture2(0x1c75870, 0x1ddeb58, -1));
            MGBeginDrawShadow(int(texture22->tex0));
            int act2 = opScript().act;
            if (act2 != 2)
            {
                if (act2 == 1)
                {
                    for (int i6 = 0; turn(i6 < 68); i6++)
                        CMapObject_DrawShadow((((i6 << 4) - i6) << 4) + 0x1e1f6b0, 0);
                }
            }
            else
                CMapObject_DrawShadow(0x1e2aa40, 0);
            MGEndDrawShadow(52);
        }
        if (opScript().act == 2)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, 21);
        int n4 = frame + 0x58;
        *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x2a2258);
        DepthOfField(n4, 2, 64, 0);
    }

    // void MoveDancers(): the opening's dancers stepped by their scene (opDancerScene).
    DC_OVERLAY_FUNCTION(title, 0x1db75d0, "MoveDancers__Fv", void, MoveDancers, ())
    {
        Frame<0x100> frame;
        int i = 0x1dd6700;
        int i2 = frame + 0x30;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        Float f = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f.bits;
        if (!opScript().actors[7].onDancer)
            return;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 35)
                return;
            loopTurned();
            int frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(world().opDancerScene * 4528 + 0x1e0998c)), *Pointer<uint32_t>((i4 << 2) + (frame + 0) + 48));
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, frame + 0xc0);
                int n = i4 << 4;
                Pointer<TitleVec4>(n + 0x1e1e060)->x = Member(FMatrix, m30, frame + 0xf0);
                Member(TitleVec4, y, uint32_t(n + 0x1e1e064)) = Member(FMatrix, m31, frame + 0xf4);
                Member(TitleVec4, z, uint32_t(n + 0x1e1e068)) = Member(FMatrix, m32, frame + 0xf8);
                Pointer<TitleVec4>(n + 0x1e1e290)->x = 0;
                uint64_t fptodp2 = fptodp(atan2f(asFloat(Member(FMatrix, m20, frame + 0xe0)), asFloat(Member(FMatrix, m22, frame + 0xe8))));
                Member(TitleVec4, y, uint32_t(n + 0x1e1e294)) = dptofp(dpadd(*Pointer<uint64_t>(0x2a1808), fptodp2)).bits;
                Member(TitleVec4, z, uint32_t(n + 0x1e1e298)) = 0;
            }
            i4++;
        }
    }

    // void DrawDancer(): the opening's dancers drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dc1a00, "DrawDancer__Fv", void, DrawDancer, ())
    {
        Frame<0xd0> frame;
        World &w = world();
        if (opScript().actors[19].on)
        {
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(opCharaTex().texSlot[19]));
            opCharaF().frameA = opChara(g_machine.ram, 19).rootFrame;
            int frame2 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c)), 0x1ddf948);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, frame + 0x50);
                Float atan2f2 = atan2f(asFloat(Member(FMatrix, m20, frame + 0x70)), asFloat(Member(FMatrix, m22, frame + 0x78)));
                CFrame_SetRotation(opCharaF().frameA, 0.0f, atan2f2, 0.0f);
                int n = frame + 0x80;
                int n2 = frame + 0x84;
                int n3 = frame + 0x88;
                CFrame_SetPosition2(opCharaF().frameA, asFloat(Member(FMatrix, m30, uint32_t(n))), asFloat(Member(FMatrix, m31, uint32_t(n2))), asFloat(Member(FMatrix, m32, uint32_t(n3))));
                LightSet(asFloat(Member(FMatrix, m30, uint32_t(n))), asFloat(Member(FMatrix, m31, uint32_t(n2))), asFloat(Member(FMatrix, m32, uint32_t(n3))), 0);
                MGDraw(opCharaF().frameA);
                int frame3 = CFrame_SearchFrame(opCharaF().frameA, 0x1ddf950);
                if (frame3)
                {
                    CFrame_GetLWMatrix(frame3, frame + 0x50);
                    DrawShadow_title(10, asFloat(Member(FMatrix, m30, uint32_t(n))), asFloat(Member(FMatrix, m31, uint32_t(n2))), asFloat(Member(FMatrix, m32, uint32_t(n3))));
                }
                int frame4 = CFrame_SearchFrame(opCharaF().frameA, 0x1ddf958);
                if (frame4)
                {
                    CFrame_GetLWMatrix(frame4, frame + 0x50);
                    DrawShadow_title(11, asFloat(Member(FMatrix, m30, uint32_t(n))), asFloat(Member(FMatrix, m31, uint32_t(n2))), asFloat(Member(FMatrix, m32, uint32_t(n3))));
                }
            }
            CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(opCharaTex().texSlot[19]));
            opCharaF().frameB = opChara(g_machine.ram, 19).rootFrame;
            int frame5 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c)), 0x1ddf960);
            if (frame5)
            {
                CFrame_GetLWMatrix(frame5, frame + 0x50);
                Float atan2f3 = atan2f(asFloat(Member(FMatrix, m20, frame + 0x70)), asFloat(Member(FMatrix, m22, frame + 0x78)));
                CFrame_SetRotation(opCharaF().frameB, 0.0f, atan2f3, 0.0f);
                int n4 = frame + 0x80;
                int n5 = frame + 0x84;
                int n6 = frame + 0x88;
                CFrame_SetPosition2(opCharaF().frameB, asFloat(Member(FMatrix, m30, uint32_t(n4))), asFloat(Member(FMatrix, m31, uint32_t(n5))), asFloat(Member(FMatrix, m32, uint32_t(n6))));
                LightSet(asFloat(Member(FMatrix, m30, uint32_t(n4))), asFloat(Member(FMatrix, m31, uint32_t(n5))), asFloat(Member(FMatrix, m32, uint32_t(n6))), 0);
                MGDraw(opCharaF().frameB);
                int frame6 = CFrame_SearchFrame(opCharaF().frameB, 0x1ddf950);
                if (frame6)
                {
                    CFrame_GetLWMatrix(frame6, frame + 0x50);
                    DrawShadow_title(12, asFloat(Member(FMatrix, m30, uint32_t(n4))), asFloat(Member(FMatrix, m31, uint32_t(n5))), asFloat(Member(FMatrix, m32, uint32_t(n6))));
                }
                int frame7 = CFrame_SearchFrame(opCharaF().frameB, 0x1ddf958);
                if (frame7)
                {
                    CFrame_GetLWMatrix(frame7, frame + 0x50);
                    DrawShadow_title(13, asFloat(Member(FMatrix, m30, uint32_t(n4))), asFloat(Member(FMatrix, m31, uint32_t(n5))), asFloat(Member(FMatrix, m32, uint32_t(n6))));
                }
            }
        }
        if (!opScript().actors[20].on)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, int8_t(opCharaTex().texSlot[20]));
        opCharaF().frameC = opChara(g_machine.ram, 20).rootFrame;
        int frame8 = CFrame_SearchFrame(Member(CCharacter, rootFrame, uint32_t(w.opDancerScene * 4528 + 0x1e0998c)), 0x1ddf968);
        if (!frame8)
            return;
        CFrame_GetLWMatrix(frame8, frame + 0x90);
        Float atan2f4 = atan2f(asFloat(Member(FMatrix, m20, frame + 0xb0)), asFloat(Member(FMatrix, m22, frame + 0xb8)));
        CFrame_SetRotation(opCharaF().frameC, 0.0f, atan2f4, 0.0f);
        int n7 = frame + 0xc0;
        int n8 = frame + 0xc4;
        int n9 = frame + 0xc8;
        CFrame_SetPosition2(opCharaF().frameC, asFloat(Member(FMatrix, m30, uint32_t(n7))), asFloat(Member(FMatrix, m31, uint32_t(n8))), asFloat(Member(FMatrix, m32, uint32_t(n9))));
        LightSet(asFloat(Member(FMatrix, m30, uint32_t(n7))), asFloat(Member(FMatrix, m31, uint32_t(n8))), asFloat(Member(FMatrix, m32, uint32_t(n9))), 0);
        MGDraw(opCharaF().frameC);
        int frame9 = CFrame_SearchFrame(opCharaF().frameC, 0x1ddf950);
        if (frame9)
        {
            CFrame_GetLWMatrix(frame9, frame + 0x90);
            DrawShadow_title(14, asFloat(Member(FMatrix, m30, uint32_t(n7))), asFloat(Member(FMatrix, m31, uint32_t(n8))), asFloat(Member(FMatrix, m32, uint32_t(n9))));
        }
        int frame10 = CFrame_SearchFrame(opCharaF().frameC, 0x1ddf958);
        if (!frame10)
            return;
        CFrame_GetLWMatrix(frame10, frame + 0x90);
        DrawShadow_title(15, asFloat(Member(FMatrix, m30, uint32_t(n7))), asFloat(Member(FMatrix, m31, uint32_t(n8))), asFloat(Member(FMatrix, m32, uint32_t(n9))));
    }

    // void MapLoad(): the opening's map loaded (opMapModels): its models, collisions and textures. It waits:
    // DC_OVERLAY_WAITS.
    DC_OVERLAY_ROUTINE(title, 0x1dbe5a0, "MapLoad__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1dbe5d8: goto L1dbe5d8;
        case 0x1dbe608: goto L1dbe608;
        case 0x1dbe648: goto L1dbe648;
        case 0x1dbe668: goto L1dbe668;
        case 0x1dbe6c8: goto L1dbe6c8;
        case 0x1dbe6e0: goto L1dbe6e0;
        case 0x1dbe704: goto L1dbe704;
        case 0x1dbe718: goto L1dbe718;
        case 0x1dbe780: goto L1dbe780;
        case 0x1dbe790: goto L1dbe790;
        case 0x1dbe7a0: goto L1dbe7a0;
        case 0x1dbe7b0: goto L1dbe7b0;
        case 0x1dbe7c0: goto L1dbe7c0;
        case 0x1dbe7d0: goto L1dbe7d0;
        case 0x1dbe7e0: goto L1dbe7e0;
        case 0x1dbe7f0: goto L1dbe7f0;
        case 0x1dbe800: goto L1dbe800;
        case 0x1dbe810: goto L1dbe810;
        case 0x1dbe820: goto L1dbe820;
        case 0x1dbe830: goto L1dbe830;
        case 0x1dbe840: goto L1dbe840;
        case 0x1dbe850: goto L1dbe850;
        case 0x1dbe860: goto L1dbe860;
        case 0x1dbe86c: goto L1dbe86c;
        case 0x1dbe87c: goto L1dbe87c;
        case 0x1dbe88c: goto L1dbe88c;
        case 0x1dbe8a8: goto L1dbe8a8;
        case 0x1dbe8c8: goto L1dbe8c8;
        case 0x1dbe8e8: goto L1dbe8e8;
        case 0x1dbe908: goto L1dbe908;
        case 0x1dbe928: goto L1dbe928;
        case 0x1dbe624: goto L1dbe624;
        case 0x1dbe954: goto L1dbe954;
        case 0x1dbe9a8: goto L1dbe9a8;
        case 0x1dbe9c8: goto L1dbe9c8;
        case 0x1dbe9ec: goto L1dbe9ec;
        case 0x1dbe9fc: goto L1dbe9fc;
        case 0x1dbea2c: goto L1dbea2c;
        case 0x1dbea50: goto L1dbea50;
        case 0x1dbea74: goto L1dbea74;
        case 0x1dbea88: goto L1dbea88;
        case 0x1dbeaf0: goto L1dbeaf0;
        case 0x1dbeb00: goto L1dbeb00;
        case 0x1dbeb10: goto L1dbeb10;
        case 0x1dbeb20: goto L1dbeb20;
        case 0x1dbeb30: goto L1dbeb30;
        case 0x1dbeb40: goto L1dbeb40;
        case 0x1dbeb50: goto L1dbeb50;
        case 0x1dbeb60: goto L1dbeb60;
        case 0x1dbeb70: goto L1dbeb70;
        case 0x1dbeb80: goto L1dbeb80;
        case 0x1dbeb90: goto L1dbeb90;
        case 0x1dbeba0: goto L1dbeba0;
        case 0x1dbebb0: goto L1dbebb0;
        case 0x1dbebc0: goto L1dbebc0;
        case 0x1dbebd0: goto L1dbebd0;
        case 0x1dbebdc: goto L1dbebdc;
        case 0x1dbebec: goto L1dbebec;
        case 0x1dbebfc: goto L1dbebfc;
        case 0x1dbec18: goto L1dbec18;
        case 0x1dbe984: goto L1dbe984;
        default: break;
        }
        call.open(0x1570, saves);
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd7f30;
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[4].ud[0] = 0x4b;
        for (;;)
        {
        L1dbe5d8:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dbe5d8))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0x9f0);
        if (call.callGuest(8, 0x127d40, 0x1dbe608)) // CFrameAttr::CFrameAttr
            return;
    L1dbe608:
        r[3].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x9fc) = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1df0000;
        mapDataBuffer(call.ram).used = 0;
        r[17] = {};
        goto L1dbe938;
        for (;;)
        {
        L1dbe624:
            r[20].ud[0] = sx(r[17].uw[0] << 5);
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[4].ud[0] = sx(DC_MEMBER(OpMapLoadFrame, places[0].file, call.ram, r[2].uw[0] + 0x90));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(world().readBuffer);
                r[6] = {};
                if (call.callGuest(8, 0x13f360, 0x1dbe648)) // LoadFile
                    return;
            L1dbe648:
                r[4].ud[0] = sx(world().readBuffer);
                r[2].ud[0] = 0x1df0000;
                r[5].ud[0] = 0x1defeb0;
                r[6].ud[0] = 2;
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1dbe668)) // LoadMDSFile
                    return;
            L1dbe668:
                r[16] = r[2];
            }
            r[2].ud[0] = 4;
            if (r[17].ud[0] == r[2].ud[0])
            {
                w.opMapModels[0] = r[16].uw[0];
            }
            r[2].ud[0] = 5;
            if (r[17].ud[0] == r[2].ud[0])
            {
                w.opMapModels[1] = r[16].uw[0];
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 67 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 75 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2abb4u + r[3].uw[0]);
                    DC_ELEMENT(ObjAnimeSeq, speed, call.ram, r[2].uw[0]) = r[16].uw[0];
                }
            }
            r[4] = r[16];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x125ef0, 0x1dbe6c8)) // SetFrameAttr
                return;
        L1dbe6c8:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x9f0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x128b50, 0x1dbe6e0)) // CFrame::SetAttr
                return;
        L1dbe6e0:
            r[21].ud[0] = sx(((r[17].uw[0] << 4) - r[17].uw[0]) << 4);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = 0x1e1f6b0;
            r[19].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[4] = r[19];
            if (call.callGuest(8, 0x157910, 0x1dbe704)) // CMapObject::Initialize
                return;
        L1dbe704:
            r[4] = r[19];
            r[5] = r[16];
            r[6] = {};
            if (call.callGuest(8, 0x1570c0, 0x1dbe718)) // CObjectFrame::SetFrame
                return;
        L1dbe718:
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1f798u + r[21].uw[0]);
            DC_MEMBER(CMapObject, index, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1f794u + r[21].uw[0]);
            DC_MEMBER(CMapObject, category, call.ram, r[2].uw[0]) = 0;
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[3] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoadFrame, places[0].z, call.ram, r[3].uw[0] + 0xa0));
            f[2] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoadFrame, places[0].y, call.ram, r[3].uw[0] + 0x9c));
            f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoadFrame, places[0].x, call.ram, r[3].uw[0] + 0x98));
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1530) = f[0];
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1534) = f[2];
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1538) = f[3];
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x1530);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x1dbe780))
                return;
        L1dbe780:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoadFrame, places[0].rotZ, call.ram, r[2].uw[0] + 0xac);
            if (call.callGuest(8, 0x111240, 0x1dbe790)) // fptodp
                return;
        L1dbe790:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbe7a0)) // dpmul
                return;
        L1dbe7a0:
            r[21] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbe7b0)) // litodp
                return;
        L1dbe7b0:
            r[4] = r[21];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbe7c0)) // dpdiv
                return;
        L1dbe7c0:
            r[23] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbe7d0)) // dptofp
                return;
        L1dbe7d0:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoadFrame, places[0].rotY, call.ram, r[2].uw[0] + 0xa8);
            if (call.callGuest(8, 0x111240, 0x1dbe7e0)) // fptodp
                return;
        L1dbe7e0:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbe7f0)) // dpmul
                return;
        L1dbe7f0:
            r[21] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbe800)) // litodp
                return;
        L1dbe800:
            r[4] = r[21];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbe810)) // dpdiv
                return;
        L1dbe810:
            r[21] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbe820)) // dptofp
                return;
        L1dbe820:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoadFrame, places[0].rotX, call.ram, r[2].uw[0] + 0xa4);
            if (call.callGuest(8, 0x111240, 0x1dbe830)) // fptodp
                return;
        L1dbe830:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbe840)) // dpmul
                return;
        L1dbe840:
            r[22] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbe850)) // litodp
                return;
        L1dbe850:
            r[4] = r[22];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbe860)) // dpdiv
                return;
        L1dbe860:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbe86c)) // dptofp
                return;
        L1dbe86c:
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1540) = f[0];
            r[4] = r[21];
            if (call.callGuest(8, 0x110648, 0x1dbe87c)) // dptofp
                return;
        L1dbe87c:
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1544) = f[0];
            r[4] = r[23];
            if (call.callGuest(8, 0x110648, 0x1dbe88c)) // dptofp
                return;
        L1dbe88c:
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1548) = f[0];
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x1540);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x2c));
            if (call.callGuest(8, r[25].uw[0], 0x1dbe8a8))
                return;
        L1dbe8a8:
            r[4] = r[19];
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddf5e8;
            r[6] = {};
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x90));
            if (call.callGuest(8, r[25].uw[0], 0x1dbe8c8))
                return;
        L1dbe8c8:
            r[4] = r[19];
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddf5f0;
            r[6] = {};
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x90));
            if (call.callGuest(8, r[25].uw[0], 0x1dbe8e8))
                return;
        L1dbe8e8:
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            r[4].ud[0] = sx(DC_MEMBER(OpMapLoadFrame, places[0].word04, call.ram, r[3].uw[0] + 0x94));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(world().readBuffer);
                r[6] = {};
                if (call.callGuest(8, 0x13f360, 0x1dbe908)) // LoadFile
                    return;
            L1dbe908:
                r[4].ud[0] = sx(world().readBuffer);
                r[2].ud[0] = 0x1df0000;
                r[5].ud[0] = 0x1defeb0;
                r[6].ud[0] = 0xe;
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1dbe928)) // LoadMDSFile
                    return;
            L1dbe928:
                DC_FIELD(CMapObject, shadowFrame, call.ram, r[19].uw[0]) = r[2].uw[0];
                r[3].ud[0] = 0xffffffffc1a00000ull;
                DC_FIELD(CMapObject, shadowY, call.ram, r[19].uw[0]) = r[3].uw[0];
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1dbe938:
            r[3].ud[0] = sd(r[17].ud[0]) < 75 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbe624))
                return;
        }
        r[3].ud[0] = 0x1de0000;
        r[7].ud[0] = 0x1dd8890;
        r[6].ud[0] = sx(call.sp() + 0xa50);
        r[5].ud[0] = 0x57;
        for (;;)
        {
        L1dbe954:
            lq(call.ram, r[7].uw[0], &r[4]);
            lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x20);
            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
            sq(call.ram, r[6].uw[0], &r[4]);
            sq(call.ram, (r[6].uw[0] + 0x10), &r[3]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            if (sd(r[5].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dbe954))
                return;
        }
        r[16] = {};
        goto L1dbec1c;
        for (;;)
        {
        L1dbe984:
            r[20].ud[0] = sx(r[16].uw[0] << 5);
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[4].ud[0] = sx(DC_MEMBER(OpMapLoadFrame, places2[0].file, call.ram, r[2].uw[0] + 0xa50));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(world().readBuffer);
                r[6] = {};
                if (call.callGuest(8, 0x13f360, 0x1dbe9a8)) // LoadFile
                    return;
            L1dbe9a8:
                r[4].ud[0] = sx(world().readBuffer);
                r[2].ud[0] = 0x1df0000;
                r[5].ud[0] = 0x1defeb0;
                r[6].ud[0] = 2;
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1dbe9c8)) // LoadMDSFile
                    return;
            L1dbe9c8:
                r[18] = r[2];
            }
            if (sd(r[16].ud[0]) > 0)
            {
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x9f0);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x128b50, 0x1dbe9ec)) // CFrame::SetAttr
                    return;
            L1dbe9ec:
                r[4] = r[18];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x125ef0, 0x1dbe9fc)) // SetFrameAttr
                    return;
            }
        L1dbe9fc:
            r[2].ud[0] = 0x29;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1e30000;
                taimatsuFrames(call.ram).frames[8] = r[18].uw[0];
            }
            if (r[16].ud[0] == 0)
            {
                r[4] = r[18];
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1ddf5f8;
                if (call.callGuest(8, 0x128700, 0x1dbea2c)) // CFrame::SearchFrame
                    return;
            L1dbea2c:
                f[13] = 0x43c80000;
                r[3].ud[0] = 0xffffffffc1f00000ull;
                f[14] = r[3].uw[0];
                r[3].ud[0] = 0x43d20000;
                f[12] = r[3].uw[0];
                r[4] = r[2];
                if (call.callGuest(8, 0x127e80, 0x1dbea50)) // CFrame::SetPosition
                    return;
            }
        L1dbea50:
            r[19].ud[0] = sx(((r[16].uw[0] << 4) - r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = 0x1e23df0;
            r[17].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[4] = r[17];
            if (call.callGuest(8, 0x157910, 0x1dbea74)) // CMapObject::Initialize
                return;
        L1dbea74:
            r[4] = r[17];
            r[5] = r[18];
            r[6] = {};
            if (call.callGuest(8, 0x1570c0, 0x1dbea88)) // CObjectFrame::SetFrame
                return;
        L1dbea88:
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e23ed8u + r[19].uw[0]);
            DC_MEMBER(CMapObject, index, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e23ed4u + r[19].uw[0]);
            DC_MEMBER(CMapObject, category, call.ram, r[2].uw[0]) = 0;
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[3] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoadFrame, places2[0].z, call.ram, r[3].uw[0] + 0xa60));
            f[2] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoadFrame, places2[0].y, call.ram, r[3].uw[0] + 0xa5c));
            f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoadFrame, places2[0].x, call.ram, r[3].uw[0] + 0xa58));
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1550) = f[0];
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1554) = f[2];
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1558) = f[3];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x1550);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[17].uw[0] + 0xa0) + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x1dbeaf0))
                return;
        L1dbeaf0:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoadFrame, places2[0].rotZ, call.ram, r[2].uw[0] + 0xa6c);
            if (call.callGuest(8, 0x111240, 0x1dbeb00)) // fptodp
                return;
        L1dbeb00:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbeb10)) // dpmul
                return;
        L1dbeb10:
            r[19] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbeb20)) // litodp
                return;
        L1dbeb20:
            r[4] = r[19];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbeb30)) // dpdiv
                return;
        L1dbeb30:
            r[21] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbeb40)) // dptofp
                return;
        L1dbeb40:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoadFrame, places2[0].rotY, call.ram, r[2].uw[0] + 0xa68);
            if (call.callGuest(8, 0x111240, 0x1dbeb50)) // fptodp
                return;
        L1dbeb50:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbeb60)) // dpmul
                return;
        L1dbeb60:
            r[19] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbeb70)) // litodp
                return;
        L1dbeb70:
            r[4] = r[19];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbeb80)) // dpdiv
                return;
        L1dbeb80:
            r[19] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbeb90)) // dptofp
                return;
        L1dbeb90:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoadFrame, places2[0].rotX, call.ram, r[2].uw[0] + 0xa64);
            if (call.callGuest(8, 0x111240, 0x1dbeba0)) // fptodp
                return;
        L1dbeba0:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbebb0)) // dpmul
                return;
        L1dbebb0:
            r[20] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbebc0)) // litodp
                return;
        L1dbebc0:
            r[4] = r[20];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbebd0)) // dpdiv
                return;
        L1dbebd0:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbebdc)) // dptofp
                return;
        L1dbebdc:
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1560) = f[0];
            r[4] = r[19];
            if (call.callGuest(8, 0x110648, 0x1dbebec)) // dptofp
                return;
        L1dbebec:
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1564) = f[0];
            r[4] = r[21];
            if (call.callGuest(8, 0x110648, 0x1dbebfc)) // dptofp
                return;
        L1dbebfc:
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1568) = f[0];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x1560);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[17].uw[0] + 0xa0) + 0x2c));
            if (call.callGuest(8, r[25].uw[0], 0x1dbec18))
                return;
        L1dbec18:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dbec1c:
            r[3].ud[0] = sd(r[16].ud[0]) < 87 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbe984))
                return;
        }
        call.close(0x1570, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbe5a0, 0x1dbe5d8, 0x1dbe608, 0x1dbe648, 0x1dbe668, 0x1dbe6c8, 0x1dbe6e0, 0x1dbe704,
                              0x1dbe718, 0x1dbe780, 0x1dbe790, 0x1dbe7a0, 0x1dbe7b0, 0x1dbe7c0, 0x1dbe7d0, 0x1dbe7e0,
                              0x1dbe7f0, 0x1dbe800, 0x1dbe810, 0x1dbe820, 0x1dbe830, 0x1dbe840, 0x1dbe850, 0x1dbe860,
                              0x1dbe86c, 0x1dbe87c, 0x1dbe88c, 0x1dbe8a8, 0x1dbe8c8, 0x1dbe8e8, 0x1dbe908, 0x1dbe928,
                              0x1dbe624, 0x1dbe954, 0x1dbe9a8, 0x1dbe9c8, 0x1dbe9ec, 0x1dbe9fc, 0x1dbea2c, 0x1dbea50,
                              0x1dbea74, 0x1dbea88, 0x1dbeaf0, 0x1dbeb00, 0x1dbeb10, 0x1dbeb20, 0x1dbeb30, 0x1dbeb40,
                              0x1dbeb50, 0x1dbeb60, 0x1dbeb70, 0x1dbeb80, 0x1dbeb90, 0x1dbeba0, 0x1dbebb0, 0x1dbebc0,
                              0x1dbebd0, 0x1dbebdc, 0x1dbebec, 0x1dbebfc, 0x1dbec18, 0x1dbe984);
    DC_OVERLAY_WAITS(title, 0x1dbe5a0);

    // void MapLoad2(): the opening's second map loaded the same. It waits: DC_OVERLAY_WAITS.
    DC_OVERLAY_ROUTINE(title, 0x1dbec60, "MapLoad2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1dbec98: goto L1dbec98;
        case 0x1dbecc8: goto L1dbecc8;
        case 0x1dbed08: goto L1dbed08;
        case 0x1dbed28: goto L1dbed28;
        case 0x1dbed90: goto L1dbed90;
        case 0x1dbeda0: goto L1dbeda0;
        case 0x1dbedc4: goto L1dbedc4;
        case 0x1dbedd8: goto L1dbedd8;
        case 0x1dbee40: goto L1dbee40;
        case 0x1dbee50: goto L1dbee50;
        case 0x1dbee60: goto L1dbee60;
        case 0x1dbee70: goto L1dbee70;
        case 0x1dbee80: goto L1dbee80;
        case 0x1dbee90: goto L1dbee90;
        case 0x1dbeea0: goto L1dbeea0;
        case 0x1dbeeb0: goto L1dbeeb0;
        case 0x1dbeec0: goto L1dbeec0;
        case 0x1dbeed0: goto L1dbeed0;
        case 0x1dbeee0: goto L1dbeee0;
        case 0x1dbeef0: goto L1dbeef0;
        case 0x1dbef00: goto L1dbef00;
        case 0x1dbef10: goto L1dbef10;
        case 0x1dbef20: goto L1dbef20;
        case 0x1dbef2c: goto L1dbef2c;
        case 0x1dbef3c: goto L1dbef3c;
        case 0x1dbef4c: goto L1dbef4c;
        case 0x1dbef68: goto L1dbef68;
        case 0x1dbef88: goto L1dbef88;
        case 0x1dbefa8: goto L1dbefa8;
        case 0x1dbefc8: goto L1dbefc8;
        case 0x1dbefe8: goto L1dbefe8;
        case 0x1dbece4: goto L1dbece4;
        case 0x1dbf014: goto L1dbf014;
        case 0x1dbf068: goto L1dbf068;
        case 0x1dbf088: goto L1dbf088;
        case 0x1dbf0ac: goto L1dbf0ac;
        case 0x1dbf0bc: goto L1dbf0bc;
        case 0x1dbf0f4: goto L1dbf0f4;
        case 0x1dbf108: goto L1dbf108;
        case 0x1dbf170: goto L1dbf170;
        case 0x1dbf180: goto L1dbf180;
        case 0x1dbf190: goto L1dbf190;
        case 0x1dbf1a0: goto L1dbf1a0;
        case 0x1dbf1b0: goto L1dbf1b0;
        case 0x1dbf1c0: goto L1dbf1c0;
        case 0x1dbf1d0: goto L1dbf1d0;
        case 0x1dbf1e0: goto L1dbf1e0;
        case 0x1dbf1f0: goto L1dbf1f0;
        case 0x1dbf200: goto L1dbf200;
        case 0x1dbf210: goto L1dbf210;
        case 0x1dbf220: goto L1dbf220;
        case 0x1dbf230: goto L1dbf230;
        case 0x1dbf240: goto L1dbf240;
        case 0x1dbf250: goto L1dbf250;
        case 0x1dbf25c: goto L1dbf25c;
        case 0x1dbf26c: goto L1dbf26c;
        case 0x1dbf27c: goto L1dbf27c;
        case 0x1dbf298: goto L1dbf298;
        case 0x1dbf2c0: goto L1dbf2c0;
        case 0x1dbf044: goto L1dbf044;
        default: break;
        }
        call.open(0x1270, saves);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1dd9370;
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[4].ud[0] = 0x4c;
        for (;;)
        {
        L1dbec98:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dbec98))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0xa10);
        if (call.callGuest(8, 0x127d40, 0x1dbecc8)) // CFrameAttr::CFrameAttr
            return;
    L1dbecc8:
        r[3].ud[0] = 1;
        DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0xa1c) = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1df0000;
        opCharaDataBuffer(call.ram, 0).used = 0;
        r[17] = {};
        goto L1dbeff8;
        for (;;)
        {
        L1dbece4:
            r[20].ud[0] = sx(r[17].uw[0] << 5);
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[5].ud[0] = sx(DC_MEMBER(OpMapLoad2Frame, places[0].file, call.ram, r[2].uw[0] + 0x90));
            if (r[5].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().readBuffer);
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x1dbed08)) // GetPackFile
                    return;
            L1dbed08:
                r[4] = r[2];
                r[2].ud[0] = 0x1df0000;
                r[5].ud[0] = 0x1defe00;
                r[6].ud[0] = 2;
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1dbed28)) // LoadMDSFile
                    return;
            L1dbed28:
                r[16] = r[2];
            }
            r[2].ud[0] = 4;
            if (r[17].ud[0] == r[2].ud[0])
            {
                w.opMapModels[0] = r[16].uw[0];
            }
            r[2].ud[0] = 0x4a;
            if (r[17].ud[0] == r[2].ud[0])
            {
                w.opMapModels[1] = r[16].uw[0];
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 69 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 74 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[2].ud[0] = 0x1e30000;
                    r[2].ud[0] = sx(0x1e2abacu + r[3].uw[0]);
                    DC_ELEMENT(ObjAnimeSeq, end, call.ram, r[2].uw[0]) = r[16].uw[0];
                }
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xa10);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x128b50, 0x1dbed90)) // CFrame::SetAttr
                return;
        L1dbed90:
            r[4] = r[16];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x125ef0, 0x1dbeda0)) // SetFrameAttr
                return;
        L1dbeda0:
            r[21].ud[0] = sx(((r[17].uw[0] << 4) - r[17].uw[0]) << 4);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = 0x1e1f6b0;
            r[19].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[4] = r[19];
            if (call.callGuest(8, 0x157910, 0x1dbedc4)) // CMapObject::Initialize
                return;
        L1dbedc4:
            r[4] = r[19];
            r[5] = r[16];
            r[6] = {};
            if (call.callGuest(8, 0x1570c0, 0x1dbedd8)) // CObjectFrame::SetFrame
                return;
        L1dbedd8:
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1f798u + r[21].uw[0]);
            DC_MEMBER(CMapObject, index, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e1f794u + r[21].uw[0]);
            DC_MEMBER(CMapObject, category, call.ram, r[2].uw[0]) = 0;
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[3] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoad2Frame, places[0].z, call.ram, r[3].uw[0] + 0xa0));
            f[2] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoad2Frame, places[0].y, call.ram, r[3].uw[0] + 0x9c));
            f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoad2Frame, places[0].x, call.ram, r[3].uw[0] + 0x98));
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1230) = f[0];
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1234) = f[2];
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1238) = f[3];
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x1230);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x1dbee40))
                return;
        L1dbee40:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoad2Frame, places[0].rotZ, call.ram, r[2].uw[0] + 0xac);
            if (call.callGuest(8, 0x111240, 0x1dbee50)) // fptodp
                return;
        L1dbee50:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbee60)) // dpmul
                return;
        L1dbee60:
            r[21] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbee70)) // litodp
                return;
        L1dbee70:
            r[4] = r[21];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbee80)) // dpdiv
                return;
        L1dbee80:
            r[23] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbee90)) // dptofp
                return;
        L1dbee90:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoad2Frame, places[0].rotY, call.ram, r[2].uw[0] + 0xa8);
            if (call.callGuest(8, 0x111240, 0x1dbeea0)) // fptodp
                return;
        L1dbeea0:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbeeb0)) // dpmul
                return;
        L1dbeeb0:
            r[21] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbeec0)) // litodp
                return;
        L1dbeec0:
            r[4] = r[21];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbeed0)) // dpdiv
                return;
        L1dbeed0:
            r[21] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbeee0)) // dptofp
                return;
        L1dbeee0:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoad2Frame, places[0].rotX, call.ram, r[2].uw[0] + 0xa4);
            if (call.callGuest(8, 0x111240, 0x1dbeef0)) // fptodp
                return;
        L1dbeef0:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbef00)) // dpmul
                return;
        L1dbef00:
            r[22] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbef10)) // litodp
                return;
        L1dbef10:
            r[4] = r[22];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbef20)) // dpdiv
                return;
        L1dbef20:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbef2c)) // dptofp
                return;
        L1dbef2c:
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1240) = f[0];
            r[4] = r[21];
            if (call.callGuest(8, 0x110648, 0x1dbef3c)) // dptofp
                return;
        L1dbef3c:
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1244) = f[0];
            r[4] = r[23];
            if (call.callGuest(8, 0x110648, 0x1dbef4c)) // dptofp
                return;
        L1dbef4c:
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1248) = f[0];
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0x1240);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x2c));
            if (call.callGuest(8, r[25].uw[0], 0x1dbef68))
                return;
        L1dbef68:
            r[4] = r[19];
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddf5e8;
            r[6] = {};
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x90));
            if (call.callGuest(8, r[25].uw[0], 0x1dbef88))
                return;
        L1dbef88:
            r[4] = r[19];
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = 0x1ddf5f0;
            r[6] = {};
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[19].uw[0] + 0xa0) + 0x90));
            if (call.callGuest(8, r[25].uw[0], 0x1dbefa8))
                return;
        L1dbefa8:
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            r[4].ud[0] = sx(DC_MEMBER(OpMapLoad2Frame, places[0].word04, call.ram, r[3].uw[0] + 0x94));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(world().readBuffer);
                r[6] = {};
                if (call.callGuest(8, 0x13f360, 0x1dbefc8)) // LoadFile
                    return;
            L1dbefc8:
                r[4].ud[0] = sx(world().readBuffer);
                r[2].ud[0] = 0x1df0000;
                r[5].ud[0] = 0x1defeb0;
                r[6].ud[0] = 0xe;
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1dbefe8)) // LoadMDSFile
                    return;
            L1dbefe8:
                DC_FIELD(CMapObject, shadowFrame, call.ram, r[19].uw[0]) = r[2].uw[0];
                r[3].ud[0] = 0xffffffffc1a00000ull;
                DC_FIELD(CMapObject, shadowY, call.ram, r[19].uw[0]) = r[3].uw[0];
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1dbeff8:
            r[3].ud[0] = sd(r[17].ud[0]) < 76 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbece4))
                return;
        }
        r[3].ud[0] = 0x1de0000;
        r[7].ud[0] = 0x1dd9cf0;
        r[6].ud[0] = sx(call.sp() + 0xa70);
        r[5].ud[0] = 0x3e;
        for (;;)
        {
        L1dbf014:
            lq(call.ram, r[7].uw[0], &r[4]);
            lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x20);
            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
            sq(call.ram, r[6].uw[0], &r[4]);
            sq(call.ram, (r[6].uw[0] + 0x10), &r[3]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            if (sd(r[5].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1dbf014))
                return;
        }
        r[16] = {};
        goto L1dbf2c4;
        for (;;)
        {
        L1dbf044:
            r[20].ud[0] = sx(r[16].uw[0] << 5);
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            r[5].ud[0] = sx(DC_MEMBER(OpMapLoad2Frame, places2[0].file, call.ram, r[2].uw[0] + 0xa70));
            if (r[5].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().readBuffer);
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x1dbf068)) // GetPackFile
                    return;
            L1dbf068:
                r[4] = r[2];
                r[2].ud[0] = 0x1df0000;
                r[5].ud[0] = 0x1defe60;
                r[6].ud[0] = 2;
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1262b0, 0x1dbf088)) // LoadMDSFile
                    return;
            L1dbf088:
                r[18] = r[2];
            }
            if (sd(r[16].ud[0]) > 0)
            {
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0xa10);
                r[6].ud[0] = 1;
                r[7].ud[0] = 0x40;
                if (call.callGuest(8, 0x128b50, 0x1dbf0ac)) // CFrame::SetAttr
                    return;
            L1dbf0ac:
                r[4] = r[18];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x125ef0, 0x1dbf0bc)) // SetFrameAttr
                    return;
            }
        L1dbf0bc:
            r[2].ud[0] = 0x1a;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1e30000;
                taimatsuFrames(call.ram).frames[8] = r[18].uw[0];
            }
            r[19].ud[0] = sx(((r[16].uw[0] << 4) - r[16].uw[0]) << 4);
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = 0x1e23df0;
            r[17].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[4] = r[17];
            if (call.callGuest(8, 0x157910, 0x1dbf0f4)) // CMapObject::Initialize
                return;
        L1dbf0f4:
            r[4] = r[17];
            r[5] = r[18];
            r[6] = {};
            if (call.callGuest(8, 0x1570c0, 0x1dbf108)) // CObjectFrame::SetFrame
                return;
        L1dbf108:
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e23ed8u + r[19].uw[0]);
            DC_MEMBER(CMapObject, index, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1e20000;
            r[2].ud[0] = sx(0x1e23ed4u + r[19].uw[0]);
            DC_MEMBER(CMapObject, category, call.ram, r[2].uw[0]) = 0;
            r[3].ud[0] = sx(r[20].uw[0] + call.sp());
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[3] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoad2Frame, places2[0].z, call.ram, r[3].uw[0] + 0xa80));
            f[2] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoad2Frame, places2[0].y, call.ram, r[3].uw[0] + 0xa7c));
            f[0] = bozo::fmul(call.ctx, f[1], DC_MEMBER(OpMapLoad2Frame, places2[0].x, call.ram, r[3].uw[0] + 0xa78));
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1250) = f[0];
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1254) = f[2];
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1258) = f[3];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x1250);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setPositionVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[17].uw[0] + 0xa0) + 0x10));
            if (call.callGuest(8, r[25].uw[0], 0x1dbf170))
                return;
        L1dbf170:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoad2Frame, places2[0].rotZ, call.ram, r[2].uw[0] + 0xa8c);
            if (call.callGuest(8, 0x111240, 0x1dbf180)) // fptodp
                return;
        L1dbf180:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbf190)) // dpmul
                return;
        L1dbf190:
            r[19] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbf1a0)) // litodp
                return;
        L1dbf1a0:
            r[4] = r[19];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbf1b0)) // dpdiv
                return;
        L1dbf1b0:
            r[21] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbf1c0)) // dptofp
                return;
        L1dbf1c0:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoad2Frame, places2[0].rotY, call.ram, r[2].uw[0] + 0xa88);
            if (call.callGuest(8, 0x111240, 0x1dbf1d0)) // fptodp
                return;
        L1dbf1d0:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbf1e0)) // dpmul
                return;
        L1dbf1e0:
            r[19] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbf1f0)) // litodp
                return;
        L1dbf1f0:
            r[4] = r[19];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbf200)) // dpdiv
                return;
        L1dbf200:
            r[19] = r[2];
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbf210)) // dptofp
                return;
        L1dbf210:
            r[2].ud[0] = sx(r[20].uw[0] + call.sp());
            f[12] = DC_MEMBER(OpMapLoad2Frame, places2[0].rotX, call.ram, r[2].uw[0] + 0xa84);
            if (call.callGuest(8, 0x111240, 0x1dbf220)) // fptodp
                return;
        L1dbf220:
            r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe78, 0x1dbf230)) // dpmul
                return;
        L1dbf230:
            r[20] = r[2];
            r[4].ud[0] = 0xb4;
            if (call.callGuest(8, 0x1103f0, 0x1dbf240)) // litodp
                return;
        L1dbf240:
            r[4] = r[20];
            r[5] = r[2];
            if (call.callGuest(8, 0x110120, 0x1dbf250)) // dpdiv
                return;
        L1dbf250:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1dbf25c)) // dptofp
                return;
        L1dbf25c:
            DC_MEMBER(FVector3, x, call.ram, call.sp() + 0x1260) = f[0];
            r[4] = r[19];
            if (call.callGuest(8, 0x110648, 0x1dbf26c)) // dptofp
                return;
        L1dbf26c:
            DC_MEMBER(FVector3, y, call.ram, call.sp() + 0x1264) = f[0];
            r[4] = r[21];
            if (call.callGuest(8, 0x110648, 0x1dbf27c)) // dptofp
                return;
        L1dbf27c:
            DC_MEMBER(FVector3, z, call.ram, call.sp() + 0x1268) = f[0];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x1260);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, setRotationVec, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[17].uw[0] + 0xa0) + 0x2c));
            if (call.callGuest(8, r[25].uw[0], 0x1dbf298))
                return;
        L1dbf298:
            if (r[16].ud[0] == 0)
            {
                r[4] = r[17];
                r[2].ud[0] = 0x1de0000;
                r[5].ud[0] = 0x1ddf5f8;
                r[6] = {};
                r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, frameObjectOnOff, call.ram, DC_MEMBER(CMapObject, vtable, call.ram, r[17].uw[0] + 0xa0) + 0x90));
                if (call.callGuest(8, r[25].uw[0], 0x1dbf2c0))
                    return;
            }
        L1dbf2c0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1dbf2c4:
            r[3].ud[0] = sd(r[16].ud[0]) < 62 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dbf044))
                return;
        }
        call.close(0x1270, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbec60, 0x1dbec98, 0x1dbecc8, 0x1dbed08, 0x1dbed28, 0x1dbed90, 0x1dbeda0, 0x1dbedc4,
                              0x1dbedd8, 0x1dbee40, 0x1dbee50, 0x1dbee60, 0x1dbee70, 0x1dbee80, 0x1dbee90, 0x1dbeea0,
                              0x1dbeeb0, 0x1dbeec0, 0x1dbeed0, 0x1dbeee0, 0x1dbeef0, 0x1dbef00, 0x1dbef10, 0x1dbef20,
                              0x1dbef2c, 0x1dbef3c, 0x1dbef4c, 0x1dbef68, 0x1dbef88, 0x1dbefa8, 0x1dbefc8, 0x1dbefe8,
                              0x1dbece4, 0x1dbf014, 0x1dbf068, 0x1dbf088, 0x1dbf0ac, 0x1dbf0bc, 0x1dbf0f4, 0x1dbf108,
                              0x1dbf170, 0x1dbf180, 0x1dbf190, 0x1dbf1a0, 0x1dbf1b0, 0x1dbf1c0, 0x1dbf1d0, 0x1dbf1e0,
                              0x1dbf1f0, 0x1dbf200, 0x1dbf210, 0x1dbf220, 0x1dbf230, 0x1dbf240, 0x1dbf250, 0x1dbf25c,
                              0x1dbf26c, 0x1dbf27c, 0x1dbf298, 0x1dbf2c0, 0x1dbf044);
    DC_OVERLAY_WAITS(title, 0x1dbec60);

    // void DrawProcess(): the opening's frame drawn: the scene, its faces, the fade.
    DC_OVERLAY_FUNCTION(title, 0x1db0780, "DrawProcess__Fv", void, DrawProcess, ())
    {
        Frame<0x1a0> frame;
        CCamera_GetPos(0x1e095e0, frame + 0x20);
        SndSetCamera(0x1e095e0);
        CCamera_GetCameraMatrix(0x1e095e0, frame + 0x30);
        int act = opScript().act;
        if (act == 5 || act == 8)
            CCameraFollow_Step(0x1e095e0, 1);
        sceVu0UnitMatrix(frame + 0xb0);
        sceVu0MulMatrix(frame + 0x70, frame + 0xb0, frame + 0x30);
        if (opScript().act != 1)
            MGSetViewMatrix2(frame + 0x70, frame + 0x20);
        else
            MGSetViewMatrix(frame + 0x70);
        int act2 = opScript().act;
        if (uint32_t(act2) < 10)
        {
            jumpTable();
            switch (act2)
            {
            case 0:
                OpA_DrawProcess();
                break;
            case 1:
                OpB_DrawProcess();
                break;
            case 2:
                OpB_DrawProcess();
                break;
            case 3:
                OpC_DrawProcess();
                break;
            case 4:
                OpC_DrawProcess();
                break;
            case 5:
                OpC_DrawProcess();
                break;
            case 6:
                OpC_DrawProcess();
                break;
            case 7:
                OpC_DrawProcess();
                break;
            case 8:
                OpD_DrawProcess();
                break;
            default:
                OpD_DrawProcess();
                break;
            }
        }
        DrawMess();
        if (world().opPause == 1)
        {
            setbilinear(0);
            Pointer<IntRect>(frame + 0x140)->x = 0;
            Member(IntRect, y, frame + 0x144) = 0;
            Member(IntRect, w, frame + 0x148) = 10240;
            Member(IntRect, h, frame + 0x14c) = 3584;
            MGFillBox(frame + 0x140, 0, 0, 0, 64);
            CTextureManager_ReloadTexture(0x1c75870, 0, 19);
            Pointer<IntRect>(frame + 0x160)->x = 0;
            Member(IntRect, y, frame + 0x164) = 0;
            Member(IntRect, w, frame + 0x168) = 128;
            Member(IntRect, h, frame + 0x16c) = 128;
            Pointer<IntRect>(frame + 0x150)->x = 256;
            Member(IntRect, y, frame + 0x154) = 160;
            Member(IntRect, w, frame + 0x158) = 128;
            Member(IntRect, h, frame + 0x15c) = 128;
            int vif1Packet = GetVif1Packet();
            set2DSprite3(vif1Packet, CTextureManager_GetTexture2(0x1c75870, 0x1ddd7f8, -1), frame + 0x150, frame + 0x160, 128);
            setbilinear(1);
        }
        MGGetFBuffBackTex(frame + 0x198);
        CTexture_construct(frame + 0xf0);
        Member(CTexture, tex0, frame + 0x118) = Pointer<GsTex0Reg>(frame + 0x198)->value;
        Pointer<IntRect>(frame + 0x180)->x = 0;
        Member(IntRect, y, frame + 0x184) = 0;
        Member(IntRect, w, frame + 0x188) = 640;
        Member(IntRect, h, frame + 0x18c) = 224;
        Pointer<IntRect>(frame + 0x170)->x = 0;
        Member(IntRect, y, frame + 0x174) = 0;
        Member(IntRect, w, frame + 0x178) = 640;
        Member(IntRect, h, frame + 0x17c) = 448;
        set2DSprite6(0, frame + 0xf0, frame + 0x170, frame + 0x180, 128, 128, 128, 35);
        CDispFade_FadeIn(0x1e0e5b0, 0);
        CDispFade_FadeOut(0x1e0e5b0, 0);
    }

    // void OPAnalyz(char *): the opening's script read: its entries (opScriptEntries) and their arguments.
    DC_OVERLAY_FUNCTION(title, 0x1db1400, "OPAnalyz__FPc", void, OPAnalyz, (int a0))
    {
        World &w = world();
        w.opScriptArgs = 0;
        if (!LoadFile(a0, 0x1e0f440, 0x2a3094))
            return;
        for (int i = 0; turn(i < int(*Pointer<uint32_t>(0x2a3094))); i++)
        {
            int n = i + 0x1e0f440;
            if (int8_t(*Pointer<uint8_t>(n)) == 13)
            {
                int n2 = n + 1;
                if (int8_t(*Pointer<uint8_t>(n + 1)) == 10)
                {
                    *Pointer<uint8_t>(n2) = 0;
                    *Pointer<uint8_t>(n) = 0;
                }
            }
        }
        for (int i2 = 0; turn(i2 < 96); i2++)
            Pointer<OpPLight>((i2 << 5) + 0x1e0e810)->used = 0;
        w.opScriptEntries = 0;
        int skipSpace_title2 = 0;
        for (;;)
        {
            if (skipSpace_title2 >= int(*Pointer<uint32_t>(0x2a3094)))
                return;
            loopTurned();
            int n3 = 0;
            int skipSpace_title3 = skipSpace_title(0x1e0f440, skipSpace_title2);
            int skipSpace_title4 = skipSpace_title3;
            if (!memcmp(skipSpace_title3 + 0x1e0f440, 0x1ddd828, 7))
            {
                int checkArg_title2 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5c40);
                if (checkArg_title2 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title2);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd830, 7))
            {
                int checkArg_title3 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5c50);
                if (checkArg_title3 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title3);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd838, 7))
            {
                int checkArg_title4 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5c60);
                if (checkArg_title4 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title4);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd840, 3))
            {
                int checkArg_title5 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 3), 0x1dd5c80);
                if (checkArg_title5 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title5);
                w.opScriptArgs++;
            }
            int n4 = skipSpace_title4 + 0x1e0f440;
            if (!memcmp(n4, 0x1ddd848, 3) && memcmp(n4, 0x1ddd830, 7))
            {
                int checkArg_title6 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 3), 0x1dd5cb0);
                if (checkArg_title6 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title6);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd850, 3))
            {
                int checkArg_title7 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 3), 0x1dd5cd8);
                if (checkArg_title7 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title7);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd858, 3))
            {
                int checkArg_title8 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 3), 0x1dd5d00);
                if (checkArg_title8 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title8);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd860, 3))
            {
                int checkArg_title9 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 3), 0x1dd5d10);
                if (checkArg_title9 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title9);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd868, 3))
            {
                int checkArg_title10 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 3), 0x1dd5ce8);
                if (checkArg_title10 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title10);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd870, 7))
            {
                int checkArg_title11 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5d40);
                if (checkArg_title11 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title11);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd878, 7))
            {
                int checkArg_title12 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5d60);
                if (checkArg_title12 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title12);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd880, 7))
            {
                int checkArg_title13 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5d88);
                if (checkArg_title13 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title13);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd888, 7))
            {
                int checkArg_title14 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 6), 0x1dd5da0);
                if (checkArg_title14 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title14);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd890, 6))
            {
                int checkArg_title15 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 6), 0x1dd5dc0);
                if (checkArg_title15 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title15);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd898, 14))
            {
                int checkArg_title16 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 14), 0x1dd5dd8);
                if (checkArg_title16 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title16);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd8a8, 9))
            {
                int checkArg_title17 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 9), 0x1dd5de8);
                if (checkArg_title17 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title17);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd8b8, 8))
            {
                int checkArg_title18 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 8), 0x1dd5e00);
                if (checkArg_title18 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title18);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd8c8, 9))
            {
                int checkArg_title19 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 9), 0x1dd5e30);
                if (checkArg_title19 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title19);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd8d8, 9))
            {
                int checkArg_title20 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 9), 0x1dd5e50);
                if (checkArg_title20 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title20);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd8e8, 11))
            {
                int checkArg_title21 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 11), 0x1dd5e70);
                if (checkArg_title21 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title21);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd8f8, 9))
            {
                int checkArg_title22 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 9), 0x1dd5ea0);
                if (checkArg_title22 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title22);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd908, 9))
            {
                int checkArg_title23 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 9), 0x1dd5eb8);
                if (checkArg_title23 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title23);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd918, 10))
            {
                int checkArg_title24 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 10), 0x1dd5ed0);
                if (checkArg_title24 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title24);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd928, 4))
            {
                int checkArg_title25 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 4), 0x1dd5ee0);
                if (checkArg_title25 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title25);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd930, 7))
            {
                int checkArg_title26 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5f10);
                if (checkArg_title26 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title26);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd938, 6))
            {
                int checkArg_title27 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 6), 0x1dd5f20);
                if (checkArg_title27 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title27);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd940, 7))
            {
                int checkArg_title28 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5f50);
                if (checkArg_title28 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title28);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd948, 8))
            {
                skipSpace_title4 = skipSpace_title(0x1e0f440, skipSpace_title4 + 8);
                Member(OpDefEntry, values[0], uint32_t((w.opScriptArgs << 8) + 0x1e12440)) = Float(int(*Pointer<uint32_t>(0x2a2230))).bits;
                n3 = 1;
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd958, 8))
            {
                skipSpace_title4 = skipSpace_title(0x1e0f440, skipSpace_title4 + 8);
                Member(OpDefEntry, values[0], uint32_t((w.opScriptArgs << 8) + 0x1e12440)) = Float(int(*Pointer<uint32_t>(0x2a2238))).bits;
                n3 = 1;
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd968, 7))
            {
                int checkArg_title29 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd6020);
                if (checkArg_title29 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title29);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd970, 4))
            {
                int checkArg_title30 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 4), 0x1dd6040);
                if (checkArg_title30 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title30);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd978, 7))
            {
                int checkArg_title31 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd6030);
                if (checkArg_title31 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title31);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd980, 7))
            {
                int checkArg_title32 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd60d0);
                if (checkArg_title32 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title32);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd988, 8))
            {
                int checkArg_title33 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 8), 0x1dd60f0);
                if (checkArg_title33 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title33);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd998, 8))
            {
                int checkArg_title34 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 8), 0x1dd5f80);
                if (checkArg_title34 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title34);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd9a8, 10))
            {
                int checkArg_title35 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 10), 0x1dd5fa8);
                if (checkArg_title35 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title35);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd9b8, 7))
            {
                int checkArg_title36 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd5fc0);
                if (checkArg_title36 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title36);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd9c0, 7))
            {
                int checkArg_title37 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 7), 0x1dd6010);
                if (checkArg_title37 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title37);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd9c8, 8))
            {
                int checkArg_title38 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 8), 0x1dd5c70);
                if (checkArg_title38 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title38);
                w.opScriptArgs++;
            }
            if (!memcmp(skipSpace_title4 + 0x1e0f440, 0x1ddd9d8, 4))
            {
                int checkArg_title39 = checkArg_title(0x1e0f440, skipSpace_title(0x1e0f440, skipSpace_title4 + 4), 0x1dd5ff0);
                if (checkArg_title39 != -1)
                    n3 = 1;
                skipSpace_title4 = skipSpace_title(0x1e0f440, checkArg_title39);
                w.opScriptArgs++;
            }
            if (!n3)
                game_exit2(-1);
            skipSpace_title2 = skipSpace_title(0x1e0f440, skipSpace_title4);
        }
    }

    // int checkArg(char *, int, int *): an opening script entry's arguments read (opScriptArgs).
    DC_OVERLAY_FUNCTION(title, 0x1db4940, "checkArg__FPciPi", int, checkArg_title, (int a0, int a1, Pointer<TeigiTag> a2))
    {
        World &w = world();
        int skipSpace_title2, i, opScriptArgs, n, argKinds, i2, n2, skipSpace_title3, i3, n3;
        int n4, n5, i4, n6, n7, n8, n9, n10, i5, n11;
        int n12;
        Pointer<OpArgText> opArgText;
        Float dptofp2, dptofp3;
        skipSpace_title2 = a1;
        if (!a2->argCount)
            return a1;
        i = 0;
        for (;;)
        {
            if (i >= int(a2->argCount))
                return skipSpace_title2;
            loopTurned();
            opScriptArgs = w.opScriptArgs;
            Pointer<OpDefEntry>((opScriptArgs << 8) + 0x1e12440)->values[0] = Float(int(a2->tagId)).bits;
            n = i << 2;
            argKinds = Pointer<TeigiTag>(n + a2.address)->argKinds[0];
            if (argKinds != 2)
            {
                if (argKinds != 1)
                {
                    if (!argKinds)
                    {
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) != 34)
                            return -1;
                        i2 = skipSpace_title2 + 1;
                        opArgText = nullptr;
                        for (;;)
                        {
                            if (int(opArgText.address) >= 64)
                                goto L1;
                            loopTurned();
                            n2 = int8_t(*Pointer<uint8_t>(a0 + i2));
                            if (n2 == 34)
                                break;
                            opArgText->text[(opScriptArgs << 6) + 0x1e10440] = n2;
                            i2++;
                            opArgText = Pointer<OpArgText>(opArgText.address + 1);
                        }
                        opArgText->text[(opScriptArgs << 6) + 0x1e10440] = 0;
                        i2++;
                    L1:
                        if (opArgText.address == 64)
                            return -1;
                        skipSpace_title2 = skipSpace_title(a0, i2);
                    }
                }
                else
                {
                    if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) != 44)
                        return -1;
                    skipSpace_title3 = skipSpace_title(a0, skipSpace_title2 + 1);
                    i3 = skipSpace_title3;
                    n3 = a0 + skipSpace_title3;
                    if (!memcmp(n3, 0x1ddda00, 2))
                    {
                        Element(OpDefEntry, values, uint32_t(n + ((w.opScriptArgs << 8) + 0x1e12444))) = Float(1.0f).bits;
                        i3 += 2;
                    }
                    else if (!memcmp(n3, 0x1ddda08, 3))
                    {
                        Element(OpDefEntry, values, uint32_t(n + ((w.opScriptArgs << 8) + 0x1e12444))) = 0;
                        i3 += 3;
                    }
                    else
                    {
                        n4 = 0;
                        n5 = int8_t(*Pointer<uint8_t>(n3));
                        if (n5 == 45)
                            n4 = 1;
                        if (n5 >= 48 && n5 < 58)
                            n4 = 1;
                        if (!n4)
                            return -1;
                        dptofp2 = dptofp(atof(n3));
                        Element(OpDefEntry, values, uint32_t(n + ((w.opScriptArgs << 8) + 0x1e12444))) = dptofp2.bits;
                        for (i4 = 0; turn(i4 < 32); i4++)
                        {
                            n6 = 0;
                            if (int8_t(*Pointer<uint8_t>(a0 + i3)) == 45)
                            {
                                i3++;
                                n6 = 1;
                            }
                            n7 = int8_t(*Pointer<uint8_t>(a0 + i3));
                            if (n7 >= 48 && n7 < 58)
                            {
                                i3++;
                                n6 = 1;
                            }
                            if (int8_t(*Pointer<uint8_t>(a0 + i3)) == 46)
                            {
                                i3++;
                                n6 = 1;
                            }
                            if (!n6)
                                break;
                        }
                        if (i4 == 32)
                            return -1;
                    }
                    skipSpace_title2 = skipSpace_title(a0, i3);
                }
            }
            else
            {
                n8 = a0 + skipSpace_title2;
                if (!memcmp(n8, 0x1ddda00, 2))
                {
                    Element(OpDefEntry, values, uint32_t(n + ((w.opScriptArgs << 8) + 0x1e12444))) = Float(1.0f).bits;
                    skipSpace_title2 += 2;
                }
                else if (!memcmp(n8, 0x1ddda08, 3))
                {
                    Element(OpDefEntry, values, uint32_t(n + ((w.opScriptArgs << 8) + 0x1e12444))) = 0;
                    skipSpace_title2 += 3;
                }
                else
                {
                    n9 = 0;
                    n10 = int8_t(*Pointer<uint8_t>(n8));
                    if (n10 == 45)
                        n9 = 1;
                    if (n10 >= 48 && n10 < 58)
                        n9 = 1;
                    if (!n9)
                        return -1;
                    dptofp3 = dptofp(atof(n8));
                    Element(OpDefEntry, values, uint32_t(n + ((w.opScriptArgs << 8) + 0x1e12444))) = dptofp3.bits;
                    for (i5 = 0; turn(i5 < 32); i5++)
                    {
                        n11 = 0;
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) == 45)
                        {
                            skipSpace_title2++;
                            n11 = 1;
                        }
                        n12 = int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2));
                        if (n12 >= 48 && n12 < 58)
                        {
                            skipSpace_title2++;
                            n11 = 1;
                        }
                        if (int8_t(*Pointer<uint8_t>(a0 + skipSpace_title2)) == 46)
                        {
                            skipSpace_title2++;
                            n11 = 1;
                        }
                        if (!n11)
                            break;
                    }
                    if (i5 == 32)
                        return -1;
                }
                skipSpace_title2 = skipSpace_title(a0, skipSpace_title2);
            }
            i++;
        }
    }

    // void FaceChange(int): a character's face changed in the opening (unless paused, opPause).
    DC_OVERLAY_ROUTINE(title, 0x1db87d0, "FaceChange__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {23, 0x90}, {22, 0x80}, {21, 0x70},
                                                                    {20, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30},
                                                                    {16, 0x20}};
        switch (call.from)
        {
        case 0x1db8820: goto L1db8820;
        case 0x1db8830: goto L1db8830;
        case 0x1db8844: goto L1db8844;
        case 0x1db8858: goto L1db8858;
        case 0x1db8864: goto L1db8864;
        case 0x1db8870: goto L1db8870;
        case 0x1db887c: goto L1db887c;
        case 0x1db88b4: goto L1db88b4;
        case 0x1db88dc: goto L1db88dc;
        case 0x1db8a70: goto L1db8a70;
        case 0x1db8c08: goto L1db8c08;
        case 0x1db8d24: goto L1db8d24;
        case 0x1db8d48: goto L1db8d48;
        case 0x1db8e3c: goto L1db8e3c;
        case 0x1db8e78: goto L1db8e78;
        case 0x1db8e88: goto L1db8e88;
        case 0x1db8ea0: goto L1db8ea0;
        case 0x1db8eb4: goto L1db8eb4;
        case 0x1db8ec0: goto L1db8ec0;
        case 0x1db8ecc: goto L1db8ecc;
        default: break;
        }
        call.open(0xe0, saves);
        r[21] = r[4];
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd67e0;
        r[3].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        goto L1db887c;
        if (call.callGuest(8, 0x120c80, 0x1db8820)) // sceVif1PkCnt
            return;
    L1db8820:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1db8830)) // sceVif1PkOpenDirectCode
            return;
    L1db8830:
        r[2].ud[0] = sx(call.sp() + 0xb0);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1db8844)) // sceVif1PkOpenGifTag
            return;
    L1db8844:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1db8858)) // sceVif1PkAddGsAD
            return;
    L1db8858:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1db8864)) // sceVif1PkCloseGifTag
            return;
    L1db8864:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1db8870)) // sceVif1PkCloseDirectCode
            return;
    L1db8870:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x1db887c)) // sceVif1PkTerminate
            return;
    L1db887c:
        r[18].ud[0] = sx(((((r[21].uw[0] << 2) + r[21].uw[0]) << 1) + r[21].uw[0]) << 2);
        r[2].ud[0] = 0x1dd0000;
        r[3].ud[0] = sx(0x1dd67f0u + r[18].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(DC_FIELD(Face, texIdA, call.ram, r[3].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1db88b4)) // CTextureManager::GetTexture
            return;
    L1db88b4:
        r[17] = r[2];
        r[2].ud[0] = 0x1dd0000;
        r[3].ud[0] = sx(0x1dd67f4u + r[18].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(DC_MEMBER(Face, texIdB, call.ram, r[3].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1db88dc)) // CTextureManager::GetTexture
            return;
    L1db88dc:
        if (r[17].ud[0] != 0)
        {
            if (r[2].ud[0] != 0)
                goto L1db88f4;
        }
        goto L1db8ecc;
    L1db88f4:
        r[23].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]))) & 0x3fff;
        r[22].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[17].uw[0]))) & 0x3fff;
        r[16].ud[0] = static_cast<uint64_t>(sd(((DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]) >> 14) & 0x3f) << 32) >> 32);
        r[17].ud[0] = static_cast<uint64_t>(sd(((DC_FIELD(CTexture, tex0, call.ram, r[17].uw[0]) >> 14) & 0x3f) << 32) >> 32);
        r[3].ud[0] = 1;
        if (r[21].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 4;
            if (r[21].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 5;
                if (r[21].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 7;
                    if (r[21].ud[0] != r[3].ud[0])
                    {
                        r[2].ud[0] = sx(w.opPause);
                        if (r[2].ud[0] == 0)
                        {
                            r[4].ud[0] = sx(((((r[21].uw[0] << 1) + r[21].uw[0]) << 2) + r[21].uw[0]) << 2);
                            r[2].ud[0] = 0x1de0000;
                            r[20].ud[0] = sx(0x1de1b44u + r[4].uw[0]);
                            r[3].ud[0] = sx(DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]));
                            r[2].ud[0] = 0x1dd0000;
                            r[5].ud[0] = sx(0x1dd6814u + r[18].uw[0]);
                            r[2].ud[0] = sx(DC_MEMBER(Face, eyeLastCell, call.ram, r[5].uw[0]));
                            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x1dd0000;
                                r[2].ud[0] = sx(0x1dd6818u + r[18].uw[0]);
                                DC_MEMBER(Face, blinkState, call.ram, r[2].uw[0]) = 0;
                            }
                            r[2].ud[0] = 0x1de0000;
                            r[2].ud[0] = 0x1de1b48;
                            r[19].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            f[0] = DC_MEMBER(CScriptActor, eyeTime, call.ram, r[19].uw[0]);
                            r[1].ud[0] = 0x1de0000;
                            f[1] = opScript(call.ram).motionSpeed;
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db8a68;
                            }
                            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                            DC_MEMBER(CScriptActor, eyeTime, call.ram, r[19].uw[0]) = f[0];
                            r[2].ud[0] = 0x1dd0000;
                            r[2].ud[0] = 0x1dd6818;
                            r[6].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                            r[4].ud[0] = sx(DC_MEMBER(Face, blinkState, call.ram, r[6].uw[0]));
                            r[3].ud[0] = 2;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                r[2].ud[0] = 1;
                                if (r[4].ud[0] != r[2].ud[0])
                                {
                                    goto L1db8b44;
                                }
                                r[2].ud[0] = sx(DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]));
                                r[4].ud[0] = sx(DC_MEMBER(Face, eyeLastCell, call.ram, r[5].uw[0]));
                                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                    goto L1db8b44;
                                DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]) = r[2].uw[0] + 0x1;
                                r[2].ud[0] = sx(DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]));
                                if (r[2].ud[0] != r[4].ud[0])
                                    goto L1db8b44;
                                DC_MEMBER(Face, blinkState, call.ram, r[6].uw[0]) = r[3].uw[0];
                                goto L1db8b44;
                            }
                            r[2].ud[0] = sx(DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]));
                            if (sd(r[2].ud[0]) > 0)
                            {
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]) = r[2].uw[0];
                                goto L1db8b44;
                            L1db8a68:
                                if (call.callGuest(8, 0x1046f8, 0x1db8a70)) // rand
                                    return;
                            L1db8a70:
                                r[3].ud[0] = 0xc8;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                r[2].ud[0] = call.ctx->hi;
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sx(DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]));
                                    if (r[2].ud[0] != 0)
                                        goto L1db8b44;
                                    r[3].ud[0] = 1;
                                    r[2].ud[0] = 0x1dd0000;
                                    r[2].ud[0] = sx(0x1dd6818u + r[18].uw[0]);
                                    DC_MEMBER(Face, blinkState, call.ram, r[2].uw[0]) = r[3].uw[0];
                                    DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]) = r[3].uw[0];
                                    r[2].ud[0] = 0x41700000;
                                    f[1] = r[2].uw[0];
                                    r[1].ud[0] = 0x1de0000;
                                    f[0] = bozo::fmul(call.ctx, f[1], opScript(call.ram).motionSpeed);
                                    DC_MEMBER(CScriptActor, eyeTime, call.ram, r[19].uw[0]) = f[0];
                                    goto L1db8b44;
                                }
                                r[2].ud[0] = 2;
                                if (r[21].ud[0] == r[2].ud[0])
                                {
                                    r[1].ud[0] = 0x1de0000;
                                    r[3].ud[0] = sx(opScript(call.ram).actors[2].eyeCell);
                                    r[2].ud[0] = 5;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[2].ud[0] = 4;
                                        r[1].ud[0] = 0x1de0000;
                                        opScript(call.ram).actors[2].eyeCell = r[2].uw[0];
                                        r[1].ud[0] = 0x1de0000;
                                        f[0] = opScript(call.ram).motionSpeed;
                                        r[1].ud[0] = 0x1de0000;
                                        opScript(call.ram).actors[2].eyeTime = f[0];
                                        goto L1db8b44;
                                    }
                                    DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]) = 0;
                                    r[2].ud[0] = 0x1dd0000;
                                    r[2].ud[0] = sx(0x1dd6818u + r[18].uw[0]);
                                    DC_MEMBER(Face, blinkState, call.ram, r[2].uw[0]) = 0;
                                    goto L1db8b44;
                                }
                                DC_MEMBER(CScriptActor, eyeCell, call.ram, r[20].uw[0]) = 0;
                                r[2].ud[0] = 0x1dd0000;
                                r[2].ud[0] = sx(0x1dd6818u + r[18].uw[0]);
                                DC_MEMBER(Face, blinkState, call.ram, r[2].uw[0]) = 0;
                            }
                        }
                    L1db8b44:
                        r[19].ud[0] = sx(((((r[21].uw[0] << 1) + r[21].uw[0]) << 2) + r[21].uw[0]) << 2);
                        r[2].ud[0] = 0x1de0000;
                        r[2].ud[0] = sx(0x1de1b44u + r[19].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(CScriptActor, eyeCell, call.ram, r[2].uw[0]));
                        r[2].ud[0] = 0x1dd0000;
                        r[4].ud[0] = sx(0x1dd6808u + r[18].uw[0]);
                        DC_MEMBER(Face, faceIndexA, call.ram, r[4].uw[0]) = r[3].uw[0];
                        r[2].ud[0] = 0x1dd0000;
                        r[2].ud[0] = sx(0x1dd67fcu + r[18].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(Face, cellHeightA, call.ram, r[2].uw[0]));
                        r[2].ud[0] = 0x1dd0000;
                        r[20].ud[0] = sx(0x1dd6810u + r[18].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(Face, baseY, call.ram, r[20].uw[0]));
                        r[2].ud[0] = sx(DC_MEMBER(Face, faceIndexA, call.ram, r[4].uw[0]) + 0x1);
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[3].uw[0] - r[2].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = 0x80;
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[5].uw[0];
                        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
                        r[3].ud[0] = 0x58;
                        r[2].ud[0] = 0x1dd0000;
                        r[2].ud[0] = sx(0x1dd67f8u + r[18].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] - DC_MEMBER(Face, offsetA, call.ram, r[2].uw[0]));
                        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
                        DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
                        r[4].ud[0] = 0;
                        r[5] = r[23];
                        r[6] = r[16];
                        r[7].ud[0] = 0x13;
                        r[8].ud[0] = sx(call.sp() + 0xc0);
                        r[9] = r[22];
                        r[10] = r[17];
                        r[11] = r[7];
                        if (call.callGuest(8, 0x140660, 0x1db8c08)) // MoveImageTest
                            return;
                    L1db8c08:
                        r[6].ud[0] = sx(w.opPause);
                        if (r[6].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1de0000;
                            f[1] = opScript(call.ram).actors[2].eyeTime;
                            r[2].ud[0] = 0x3f800000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db8c78;
                            }
                            r[1].ud[0] = 0x1de0000;
                            r[3].ud[0] = sx(opScript(call.ram).actors[2].eyeCell);
                            r[2].ud[0] = 4;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = 5;
                                r[1].ud[0] = 0x1de0000;
                                opScript(call.ram).actors[2].eyeCell = r[2].uw[0];
                            }
                            r[1].ud[0] = 0x1de0000;
                            r[3].ud[0] = sx(opScript(call.ram).actors[2].eyeCell);
                            r[2].ud[0] = 6;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = 7;
                                r[1].ud[0] = 0x1de0000;
                                opScript(call.ram).actors[2].eyeCell = r[2].uw[0];
                            }
                        L1db8c78:
                            r[1].ud[0] = 0x1de0000;
                            f[1] = opScript(call.ram).actors[3].eyeTime;
                            r[2].ud[0] = 0x3f800000;
                            f[0] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db8cbc;
                            }
                            r[1].ud[0] = 0x1de0000;
                            r[3].ud[0] = sx(opScript(call.ram).actors[3].eyeCell);
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = 4;
                                r[1].ud[0] = 0x1de0000;
                                opScript(call.ram).actors[3].eyeCell = r[2].uw[0];
                            }
                        }
                    L1db8cbc:
                        if (r[6].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1de0000;
                            r[2].ud[0] = 0x1de1b50;
                            r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                            f[0] = DC_MEMBER(CScriptActor, talkTime, call.ram, r[3].uw[0]);
                            r[1].ud[0] = 0x1de0000;
                            f[1] = opScript(call.ram).motionSpeed;
                            {
                                const bool c = bozo::ps2f::lt(f[0], f[1]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db8d78;
                            }
                            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                            DC_MEMBER(CScriptActor, talkTime, call.ram, r[3].uw[0]) = f[0];
                            r[2].ud[0] = 0x1de0000;
                            r[2].ud[0] = sx(0x1de1b54u + r[19].uw[0]);
                            r[2].ud[0] = DC_MEMBER(CScriptActor, talking, call.ram, r[2].uw[0]);
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x42c80000;
                                f[1] = r[2].uw[0];
                                f[0] = DC_MEMBER(CScriptActor, talkTime, call.ram, r[3].uw[0]);
                                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                                if (call.callGuest(8, 0x1110b0, 0x1db8d24)) // fptosi
                                    return;
                            L1db8d24:
                                r[3].ud[0] = 6;
                                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                r[2].ud[0] = call.ctx->hi;
                                if (r[2].ud[0] == 0)
                                {
                                    if (call.callGuest(8, 0x1046f8, 0x1db8d48)) // rand
                                        return;
                                L1db8d48:
                                    r[3].ud[0] = r[2].ud[0] & 0x3;
                                    if (sd(r[2].ud[0]) < 0)
                                    {
                                        if (r[3].ud[0] != 0)
                                        {
                                            r[3].ud[0] = sx(r[3].uw[0] - 0x4);
                                        }
                                    }
                                    r[2].ud[0] = 0x1de0000;
                                    r[2].ud[0] = sx(0x1de1b4cu + r[19].uw[0]);
                                    DC_MEMBER(CScriptActor, mouthCell, call.ram, r[2].uw[0]) = r[3].uw[0];
                                    goto L1db8d98;
                                L1db8d78:
                                    r[2].ud[0] = 0x1de0000;
                                    r[2].ud[0] = sx(0x1de1b4cu + r[19].uw[0]);
                                    DC_MEMBER(CScriptActor, mouthCell, call.ram, r[2].uw[0]) = 0;
                                    r[2].ud[0] = 0x1de0000;
                                    r[2].ud[0] = sx(0x1de1b54u + r[19].uw[0]);
                                    DC_MEMBER(CScriptActor, talking, call.ram, r[2].uw[0]) = static_cast<uint8_t>(0);
                                }
                            }
                        }
                    L1db8d98:
                        r[2].ud[0] = 0x1de0000;
                        r[2].ud[0] = sx(0x1de1b4cu + r[19].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(CScriptActor, mouthCell, call.ram, r[2].uw[0]));
                        r[2].ud[0] = 0x1dd0000;
                        r[4].ud[0] = sx(0x1dd680cu + r[18].uw[0]);
                        DC_MEMBER(Face, faceIndexB, call.ram, r[4].uw[0]) = r[3].uw[0];
                        r[2].ud[0] = 0x1dd0000;
                        r[2].ud[0] = sx(0x1dd6804u + r[18].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(Face, cellHeightB, call.ram, r[2].uw[0]));
                        r[2].ud[0] = sx(DC_MEMBER(Face, faceIndexB, call.ram, r[4].uw[0]) + 0x1);
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(Face, baseY, call.ram, r[20].uw[0]) - r[3].uw[0]);
                        r[2].ud[0] = 0x80;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[2].uw[0];
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[5].uw[0];
                        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
                        r[3].ud[0] = 0x58;
                        r[2].ud[0] = 0x1dd0000;
                        r[2].ud[0] = sx(0x1dd6800u + r[18].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] - DC_MEMBER(Face, offsetB, call.ram, r[2].uw[0]));
                        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
                        DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
                        r[4].ud[0] = 0;
                        r[5] = r[23];
                        r[6] = r[16];
                        r[7].ud[0] = 0x13;
                        r[8].ud[0] = sx(call.sp() + 0xd0);
                        r[9] = r[22];
                        r[10] = r[17];
                        r[11] = r[7];
                        if (call.callGuest(8, 0x140660, 0x1db8e3c)) // MoveImageTest
                            return;
                    L1db8e3c:
                        r[2].ud[0] = sx(w.opPause);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1de0000;
                            r[3].ud[0] = sx(opScript(call.ram).actors[2].mouthCell);
                            r[2].ud[0] = 4;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = 5;
                                r[1].ud[0] = 0x1de0000;
                                opScript(call.ram).actors[2].mouthCell = r[2].uw[0];
                            }
                        }
                        goto L1db8ecc;
                        if (call.callGuest(8, 0x120c80, 0x1db8e78)) // sceVif1PkCnt
                            return;
                    L1db8e78:
                        r[4].ud[0] = sx(gpWord(call, -0x742c));
                        r[5] = {};
                        if (call.callGuest(8, 0x120e38, 0x1db8e88)) // sceVif1PkOpenDirectCode
                            return;
                    L1db8e88:
                        r[2].ud[0] = 0x1c70000;
                        r[2].ud[0] = 0x1c752c0;
                        r[4].ud[0] = sx(gpWord(call, -0x742c));
                        lq(call.ram, r[2].uw[0], &r[5]);
                        if (call.callGuest(8, 0x120ec0, 0x1db8ea0)) // sceVif1PkOpenGifTag
                            return;
                    L1db8ea0:
                        r[4].ud[0] = sx(gpWord(call, -0x742c));
                        r[5].ud[0] = 0x3f;
                        r[6] = {};
                        if (call.callGuest(8, 0x121028, 0x1db8eb4)) // sceVif1PkAddGsAD
                            return;
                    L1db8eb4:
                        r[4].ud[0] = sx(gpWord(call, -0x742c));
                        if (call.callGuest(8, 0x120ed8, 0x1db8ec0)) // sceVif1PkCloseGifTag
                            return;
                    L1db8ec0:
                        r[4].ud[0] = sx(gpWord(call, -0x742c));
                        if (call.callGuest(8, 0x120e90, 0x1db8ecc)) // sceVif1PkCloseDirectCode
                            return;
                    }
                }
            }
        }
    L1db8ecc:
        call.close(0xe0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db87d0, 0x1db8820, 0x1db8830, 0x1db8844, 0x1db8858, 0x1db8864, 0x1db8870, 0x1db887c,
                              0x1db88b4, 0x1db88dc, 0x1db8a70, 0x1db8c08, 0x1db8d24, 0x1db8d48, 0x1db8e3c, 0x1db8e78,
                              0x1db8e88, 0x1db8ea0, 0x1db8eb4, 0x1db8ec0, 0x1db8ecc);

    // void FaceChange(int): a character's face changed in the opening's later scene.
    DC_OVERLAY_ROUTINE(title, 0x1dc3c90, "FaceChange__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {22, 0x80}, {21, 0x70}, {20, 0x60},
                                                                    {19, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1dc3cc8: goto L1dc3cc8;
        case 0x1dc3cd8: goto L1dc3cd8;
        case 0x1dc3cf0: goto L1dc3cf0;
        case 0x1dc3d04: goto L1dc3d04;
        case 0x1dc3d10: goto L1dc3d10;
        case 0x1dc3d1c: goto L1dc3d1c;
        case 0x1dc3d5c: goto L1dc3d5c;
        case 0x1dc3d84: goto L1dc3d84;
        case 0x1dc3e98: goto L1dc3e98;
        case 0x1dc3f04: goto L1dc3f04;
        case 0x1dc3f28: goto L1dc3f28;
        case 0x1dc401c: goto L1dc401c;
        case 0x1dc402c: goto L1dc402c;
        case 0x1dc403c: goto L1dc403c;
        case 0x1dc4054: goto L1dc4054;
        case 0x1dc4068: goto L1dc4068;
        case 0x1dc4074: goto L1dc4074;
        case 0x1dc4080: goto L1dc4080;
        default: break;
        }
        call.open(0xc0, saves);
        r[20] = r[4];
        goto L1dc3d1c;
        if (call.callGuest(8, 0x120c80, 0x1dc3cc8)) // sceVif1PkCnt
            return;
    L1dc3cc8:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1dc3cd8)) // sceVif1PkOpenDirectCode
            return;
    L1dc3cd8:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1dc3cf0)) // sceVif1PkOpenGifTag
            return;
    L1dc3cf0:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1dc3d04)) // sceVif1PkAddGsAD
            return;
    L1dc3d04:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1dc3d10)) // sceVif1PkCloseGifTag
            return;
    L1dc3d10:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1dc3d1c)) // sceVif1PkCloseDirectCode
            return;
    L1dc3d1c:
        r[19].ud[0] = sx(((((r[20].uw[0] << 2) + r[20].uw[0]) << 1) + r[20].uw[0]) << 2);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(0x1dda9c0u + r[19].uw[0]);
        r[5].ud[0] = sx(DC_FIELD(Face, texIdA, call.ram, r[3].uw[0]));
        if (r[5].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dc3d5c)) // CTextureManager::GetTexture
                return;
        L1dc3d5c:
            r[18] = r[2];
            r[2].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(0x1dda9c4u + r[19].uw[0]);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(DC_MEMBER(Face, texIdB, call.ram, r[3].uw[0]));
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1dc3d84)) // CTextureManager::GetTexture
                return;
        L1dc3d84:
            if (r[18].ud[0] != 0)
            {
                if (r[2].ud[0] != 0)
                    goto L1dc3d9c;
            }
            goto L1dc4080;
        L1dc3d9c:
            r[22].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]))) & 0x3fff;
            r[16].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[18].uw[0]))) & 0x3fff;
            r[17].ud[0] = static_cast<uint64_t>(sd(((DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]) >> 14) & 0x3f) << 32) >> 32);
            r[18].ud[0] = static_cast<uint64_t>(sd(((DC_FIELD(CTexture, tex0, call.ram, r[18].uw[0]) >> 14) & 0x3f) << 32) >> 32);
            r[20].ud[0] = sx(((((r[20].uw[0] << 1) + r[20].uw[0]) << 2) + r[20].uw[0]) << 2);
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(0x1de1b44u + r[20].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(CScriptActor, eyeCell, call.ram, r[2].uw[0]));
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(0x1dda9d8u + r[19].uw[0]);
            DC_MEMBER(Face, faceIndexA, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(0x1dda9ccu + r[19].uw[0]);
            r[5].ud[0] = sx(DC_MEMBER(Face, cellHeightA, call.ram, r[2].uw[0]));
            r[2].ud[0] = 0x1de0000;
            r[21].ud[0] = sx(0x1dda9e0u + r[19].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(Face, baseY, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(DC_MEMBER(Face, faceIndexA, call.ram, r[4].uw[0]) + 0x1);
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[3].uw[0] - r[2].uw[0];
            r[2].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[5].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(0x1dda9c8u + r[19].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] - DC_MEMBER(Face, offsetA, call.ram, r[2].uw[0]));
            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
            DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
            r[4].ud[0] = 0;
            r[5] = r[22];
            r[6] = r[17];
            r[7].ud[0] = 0x13;
            r[8].ud[0] = sx(call.sp() + 0xa0);
            r[9] = r[16];
            r[10] = r[18];
            r[11] = r[7];
            if (call.callGuest(8, 0x140660, 0x1dc3e98)) // MoveImageTest
                return;
        L1dc3e98:
            r[2].ud[0] = sx(w.opPause);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1de0000;
                r[2].ud[0] = 0x1de1b50;
                r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                f[0] = DC_MEMBER(CScriptActor, talkTime, call.ram, r[3].uw[0]);
                r[1].ud[0] = 0x1de0000;
                f[1] = opScript(call.ram).motionSpeed;
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc3f58;
                }
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                DC_MEMBER(CScriptActor, talkTime, call.ram, r[3].uw[0]) = f[0];
                r[2].ud[0] = 0x1de0000;
                r[2].ud[0] = sx(0x1de1b54u + r[20].uw[0]);
                r[2].ud[0] = DC_MEMBER(CScriptActor, talking, call.ram, r[2].uw[0]);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x42c80000;
                    f[1] = r[2].uw[0];
                    f[0] = DC_MEMBER(CScriptActor, talkTime, call.ram, r[3].uw[0]);
                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1dc3f04)) // fptosi
                        return;
                L1dc3f04:
                    r[3].ud[0] = 6;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    if (r[2].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x1046f8, 0x1dc3f28)) // rand
                            return;
                    L1dc3f28:
                        r[3].ud[0] = r[2].ud[0] & 0x3;
                        if (sd(r[2].ud[0]) < 0)
                        {
                            if (r[3].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(r[3].uw[0] - 0x4);
                            }
                        }
                        r[2].ud[0] = 0x1de0000;
                        r[2].ud[0] = sx(0x1de1b4cu + r[20].uw[0]);
                        DC_MEMBER(CScriptActor, mouthCell, call.ram, r[2].uw[0]) = r[3].uw[0];
                        goto L1dc3f78;
                    L1dc3f58:
                        r[2].ud[0] = 0x1de0000;
                        r[2].ud[0] = sx(0x1de1b4cu + r[20].uw[0]);
                        DC_MEMBER(CScriptActor, mouthCell, call.ram, r[2].uw[0]) = 0;
                        r[2].ud[0] = 0x1de0000;
                        r[2].ud[0] = sx(0x1de1b54u + r[20].uw[0]);
                        DC_MEMBER(CScriptActor, talking, call.ram, r[2].uw[0]) = static_cast<uint8_t>(0);
                    }
                }
            }
        L1dc3f78:
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(0x1de1b4cu + r[20].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(CScriptActor, mouthCell, call.ram, r[2].uw[0]));
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(0x1dda9dcu + r[19].uw[0]);
            DC_MEMBER(Face, faceIndexB, call.ram, r[4].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(0x1dda9d4u + r[19].uw[0]);
            r[5].ud[0] = sx(DC_MEMBER(Face, cellHeightB, call.ram, r[2].uw[0]));
            r[2].ud[0] = sx(DC_MEMBER(Face, faceIndexB, call.ram, r[4].uw[0]) + 0x1);
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
            r[3].ud[0] = sx(DC_MEMBER(Face, baseY, call.ram, r[21].uw[0]) - r[3].uw[0]);
            r[2].ud[0] = 0x80;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[5].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = 0;
            r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            r[2].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(0x1dda9d0u + r[19].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] - DC_MEMBER(Face, offsetB, call.ram, r[2].uw[0]));
            DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[2].ud[0];
            DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
            r[4].ud[0] = 0;
            r[5] = r[22];
            r[6] = r[17];
            r[7].ud[0] = 0x13;
            r[8].ud[0] = sx(call.sp() + 0xb0);
            r[9] = r[16];
            r[10] = r[18];
            r[11] = r[7];
            if (call.callGuest(8, 0x140660, 0x1dc401c)) // MoveImageTest
                return;
        L1dc401c:
            goto L1dc4080;
            if (call.callGuest(8, 0x120c80, 0x1dc402c)) // sceVif1PkCnt
                return;
        L1dc402c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x1dc403c)) // sceVif1PkOpenDirectCode
                return;
        L1dc403c:
            r[2].ud[0] = 0x1c70000;
            r[2].ud[0] = 0x1c752c0;
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x1dc4054)) // sceVif1PkOpenGifTag
                return;
        L1dc4054:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x3f;
            r[6] = {};
            if (call.callGuest(8, 0x121028, 0x1dc4068)) // sceVif1PkAddGsAD
                return;
        L1dc4068:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120ed8, 0x1dc4074)) // sceVif1PkCloseGifTag
                return;
        L1dc4074:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120e90, 0x1dc4080)) // sceVif1PkCloseDirectCode
                return;
        }
    L1dc4080:
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc3c90, 0x1dc3cc8, 0x1dc3cd8, 0x1dc3cf0, 0x1dc3d04, 0x1dc3d10, 0x1dc3d1c, 0x1dc3d5c,
                              0x1dc3d84, 0x1dc3e98, 0x1dc3f04, 0x1dc3f28, 0x1dc401c, 0x1dc402c, 0x1dc403c, 0x1dc4054,
                              0x1dc4068, 0x1dc4074, 0x1dc4080);

    // void CBombEffect::Step(): the opening's bomb effect stepped.
    DC_OVERLAY_FUNCTION(title, 0x1dad9c0, "Step__11CBombEffectFv", void, CBombEffect_Step, (int self))
    {
        for (int i = 0; turn(i < 5); i++)
        {
            Pointer<CBombEffect> bombEffect((i << 2) + self);
            int n = bombEffect.address + 256;
            if (bombEffect->active[0] == 1)
            {
                int n2 = bombEffect.address + 128;
                int phase = bombEffect->phase[0];
                if (phase == 3)
                {
                    bombEffect->timer[0]++;
                    bombEffect->size[0] = (asFloat(bombEffect->size[0]) - asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
                    bombEffect->alpha[0] = (asFloat(bombEffect->alpha[0]) - 2.0f).bits;
                    if (int(bombEffect->timer[0]) >= 80)
                        Element(CBombEffect, active, uint32_t(n)) = 0;
                }
                else if (phase == 2)
                {
                    int n3 = bombEffect.address + 160;
                    bombEffect->timer[0]++;
                    bombEffect->size[0] = (asFloat(bombEffect->size[0]) + asFloat(*Pointer<uint32_t>(0x2a1a80))).bits;
                    bombEffect->alpha[0] = (asFloat(bombEffect->alpha[0]) - 3.0f).bits;
                    if (int(bombEffect->timer[0]) >= 20)
                    {
                        Element(CBombEffect, timer, uint32_t(n3)) = 0;
                        Element(CBombEffect, phase, uint32_t(n2))++;
                    }
                }
                else if (phase != 1)
                {
                    if (!phase)
                    {
                        int n4 = bombEffect.address + 160;
                        bombEffect->timer[0]++;
                        bombEffect->size[0] = (asFloat(bombEffect->size[0]) + 8.0f).bits;
                        bombEffect->alpha[0] = (asFloat(bombEffect->alpha[0]) + 4.0f).bits;
                        if (int(bombEffect->timer[0]) >= 3)
                        {
                            Element(CBombEffect, timer, uint32_t(n4)) = 0;
                            Element(CBombEffect, phase, uint32_t(n2))++;
                        }
                    }
                }
                else
                {
                    int n5 = bombEffect.address + 160;
                    bombEffect->timer[0]++;
                    bombEffect->size[0] = (asFloat(bombEffect->size[0]) + 1.0f).bits;
                    bombEffect->alpha[0] = (asFloat(bombEffect->alpha[0]) + 8.0f).bits;
                    if (int(bombEffect->timer[0]) >= 4)
                    {
                        Element(CBombEffect, timer, uint32_t(n5)) = 0;
                        Element(CBombEffect, phase, uint32_t(n2))++;
                    }
                }
            }
        }
        int i2 = 5;
        for (;;)
        {
            if (i2 >= 8)
                return;
            loopTurned();
            Pointer<CBombEffect> bombEffect2((i2 << 2) + self);
            int n6 = bombEffect2.address + 256;
            if (bombEffect2->active[0] == 1)
            {
                int n7 = bombEffect2.address + 128;
                int phase2 = bombEffect2->phase[0];
                if (phase2 == 3)
                {
                    bombEffect2->timer[0]++;
                    bombEffect2->size[0] = (asFloat(bombEffect2->size[0]) - asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
                    bombEffect2->alpha[0] = (asFloat(bombEffect2->alpha[0]) - 2.0f).bits;
                    if (int(bombEffect2->timer[0]) >= 80)
                        Element(CBombEffect, active, uint32_t(n6)) = 0;
                }
                else if (phase2 != 2)
                {
                    if (phase2 != 1)
                    {
                        if (!phase2)
                        {
                            int n8 = bombEffect2.address + 160;
                            bombEffect2->timer[0]++;
                            bombEffect2->size[0] = (asFloat(bombEffect2->size[0]) + 16.0f).bits;
                            if (int(bombEffect2->timer[0]) >= 3)
                            {
                                Element(CBombEffect, timer, uint32_t(n8)) = 0;
                                Element(CBombEffect, phase, uint32_t(n7))++;
                            }
                        }
                    }
                    else
                    {
                        int n9 = bombEffect2.address + 160;
                        bombEffect2->timer[0]++;
                        bombEffect2->size[0] = (asFloat(bombEffect2->size[0]) + 8.0f).bits;
                        if (int(bombEffect2->timer[0]) >= 4)
                        {
                            Element(CBombEffect, timer, uint32_t(n9)) = 0;
                            Element(CBombEffect, phase, uint32_t(n7))++;
                        }
                    }
                }
                else
                {
                    int n10 = bombEffect2.address + 160;
                    bombEffect2->timer[0]++;
                    bombEffect2->size[0] = (asFloat(bombEffect2->size[0]) + asFloat(*Pointer<uint32_t>(0x2a1a80))).bits;
                    if (int(bombEffect2->timer[0]) >= 20)
                    {
                        Element(CBombEffect, timer, uint32_t(n10)) = 0;
                        Element(CBombEffect, phase, uint32_t(n7))++;
                    }
                }
            }
            i2++;
        }
    }

    // void OpSetVolPanSE(float *, float, float, int, int, int): an opening sound effect's volume and pan set from its
    // position.
    DC_OVERLAY_FUNCTION(title, 0x1db10a0, "OpSetVolPanSE__FPfffiii", void, OpSetVolPanSE, (int a0, Float a1, Float a2, int a3, int a4, int a5))
    {
        Frame<0x60> frame;
        SndGetVolPan(frame + 0x58, frame + 0x5c, a0, a1, a2);
        if (asFloat(Member(OpSetVolPanSEFrame, pan, frame + 0x5c)) < -1.0f)
            Member(OpSetVolPanSEFrame, pan, frame + 0x5c) = Float(-1.0f).bits;
        if (asFloat(Member(OpSetVolPanSEFrame, pan, frame + 0x5c)) > 1.0f)
            Member(OpSetVolPanSEFrame, pan, frame + 0x5c) = Float(1.0f).bits;
        CSound_SE_SetPan2(0x2a252c, a3, a4, a5, fptosi(63.0f * asFloat(Member(OpSetVolPanSEFrame, pan, frame + 0x5c))) + 64, 0);
        int seNo = CSound_GetSeNo(0x2a252c, a4, a5);
        int seInfTbl2 = CSound_GetSeInfTbl(0x2a252c);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>((seNo << 2) + seInfTbl2 + 2))) * asFloat(Member(OpSetVolPanSEFrame, volume, frame + 0x58)));
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_SetVol(0x2a252c, a3, a4, a5, fptosi2, 0);
    }

    // void OpPlayVolSE(int, int, int, float): an opening sound effect played at a volume.
    DC_OVERLAY_FUNCTION(title, 0x1db1210, "OpPlayVolSE__Fiiif", void, OpPlayVolSE, (int a0, int a1, int a2, Float a3))
    {
        int seNo = CSound_GetSeNo(0x2a252c, a1, a2);
        int seInfTbl2 = CSound_GetSeInfTbl(0x2a252c);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>((seNo << 2) + seInfTbl2 + 2))) * a3);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_Play4(0x2a252c, a0, a1, a2, 64, 127, fptosi2, 0);
    }

    // void ReaderShadow(): the opening's shadow drawn.
    DC_OVERLAY_FUNCTION(title, 0x1db7760, "ReaderShadow__Fv", void, ReaderShadow, ())
    {
        Frame<0x50> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 6);
        int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 6).rootFrame, 0x1dddf10);
        if (frame2)
        {
            CFrame_GetLWMatrix(frame2, frame + 0x10);
            DrawShadow(asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
        }
        int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 6).rootFrame, 0x1dddf18);
        if (!frame3)
            return;
        CFrame_GetLWMatrix(frame3, frame + 0x10);
        DrawShadow(asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
    }

    // void FadeCansel(): the opening's fade cancelled (a button skips it).
    DC_OVERLAY_FUNCTION(title, 0x1db1360, "FadeCansel__Fv", void, FadeCansel, ())
    {
        Pointer<MidiState> midiState2(CSound_GetMidiState(0x2a252c));
        midiState2->fadeCh0On = 0;
        midiState2->fadeCh1On = 0;
        midiState2->fadeChFOn = 0;
        midiState2->fadeChEOn = 0;
        midiState2->fadeChDOn = 0;
        midiState2->fadeChCOn = 0;
        CSound_SetVol(0x2a252c, 15, 256);
        CSound_SetVol(0x2a252c, 14, 256);
        CSound_SetVol(0x2a252c, 13, 256);
        CSound_SetVol(0x2a252c, 12, 256);
        CSound_Step(0x2a252c);
    }

    // void LoadScene(): an opening scene's data read.
    DC_OVERLAY_FUNCTION(title, 0x1daf6c0, "LoadScene__Fv", void, LoadScene, ())
    {
        Frame<0x60> frame;
        World &w = world();
        int n = frame + 0x40;
        uint64_t model2 = opSceneFiles().model2;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dd5800);
        *Pointer<uint64_t>(n + 16) = model2;
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            int n2 = i << 3;
            LoadFile(Pointer<OpLoadSceneFrame>(n2 + (frame + 0))->models[0].file, w.readBuffer, 0);
            int n3 = i * 4528;
            CCharacter_LoadPackData(n3 + 0x1e098d0, w.readBuffer, Pointer<OpLoadSceneFrame>(n2 + (frame + 0))->models[0].pack, (i << 4) + 0x1defe80, 0);
            Member(CCharacter, motionFrame, uint32_t(n3 + 0x1e09bc0)) = Float(1.0f).bits;
            Member(CCharacter, motionSpeed, uint32_t(n3 + 0x1e09bc8)) = Float(1.0f).bits;
            Member(CCharacter, stepMotion, uint32_t(n3 + 0x1e09bd4)) = 0;
            Member(CCharacter, lastMotion, uint32_t(n3 + 0x1e09bd8)) = 0;
            Member(CCharacter, motionCamera, uint32_t(n3 + 0x1e09be0)) = 0x1e095e0;
            i++;
        }
    }

    // void LoadTexture(): the opening's textures read.
    DC_OVERLAY_FUNCTION(title, 0x1db5070, "LoadTexture__Fv", void, LoadTexture_title, ())
    {
        Frame<0x180> frame;
        World &w = world();
        int i = 0x1dd6280;
        int i2 = frame + 0x10;
        int i3 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        CTextureManager_Initialize(0x1c75870, 16352);
        LoadFile(0x1dddb20, w.readBuffer, 0);
        Member(OpeningLoadTextureFrame, textures[4].name, frame + 0x40) = GetPackFile2(w.readBuffer, 0x1dddb40, 0);
        Member(OpeningLoadTextureFrame, textures[5].name, frame + 0x4c) = GetPackFile2(w.readBuffer, 0x1dddb50, 0);
        Member(OpeningLoadTextureFrame, textures[6].name, frame + 0x58) = GetPackFile2(w.readBuffer, 0x1dddb60, 0);
        Member(OpeningLoadTextureFrame, textures[7].name, frame + 0x64) = GetPackFile2(w.readBuffer, 0x1dddb70, 0);
        Member(OpeningLoadTextureFrame, textures[8].name, frame + 0x70) = GetPackFile2(w.readBuffer, 0x1dddb80, 0);
        Member(OpeningLoadTextureFrame, textures[9].name, frame + 0x7c) = GetPackFile2(w.readBuffer, 0x1dddb90, 0);
        Member(OpeningLoadTextureFrame, textures[10].name, frame + 0x88) = GetPackFile2(w.readBuffer, 0x1dddba0, 0);
        Member(OpeningLoadTextureFrame, textures[11].name, frame + 0x94) = GetPackFile2(w.readBuffer, 0x1dddbb0, 0);
        Member(OpeningLoadTextureFrame, textures[12].name, frame + 0xa0) = GetPackFile2(w.readBuffer, 0x1dddbc0, 0);
        Member(OpeningLoadTextureFrame, textures[13].name, frame + 0xac) = GetPackFile2(w.readBuffer, 0x1dddbd0, 0);
        Member(OpeningLoadTextureFrame, textures[14].name, frame + 0xb8) = GetPackFile2(w.readBuffer, 0x1dddbe0, 0);
        Member(OpeningLoadTextureFrame, textures[15].name, frame + 0xc4) = GetPackFile2(w.readBuffer, 0x1dddbf0, 0);
        Member(OpeningLoadTextureFrame, textures[16].name, frame + 0xd0) = GetPackFile2(w.readBuffer, 0x1dddc00, 0);
        Member(OpeningLoadTextureFrame, textures[17].name, frame + 0xdc) = GetPackFile2(w.readBuffer, 0x1dddc10, 0);
        Member(OpeningLoadTextureFrame, textures[18].name, frame + 0xe8) = GetPackFile2(w.readBuffer, 0x1dddc18, 0);
        Member(OpeningLoadTextureFrame, textures[19].name, frame + 0xf4) = GetPackFile2(w.readBuffer, 0x1dddc28, 0);
        Member(OpeningLoadTextureFrame, textures[20].name, frame + 0x100) = GetPackFile2(w.readBuffer, 0x1dddc38, 0);
        Member(OpeningLoadTextureFrame, textures[21].name, frame + 0x10c) = GetPackFile2(w.readBuffer, 0x1dddc48, 0);
        Member(OpeningLoadTextureFrame, textures[22].name, frame + 0x118) = GetPackFile2(w.readBuffer, 0x1dddc58, 0);
        Member(OpeningLoadTextureFrame, textures[23].name, frame + 0x124) = GetPackFile2(w.readBuffer, 0x1dddc68, 0);
        Member(OpeningLoadTextureFrame, textures[24].name, frame + 0x130) = GetPackFile2(w.readBuffer, 0x1dddc78, 0);
        Member(OpeningLoadTextureFrame, textures[25].name, frame + 0x13c) = GetPackFile2(w.readBuffer, 0x1dddc88, 0);
        Member(OpeningLoadTextureFrame, textures[26].name, frame + 0x148) = GetPackFile2(w.readBuffer, 0x1dddc98, 0);
        Member(OpeningLoadTextureFrame, textures[27].name, frame + 0x154) = GetPackFile2(w.readBuffer, 0x1dddca8, 0);
        Member(OpeningLoadTextureFrame, textures[28].name, frame + 0x160) = GetPackFile2(w.readBuffer, 0x1dddcb8, 0);
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x10);
        opCharaTex().texSlot[0] = 1;
        opCharaTex().texSlot[1] = 2;
        opCharaTex().texSlot[4] = 2;
        opCharaTex().texSlot[5] = 2;
        opCharaTex().texSlot[3] = 4;
        opCharaTex().texSlot[2] = 3;
        opCharaTex().texSlot[6] = 5;
        opCharaTex().texSlot[7] = 6;
    }

    // void SetDanceMotion(): the opening's dance motions read and set.
    DC_OVERLAY_FUNCTION(title, 0x1db5750, "SetDanceMotion__Fv", void, SetDanceMotion, ())
    {
        World &w = world();
        LoadFile(0x1dddd50, w.readBuffer, 0);
        CCharacter_LoadPackData2(0x1df6900, w.readBuffer, 0x1dddd70, 0x1defe40, 0x1defe60, 0);
        opChara(g_machine.ram, 6).motionFrame = Float(120.0f).bits;
        opChara(g_machine.ram, 6).motionSpeed = *Pointer<uint32_t>(0x2a1870);
        opChara(g_machine.ram, 6).stepMotion = 0;
        opChara(g_machine.ram, 6).lastMotion = 0;
        Pointer<MotionInfo>(opChara(g_machine.ram, 6).keyData)->startFrame = opNoroiMotion(g_machine.ram, 0).firstFrame;
        Pointer<MotionTable>(opChara(g_machine.ram, 6).keyData)->motions[0].endFrame = opNoroiMotion(g_machine.ram, 0).length;
        LoadFile(0x1dddd80, w.readBuffer, 0);
        CCharacter_LoadPackData2(0x1df7ab0, w.readBuffer, 0x1dddda0, 0x1defe40, 0x1defe60, 0);
        opChara(g_machine.ram, 7).motionFrame = Float(1.0f).bits;
        opChara(g_machine.ram, 7).motionSpeed = *Pointer<uint32_t>(0x2a1870);
        opChara(g_machine.ram, 7).stepMotion = 0;
        opChara(g_machine.ram, 7).lastMotion = 0;
        Pointer<MotionInfo>(opChara(g_machine.ram, 7).keyData)->startFrame = opDancerMotion(g_machine.ram, 0).firstFrame;
        Pointer<MotionInfo>(opChara(g_machine.ram, 7).keyData)->endFrame = opDancerMotion(g_machine.ram, 0).length;
    }

    // void LoadCharaData(int, int): an opening character's data read.
    DC_OVERLAY_FUNCTION(title, 0x1db8f00, "LoadCharaData__Fii", void, LoadCharaData, (int a0, int a1))
    {
        Frame<0xa0> frame;
        World &w = world();
        int i = 0x1dd6950;
        int i2 = frame + 0x70;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int n = ((((a1 << 1) + a1) << 2) + a1) << 2;
        int n2 = n + 0x1de1b5c;
        int loadState = Member(CScriptActor, loadState, uint32_t(n2));
        if (loadState != 2)
        {
            if (loadState == 1)
            {
                if (ReadBGSync())
                    return;
                Member(CScriptActor, loadState, uint32_t(n2)) = 2;
                return;
            }
            if (loadState)
                return;
            LoadFileBG(Pointer<OpLoadCharaDataFrame>(frame + 0)->files[a1].file, w.readBuffer, 0);
            Member(CScriptActor, loadState, uint32_t(n2)) = 1;
            return;
        }
        int n3 = a1 * 4528;
        int n4 = n3 + 0x1defee0;
        CCharacter_Initialize(n4);
        int n5 = a0 << 4;
        Member(CDataAlloc2, used, uint32_t(n5 + 0x1defe08)) = 0;
        CCharacter_LoadPackData(n4, w.readBuffer, Pointer<OpLoadCharaDataFrame>(frame + 0)->files[a1].pack, n5 + 0x1defe00, 0);
        Member(CCharacter, motionFrame, uint32_t(n3 + 0x1df01d0)) = Float(10.0f).bits;
        Member(CCharacter, motionSpeed, uint32_t(n3 + 0x1df01d8)) = *Pointer<uint32_t>(0x2a1a84);
        Member(CCharacter, stepMotion, uint32_t(n3 + 0x1df01e4)) = 0;
        Member(CCharacter, lastMotion, uint32_t(n3 + 0x1df01e8)) = 0;
        Member(CScriptActor, loadPack, uint32_t(n + 0x1de1b58)) = -1;
        Member(CScriptActor, loadState, uint32_t(n2)) = -1;
    }

    // void LoadCharaMajin(): the genie's data read.
    DC_OVERLAY_FUNCTION(title, 0x1dbfb10, "LoadCharaMajin__Fv", void, LoadCharaMajin, ())
    {
        World &w = world();
        int loadState = opScript().actors[4].loadState;
        if (loadState == 2)
        {
            CCharacter_Initialize(0x1df45a0);
            CCharacter_LoadPackData(0x1df45a0, w.readBuffer, 0x1ddf928, 0x1defe60, 0);
            opChara(g_machine.ram, 4).motionFrame = Float(5.0f).bits;
            opChara(g_machine.ram, 4).motionSpeed = Float(1.0f).bits;
            opChara(g_machine.ram, 4).stepMotion = 0;
            opChara(g_machine.ram, 4).lastMotion = 0;
            opScript().actors[4].loadPack = -1;
            opScript().actors[4].loadState = -1;
            return;
        }
        if (loadState == 1)
        {
            if (ReadBGSync())
                return;
            opScript().actors[4].loadState = 2;
            return;
        }
        if (loadState)
            return;
        LoadFileBG(0x1ddf910, w.readBuffer, 0);
        opScript().actors[4].loadState = 1;
    }

    // void OpB_LoadDataBG(): the opening's part B background read.
    DC_OVERLAY_FUNCTION(title, 0x1db93d0, "OpB_LoadDataBG__Fv", void, OpB_LoadDataBG, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1dde3d0, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpB_LoadDataBG2(): the opening's part B second background read.
    DC_OVERLAY_FUNCTION(title, 0x1db9420, "OpB_LoadDataBG2__Fv", void, OpB_LoadDataBG2, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1dde3f0, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpC_LoadDataBG(): the opening's part C background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbea0, "OpC_LoadDataBG__Fv", void, OpC_LoadDataBG, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddebd0, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpC_LoadDataBG2(): the opening's part C second background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbef0, "OpC_LoadDataBG2__Fv", void, OpC_LoadDataBG2, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddebf0, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpC_LoadDataBG3(): the opening's part C third background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbf40, "OpC_LoadDataBG3__Fv", void, OpC_LoadDataBG3, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddec10, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpC_LoadDataBG4(): the opening's part C fourth background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbf90, "OpC_LoadDataBG4__Fv", void, OpC_LoadDataBG4, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddebd0, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpC_LoadDataBG5(): the opening's part C fifth background read.
    DC_OVERLAY_FUNCTION(title, 0x1dbbfe0, "OpC_LoadDataBG5__Fv", void, OpC_LoadDataBG5, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddec30, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpC_InitProcess2(): the opening's part C second process set up.
    DC_OVERLAY_FUNCTION(title, 0x1dbcdd0, "OpC_InitProcess2__Fv", void, OpC_InitProcess2, ())
    {
        Frame<0x2e0> frame;
        World &w = world();
        do
        {
        } while (turn(ReadBGSync()));
        CTextureManager_DeleteTextureBlock(0x1c75870, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, 14);
        CTextureManager_CleanUpBuffer(0x1c75870);
        int i = 0x1dd7cf0;
        int i2 = frame + 0x40;
        int i3 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        int packFile2 = GetPackFile2(w.readBuffer, 0x1dded08, 0);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x4c);
        textureFileEntry->name = packFile2;
        Member(TextureFileEntry, slot, frame + 0x50) = 0;
        Member(TextureFileEntry, value, frame + 0x54) = 0;
        Pointer<TextureFileEntry>(frame + 0x58)->name = 0;
        CTextureManager_LoadTextureBlock2(0x1c75870, 0, frame + 0x40);
        Pointer<TextureFileEntry>(frame + 0x40)->name = GetPackFile2(w.readBuffer, 0x1ddef68, 0);
        int n = frame + 0x44;
        Member(TextureFileEntry, slot, uint32_t(n)) = 17;
        int n2 = frame + 0x48;
        Member(TextureFileEntry, value, uint32_t(n2)) = 0;
        textureFileEntry->name = 0;
        CTextureManager_LoadTextureBlock2(0x1c75870, 17, frame + 0x40);
        opCharaDataBuffer(g_machine.ram, 6).used = 0;
        int loadMDSFile2 = LoadMDSFile2(GetPackFile2(w.readBuffer, 0x1ddef78, 0), 0x1defe60, 2, 0, 0);
        for (int i4 = 0; turn(i4 < 16); i4++)
            *Pointer<uint32_t>((i4 << 2) + 0x1e2d230) = loadMDSFile2;
        Pointer<TextureFileEntry>(frame + 0x40)->name = GetPackFile2(w.readBuffer, 0x1ddef88, 0);
        Member(TextureFileEntry, slot, uint32_t(n)) = 4;
        Member(TextureFileEntry, value, uint32_t(n2)) = 0;
        textureFileEntry->name = 0;
        CTextureManager_LoadTextureBlock2(0x1c75870, 4, frame + 0x40);
        CCharacter_LoadPackData(0x1dff680, w.readBuffer, 0x1ddef98, 0x1defe60, 0);
        CFrameAttr_construct(frame + 0x100);
        Member(FrameAttributes, scissor, frame + 0x108) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 14).rootFrame, frame + 0x100, 1, 4);
        opChara(g_machine.ram, 14).motionFrame = Float(1.0f).bits;
        opChara(g_machine.ram, 14).motionSpeed = Float(1.0f).bits;
        opChara(g_machine.ram, 14).stepMotion = 0;
        opChara(g_machine.ram, 14).lastMotion = 0;
        Pointer<TextureFileEntry>(frame + 0x40)->name = GetPackFile2(w.readBuffer, 0x1ddefa8, 0);
        Member(TextureFileEntry, slot, uint32_t(n)) = 9;
        Member(TextureFileEntry, value, uint32_t(n2)) = 0;
        textureFileEntry->name = 0;
        CTextureManager_LoadTextureBlock2(0x1c75870, 9, frame + 0x40);
        CCharacter_LoadPackData(0x1e04ef0, w.readBuffer, 0x1ddefb8, 0x1defe60, 0);
        CFrameAttr_construct(frame + 0x160);
        Member(FrameAttributes, scissor, frame + 0x168) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 19).rootFrame, frame + 0x160, 1, 4);
        opChara(g_machine.ram, 19).motionFrame = Float(1.0f).bits;
        opChara(g_machine.ram, 19).motionSpeed = Float(1.0f).bits;
        opChara(g_machine.ram, 19).stepMotion = 0;
        opChara(g_machine.ram, 19).lastMotion = 0;
        CCharacter_LoadPackData(0x1e060a0, w.readBuffer, 0x1ddefc8, 0x1defe60, 0);
        CFrameAttr_construct(frame + 0x1c0);
        Member(FrameAttributes, scissor, frame + 0x1c8) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 20).rootFrame, frame + 0x1c0, 1, 4);
        opChara(g_machine.ram, 20).motionFrame = Float(1.0f).bits;
        opChara(g_machine.ram, 20).motionSpeed = Float(1.0f).bits;
        opChara(g_machine.ram, 20).stepMotion = 0;
        opChara(g_machine.ram, 20).lastMotion = 0;
        Pointer<TextureFileEntry>(frame + 0x40)->name = GetPackFile2(w.readBuffer, 0x1ddefd8, 0);
        Member(TextureFileEntry, slot, uint32_t(n)) = 5;
        Member(TextureFileEntry, value, uint32_t(n2)) = 0;
        textureFileEntry->name = 0;
        CTextureManager_LoadTextureBlock2(0x1c75870, 5, frame + 0x40);
        CCharacter_LoadPackData(0x1e00830, w.readBuffer, 0x1ddefe8, 0x1defe60, 0);
        CFrameAttr_construct(frame + 0x220);
        Member(FrameAttributes, scissor, frame + 0x228) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 15).rootFrame, frame + 0x220, 1, 4);
        opChara(g_machine.ram, 15).motionFrame = Float(300.0f).bits;
        opChara(g_machine.ram, 15).motionSpeed = Float(0.5f).bits;
        opChara(g_machine.ram, 15).stepMotion = 0;
        opChara(g_machine.ram, 15).lastMotion = 0;
        Pointer<TextureFileEntry>(frame + 0x40)->name = GetPackFile2(w.readBuffer, 0x1ddeff8, 0);
        Member(TextureFileEntry, slot, uint32_t(n)) = 6;
        Member(TextureFileEntry, value, uint32_t(n2)) = 0;
        textureFileEntry->name = 0;
        CTextureManager_LoadTextureBlock2(0x1c75870, 6, frame + 0x40);
        CCharacter_LoadPackData(0x1e019e0, w.readBuffer, 0x1ddf008, 0x1defe60, 0);
        CFrameAttr_construct(frame + 0x280);
        Member(FrameAttributes, scissor, frame + 0x288) = 0;
        CFrame_SetAttr(opChara(g_machine.ram, 16).rootFrame, frame + 0x280, 1, 4);
        opChara(g_machine.ram, 16).motionFrame = Float(300.0f).bits;
        opChara(g_machine.ram, 16).motionSpeed = Float(0.5f).bits;
        opChara(g_machine.ram, 16).stepMotion = 0;
        opChara(g_machine.ram, 16).lastMotion = 0;
        opScript().initAct = 0;
    }

    // void OpC_InitProcess4(): the opening's part C fourth process set up.
    DC_OVERLAY_FUNCTION(title, 0x1dbda20, "OpC_InitProcess4__Fv", void, OpC_InitProcess4, ())
    {
        Frame<0xd0> frame;
        World &w = world();
        do
        {
        } while (turn(ReadBGSync()));
        CTextureManager_DeleteTextureBlock(0x1c75870, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, 10);
        CTextureManager_DeleteTextureBlock(0x1c75870, 11);
        CTextureManager_CleanUpBuffer(0x1c75870);
        int i = 0x1dd7db0;
        int i2 = frame + 0x10;
        int i3 = 11;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
        Pointer<TextureFileEntry>(frame + 0x1c)->name = GetPackFile2(w.readBuffer, 0x1dded08, 0);
        Member(TextureFileEntry, slot, frame + 0x20) = 0;
        Member(TextureFileEntry, value, frame + 0x24) = 0;
        Pointer<TextureFileEntry>(frame + 0x28)->name = GetPackFile2(w.readBuffer, 0x1dded18, 0);
        Member(TextureFileEntry, slot, frame + 0x2c) = 10;
        Member(TextureFileEntry, value, frame + 0x30) = 0;
        Pointer<TextureFileEntry>(frame + 0x34)->name = GetPackFile2(w.readBuffer, 0x1dded28, 0);
        Member(TextureFileEntry, slot, frame + 0x38) = 10;
        Member(TextureFileEntry, value, frame + 0x3c) = 0;
        Pointer<TextureFileEntry>(frame + 0x40)->name = GetPackFile2(w.readBuffer, 0x1dded38, 0);
        Member(TextureFileEntry, slot, frame + 0x44) = 10;
        Member(TextureFileEntry, value, frame + 0x48) = 0;
        Pointer<TextureFileEntry>(frame + 0x4c)->name = GetPackFile2(w.readBuffer, 0x1dded48, 0);
        Member(TextureFileEntry, slot, frame + 0x50) = 10;
        Member(TextureFileEntry, value, frame + 0x54) = 0;
        Pointer<TextureFileEntry>(frame + 0x58)->name = GetPackFile2(w.readBuffer, 0x1dded58, 0);
        Member(TextureFileEntry, slot, frame + 0x5c) = 10;
        Member(TextureFileEntry, value, frame + 0x60) = 0;
        Pointer<TextureFileEntry>(frame + 0x64)->name = GetPackFile2(w.readBuffer, 0x1dded68, 0);
        Member(TextureFileEntry, slot, frame + 0x68) = 10;
        Member(TextureFileEntry, value, frame + 0x6c) = 0;
        Pointer<TextureFileEntry>(frame + 0x70)->name = GetPackFile2(w.readBuffer, 0x1dded78, 0);
        Member(TextureFileEntry, slot, frame + 0x74) = 11;
        Member(TextureFileEntry, value, frame + 0x78) = 0;
        Pointer<TextureFileEntry>(frame + 0x7c)->name = GetPackFile2(w.readBuffer, 0x1dded88, 0);
        Member(TextureFileEntry, slot, frame + 0x80) = 11;
        Member(TextureFileEntry, value, frame + 0x84) = 0;
        Pointer<TextureFileEntry>(frame + 0x88)->name = GetPackFile2(w.readBuffer, 0x1dded98, 0);
        Member(TextureFileEntry, slot, frame + 0x8c) = 11;
        Member(TextureFileEntry, value, frame + 0x90) = 0;
        Pointer<TextureFileEntry>(frame + 0x94)->name = GetPackFile2(w.readBuffer, 0x1ddeda8, 0);
        Member(TextureFileEntry, slot, frame + 0x98) = 11;
        Member(TextureFileEntry, value, frame + 0x9c) = 0;
        Pointer<TextureFileEntry>(frame + 0xa0)->name = GetPackFile2(w.readBuffer, 0x1ddf0e8, 0);
        Member(TextureFileEntry, slot, frame + 0xa4) = 17;
        Member(TextureFileEntry, value, frame + 0xa8) = 0;
        Pointer<TextureFileEntry>(frame + 0xac)->name = GetPackFile2(w.readBuffer, 0x1ddf0f8, 0);
        Member(TextureFileEntry, slot, frame + 0xb0) = 17;
        Member(TextureFileEntry, value, frame + 0xb4) = 0;
        Pointer<TextureFileEntry>(frame + 0xb8)->name = 0;
        CTextureManager_LoadTextureBlock2(0x1c75870, -1, frame + 0x10);
        opScript().initAct = 0;
    }

    // void OpD_LoadDataBG(): the opening's part D background read.
    DC_OVERLAY_FUNCTION(title, 0x1dc40b0, "OpD_LoadDataBG__Fv", void, OpD_LoadDataBG, ())
    {
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddfa40, world().readBuffer, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void OpD_LoadDataBG2(): the opening's part D second background read.
    DC_OVERLAY_FUNCTION(title, 0x1dc4100, "OpD_LoadDataBG2__Fv", void, OpD_LoadDataBG2, ())
    {
        Frame<0x20> frame;
        World &w = world();
        while (turn(true))
        {
            if (!ReadBGSync())
            {
                LoadFileBG(0x1ddfa60, w.readBuffer, frame + 0x1c);
                SndBgmLoadBG(0, w.readBuffer + ((int(Pointer<FileSize>(frame + 0x1c)->size) >> 4) << 4) + 16, 0);
                opScript().dataLoad = -1;
                return;
            }
        }
    }

    // void CSeireiKing::Draw(float *, float, int): the spirit king drawn (its sprites and blend: GS packets the
    // original writes in RAM).
    DC_OVERLAY_ROUTINE(title, 0x1dae590, "Draw__11CSeireiKingFPffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60},
                                                                    {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1dae644: goto L1dae644;
        case 0x1dae670: goto L1dae670;
        case 0x1dae680: goto L1dae680;
        case 0x1dae688: goto L1dae688;
        case 0x1dae6f8: goto L1dae6f8;
        case 0x1dae740: goto L1dae740;
        case 0x1dae800: goto L1dae800;
        case 0x1dae854: goto L1dae854;
        case 0x1dae8c0: goto L1dae8c0;
        case 0x1dae8d4: goto L1dae8d4;
        case 0x1dae8fc: goto L1dae8fc;
        case 0x1dae934: goto L1dae934;
        case 0x1dae948: goto L1dae948;
        case 0x1dae970: goto L1dae970;
        case 0x1dae9a8: goto L1dae9a8;
        case 0x1dae9bc: goto L1dae9bc;
        case 0x1dae9e4: goto L1dae9e4;
        case 0x1dae9ec: goto L1dae9ec;
        case 0x1daea34: goto L1daea34;
        case 0x1daea7c: goto L1daea7c;
        case 0x1daeadc: goto L1daeadc;
        case 0x1daeb30: goto L1daeb30;
        case 0x1daebac: goto L1daebac;
        case 0x1daebc0: goto L1daebc0;
        case 0x1daebe8: goto L1daebe8;
        case 0x1daec20: goto L1daec20;
        case 0x1daec34: goto L1daec34;
        case 0x1daec5c: goto L1daec5c;
        case 0x1daec94: goto L1daec94;
        case 0x1daeca8: goto L1daeca8;
        case 0x1daecd0: goto L1daecd0;
        case 0x1daed08: goto L1daed08;
        case 0x1daed1c: goto L1daed1c;
        case 0x1daed44: goto L1daed44;
        case 0x1dae78c: goto L1dae78c;
        case 0x1daed60: goto L1daed60;
        case 0x1daed6c: goto L1daed6c;
        default: break;
        }
        call.open(0x170, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[17] = r[5];
        f[21] = f[12];
        r[16] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x160);
        DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7408));
        r[3].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160);
        r[6].ud[0] = 0 & 0x3;
        r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffc)) | r[6].ud[0];
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = (r[5].ud[0] & sx(0xfffffff3)) | r[3].ud[0];
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160);
        r[2].ud[0] = (r[5].ud[0] & sx(0xffffffcf)) | sx(r[6].uw[0] << 4);
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[5].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
        DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12ef90, 0x1dae644)) // MGSetGsALPHA
            return;
    L1dae644:
        r[4].ud[0] = sx(call.sp() + 0x168);
        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[5].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x16c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x16c) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1dae670)) // MGSetGsZBUF
            return;
    L1dae670:
        r[4] = r[20];
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x1dae680)) // sceVu0CopyVector
            return;
    L1dae680:
        if (call.callGuest(8, 0x1046f8, 0x1dae688)) // rand
            return;
    L1dae688:
        r[4].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + (r[4].uw[0] << 2));
        r[17].ud[0] = sx(r[3].uw[0] << 3);
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] == 0)
        {
            call.ctx->pc = 0x1dae6a8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[4].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx((r[16].uw[0] << 2) + r[16].uw[0]);
        r[18].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
        r[2].ud[0] = 0x42c80000;
        f[1] = bozo::fdiv(call.ctx, bozo::ps2f::fromInt(r[18].uw[0] - r[4].uw[0]), r[2].uw[0]);
        f[0] = bozo::fadd(call.ctx, DC_FIELD(CSeireiKing, trail[0].x, call.ram, r[20].uw[0]), f[1]);
        DC_FIELD(CSeireiKing, trail[0].x, call.ram, r[20].uw[0]) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1dae6f8)) // rand
            return;
    L1dae6f8:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] == 0)
        {
            call.ctx->pc = 0x1dae704; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[2].ud[0] = call.ctx->hi;
        f[1] = bozo::ps2f::fromInt(r[18].uw[0] - r[2].uw[0]);
        r[2].ud[0] = 0x42c80000;
        f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        f[0] = bozo::fadd(call.ctx, DC_FIELD(CSeireiKing, trail[0].y, call.ram, r[20].uw[0]), f[1]);
        DC_FIELD(CSeireiKing, trail[0].y, call.ram, r[20].uw[0]) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1dae740)) // rand
            return;
    L1dae740:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] == 0)
        {
            call.ctx->pc = 0x1dae74c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[2].ud[0] = call.ctx->hi;
        f[1] = bozo::ps2f::fromInt(r[18].uw[0] - r[2].uw[0]);
        r[2].ud[0] = 0x42c80000;
        f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        f[0] = bozo::fadd(call.ctx, DC_FIELD(CSeireiKing, trail[0].z, call.ram, r[20].uw[0]), f[1]);
        DC_FIELD(CSeireiKing, trail[0].z, call.ram, r[20].uw[0]) = f[0];
        r[16] = {};
        goto L1daed48;
        for (;;)
        {
        L1dae78c:
            r[19].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(DC_ELEMENT(CSeireiKing, ages, call.ram, (r[19].uw[0] + r[20].uw[0]) + 0x140));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[2].ud[0] = sx(r[20].uw[0] + (r[16].uw[0] << 4));
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = DC_MEMBER(CSeireiKing, trail[0].x, call.ram, r[2].uw[0]);
                r[23].ud[0] = sx(call.sp() + 0xa4);
                DC_MEMBER(FVector, y, call.ram, r[23].uw[0]) = DC_MEMBER(CSeireiKing, trail[0].y, call.ram, r[2].uw[0] + 0x4);
                r[22].ud[0] = sx(call.sp() + 0xa8);
                DC_MEMBER(FVector, z, call.ram, r[22].uw[0]) = DC_MEMBER(CSeireiKing, trail[0].z, call.ram, r[2].uw[0] + 0x8);
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0xac) = 0x3f800000;
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fdiv(call.ctx, f[21], f[0]);
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xa0);
                f[12] = f[21];
                f[13] = f[20];
                r[7] = {};
                if (call.callGuest(8, 0x12e740, 0x1dae800)) // MGRotTransPers3DSprite
                    return;
            L1dae800:
                r[3].ud[0] = 1;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xd0) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xc0);
                    DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xd4) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xb4);
                    DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xd8) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xb8);
                    DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xdc) = DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xbc);
                    DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xe0) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xb0);
                    DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xe4) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xc4);
                    DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xe8) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xc8);
                    r[2].ud[0] = sx(DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xcc));
                    DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xec) = r[2].uw[0];
                    if (call.callGuest(8, 0x1046f8, 0x1dae854)) // rand
                        return;
                L1dae854:
                    r[3].ud[0] = 3;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            if (r[3].ud[0] != 0)
                            {
                                goto L1dae9e4;
                            }
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0;
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0;
                            r[2].ud[0] = 0x40;
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[2].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x1de0000;
                            r[5].ud[0] = 0x1ddbf68;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x1dae8c0)) // CTextureManager::GetTexture
                                return;
                        L1dae8c0:
                            r[21] = r[2];
                            r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                            f[12] = DC_ELEMENT(CSeireiKing, levels, call.ram, r[2].uw[0] + 0x190);
                            if (call.callGuest(8, 0x111140, 0x1dae8d4)) // fptoui
                                return;
                        L1dae8d4:
                            r[4].ud[0] = 0;
                            r[5] = r[21];
                            r[6].ud[0] = sx(call.sp() + 0xf0);
                            r[7].ud[0] = sx(call.sp() + 0xb0);
                            r[8].ud[0] = sx(call.sp() + 0xd0);
                            r[9].ud[0] = sx(call.sp() + 0xe0);
                            r[10].ud[0] = sx(call.sp() + 0xc0);
                            r[11] = r[2];
                            if (call.callGuest(8, 0x15d470, 0x1dae8fc)) // set3DSprite
                                return;
                        L1dae8fc:
                            goto L1dae9e4;
                        }
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0;
                        r[2].ud[0] = 0x40;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[2].ud[0] = 0x1de0000;
                        r[5].ud[0] = 0x1ddbf70;
                        r[6].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x1312d0, 0x1dae934)) // CTextureManager::GetTexture
                            return;
                    L1dae934:
                        r[21] = r[2];
                        r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                        f[12] = DC_ELEMENT(CSeireiKing, levels, call.ram, r[2].uw[0] + 0x190);
                        if (call.callGuest(8, 0x111140, 0x1dae948)) // fptoui
                            return;
                    L1dae948:
                        r[4].ud[0] = 0;
                        r[5] = r[21];
                        r[6].ud[0] = sx(call.sp() + 0x100);
                        r[7].ud[0] = sx(call.sp() + 0xb0);
                        r[8].ud[0] = sx(call.sp() + 0xd0);
                        r[9].ud[0] = sx(call.sp() + 0xe0);
                        r[10].ud[0] = sx(call.sp() + 0xc0);
                        r[11] = r[2];
                        if (call.callGuest(8, 0x15d470, 0x1dae970)) // set3DSprite
                            return;
                    L1dae970:
                        goto L1dae9e4;
                    }
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = 0;
                    r[2].ud[0] = 0x40;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1ddbf78;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1dae9a8)) // CTextureManager::GetTexture
                        return;
                L1dae9a8:
                    r[21] = r[2];
                    r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                    f[12] = DC_ELEMENT(CSeireiKing, levels, call.ram, r[2].uw[0] + 0x190);
                    if (call.callGuest(8, 0x111140, 0x1dae9bc)) // fptoui
                        return;
                L1dae9bc:
                    r[4].ud[0] = 0;
                    r[5] = r[21];
                    r[6].ud[0] = sx(call.sp() + 0x110);
                    r[7].ud[0] = sx(call.sp() + 0xb0);
                    r[8].ud[0] = sx(call.sp() + 0xd0);
                    r[9].ud[0] = sx(call.sp() + 0xe0);
                    r[10].ud[0] = sx(call.sp() + 0xc0);
                    r[11] = r[2];
                    if (call.callGuest(8, 0x15d470, 0x1dae9e4)) // set3DSprite
                        return;
                }
            L1dae9e4:
                if (call.callGuest(8, 0x1046f8, 0x1dae9ec)) // rand
                    return;
            L1dae9ec:
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
                if (r[17].ud[0] == 0)
                {
                    call.ctx->pc = 0x1dae9f8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[2].ud[0] = call.ctx->hi;
                f[1] = bozo::ps2f::fromInt(r[18].uw[0] - r[2].uw[0]);
                r[2].ud[0] = 0x42c80000;
                f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0), f[1]);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = f[0];
                if (call.callGuest(8, 0x1046f8, 0x1daea34)) // rand
                    return;
            L1daea34:
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
                if (r[17].ud[0] == 0)
                {
                    call.ctx->pc = 0x1daea40; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[2].ud[0] = call.ctx->hi;
                f[1] = bozo::ps2f::fromInt(r[18].uw[0] - r[2].uw[0]);
                r[2].ud[0] = 0x42c80000;
                f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[23].uw[0]), f[1]);
                DC_MEMBER(FVector, y, call.ram, r[23].uw[0]) = f[0];
                if (call.callGuest(8, 0x1046f8, 0x1daea7c)) // rand
                    return;
            L1daea7c:
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
                if (r[17].ud[0] == 0)
                {
                    call.ctx->pc = 0x1daea88; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[2].ud[0] = call.ctx->hi;
                f[1] = bozo::ps2f::fromInt(r[18].uw[0] - r[2].uw[0]);
                r[2].ud[0] = 0x42c80000;
                f[1] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
                f[0] = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[22].uw[0]), f[1]);
                DC_MEMBER(FVector, z, call.ram, r[22].uw[0]) = f[0];
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xa0);
                f[12] = f[21];
                f[13] = f[20];
                r[7] = {};
                if (call.callGuest(8, 0x12e740, 0x1daeadc)) // MGRotTransPers3DSprite
                    return;
            L1daeadc:
                r[3].ud[0] = 1;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xd0) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xc0);
                    DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xd4) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xb4);
                    DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xd8) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xb8);
                    DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xdc) = DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xbc);
                    DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xe0) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0xb0);
                    DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xe4) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0xc4);
                    DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xe8) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0xc8);
                    r[2].ud[0] = sx(DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xcc));
                    DC_MEMBER(IntVector4, w, call.ram, call.sp() + 0xec) = r[2].uw[0];
                    if (call.callGuest(8, 0x1046f8, 0x1daeb30)) // rand
                        return;
                L1daeb30:
                    r[3].ud[0] = r[2].ud[0] & 0x3;
                    if (sd(r[2].ud[0]) < 0)
                    {
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] - 0x4);
                        }
                    }
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    goto L1daed44;
                                }
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0;
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0;
                                r[2].ud[0] = 0x20;
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[2].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
                                r[2].ud[0] = 0x1c70000;
                                r[4].ud[0] = 0x1c75870;
                                r[2].ud[0] = 0x1de0000;
                                r[5].ud[0] = 0x1ddbf80;
                                r[6].ud[0] = sx(0xffffffff);
                                if (call.callGuest(8, 0x1312d0, 0x1daebac)) // CTextureManager::GetTexture
                                    return;
                            L1daebac:
                                r[21] = r[2];
                                r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                                f[12] = DC_ELEMENT(CSeireiKing, levels, call.ram, r[2].uw[0] + 0x190);
                                if (call.callGuest(8, 0x111140, 0x1daebc0)) // fptoui
                                    return;
                            L1daebc0:
                                r[4].ud[0] = 0;
                                r[5] = r[21];
                                r[6].ud[0] = sx(call.sp() + 0x120);
                                r[7].ud[0] = sx(call.sp() + 0xb0);
                                r[8].ud[0] = sx(call.sp() + 0xd0);
                                r[9].ud[0] = sx(call.sp() + 0xe0);
                                r[10].ud[0] = sx(call.sp() + 0xc0);
                                r[11] = r[2];
                                if (call.callGuest(8, 0x15d470, 0x1daebe8)) // set3DSprite
                                    return;
                            L1daebe8:
                                goto L1daed44;
                            }
                            r[2].ud[0] = 0x20;
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[2].uw[0];
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0;
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[2].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x1de0000;
                            r[5].ud[0] = 0x1ddbf80;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x1daec20)) // CTextureManager::GetTexture
                                return;
                        L1daec20:
                            r[21] = r[2];
                            r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                            f[12] = DC_ELEMENT(CSeireiKing, levels, call.ram, r[2].uw[0] + 0x190);
                            if (call.callGuest(8, 0x111140, 0x1daec34)) // fptoui
                                return;
                        L1daec34:
                            r[4].ud[0] = 0;
                            r[5] = r[21];
                            r[6].ud[0] = sx(call.sp() + 0x130);
                            r[7].ud[0] = sx(call.sp() + 0xb0);
                            r[8].ud[0] = sx(call.sp() + 0xd0);
                            r[9].ud[0] = sx(call.sp() + 0xe0);
                            r[10].ud[0] = sx(call.sp() + 0xc0);
                            r[11] = r[2];
                            if (call.callGuest(8, 0x15d470, 0x1daec5c)) // set3DSprite
                                return;
                        L1daec5c:
                            goto L1daed44;
                        }
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0;
                        r[2].ud[0] = 0x20;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[2].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[2].uw[0];
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[2].ud[0] = 0x1de0000;
                        r[5].ud[0] = 0x1ddbf80;
                        r[6].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x1312d0, 0x1daec94)) // CTextureManager::GetTexture
                            return;
                    L1daec94:
                        r[21] = r[2];
                        r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                        f[12] = DC_ELEMENT(CSeireiKing, levels, call.ram, r[2].uw[0] + 0x190);
                        if (call.callGuest(8, 0x111140, 0x1daeca8)) // fptoui
                            return;
                    L1daeca8:
                        r[4].ud[0] = 0;
                        r[5] = r[21];
                        r[6].ud[0] = sx(call.sp() + 0x140);
                        r[7].ud[0] = sx(call.sp() + 0xb0);
                        r[8].ud[0] = sx(call.sp() + 0xd0);
                        r[9].ud[0] = sx(call.sp() + 0xe0);
                        r[10].ud[0] = sx(call.sp() + 0xc0);
                        r[11] = r[2];
                        if (call.callGuest(8, 0x15d470, 0x1daecd0)) // set3DSprite
                            return;
                    L1daecd0:
                        goto L1daed44;
                    }
                    r[2].ud[0] = 0x20;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[2].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[2].uw[0];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x1de0000;
                    r[5].ud[0] = 0x1ddbf80;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1daed08)) // CTextureManager::GetTexture
                        return;
                L1daed08:
                    r[21] = r[2];
                    r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                    f[12] = DC_ELEMENT(CSeireiKing, levels, call.ram, r[2].uw[0] + 0x190);
                    if (call.callGuest(8, 0x111140, 0x1daed1c)) // fptoui
                        return;
                L1daed1c:
                    r[4].ud[0] = 0;
                    r[5] = r[21];
                    r[6].ud[0] = sx(call.sp() + 0x150);
                    r[7].ud[0] = sx(call.sp() + 0xb0);
                    r[8].ud[0] = sx(call.sp() + 0xd0);
                    r[9].ud[0] = sx(call.sp() + 0xe0);
                    r[10].ud[0] = sx(call.sp() + 0xc0);
                    r[11] = r[2];
                    if (call.callGuest(8, 0x15d470, 0x1daed44)) // set3DSprite
                        return;
                }
            }
        L1daed44:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1daed48:
            r[2].ud[0] = sd(r[16].ud[0]) < 19 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dae78c))
                return;
        }
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x1daed60)) // MGSetGsALPHA
            return;
    L1daed60:
        r[4] = {};
        if (call.callGuest(8, 0x12eec0, 0x1daed6c)) // MGSetGsZBUF
            return;
    L1daed6c:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x170, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dae590, 0x1dae644, 0x1dae670, 0x1dae680, 0x1dae688, 0x1dae6f8, 0x1dae740, 0x1dae800,
                              0x1dae854, 0x1dae8c0, 0x1dae8d4, 0x1dae8fc, 0x1dae934, 0x1dae948, 0x1dae970, 0x1dae9a8,
                              0x1dae9bc, 0x1dae9e4, 0x1dae9ec, 0x1daea34, 0x1daea7c, 0x1daeadc, 0x1daeb30, 0x1daebac,
                              0x1daebc0, 0x1daebe8, 0x1daec20, 0x1daec34, 0x1daec5c, 0x1daec94, 0x1daeca8, 0x1daecd0,
                              0x1daed08, 0x1daed1c, 0x1daed44, 0x1dae78c, 0x1daed60, 0x1daed6c);

    // void CSeireiKing::Draw2(CCamera *, float *, float *): the spirit king's light drawn.
    DC_OVERLAY_FUNCTION(title, 0x1daedb0, "Draw2__11CSeireiKingFP7CCameraPfPf", int, CSeireiKing_Draw2, (Pointer<CSeireiKing> self, int a1, int a2, int a3))
    {
        Frame<0x140> frame;
        CCamera_GetPos(a1, frame + 0xa0);
        Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) - asFloat(*Pointer<uint32_t>(a3))).bits;
        int n = frame + 0xa4;
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(a3 + 4))).bits;
        int n2 = frame + 0xa8;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) - asFloat(*Pointer<uint32_t>(a3 + 8))).bits;
        int n3 = frame + 0xa0;
        sceVu0Normalize(n3, n3);
        Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) * 25.0f).bits;
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) * 25.0f).bits;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) * 25.0f).bits;
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x130);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x130)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0x130)->blend = (Pointer<GsAlphaFields>(frame + 0x130)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x130)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x130)->blend = (Pointer<GsAlphaFields>(frame + 0x130)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x138);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x13c) = (Member(GsZbufFields, mask, frame + 0x13c) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        Float lightLevel = asFloat(self->lightLevel);
        if (lightLevel > 0.0f)
        {
            self->lightLevel = (lightLevel - 1.0f).bits;
            sceVu0CopyVector(self.address + 304, a2);
            Pointer<FVector>(frame + 0xb0)->x = self->lightX;
            int n4 = frame + 0xb4;
            Member(FVector, y, uint32_t(n4)) = self->lightY;
            int n5 = frame + 0xb8;
            Member(FVector, z, uint32_t(n5)) = self->lightZ;
            Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
            if (MGRotTransPers3DSprite(frame + 0xc0, frame + 0xd0, frame + 0xb0, 5.0f, 2.5f, 0) == 1)
            {
                Member(SeireiKingDraw2Frame, cornerB.x, frame + 0x100) = Member(SeireiKingDraw2Frame, spriteMax.x, frame + 0xd0);
                Member(SeireiKingDraw2Frame, cornerB.y, frame + 0x104) = Member(SeireiKingDraw2Frame, spriteMin.y, frame + 0xc4);
                int n6 = frame + 0xc8;
                int n7 = frame + 0x108;
                Member(SeireiKingDraw2Frame, cornerB.z, uint32_t(n7)) = Member(SeireiKingDraw2Frame, spriteMin.z, uint32_t(n6));
                Member(IntVector4, w, frame + 0x10c) = Member(IntVector4, w, frame + 0xcc);
                Member(SeireiKingDraw2Frame, cornerC.x, frame + 0x110) = Member(SeireiKingDraw2Frame, spriteMin.x, frame + 0xc0);
                Member(SeireiKingDraw2Frame, cornerC.y, frame + 0x114) = Member(SeireiKingDraw2Frame, spriteMax.y, frame + 0xd4);
                int n8 = frame + 0xd8;
                int n9 = frame + 0x118;
                Member(SeireiKingDraw2Frame, cornerC.z, uint32_t(n9)) = Member(SeireiKingDraw2Frame, spriteMax.z, uint32_t(n8));
                Member(IntVector4, w, frame + 0x11c) = Member(IntVector4, w, frame + 0xdc);
                Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + asFloat(Pointer<FVector>(frame + 0xa0)->x)).bits;
                Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) + asFloat(Member(FVector, y, uint32_t(n)))).bits;
                Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n5))) + asFloat(Member(FVector, z, uint32_t(n2)))).bits;
                if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, frame + 0xb0, 5.0f, 2.5f, 0) == 1)
                {
                    int z = Member(SeireiKingDraw2Frame, innerMin.z, frame + 0xe8);
                    Member(SeireiKingDraw2Frame, spriteMax.z, uint32_t(n8)) = z;
                    Member(SeireiKingDraw2Frame, cornerC.z, uint32_t(n9)) = z;
                    Member(SeireiKingDraw2Frame, spriteMin.z, uint32_t(n6)) = z;
                    Member(SeireiKingDraw2Frame, cornerB.z, uint32_t(n7)) = z;
                }
                Pointer<IntRect>(frame + 0x120)->x = 0;
                Member(IntRect, y, frame + 0x124) = 0;
                Member(IntRect, w, frame + 0x128) = 64;
                Member(IntRect, h, frame + 0x12c) = 64;
                int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x1ddbf68, -1);
                set3DSprite2(0, texture2, frame + 0x120, frame + 0xc0, frame + 0x100, frame + 0x110, frame + 0xd0, fptoui(asFloat(self->lightLevel)));
            }
        }
        MGSetGsALPHA(0);
        return MGSetGsZBUF(0);
    }

    // void CMajinBeem::Draw2(CCamera *, float *, float *): the genie's beam drawn.
    DC_OVERLAY_FUNCTION(title, 0x1dadfa0, "Draw2__10CMajinBeemFP7CCameraPfPf", int, CMajinBeem_Draw2, (Pointer<CMajinBeem> self, int a1, int a2, int a3))
    {
        Frame<0x140> frame;
        CCamera_GetPos(a1, frame + 0xa0);
        Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) - asFloat(*Pointer<uint32_t>(a3))).bits;
        int n = frame + 0xa4;
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) - asFloat(*Pointer<uint32_t>(a3 + 4))).bits;
        int n2 = frame + 0xa8;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) - asFloat(*Pointer<uint32_t>(a3 + 8))).bits;
        int n3 = frame + 0xa0;
        sceVu0Normalize(n3, n3);
        Pointer<FVector>(frame + 0xa0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) * 15.0f).bits;
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) * 15.0f).bits;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) * 15.0f).bits;
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x130);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x130)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0x130)->blend = (Pointer<GsAlphaFields>(frame + 0x130)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x130)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x130)->blend = (Pointer<GsAlphaFields>(frame + 0x130)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x138);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x13c) = (Member(GsZbufFields, mask, frame + 0x13c) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        Float glowAlpha = asFloat(self->glowAlpha);
        if (glowAlpha > 0.0f)
        {
            self->glowAlpha = (glowAlpha - 1.0f).bits;
            self->glowSize = (asFloat(self->glowSize) - 0.25f).bits;
            sceVu0CopyVector(self.address + 944, a2);
            Pointer<FVector>(frame + 0xb0)->x = self->glowX;
            int n4 = frame + 0xb4;
            Member(FVector, y, uint32_t(n4)) = self->glowY;
            int n5 = frame + 0xb8;
            Member(FVector, z, uint32_t(n5)) = self->glowZ;
            Member(FVector, w, frame + 0xbc) = Float(1.0f).bits;
            Float glowSize = asFloat(self->glowSize);
            if (MGRotTransPers3DSprite(frame + 0xc0, frame + 0xd0, frame + 0xb0, glowSize, glowSize / 2.0f, 0) == 1)
            {
                Member(SeireiKingDraw2Frame, cornerB.x, frame + 0x100) = Member(SeireiKingDraw2Frame, spriteMax.x, frame + 0xd0);
                Member(SeireiKingDraw2Frame, cornerB.y, frame + 0x104) = Member(SeireiKingDraw2Frame, spriteMin.y, frame + 0xc4);
                int n6 = frame + 0xc8;
                int n7 = frame + 0x108;
                Member(SeireiKingDraw2Frame, cornerB.z, uint32_t(n7)) = Member(SeireiKingDraw2Frame, spriteMin.z, uint32_t(n6));
                Member(IntVector4, w, frame + 0x10c) = Member(IntVector4, w, frame + 0xcc);
                Member(SeireiKingDraw2Frame, cornerC.x, frame + 0x110) = Member(SeireiKingDraw2Frame, spriteMin.x, frame + 0xc0);
                Member(SeireiKingDraw2Frame, cornerC.y, frame + 0x114) = Member(SeireiKingDraw2Frame, spriteMax.y, frame + 0xd4);
                int n8 = frame + 0xd8;
                int n9 = frame + 0x118;
                Member(SeireiKingDraw2Frame, cornerC.z, uint32_t(n9)) = Member(SeireiKingDraw2Frame, spriteMax.z, uint32_t(n8));
                Member(IntVector4, w, frame + 0x11c) = Member(IntVector4, w, frame + 0xdc);
                Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + asFloat(Pointer<FVector>(frame + 0xa0)->x)).bits;
                Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) + asFloat(Member(FVector, y, uint32_t(n)))).bits;
                Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n5))) + asFloat(Member(FVector, z, uint32_t(n2)))).bits;
                Float glowSize2 = asFloat(self->glowSize);
                if (MGRotTransPers3DSprite(frame + 0xe0, frame + 0xf0, frame + 0xb0, glowSize2, glowSize2 / 2.0f, 0) == 1)
                {
                    int z = Member(SeireiKingDraw2Frame, innerMin.z, frame + 0xe8);
                    Member(SeireiKingDraw2Frame, spriteMax.z, uint32_t(n8)) = z;
                    Member(SeireiKingDraw2Frame, cornerC.z, uint32_t(n9)) = z;
                    Member(SeireiKingDraw2Frame, spriteMin.z, uint32_t(n6)) = z;
                    Member(SeireiKingDraw2Frame, cornerB.z, uint32_t(n7)) = z;
                }
                Pointer<IntRect>(frame + 0x120)->x = 0;
                Member(IntRect, y, frame + 0x124) = 0;
                Member(IntRect, w, frame + 0x128) = 128;
                Member(IntRect, h, frame + 0x12c) = 128;
                int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x1ddbf60, -1);
                set3DSprite2(0, texture2, frame + 0x120, frame + 0xc0, frame + 0x100, frame + 0x110, frame + 0xd0, fptoui(asFloat(self->glowAlpha)));
            }
        }
        MGSetGsALPHA(0);
        return MGSetGsZBUF(0);
    }

    // CScript::Load(const char *): it calls LoadFile.
    DC_OVERLAY_FUNCTION(title, 0x1dabd80, "Load__7CScriptFPCc", int, CScript_Load, (Pointer<CScript> self, int a1))
    {
        self->text = self.address + 1536;
        int loadFile = LoadFile(a1, self->text, self.address + 1512);
        if (!loadFile)
            return loadFile;
        self->waitTime = 0;
        self->message = 0;
        self->messageAutoFrames = 40;
        self->textPos = 0;
        self->step = -1;
        self->word04 = -1;
        self->fadeRequest = 0;
        self->cue = 0;
        self->halted = 0;
        self->act = 0;
        self->dataLoad = -1;
        self->waiting = 0;
        self->clearIndex = 0;
        self->beamPoint = 0;
        self->byte2C = 0;
        self->seArg = 0;
        self->sePlay = 0;
        self->seStop = 0;
        self->musicFadeOut = 0;
        for (int i = 0; turn(i < 128); i++)
            self->args[i] = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 23)
                return loadFile;
            loopTurned();
            int n = (((((i2 << 1) + i2) << 2) + i2) << 2) + self.address;
            Pointer<CScriptActor>(n + 48)->on = 1;
            Member(CScriptActor, motion, uint32_t(n + 52)) = 0;
            Member(CScriptActor, nextMotion, uint32_t(n + 56)) = -1;
            Member(CScriptActor, dancerPart, uint32_t(n + 60)) = 0;
            Member(CScriptActor, onDancer, uint32_t(n + 64)) = 0;
            Member(CScriptActor, eyeCell, uint32_t(n + 68)) = 0;
            Member(CScriptActor, eyeTime, uint32_t(n + 72)) = 0;
            Member(CScriptActor, mouthCell, uint32_t(n + 76)) = 0;
            Member(CScriptActor, talkTime, uint32_t(n + 80)) = 0;
            Member(CScriptActor, talking, uint32_t(n + 84)) = 0;
            Member(CScriptActor, loadPack, uint32_t(n + 88)) = -1;
            Member(CScriptActor, loadState, uint32_t(n + 92)) = -1;
            Member(CScriptActor, motionSpeed, uint32_t(n + 96)) = *Pointer<uint32_t>(0x2a18f0);
            i2++;
        }
    }

    // CScript::Step(): it calls CScript::SkipSpace, memcmp, CScript::CheckScript, exit.
    DC_OVERLAY_FUNCTION(title, 0x1dabee0, "Step__7CScriptFv", void, CScript_Step, (Pointer<CScript> self))
    {
        Float waitTime;
        int n, n2, i, n3, n4;
        Pointer<ScriptCommand> scriptCommand;
        if (self->halted)
            return;
        if (self->waiting)
            self->waitTime = (1.0f + asFloat(self->motionSpeed)).bits;
        waitTime = asFloat(self->waitTime);
        if (waitTime >= 1.0f)
        {
            self->waitTime = (waitTime - asFloat(self->motionSpeed)).bits;
            return;
        }
        n = 0;
        self->textPos = CScript_SkipSpace(self, self->text, self->textPos);
        while (turn(true))
        {
            n2 = 1;
            i = 0;
            for (;;)
            {
                if (i >= 26)
                    goto L1;
                loopTurned();
                n3 = ((((i << 2) + i) << 1) + i) << 2;
                scriptCommand = Pointer<ScriptCommand>(n3 + 0x1dd5380);
                n4 = n3 + 0x1dd5384;
                if (!memcmp(self->text + self->textPos, scriptCommand->name, *Pointer<uint32_t>(n4)))
                    break;
                i++;
            }
            n2 = 0;
            self->textPos = CScript_SkipSpace(self, self->text, self->textPos + *Pointer<uint32_t>(n4));
            self->textPos = CScript_CheckScript(self, self->text, self->textPos, scriptCommand, i);
            if (self->textPos != 0xffffffff && uint32_t(i - 23) < 3)
                n = 1;
        L1:
            if (n2)
                game_exit2(-1);
            if (n)
                return;
        }
    }

    // CScript::CheckScript(char *, int, CSCRIPT_COMMAND *, int): it calls CScript::CheckArg, fptosi.
    DC_OVERLAY_FUNCTION(title, 0x1dac110, "CheckScript__7CScriptFPciP15CSCRIPT_COMMANDi", int, CScript_CheckScript, (Pointer<CScript> self, int a1, int a2, Pointer<ScriptCommand> a3, int a4))
    {
        int arg = a2;
        if (a3->argCount)
            arg = CScript_CheckArg(self, a1, a2, a3);
        if (uint32_t(a4) >= 26)
            return arg;
        jumpTable();
        switch (a4)
        {
        case 0:
        {
            int fptosi2 = fptosi(asFloat(self->args[1]));
            int fptosi3 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, motion, uint32_t((((((fptosi3 << 1) + fptosi3) << 2) + fptosi3) << 2) + self.address + 52)) = fptosi2;
            int fptosi4 = fptosi(asFloat(self->args[2]));
            int fptosi5 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, nextMotion, uint32_t((((((fptosi5 << 1) + fptosi5) << 2) + fptosi5) << 2) + self.address + 56)) = fptosi4;
            return arg;
        }
        case 1:
        {
            int fptosi6 = fptosi(asFloat(self->args[1]));
            int fptosi7 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, motion, uint32_t((((((fptosi7 << 1) + fptosi7) << 2) + fptosi7) << 2) + self.address + 52)) = fptosi6;
            int fptosi8 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, nextMotion, uint32_t((((((fptosi8 << 1) + fptosi8) << 2) + fptosi8) << 2) + self.address + 56)) = -1;
            return arg;
        }
        case 2:
        {
            int fptosi9 = fptosi(asFloat(self->args[1]));
            int fptosi10 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, dancerPart, uint32_t((((((fptosi10 << 1) + fptosi10) << 2) + fptosi10) << 2) + self.address + 60)) = fptosi9;
            int fptosi11 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, onDancer, uint32_t((((((fptosi11 << 1) + fptosi11) << 2) + fptosi11) << 2) + self.address + 64)) = 1;
            return arg;
        }
        case 3:
        {
            int fptosi12 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, talking, uint32_t((((((fptosi12 << 1) + fptosi12) << 2) + fptosi12) << 2) + self.address + 84)) = 1;
            self->message = fptosi(asFloat(self->args[1]));
            self->messageTime = self->args[2];
            Float args = asFloat(self->args[2]);
            int fptosi13 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, talkTime, uint32_t((((((fptosi13 << 1) + fptosi13) << 2) + fptosi13) << 2) + self.address + 80)) = args.bits;
            self->messageX = fptosi(asFloat(self->args[3]));
            self->messageY = fptosi(asFloat(self->args[4]));
            self->word4FC = fptosi(asFloat(self->args[0]));
            self->pointerX = fptosi(asFloat(self->args[5]));
            self->pointerY = fptosi(asFloat(self->args[6]));
            return arg;
        }
        case 4:
        {
            int fptosi14 = int8_t(fptosi(asFloat(self->args[1])));
            int fptosi15 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, eyeCell, uint32_t((((((fptosi15 << 1) + fptosi15) << 2) + fptosi15) << 2) + self.address + 68)) = fptosi14;
            Float args2 = asFloat(self->args[2]);
            int fptosi16 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, eyeTime, uint32_t((((((fptosi16 << 1) + fptosi16) << 2) + fptosi16) << 2) + self.address + 72)) = args2.bits;
            return arg;
        }
        case 5:
        {
            int fptosi17 = int8_t(fptosi(asFloat(self->args[1])));
            int fptosi18 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, mouthCell, uint32_t((((((fptosi18 << 1) + fptosi18) << 2) + fptosi18) << 2) + self.address + 76)) = fptosi17;
            Float args3 = asFloat(self->args[2]);
            int fptosi19 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, talkTime, uint32_t((((((fptosi19 << 1) + fptosi19) << 2) + fptosi19) << 2) + self.address + 80)) = args3.bits;
            return arg;
        }
        case 6:
        {
            if (1.0f == asFloat(self->args[1]))
            {
                int fptosi20 = fptosi(asFloat(self->args[0]));
                Pointer<CScriptActor>((((((fptosi20 << 1) + fptosi20) << 2) + fptosi20) << 2) + self.address + 48)->on = 1;
                return arg;
            }
            int fptosi21 = fptosi(asFloat(self->args[0]));
            Pointer<CScriptActor>((((((fptosi21 << 1) + fptosi21) << 2) + fptosi21) << 2) + self.address + 48)->on = 0;
            return arg;
        }
        case 7:
        {
            Float args4 = asFloat(self->args[1]);
            int fptosi22 = fptosi(asFloat(self->args[0]));
            Member(CScriptActor, motionSpeed, uint32_t((((((fptosi22 << 1) + fptosi22) << 2) + fptosi22) << 2) + self.address + 96)) = args4.bits;
            return arg;
        }
        case 8:
            self->word04 = self->step;
            self->step = fptosi(asFloat(self->args[0]));
            self->motionStart = fptosi(asFloat(self->args[1]));
            self->motionEnd = fptosi(asFloat(self->args[2]));
            self->motionSpeed = self->args[3];
            self->motionReading = 1;
            return arg;
        case 9:
            self->seKind = fptosi(asFloat(self->args[0]));
            self->seArg = fptosi(asFloat(self->args[1]));
            self->sePlay = fptosi(asFloat(self->args[2]));
            self->seStop = 1;
            return arg;
        case 10:
            self->seKind = fptosi(asFloat(self->args[0]));
            self->seArg = fptosi(asFloat(self->args[1]));
            self->sePlay = fptosi(asFloat(self->args[2]));
            self->fadeArg = fptosi(asFloat(self->args[3]));
            return arg;
        case 11:
            self->seKind = fptosi(asFloat(self->args[0]));
            self->fadeArg = fptosi(asFloat(self->args[1]));
            self->musicFadeOut = fptosi(asFloat(self->args[2]));
            return arg;
        case 12:
            if (0.0f == asFloat(self->args[0]))
                self->fadeRequest = 1;
            else
                self->fadeRequest = 3;
            self->fadeTime = self->args[1];
            return arg;
        case 13:
            if (0.0f == asFloat(self->args[0]))
                self->fadeRequest = 2;
            else
                self->fadeRequest = 4;
            self->fadeTime = self->args[1];
            return arg;
        case 14:
            self->message = fptosi(asFloat(self->args[0]));
            self->messageTime = self->args[1];
            self->messageX = fptosi(asFloat(self->args[2]));
            self->messageY = fptosi(asFloat(self->args[3]));
            self->word4FC = -1;
            self->pointerX = fptosi(asFloat(self->args[4]));
            self->pointerY = fptosi(asFloat(self->args[5]));
            return arg;
        case 15:
            self->messageAutoFrames = fptosi(asFloat(self->args[0]));
            return arg;
        case 16:
            self->message = 0;
            return arg;
        case 17:
        {
            int fptosi23 = fptosi(asFloat(self->args[0]));
            int fptosi24 = fptosi(asFloat(self->args[1]));
            Member(CScriptActor, loadPack, uint32_t((((((fptosi24 << 1) + fptosi24) << 2) + fptosi24) << 2) + self.address + 88)) = fptosi23;
            int fptosi25 = fptosi(asFloat(self->args[1]));
            Member(CScriptActor, loadState, uint32_t((((((fptosi25 << 1) + fptosi25) << 2) + fptosi25) << 2) + self.address + 92)) = 0;
            return arg;
        }
        case 18:
            self->cue = int8_t(fptosi(asFloat(self->args[0])));
            return arg;
        case 19:
            self->clearIndex++;
            if (int(self->clearIndex) >= 3)
                self->clearIndex = 0;
            self->bombPos[int(self->clearIndex)].x = self->args[0];
            self->bombPos[int(self->clearIndex)].y = self->args[1];
            self->bombPos[int(self->clearIndex)].z = self->args[2];
            self->bombArg[int(self->clearIndex)] = self->args[3];
            self->clearPending = 1;
            return arg;
        case 20:
            self->beamPoint++;
            if (int(self->beamPoint) >= 3)
                self->beamPoint = 0;
            if (-1.0f == asFloat(self->args[0]))
                self->byte565 = 1;
            else
            {
                self->byte565 = 0;
                self->beamBody[int(self->beamPoint)].x = self->args[0];
                self->beamBody[int(self->beamPoint)].y = self->args[1];
                self->beamBody[int(self->beamPoint)].z = self->args[2];
                self->beamTarget[int(self->beamPoint)].x = self->args[3];
                self->beamTarget[int(self->beamPoint)].y = self->args[4];
                self->beamTarget[int(self->beamPoint)].z = self->args[5];
            }
            self->beamOn = 1;
            return arg;
        case 21:
            self->dataLoad = fptosi(asFloat(self->args[0]));
            return arg;
        case 22:
            self->act = fptosi(asFloat(self->args[0]));
            self->initAct = fptosi(asFloat(self->args[0]));
            return arg;
        case 23:
            self->halted = 1;
            return arg;
        case 24:
            self->waiting = fptosi(1.0f + asFloat(self->args[0]));
            return arg;
        default:
            self->waitTime = (asFloat(self->args[0]) - 1.0f).bits;
            return arg;
        }
    }

    // CScript::CheckArg(char *, int, CSCRIPT_COMMAND *): it calls CScript::SkipSpace, memcmp, atof, dptofp.
    DC_OVERLAY_FUNCTION(title, 0x1dacc50, "CheckArg__7CScriptFPciP15CSCRIPT_COMMAND", int, CScript_CheckArg, (int self, int a1, int a2, Pointer<ScriptCommand> a3))
    {
        int skipSpace2 = a2;
        int i = 0;
        int n6;
        int n7;
        int n11;
        int n12;
        for (;;)
        {
            if (i >= int(a3->argCount))
                return skipSpace2;
            loopTurned();
            int n = i << 2;
            int n2 = *Pointer<uint32_t>(n + a3.address + 12);
            if (n2 != 2)
            {
                if (n2 == 1)
                {
                    if (int8_t(*Pointer<uint8_t>(a1 + skipSpace2)) != 44)
                        return -1;
                    int skipSpace3 = CScript_SkipSpace(self, a1, skipSpace2 + 1);
                    int i2 = skipSpace3;
                    int n3 = a1 + skipSpace3;
                    if (!memcmp(n3, 0x1ddbf28, 2))
                    {
                        Pointer<CScript>(n + self)->args[0] = Float(1.0f).bits;
                        i2 += 2;
                    }
                    else if (!memcmp(n3, 0x1ddbf30, 3))
                    {
                        Pointer<CScript>(n + self)->args[0] = 0;
                        i2 += 3;
                    }
                    else
                    {
                        int n4 = 0;
                        int n5 = int8_t(*Pointer<uint8_t>(n3));
                        if (n5 == 45)
                            n4 = 1;
                        if (n5 >= 48 && n5 < 58)
                            n4 = 1;
                        if (!n4)
                            return -1;
                        Pointer<CScript>(n + self)->args[0] = dptofp(atof(n3)).bits;
                        int i3;
                        for (i3 = 0; turn(i3 < 32); i3++)
                        {
                            n6 = 0;
                            if (int8_t(*Pointer<uint8_t>(a1 + i2)) == 45)
                            {
                                i2++;
                                n6 = 1;
                            }
                            n7 = int8_t(*Pointer<uint8_t>(a1 + i2));
                            if (n7 >= 48 && n7 < 58)
                            {
                                i2++;
                                n6 = 1;
                            }
                            if (int8_t(*Pointer<uint8_t>(a1 + i2)) == 46)
                            {
                                i2++;
                                n6 = 1;
                            }
                            if (!n6)
                                break;
                        }
                        if (i3 == 32)
                            return -1;
                    }
                    skipSpace2 = CScript_SkipSpace(self, a1, i2);
                }
            }
            else
            {
                int n8 = a1 + skipSpace2;
                if (!memcmp(n8, 0x1ddbf28, 2))
                {
                    Pointer<CScript>(n + self)->args[0] = Float(1.0f).bits;
                    skipSpace2 += 2;
                }
                else if (!memcmp(n8, 0x1ddbf30, 3))
                {
                    Pointer<CScript>(n + self)->args[0] = 0;
                    skipSpace2 += 3;
                }
                else
                {
                    int n9 = 0;
                    int n10 = int8_t(*Pointer<uint8_t>(n8));
                    if (n10 == 45)
                        n9 = 1;
                    if (n10 >= 48 && n10 < 58)
                        n9 = 1;
                    if (!n9)
                        return -1;
                    Pointer<CScript>(n + self)->args[0] = dptofp(atof(n8)).bits;
                    int i4;
                    for (i4 = 0; turn(i4 < 32); i4++)
                    {
                        n11 = 0;
                        if (int8_t(*Pointer<uint8_t>(a1 + skipSpace2)) == 45)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        n12 = int8_t(*Pointer<uint8_t>(a1 + skipSpace2));
                        if (n12 >= 48 && n12 < 58)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        if (int8_t(*Pointer<uint8_t>(a1 + skipSpace2)) == 46)
                        {
                            skipSpace2++;
                            n11 = 1;
                        }
                        if (!n11)
                            break;
                    }
                    if (i4 == 32)
                        return -1;
                }
                skipSpace2 = CScript_SkipSpace(self, a1, skipSpace2);
            }
            i++;
        }
    }

    // CScript::SkipSpace(char *, int): it calls memcmp.
    DC_OVERLAY_FUNCTION(title, 0x1dad090, "SkipSpace__7CScriptFPci", int, CScript_SkipSpace, (Pointer<CScript> self, int a1, int a2))
    {
        int i = a2;
        int n3;
        for (;;)
        {
            int scriptSize = self->scriptSize;
            if (i >= scriptSize)
                return scriptSize;
            loopTurned();
            int n = 1;
            if (!memcmp(a1 + i, 0x1ddbf38, 2))
            {
                i++;
                n = 0;
            }
            int n2 = int8_t(*Pointer<uint8_t>(a1 + i));
            if (n2 == 32)
                n = 0;
            if (n2 == 9)
                n = 0;
            if (n2 == 10)
            {
                i++;
                n = 0;
            }
            if (int8_t(*Pointer<uint8_t>(a1 + i)) == 13)
            {
                i++;
                n = 0;
            }
            if (!memcmp(a1 + i, 0x1ddbf40, 2))
            {
                for (;;)
                {
                    n3 = int8_t(*Pointer<uint8_t>(a1 + i));
                    if (n3 == 10 || n3 == 13)
                        break;
                    loopTurned();
                    i++;
                }
                i++;
                n = 0;
            }
            if (n)
                return i;
            i++;
        }
    }

    // CDispFade::FadeOutStart(float, int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad1e0, "FadeOutStart__9CDispFadeFfi", void, CDispFade_FadeOutStart, (Pointer<CDispFade> self, Float a1, int a2))
    {
        self->speed = a1.bits;
        self->mode = 1;
        self->white = a2;
    }

    // CDispFade::FadeInStart(float, int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad200, "FadeInStart__9CDispFadeFfi", void, CDispFade_FadeInStart, (Pointer<CDispFade> self, Float a1, int a2))
    {
        self->speed = a1.bits;
        self->mode = 2;
        self->white = a2;
    }

    // CDispFade::FadeInit(float): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad220, "FadeInit__9CDispFadeFf", void, CDispFade_FadeInit, (Pointer<CDispFade> self, Float a1))
    {
        self->rate = a1.bits;
        self->mode = -1;
        self->white = 0;
    }

    // CDispFade::GetRate(): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dad240, "GetRate__9CDispFadeFv", Float, CDispFade_GetRate, (Pointer<CDispFade> self))
    {
        return asFloat(self->rate);
    }

    // CDispFade::FadeOut(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_OVERLAY_FUNCTION(title, 0x1dad250, "FadeOut__9CDispFadeFP13sceVif1Packet", int, CDispFade_FadeOut, (Pointer<CDispFade> self, int a1))
    {
        Frame<0x60> frame;
        if (self->mode != 1)
            return 1;
        if (0.0f == asFloat(self->rate) && 0.0f == asFloat(self->speed))
            return 1;
        Float f = asFloat(self->rate) + asFloat(self->speed);
        self->rate = f.bits;
        if (f > 128.0f)
            self->rate = Float(128.0f).bits;
        for (int i = 0; turn(i < 640); i += 64)
        {
            if (self->white)
            {
                for (int i2 = 0; turn(i2 < 224); i2 += 32)
                {
                    Pointer<IntRect>(frame + 0x40)->x = i << 4;
                    Member(IntRect, y, frame + 0x44) = i2 << 4;
                    Member(IntRect, w, frame + 0x48) = 1024;
                    Member(IntRect, h, frame + 0x4c) = 512;
                    MGFillBox(frame + 0x40, 255, 255, 255, fptoui(asFloat(self->rate)));
                }
            }
            else
            {
                for (int i3 = 0; turn(i3 < 224); i3 += 32)
                {
                    Pointer<IntRect>(frame + 0x50)->x = i << 4;
                    Member(IntRect, y, frame + 0x54) = i3 << 4;
                    Member(IntRect, w, frame + 0x58) = 1024;
                    Member(IntRect, h, frame + 0x5c) = 512;
                    MGFillBox(frame + 0x50, 0, 0, 0, fptoui(asFloat(self->rate)));
                }
            }
        }
        if (asFloat(self->rate) >= 128.0f)
        {
            self->rate = Float(128.0f).bits;
            self->speed = 0;
        }
        return 0x43000000;
    }

    // CDispFade::FadeIn(sceVif1Packet *): it calls fptoui, MGFillBox.
    DC_OVERLAY_FUNCTION(title, 0x1dad430, "FadeIn__9CDispFadeFP13sceVif1Packet", int, CDispFade_FadeIn, (Pointer<CDispFade> self, int a1))
    {
        Frame<0x60> frame;
        if (self->mode != 2)
            return 2;
        if (0.0f == asFloat(self->rate) && 0.0f == asFloat(self->speed))
            return 2;
        Float f = asFloat(self->rate) - asFloat(self->speed);
        self->rate = f.bits;
        if (f < 0.0f)
            self->rate = 0;
        int i = 0;
        int n;
        for (;;)
        {
            n = i < 640;
            if (!n)
                break;
            loopTurned();
            if (self->white)
            {
                for (int i2 = 0; turn(i2 < 224); i2 += 32)
                {
                    Pointer<IntRect>(frame + 0x40)->x = i << 4;
                    Member(IntRect, y, frame + 0x44) = i2 << 4;
                    Member(IntRect, w, frame + 0x48) = 1024;
                    Member(IntRect, h, frame + 0x4c) = 512;
                    MGFillBox(frame + 0x40, 255, 255, 255, fptoui(asFloat(self->rate)));
                }
            }
            else
            {
                for (int i3 = 0; turn(i3 < 224); i3 += 32)
                {
                    Pointer<IntRect>(frame + 0x50)->x = i << 4;
                    Member(IntRect, y, frame + 0x54) = i3 << 4;
                    Member(IntRect, w, frame + 0x58) = 1024;
                    Member(IntRect, h, frame + 0x5c) = 512;
                    MGFillBox(frame + 0x50, 0, 0, 0, fptoui(asFloat(self->rate)));
                }
            }
            i += 64;
        }
        if (asFloat(self->rate) <= 0.0f)
        {
            self->rate = 0;
            self->speed = 0;
            n = -1;
            self->mode = -1;
        }
        return n;
    }

    // CBombEffect::Draw(CCamera *, int): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, sceVu0Normalize,
    // MGRotTransPers3DSprite, CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_OVERLAY_FUNCTION(title, 0x1dad610, "Draw__11CBombEffectFP7CCamerai", int, CBombEffect_Draw, (int self, int a1, int a2))
    {
        Frame<0x140> frame;
        CCamera_GetPos(a1, frame + 0xa0);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0x130);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0x130)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0x130)->blend = (Pointer<GsAlphaFields>(frame + 0x130)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0x130)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0x130)->blend = (Pointer<GsAlphaFields>(frame + 0x130)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x138);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x13c) = (Member(GsZbufFields, mask, frame + 0x13c) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                MGSetGsALPHA(0);
                return MGSetGsZBUF(0);
            }
            loopTurned();
            int n = i << 2;
            Pointer<CBombEffect> bombEffect(n + self);
            if (bombEffect->active[0] == 1 && int(bombEffect->timer[0]) >= 0)
            {
                Pointer<FVector> fVector(self + (i << 4));
                Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xa0)->x) - asFloat(fVector->x)).bits;
                int n2 = frame + 0xb4;
                Member(FVector, y, uint32_t(n2)) = 0;
                int n3 = frame + 0xb8;
                Member(FVector, z, uint32_t(n3)) = (asFloat(Member(FVector, z, frame + 0xa8)) - asFloat(fVector->z)).bits;
                int n4 = frame + 0xb0;
                sceVu0Normalize(n4, n4);
                Pointer<CBombEffect> bombEffect2(n + self);
                Float f = 7.0f * Float(i);
                Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) * (f + Float(int(bombEffect2->phase[0])))).bits;
                Member(FVector, z, uint32_t(n3)) = (asFloat(Member(FVector, z, uint32_t(n3))) * (f + Float(int(bombEffect2->phase[0])))).bits;
                Pointer<FVector>(frame + 0xc0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + asFloat(fVector->x)).bits;
                Member(FVector, y, frame + 0xc4) = (asFloat(Member(FVector, y, uint32_t(n2))) + asFloat(fVector->y)).bits;
                Member(FVector, z, frame + 0xc8) = (asFloat(Member(FVector, z, uint32_t(n3))) + asFloat(fVector->z)).bits;
                Member(FVector, w, frame + 0xcc) = Float(1.0f).bits;
                Float size = asFloat(bombEffect2->size[0]);
                if (MGRotTransPers3DSprite(frame + 0xd0, frame + 0xe0, frame + 0xc0, size, size / 2.0f, 0) == 1)
                {
                    Pointer<IntVector>(frame + 0xf0)->x = Pointer<IntVector>(frame + 0xe0)->x;
                    Member(IntVector, y, frame + 0xf4) = Member(IntVector, y, frame + 0xd4);
                    Member(IntVector, z, frame + 0xf8) = Member(IntVector, z, frame + 0xd8);
                    Member(IntVector4, w, frame + 0xfc) = Member(IntVector4, w, frame + 0xdc);
                    Pointer<IntVector>(frame + 0x100)->x = Pointer<IntVector>(frame + 0xd0)->x;
                    Member(IntVector, y, frame + 0x104) = Member(IntVector, y, frame + 0xe4);
                    Member(IntVector, z, frame + 0x108) = Member(IntVector, z, frame + 0xe8);
                    Member(IntVector4, w, frame + 0x10c) = Member(IntVector4, w, frame + 0xec);
                    if (i < 5)
                    {
                        if (!a2)
                        {
                            Pointer<IntRect>(frame + 0x110)->x = 0;
                            Member(IntRect, y, frame + 0x114) = 0;
                            Member(IntRect, w, frame + 0x118) = 128;
                            Member(IntRect, h, frame + 0x11c) = 128;
                            int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x1ddbf48, -1);
                            set3DSprite2(0, texture2, frame + 0x110, frame + 0xd0, frame + 0xf0, frame + 0x100, frame + 0xe0, fptoui(asFloat(Pointer<CBombEffect>(n + self)->alpha[0])));
                        }
                    }
                    else
                    {
                        Pointer<IntRect>(frame + 0x120)->x = 0;
                        Member(IntRect, y, frame + 0x124) = 0;
                        Member(IntRect, w, frame + 0x128) = 128;
                        Member(IntRect, h, frame + 0x12c) = 128;
                        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x1ddbf50, -1);
                        set3DSprite2(0, texture22, frame + 0x120, frame + 0xd0, frame + 0xf0, frame + 0x100, frame + 0xe0, fptoui(asFloat(Pointer<CBombEffect>(n + self)->alpha[0])));
                    }
                }
            }
            i++;
        }
    }

    // CMajinBeem::Draw(CCamera *): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers3DSprite,
    // CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_OVERLAY_FUNCTION(title, 0x1dadd50, "Draw__10CMajinBeemFP7CCamera", int, CMajinBeem_Draw, (Pointer<CMajinBeem> self, int a1))
    {
        Frame<0xd0> frame;
        CCamera_GetPos(a1, frame + 0x50);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0xc0);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0xc0)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0xc0)->blend = (Pointer<GsAlphaFields>(frame + 0xc0)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0xc0)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0xc0)->blend = (Pointer<GsAlphaFields>(frame + 0xc0)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0xc8);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xcc) = (Member(GsZbufFields, mask, frame + 0xcc) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int i = 0;
        for (;;)
        {
            if (i >= 59)
            {
                MGSetGsALPHA(0);
                return MGSetGsZBUF(0);
            }
            loopTurned();
            if (self->active == 1)
            {
                int n = i << 2;
                Pointer<CMajinBeem> majinBeem(n + self.address);
                if (int(majinBeem->ages[0]) >= 0)
                {
                    Pointer<FVector> fVector(self.address + (i << 4));
                    Pointer<FVector>(frame + 0x60)->x = fVector->x;
                    Member(FVector, y, frame + 0x64) = fVector->y;
                    Member(FVector, z, frame + 0x68) = fVector->z;
                    Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
                    Float sizes = asFloat(majinBeem->sizes[0]);
                    if (MGRotTransPers3DSprite(frame + 0x70, frame + 0x80, frame + 0x60, sizes, sizes / 2.0f, 0) == 1)
                    {
                        Pointer<IntVector>(frame + 0x90)->x = Pointer<IntVector>(frame + 0x80)->x;
                        Member(IntVector, y, frame + 0x94) = Member(IntVector, y, frame + 0x74);
                        Member(IntVector, z, frame + 0x98) = Member(IntVector, z, frame + 0x78);
                        Member(IntVector4, w, frame + 0x9c) = Member(IntVector4, w, frame + 0x7c);
                        Pointer<IntVector>(frame + 0xa0)->x = Pointer<IntVector>(frame + 0x70)->x;
                        Member(IntVector, y, frame + 0xa4) = Member(IntVector, y, frame + 0x84);
                        Member(IntVector, z, frame + 0xa8) = Member(IntVector, z, frame + 0x88);
                        Member(IntVector4, w, frame + 0xac) = Member(IntVector4, w, frame + 0x8c);
                        Pointer<IntRect>(frame + 0xb0)->x = 0;
                        Member(IntRect, y, frame + 0xb4) = 0;
                        Member(IntRect, w, frame + 0xb8) = 128;
                        Member(IntRect, h, frame + 0xbc) = 128;
                        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x1ddbf60, -1);
                        set3DSprite2(0, texture2, frame + 0xb0, frame + 0x70, frame + 0x90, frame + 0xa0, frame + 0x80, fptoui(asFloat(Pointer<CMajinBeem>(n + self.address)->alphas[0])));
                    }
                }
            }
            i++;
        }
    }

    // CMajinBeem::Step(): it calls atan2f, sceVu0CopyVector, fptodp, cos, dpmul, dptofp, sin.
    DC_OVERLAY_FUNCTION(title, 0x1dae340, "Step__10CMajinBeemFv", void, CMajinBeem_Step, (Pointer<CMajinBeem> self))
    {
        int phase = self->phase;
        if (phase != 1)
        {
            if (phase)
                return;
            self->angleY = atan2f(asFloat(self->targetX) - asFloat(self->points[0].x), asFloat(self->targetY) - asFloat(self->points[0].y)).bits;
            self->angleXZ = atan2f(asFloat(self->targetX) - asFloat(self->points[0].x), asFloat(self->targetZ) - asFloat(self->points[0].z)).bits;
            self->phase++;
            return;
        }
        Pointer<CMajinBeem> majinBeem;
        for (int i = 0; turn(i < 3); i++)
        {
            for (int i2 = 0; turn(i2 < 58); i2++)
            {
                sceVu0CopyVector(self.address + ((58 - i2) << 4), self.address + ((57 - i2) << 4));
                majinBeem = Pointer<CMajinBeem>((i2 << 2) + self.address);
                majinBeem->ages[0]++;
            }
            uint64_t cos2 = cos(fptodp(asFloat(self->angleY)));
            Float dptofp2 = dptofp(dpmul(fptodp(asFloat(self->speed) / 3.0f), cos2));
            self->points[0].y = (asFloat(self->points[0].y) + dptofp2).bits;
            uint64_t sin2 = sin(fptodp(asFloat(self->angleXZ)));
            Float dptofp3 = dptofp(dpmul(fptodp(asFloat(self->speed) / 3.0f), sin2));
            self->points[0].x = (asFloat(self->points[0].x) + dptofp3).bits;
            uint64_t cos3 = cos(fptodp(asFloat(self->angleXZ)));
            Float dptofp4 = dptofp(dpmul(fptodp(asFloat(self->speed) / 3.0f), cos3));
            self->points[0].z = (asFloat(self->points[0].z) + dptofp4).bits;
        }
        if (int(self->ages[58]) < 200)
            return;
        self->active = 0;
    }

    // CSeireiKing::Step(): it calls sceVu0CopyVector.
    DC_OVERLAY_FUNCTION(title, 0x1daf130, "Step__11CSeireiKingFv", void, CSeireiKing_Step, (int self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 18)
                return;
            loopTurned();
            sceVu0CopyVector(self + ((18 - i) << 4), self + ((17 - i) << 4));
            Pointer<CSeireiKing> seireiKing2((i << 2) + self);
            seireiKing2->ages[0]++;
            i++;
        }
    }

    // SceneChange(): it calls OpB_LoadDataBG, OpB_LoadDataBG2, OpC_LoadDataBG, OpC_LoadDataBG2, OpC_LoadDataBG3,
    // OpC_LoadDataBG4, OpC_LoadDataBG5, OpD_LoadDataBG and others.
    DC_OVERLAY_ROUTINE(title, 0x1dafaa0, "SceneChange__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dafb60: goto L1dafb60;
        case 0x1dafad8: goto L1dafad8;
        case 0x1dafae8: goto L1dafae8;
        case 0x1dafaf8: goto L1dafaf8;
        case 0x1dafb08: goto L1dafb08;
        case 0x1dafb18: goto L1dafb18;
        case 0x1dafb28: goto L1dafb28;
        case 0x1dafb38: goto L1dafb38;
        case 0x1dafb48: goto L1dafb48;
        case 0x1dafb58: goto L1dafb58;
        case 0x1dafae0: goto L1dafae0;
        case 0x1dafaf0: goto L1dafaf0;
        case 0x1dafb00: goto L1dafb00;
        case 0x1dafb10: goto L1dafb10;
        case 0x1dafb20: goto L1dafb20;
        case 0x1dafb30: goto L1dafb30;
        case 0x1dafb40: goto L1dafb40;
        case 0x1dafb50: goto L1dafb50;
        case 0x1dafc40: goto L1dafc40;
        case 0x1dafb90: goto L1dafb90;
        case 0x1dafba8: goto L1dafba8;
        case 0x1dafbb8: goto L1dafbb8;
        case 0x1dafbd0: goto L1dafbd0;
        case 0x1dafbe0: goto L1dafbe0;
        case 0x1dafbf8: goto L1dafbf8;
        case 0x1dafc08: goto L1dafc08;
        case 0x1dafc18: goto L1dafc18;
        case 0x1dafc30: goto L1dafc30;
        case 0x1dafb98: goto L1dafb98;
        case 0x1dafba0: goto L1dafba0;
        case 0x1dafbb0: goto L1dafbb0;
        case 0x1dafbc0: goto L1dafbc0;
        case 0x1dafbc8: goto L1dafbc8;
        case 0x1dafbd8: goto L1dafbd8;
        case 0x1dafbe8: goto L1dafbe8;
        case 0x1dafbf0: goto L1dafbf0;
        case 0x1dafc00: goto L1dafc00;
        case 0x1dafc10: goto L1dafc10;
        case 0x1dafc20: goto L1dafc20;
        case 0x1dafc28: goto L1dafc28;
        case 0x1dafc38: goto L1dafc38;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(opScript(call.ram).dataLoad);
        r[1].ud[0] = r[5].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1ddd770;
            r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dafb60: goto L1dafb60;
                case 0x1dafad8: goto L1dafad8;
                case 0x1dafae8: goto L1dafae8;
                case 0x1dafaf8: goto L1dafaf8;
                case 0x1dafb08: goto L1dafb08;
                case 0x1dafb18: goto L1dafb18;
                case 0x1dafb28: goto L1dafb28;
                case 0x1dafb38: goto L1dafb38;
                case 0x1dafb48: goto L1dafb48;
                case 0x1dafb58: goto L1dafb58;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dafad8:
            if (call.callGuest(8, 0x1db93d0, 0x1dafae0)) // OpB_LoadDataBG
                return;
        L1dafae0:
            goto L1dafb60;
        L1dafae8:
            if (call.callGuest(8, 0x1db9420, 0x1dafaf0)) // OpB_LoadDataBG2
                return;
        L1dafaf0:
            goto L1dafb60;
        L1dafaf8:
            if (call.callGuest(8, 0x1dbbea0, 0x1dafb00)) // OpC_LoadDataBG
                return;
        L1dafb00:
            goto L1dafb60;
        L1dafb08:
            if (call.callGuest(8, 0x1dbbef0, 0x1dafb10)) // OpC_LoadDataBG2
                return;
        L1dafb10:
            goto L1dafb60;
        L1dafb18:
            if (call.callGuest(8, 0x1dbbf40, 0x1dafb20)) // OpC_LoadDataBG3
                return;
        L1dafb20:
            goto L1dafb60;
        L1dafb28:
            if (call.callGuest(8, 0x1dbbf90, 0x1dafb30)) // OpC_LoadDataBG4
                return;
        L1dafb30:
            goto L1dafb60;
        L1dafb38:
            if (call.callGuest(8, 0x1dbbfe0, 0x1dafb40)) // OpC_LoadDataBG5
                return;
        L1dafb40:
            goto L1dafb60;
        L1dafb48:
            if (call.callGuest(8, 0x1dc40b0, 0x1dafb50)) // OpD_LoadDataBG
                return;
        L1dafb50:
            goto L1dafb60;
        L1dafb58:
            if (call.callGuest(8, 0x1dc4100, 0x1dafb60)) // OpD_LoadDataBG2
                return;
        }
    L1dafb60:
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(opScript(call.ram).initAct);
        r[1].ud[0] = r[5].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x1de0000;
            r[4].ud[0] = 0x1ddd740;
            r[3].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[4].uw[0]));
            {
                const uint32_t target = r[3].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x1dafc40: goto L1dafc40;
                case 0x1dafb90: goto L1dafb90;
                case 0x1dafba8: goto L1dafba8;
                case 0x1dafbb8: goto L1dafbb8;
                case 0x1dafbd0: goto L1dafbd0;
                case 0x1dafbe0: goto L1dafbe0;
                case 0x1dafbf8: goto L1dafbf8;
                case 0x1dafc08: goto L1dafc08;
                case 0x1dafc18: goto L1dafc18;
                case 0x1dafc30: goto L1dafc30;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L1dafb90:
            if (call.callGuest(8, 0x1dafed0, 0x1dafb98)) // SoundStop
                return;
        L1dafb98:
            if (call.callGuest(8, 0x1db9470, 0x1dafba0)) // OpB_InitProcess
                return;
        L1dafba0:
            goto L1dafc40;
        L1dafba8:
            if (call.callGuest(8, 0x1dba1c0, 0x1dafbb0)) // OpB_InitProcess2
                return;
        L1dafbb0:
            goto L1dafc40;
        L1dafbb8:
            if (call.callGuest(8, 0x1dafed0, 0x1dafbc0)) // SoundStop
                return;
        L1dafbc0:
            if (call.callGuest(8, 0x1dbc030, 0x1dafbc8)) // OpC_InitProcess
                return;
        L1dafbc8:
            goto L1dafc40;
        L1dafbd0:
            if (call.callGuest(8, 0x1dbcdd0, 0x1dafbd8)) // OpC_InitProcess2
                return;
        L1dafbd8:
            goto L1dafc40;
        L1dafbe0:
            if (call.callGuest(8, 0x1dafed0, 0x1dafbe8)) // SoundStop
                return;
        L1dafbe8:
            if (call.callGuest(8, 0x1dbd2e0, 0x1dafbf0)) // OpC_InitProcess3
                return;
        L1dafbf0:
            goto L1dafc40;
        L1dafbf8:
            if (call.callGuest(8, 0x1dbda20, 0x1dafc00)) // OpC_InitProcess4
                return;
        L1dafc00:
            goto L1dafc40;
        L1dafc08:
            if (call.callGuest(8, 0x1dbdcf0, 0x1dafc10)) // OpC_InitProcess5
                return;
        L1dafc10:
            goto L1dafc40;
        L1dafc18:
            if (call.callGuest(8, 0x1dafed0, 0x1dafc20)) // SoundStop
                return;
        L1dafc20:
            if (call.callGuest(8, 0x1dc4180, 0x1dafc28)) // OpD_InitProcess
                return;
        L1dafc28:
            goto L1dafc40;
        L1dafc30:
            if (call.callGuest(8, 0x1dafed0, 0x1dafc38)) // SoundStop
                return;
        L1dafc38:
            if (call.callGuest(8, 0x1dc48e0, 0x1dafc40)) // OpD_InitProcess2
                return;
        }
    L1dafc40:
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dafaa0, 0x1dafb60, 0x1dafad8, 0x1dafae8, 0x1dafaf8, 0x1dafb08, 0x1dafb18, 0x1dafb28,
                              0x1dafb38, 0x1dafb48, 0x1dafb58, 0x1dafae0, 0x1dafaf0, 0x1dafb00, 0x1dafb10, 0x1dafb20,
                              0x1dafb30, 0x1dafb40, 0x1dafb50, 0x1dafc40, 0x1dafb90, 0x1dafba8, 0x1dafbb8, 0x1dafbd0,
                              0x1dafbe0, 0x1dafbf8, 0x1dafc08, 0x1dafc18, 0x1dafc30, 0x1dafb98, 0x1dafba0, 0x1dafbb0,
                              0x1dafbc0, 0x1dafbc8, 0x1dafbd8, 0x1dafbe8, 0x1dafbf0, 0x1dafc00, 0x1dafc10, 0x1dafc20,
                              0x1dafc28, 0x1dafc38);
    DC_OVERLAY_WAITS(title, 0x1dafaa0);

    // SoundProcess(): it calls OpPlayVolSE, CSound::SE_Stop, CSound::Fade, OpA_SoundProcess, OpB_SoundProcess,
    // OpC_SoundProcess, OpD_SoundProcess.
    DC_OVERLAY_FUNCTION(title, 0x1db0450, "SoundProcess__Fv", void, SoundProcess, ())
    {
        if (!opScript().seStop)
        {
            int sePlay = opScript().sePlay;
            if (sePlay)
            {
                int seKind = opScript().seKind;
                if (seKind != 1)
                {
                    if (!seKind)
                        OpPlayVolSE(14, opScript().seArg, sePlay, 1.0f);
                }
                else
                    OpPlayVolSE(12, opScript().seArg, sePlay, 1.0f);
                opScript().sePlay = 0;
            }
        }
        else
        {
            int seKind2 = opScript().seKind;
            if (seKind2 != 1)
            {
                if (!seKind2)
                    CSound_SE_Stop(0x2a252c, 14, opScript().seArg, opScript().sePlay, 0);
            }
            else
                CSound_SE_Stop(0x2a252c, 12, opScript().seArg, opScript().sePlay, 0);
            opScript().seStop = 0;
        }
        int musicFadeOut = opScript().musicFadeOut;
        if (musicFadeOut)
        {
            if (opScript().seKind == 0xffffffff)
            {
                CSound_Fade(0x2a252c, 0, Float(musicFadeOut) / 2.0f, opScript().fadeArg);
                CSound_Fade(0x2a252c, 1, Float(int(opScript().musicFadeOut)), opScript().fadeArg);
                CSound_Fade(0x2a252c, 2, Float(int(opScript().musicFadeOut)), opScript().fadeArg);
                CSound_Fade(0x2a252c, 15, Float(int(opScript().musicFadeOut)), opScript().fadeArg);
                CSound_Fade(0x2a252c, 14, Float(int(opScript().musicFadeOut)), opScript().fadeArg);
                CSound_Fade(0x2a252c, 13, Float(int(opScript().musicFadeOut)), opScript().fadeArg);
                CSound_Fade(0x2a252c, 12, Float(int(opScript().musicFadeOut)), opScript().fadeArg);
            }
            opScript().musicFadeOut = 0;
        }
        int act = opScript().act;
        if (uint32_t(act) >= 10)
            return;
        jumpTable();
        switch (act)
        {
        case 0:
            OpA_SoundProcess();
            return;
        case 1:
            OpB_SoundProcess();
            return;
        case 2:
            OpB_SoundProcess();
            return;
        case 3:
            OpC_SoundProcess();
            return;
        case 4:
            OpC_SoundProcess();
            return;
        case 5:
            OpC_SoundProcess();
            return;
        case 6:
            OpC_SoundProcess();
            return;
        case 7:
            OpC_SoundProcess();
            return;
        case 8:
            OpD_SoundProcess();
            return;
        default:
            OpD_SoundProcess();
            return;
        }
    }

    // OpPlayVolPanSE(float *, float, float, int, int, int): it calls SndGetVolPan, fptosi, CSound::GetSeNo,
    // CSound::GetSeInfTbl, CSound::SE_Play.
    DC_OVERLAY_FUNCTION(title, 0x1db0f40, "OpPlayVolPanSE__FPfffiii", int, OpPlayVolPanSE, (int a0, Float a1, Float a2, int a3, int a4, int a5))
    {
        Frame<0x70> frame;
        SndGetVolPan(frame + 0x68, frame + 0x6c, a0, a1, a2);
        if (asFloat(Member(OpPlayVolPanSEFrame, pan, frame + 0x6c)) < -1.0f)
            Member(OpPlayVolPanSEFrame, pan, frame + 0x6c) = Float(-1.0f).bits;
        if (asFloat(Member(OpPlayVolPanSEFrame, pan, frame + 0x6c)) > 1.0f)
            Member(OpPlayVolPanSEFrame, pan, frame + 0x6c) = Float(1.0f).bits;
        int n = fptosi(63.0f * asFloat(Member(OpPlayVolPanSEFrame, pan, frame + 0x6c))) + 64;
        int seNo = CSound_GetSeNo(0x2a252c, a4, a5);
        int seInfTbl2 = CSound_GetSeInfTbl(0x2a252c);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>((seNo << 2) + seInfTbl2 + 2))) * asFloat(Member(OpPlayVolPanSEFrame, volume, frame + 0x68)));
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        return CSound_SE_Play4(0x2a252c, a3, a4, a5, n, 127, fptosi2, 0);
    }

    // OpGetVolSQ(int): it calls CSound::GetMidiState.
    DC_OVERLAY_FUNCTION(title, 0x1db12f0, "OpGetVolSQ__Fi", void, OpGetVolSQ, (int a0))
    {
        if (a0 == 1)
        {
            CSound_GetMidiState(0x2a252c);
            return;
        }
        if (a0)
            return;
        CSound_GetMidiState(0x2a252c);
    }

    // skipSpace(char *, int): it calls memcmp.
    DC_OVERLAY_FUNCTION(title, 0x1db4830, "skipSpace__FPci", int, skipSpace_title, (int a0, int a1))
    {
        int i = a1;
        for (;;)
        {
            int n = *Pointer<uint32_t>(0x2a3094);
            if (i >= n)
                return n;
            loopTurned();
            int n2 = 0;
            if (!memcmp(a0 + i, 0x1ddd9f0, 2))
            {
                i++;
                n2 = 1;
            }
            int n3 = int8_t(*Pointer<uint8_t>(a0 + i));
            if (n3 == 32)
                n2 = 1;
            if (n3 == 9)
                n2 = 1;
            if (!n3)
            {
                i++;
                n2 = 1;
            }
            if (!memcmp(a0 + i, 0x1ddd9f8, 2))
            {
                while (turn(*Pointer<uint8_t>(a0 + i)))
                    i++;
                i++;
                n2 = 1;
            }
            if (!n2)
                return i;
            i++;
        }
    }

    // InitDancerPos(): it calls CCharacter::SetPosition, CCharacter::SetRotation.
    DC_OVERLAY_FUNCTION(title, 0x1db58a0, "InitDancerPos__Fv", int, InitDancerPos, ())
    {
        Frame<0x240> frame;
        int i = 0x1dd6410;
        int i2 = frame + 0x10;
        int i3 = 35;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 35)
            {
                CCharacter_SetPosition3(0x1df6900, 0.0f, 0.0f, 250.0f);
                CCharacter_SetRotation3(0x1df6900, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)), 0.0f);
                return 0x1df0000;
            }
            loopTurned();
            int n = i4 << 4;
            Pointer<InitDancerPosFrame> initDancerPosFrame(n + (frame + 0));
            Pointer<TitleVec4>(n + 0x1e1e060)->x = (10.0f * asFloat(initDancerPosFrame->places[0].x)).bits;
            Member(TitleVec4, y, uint32_t(n + 0x1e1e064)) = (10.0f * asFloat(initDancerPosFrame->places[0].y)).bits;
            Member(TitleVec4, z, uint32_t(n + 0x1e1e068)) = (10.0f + 10.0f * asFloat(initDancerPosFrame->places[0].z)).bits;
            Pointer<TitleVec4> titleVec4(n + 0x1e1e290);
            titleVec4->x = 0;
            Member(TitleVec4, y, uint32_t(n + 0x1e1e294)) = *Pointer<uint32_t>(0x2a18a0);
            titleVec4->x = 0;
            i4++;
        }
    }

    // DancerShadow(): it calls CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1db7820, "DancerShadow__Fv", void, DancerShadow, ())
    {
        Frame<0x80> frame;
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 7).rootFrame, 0x1dddf20), frame + 0x40);
        int n = frame + 0x70;
        int n2 = frame + 0x74;
        int n3 = frame + 0x78;
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 7).rootFrame, 0x1dddf28), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
    }

    // ShogunShadow(): it calls CTextureManager::ReloadTexture, CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1db78e0, "ShogunShadow__Fv", void, ShogunShadow, ())
    {
        Frame<0x80> frame;
        CTextureManager_ReloadTexture(0x1c75870, 0, 6);
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 3).rootFrame, 0x1dddf30), frame + 0x40);
        int n = frame + 0x70;
        int n2 = frame + 0x74;
        int n3 = frame + 0x78;
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
        CFrame_GetLWMatrix(CFrame_SearchFrame(opChara(g_machine.ram, 3).rootFrame, 0x1dddf38), frame + 0x40);
        DrawShadow(asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)), asFloat(*Pointer<uint32_t>(n3)));
    }

    // InchikiShadow(): it calls CFrame::SearchFrame, CFrame::GetLWMatrix, DrawShadow.
    DC_OVERLAY_FUNCTION(title, 0x1dc1ee0, "InchikiShadow__Fv", void, InchikiShadow, ())
    {
        Frame<0x50> frame;
        if (opScript().actors[14].on)
        {
            int frame2 = CFrame_SearchFrame(opChara(g_machine.ram, 14).rootFrame, 0x1ddf950);
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, frame + 0x10);
                DrawShadow_title(0, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
            int frame3 = CFrame_SearchFrame(opChara(g_machine.ram, 14).rootFrame, 0x1ddf958);
            if (frame3)
            {
                CFrame_GetLWMatrix(frame3, frame + 0x10);
                DrawShadow_title(1, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
        }
        if (opScript().actors[15].on)
        {
            int frame4 = CFrame_SearchFrame(opChara(g_machine.ram, 15).rootFrame, 0x1ddf950);
            if (frame4)
            {
                CFrame_GetLWMatrix(frame4, frame + 0x10);
                DrawShadow_title(2, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
            int frame5 = CFrame_SearchFrame(opChara(g_machine.ram, 15).rootFrame, 0x1ddf958);
            if (frame5)
            {
                CFrame_GetLWMatrix(frame5, frame + 0x10);
                DrawShadow_title(3, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
        }
        if (opScript().actors[16].on)
        {
            int frame6 = CFrame_SearchFrame(opChara(g_machine.ram, 16).rootFrame, 0x1ddf950);
            if (frame6)
            {
                CFrame_GetLWMatrix(frame6, frame + 0x10);
                DrawShadow_title(4, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
            int frame7 = CFrame_SearchFrame(opChara(g_machine.ram, 16).rootFrame, 0x1ddf958);
            if (frame7)
            {
                CFrame_GetLWMatrix(frame7, frame + 0x10);
                DrawShadow_title(5, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
        }
        if (opScript().actors[17].on)
        {
            int frame8 = CFrame_SearchFrame(opChara(g_machine.ram, 17).rootFrame, 0x1ddf970);
            if (frame8)
            {
                CFrame_GetLWMatrix(frame8, frame + 0x10);
                DrawShadow_title(4, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
            int frame9 = CFrame_SearchFrame(opChara(g_machine.ram, 17).rootFrame, 0x1ddf978);
            if (frame9)
            {
                CFrame_GetLWMatrix(frame9, frame + 0x10);
                DrawShadow_title(5, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
        }
        if (opScript().actors[18].on)
        {
            int frame10 = CFrame_SearchFrame(opChara(g_machine.ram, 18).rootFrame, 0x1ddf950);
            if (frame10)
            {
                CFrame_GetLWMatrix(frame10, frame + 0x10);
                DrawShadow_title(4, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
            int frame11 = CFrame_SearchFrame(opChara(g_machine.ram, 18).rootFrame, 0x1ddf958);
            if (frame11)
            {
                CFrame_GetLWMatrix(frame11, frame + 0x10);
                DrawShadow_title(5, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
        }
        if (opScript().actors[19].on)
        {
            int frame12 = CFrame_SearchFrame(opChara(g_machine.ram, 19).rootFrame, 0x1ddf950);
            if (frame12)
            {
                CFrame_GetLWMatrix(frame12, frame + 0x10);
                DrawShadow_title(6, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
            int frame13 = CFrame_SearchFrame(opChara(g_machine.ram, 19).rootFrame, 0x1ddf958);
            if (frame13)
            {
                CFrame_GetLWMatrix(frame13, frame + 0x10);
                DrawShadow_title(7, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
            }
        }
        if (!opScript().actors[20].on)
            return;
        int frame14 = CFrame_SearchFrame(opChara(g_machine.ram, 20).rootFrame, 0x1ddf950);
        if (frame14)
        {
            CFrame_GetLWMatrix(frame14, frame + 0x10);
            DrawShadow_title(6, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
        }
        int frame15 = CFrame_SearchFrame(opChara(g_machine.ram, 20).rootFrame, 0x1ddf958);
        if (!frame15)
            return;
        CFrame_GetLWMatrix(frame15, frame + 0x10);
        DrawShadow_title(7, asFloat(Member(FMatrix, m30, frame + 0x40)), asFloat(Member(FMatrix, m31, frame + 0x44)), asFloat(Member(FMatrix, m32, frame + 0x48)));
    }

    // DrawShadow(int, float, float, float): it calls CTextureManager::ReloadTexture, MGSetAmbient, atan2f,
    // CFrame::SetPosition, CFrame::SetRotation, MGDraw.
    DC_OVERLAY_FUNCTION(title, 0x1dc2360, "DrawShadow__Fifff", void, DrawShadow_title, (int a0, Float a1, Float a2, Float a3))
    {
        Frame<0x40> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1dda950);
        CTextureManager_ReloadTexture(0x1c75870, 0, 17);
        int n = frame + 0x3c;
        Float f = asFloat(*Pointer<uint32_t>(n)) - 10.0f * a2;
        *Pointer<uint32_t>(n) = f.bits;
        if (f > 0.0f)
        {
            MGSetAmbient(frame + 0x30);
            Float atan2f2 = atan2f(a1, a3 - 300.0f);
            int n2 = (a0 << 2) + 0x1e2d230;
            CFrame_SetPosition2(*Pointer<uint32_t>(n2), a1, asFloat(*Pointer<uint32_t>(0x2a1bd0)), a3);
            CFrame_SetRotation(*Pointer<uint32_t>(n2), asFloat(*Pointer<uint32_t>(0x2a1bd4)), atan2f2, 0.0f);
            MGDraw(*Pointer<uint32_t>(n2));
            MGSetAmbient(2432000);
        }
    }

    // SkyColor(CFrameVu1 *): it calls CFrameVu1::GetVisual.
    DC_OVERLAY_FUNCTION(title, 0x1dc4f30, "SkyColor__FP9CFrameVu1", void, SkyColor, (Pointer<CFrameVu1> a0))
    {
        Frame<0x40> frame;
        if (!a0)
            return;
        Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a0));
        if (!visual)
            return;
        Pointer<MdtHeader> mdtHeader(callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address)));
        if (!mdtHeader)
            return;
        if (!mdtHeader->colourCount)
            return;
        int n = mdtHeader.address + mdtHeader->colourOffset;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x1ddb040);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x1ddb050);
        Member(SkyColorFrame, topColour.x, frame + 0x20) = (asFloat(Member(SkyColorFrame, topColour.x, frame + 0x20)) / 128.0f).bits;
        int n2 = frame + 0x24;
        Member(SkyColorFrame, topColour.y, uint32_t(n2)) = (asFloat(Member(SkyColorFrame, topColour.y, uint32_t(n2))) / 128.0f).bits;
        int n3 = frame + 0x28;
        Member(SkyColorFrame, topColour.z, uint32_t(n3)) = (asFloat(Member(SkyColorFrame, topColour.z, uint32_t(n3))) / 128.0f).bits;
        Member(SkyColorFrame, bottomColour.x, frame + 0x30) = (asFloat(Member(SkyColorFrame, bottomColour.x, frame + 0x30)) / 128.0f).bits;
        int n4 = frame + 0x34;
        Member(SkyColorFrame, bottomColour.y, uint32_t(n4)) = (asFloat(Member(SkyColorFrame, bottomColour.y, uint32_t(n4))) / 128.0f).bits;
        int n5 = frame + 0x38;
        Member(SkyColorFrame, bottomColour.z, uint32_t(n5)) = (asFloat(Member(SkyColorFrame, bottomColour.z, uint32_t(n5))) / 128.0f).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
            {
                a0->frame.attr.visualDirty = 1;
                return;
            }
            loopTurned();
            int i2 = i & 3;
            if (i < 0 && i2)
                i2 -= 4;
            if (i2 < 2)
            {
                Pointer<FVector> fVector(n + (i << 4));
                fVector->x = Member(SkyColorFrame, topColour.x, frame + 0x20);
                fVector->y = Member(SkyColorFrame, topColour.y, uint32_t(n2));
                fVector->z = Member(SkyColorFrame, topColour.z, uint32_t(n3));
                fVector->w = Float(1.0f).bits;
            }
            else
            {
                Pointer<FVector> fVector2(n + (i << 4));
                fVector2->x = Member(SkyColorFrame, bottomColour.x, frame + 0x30);
                fVector2->y = Member(SkyColorFrame, bottomColour.y, uint32_t(n4));
                fVector2->z = Member(SkyColorFrame, bottomColour.z, uint32_t(n5));
                fVector2->w = Float(1.0f).bits;
            }
            i++;
        }
    }
}
