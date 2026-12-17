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
#include "dc/decomp/routine.h"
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
    DC_OVERLAY_ROUTINE(title, 0x1db0eb0, "OpBgmPlay__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db0ef4: goto played;
        case 0x1db0f14: goto played;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(0x1dd5c10);
        r[4].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[2].uw[0], &r[3]);
        lq(call.ram, r[2].uw[0] + 0x10, &r[2]);
        sq(call.ram, r[4].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0] + 0x10, &r[2]);
        r[2].ud[0] = sx(w.opBgmMode);
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        r[6] = {};
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x145220, 0x1db0ef4)) // CSound::SQ_Play(int, int)
                return;
        }
        else
        {
            r[7] = {};
            if (call.callGuest(8, 0x1453f0, 0x1db0f14)) // CSound::SQ_Play(int, int, int)
                return;
        }
    played:
        r[4].ud[0] = sx(w.opBgmIndex);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x10));
        w.opBgmCue = r[3].uw[0];
        r[3].ud[0] = sx(r[4].uw[0] + 1);
        w.opBgmIndex = r[3].uw[0];
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db0eb0, 0x1db0ef4, 0x1db0f14);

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
        r[4].ud[0] = sx(word(call, 0x1de1b08));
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
            f[12] = word(call, 0x1de1b0c);
            r[5].ud[0] = fade >= 3 ? 1 : 0;
            static constexpr uint32_t kCallee[5] = {0, 0x1dad200, 0x1dad1e0, 0x1dad200, 0x1dad1e0};
            static constexpr uint32_t kSite[5] = {0, 0x1db00f4, 0x1db0120, 0x1db014c, 0x1db0178};
            if (call.callGuest(8, kCallee[fade], kSite[fade])) // CDispFade::FadeInStart / FadeOutStart
                return;
        }
    faded:
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b08) = 0;
    read:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1fe8};
        if (r[3].ud[0] == 0)
            goto frame;
        if (call.callGuest(8, kSync, 0x1db0198)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto busy;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1fdc));
        word(call, 0x1e0cde0) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, 0x1de1fe0));
        word(call, 0x1e0cde4) = r[3].uw[0];
        f[0] = word(call, 0x1de1fe4);
        word(call, 0x1e0cde8) = f[0];
        *Ptr<uint8_t>{call.ram, 0x1de1fe8} = 0;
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
        f[0] = bozo::ps2f::fromInt(word(call, 0x1de1fdc));
        r[4].ud[0] = sx(world().opDancerScene);
        r[3].ud[0] = 0x11b0;
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(kScenes + r[4].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        goto frame;
    busy:
        if (call.callGuest(8, kSync, 0x1db024c))
            return;
    busySynced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db0244))
                return;
            goto busy;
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
        r[3].ud[0] = sx(word(call, 0x1de1fe0));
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
        word(call, r[2].uw[0]) = r[3].uw[0];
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
            f[0] = word(call, 0x1de1fe4);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[5].uw[0]) = f[0];
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b24));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1)
        {
            f[1] = w.opMotionEnd;
            f[0] = word(call, 0x1de1fe4);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[5].uw[0]) = f[0];
        }
        r[2].ud[0] = sx(0x1e098d0);
        r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = sx(0x1e0998c + r[6].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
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
        r[5].ud[0] = sx(word(call, 0x1de1b18));
        r[1].ud[0] = r[5].ud[0] < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[3].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(0x1ddd7a0);
        r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        target = r[3].uw[0];
        if (call.checkpoint(8, target))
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
    DC_OVERLAY_ROUTINE(title, 0x1db0ae0, "DrawMess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kMes = 0x1e0cdf0, kMark = 0x1e0e4b8;
        const auto mes = [&](uint32_t off) -> uint32_t & { return word(call, kMes + off); };
        switch (call.from)
        {
        case 0x1db0b30: goto reloaded;
        case 0x1db0bfc: goto state1;
        case 0x1db0c28: goto state2;
        case 0x1db0e68: goto made;
        case 0x1db0e7c: goto stepped;
        case 0x1db0e8c: goto popped;
        case 0x1db0e9c: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = 0x1e10000;
            mes(0xb0) = 0;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1fec));
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5] = {};
        r[1].ud[0] = 0x1e10000;
        r[6].ud[0] = sx(word(call, 0x1e0e53c));
        if (call.callGuest(8, 0x133070, 0x1db0b30)) // CTextureManager::ReloadTexture
            return;
    reloaded:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opMessStarted)));
        if (r[2].ud[0] == 0)
        {
            w.opMessLast = 0;
            r[2].ud[0] = 1;
            w.opMessStarted = 1;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1fec));
        r[2].ud[0] = sx(w.opMessLast);
        if (r[3].ud[0] != r[2].ud[0])
        {
            w.opMessLast = r[3].uw[0];
            r[2].ud[0] = 1;
            w.mesWinRemake = 1;
            goto place;
        }
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1de0000;
            f[0] = word(call, 0x1de1ff0);
            f[1] = word(call, 0x1de1fe4);
            const bool le = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(le);
            if (le)
                word(call, 0x1de1fec) = 0;
            else
            {
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                word(call, 0x1de1ff0) = f[0];
            }
        }
        r[1].ud[0] = 0x1e10000;
        word(call, kMark) = 0;
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1b24));
        if (r[2].ud[0] == 0)
            goto place;
        r[2].ud[0] = 0x40000000;
        f[1] = 0x40000000;
        f[0] = word(call, 0x1de1fe4);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, 0x1de1ff0) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kMes);
        if (call.callGuest(8, 0x14e080, 0x1db0bfc)) // ClsMes::State
            return;
    state1:
        r[3].ud[0] = 3;
        if (r[2].ud[0] == 3)
            goto blink;
        r[1].ud[0] = 0x1e10000;
        r[2].ud[0] = sx(mes(0xb0));
        if (r[2].ud[0] != 0)
            goto noMark;
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kMes);
        if (call.callGuest(8, 0x14e080, 0x1db0c28))
            return;
    state2:
        r[3].ud[0] = 5;
        if (r[2].ud[0] != 5)
            goto noMark;
    blink:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opMessBlinkStarted)));
        if (r[2].ud[0] == 0)
        {
            w.opMessBlink = 0;
            r[2].ud[0] = 1;
            w.opMessBlinkStarted = 1;
        }
        r[2].ud[0] = sx(w.opMessBlink);
        r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 16 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1e10000;
            word(call, kMark) = 1;
        }
        else
        {
            r[1].ud[0] = 0x1e10000;
            word(call, kMark) = 0;
        }
        r[2].ud[0] = sx(w.opMessBlink + 1);
        w.opMessBlink = r[2].uw[0];
        r[2].ud[0] = sx(w.opMessBlink);
        r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 32 ? 1 : 0;
        if (r[1].ud[0] == 0)
            w.opMessBlink = 0;
        goto place;
    noMark:
        r[1].ud[0] = 0x1e10000;
        word(call, kMark) = 0;
    place:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de2008));
        word(call, 0x1e0e4a8) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, 0x1de1ff4));
        mes(0) = r[3].uw[0];
        r[4].ud[0] = sx(word(call, 0x1de1ff8));
        mes(4) = r[4].uw[0];
        r[5].ud[0] = sx(word(call, 0x1de2000));
        if (r[5].ud[0] == 0)
            mes(0x70) = 0;
        else
        {
            r[2].ud[0] = 0x40;
            mes(0x70) = 0x40;
            mes(0x5c) = r[5].uw[0];
            r[2].ud[0] = sx(word(call, 0x1de2004));
            mes(0x60) = r[2].uw[0];
        }
        mes(0x3c) = r[3].uw[0];
        mes(0x40) = r[4].uw[0];
        r[2].ud[0] = sx(mes(0x4c));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = sx(mes(0x44));
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(mes(0x5c));
        r[2].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[2].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        mes(0x64) = r[2].uw[0];
        if (r[5].ud[0] != 0)
        {
            const bool up = static_cast<int64_t>(r[3].ud[0]) > 0;
            r[2].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->lo;
            r[1].ud[0] = 0x1e10000;
            r[2].ud[0] = sx(mes(0x70));
            r[2].ud[0] = sx(up ? r[2].uw[0] + r[3].uw[0] : r[2].uw[0] - r[3].uw[0]);
            mes(0x70) = r[2].uw[0];
        }
        r[3].ud[0] = sx(mes(0x40));
        r[2].ud[0] = sx(mes(0x60));
        r[1].ud[0] = static_cast<int64_t>(r[2].ud[0]) < static_cast<int64_t>(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(mes(0x48) + 0x14);
            mes(0x68) = r[2].uw[0];
        }
        else
        {
            r[3].ud[0] = sx(mes(0x48));
            r[2].ud[0] = sx(mes(0x50));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0] - 0x14);
            mes(0x68) = r[2].uw[0];
        }
        r[1].ud[0] = 0x1e10000;
        f[0] = gpWord(call, -0x7f80); // 0.1
        mes(0x8c) = f[0];
        r[2].ud[0] = sx(w.mesWinRemake);
        if (r[2].ud[0] == 0)
            goto stepping;
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kMes);
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(word(call, 0x1de1fec));
        if (call.callGuest(8, 0x150550, 0x1db0e68)) // ClsMes::MakeMesWin
            return;
    made:
        w.mesWinRemake = r[2].uw[0];
    stepping:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kMes);
        if (call.callGuest(8, 0x14dd90, 0x1db0e7c)) // ClsMes::Step
            return;
    stepped:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kMes);
        if (call.callGuest(8, 0x14d660, 0x1db0e8c)) // ClsMes::AbsFukidashiIn
            return;
    popped:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kMes);
        if (call.callGuest(8, 0x153310, 0x1db0e9c)) // ClsMes::DrawMesWin
            return;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db0ae0, 0x1db0b30, 0x1db0bfc, 0x1db0c28, 0x1db0e68, 0x1db0e7c, 0x1db0e8c, 0x1db0e9c);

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
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(word(call, 0x1de1b18));
        r[4].ud[0] = 1;
        if (r[5].ud[0] != 1)
            goto second;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(0x1e09bc0 + r[3].uw[0]);
        f[20] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1d08));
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
        f[12] = word(call, 0x1dfa100);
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
        r[2].ud[0] = sx(word(call, 0x1de1b14));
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
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x37;
        if (r[3].ud[0] != 0x37)
            goto cries;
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
    cries:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x37;
        if (r[3].ud[0] != 0x37)
            goto fire;
        r[3].ud[0] = sx(word(call, 0x1de1d3c));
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
        f[12] = word(call, 0x1dfb2b0);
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
        f[20] = word(call, call.sp());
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
        r[5].ud[0] = sx(gpWord(call, -0x7968));
        r[1].ud[0] = r[5].ud[0] < 7 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto loaded;
        r[4].ud[0] = sx(0x1ddc040);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        target = r[3].uw[0];
        if (call.checkpoint(8, target))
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
        word(call, 0x1e0e590) = r[3].uw[0];
        word(call, 0x1e0e598) = r[3].uw[0];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, r[3].uw[0] + 2}));
        r[3].ud[0] = sx(word(call, 0x1e0e598));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, 0x1e0e598) = r[3].uw[0];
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
    DC_OVERLAY_ROUTINE(title, 0x1daf7e0, "LoadSceneBG__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1daf7f8: goto copy;
        case 0x1daf860: goto start;
        case 0x1daf868: goto synced;
        case 0x1daf898: goto restarted;
        case 0x1daf8b8: goto started;
        case 0x1daf8d0: goto read;
        case 0x1daf924: goto loaded;
        default: break;
        }
        call.open(0x400, saves);
        r[3].ud[0] = 0x1dd0000;
        r[6].ud[0] = sx(0x1dd5820);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = 0x3f;
    copy:
        lq(call.ram, r[6].uw[0], &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[4].ud[0] = sx(r[4].uw[0] - 1);
        sq(call.ram, r[5].uw[0], &r[3]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (static_cast<int64_t>(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1daf7f8))
                return;
            goto copy;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opSceneIndex) << 3);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x10));
        r[3].ud[0] = sx(0x1ddd738);
        if (r[4].ud[0] == r[3].ud[0])
            goto out;
        r[4].ud[0] = sx(static_cast<uint32_t>(w.opSceneState));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto out;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto loading;
        if (r[4].ud[0] != 0)
            goto out;
    start:
        if (call.callGuest(8, 0x13ee30, 0x1daf868)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1daf860))
                return;
            goto start;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opSceneIndex));
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        if (r[2].ud[0] != 0)
            goto restarted;
        if (call.callGuest(8, 0x13ecc0, 0x1daf898)) // StartReadBG
            return;
    restarted:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.opSceneIndex) << 3);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[5].ud[0] = sx(w.opSceneBuffer);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1daf8b8)) // LoadFileBG
            return;
    started:
        r[3].ud[0] = 1;
        w.opSceneState = 1;
        goto out;
    loading:
        if (call.callGuest(8, 0x13ee30, 0x1daf8d0)) // ReadBGSync
            return;
    read:
        if (r[2].ud[0] != 0)
            goto out;
        r[4].ud[0] = sx(static_cast<uint32_t>(w.opSceneSlot));
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(0x1defe80);
        r[7].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[7].uw[0] + 8) = 0;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(0x1e098d0);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(w.opSceneBuffer);
        r[2].ud[0] = sx(static_cast<uint32_t>(w.opSceneIndex) << 3);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x14));
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1daf924)) // CCharacter::LoadPackData
            return;
    loaded:
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opSceneIndex) + 1);
        w.opSceneIndex = static_cast<int32_t>(r[3].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opSceneSlot) + 1);
        w.opSceneSlot = static_cast<int32_t>(r[3].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opSceneSlot));
        r[1].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
            w.opSceneSlot = 0;
        r[3].ud[0] = 2;
        w.opSceneState = 2;
    out:
        call.close(0x400, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1daf7e0, 0x1daf7f8, 0x1daf860, 0x1daf868, 0x1daf898, 0x1daf8b8, 0x1daf8d0, 0x1daf924);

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
        if (r[2].ud[0] != 0)
            goto changed;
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
        if (r[2].ud[0] == 0)
            goto skip;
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
        goto ended;
    skip:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1b10};
        if (r[2].ud[0] == 0)
            goto step;
        if (black(0x1dafa64))
            return;
    skipBlack:
        if (call.callGuest(8, 0x1db1360, 0x1dafa6c)) // FadeCansel
            return;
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
    DC_OVERLAY_ROUTINE(title, 0x1dba8c0, "OpB_MotionProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kClothStep = 0x138e50, kObjAnimePlay = 0x1661e0, kWind = 0x1e2a320;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto mult = [&](uint32_t a, uint32_t b) { return bozo::mult(call.ctx->hi, call.ctx->lo, a, b); };
        switch (call.from)
        {
        case 0x1dba8e0: goto motion;
        case 0x1dbaa40: goto bone;
        case 0x1dbaa70: goto found;
        case 0x1dbaa88: goto matrix;
        case 0x1dbaa9c: goto angle;
        case 0x1dbaacc: goto turned;
        case 0x1dbaae4: goto nextBone;
        case 0x1dbab18: goto windDir;
        case 0x1dbab2c: goto windStill;
        case 0x1dbab7c: goto cloth1;
        case 0x1dbab88: goto step1;
        case 0x1dbab9c: goto stepped1;
        case 0x1dbabd0: goto cloth2;
        case 0x1dbabdc: goto step2;
        case 0x1dbabf0: goto stepped2;
        case 0x1dbac30: goto anime1;
        case 0x1dbac40: goto anime2;
        case 0x1dbac4c: goto anime;
        case 0x1dbac6c: goto animed;
        case 0x1dbacf8: goto out;
        default: break;
        }
        call.open(0xa0, saves);
        local(0) = f[20];
        r[2].ud[0] = 8;
        goto motions;
    motion:
        r[3].ud[0] = sx(r[2].uw[0] * 0x34u);
        r[4].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1b30 + r[3].uw[0]};
        if (r[4].ud[0] == 0)
            goto nextMotion;
        r[4].ud[0] = sx(0x1de1b38 + r[3].uw[0]);
        r[8].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(0xffffffff);
        if (r[8].ud[0] != r[5].ud[0])
        {
            r[5].ud[0] = 0x11b0;
            r[7].ud[0] = mult(r[2].uw[0], 0x11b0);
            r[5].ud[0] = sx(0x1df0224 + r[7].uw[0]);
            r[6].ud[0] = sx(word(call, r[5].uw[0]));
            r[9].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
            r[5].ud[0] = sx(word(call, r[9].uw[0]));
            r[5].ud[0] = sx((r[5].uw[0] << 4) + r[6].uw[0]);
            r[5].ud[0] = sx(word(call, r[5].uw[0] + 4));
            r[5].ud[0] = sx(r[5].uw[0] - 1);
            f[1] = bozo::ps2f::fromInt(r[5].uw[0]);
            r[5].ud[0] = sx(0x1df01d0 + r[7].uw[0]);
            f[0] = word(call, r[5].uw[0]);
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                r[5] = {};
            else
                r[5].ud[0] = 1;
            if (r[5].ud[0] != 0)
            {
                word(call, r[9].uw[0]) = r[8].uw[0];
                r[5].ud[0] = sx(0xffffffff);
                word(call, r[4].uw[0]) = 0xffffffff;
            }
        }
        f[0] = word(call, 0x1de1b60 + r[3].uw[0]);
        r[4].ud[0] = 0x11b0;
        r[5].ud[0] = mult(r[2].uw[0], 0x11b0);
        r[4].ud[0] = sx(0x1df01d8 + r[5].uw[0]);
        word(call, r[4].uw[0]) = f[0];
        r[3].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        word(call, 0x1df0b48 + r[5].uw[0]) = r[4].uw[0];
        word(call, 0x1df0b44 + r[5].uw[0]) = 0;
        r[4].ud[0] = 0xffffffffbf800000ull;
        r[3].ud[0] = sx(0x1df0b40 + r[5].uw[0]);
        word(call, r[3].uw[0]) = 0xbf800000; // -1.0f
    nextMotion:
        r[2].ud[0] = sx(r[2].uw[0] + 1);
    motions:
        r[3].ud[0] = sd(r[2].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dba8e0))
                return;
            goto motion;
        }
        r[2].ud[0] = sx(0x1dd7790);
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16] = {};
        goto bones;
    bone:
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = mult(r[3].uw[0], 0x11b0);
        r[2].ud[0] = sx(0x1e0998c);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
        if (call.callGuest(8, 0x128700, 0x1dbaa70)) // CFrame::SearchFrame
            return;
    found:
        if (r[2].ud[0] == 0)
            goto nextBone;
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1dbaa88)) // CFrame::GetLWMatrix
            return;
    matrix:
        f[20] = 0;
        f[12] = local(0x70);
        f[13] = local(0x78);
        if (call.callGuest(8, 0x11dd40, 0x1dbaa9c)) // atan2f
            return;
    angle:
        f[14] = f[20];
        r[3].ud[0] = sx(r[16].uw[0] + 8);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = mult(r[3].uw[0], 0x11b0);
        r[2].ud[0] = sx(0x1defee0);
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[17];
        f[12] = f[20];
        f[13] = f[0];
        if (call.callGuest(8, 0x139150, 0x1dbaacc)) // CCharacter::SetRotation
            return;
    turned:
        f[12] = local(0x80);
        f[13] = local(0x84);
        f[14] = local(0x88);
        r[4] = r[17];
        if (call.callGuest(8, 0x138fb0, 0x1dbaae4)) // CCharacter::SetPosition
            return;
    nextBone:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    bones:
        r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbaa40))
                return;
            goto bone;
        }
        local(0x90) = 0;
        local(0x98) = 0;
        local(0x94) = 0;
        local(0x9c) = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x13b480, 0x1dbab18)) // CWind::SetDir
            return;
    windDir:
        f[12] = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        if (call.callGuest(8, 0x13b4b0, 0x1dbab2c)) // CWind::SetVelocity
            return;
    windStill:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opBMotionStarted)));
        if (r[3].ud[0] == 0)
        {
            w.opBMotionFrame = 0;
            r[3].ud[0] = 1;
            w.opBMotionStarted = 1;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opBMotionFrame));
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b00));
        if (r[3].ud[0] == r[4].ud[0])
            goto parts;
        w.opBMotionFrame = static_cast<int32_t>(r[4].uw[0]);
        r[3].ud[0] = 0x33;
        if (r[4].ud[0] != r[3].ud[0])
            goto second;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(0x1df8c60);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kClothStep, 0x1dbab7c)) // CCharacter::ClothStep
            return;
    cloth1:
        r[16] = {};
        goto steps1;
    step1:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(0x1df8c60);
        r[5] = {};
        if (call.callGuest(8, kClothStep, 0x1dbab9c))
            return;
    stepped1:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    steps1:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbab88))
                return;
            goto step1;
        }
    second:
        r[4].ud[0] = sx(static_cast<uint32_t>(w.opBMotionFrame));
        r[3].ud[0] = 0x39;
        if (r[4].ud[0] != r[3].ud[0])
            goto parts;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(0x1dfc170);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kClothStep, 0x1dbabd0))
            return;
    cloth2:
        r[16] = {};
        goto steps2;
    step2:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(0x1dfc170);
        r[5] = {};
        if (call.callGuest(8, kClothStep, 0x1dbabf0))
            return;
    stepped2:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    steps2:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbabdc))
                return;
            goto step2;
        }
    parts:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto fire;
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] != 0)
            goto fire;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2a200);
        if (call.callGuest(8, kObjAnimePlay, 0x1dbac30)) // ObjAnimePlay
            return;
    anime1:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2a290);
        if (call.callGuest(8, kObjAnimePlay, 0x1dbac40))
            return;
    anime2:
        r[16] = {};
        goto animes;
    anime:
        r[2].ud[0] = sx((r[16].uw[0] << 3) + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(0x1e2a380);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, kObjAnimePlay, 0x1dbac6c))
            return;
    animed:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    animes:
        r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbac4c))
                return;
            goto anime;
        }
    fire:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
            goto out;
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b14));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0xffffffffc2aa0000ull;
            r[1].ud[0] = 0x1e30000;
            word(call, 0x1e2a1a4) = 0xc2aa0000; // -85.0f
            f[0] = gpWord(call, -0x7c38);     // -2.8f
            word(call, 0x1e2a1b4) = f[0];
        }
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1e30000;
            word(call, 0x1e2a1a4) = 0;
            f[0] = gpWord(call, -0x7cf8); // 1.2f
            word(call, 0x1e2a1b4) = f[0];
        }
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] != 0)
            goto out;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(0x1e2a170);
        if (call.callGuest(8, kObjAnimePlay, 0x1dbacf8))
            return;
    out:
        f[20] = local(0);
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dba8c0, 0x1dba8e0, 0x1dbaa40, 0x1dbaa70, 0x1dbaa88, 0x1dbaa9c, 0x1dbaacc, 0x1dbaae4,
                       0x1dbab18, 0x1dbab2c, 0x1dbab7c, 0x1dbab88, 0x1dbab9c, 0x1dbabd0, 0x1dbabdc, 0x1dbabf0,
                       0x1dbac30, 0x1dbac40, 0x1dbac4c, 0x1dbac6c, 0x1dbacf8);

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
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x10c900;
        r[5].ud[0] = sx(r[2].uw[0] + 0x10c900);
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
    DC_OVERLAY_ROUTINE(title, 0x1db90e0, "LoadMotionData__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kLoadPackData = 0x139820, kLoadFileBG = 0x13eab0, kDancer = 0x1df6c44,
                           kDancerFrame = 0x1df6bf0, kPartner = 0x1df7df4;
        // The first and length words of table + index * 16 into the motion at ptr, its frame (float) at frame.
        const auto setMotion = [&](uint32_t table, uint32_t ptr, uint32_t frame) {
            for (const uint32_t k : {0u, 4u})
            {
                r[3].ud[0] = sx(static_cast<uint32_t>(w.opAMotion));
                r[4].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(table + k + r[4].uw[0]);
                r[4].ud[0] = sx(word(call, r[3].uw[0]));
                r[1].ud[0] = 0x1df0000;
                r[3].ud[0] = sx(word(call, ptr));
                word(call, r[3].uw[0] + k) = r[4].uw[0];
            }
            r[1].ud[0] = 0x1df0000;
            r[3].ud[0] = sx(word(call, ptr));
            f[0] = bozo::ps2f::fromInt(word(call, r[3].uw[0]));
            r[1].ud[0] = 0x1df0000;
            word(call, frame) = f[0];
        };
        switch (call.from)
        {
        case 0x1db90f8: goto copy;
        case 0x1db91b4: goto pack1;
        case 0x1db91ec: goto set;
        case 0x1db92fc: goto read1;
        case 0x1db931c: goto cleared;
        default: break;
        }
        call.open(0xb0, saves);
        r[3].ud[0] = 0x1dd0000;
        r[7].ud[0] = sx(0x1dd6980);
        r[6].ud[0] = sx(call.sp() + 0x10);
        r[5].ud[0] = 5;
    copy:
        lq(call.ram, r[7].uw[0], &r[4]);
        lq(call.ram, r[7].uw[0] + 0x10, &r[3]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] - 1);
        sq(call.ram, r[6].uw[0], &r[4]);
        sq(call.ram, r[6].uw[0] + 0x10, &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db90f8))
                return;
            goto copy;
        }
        r[4].ud[0] = sx(static_cast<uint32_t>(w.opAMotion));
        r[1].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[1].ud[0] = 0x1df0000;
        r[3].ud[0] = sx(word(call, kDancer));
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 4));
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
        f[0] = word(call, kDancerFrame);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto cleared;
        }
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto set;
        word(call, 0x1defe68) = 0;
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x10c900;
        r[5].ud[0] = sx(r[2].uw[0] + 0x10c900);
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df6900);
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x14));
        r[7].ud[0] = sx(0x1defe40);
        r[8].ud[0] = sx(0x1defe60);
        r[9] = {};
        if (call.callGuest(8, kLoadPackData, 0x1db91b4)) // CCharacter::LoadPackData
            return;
    pack1:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.opAMotion) << 3);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df7ab0);
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x64));
        r[7].ud[0] = sx(0x1defe40);
        r[8].ud[0] = sx(0x1defe60);
        r[9] = {};
        if (call.callGuest(8, kLoadPackData, 0x1db91ec))
            return;
    set:
        setMotion(0x1dd6140, kDancer, kDancerFrame);
        setMotion(0x1dd61e0, kPartner, 0x1df7da0);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opAMotion) + 1);
        w.opAMotion = static_cast<int32_t>(r[3].uw[0]);
        r[4].ud[0] = sx(static_cast<uint32_t>(w.opAMotion));
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
            goto cleared;
        r[1].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto cleared;
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x10c900;
        r[5].ud[0] = sx(r[2].uw[0] + 0x10c900);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x10));
        r[6] = {};
        if (call.callGuest(8, kLoadFileBG, 0x1db92fc)) // LoadFileBG
            return;
    read1:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.opAMotion) << 3);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
        r[6] = {};
        if (call.callGuest(8, kLoadFileBG, 0x1db931c))
            return;
    cleared:
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df7568) = 0;
        word(call, 0x1df7564) = 0;
        r[3].ud[0] = 0xffffffffbf800000ull;
        word(call, 0x1df7560) = 0xbf800000; // -1.0f
        f[1] = word(call, kDancerFrame);
        r[3].ud[0] = 0x43610000;
        f[0] = 0x43610000; // 225.0f
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
            {
                r[3].ud[0] = 1;
                w.opAMotionEnd = 1;
            }
        }
        r[4].ud[0] = sx(static_cast<uint32_t>(w.opAMotionEnd));
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1df8718) = r[4].ud[0] != r[3].ud[0] ? r[3].uw[0] : 0;
        word(call, 0x1df8714) = 0;
        r[3].ud[0] = 0xffffffffbf800000ull;
        word(call, 0x1df8710) = 0xbf800000;
    out:
        call.close(0xb0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db90e0, 0x1db90f8, 0x1db91b4, 0x1db91ec, 0x1db92fc, 0x1db931c);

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
            return sx(word(call, 0x1de1b00));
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
            goto bgmBlock;
        }
        r[3].ud[0] = sx(w.opDSoundSe);
        if (r[3].ud[0] != 0)
            goto bgmBlock;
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
    bgmBlock:
        guard(w.opDSoundBgm, w.opDSoundBgmStarted);
        r[3].ud[0] = frame();
        r[4].ud[0] = 0x65;
        if (r[3].ud[0] != r[4].ud[0])
        {
            w.opDSoundBgm = 0;
            goto fadeBlock;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1fec));
        if (r[3].ud[0] != r[4].ud[0])
            goto fadeBlock;
        r[3].ud[0] = sx(w.opDSoundBgm);
        if (r[3].ud[0] != 0)
            goto fadeBlock;
        if (call.callGuest(8, kOpBgmPlay, 0x1dc5768))
            return;
    bgm:
        if (sqPlay(0x1dc577c))
            return;
    sq:
        r[3].ud[0] = 1;
        w.opDSoundBgm = 1;
    fadeBlock:
        guard(w.opDSoundFade, w.opDSoundFadeStarted);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x6e;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundFade = 0;
            goto bgm2Block;
        }
        r[3].ud[0] = sx(w.opDSoundFade);
        if (r[3].ud[0] != 0)
            goto bgm2Block;
        if (fade(0x1dc57e4))
            return;
    faded1:
        r[3].ud[0] = 1;
        w.opDSoundFade = 1;
    bgm2Block:
        guard(w.opDSoundBgm2, w.opDSoundBgm2Started);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x73;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundBgm2 = 0;
            goto fade2Block;
        }
        r[3].ud[0] = sx(w.opDSoundBgm2);
        if (r[3].ud[0] != 0)
            goto fade2Block;
        if (call.callGuest(8, kOpBgmPlay, 0x1dc5838))
            return;
    bgm2:
        if (sqPlay(0x1dc584c))
            return;
    sq2:
        r[3].ud[0] = 1;
        w.opDSoundBgm2 = 1;
    fade2Block:
        guard(w.opDSoundFade2, w.opDSoundFade2Started);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x76;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundFade2 = 0;
            goto stopBlock;
        }
        r[3].ud[0] = sx(w.opDSoundFade2);
        if (r[3].ud[0] != 0)
            goto stopBlock;
        if (fade(0x1dc58b4))
            return;
    faded2:
        r[3].ud[0] = 1;
        w.opDSoundFade2 = 1;
    stopBlock:
        guard(w.opDSoundStop, w.opDSoundStopStarted);
        r[4].ud[0] = frame();
        r[3].ud[0] = 0x7b;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opDSoundStop = 0;
            goto dancerBlock;
        }
        r[3].ud[0] = sx(w.opDSoundStop);
        if (r[3].ud[0] != 0)
            goto dancerBlock;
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
    dancerBlock:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1f74};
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
        f[12] = word(call, 0x1e07540);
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
    DC_OVERLAY_ROUTINE(title, 0x1dc50d0, "OpD_MotionProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kClothStep = 0x138e50, kWind = 0x1e2d280;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto mult = [&](uint32_t a, uint32_t b) { return bozo::mult(call.ctx->hi, call.ctx->lo, a, b); };
        const auto step = [&] {
            r[1].ud[0] = 0x1de0000;
            return sx(word(call, 0x1de1b00));
        };
        uint32_t steps = 0;
        switch (call.from)
        {
        case 0x1dc50f0: goto motion;
        case 0x1dc52b4: goto copy;
        case 0x1dc52ec: goto bone;
        case 0x1dc5348: goto found;
        case 0x1dc5360: goto matrix;
        case 0x1dc5374: goto angle;
        case 0x1dc53a0: goto turned;
        case 0x1dc53b8: goto nextBone;
        case 0x1dc5400: goto windDir;
        case 0x1dc5414: goto windSet;
        case 0x1dc5448: goto windDir2;
        case 0x1dc545c: goto windSet;
        case 0x1dc54b0: goto windStepped;
        case 0x1dc5564: steps = 20; goto clothStarted;
        case 0x1dc5570: steps = 20; goto clothStep;
        case 0x1dc5580: steps = 20; goto clothStepped;
        case 0x1dc55b4: steps = 10; goto clothStarted;
        case 0x1dc55c0: steps = 10; goto clothStep;
        case 0x1dc55d0: steps = 10; goto clothStepped;
        default: break;
        }
        call.open(0xf0, saves);
        local(0) = f[20];
        r[2] = {};
        goto motions;
    motion:
        r[3].ud[0] = sx(r[2].uw[0] * 0x34u);
        r[4].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1b30 + r[3].uw[0]};
        if (r[4].ud[0] == 0)
            goto nextMotion;
        r[4].ud[0] = sx(0x1de1b38 + r[3].uw[0]);
        r[8].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(0xffffffff);
        if (r[8].ud[0] != r[5].ud[0])
        {
            r[5].ud[0] = 0x11b0;
            r[7].ud[0] = mult(r[2].uw[0], 0x11b0);
            r[5].ud[0] = sx(0x1df0224 + r[7].uw[0]);
            r[6].ud[0] = sx(word(call, r[5].uw[0]));
            r[9].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
            r[5].ud[0] = sx(word(call, r[9].uw[0]));
            r[5].ud[0] = sx((r[5].uw[0] << 4) + r[6].uw[0]);
            r[5].ud[0] = sx(word(call, r[5].uw[0] + 4));
            r[5].ud[0] = sx(r[5].uw[0] - 1);
            f[0] = r[5].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[5].ud[0] = sx(0x1df01d0 + r[7].uw[0]);
            f[0] = word(call, r[5].uw[0]);
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                r[5] = {};
            else
                r[5].ud[0] = 1;
            if (r[5].ud[0] != 0)
            {
                word(call, r[9].uw[0]) = r[8].uw[0];
                r[5].ud[0] = sx(0xffffffff);
                word(call, r[4].uw[0]) = 0xffffffff;
            }
        }
        r[4].ud[0] = sx(0x1de1b60 + r[3].uw[0]);
        f[1] = word(call, r[4].uw[0]);
        r[4].ud[0] = 0x11b0;
        r[4].ud[0] = mult(r[2].uw[0], 0x11b0);
        r[5].ud[0] = sx(0x1df01d8 + r[4].uw[0]);
        word(call, r[5].uw[0]) = f[1];
        r[5].ud[0] = 0x3f800000;
        f[0] = 0x3f800000;
        {
            const bool eq = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(eq);
            if (eq)
            {
                r[5].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
                r[6].ud[0] = sx(word(call, r[5].uw[0]));
                r[5].ud[0] = sx(0x1df0b48 + r[4].uw[0]);
                r[5].ud[0] = sx(word(call, r[5].uw[0]));
                if (r[6].ud[0] != r[5].ud[0])
                {
                    r[5].ud[0] = sx(0x1df0224 + r[4].uw[0]);
                    r[6].ud[0] = sx(r[6].uw[0] << 4);
                    r[5].ud[0] = sx(word(call, r[5].uw[0]));
                    r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                    f[0] = word(call, r[5].uw[0]);
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    r[5].ud[0] = sx(0x1df01d0 + r[4].uw[0]);
                    word(call, r[5].uw[0]) = f[0];
                }
            }
        }
        r[5].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(0x1df0b48 + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(0x1df0b44 + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = 0xffffffffbf800000ull;
        r[3].ud[0] = sx(0x1df0b40 + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0xbf800000; // -1.0f
    nextMotion:
        r[2].ud[0] = sx(r[2].uw[0] + 1);
    motions:
        r[3].ud[0] = sd(r[2].ud[0]) < 23 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc50f0))
                return;
            goto motion;
        }
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddb060);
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
            if (call.checkpoint(32, 0x1dc52b4))
                return;
            goto copy;
        }
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[5].uw[0]};
        f[2] = word(call, r[5].uw[0] + 8);
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[3].ud[0];
        word(call, r[4].uw[0] + 8) = f[2];
        r[16] = {};
        goto bones;
    bone:
        r[3].ud[0] = sx(r[16].uw[0] * 0x34u);
        r[2].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1b30 + r[3].uw[0]};
        if (r[2].ud[0] == 0)
            goto nextBone;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = mult(r[3].uw[0], 0x11b0);
        r[2].ud[0] = sx(0x1e0998c);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
        if (call.callGuest(8, 0x128700, 0x1dc5348)) // CFrame::SearchFrame
            return;
    found:
        if (r[2].ud[0] == 0)
            goto nextBone;
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1281b0, 0x1dc5360)) // CFrame::GetLWMatrix
            return;
    matrix:
        f[20] = 0;
        f[12] = local(0xc0);
        f[13] = local(0xc8);
        if (call.callGuest(8, 0x11dd40, 0x1dc5374)) // atan2f
            return;
    angle:
        f[14] = f[20];
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = mult(r[16].uw[0], 0x11b0);
        r[2].ud[0] = sx(0x1defee0);
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[17];
        f[12] = f[20];
        f[13] = f[0];
        if (call.callGuest(8, 0x139150, 0x1dc53a0)) // CCharacter::SetRotation
            return;
    turned:
        f[12] = local(0xd0);
        f[13] = local(0xd4);
        f[14] = local(0xd8);
        r[4] = r[17];
        if (call.callGuest(8, 0x138fb0, 0x1dc53b8)) // CCharacter::SetPosition
            return;
    nextBone:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    bones:
        r[2].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc52ec))
                return;
            goto bone;
        }
        r[2].ud[0] = step();
        r[1].ud[0] = sd(r[2].ud[0]) < 115 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            local(0xe0) = 0;
            local(0xe8) = 0;
            local(0xe4) = 0;
            local(0xec) = 0;
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(kWind);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x13b480, 0x1dc5400)) // CWind::SetDir
                return;
        windDir:
            f[12] = 0;
            r[2].ud[0] = 0x1e30000;
            r[4].ud[0] = sx(kWind);
            if (call.callGuest(8, 0x13b4b0, 0x1dc5414)) // CWind::SetVelocity
                return;
            goto windSet;
        }
        local(0xe0) = gpWord(call, -0x7c34); // -0.1f
        local(0xe8) = gpWord(call, -0x7f80); // 0.1f
        local(0xe4) = 0;
        local(0xec) = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x13b480, 0x1dc5448))
            return;
    windDir2:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        f[12] = gpWord(call, -0x7d64); // 0.2f
        if (call.callGuest(8, 0x13b4b0, 0x1dc545c))
            return;
    windSet:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        r[2].ud[0] = step();
        r[1].ud[0] = sd(r[2].ud[0]) < 112 ? 1 : 0;
        r[3].ud[0] = r[1].ud[0] != 0 ? 8 : 0xb;
        r[2].ud[0] = 0x11b0;
        r[16].ud[0] = mult(r[3].uw[0], 0x11b0);
        r[2].ud[0] = sx(0x1df0b78 + r[16].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        if (call.callGuest(8, 0x13b530, 0x1dc54b0)) // CWind::Step
            return;
    windStepped:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opDMotionStarted)));
        if (r[3].ud[0] == 0)
        {
            w.opDMotionStep = 0;
            r[3].ud[0] = 1;
            w.opDMotionStarted = 1;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.opDMotionStep));
        r[4].ud[0] = step();
        if (r[3].ud[0] == r[4].ud[0])
            goto out;
        w.opDMotionStep = static_cast<int32_t>(r[4].uw[0]);
        for (const uint32_t s : {0x7du, 0x73u, 0x70u, 0x6du, 0x6au})
        {
            r[3].ud[0] = s;
            if (r[4].ud[0] == r[3].ud[0])
            {
                steps = 10;
                goto cloth;
            }
        }
        for (const uint32_t s : {0x7bu, 0x68u, 0x65u})
        {
            r[3].ud[0] = s;
            if (r[4].ud[0] == r[3].ud[0])
            {
                steps = 20;
                goto cloth;
            }
        }
        goto out;
    cloth:
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = sx(0x1defee0);
        r[17].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[4] = r[17];
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kClothStep, steps == 20 ? 0x1dc5564 : 0x1dc55b4)) // CCharacter::ClothStep
            return;
    clothStarted:
        r[16] = {};
        goto clothSteps;
    clothStep:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, kClothStep, steps == 20 ? 0x1dc5580 : 0x1dc55d0))
            return;
    clothStepped:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    clothSteps:
        r[3].ud[0] = sd(r[16].ud[0]) < steps ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, steps == 20 ? 0x1dc5570 : 0x1dc55c0))
                return;
            goto clothStep;
        }
    out:
        f[20] = local(0);
        call.close(0xf0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc50d0, 0x1dc50f0, 0x1dc52b4, 0x1dc52ec, 0x1dc5348, 0x1dc5360, 0x1dc5374, 0x1dc53a0,
                       0x1dc53b8, 0x1dc5400, 0x1dc5414, 0x1dc5448, 0x1dc545c, 0x1dc54b0, 0x1dc5564, 0x1dc5570,
                       0x1dc5580, 0x1dc55b4, 0x1dc55c0, 0x1dc55d0);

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
                           kFptosi = 0x1110b0, kStep = 0x1de1bd0, kKind = 0x1de1b00;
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
        if (r[2].ud[0] != 0)
            goto point;
        w.opBgmStop = 0;
        if (call.callGuest(8, kOpBgmPlay, 0x1db7bec)) // OpBgmPlay
            return;
    played:
        r[2].ud[0] = 1;
        w.opASound[0] = 1;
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
        if (!atStep(kStep, 1))
            goto sectionB;
        if (frame(0x1df36e0, 0x1db7c4c))
            return;
    frameA:
        guard(1, 3);
        if (resting(1))
            goto sectionB;
        if (at(39))
        {
            if (step(false, 0x1c, 0x1db7cb0))
                return;
            goto steppedA;
        }
        if (!at(49))
            goto sectionB;
        if (step(true, 0x1d, 0x1db7d00))
            return;
    steppedA:
        rest(1, 0xa);
    sectionB:
        if (!atStep(kStep, 4))
            goto sectionC;
        if (frame(0x1df36e0, 0x1db7d3c))
            return;
    frameB:
        guard(2, 3);
        if (resting(2))
            goto sectionC;
        if (at(99))
        {
            if (step(true, 0x1c, 0x1db7da0))
                return;
            goto steppedB;
        }
        if (!at(109))
            goto sectionC;
        if (step(false, 0x1d, 0x1db7df0))
            return;
    steppedB:
        rest(2, 0xa);
    sectionC:
        if (!atStep(kStep, 0xa))
            goto sectionD;
        if (frame(0x1df36e0, 0x1db7e2c))
            return;
    frameC:
        guard(3, 3);
        if (resting(3))
            goto sectionD;
        if (at(229))
        {
            if (step(true, 0x1c, 0x1db7e90))
                return;
            goto steppedC;
        }
        if (!at(239))
            goto sectionD;
        if (step(true, 0x1d, 0x1db7ee0))
            return;
    steppedC:
        rest(3, 0xa);
    sectionD:
        if (!atStep(0x1de1b9c, 0xe))
            goto windPan;
        if (frame(0x1df2530, 0x1db7f1c))
            return;
    frameD:
        guard(4, 3);
        if (resting(4))
            goto windPan;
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
        if (!at(302))
            goto windPan;
        if (step(true, 0x1c, 0x1db8020))
            return;
    steppedD:
        rest(4, 5);
    windPan:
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
            goto scene;
        }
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
        r[6].ud[0] = sx(word(call, kKind));
        r[3].ud[0] = 0x2c;
        if (r[6].ud[0] == r[3].ud[0])
            goto scene;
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
    scene:
        guard(8, 3);
        r[1].ud[0] = 0x1de0000;
        r[6].ud[0] = sx(word(call, kKind));
        r[3].ud[0] = 0x2c;
        if (r[6].ud[0] != r[3].ud[0])
            goto notRead;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = sx(0x1e09bc0);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[12] = word(call, r[2].uw[0]);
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
        if (r[2].ud[0] == 0)
            goto notRead;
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
    notRead:
        w.opASound[8] = 0;
    kind:
        guard(9, 3);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kKind));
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
        const auto byte = [&](uint32_t a) -> uint8_t & { return *Ptr<uint8_t>{call.ram, a}; };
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
        word(call, 0x1defeb8) = 0;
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
        word(call, 0x1e2ab28) = 0;
        word(call, 0x1e2ab24) = 0;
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
        byte(call.sp() + 0x118) = 0;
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
        byte(call.sp() + 0x178) = 0;
        if (attr(0x1dfb07c, 0x170, 0x1dba554))
            return;
    set2:
        motion(0x1dfb2b0, 0x41200000, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1dfb07c));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddeab8);
        if (call.callGuest(8, 0x128700, 0x1dba594)) // CFrame::SearchFrame
            return;
    searched:
        if (r[2].ud[0] != 0)
            *Ptr<uint16_t>{call.ram, r[2].uw[0] + 0xb0} = 0;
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
        byte(r[16].uw[0]) = 0;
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
        r[2].ud[0] = sx(0x1e2a320);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1df98f8) = r[2].uw[0];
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
        byte(r[16].uw[0]) = 0;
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
        word(call, kObjAnime + 0x10) = 0;
        r[2].ud[0] = 3;
        word(call, kObjAnime + 0x14) = 3;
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
        word(call, 0x1de1b20) = 0;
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
        const auto byte = [&](uint32_t a) -> uint8_t & { return *Ptr<uint8_t>{call.ram, a}; };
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
            r[25].ud[0] = sx(word(call, r[18].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + off));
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
    copyTex:
        copy32();
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dc491c))
                return;
            goto copyTex;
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
    copyObjects:
        copy32();
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dc4a58))
                return;
            goto copyObjects;
        }
        r[4].ud[0] = sx(call.sp() + 0x210);
        if (call.callGuest(8, kAttrCtor, 0x1dc4a88)) // CFrameAttr::CFrameAttr
            return;
    attrMade:
        r[17].ud[0] = 1;
        byte(call.sp() + 0x21c) = 1;
        goto test;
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
            byte(call.sp() + 0x224) = 1;
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x210);
            r[6].ud[0] = 0x200;
            r[7] = {};
            if (call.callGuest(8, kSetAttr, 0x1dc4b04))
                return;
        }
    hidden:
        r[1].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto frameAttr;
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
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] << 4);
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
        r[2].ud[0] = sx(0x1e1f798 + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(0x1e1f794 + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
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
        f[0] = word(call, r[3].uw[0] + 0xc0);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xbc);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xb8);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc4a98))
                return;
            goto object;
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
        byte(r[16].uw[0]) = 0;
        if (attr(0x1e084bc, 0x1dc4dbc))
            return;
    chara1Attr:
        motion(0x1e086f0, 0x1e10000);
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1e10000;
        byte(0x1e095c6) = 3;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df5750);
        if (pack(0x1dc4e18))
            return;
    chara2:
        byte(r[16].uw[0]) = 0;
        if (attr(0x1df580c, 0x1dc4e38))
            return;
    chara2Attr:
        motion(0x1df5a40, 0x1df0000);
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1e10000;
        byte(0x1e095b5) = 3;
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
        word(call, 0x1de1b20) = 0;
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
    DC_OVERLAY_ROUTINE(title, 0x1dc6d90, "LensFreaProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        const auto texture = [&](uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(0x1c75870);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(0x1ddfe28);
            r[6].ud[0] = sx(0xffffffff);
            return call.callGuest(8, 0x1312d0, ret); // CTextureManager::GetTexture
        };
        switch (call.from)
        {
        case 0x1dc6dc0: goto found;
        case 0x1dc6ddc: goto placed;
        case 0x1dc6df0: goto projected;
        case 0x1dc6e14: goto textured;
        case 0x1dc6e38: goto again;
        case 0x1dc6e54: goto out;
        default: break;
        }
        call.open(0x40, saves);
        r[2].ud[0] = sx(0x1ddb0c0);
        r[3].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(world().opDFlareModel);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfe20);
        if (call.callGuest(8, 0x128700, 0x1dc6dc0)) // CFrame::SearchFrame
            return;
    found:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto out;
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x128d60, 0x1dc6ddc)) // CFrame::GetWorldPosition
            return;
    placed:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6] = {};
        if (call.callGuest(8, 0x12e4e0, 0x1dc6df0)) // MGRotTransPers2D
            return;
    projected:
        if (r[2].ud[0] == 0)
            goto out;
        if (texture(0x1dc6e14))
            return;
    textured:
        if (r[2].ud[0] == 0)
            goto out;
        if (texture(0x1dc6e38))
            return;
    again:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = 0xff;
        r[7] = r[6];
        r[8] = r[6];
        if (call.callGuest(8, 0x158eb0, 0x1dc6e54)) // LensFlare
            return;
    out:
        call.close(0x40, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc6d90, 0x1dc6dc0, 0x1dc6ddc, 0x1dc6df0, 0x1dc6e14, 0x1dc6e38, 0x1dc6e54);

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
                           kFptosi = 0x1110b0, kCopy = 0x121830, kKind = 0x1de1b00;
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
            r[3].ud[0] = sx(0x1e09bc0 + r[4].uw[0]);
            f[1] = word(call, r[3].uw[0]);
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
        r[3].ud[0] = sx(word(call, kKind));
        r[3].ud[0] = sd(r[3].ud[0]) < 58 ? 1 : 0;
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
        r[4].ud[0] = sx(word(call, kKind));
        r[3].ud[0] = 0x46;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.opCSound[2] = 0;
            goto pans;
        }
        r[3].ud[0] = sx(w.opCSound[2]);
        if (r[3].ud[0] != 0)
            goto pans;
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6] = {};
        if (call.callGuest(8, 0x145220, 0x1dbfcfc)) // CSound::SQ_Play
            return;
    sqPlayed:
        r[3].ud[0] = 1;
        w.opCSound[2] = 1;
    pans:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kKind));
        r[1].ud[0] = sd(r[3].ud[0]) < 69 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto pan3;
        if (pan(0x1dda510, 0x20, 0x42480000, 0x43fa0000, true, 0x15, 0x1dbfd5c))
            return;
    pan1:
        if (pan(0x1dda520, 0x30, 0x42480000, 0x43fa0000, false, 0x16, 0x1dbfd94))
            return;
    pan2:
        if (pan(0x1dda530, 0x40, 0x42c80000, 0x43960000, false, 0x18, 0x1dbfdcc))
            return;
    pan3:
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(word(call, kKind));
            r[3].ud[0] = sd(r[3].ud[0]) < 70 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(w.opCSoundFrame + 1);
                w.opCSoundFrame = r[3].uw[0];
            }
        }
        r[16] = {};
        goto cueTest;
    cue:
        r[4].ud[0] = sx(w.opCSoundFrame);
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(0x1dda54c + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[4].ud[0] != r[3].ud[0])
            goto cued;
        r[2].ud[0] = 0x3f800000;
        f[12] = 0x3f800000; // 1.0f
        r[4].ud[0] = sx(0x1dda540 + r[5].uw[0]);
        r[3].ud[0] = sx(0x1dda544 + r[5].uw[0]);
        r[2].ud[0] = sx(0x1dda548 + r[5].uw[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, kOpPlayVolSE, 0x1dbfe6c))
            return;
    cued:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    cueTest:
        r[3].ud[0] = sd(r[16].ud[0]) < 43 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbfe04))
                return;
            goto cue;
        }
        // The first step sound's kind (s0): 0x2C by the dancer's frame at kinds 58 and 67, else 0x28.
        r[16].ud[0] = 0x28;
        r[1].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(word(call, kKind));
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
        r[4].ud[0] = sx(word(call, 0x1de1d70));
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
        r[4].ud[0] = sx(word(call, 0x1de1d70));
        r[3].ud[0] = 5;
        if (r[4].ud[0] != r[3].ud[0])
            goto step2;
        k = 1;
        goto step;
    step2:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1dd4};
        if (r[3].ud[0] == 0)
            goto step3;
        k = 2;
        goto step;
    step3:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[3].ud[0] = 6;
        if (r[4].ud[0] != r[3].ud[0])
            goto out;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = *Ptr<uint8_t>{call.ram, 0x1de1da0};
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
    // camera's sway: at kinds 0x60, 0x61 and 0x64 the wind's speed (0x1E2AC48), at 0x64 by the dancer's frame the
    // reference point shaken (rand % 10 over 2's scale, which grows by 0.5 to 100) and the glow (1) set into three
    // places; then the majin loaded while 0x1DE1C28 is not -1.
    DC_OVERLAY_ROUTINE(title, 0x1dbf300, "OpC_MotionProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kSearch = 0x128700, kMatrix = 0x1281b0, kNormalize = 0x121648, kPosition = 0x138fb0,
                           kRotation = 0x139150, kCloth = 0x138e50, kObjAnime = 0x1661e0, kKind = 0x1de1b00,
                           kPart = 0x1de1b18, kWind = 0x1e2ac90, kWindSpeed = 0x1e2ac48;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto byte = [&](uint32_t a) -> uint8_t & { return *Ptr<uint8_t>{call.ram, a}; };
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
            r[2].ud[0] = sx(r[16].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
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
        r[4].ud[0] = sx(0x1de1b30 + r[3].uw[0]);
        r[4].ud[0] = byte(r[4].uw[0]);
        if (r[4].ud[0] == 0)
            goto motionNext;
        r[4].ud[0] = sx(0x1de1b38 + r[3].uw[0]);
        r[8].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(0xffffffff);
        if (r[8].ud[0] != r[5].ud[0])
        {
            r[5].ud[0] = 0x11b0;
            r[7].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
            r[5].ud[0] = sx(0x1df0224 + r[7].uw[0]);
            r[6].ud[0] = sx(word(call, r[5].uw[0]));
            r[9].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
            r[5].ud[0] = sx(word(call, r[9].uw[0]));
            r[5].ud[0] = sx(r[5].uw[0] << 4);
            r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[5].ud[0] = sx(word(call, r[5].uw[0] + 4));
            r[5].ud[0] = sx(r[5].uw[0] - 1);
            f[0] = r[5].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[5].ud[0] = sx(0x1df01d0 + r[7].uw[0]);
            f[0] = word(call, r[5].uw[0]);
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
        r[4].ud[0] = sx(0x1de1b60 + r[3].uw[0]);
        f[0] = word(call, r[4].uw[0]);
        r[4].ud[0] = 0x11b0;
        r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
        r[4].ud[0] = sx(0x1df01d8 + r[5].uw[0]);
        word(call, r[4].uw[0]) = f[0];
        r[3].ud[0] = sx(0x1de1b34 + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(0x1df0b48 + r[5].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(0x1df0b44 + r[5].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[4].ud[0] = sx(0xbf800000);
        r[3].ud[0] = sx(0x1df0b40 + r[5].uw[0]);
        word(call, r[3].uw[0]) = 0xbf800000; // -1.0f
    motionNext:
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
    chara:
        stride(2, 16, 3);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(0x1de1b30 + r[3].uw[0]);
        r[2].ud[0] = byte(r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto charaNext;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = sx(0x1e0998c);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
        if (call.callGuest(8, kSearch, 0x1dbf4fc)) // CFrame::SearchFrame
            return;
    found:
        if (r[2].ud[0] == 0)
            goto charaNext;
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
        r[2].ud[0] = sx(0x1deffee0);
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
    charaNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    charaTest:
        r[2].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbf4a0))
                return;
            goto chara;
        }
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(0x1de1b64);
        if (r[2].ud[0] == 0)
            goto wind;
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(word(call, 0x1df114c));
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
        r[4].ud[0] = sx(word(call, 0x1df34ac));
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x128560, 0x1dbf640)) // CFrame::SetTransMatrix
            return;
    wind:
        f[0] = gpWord(call, -0x7c34);
        local(0x120) = f[0];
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
        word(call, 0x1dfce08) = kWind;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kWind);
        if (call.callGuest(8, 0x13b530, 0x1dbf6a0)) // CWind::Step
            return;
    windStepped:
        guard(0);
        r[3].ud[0] = sx(w.opCMotion[0]);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kKind));
        if (r[3].ud[0] == r[4].ud[0])
            goto objectsStart;
        w.opCMotion[0] = r[4].uw[0];
        r[3].ud[0] = 0x4d;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x420c0000;
            r[1].ud[0] = 0x1df0000;
            word(call, 0x1df1380) = 0x420c0000; // 35.0f
            goto objectsStart;
        }
        r[3].ud[0] = 0x4c;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x40a00000;
            r[1].ud[0] = 0x1df0000;
            word(call, 0x1df4890) = 0x40a00000; // 5.0f
            r[3].ud[0] = 0x420c0000;
            r[1].ud[0] = 0x1df0000;
            word(call, 0x1df1380) = 0x420c0000;
            goto objectsStart;
        }
        r[3].ud[0] = 0x4b;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x40a00000;
            r[1].ud[0] = 0x1df0000;
            word(call, 0x1df4890) = 0x40a00000;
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
    clothLoop:
        if (cloth(0, 0x1dbf748))
            return;
    clothNext:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    clothTest:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbf734))
                return;
            goto clothLoop;
        }
    objectsStart:
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] != 0)
            goto animes;
        if (anime(0x1e2ab70, 0x1dbf7bc))
            return;
    anime1:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kPart));
        r[3].ud[0] = 7;
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (anime(0x1e2ac00, 0x1dbf7e0))
                return;
            goto animes;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kKind));
        r[1].ud[0] = sd(r[3].ud[0]) < 35 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (anime(0x1e2ac00, 0x1dbf80c))
                return;
        }
    animes:
        r[3].ud[0] = sx(world().opPause);
        if (r[3].ud[0] != 0)
            goto sway;
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kPart));
        r[3].ud[0] = 7;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[16] = {};
            goto obj9Test;
        }
        r[16] = {};
        goto obj5Test;
    obj5:
        if (objects(0x1dbf858))
            return;
    obj5Next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    obj5Test:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbf838))
                return;
            goto obj5;
        }
        if (anime(0x1e2b170, 0x1dbf878))
            return;
        goto sway;
    obj9:
        if (objects(0x1dbf8ac))
            return;
    obj9Next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    obj9Test:
        r[3].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbf88c))
                return;
            goto obj9;
        }
    sway:
        guard(1, 0x3f000000);
        guard(2, 0x40000000);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kKind));
        r[3].ud[0] = 0x64;
        if (r[4].ud[0] == r[3].ud[0])
            goto shake;
        r[3].ud[0] = 0x61;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x40000000;
            w.opCMotion[2] = 0x40000000; // 2.0f
            f[0] = gpWord(call, -0x7c2c);
            r[1].ud[0] = 0x1e30000;
            word(call, kWindSpeed) = f[0];
            goto majin;
        }
        r[3].ud[0] = 0x60;
        if (r[4].ud[0] != r[3].ud[0])
            goto majin;
        f[0] = gpWord(call, -0x7c30);
        r[1].ud[0] = 0x1e30000;
        word(call, kWindSpeed) = f[0];
        goto majin;
    shake:
        r[4].ud[0] = sx(world().opDancerScene);
        r[3].ud[0] = 0x11b0;
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = sx(0x1e09bc0 + r[4].uw[0]);
        f[1] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x43810000;
        f[0] = 0x43810000; // 258.0f
        {
            const bool lt = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(lt);
            if (!lt)
                goto late;
        }
        f[0] = gpWord(call, -0x7d98);
        w.opCMotion[1] = f[0];
        f[0] = gpWord(call, -0x7c28);
        r[1].ud[0] = 0x1e30000;
        word(call, kWindSpeed) = f[0];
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
        f[0] = gpWord(call, -0x7f80);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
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
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = w.opCMotion[2];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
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
        word(call, kWindSpeed) = 0xc1200000; // -10.0f
        r[3].ud[0] = 0x3f800000;
        w.opCGlow = 0x3f800000;
    glow:
        f[0] = w.opCMotion[1];
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0cde8) = f[0];
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1fe4) = f[0];
        r[1].ud[0] = 0x1e00000;
        r[3].ud[0] = sx(word(call, 0x1dfc4b4));
        word(call, r[3].uw[0] + 0x58) = f[0];
    majin:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1c28));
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
    DC_OVERLAY_ROUTINE(title, 0x1dc5b60, "OpD_DrawProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kKind = 0x1de1b00, kStep = 0x1de1b14, kTextures = 0x1c75870, kAmbient = 0x12dd00,
                           kCopy = 0x121830, kSky = 0x1e1f6b0, kCharas = 0x1deffee0, kReload = 0x133070,
                           kGetTexture = 0x1312d0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto byte = [&](uint32_t a) -> uint8_t & { return *Ptr<uint8_t>{call.ram, a}; };
        const auto reload = [&](uint32_t n, uint32_t ret) {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = 0;
            r[6].ud[0] = n;
            return call.callGuest(8, kReload, ret); // CTextureManager::ReloadTexture
        };
        const auto renderInfo = [&](uint32_t depth, uint32_t ret) {
            r[2].ud[0] = depth;
            f[13] = depth;
            r[2].ud[0] = 0xffff;
            f[0] = 0xffff;
            f[14] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1c70000;
            f[12] = word(call, 0x1c756c0);
            return call.callGuest(8, 0x12d6e0, ret); // MGSetRenderInfo
        };
        // A virtual call: entry off of obj's table (+ 0xA0).
        const auto virt = [&](uint32_t off, uint32_t ret) {
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + off));
            return call.callGuest(8, r[25].uw[0], ret);
        };
        const auto defaultAmbient = [&](uint32_t ret) {
            r[2].ud[0] = 0x250000;
            r[4].ud[0] = sx(0x251c00);
            return call.callGuest(8, kAmbient, ret); // MGSetAmbient
        };
        // r[4] = 52 x r[16]; r[3] = the character's on byte.
        const auto charaOn = [&] {
            r[3].ud[0] = sx(r[16].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(0x1de1b30 + r[4].uw[0]);
            r[3].ud[0] = byte(r[3].uw[0]);
        };
        // r[to] = the character r[16] (0x1DEFFEE0 + 0x11B0 each).
        const auto chara = [&](int to) {
            r[2].ud[0] = 0x11b0;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = 0x1df0000;
            r[2].ud[0] = sx(kCharas);
            r[to].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        // A static's first use (word 0; its guard 1).
        const auto guard = [&](int i) {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.opDFadeStarted[i])));
            if (r[3].ud[0] == 0)
            {
                w.opDFade[i] = 0;
                r[3].ud[0] = 1;
                w.opDFadeStarted[i] = 1;
            }
        };
        // The fullscreen rects (at, at + 0x10: 0, 0, 640, 448) and the vif1 packet.
        const auto rects = [&](uint32_t at, uint32_t ret) {
            local(at + 0x10) = 0;
            local(at + 0x14) = 0;
            r[3].ud[0] = 0x280;
            local(at + 0x18) = 0x280;
            r[2].ud[0] = 0x1c0;
            local(at + 0x1c) = 0x1c0;
            local(at) = 0;
            local(at + 4) = 0;
            local(at + 8) = 0x280;
            local(at + 0xc) = 0x1c0;
            return call.callGuest(8, 0x12e280, ret); // GetVif1Packet
        };
        const auto texture = [&](uint32_t name, uint32_t ret) {
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
            r[2].ud[0] = 0x1de0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
            return call.callGuest(8, kGetTexture, ret); // CTextureManager::GetTexture
        };
        const auto sprite = [&](int i, uint32_t at, uint32_t ret) {
            r[8].ud[0] = static_cast<uint8_t>(w.opDFade[i]);
            r[4] = r[16];
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + at);
            r[7].ud[0] = sx(call.sp() + at + 0x10);
            return call.callGuest(8, 0x15c310, ret); // set2DSprite
        };
        uint32_t ret = 0;
        switch (call.from)
        {
        case 0x1dc5c4c: goto cac;
        case 0x1dc5c7c: goto cac;
        case 0x1dc5cac: goto cac;
        case 0x1dc5cd8: goto fog;
        case 0x1dc5d18: goto copied;
        case 0x1dc5d30: goto ambient;
        case 0x1dc5d48: goto sky;
        case 0x1dc5d58: goto f00;
        case 0x1dc5d88: goto bg;
        case 0x1dc5da0: goto objects;
        case 0x1dc5dac: goto dac;
        case 0x1dc5e08: goto e08;
        case 0x1dc5e54: goto e54;
        case 0x1dc5e68: goto e68;
        case 0x1dc5e88: goto e88;
        case 0x1dc5e9c: goto e9c;
        case 0x1dc5eb4: goto eb4;
        case 0x1dc5ec8: goto ec8;
        case 0x1dc5ed4: goto ed4;
        case 0x1dc5ee4: goto ee4;
        case 0x1dc5f00: goto f00;
        case 0x1dc5f1c: goto f1c;
        case 0x1dc5f34: goto f34;
        case 0x1dc5f54: goto f54;
        case 0x1dc5f60: goto f60;
        case 0x1dc5fbc: goto fbc;
        case 0x1dc5fd8: goto fd8;
        case 0x1dc5fe4: goto fe4;
        case 0x1dc600c: goto s600c;
        case 0x1dc6028: goto s6028;
        case 0x1dc6034: goto s6034;
        case 0x1dc6050: goto s6050;
        case 0x1dc60a0: goto s60a0;
        case 0x1dc60cc: goto s60cc;
        case 0x1dc60dc: goto s60dc;
        case 0x1dc6100: goto s6100;
        case 0x1dc6148: goto s6148;
        case 0x1dc6154: goto s6154;
        case 0x1dc6170: goto s6170;
        case 0x1dc6188: goto s6188;
        case 0x1dc61f4: goto s622c;
        case 0x1dc621c: goto s622c;
        case 0x1dc622c: goto s622c;
        case 0x1dc6350: goto s6350;
        case 0x1dc6380: goto s6380;
        case 0x1dc63a0: goto s63a0;
        case 0x1dc63bc: goto s63bc;
        case 0x1dc63e0: goto s63e0;
        case 0x1dc6410: goto s6410;
        case 0x1dc6430: goto s6430;
        case 0x1dc644c: goto s644c;
        case 0x1dc6470: goto s6470;
        case 0x1dc64a0: goto s64a0;
        case 0x1dc64c0: goto s64c0;
        case 0x1dc64dc: goto s64dc;
        case 0x1dc651c: goto s651c;
        case 0x1dc6524: goto out;
        default: break;
        }
        call.open(0xe0, saves);
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = sx(0x1e0998c);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        world().opBScene = r[2].uw[0];
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kKind));
        for (const uint32_t k : {0x7eu, 0x76u, 0x73u})
        {
            r[2].ud[0] = k;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (renderInfo(0x41a00000, 0x1dc5c7c)) // 20.0f
                    return;
                goto cac;
            }
        }
        for (const uint32_t k : {0x7du, 0x7bu, 0x79u, 0x71u, 0x70u, 0x6cu, 0x6bu, 0x6au})
        {
            r[2].ud[0] = k;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (renderInfo(0x3f800000, 0x1dc5c4c)) // 1.0f
                    return;
                goto cac;
            }
        }
        if (renderInfo(0x41000000, 0x1dc5cac)) // 8.0f
            return;
    cac:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, kKind));
        r[1].ud[0] = sd(r[2].ud[0]) < 115 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto d60;
        if (reload(0xb, 0x1dc5cd8))
            return;
    fog:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kStep));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.opDAmbient));
            r[1].ud[0] = sd(r[2].ud[0]) < 127 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                w.opDAmbient = static_cast<int32_t>(r[2].uw[0]);
            }
        }
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x251c00);
        if (call.callGuest(8, kCopy, 0x1dc5d18)) // sceVu0CopyVector
            return;
    copied:
        f[0] = static_cast<uint32_t>(w.opDAmbient);
        f[0] = bozo::ps2f::fromInt(f[0]);
        local(0x4c) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, kAmbient, 0x1dc5d30))
            return;
    ambient:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = sx(kSky);
        if (virt(0x94, 0x1dc5d48))
            return;
    sky:
        if (defaultAmbient(0x1dc5d58))
            return;
        goto f00;
    d60:
        r[2].ud[0] = 0x42480000;
        f[12] = 0x42480000; // 50.0f
        r[2].ud[0] = 0x437f0000;
        f[14] = 0x437f0000; // 255.0f
        r[2].ud[0] = 0x43000000;
        f[15] = 0x43000000; // 128.0f
        r[2].ud[0] = 0x42c80000;
        f[13] = 0x42c80000; // 100.0f
        if (call.callGuest(8, 0x12e090, 0x1dc5d88)) // MGSetBGColor
            return;
    bg:
        if (reload(0xa, 0x1dc5da0))
            return;
    objects:
        r[16].ud[0] = 1;
        goto e0c;
    dac:
        r[2].ud[0] = 8;
        r[1].ud[0] = 0x1c70000;
        if (r[16].ud[0] != r[2].ud[0])
            word(call, 0x1c75860) = 0;
        else
        {
            r[2].ud[0] = 1;
            word(call, 0x1c75860) = 1;
        }
        r[2].ud[0] = 7;
        if (r[16].ud[0] == r[2].ud[0])
            goto e08;
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = sx(kSky);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (virt(0x94, 0x1dc5e08))
            return;
    e08:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    e0c:
        r[2].ud[0] = sd(r[16].ud[0]) < 11 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc5dac))
                return;
            goto dac;
        }
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, kKind));
        r[1].ud[0] = sd(r[2].ud[0]) < 120 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto ee4;
        r[2].ud[0] = 0x1e20000;
        r[16].ud[0] = sx(0x1e1fd40);
        r[4] = r[16];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfd88);
        r[6] = {};
        if (virt(0x90, 0x1dc5e54))
            return;
    e54:
        r[4] = r[16];
        if (virt(0x94, 0x1dc5e68))
            return;
    e68:
        r[4] = r[16];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfd88);
        r[6].ud[0] = 1;
        if (virt(0x90, 0x1dc5e88))
            return;
    e88:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xb0));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfd88);
        if (call.callGuest(8, 0x128700, 0x1dc5e9c)) // CFrame::SearchFrame
            return;
    e9c:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x251c00);
        if (call.callGuest(8, kCopy, 0x1dc5eb4))
            return;
    eb4:
        r[2].ud[0] = 0x428c0000;
        local(0x5c) = 0x428c0000; // 70.0f
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kAmbient, 0x1dc5ec8))
            return;
    ec8:
        r[4] = r[16];
        if (call.callGuest(8, 0x12ed80, 0x1dc5ed4)) // MGDraw
            return;
    ed4:
        if (defaultAmbient(0x1dc5ee4))
            return;
    ee4:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kKind));
        r[2].ud[0] = 0x7c;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x1dc6d90, 0x1dc5f00)) // LensFreaProcess
                return;
        }
    f00:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, kKind));
        r[1].ud[0] = sd(r[2].ud[0]) < 106 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1dc8600, 0x1dc5f1c)) // HamonProcess
                return;
        }
    f1c:
        if (reload(0x16, 0x1dc5f34))
            return;
    f34:
        r[4].ud[0] = sx(call.sp() + 0xd8);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7578)};
        *Ptr<uint64_t>{call.ram, r[4].uw[0]} = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x40;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dc5f54)) // DepthOfField
            return;
    f54:
        r[16] = {};
        goto s6038;
    f60:
        r[3].ud[0] = 0x16;
        if (r[16].ud[0] == r[3].ud[0])
            goto s6034;
        r[3].ud[0] = 5;
        if (r[16].ud[0] == r[3].ud[0])
            goto s6034;
        charaOn();
        if (r[3].ud[0] == 0)
            goto s6034;
        if (reload(0x17, 0x1dc5fbc))
            return;
    fbc:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfde8);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x1dc5fd8))
            return;
    fd8:
        r[4].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x28};
        if (call.callGuest(8, 0x1308a0, 0x1dc5fe4)) // MGBeginDrawShadow
            return;
    fe4:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] == 0)
        {
            chara(4);
            if (call.callGuest(8, 0x138c90, 0x1dc600c)) // CCharacter::ShadowStep
                return;
        }
    s600c:
        chara(4);
        if (call.callGuest(8, 0x139700, 0x1dc6028)) // CCharacter::DrawShadow
            return;
    s6028:
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dc6034)) // MGEndDrawShadow
            return;
    s6034:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    s6038:
        r[3].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc5f60))
                return;
            goto f60;
        }
        r[16] = {};
        goto s618c;
    s6050:
        charaOn();
        if (r[3].ud[0] == 0)
            goto s6188;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = sx(0x1e095b0);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(byte(r[2].uw[0]))));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0;
        if (call.callGuest(8, kReload, 0x1dc60a0))
            return;
    s60a0:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto s60dc;
        chara(17);
        r[4] = r[17];
        if (call.callGuest(8, 0x138530, 0x1dc60cc)) // CCharacter::Step
            return;
    s60cc:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x138e50, 0x1dc60dc)) // CCharacter::ClothStep
            return;
    s60dc:
        r[2].ud[0] = 8;
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0xb;
            if (r[16].ud[0] != r[2].ud[0])
                goto s6100;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x1dc8930, 0x1dc6100)) // FaceChange
            return;
    s6100:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kKind));
        r[2].ud[0] = sd(r[3].ud[0]) < 111 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto s6154;
        r[1].ud[0] = sd(r[3].ud[0]) < 114 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto s6154;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = sx(0x1defff9c);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, kCopy, 0x1dc6148))
            return;
    s6148:
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1dc68f0, 0x1dc6154)) // RollLight
            return;
    s6154:
        chara(4);
        if (call.callGuest(8, 0x139310, 0x1dc6170)) // CCharacter::Draw
            return;
    s6170:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(0x251b80);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = sx(0x251bc0);
        if (call.callGuest(8, 0x12dc20, 0x1dc6188)) // MGSetPLight
            return;
    s6188:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    s618c:
        r[3].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc6050))
                return;
            goto s6050;
        }
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kKind));
        r[3].ud[0] = 0x71;
        if (r[4].ud[0] == r[3].ud[0])
            goto prism;
        r[3].ud[0] = 0x70;
        if (r[4].ud[0] == r[3].ud[0])
            goto prism;
        r[3].ud[0] = 0x77;
        if (r[4].ud[0] == r[3].ud[0])
            goto king4;
        r[3].ud[0] = 0x76;
        if (r[4].ud[0] == r[3].ud[0])
            goto king4;
        r[3].ud[0] = 0x6f;
        if (r[4].ud[0] != r[3].ud[0])
            goto s622c;
        r[2].ud[0] = 0x40000000;
        f[12] = 0x40000000; // 2.0f
        ret = 0x1dc61f4;
        goto king;
    king4:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b24));
        if (r[3].ud[0] != 0)
            goto s622c;
        r[2].ud[0] = 0x40800000;
        f[12] = 0x40800000; // 4.0f
        ret = 0x1dc621c;
    king:
        if (call.callGuest(8, 0x1dc6c70, ret)) // EffectSeireiKing
            return;
        goto s622c;
    prism:
        if (call.callGuest(8, 0x1dc6540, 0x1dc622c)) // EffectAtraPrizum
            return;
    s622c:
        guard(0);
        guard(1);
        guard(2);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kStep));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x80;
            w.opDFade[0] = 0x80;
        }
        else
        {
            r[3].ud[0] = sx(w.opDFade[0]);
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 2);
                w.opDFade[0] = r[3].uw[0];
            }
        }
        for (int i = 1; i < 3; ++i)
        {
            r[3].ud[0] = static_cast<uint32_t>(i + 2);
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(w.opDFade[i]);
                r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] + 2);
                    w.opDFade[i] = r[3].uw[0];
                }
            }
            else
            {
                r[3].ud[0] = sx(w.opDFade[i]);
                if (sd(r[3].ud[0]) > 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - (i == 1 ? 2 : 1));
                    w.opDFade[i] = r[3].uw[0];
                }
            }
        }
        r[3].ud[0] = sx(w.opDFade[0]);
        if (r[3].ud[0] == 0)
            goto s63bc;
        if (reload(5, 0x1dc6350))
            return;
    s6350:
        if (rects(0x70, 0x1dc6380))
            return;
    s6380:
        if (texture(0x1ddfdf8, 0x1dc63a0))
            return;
    s63a0:
        if (sprite(0, 0x70, 0x1dc63bc))
            return;
    s63bc:
        r[3].ud[0] = sx(w.opDFade[1]);
        if (r[3].ud[0] == 0)
            goto s644c;
        if (reload(5, 0x1dc63e0))
            return;
    s63e0:
        if (rects(0x90, 0x1dc6410))
            return;
    s6410:
        if (texture(0x1ddfe00, 0x1dc6430))
            return;
    s6430:
        if (sprite(1, 0x90, 0x1dc644c))
            return;
    s644c:
        r[3].ud[0] = sx(w.opDFade[2]);
        if (r[3].ud[0] == 0)
            goto s64dc;
        if (reload(6, 0x1dc6470))
            return;
    s6470:
        if (rects(0xb0, 0x1dc64a0))
            return;
    s64a0:
        if (texture(0x1ddfe08, 0x1dc64c0))
            return;
    s64c0:
        if (sprite(2, 0xb0, 0x1dc64dc))
            return;
    s64dc:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kStep));
        r[3].ud[0] = 6;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 5;
            if (r[4].ud[0] != r[3].ud[0])
                goto out;
        }
        if (reload(7, 0x1dc651c))
            return;
    s651c:
        if (call.callGuest(8, 0x1dc6e70, 0x1dc6524)) // Setsumei
            return;
    out:
        call.close(0xe0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc5b60, 0x1dc5c4c, 0x1dc5c7c, 0x1dc5cac, 0x1dc5cd8, 0x1dc5d18, 0x1dc5d30, 0x1dc5d48,
                       0x1dc5d58, 0x1dc5d88, 0x1dc5da0, 0x1dc5dac, 0x1dc5e08, 0x1dc5e54, 0x1dc5e68, 0x1dc5e88,
                       0x1dc5e9c, 0x1dc5eb4, 0x1dc5ec8, 0x1dc5ed4, 0x1dc5ee4, 0x1dc5f00, 0x1dc5f1c, 0x1dc5f34,
                       0x1dc5f54, 0x1dc5f60, 0x1dc5fbc, 0x1dc5fd8, 0x1dc5fe4, 0x1dc600c, 0x1dc6028, 0x1dc6034,
                       0x1dc6050, 0x1dc60a0, 0x1dc60cc, 0x1dc60dc, 0x1dc6100, 0x1dc6148, 0x1dc6154, 0x1dc6170,
                       0x1dc6188, 0x1dc61f4, 0x1dc621c, 0x1dc622c, 0x1dc6350, 0x1dc6380, 0x1dc63a0, 0x1dc63bc,
                       0x1dc63e0, 0x1dc6410, 0x1dc6430, 0x1dc644c, 0x1dc6470, 0x1dc64a0, 0x1dc64c0, 0x1dc64dc,
                       0x1dc651c, 0x1dc6524);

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
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + off));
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
        word(call, r[16].uw[0]) = 0xa;
        r[17].ud[0] = sx(call.sp() + 0x48);
        word(call, r[17].uw[0]) = 0;
        if (pack(0x1ddf028, 0x1dbd3d4))
            return;
    d3d4:
        r[18].ud[0] = sx(call.sp() + 0x4c);
        word(call, r[18].uw[0]) = r[2].uw[0];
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
        word(call, 0x1defe68) = 0;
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
        word(call, 0x1de1b20) = 0;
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
        constexpr uint32_t kKind = 0x1de1b00, kCamera = 0x1e095e0, kRand = 0x1046f8, kAtan2 = 0x11dd40,
                           kRotation = 0x139150, kPosition = 0x138fb0, kCharas = 0x1deffee0, kLoad = 0x1de1c68;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto byte = [&](uint32_t a) -> uint8_t & { return *Ptr<uint8_t>{call.ram, a}; };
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
            f[12] = word(call, 0x1c756c0);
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
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x41200000;
            f[0] = 0x41200000; // 10.0f
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[0] = local(at);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            local(at) = f[0];
        };
        // r[4] = the character r[16] (0x1DEFFEE0 + 0x11B0 each), r[3] its offset.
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
            r[4].ud[0] = sx(0x1df0b44 + r[5].uw[0]);
            word(call, r[4].uw[0]) = frame;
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
        r[3].ud[0] = sx(word(call, kKind));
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
            goto d70;
        }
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
    d70:
        r[5] = {};
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kKind));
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
            goto e5c;
        }
        r[3].ud[0] = 0x12;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = sx(world().opDancerScene);
            r[3].ud[0] = 0x11b0;
            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[3].ud[0] = 0x1e10000;
            r[3].ud[0] = sx(0x1e09bc0 + r[4].uw[0]);
            f[1] = word(call, r[3].uw[0]);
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
    e5c:
        if (r[5].ud[0] == 0)
            goto f64;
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
    f64:
        r[16] = {};
        goto f94;
    f70:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = sx(0x1e1c520);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1661e0, 0x1db6f90)) // ObjAnimePlay
            return;
    f90:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    f94:
        r[3].ud[0] = sx(world().opObjAnimeCount);
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db6f70))
                return;
            goto f70;
        }
        r[3] = {};
        goto e1bc;
    fb0:
        times52(4, 3, 4);
        r[5].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de1b30 + r[4].uw[0]);
        r[5].ud[0] = byte(r[5].uw[0]);
        if (r[5].ud[0] == 0)
            goto e1b8;
        r[5].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1de1b38 + r[4].uw[0]);
        r[9].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (r[9].ud[0] != r[6].ud[0])
        {
            r[6].ud[0] = 0x11b0;
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[6].uw[0]);
            r[6].ud[0] = 0x1df0000;
            r[6].ud[0] = sx(0x1df0224 + r[8].uw[0]);
            r[7].ud[0] = sx(word(call, r[6].uw[0]));
            r[6].ud[0] = 0x1de0000;
            r[6].ud[0] = sx(0x1de1b34);
            r[10].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
            r[6].ud[0] = sx(word(call, r[10].uw[0]));
            r[6].ud[0] = sx(r[6].uw[0] << 4);
            r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
            r[6].ud[0] = sx(word(call, r[6].uw[0] + 4));
            r[6].ud[0] = sx(r[6].uw[0] - 1);
            f[0] = r[6].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[6].ud[0] = 0x1df0000;
            r[6].ud[0] = sx(0x1df01d0 + r[8].uw[0]);
            f[0] = word(call, r[6].uw[0]);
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
        r[5].ud[0] = sx(0x1de1b60 + r[4].uw[0]);
        f[1] = word(call, r[5].uw[0]);
        r[5].ud[0] = 0x11b0;
        r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
        r[6].ud[0] = 0x1df0000;
        r[6].ud[0] = sx(0x1df01d8 + r[5].uw[0]);
        word(call, r[6].uw[0]) = f[1];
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
                word(call, r[4].uw[0]) = r[6].uw[0];
                blend(0);
                goto e1b8;
            }
        }
        r[7].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df0b48);
        r[8].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = sx(word(call, r[8].uw[0]));
        if (r[7].ud[0] == r[4].ud[0])
        {
            word(call, r[8].uw[0]) = r[7].uw[0];
            blend(0);
            goto e1b8;
        }
        r[4].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df0224 + r[5].uw[0]);
        r[6].ud[0] = sx(r[7].uw[0] << 4);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[4].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(0x1df01d0 + r[5].uw[0]);
        word(call, r[4].uw[0]) = f[0];
        word(call, r[8].uw[0]) = r[7].uw[0];
        r[6].ud[0] = 4;
        blend(4);
    e1b8:
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    e1bc:
        r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db6fb0))
                return;
            goto fb0;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = byte(kLoad);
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
    e228:
        times52(3, 16, 4);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(0x1de1b30 + r[4].uw[0]);
        r[3].ud[0] = byte(r[3].uw[0]);
        if (r[3].ud[0] == 0)
            goto e534;
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(0x1de1b40 + r[4].uw[0]);
        r[3].ud[0] = byte(r[3].uw[0]);
        if (r[3].ud[0] == 0)
            goto e534;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = sx(0x1e0998c);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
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
        if (r[16].ud[0] != r[2].ud[0])
            goto e32c;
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
        goto e408;
    e32c:
        r[2].ud[0] = 5;
        if (r[16].ud[0] != r[2].ud[0])
            goto e3cc;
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
        goto rotate;
    e3cc:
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
    rotate:
        if (call.callGuest(8, kRotation, ret))
            return;
    e408:
        r[2].ud[0] = 2;
        if (r[16].ud[0] != r[2].ud[0])
            goto e50c;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, kKind));
        r[2].ud[0] = 0x24;
        if (r[3].ud[0] != r[2].ud[0])
            goto e50c;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = sx(0x1df01d0 + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x159;
        f[0] = 0x159;
        f[0] = bozo::ps2f::fromInt(f[0]);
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
                f[0] = gpWord(call, -0x7f80);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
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
    e50c:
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
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db7228))
                return;
            goto e228;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = byte(kLoad);
        if (r[3].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1db75d0, 0x1db755c)) // MoveDancers
                return;
        }
    e55c:
        r[16] = {};
        goto e5a8;
    e568:
        times52(3, 16, 4);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(0x1de1b58 + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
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
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db7568))
                return;
            goto e568;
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
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[17].ud[0] = sx(call.sp() + 0x80);
        word(call, r[17].uw[0]) = 0;
        r[18].ud[0] = sx(call.sp() + 0x84);
        word(call, r[18].uw[0]) = 0;
        r[19].ud[0] = sx(call.sp() + 0x88);
        word(call, r[19].uw[0]) = 0;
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
        word(call, r[20].uw[0]) = 0x11;
        r[21].ud[0] = sx(call.sp() + 0x78);
        word(call, r[21].uw[0]) = 0;
        if (pack(0x1ddf068, 0x1dbde38))
            return;
    de38:
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x11;
        word(call, r[17].uw[0]) = 0x11;
        word(call, r[18].uw[0]) = 0;
        if (pack(0x1ddf0e8, 0x1dbde60))
            return;
    de60:
        word(call, r[19].uw[0]) = r[2].uw[0];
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
        word(call, 0x1defe68) = 0;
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
        word(call, 0x1dfc460) = 0x41200000; // 10.0f
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfc468) = f[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfc474) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfc478) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = sx(0x1e2ac90);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfce08) = 0x1e2ac90; // its wind
        if (pack(0x1ddf118, 0x1dbdf64))
            return;
    df64:
        local(0x70) = r[2].uw[0];
        r[2].ud[0] = 3;
        word(call, r[20].uw[0]) = 3;
        word(call, r[21].uw[0]) = 0;
        if (pack(0x1ddf128, 0x1dbdf8c))
            return;
    df8c:
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[5].ud[0] = 3;
        word(call, r[17].uw[0]) = 3;
        word(call, r[18].uw[0]) = 0;
        word(call, r[19].uw[0]) = 0;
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
        word(call, r[20].uw[0]) = 0xe;
        word(call, r[21].uw[0]) = 0;
        word(call, r[16].uw[0]) = 0;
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
    e3a4:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 4);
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
        r[2].ud[0] = sx(0x1e2acc0);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5] = r[18];
        if (call.callGuest(8, kInitAnime, 0x1dbe48c))
            return;
    e48c:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    e490:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbe3a4))
                return;
            goto e3a4;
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
        r[4].ud[0] = sx(word(call, 0x1e2ace0));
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
        word(call, 0x1de1b20) = 0;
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
        const auto byte = [&](uint32_t a) -> uint8_t & { return *Ptr<uint8_t>{call.ram, a}; };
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
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + slot));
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc41b4))
                return;
            goto del;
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
        word(call, r[18].uw[0]) = 1;
        r[19].ud[0] = sx(call.sp() + 0x58);
        word(call, r[19].uw[0]) = 0;
        if (packFile(0x1ddfbb8, 0x1dc4358))
            return;
    file1b:
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[5].ud[0] = 1;
        local(0x60) = 1;
        local(0x64) = 0;
        word(call, r[17].uw[0]) = 0;
        if (block(0x1dc4380))
            return;
    loaded1:
        if (packFile(0x1ddfbc8, 0x1dc4398))
            return;
    file2:
        local(0x50) = r[2].uw[0];
        r[5].ud[0] = 2;
        word(call, r[18].uw[0]) = 2;
        word(call, r[19].uw[0]) = 0;
        word(call, r[16].uw[0]) = 0;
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
        at(0x1e1f798) = 0;
        at(0x1e1f794) = 0;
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
        f[0] = gpWord(call, -0x7d74);
        at(0x1e2d2c4) = f[0];
        f[0] = gpWord(call, -0x7c58);
        at(0x1e2d2c8) = f[0];
        f[0] = gpWord(call, -0x7c54);
        at(0x1e2d2cc) = f[0];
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
        byte(r[16].uw[0]) = 0;
        if (attr(0x1df8d1c, 0xc0, 0x1dc45a0))
            return;
    set1:
        r[2].ud[0] = 0x42700000;
        at(0x1df8f50) = 0x42700000; // 60.0f
        f[0] = gpWord(call, kBlend);
        at(0x1df8f58) = f[0];
        at(0x1df8f64) = 0;
        at(0x1df8f68) = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = sx(hi(0x1e095b8));
        byte(0x1e095b8) = 1;
        if (pack(0x1dfc170, 0x1ddfc28, 0x1dc45fc))
            return;
    chara2:
        byte(r[16].uw[0]) = 0;
        if (attr(0x1dfc22c, 0xc0, 0x1dc461c))
            return;
    set2:
        r[2].ud[0] = 0x42960000;
        at(0x1dfc460) = 0x42960000; // 75.0f
        f[0] = gpWord(call, kBlend);
        at(0x1dfc468) = f[0];
        r[2].ud[0] = 1;
        at(0x1dfc474) = 1;
        at(0x1dfc478) = 1;
        r[1].ud[0] = sx(hi(0x1e095bb));
        byte(0x1e095bb) = 1;
        if (pack(0x1e07250, 0x1ddfc38, 0x1dc4678))
            return;
    chara3:
        r[4].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, kAttrCtor, 0x1dc4684))
            return;
    attr3:
        byte(call.sp() + 0x128) = 0;
        if (attr(0x1e0730c, 0x120, 0x1dc46a4))
            return;
    set3:
        r[2].ud[0] = 0x3f800000;
        at(0x1e07540) = 0x3f800000; // 1.0f
        f[0] = gpWord(call, kBlend);
        at(0x1e07548) = f[0];
        at(0x1e07554) = 0;
        at(0x1e07558) = 0;
        r[2].ud[0] = 2;
        r[1].ud[0] = sx(hi(0x1e095c5));
        byte(0x1e095c5) = 2;
        if (pack(0x1e2d2e0, 0x1ddfc48, 0x1dc4700))
            return;
    chara4:
        r[4].ud[0] = sx(call.sp() + 0x180);
        if (call.callGuest(8, kAttrCtor, 0x1dc470c))
            return;
    attr4:
        byte(call.sp() + 0x188) = 0;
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
    copy2:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dc47f8))
                return;
            goto copy2;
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
    ripple:
        r[4].ud[0] = sx(0u - r[5].uw[0]);
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(0x1e2e5d0 + r[6].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        f[0] = r[5].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7c4c);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x43000000;
        f[0] = 0x43000000; // 128.0f
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[3].ud[0] = sx(0x1e2e620 + r[6].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    rippleTest:
        r[3].ud[0] = sd(r[5].ud[0]) < 20 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc4844))
                return;
            goto ripple;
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
    DC_OVERLAY_ROUTINE(title, 0x1db59d0, "OpA_DrawProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1db5a0c: goto L1db5a0c;
        case 0x1db5a1c: goto L1db5a1c;
        case 0x1db5a34: goto L1db5a34;
        case 0x1db5a48: goto L1db5a48;
        case 0x1db5a84: goto L1db5a84;
        case 0x1db5aa4: goto L1db5aa4;
        case 0x1db5b08: goto L1db5b08;
        case 0x1db5b18: goto L1db5b18;
        case 0x1db5b24: goto L1db5b24;
        case 0x1db5b8c: goto L1db5b8c;
        case 0x1db5b98: goto L1db5b98;
        case 0x1db5bc0: goto L1db5bc0;
        case 0x1db5bdc: goto L1db5bdc;
        case 0x1db5bf0: goto L1db5bf0;
        case 0x1db5c04: goto L1db5c04;
        case 0x1db5b30: goto L1db5b30;
        case 0x1db5c40: goto L1db5c40;
        case 0x1db5c5c: goto L1db5c5c;
        case 0x1db5cc4: goto L1db5cc4;
        case 0x1db5dd8: goto L1db5dd8;
        case 0x1db5e30: goto L1db5e30;
        case 0x1db5e54: goto L1db5e54;
        case 0x1db5e64: goto L1db5e64;
        case 0x1db5e7c: goto L1db5e7c;
        case 0x1db5e90: goto L1db5e90;
        case 0x1db5f88: goto L1db5f88;
        case 0x1db5f98: goto L1db5f98;
        case 0x1db6000: goto L1db6000;
        case 0x1db600c: goto L1db600c;
        case 0x1db6018: goto L1db6018;
        case 0x1db6028: goto L1db6028;
        case 0x1db6030: goto L1db6030;
        case 0x1db6058: goto L1db6058;
        case 0x1db6080: goto L1db6080;
        case 0x1db60a8: goto L1db60a8;
        case 0x1db60b4: goto L1db60b4;
        case 0x1db60c4: goto L1db60c4;
        case 0x1db60cc: goto L1db60cc;
        case 0x1db6208: goto L1db6208;
        case 0x1db6244: goto L1db6244;
        case 0x1db6250: goto L1db6250;
        case 0x1db625c: goto L1db625c;
        case 0x1db6264: goto L1db6264;
        case 0x1db61c0: goto L1db61c0;
        case 0x1db6284: goto L1db6284;
        case 0x1db628c: goto L1db628c;
        case 0x1db62a4: goto L1db62a4;
        case 0x1db62d8: goto L1db62d8;
        case 0x1db62f4: goto L1db62f4;
        case 0x1db6304: goto L1db6304;
        case 0x1db63c4: goto L1db63c4;
        case 0x1db6310: goto L1db6310;
        case 0x1db63e0: goto L1db63e0;
        case 0x1db6440: goto L1db6440;
        case 0x1db646c: goto L1db646c;
        case 0x1db64ac: goto L1db64ac;
        case 0x1db64b8: goto L1db64b8;
        case 0x1db64e4: goto L1db64e4;
        case 0x1db64fc: goto L1db64fc;
        case 0x1db650c: goto L1db650c;
        case 0x1db651c: goto L1db651c;
        case 0x1db652c: goto L1db652c;
        case 0x1db6538: goto L1db6538;
        case 0x1db6558: goto L1db6558;
        case 0x1db6574: goto L1db6574;
        case 0x1db6624: goto L1db6624;
        case 0x1db66b0: goto L1db66b0;
        case 0x1db66d8: goto L1db66d8;
        default: break;
        }
        call.open(0xd0, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1db5a0c))
            return;
    L1db5a0c:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        if (call.callGuest(8, 0x1439c0, 0x1db5a1c))
            return;
    L1db5a1c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xb;
        if (call.callGuest(8, 0x133070, 0x1db5a34))
            return;
    L1db5a34:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1db5a48;
        if (call.callGuest(8, 0x1db82d0, 0x1db5a48))
            return;
    L1db5a48:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x2c;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db5a98;
        r[2].ud[0] = sd(r[3].ud[0]) < 15 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1db5a74;
        r[2].ud[0] = sd(r[3].ud[0]) < 39 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1db5a84;
    L1db5a74:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1db5a84))
            return;
    L1db5a84:
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd664c) = 0;
        w.opAFogWait = 0;
        goto L1db5b24;
    L1db5a98:
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x12dd30, 0x1db5aa4))
            return;
    L1db5aa4:
        r[2].ud[0] = sx(w.opAFogWait);
        r[1].ud[0] = sd(r[2].ud[0]) < 701 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1db5af0;
        r[1].ud[0] = 0x1dd0000;
        f[1] = word(call, 0x1dd664c);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1db5af8;
        }
        f[0] = gpWord(call, -0x7f80);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd664c) = f[0];
        goto L1db5af8;
    L1db5af0:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opAFogWait = r[2].uw[0];
    L1db5af8:
        r[2].ud[0] = 0x1dd0000;
        r[4].ud[0] = 0x1dd6640;
        if (call.callGuest(8, 0x12dd00, 0x1db5b08))
            return;
    L1db5b08:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x1439c0, 0x1db5b18))
            return;
    L1db5b18:
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x12dd00, 0x1db5b24))
            return;
    L1db5b24:
        r[16] = {};
        goto L1db5c08;
    L1db5b30:
        r[2].ud[0] = 1;
        if (r[16].ud[0] == r[2].ud[0])
            goto L1db5c04;
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b30;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = byte(call, r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto L1db5c04;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e095b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1db5b8c))
            return;
    L1db5b8c:
        r[4] = r[16];
        if (call.callGuest(8, 0x1db87d0, 0x1db5b98)) // FaceChange__Fi
            return;
    L1db5b98:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1db5bc0;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x138530, 0x1db5bc0))
            return;
    L1db5bc0:
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x139310, 0x1db5bdc))
            return;
    L1db5bdc:
        r[2].ud[0] = 2;
        if (r[16].ud[0] != r[2].ud[0])
            goto L1db5bf0;
        if (call.callGuest(8, 0x1db79b0, 0x1db5bf0)) // ShisaiShadow__Fv
            return;
    L1db5bf0:
        r[2].ud[0] = 3;
        if (r[16].ud[0] != r[2].ud[0])
            goto L1db5c04;
        if (call.callGuest(8, 0x1db78e0, 0x1db5c04)) // ShogunShadow__Fv
            return;
    L1db5c04:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1db5c08:
        r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db5b30))
                return;
            goto L1db5b30;
        }
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de1b64);
        if (r[2].ud[0] == 0)
            goto L1db5e54;
        r[1].ud[0] = 0x1e10000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1e095b1)));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1db5c40))
            return;
    L1db5c40:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1db5c5c;
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df1090;
        if (call.callGuest(8, 0x138530, 0x1db5c5c))
            return;
    L1db5c5c:
        r[2].ud[0] = sb(w.opALightSet);
        if (r[2].ud[0] != 0)
            goto L1db5c74;
        w.opALight = 0;
        r[2].ud[0] = 1;
        w.opALightSet = static_cast<uint8_t>(r[2].uw[0]);
    L1db5c74:
        r[2].ud[0] = sb(w.opAFogSet);
        if (r[2].ud[0] != 0)
            goto L1db5c8c;
        w.opAFog = 0;
        r[2].ud[0] = 1;
        w.opAFogSet = static_cast<uint8_t>(r[2].uw[0]);
    L1db5c8c:
        r[2].ud[0] = sb(w.opALightWaitSet);
        if (r[2].ud[0] != 0)
            goto L1db5ca4;
        w.opALightWait = 0;
        r[2].ud[0] = 1;
        w.opALightWaitSet = static_cast<uint8_t>(r[2].uw[0]);
    L1db5ca4:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x11;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db5e38;
        r[3] = {};
        goto L1db5d60;
    L1db5cc4:
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251bc0;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[1] = w.opALight;
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1db5cfc;
        }
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f670;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = f[1];
    L1db5cfc:
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251bc4;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1db5d2c;
        }
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f674;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = f[1];
    L1db5d2c:
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251bc8;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1db5d5c;
        }
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f678;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = f[1];
    L1db5d5c:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1db5d60:
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db5cc4))
                return;
            goto L1db5cc4;
        }
        r[2].ud[0] = sx(w.opALightWait);
        r[1].ud[0] = sd(r[2].ud[0]) < 181 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1db5db8;
        f[1] = w.opALight;
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1db5dc0;
        }
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.opALight = f[0];
        goto L1db5dc0;
    L1db5db8:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opALightWait = r[2].uw[0];
    L1db5dc0:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251b80;
        r[2].ud[0] = 0x1e20000;
        r[5].ud[0] = 0x1e1f670;
        if (call.callGuest(8, 0x12dc20, 0x1db5dd8))
            return;
    L1db5dd8:
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6650;
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        f[1] = w.opAFog;
        word(call, call.sp() + 0x7c) = f[1];
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1db5e24;
        }
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.opAFog = f[0];
    L1db5e24:
        r[4].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x12dd00, 0x1db5e30))
            return;
    L1db5e30:
        goto L1db5e44;
    L1db5e38:
        w.opAFog = 0;
        w.opALight = 0;
        w.opALightWait = 0;
    L1db5e44:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df1090;
        if (call.callGuest(8, 0x139310, 0x1db5e54))
            return;
    L1db5e54:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x12dd00, 0x1db5e64))
            return;
    L1db5e64:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251b80;
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251bc0;
        if (call.callGuest(8, 0x12dc20, 0x1db5e7c))
            return;
    L1db5e7c:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x121830, 0x1db5e90))
            return;
    L1db5e90:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x2c;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db5f18;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e09bc0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x43790000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db5f20;
        }
        f[1] = w.opAShade;
        f[0] = gpWord(call, -0x7d64);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        w.opAShade = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1db5f08;
        }
        w.opAShade = 0;
    L1db5f08:
        f[0] = w.opAShade;
        word(call, call.sp() + 0x8c) = f[0];
        goto L1db5f20;
    L1db5f18:
        r[2].ud[0] = 0x42fe0000;
        w.opAShade = r[2].uw[0];
    L1db5f20:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de1c68);
        if (r[2].ud[0] == 0)
            goto L1db5fd4;
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1db5fd4;
        f[1] = w.opAExtraFrames;
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db5f78;
        }
        r[2].ud[0] = 0x43f00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db5f98;
        }
    L1db5f78:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df6900;
        if (call.callGuest(8, 0x138530, 0x1db5f88))
            return;
    L1db5f88:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df7ab0;
        if (call.callGuest(8, 0x138530, 0x1db5f98))
            return;
    L1db5f98:
        f[1] = w.opAExtraFrames;
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        w.opAExtraFrames = f[1];
        r[2].ud[0] = 0x2710;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db5fd4;
        }
        w.opAExtraFrames = f[0];
    L1db5fd4:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de1c68);
        if (r[2].ud[0] == 0)
            goto L1db6030;
        r[1].ud[0] = 0x1e10000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1e095b6)));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1db6000))
            return;
    L1db6000:
        r[4].ud[0] = 6;
        if (call.callGuest(8, 0x1db87d0, 0x1db600c)) // FaceChange__Fi
            return;
    L1db600c:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x12dd00, 0x1db6018))
            return;
    L1db6018:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df6900;
        if (call.callGuest(8, 0x139310, 0x1db6028))
            return;
    L1db6028:
        if (call.callGuest(8, 0x1db7760, 0x1db6030)) // ReaderShadow__Fv
            return;
    L1db6030:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de1c9c);
        if (r[2].ud[0] == 0)
            goto L1db6274;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 6;
        if (call.callGuest(8, 0x133070, 0x1db6058))
            return;
    L1db6058:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df7ab0;
        r[1].ud[0] = 0x1e20000;
        f[12] = word(call, 0x1e1e060);
        r[1].ud[0] = 0x1e20000;
        f[13] = word(call, 0x1e1e064);
        r[1].ud[0] = 0x1e20000;
        f[14] = word(call, 0x1e1e068);
        if (call.callGuest(8, 0x138fb0, 0x1db6080))
            return;
    L1db6080:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df7ab0;
        r[1].ud[0] = 0x1e20000;
        f[12] = word(call, 0x1e1e290);
        r[1].ud[0] = 0x1e20000;
        f[13] = word(call, 0x1e1e294);
        r[1].ud[0] = 0x1e20000;
        f[14] = word(call, 0x1e1e298);
        if (call.callGuest(8, 0x139150, 0x1db60a8))
            return;
    L1db60a8:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x12dd00, 0x1db60b4))
            return;
    L1db60b4:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df7ab0;
        if (call.callGuest(8, 0x139310, 0x1db60c4))
            return;
    L1db60c4:
        if (call.callGuest(8, 0x1db7820, 0x1db60cc)) // DancerShadow__Fv
            return;
    L1db60cc:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x2d;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db61a4;
        r[2].ud[0] = 0x2b;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db6198;
        r[2].ud[0] = 0x27;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db618c;
        r[2].ud[0] = 0xa;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db6180;
        r[2].ud[0] = 9;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db6174;
        r[2].ud[0] = 8;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db6168;
        r[2].ud[0] = 7;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db615c;
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db6150;
        if (r[3].ud[0] == 0)
            goto L1db6144;
        goto L1db61b0;
    L1db6144:
        r[16].ud[0] = 0x1c;
        goto L1db61b4;
    L1db6150:
        r[16].ud[0] = 0x1e;
        goto L1db61b4;
    L1db615c:
        r[16].ud[0] = 0x1e;
        goto L1db61b4;
    L1db6168:
        r[16].ud[0] = 0x1e;
        goto L1db61b4;
    L1db6174:
        r[16].ud[0] = 0x19;
        goto L1db61b4;
    L1db6180:
        r[16].ud[0] = 0xf;
        goto L1db61b4;
    L1db618c:
        r[16].ud[0] = 0x1e;
        goto L1db61b4;
    L1db6198:
        r[16].ud[0] = 0x1e;
        goto L1db61b4;
    L1db61a4:
        r[16].ud[0] = 0xe;
        goto L1db61b4;
    L1db61b0:
        r[16].ud[0] = 0x23;
    L1db61b4:
        r[17].ud[0] = 1;
        goto L1db6268;
    L1db61c0:
        r[1].ud[0] = 0x1df0000;
        r[18].ud[0] = sx(word(call, 0x1df7b6c));
        r[19].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e060;
        r[5].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e064;
        r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e068;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[4] = r[18];
        f[12] = word(call, r[5].uw[0]);
        f[13] = word(call, r[3].uw[0]);
        f[14] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x127e80, 0x1db6208))
            return;
    L1db6208:
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e290;
        r[5].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e294;
        r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e298;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[4] = r[18];
        f[12] = word(call, r[5].uw[0]);
        f[13] = word(call, r[3].uw[0]);
        f[14] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x128dc0, 0x1db6244))
            return;
    L1db6244:
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x12dd00, 0x1db6250))
            return;
    L1db6250:
        r[4] = r[18];
        if (call.callGuest(8, 0x12ed80, 0x1db625c))
            return;
    L1db625c:
        if (call.callGuest(8, 0x1db7820, 0x1db6264)) // DancerShadow__Fv
            return;
    L1db6264:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1db6268:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db61c0))
                return;
            goto L1db61c0;
        }
    L1db6274:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x12dd00, 0x1db6284))
            return;
    L1db6284:
        if (call.callGuest(8, 0x12e280, 0x1db628c))
            return;
    L1db628c:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1db62a4))
            return;
    L1db62a4:
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        world().opBScene = r[2].uw[0];
        r[2].ud[0] = sx(world().opBScene);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1db62d8))
            return;
    L1db62d8:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1db62f4;
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e020;
        if (call.callGuest(8, 0x1616f0, 0x1db62f4))
            return;
    L1db62f4:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e020;
        if (call.callGuest(8, 0x1617c0, 0x1db6304))
            return;
    L1db6304:
        r[16] = {};
        goto L1db63c8;
    L1db6310:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d728;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[3] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d724;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[2] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d720;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1e20000;
        word(call, 0x1e1e040) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[2]);
        r[1].ud[0] = 0x1e20000;
        word(call, 0x1e1e044) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        r[1].ud[0] = 0x1e20000;
        word(call, 0x1e1e048) = f[0];
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e20000;
        word(call, 0x1e1e04c) = r[2].uw[0];
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1e020;
        r[5].ud[0] = 1;
        r[6] = r[5];
        r[2].ud[0] = 0x1e10000;
        r[7].ud[0] = 0x1e095e0;
        r[8].ud[0] = sx(call.sp() + 0x90);
        f[12] = word(call, r[3].uw[0]);
        r[9].ud[0] = 0xf;
        if (call.callGuest(8, 0x161ac0, 0x1db63c4))
            return;
    L1db63c4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1db63c8:
        r[2].ud[0] = sx(world().opObjCount);
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db6310))
                return;
            goto L1db6310;
        }
        if (call.callGuest(8, 0x1db6710, 0x1db63e0))
            return;
    L1db63e0:
        r[2].ud[0] = sb(w.opATitleScaleSet);
        if (r[2].ud[0] != 0)
            goto L1db63fc;
        r[2].ud[0] = 0x44800000;
        w.opATitleScale = r[2].uw[0];
        r[2].ud[0] = 1;
        w.opATitleScaleSet = static_cast<uint8_t>(r[2].uw[0]);
    L1db63fc:
        r[2].ud[0] = sb(w.opATitleGrowingSet);
        if (r[2].ud[0] != 0)
            goto L1db6414;
        w.opATitleGrowing = 0;
        r[2].ud[0] = 1;
        w.opATitleGrowingSet = static_cast<uint8_t>(r[2].uw[0]);
    L1db6414:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b14));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db6600;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x133070, 0x1db6440))
            return;
    L1db6440:
        f[20] = w.opATitleScale;
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1db646c))
            return;
    L1db646c:
        r[16] = r[2];
        if (sd(r[16].ud[0]) >= 0)
            goto L1db647c;
        r[16] = {};
    L1db647c:
        word(call, call.sp() + 0xb0) = 0;
        word(call, call.sp() + 0xb4) = 0;
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0xb8) = r[2].uw[0];
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[21] = bozo::fadd(call.ctx, f[0], f[20]);
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1db64ac))
            return;
    L1db64ac:
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1db64b8))
            return;
    L1db64b8:
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fsub(call.ctx, f[0], f[20]);
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x1db64e4))
            return;
    L1db64e4:
        r[2].ud[0] = 0x43880000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1db64fc))
            return;
    L1db64fc:
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x1db650c))
            return;
    L1db650c:
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1db651c))
            return;
    L1db651c:
        word(call, call.sp() + 0xa8) = r[2].uw[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1db652c))
            return;
    L1db652c:
        word(call, call.sp() + 0xac) = r[2].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1db6538))
            return;
    L1db6538:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddddb0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1db6558))
            return;
    L1db6558:
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[17];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x15c310, 0x1db6574))
            return;
    L1db6574:
        r[2].ud[0] = sx(w.opATitleGrowing);
        if (r[2].ud[0] != 0)
            goto L1db65bc;
        f[2] = w.opATitleScale;
        r[2].ud[0] = 0x40000000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[2], f[1]);
        f[0] = bozo::fsub(call.ctx, f[2], f[0]);
        w.opATitleScale = f[0];
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1db660c;
        }
        r[2].ud[0] = 1;
        w.opATitleGrowing = r[2].uw[0];
        goto L1db660c;
    L1db65bc:
        f[1] = w.opATitleScale;
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        w.opATitleScale = f[1];
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db660c;
        }
        w.opATitleGrowing = 0;
        goto L1db660c;
    L1db6600:
        r[2].ud[0] = 0x44800000;
        w.opATitleScale = r[2].uw[0];
        w.opATitleGrowing = 0;
    L1db660c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1db6624))
            return;
    L1db6624:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b00));
        r[3].ud[0] = 0x19;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db6690;
        r[3].ud[0] = 0x18;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db6690;
        r[3].ud[0] = 0xa;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db6690;
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db6690;
        r[3].ud[0] = 0x2f;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db66d8;
        r[3].ud[0] = 0x2d;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db66d8;
        r[3].ud[0] = 0x2b;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db66d8;
        if (r[4].ud[0] == 0)
            goto L1db66d8;
        goto L1db66b8;
    L1db6690:
        r[4].ud[0] = sx(call.sp() + 0xcc);
        f[0] = gpWord(call, -0x75a8);
        word(call, r[4].uw[0]) = f[0];
        r[5].ud[0] = 1;
        r[6].ud[0] = 0x38;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1db66b0))
            return;
    L1db66b0:
        goto L1db66d8;
    L1db66b8:
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[2].ud[0] = dword(call, call.gpRelative(-0x75a0));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x28;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1db66d8))
            return;
    L1db66d8:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db59d0, 0x1db5a0c, 0x1db5a1c, 0x1db5a34, 0x1db5a48, 0x1db5a84, 0x1db5aa4, 0x1db5b08,
                              0x1db5b18, 0x1db5b24, 0x1db5b8c, 0x1db5b98, 0x1db5bc0, 0x1db5bdc, 0x1db5bf0, 0x1db5c04,
                              0x1db5b30, 0x1db5c40, 0x1db5c5c, 0x1db5cc4, 0x1db5dd8, 0x1db5e30, 0x1db5e54, 0x1db5e64,
                              0x1db5e7c, 0x1db5e90, 0x1db5f88, 0x1db5f98, 0x1db6000, 0x1db600c, 0x1db6018, 0x1db6028,
                              0x1db6030, 0x1db6058, 0x1db6080, 0x1db60a8, 0x1db60b4, 0x1db60c4, 0x1db60cc, 0x1db6208,
                              0x1db6244, 0x1db6250, 0x1db625c, 0x1db6264, 0x1db61c0, 0x1db6284, 0x1db628c, 0x1db62a4,
                              0x1db62d8, 0x1db62f4, 0x1db6304, 0x1db63c4, 0x1db6310, 0x1db63e0, 0x1db6440, 0x1db646c,
                              0x1db64ac, 0x1db64b8, 0x1db64e4, 0x1db64fc, 0x1db650c, 0x1db651c, 0x1db652c, 0x1db6538,
                              0x1db6558, 0x1db6574, 0x1db6624, 0x1db66b0, 0x1db66d8);

    // void OPMdsLoad(): the opening's scene list (0x1E12440, 256 bytes an entry, its first float the tag) read: each
    // tag (the ids at 0x1DD5DD8.., gp - 0x75B8) sets its values: the camera, the screen, the fog and its colour, the
    // lights, the characters and objects loaded (0x125EF0 into the lists at 0x1E1A450 and 0x1E1AF40), their
    // motions, the frame tables (0x1E0E610, 0x1E0E710), the effects and the light table (0x1E1DEA0). The words it
    // alone writes left guest RAM for the native world (world.h: opMds...); most of them nothing ever reads.
    DC_OVERLAY_ROUTINE(title, 0x1db2930, "OPMdsLoad__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1db2970: goto L1db2970;
        case 0x1db297c: goto L1db297c;
        case 0x1db29d0: goto L1db29d0;
        case 0x1db29f0: goto L1db29f0;
        case 0x1db2a0c: goto L1db2a0c;
        case 0x1db2a24: goto L1db2a24;
        case 0x1db2a44: goto L1db2a44;
        case 0x1db2a5c: goto L1db2a5c;
        case 0x1db2ad8: goto L1db2ad8;
        case 0x1db2af8: goto L1db2af8;
        case 0x1db2b14: goto L1db2b14;
        case 0x1db2b90: goto L1db2b90;
        case 0x1db2c74: goto L1db2c74;
        case 0x1db2c94: goto L1db2c94;
        case 0x1db2cb0: goto L1db2cb0;
        case 0x1db2ccc: goto L1db2ccc;
        case 0x1db2ce4: goto L1db2ce4;
        case 0x1db2d14: goto L1db2d14;
        case 0x1db2d6c: goto L1db2d6c;
        case 0x1db2d8c: goto L1db2d8c;
        case 0x1db2ddc: goto L1db2ddc;
        case 0x1db2e2c: goto L1db2e2c;
        case 0x1db2e7c: goto L1db2e7c;
        case 0x1db2e90: goto L1db2e90;
        case 0x1db2eb0: goto L1db2eb0;
        case 0x1db2f00: goto L1db2f00;
        case 0x1db2f50: goto L1db2f50;
        case 0x1db2fa0: goto L1db2fa0;
        case 0x1db2fb8: goto L1db2fb8;
        case 0x1db2ff0: goto L1db2ff0;
        case 0x1db3010: goto L1db3010;
        case 0x1db3068: goto L1db3068;
        case 0x1db3128: goto L1db3128;
        case 0x1db313c: goto L1db313c;
        case 0x1db319c: goto L1db319c;
        case 0x1db31b0: goto L1db31b0;
        case 0x1db31cc: goto L1db31cc;
        case 0x1db31e8: goto L1db31e8;
        case 0x1db31fc: goto L1db31fc;
        case 0x1db3208: goto L1db3208;
        case 0x1db3220: goto L1db3220;
        case 0x1db32a0: goto L1db32a0;
        case 0x1db32bc: goto L1db32bc;
        case 0x1db32d8: goto L1db32d8;
        case 0x1db3310: goto L1db3310;
        case 0x1db3330: goto L1db3330;
        case 0x1db33b0: goto L1db33b0;
        case 0x1db33cc: goto L1db33cc;
        case 0x1db33e8: goto L1db33e8;
        case 0x1db3408: goto L1db3408;
        case 0x1db34b8: goto L1db34b8;
        case 0x1db34e0: goto L1db34e0;
        case 0x1db3508: goto L1db3508;
        case 0x1db3530: goto L1db3530;
        case 0x1db3558: goto L1db3558;
        case 0x1db35a8: goto L1db35a8;
        case 0x1db35c4: goto L1db35c4;
        case 0x1db35e0: goto L1db35e0;
        case 0x1db35f4: goto L1db35f4;
        case 0x1db3614: goto L1db3614;
        case 0x1db3634: goto L1db3634;
        case 0x1db3644: goto L1db3644;
        case 0x1db3660: goto L1db3660;
        case 0x1db36cc: goto L1db36cc;
        case 0x1db3748: goto L1db3748;
        case 0x1db375c: goto L1db375c;
        case 0x1db3778: goto L1db3778;
        case 0x1db3794: goto L1db3794;
        case 0x1db37a8: goto L1db37a8;
        case 0x1db37c8: goto L1db37c8;
        case 0x1db3810: goto L1db3810;
        case 0x1db3824: goto L1db3824;
        case 0x1db3838: goto L1db3838;
        case 0x1db3898: goto L1db3898;
        case 0x1db38b4: goto L1db38b4;
        case 0x1db38c8: goto L1db38c8;
        case 0x1db38e8: goto L1db38e8;
        case 0x1db3908: goto L1db3908;
        case 0x1db3918: goto L1db3918;
        case 0x1db3940: goto L1db3940;
        case 0x1db39bc: goto L1db39bc;
        case 0x1db3a38: goto L1db3a38;
        case 0x1db3a8c: goto L1db3a8c;
        case 0x1db3a9c: goto L1db3a9c;
        case 0x1db3a4c: goto L1db3a4c;
        case 0x1db3af8: goto L1db3af8;
        case 0x1db3b14: goto L1db3b14;
        case 0x1db3b38: goto L1db3b38;
        case 0x1db3b9c: goto L1db3b9c;
        case 0x1db3bbc: goto L1db3bbc;
        case 0x1db3bcc: goto L1db3bcc;
        case 0x1db3be0: goto L1db3be0;
        case 0x1db3c08: goto L1db3c08;
        case 0x1db3c18: goto L1db3c18;
        case 0x1db3b7c: goto L1db3b7c;
        case 0x1db3c90: goto L1db3c90;
        case 0x1db3d0c: goto L1db3d0c;
        case 0x1db3d18: goto L1db3d18;
        case 0x1db3d50: goto L1db3d50;
        case 0x1db3d64: goto L1db3d64;
        case 0x1db3dc4: goto L1db3dc4;
        case 0x1db3de0: goto L1db3de0;
        case 0x1db3df4: goto L1db3df4;
        case 0x1db3e14: goto L1db3e14;
        case 0x1db3e30: goto L1db3e30;
        case 0x1db3e40: goto L1db3e40;
        case 0x1db3e68: goto L1db3e68;
        case 0x1db3ee4: goto L1db3ee4;
        case 0x1db3f60: goto L1db3f60;
        case 0x1db3fb4: goto L1db3fb4;
        case 0x1db3fc4: goto L1db3fc4;
        case 0x1db3f74: goto L1db3f74;
        case 0x1db4020: goto L1db4020;
        case 0x1db403c: goto L1db403c;
        case 0x1db4060: goto L1db4060;
        case 0x1db40c4: goto L1db40c4;
        case 0x1db40e4: goto L1db40e4;
        case 0x1db40f4: goto L1db40f4;
        case 0x1db4108: goto L1db4108;
        case 0x1db4130: goto L1db4130;
        case 0x1db4140: goto L1db4140;
        case 0x1db40a4: goto L1db40a4;
        case 0x1db41b8: goto L1db41b8;
        case 0x1db4234: goto L1db4234;
        case 0x1db4240: goto L1db4240;
        case 0x1db4278: goto L1db4278;
        case 0x1db4294: goto L1db4294;
        case 0x1db42b0: goto L1db42b0;
        case 0x1db42c4: goto L1db42c4;
        case 0x1db42d8: goto L1db42d8;
        case 0x1db4340: goto L1db4340;
        case 0x1db43b8: goto L1db43b8;
        case 0x1db43d8: goto L1db43d8;
        case 0x1db43f4: goto L1db43f4;
        case 0x1db4410: goto L1db4410;
        case 0x1db4424: goto L1db4424;
        case 0x1db4430: goto L1db4430;
        case 0x1db4498: goto L1db4498;
        case 0x1db4510: goto L1db4510;
        case 0x1db4534: goto L1db4534;
        case 0x1db4564: goto L1db4564;
        case 0x1db4590: goto L1db4590;
        case 0x1db46a4: goto L1db46a4;
        case 0x1db46cc: goto L1db46cc;
        case 0x1db46f0: goto L1db46f0;
        case 0x1db479c: goto L1db479c;
        case 0x1db47c8: goto L1db47c8;
        case 0x1db29a8: goto L1db29a8;
        default: break;
        }
        call.open(0x430, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x127d40, 0x1db2970))
            return;
    L1db2970:
        r[4].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x127d40, 0x1db297c))
            return;
    L1db297c:
        r[3].ud[0] = 0x41a00000;
        word(call, call.sp() + 0x114) = r[3].uw[0];
        r[3].ud[0] = 1;
        byte(call, call.sp() + 0x118) = static_cast<uint8_t>(r[3].uw[0]);
        r[30].ud[0] = sx(call.sp() + 0x11b);
        byte(call, r[30].uw[0]) = static_cast<uint8_t>(0);
        w.opMdsListA = 0;
        w.opMdsListB = 0;
        r[16] = {};
        goto L1db47e0;
    L1db29a8:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5ed0));
        r[20].ud[0] = sx(r[16].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12440;
        r[21].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[20] = word(call, r[21].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db29d0))
            return;
    L1db29d0:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2a10;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db29f0))
            return;
    L1db29f0:
        w.opMdsTagED0[0] = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db2a0c))
            return;
    L1db2a0c:
        w.opMdsTagED0[1] = r[2].uw[0];
    L1db2a10:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5eb8));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2a24))
            return;
    L1db2a24:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2a48;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db2a44))
            return;
    L1db2a44:
        w.opMdsTagEB8 = r[2].uw[0];
    L1db2a48:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5ea0));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2a5c))
            return;
    L1db2a5c:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2ac4;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd6130) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd6134) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd6138) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd613c) = f[0];
    L1db2ac4:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5e70));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2ad8))
            return;
    L1db2ad8:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2b7c;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db2af8))
            return;
    L1db2af8:
        w.opMdsTagE70[0] = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db2b14))
            return;
    L1db2b14:
        w.opMdsTagE70[1] = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        w.opMdsTagE70[2] = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        w.opMdsTagE70[3] = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        w.opMdsTagE70[4] = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        w.opMdsTagE70[5] = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        w.opMdsTagE70[6] = f[0];
    L1db2b7c:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5e30));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2b90))
            return;
    L1db2b90:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2c60;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = 0x40000000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[2] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
        f[3] = f[2] ^ 0x80000000;
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5c0) = f[3];
        f[1] = f[0] ^ 0x80000000;
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5c8) = f[1];
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5d0) = f[2];
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5d8) = f[1];
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5e0) = f[3];
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5e8) = f[0];
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5f0) = f[2];
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e5f8) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e600) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e604) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        word(call, 0x1e0e608) = f[0];
        r[2].ud[0] = 1;
        w.opMdsTagE30Set = r[2].uw[0];
    L1db2c60:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5e50));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2c74))
            return;
    L1db2c74:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2cd0;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2c94))
            return;
    L1db2c94:
        w.opMdsTagE50[0] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2cb0))
            return;
    L1db2cb0:
        w.opMdsTagE50[1] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2ccc))
            return;
    L1db2ccc:
        w.opMdsTagE50[2] = static_cast<uint8_t>(r[2].uw[0]);
    L1db2cd0:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5de8));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2ce4))
            return;
    L1db2ce4:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2d00;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        w.opMdsTagDE8 = f[0];
    L1db2d00:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5dd8));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2d14))
            return;
    L1db2d14:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2d58;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1db2d50;
        }
        byte(call, r[30].uw[0]) = static_cast<uint8_t>(0);
        goto L1db2d58;
    L1db2d50:
        r[2].ud[0] = 1;
        byte(call, r[30].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
    L1db2d58:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5da0));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2d6c))
            return;
    L1db2d6c:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2e7c;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2d8c))
            return;
    L1db2d8c:
        if (sd(r[2].ud[0]) < 0)
            goto L1db2da8;
        f[0] = r[2].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
        goto L1db2dc4;
    L1db2da8:
        r[3].ud[0] = sx(r[2].uw[0] >> 1);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        f[0] = r[3].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
        f[21] = bozo::fadd(call.ctx, f[21], f[21]);
    L1db2dc4:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2ddc))
            return;
    L1db2ddc:
        if (sd(r[2].ud[0]) < 0)
            goto L1db2df8;
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        goto L1db2e14;
    L1db2df8:
        r[3].ud[0] = sx(r[2].uw[0] >> 1);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        f[0] = r[3].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        f[20] = bozo::fadd(call.ctx, f[20], f[20]);
    L1db2e14:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2e2c))
            return;
    L1db2e2c:
        if (sd(r[2].ud[0]) < 0)
            goto L1db2e48;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        goto L1db2e64;
    L1db2e48:
        r[3].ud[0] = sx(r[2].uw[0] >> 1);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        f[0] = r[3].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        f[14] = bozo::fadd(call.ctx, f[14], f[14]);
    L1db2e64:
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        f[12] = f[21];
        f[13] = f[20];
        if (call.callGuest(8, 0x12e090, 0x1db2e7c))
            return;
    L1db2e7c:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5dc0));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db2e90))
            return;
    L1db2e90:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2fa0;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2eb0))
            return;
    L1db2eb0:
        if (sd(r[2].ud[0]) < 0)
            goto L1db2ecc;
        f[0] = r[2].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
        goto L1db2ee8;
    L1db2ecc:
        r[3].ud[0] = sx(r[2].uw[0] >> 1);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        f[0] = r[3].uw[0];
        f[21] = bozo::ps2f::fromInt(f[0]);
        f[21] = bozo::fadd(call.ctx, f[21], f[21]);
    L1db2ee8:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2f00))
            return;
    L1db2f00:
        if (sd(r[2].ud[0]) < 0)
            goto L1db2f1c;
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        goto L1db2f38;
    L1db2f1c:
        r[3].ud[0] = sx(r[2].uw[0] >> 1);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        f[0] = r[3].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        f[20] = bozo::fadd(call.ctx, f[20], f[20]);
    L1db2f38:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db2f50))
            return;
    L1db2f50:
        if (sd(r[2].ud[0]) < 0)
            goto L1db2f6c;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        goto L1db2f88;
    L1db2f6c:
        r[3].ud[0] = sx(r[2].uw[0] >> 1);
        r[2].ud[0] = r[2].ud[0] & 0x1;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        f[0] = r[3].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        f[14] = bozo::fadd(call.ctx, f[14], f[14]);
    L1db2f88:
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        f[12] = f[21];
        f[13] = f[20];
        if (call.callGuest(8, 0x12e090, 0x1db2fa0))
            return;
    L1db2fa0:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5d88));
        f[20] = word(call, r[21].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2fb8))
            return;
    L1db2fb8:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db2fdc;
        r[2].ud[0] = 1;
        byte(call, call.sp() + 0x11d) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        word(call, call.sp() + 0x120) = f[0];
    L1db2fdc:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5d60));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db2ff0))
            return;
    L1db2ff0:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db3128;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db3010))
            return;
    L1db3010:
        r[17] = r[2];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        word(call, call.sp() + 0x380) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[22].ud[0] = sx(call.sp() + 0x384);
        word(call, r[22].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[19].ud[0] = sx(call.sp() + 0x388);
        word(call, r[19].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x380);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1db3068))
            return;
    L1db3068:
        f[0] = word(call, call.sp() + 0x380);
        r[3].ud[0] = sx(r[17].uw[0] - 0x1);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251b80;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        f[0] = word(call, r[22].uw[0]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251b90;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        f[0] = word(call, r[19].uw[0]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251ba0;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251bc0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251bc4;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x251bc8;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251b80;
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251bc0;
        if (call.callGuest(8, 0x12dc20, 0x1db3128))
            return;
    L1db3128:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5d40));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db313c))
            return;
    L1db313c:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db319c;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x250000;
        word(call, 0x251c00) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x250000;
        word(call, 0x251c04) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x250000;
        word(call, 0x251c08) = f[0];
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x12dd00, 0x1db319c))
            return;
    L1db319c:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5ce8));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db31b0))
            return;
    L1db31b0:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db320c;
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db31cc))
            return;
    L1db31cc:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x1052f0, 0x1db31e8))
            return;
    L1db31e8:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db31fc))
            return;
    L1db31fc:
        r[4].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x127800, 0x1db3208))
            return;
    L1db3208:
        w.opMdsBuffer = r[2].uw[0];
    L1db320c:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5d10));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db3220))
            return;
    L1db3220:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db3318;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd5c30) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd5c34) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd5c38) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd5c3c) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db32a0))
            return;
    L1db32a0:
        w.opFogColour[0] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db32bc))
            return;
    L1db32bc:
        w.opFogColour[1] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db32d8))
            return;
    L1db32d8:
        w.opFogColour[2] = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        f[12] = word(call, 0x1dd5c30);
        r[1].ud[0] = 0x1dd0000;
        f[13] = word(call, 0x1dd5c34);
        r[4].ud[0] = w.opFogColour[0];
        r[5].ud[0] = w.opFogColour[1];
        r[6].ud[0] = w.opFogColour[2];
        r[1].ud[0] = 0x1dd0000;
        f[14] = word(call, 0x1dd5c38);
        r[1].ud[0] = 0x1dd0000;
        f[15] = word(call, 0x1dd5c3c);
        if (call.callGuest(8, 0x12e010, 0x1db3310))
            return;
    L1db3310:
        r[2].ud[0] = 1;
        byte(call, call.sp() + 0x11c) = static_cast<uint8_t>(r[2].uw[0]);
    L1db3318:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5e00));
        f[20] = word(call, r[21].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db3330))
            return;
    L1db3330:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db33f4;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd6120) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd6124) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd6128) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[1].ud[0] = 0x1dd0000;
        word(call, 0x1dd612c) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db33b0))
            return;
    L1db33b0:
        w.opMdsTagE00[0] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db33cc))
            return;
    L1db33cc:
        w.opMdsTagE00[1] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db33e8))
            return;
    L1db33e8:
        w.opMdsTagE00[2] = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        byte(call, call.sp() + 0x11c) = static_cast<uint8_t>(r[2].uw[0]);
    L1db33f4:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5f20));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db3408))
            return;
    L1db3408:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db3594;
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(world().opScriptEntries);
        r[17].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0e810;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0e814;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0e818;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0e81c;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db34b8))
            return;
    L1db34b8:
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e820;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db34e0))
            return;
    L1db34e0:
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e821;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db3508))
            return;
    L1db3508:
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e822;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db3530))
            return;
    L1db3530:
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e824;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12460;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x111140, 0x1db3558))
            return;
    L1db3558:
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e828;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12464;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0e82c;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = sx(world().opScriptEntries);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        world().opScriptEntries = r[2].uw[0];
    L1db3594:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5c80));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db35a8))
            return;
    L1db35a8:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db3748;
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db35c4))
            return;
    L1db35c4:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x1052f0, 0x1db35e0))
            return;
    L1db35e0:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db35f4))
            return;
    L1db35f4:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1db3614))
            return;
    L1db3614:
        r[18] = r[2];
        r[23] = r[18];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db3634))
            return;
    L1db3634:
        r[4] = r[18];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db3644))
            return;
    L1db3644:
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1ba30;
        r[5] = r[18];
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x1438f0, 0x1db3660))
            return;
    L1db3660:
        r[19] = r[2];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12450;
        r[4].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = 0x41200000;
        f[1] = r[3].uw[0];
        f[0] = word(call, r[4].uw[0]);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e1244c;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12448;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x390) = f[0];
        word(call, call.sp() + 0x394) = f[2];
        word(call, call.sp() + 0x398) = f[3];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x390);
        r[25].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1db36cc))
            return;
    L1db36cc:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[2] = gpWord(call, -0x7f50);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43340000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[13] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[14] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x3a0) = f[12];
        word(call, call.sp() + 0x3a4) = f[13];
        word(call, call.sp() + 0x3a8) = f[14];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x3a0);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1db3748))
            return;
    L1db3748:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5d00));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db375c))
            return;
    L1db375c:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db3810;
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db3778))
            return;
    L1db3778:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x1052f0, 0x1db3794))
            return;
    L1db3794:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db37a8))
            return;
    L1db37a8:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1db37c8))
            return;
    L1db37c8:
        w.opMdsModel = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1db3810;
        }
        r[4].ud[0] = sx(w.opMdsModel);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db3810))
            return;
    L1db3810:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5cb0));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db3824))
            return;
    L1db3824:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db3d3c;
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[4].ud[0] = 3;
    L1db3838:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db3838))
                return;
            goto L1db3838;
        }
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12460;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1db3a40;
        }
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db3898))
            return;
    L1db3898:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x1052f0, 0x1db38b4))
            return;
    L1db38b4:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db38c8))
            return;
    L1db38c8:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1db38e8))
            return;
    L1db38e8:
        r[18] = r[2];
        r[23] = r[18];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db3908))
            return;
    L1db3908:
        r[4] = r[18];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db3918))
            return;
    L1db3918:
        r[5].ud[0] = sx(w.opMdsListA);
        r[2].ud[0] = sx(r[5].uw[0] + 0x1);
        w.opMdsListA = r[2].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        r[6] = r[18];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1db3940))
            return;
    L1db3940:
        r[19] = r[2];
        r[3].ud[0] = 1;
        word(call, r[2].uw[0] + 0xe8) = r[3].uw[0];
        r[3].ud[0] = 5;
        word(call, r[2].uw[0] + 0xe4) = r[3].uw[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12450;
        r[4].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = 0x41200000;
        f[1] = r[3].uw[0];
        f[0] = word(call, r[4].uw[0]);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e1244c;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12448;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x3b0) = f[0];
        word(call, call.sp() + 0x3b4) = f[2];
        word(call, call.sp() + 0x3b8) = f[3];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x3b0);
        r[25].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1db39bc))
            return;
    L1db39bc:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[2] = gpWord(call, -0x7f50);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43340000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[13] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[14] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x3c0) = f[12];
        word(call, call.sp() + 0x3c4) = f[13];
        word(call, call.sp() + 0x3c8) = f[14];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x3c0);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1db3a38))
            return;
    L1db3a38:
        goto L1db3d0c;
    L1db3a40:
        r[17] = {};
        goto L1db3ad0;
    L1db3a4c:
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[22].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[22].uw[0])));
        if (r[2].ud[0] == 0)
            goto L1db3ab8;
        r[2].ud[0] = sx(r[17].uw[0] << 7);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[19].ud[0] = sx(r[2].uw[0] + 0x170);
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db3a8c))
            return;
    L1db3a8c:
        r[4] = r[19];
        r[5] = r[22];
        if (call.callGuest(8, 0x1052f0, 0x1db3a9c))
            return;
    L1db3a9c:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1a440;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[19].uw[0];
        goto L1db3acc;
    L1db3ab8:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1a440;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
    L1db3acc:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1db3ad0:
        r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db3a4c))
                return;
            goto L1db3a4c;
        }
        r[4].ud[0] = sx(call.sp() + 0x370);
        r[2].ud[0] = 0x1e20000;
        r[5].ud[0] = 0x1e1a440;
        r[6].ud[0] = sx(world().readBuffer);
        r[7] = {};
        if (call.callGuest(8, 0x1277f0, 0x1db3af8))
            return;
    L1db3af8:
        r[5].ud[0] = sx(w.opMdsListA);
        r[2].ud[0] = sx(r[5].uw[0] + 0x1);
        w.opMdsListA = r[2].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a450;
        if (call.callGuest(8, 0x143980, 0x1db3b14))
            return;
    L1db3b14:
        r[19] = r[2];
        r[3].ud[0] = 1;
        word(call, r[2].uw[0] + 0xe8) = r[3].uw[0];
        word(call, r[2].uw[0] + 0xe4) = r[3].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1a468;
        r[3] = {};
        goto L1db3b58;
    L1db3b38:
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6130;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1db3b58:
        r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db3b38))
                return;
            goto L1db3b38;
        }
        word(call, r[4].uw[0] + 0x10) = 0;
        r[2].ud[0] = 3;
        word(call, r[4].uw[0] + 0x14) = r[2].uw[0];
        r[17] = {};
        goto L1db3c1c;
    L1db3b7c:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[22].ud[0] = sx(r[2].uw[0] + 0x370);
        r[4] = r[19];
        r[5].ud[0] = sx(word(call, r[22].uw[0]));
        r[6] = r[17];
        if (call.callGuest(8, 0x1570c0, 0x1db3b9c))
            return;
    L1db3b9c:
        r[4].ud[0] = sx(word(call, r[22].uw[0]));
        if (r[4].ud[0] == 0)
            goto L1db3c18;
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db3bbc))
            return;
    L1db3bbc:
        r[4].ud[0] = sx(word(call, r[22].uw[0]));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db3bcc))
            return;
    L1db3bcc:
        r[4] = r[18];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e8;
        if (call.callGuest(8, 0x128700, 0x1db3be0))
            return;
    L1db3be0:
        r[22] = r[2];
        if (r[22].ud[0] == 0)
            goto L1db3c18;
        r[6].ud[0] = 1;
        half(call, call.sp() + 0x160) = static_cast<uint16_t>(r[6].uw[0]);
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db3c08))
            return;
    L1db3c08:
        r[4] = r[22];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db3c18))
            return;
    L1db3c18:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1db3c1c:
        r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db3b7c))
                return;
            goto L1db3b7c;
        }
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x3d0) = f[0];
        word(call, call.sp() + 0x3d4) = f[2];
        word(call, call.sp() + 0x3d8) = f[3];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x3d0);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1db3c90))
            return;
    L1db3c90:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[2] = gpWord(call, -0x7f50);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43340000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[13] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[14] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x3e0) = f[12];
        word(call, call.sp() + 0x3e4) = f[13];
        word(call, call.sp() + 0x3e8) = f[14];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x3e0);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1db3d0c))
            return;
    L1db3d0c:
        r[8].ud[0] = sx(call.sp() + 0xb0);
        r[7].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 3;
    L1db3d18:
        lq(call.ram, r[8].uw[0], &r[3]);
        lq(call.ram, (r[8].uw[0] + 0x10), &r[2]);
        r[8].ud[0] = sx(r[8].uw[0] + 0x20);
        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
        sq(call.ram, r[7].uw[0], &r[3]);
        sq(call.ram, (r[7].uw[0] + 0x10), &r[2]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        if (sd(r[6].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db3d18))
                return;
            goto L1db3d18;
        }
    L1db3d3c:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5ee0));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db3d50))
            return;
    L1db3d50:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db4264;
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[4].ud[0] = 3;
    L1db3d64:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db3d64))
                return;
            goto L1db3d64;
        }
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12460;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1db3f68;
        }
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db3dc4))
            return;
    L1db3dc4:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x1052f0, 0x1db3de0))
            return;
    L1db3de0:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db3df4))
            return;
    L1db3df4:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1db3e14))
            return;
    L1db3e14:
        r[18] = r[2];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db3e30))
            return;
    L1db3e30:
        r[4] = r[18];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db3e40))
            return;
    L1db3e40:
        r[5].ud[0] = sx(w.opMdsListB);
        r[2].ud[0] = sx(r[5].uw[0] + 0x1);
        w.opMdsListB = r[2].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        r[6] = r[18];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x143870, 0x1db3e68))
            return;
    L1db3e68:
        r[19] = r[2];
        r[3].ud[0] = 1;
        word(call, r[2].uw[0] + 0xe8) = r[3].uw[0];
        r[3].ud[0] = 5;
        word(call, r[2].uw[0] + 0xe4) = r[3].uw[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12450;
        r[4].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = 0x41200000;
        f[1] = r[3].uw[0];
        f[0] = word(call, r[4].uw[0]);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e1244c;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12448;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x3f0) = f[0];
        word(call, call.sp() + 0x3f4) = f[2];
        word(call, call.sp() + 0x3f8) = f[3];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x3f0);
        r[25].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1db3ee4))
            return;
    L1db3ee4:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[2] = gpWord(call, -0x7f50);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43340000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[13] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[14] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x400) = f[12];
        word(call, call.sp() + 0x404) = f[13];
        word(call, call.sp() + 0x408) = f[14];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x400);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1db3f60))
            return;
    L1db3f60:
        goto L1db4234;
    L1db3f68:
        r[17] = {};
        goto L1db3ff8;
    L1db3f74:
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[22].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[22].uw[0])));
        if (r[2].ud[0] == 0)
            goto L1db3fe0;
        r[2].ud[0] = sx(r[17].uw[0] << 7);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[19].ud[0] = sx(r[2].uw[0] + 0x170);
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db3fb4))
            return;
    L1db3fb4:
        r[4] = r[19];
        r[5] = r[22];
        if (call.callGuest(8, 0x1052f0, 0x1db3fc4))
            return;
    L1db3fc4:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1a440;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[19].uw[0];
        goto L1db3ff4;
    L1db3fe0:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1a440;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
    L1db3ff4:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1db3ff8:
        r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db3f74))
                return;
            goto L1db3f74;
        }
        r[4].ud[0] = sx(call.sp() + 0x370);
        r[2].ud[0] = 0x1e20000;
        r[5].ud[0] = 0x1e1a440;
        r[6].ud[0] = sx(world().readBuffer);
        r[7] = {};
        if (call.callGuest(8, 0x1277f0, 0x1db4020))
            return;
    L1db4020:
        r[5].ud[0] = sx(w.opMdsListA);
        r[2].ud[0] = sx(r[5].uw[0] + 0x1);
        w.opMdsListA = r[2].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af40;
        if (call.callGuest(8, 0x143980, 0x1db403c))
            return;
    L1db403c:
        r[19] = r[2];
        r[3].ud[0] = 1;
        word(call, r[2].uw[0] + 0xe8) = r[3].uw[0];
        word(call, r[2].uw[0] + 0xe4) = r[3].uw[0];
        r[2].ud[0] = 0x1e20000;
        r[4].ud[0] = 0x1e1af58;
        r[3] = {};
        goto L1db4080;
    L1db4060:
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6130;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1db4080:
        r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db4060))
                return;
            goto L1db4060;
        }
        word(call, r[4].uw[0] + 0x10) = 0;
        r[2].ud[0] = 3;
        word(call, r[4].uw[0] + 0x14) = r[2].uw[0];
        r[17] = {};
        goto L1db4144;
    L1db40a4:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[22].ud[0] = sx(r[2].uw[0] + 0x370);
        r[4] = r[19];
        r[5].ud[0] = sx(word(call, r[22].uw[0]));
        r[6] = r[17];
        if (call.callGuest(8, 0x1570c0, 0x1db40c4))
            return;
    L1db40c4:
        r[4].ud[0] = sx(word(call, r[22].uw[0]));
        if (r[4].ud[0] == 0)
            goto L1db4140;
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db40e4))
            return;
    L1db40e4:
        r[4].ud[0] = sx(word(call, r[22].uw[0]));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db40f4))
            return;
    L1db40f4:
        r[4] = r[18];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e8;
        if (call.callGuest(8, 0x128700, 0x1db4108))
            return;
    L1db4108:
        r[22] = r[2];
        if (r[22].ud[0] == 0)
            goto L1db4140;
        r[6].ud[0] = 1;
        half(call, call.sp() + 0x160) = static_cast<uint16_t>(r[6].uw[0]);
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db4130))
            return;
    L1db4130:
        r[4] = r[22];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db4140))
            return;
    L1db4140:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1db4144:
        r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db40a4))
                return;
            goto L1db40a4;
        }
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x410) = f[0];
        word(call, call.sp() + 0x414) = f[2];
        word(call, call.sp() + 0x418) = f[3];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x410);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1db41b8))
            return;
    L1db41b8:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[2] = gpWord(call, -0x7f50);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43340000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[13] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[14] = bozo::fdiv(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x420) = f[12];
        word(call, call.sp() + 0x424) = f[13];
        word(call, call.sp() + 0x428) = f[14];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x420);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1db4234))
            return;
    L1db4234:
        r[8].ud[0] = sx(call.sp() + 0xb0);
        r[7].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = 3;
    L1db4240:
        lq(call.ram, r[8].uw[0], &r[3]);
        lq(call.ram, (r[8].uw[0] + 0x10), &r[2]);
        r[8].ud[0] = sx(r[8].uw[0] + 0x20);
        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
        sq(call.ram, r[7].uw[0], &r[3]);
        sq(call.ram, (r[7].uw[0] + 0x10), &r[2]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        if (sd(r[6].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db4240))
                return;
            goto L1db4240;
        }
    L1db4264:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5f80));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db4278))
            return;
    L1db4278:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db43c4;
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db4294))
            return;
    L1db4294:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x1052f0, 0x1db42b0))
            return;
    L1db42b0:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db42c4))
            return;
    L1db42c4:
        r[4].ud[0] = sx(world().readBuffer);
        r[5].ud[0] = 0xe;
        r[6] = {};
        if (call.callGuest(8, 0x1274a0, 0x1db42d8))
            return;
    L1db42d8:
        r[3].ud[0] = sx(w.opMdsCount710);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e710;
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[14] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[13] = bozo::fmul(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        if (call.callGuest(8, 0x127e80, 0x1db4340))
            return;
    L1db4340:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[2] = gpWord(call, -0x7f50);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43340000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[13] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[14] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(w.opMdsCount710);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0e710;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x128dc0, 0x1db43b8))
            return;
    L1db43b8:
        r[2].ud[0] = sx(w.opMdsCount710);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opMdsCount710 = r[2].uw[0];
    L1db43c4:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5f50));
        f[12] = word(call, r[21].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db43d8))
            return;
    L1db43d8:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db451c;
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9e0;
        if (call.callGuest(8, 0x105568, 0x1db43f4))
            return;
    L1db43f4:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x1052f0, 0x1db4410))
            return;
    L1db4410:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db4424))
            return;
    L1db4424:
        r[4].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x127800, 0x1db4430))
            return;
    L1db4430:
        r[3].ud[0] = sx(w.opMdsCount610);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e610;
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12448;
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1244c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[13] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12450;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[14] = bozo::fmul(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        if (call.callGuest(8, 0x127e80, 0x1db4498))
            return;
    L1db4498:
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[2] = gpWord(call, -0x7f50);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x43340000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12458;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[13] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e1245c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[14] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(w.opMdsCount610);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0e610;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x128dc0, 0x1db4510))
            return;
    L1db4510:
        r[2].ud[0] = sx(w.opMdsCount610);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opMdsCount610 = r[2].uw[0];
    L1db451c:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5fa8));
        f[20] = word(call, r[21].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db4534))
            return;
    L1db4534:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db4550;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        w.opMdsTagFA8 = f[0];
    L1db4550:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5fc0));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db4564))
            return;
    L1db4564:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db46d8;
        r[3].ud[0] = sx(world().opObjAnimeCount);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1c520;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x165c90, 0x1db4590))
            return;
    L1db4590:
        r[3].ud[0] = sx(world().opObjAnimeCount);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c530;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c534;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12448;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c540;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e1244c;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c544;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12450;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c548;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12454;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c560;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12458;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c564;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e1245c;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c568;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1c520;
        r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e10440;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x105568, 0x1db46a4))
            return;
    L1db46a4:
        r[3].ud[0] = sx(world().opObjAnimeCount);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1c520;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[23];
        if (call.callGuest(8, 0x165d00, 0x1db46cc))
            return;
    L1db46cc:
        r[2].ud[0] = sx(world().opObjAnimeCount);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        world().opObjAnimeCount = r[2].uw[0];
    L1db46d8:
        r[1].ud[0] = 0x1dd0000;
        r[17].ud[0] = sx(word(call, 0x1dd5ff0));
        f[20] = word(call, r[21].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db46f0))
            return;
    L1db46f0:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db47b8;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = sx(world().opObjCount);
        r[6].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1d720;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12448;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1d724;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e1244c;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1d728;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e12450;
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12454;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[12] = word(call, r[2].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db479c))
            return;
    L1db479c:
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1dea0;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(world().opObjCount);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        world().opObjCount = r[2].uw[0];
    L1db47b8:
        r[17].ud[0] = sx(gpWord(call, -0x75b8));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1db47c8))
            return;
    L1db47c8:
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db47dc;
        r[3].ud[0] = sx(w.opMdsTagCount);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        w.opMdsTagCount = r[3].uw[0];
    L1db47dc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1db47e0:
        r[3].ud[0] = sx(world().opScriptArgs);
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db29a8))
                return;
            goto L1db29a8;
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x430, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db2930, 0x1db2970, 0x1db297c, 0x1db29d0, 0x1db29f0, 0x1db2a0c, 0x1db2a24, 0x1db2a44,
                              0x1db2a5c, 0x1db2ad8, 0x1db2af8, 0x1db2b14, 0x1db2b90, 0x1db2c74, 0x1db2c94, 0x1db2cb0,
                              0x1db2ccc, 0x1db2ce4, 0x1db2d14, 0x1db2d6c, 0x1db2d8c, 0x1db2ddc, 0x1db2e2c, 0x1db2e7c,
                              0x1db2e90, 0x1db2eb0, 0x1db2f00, 0x1db2f50, 0x1db2fa0, 0x1db2fb8, 0x1db2ff0, 0x1db3010,
                              0x1db3068, 0x1db3128, 0x1db313c, 0x1db319c, 0x1db31b0, 0x1db31cc, 0x1db31e8, 0x1db31fc,
                              0x1db3208, 0x1db3220, 0x1db32a0, 0x1db32bc, 0x1db32d8, 0x1db3310, 0x1db3330, 0x1db33b0,
                              0x1db33cc, 0x1db33e8, 0x1db3408, 0x1db34b8, 0x1db34e0, 0x1db3508, 0x1db3530, 0x1db3558,
                              0x1db35a8, 0x1db35c4, 0x1db35e0, 0x1db35f4, 0x1db3614, 0x1db3634, 0x1db3644, 0x1db3660,
                              0x1db36cc, 0x1db3748, 0x1db375c, 0x1db3778, 0x1db3794, 0x1db37a8, 0x1db37c8, 0x1db3810,
                              0x1db3824, 0x1db3838, 0x1db3898, 0x1db38b4, 0x1db38c8, 0x1db38e8, 0x1db3908, 0x1db3918,
                              0x1db3940, 0x1db39bc, 0x1db3a38, 0x1db3a8c, 0x1db3a9c, 0x1db3a4c, 0x1db3af8, 0x1db3b14,
                              0x1db3b38, 0x1db3b9c, 0x1db3bbc, 0x1db3bcc, 0x1db3be0, 0x1db3c08, 0x1db3c18, 0x1db3b7c,
                              0x1db3c90, 0x1db3d0c, 0x1db3d18, 0x1db3d50, 0x1db3d64, 0x1db3dc4, 0x1db3de0, 0x1db3df4,
                              0x1db3e14, 0x1db3e30, 0x1db3e40, 0x1db3e68, 0x1db3ee4, 0x1db3f60, 0x1db3fb4, 0x1db3fc4,
                              0x1db3f74, 0x1db4020, 0x1db403c, 0x1db4060, 0x1db40c4, 0x1db40e4, 0x1db40f4, 0x1db4108,
                              0x1db4130, 0x1db4140, 0x1db40a4, 0x1db41b8, 0x1db4234, 0x1db4240, 0x1db4278, 0x1db4294,
                              0x1db42b0, 0x1db42c4, 0x1db42d8, 0x1db4340, 0x1db43b8, 0x1db43d8, 0x1db43f4, 0x1db4410,
                              0x1db4424, 0x1db4430, 0x1db4498, 0x1db4510, 0x1db4534, 0x1db4564, 0x1db4590, 0x1db46a4,
                              0x1db46cc, 0x1db46f0, 0x1db479c, 0x1db47c8, 0x1db29a8);

    // void OpC_DrawProcess(): one frame of opening scene C's drawing. The render info and the fog (its colour:
    // opFogColour, which OPMdsLoad sets), the lights by the scene's frame (LightSet), the shadows (KageCheck), the
    // models and their motions, the faces (FaceChange), the dancer's shadow and the dancer (InchikiShadow,
    // DrawDancer), the water (WaterProcess), the effects; a white flash when 0x1DE1B14 is 1 (opCFlash, its level
    // opCFlashLevel from 255 down by 4 a frame, the fog's colour raised to it until it reaches it all: both function
    // statics with their guard bytes); past frame 37.5 of the camera's table once (opCCuePlayed) OpBgmPlay; the
    // fade, MajinBeemProcess, the bomb effect (CBombEffect::Step and Draw). Its words left guest RAM for the native
    // world (world.h: opFogColour, opC...).
    DC_OVERLAY_ROUTINE(title, 0x1dc0550, "OpC_DrawProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1dc057c: goto L1dc057c;
        case 0x1dc0590: goto L1dc0590;
        case 0x1dc067c: goto L1dc067c;
        case 0x1dc06ac: goto L1dc06ac;
        case 0x1dc06dc: goto L1dc06dc;
        case 0x1dc070c: goto L1dc070c;
        case 0x1dc074c: goto L1dc074c;
        case 0x1dc0780: goto L1dc0780;
        case 0x1dc0758: goto L1dc0758;
        case 0x1dc07bc: goto L1dc07bc;
        case 0x1dc07dc: goto L1dc07dc;
        case 0x1dc0810: goto L1dc0810;
        case 0x1dc0828: goto L1dc0828;
        case 0x1dc083c: goto L1dc083c;
        case 0x1dc07e8: goto L1dc07e8;
        case 0x1dc08b0: goto L1dc08b0;
        case 0x1dc08c8: goto L1dc08c8;
        case 0x1dc08dc: goto L1dc08dc;
        case 0x1dc08fc: goto L1dc08fc;
        case 0x1dc0914: goto L1dc0914;
        case 0x1dc0928: goto L1dc0928;
        case 0x1dc0940: goto L1dc0940;
        case 0x1dc0974: goto L1dc0974;
        case 0x1dc098c: goto L1dc098c;
        case 0x1dc09a0: goto L1dc09a0;
        case 0x1dc094c: goto L1dc094c;
        case 0x1dc09c8: goto L1dc09c8;
        case 0x1dc09fc: goto L1dc09fc;
        case 0x1dc0a14: goto L1dc0a14;
        case 0x1dc0a28: goto L1dc0a28;
        case 0x1dc09d4: goto L1dc09d4;
        case 0x1dc0a58: goto L1dc0a58;
        case 0x1dc0a8c: goto L1dc0a8c;
        case 0x1dc0aa4: goto L1dc0aa4;
        case 0x1dc0ab8: goto L1dc0ab8;
        case 0x1dc0a64: goto L1dc0a64;
        case 0x1dc0ae0: goto L1dc0ae0;
        case 0x1dc0b14: goto L1dc0b14;
        case 0x1dc0b2c: goto L1dc0b2c;
        case 0x1dc0b40: goto L1dc0b40;
        case 0x1dc0aec: goto L1dc0aec;
        case 0x1dc0b68: goto L1dc0b68;
        case 0x1dc0b9c: goto L1dc0b9c;
        case 0x1dc0bb4: goto L1dc0bb4;
        case 0x1dc0bc8: goto L1dc0bc8;
        case 0x1dc0b74: goto L1dc0b74;
        case 0x1dc0c58: goto L1dc0c58;
        case 0x1dc0d00: goto L1dc0d00;
        case 0x1dc0d34: goto L1dc0d34;
        case 0x1dc0dd0: goto L1dc0dd0;
        case 0x1dc0df8: goto L1dc0df8;
        case 0x1dc0e20: goto L1dc0e20;
        case 0x1dc0e60: goto L1dc0e60;
        case 0x1dc0e6c: goto L1dc0e6c;
        case 0x1dc0ecc: goto L1dc0ecc;
        case 0x1dc0ee4: goto L1dc0ee4;
        case 0x1dc0f30: goto L1dc0f30;
        case 0x1dc0f4c: goto L1dc0f4c;
        case 0x1dc0f58: goto L1dc0f58;
        case 0x1dc0f80: goto L1dc0f80;
        case 0x1dc0fb8: goto L1dc0fb8;
        case 0x1dc0fd0: goto L1dc0fd0;
        case 0x1dc0fec: goto L1dc0fec;
        case 0x1dc0ff8: goto L1dc0ff8;
        case 0x1dc0ed8: goto L1dc0ed8;
        case 0x1dc1064: goto L1dc1064;
        case 0x1dc1090: goto L1dc1090;
        case 0x1dc10a0: goto L1dc10a0;
        case 0x1dc10d8: goto L1dc10d8;
        case 0x1dc10f0: goto L1dc10f0;
        case 0x1dc10fc: goto L1dc10fc;
        case 0x1dc1118: goto L1dc1118;
        case 0x1dc1014: goto L1dc1014;
        case 0x1dc1144: goto L1dc1144;
        case 0x1dc114c: goto L1dc114c;
        case 0x1dc1184: goto L1dc1184;
        case 0x1dc118c: goto L1dc118c;
        case 0x1dc11cc: goto L1dc11cc;
        case 0x1dc11e8: goto L1dc11e8;
        case 0x1dc11f4: goto L1dc11f4;
        case 0x1dc123c: goto L1dc123c;
        case 0x1dc1254: goto L1dc1254;
        case 0x1dc1264: goto L1dc1264;
        case 0x1dc1214: goto L1dc1214;
        case 0x1dc12b0: goto L1dc12b0;
        case 0x1dc12c8: goto L1dc12c8;
        case 0x1dc12d8: goto L1dc12d8;
        case 0x1dc1288: goto L1dc1288;
        case 0x1dc12f4: goto L1dc12f4;
        case 0x1dc131c: goto L1dc131c;
        case 0x1dc1334: goto L1dc1334;
        case 0x1dc1370: goto L1dc1370;
        case 0x1dc1380: goto L1dc1380;
        case 0x1dc13b4: goto L1dc13b4;
        case 0x1dc1488: goto L1dc1488;
        case 0x1dc1498: goto L1dc1498;
        case 0x1dc14a4: goto L1dc14a4;
        case 0x1dc14d4: goto L1dc14d4;
        case 0x1dc1518: goto L1dc1518;
        case 0x1dc13d4: goto L1dc13d4;
        case 0x1dc162c: goto L1dc162c;
        case 0x1dc1670: goto L1dc1670;
        case 0x1dc153c: goto L1dc153c;
        case 0x1dc1704: goto L1dc1704;
        case 0x1dc1720: goto L1dc1720;
        case 0x1dc1728: goto L1dc1728;
        case 0x1dc1754: goto L1dc1754;
        case 0x1dc175c: goto L1dc175c;
        case 0x1dc17e4: goto L1dc17e4;
        case 0x1dc17a8: goto L1dc17a8;
        case 0x1dc18f8: goto L1dc18f8;
        case 0x1dc1954: goto L1dc1954;
        case 0x1dc1980: goto L1dc1980;
        case 0x1dc1928: goto L1dc1928;
        case 0x1dc19a4: goto L1dc19a4;
        case 0x1dc19b8: goto L1dc19b8;
        case 0x1dc19d0: goto L1dc19d0;
        case 0x1dc19e0: goto L1dc19e0;
        default: break;
        }
        call.open(0x250, saves);
        word(call, call.sp() + 0x10) = f[20];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251b80;
        if (call.callGuest(8, 0x121840, 0x1dc057c))
            return;
    L1dc057c:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x121830, 0x1dc0590))
            return;
    L1dc0590:
        r[1].ud[0] = 0x1dd0000;
        f[20] = word(call, 0x1dd5c34);
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x63;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0684;
        r[2].ud[0] = 0x61;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0684;
        r[2].ud[0] = 0x5c;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0684;
        r[2].ud[0] = 0x5b;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0684;
        r[2].ud[0] = 0x4a;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0684;
        r[2].ud[0] = 0x40;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0654;
        r[2].ud[0] = 0x3d;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0644;
        r[2].ud[0] = 0x3b;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0644;
        r[2].ud[0] = 0x5a;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc062c;
        r[2].ud[0] = 0x3e;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc062c;
        r[2].ud[0] = 0x3a;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc062c;
        goto L1dc06b4;
    L1dc062c:
        r[2].ud[0] = 0x2710;
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        goto L1dc06dc;
    L1dc0644:
        r[2].ud[0] = 0x44160000;
        f[20] = r[2].uw[0];
        goto L1dc06dc;
    L1dc0654:
        r[2].ud[0] = 0x40c00000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0xffff;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1c70000;
        f[12] = word(call, 0x1c756c0);
        if (call.callGuest(8, 0x12d6e0, 0x1dc067c))
            return;
    L1dc067c:
        goto L1dc06dc;
    L1dc0684:
        r[2].ud[0] = 0x40800000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0xffff;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1c70000;
        f[12] = word(call, 0x1c756c0);
        if (call.callGuest(8, 0x12d6e0, 0x1dc06ac))
            return;
    L1dc06ac:
        goto L1dc06dc;
    L1dc06b4:
        r[2].ud[0] = 0xffff;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41000000;
        f[13] = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        f[12] = word(call, 0x1c756c0);
        if (call.callGuest(8, 0x12d6e0, 0x1dc06dc))
            return;
    L1dc06dc:
        r[1].ud[0] = 0x1dd0000;
        f[12] = word(call, 0x1dd5c30);
        f[13] = f[20];
        r[4].ud[0] = w.opFogColour[0];
        r[5].ud[0] = w.opFogColour[1];
        r[6].ud[0] = w.opFogColour[2];
        r[1].ud[0] = 0x1dd0000;
        f[14] = word(call, 0x1dd5c38);
        r[1].ud[0] = 0x1dd0000;
        f[15] = word(call, 0x1dd5c3c);
        if (call.callGuest(8, 0x12e010, 0x1dc070c))
            return;
    L1dc070c:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 7;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc07c4;
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0734;
        goto L1dc0a40;
    L1dc0734:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dc074c))
            return;
    L1dc074c:
        r[16] = {};
        goto L1dc0784;
    L1dc0758:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2b6d0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc0780))
            return;
    L1dc0780:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0784:
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc0758))
                return;
            goto L1dc0758;
        }
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1b00));
        r[1].ud[0] = sd(r[2].ud[0]) < 72 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1dc0bd8;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b9a0;
        r[25].ud[0] = sx(word(call, 0x1e2ba40));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc07bc))
            return;
    L1dc07bc:
        goto L1dc0bd8;
    L1dc07c4:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dc07dc))
            return;
    L1dc07dc:
        r[16] = {};
        goto L1dc0840;
    L1dc07e8:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f6b0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc0810))
            return;
    L1dc0810:
        f[12] = word(call, call.sp() + 0xb0);
        f[13] = word(call, call.sp() + 0xb4);
        f[14] = word(call, call.sp() + 0xb8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc0828)) // LightSet__Ffffi
            return;
    L1dc0828:
        r[4] = r[17];
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc083c))
            return;
    L1dc083c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0840:
        r[2].ud[0] = sd(r[16].ud[0]) < 74 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc07e8))
                return;
            goto L1dc07e8;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x64;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc08e4;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e09bc0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x43830000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc08e4;
        }
        r[2].ud[0] = 0x1e20000;
        r[16].ud[0] = 0x1e23d00;
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = 0x1e23d10;
        if (call.callGuest(8, 0x121830, 0x1dc08b0))
            return;
    L1dc08b0:
        f[12] = word(call, call.sp() + 0xc0);
        f[13] = word(call, call.sp() + 0xc4);
        f[14] = word(call, call.sp() + 0xc8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc08c8)) // LightSet__Ffffi
            return;
    L1dc08c8:
        r[4] = r[16];
        r[25].ud[0] = sx(word(call, r[16].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc08dc))
            return;
    L1dc08dc:
        goto L1dc0928;
    L1dc08e4:
        r[2].ud[0] = 0x1e20000;
        r[16].ud[0] = 0x1e23c10;
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = 0x1e23c20;
        if (call.callGuest(8, 0x121830, 0x1dc08fc))
            return;
    L1dc08fc:
        f[12] = word(call, call.sp() + 0xd0);
        f[13] = word(call, call.sp() + 0xd4);
        f[14] = word(call, call.sp() + 0xd8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc0914)) // LightSet__Ffffi
            return;
    L1dc0914:
        r[4] = r[16];
        r[25].ud[0] = sx(word(call, r[16].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc0928))
            return;
    L1dc0928:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xb;
        if (call.callGuest(8, 0x133070, 0x1dc0940))
            return;
    L1dc0940:
        r[16] = {};
        goto L1dc09a4;
    L1dc094c:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23df0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc0974))
            return;
    L1dc0974:
        f[12] = word(call, call.sp() + 0xe0);
        f[13] = word(call, call.sp() + 0xe4);
        f[14] = word(call, call.sp() + 0xe8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc098c)) // LightSet__Ffffi
            return;
    L1dc098c:
        r[4] = r[17];
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc09a0))
            return;
    L1dc09a0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc09a4:
        r[2].ud[0] = sd(r[16].ud[0]) < 26 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc094c))
                return;
            goto L1dc094c;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xc;
        if (call.callGuest(8, 0x133070, 0x1dc09c8))
            return;
    L1dc09c8:
        r[16].ud[0] = 0x1a;
        goto L1dc0a2c;
    L1dc09d4:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23df0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc09fc))
            return;
    L1dc09fc:
        f[12] = word(call, call.sp() + 0xf0);
        f[13] = word(call, call.sp() + 0xf4);
        f[14] = word(call, call.sp() + 0xf8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc0a14)) // LightSet__Ffffi
            return;
    L1dc0a14:
        r[4] = r[17];
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc0a28))
            return;
    L1dc0a28:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0a2c:
        r[2].ud[0] = sd(r[16].ud[0]) < 62 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc09d4))
                return;
            goto L1dc09d4;
        }
        goto L1dc0bd8;
    L1dc0a40:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dc0a58))
            return;
    L1dc0a58:
        r[16] = {};
        goto L1dc0abc;
    L1dc0a64:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f6b0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc0a8c))
            return;
    L1dc0a8c:
        f[12] = word(call, call.sp() + 0x100);
        f[13] = word(call, call.sp() + 0x104);
        f[14] = word(call, call.sp() + 0x108);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc0aa4)) // LightSet__Ffffi
            return;
    L1dc0aa4:
        r[4] = r[17];
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc0ab8))
            return;
    L1dc0ab8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0abc:
        r[2].ud[0] = sd(r[16].ud[0]) < 75 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc0a64))
                return;
            goto L1dc0a64;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xb;
        if (call.callGuest(8, 0x133070, 0x1dc0ae0))
            return;
    L1dc0ae0:
        r[16] = {};
        goto L1dc0b44;
    L1dc0aec:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23df0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc0b14))
            return;
    L1dc0b14:
        f[12] = word(call, call.sp() + 0x110);
        f[13] = word(call, call.sp() + 0x114);
        f[14] = word(call, call.sp() + 0x118);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc0b2c)) // LightSet__Ffffi
            return;
    L1dc0b2c:
        r[4] = r[17];
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc0b40))
            return;
    L1dc0b40:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0b44:
        r[2].ud[0] = sd(r[16].ud[0]) < 41 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc0aec))
                return;
            goto L1dc0aec;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xc;
        if (call.callGuest(8, 0x133070, 0x1dc0b68))
            return;
    L1dc0b68:
        r[16].ud[0] = 0x29;
        goto L1dc0bcc;
    L1dc0b74:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23df0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc0b9c))
            return;
    L1dc0b9c:
        f[12] = word(call, call.sp() + 0x120);
        f[13] = word(call, call.sp() + 0x124);
        f[14] = word(call, call.sp() + 0x128);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc0bb4)) // LightSet__Ffffi
            return;
    L1dc0bb4:
        r[4] = r[17];
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dc0bc8))
            return;
    L1dc0bc8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0bcc:
        r[2].ud[0] = sd(r[16].ud[0]) < 87 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc0b74))
                return;
            goto L1dc0b74;
        }
    L1dc0bd8:
        r[2].ud[0] = sb(w.opCFlashSet);
        if (r[2].ud[0] != 0)
            goto L1dc0bf0;
        w.opCFlash = 0;
        r[2].ud[0] = 1;
        w.opCFlashSet = static_cast<uint8_t>(r[2].uw[0]);
    L1dc0bf0:
        r[2].ud[0] = sb(w.opCFlashLevelSet);
        if (r[2].ud[0] != 0)
            goto L1dc0c0c;
        r[2].ud[0] = 0xff;
        w.opCFlashLevel = r[2].uw[0];
        r[2].ud[0] = 1;
        w.opCFlashLevelSet = static_cast<uint8_t>(r[2].uw[0]);
    L1dc0c0c:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b14));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc0c34;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b14) = 0;
        w.opCFlash = r[2].uw[0];
        r[2].ud[0] = 0xff;
        w.opCFlashLevel = r[2].uw[0];
    L1dc0c34:
        r[3].ud[0] = sx(w.opCFlash);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc0d14;
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251bc0;
        if (call.callGuest(8, 0x121840, 0x1dc0c58))
            return;
    L1dc0c58:
        r[16] = {};
        f[1] = word(call, call.sp() + 0x130);
        r[2].ud[0] = sx(w.opCFlashLevel);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc0c88;
        }
        word(call, call.sp() + 0x130) = f[0];
        r[16].ud[0] = 1;
    L1dc0c88:
        r[3].ud[0] = sx(call.sp() + 0x134);
        f[1] = word(call, r[3].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc0cb4;
        }
        word(call, r[3].uw[0]) = f[0];
        r[16].ud[0] = 1;
    L1dc0cb4:
        r[3].ud[0] = sx(call.sp() + 0x138);
        f[1] = word(call, r[3].uw[0]);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc0ce0;
        }
        word(call, r[3].uw[0]) = f[0];
        r[16].ud[0] = 1;
    L1dc0ce0:
        r[2].ud[0] = sx(w.opCFlashLevel);
        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
        w.opCFlashLevel = r[2].uw[0];
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251b80;
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x12dc20, 0x1dc0d00))
            return;
    L1dc0d00:
        if (r[16].ud[0] != 0)
            goto L1dc0d1c;
        w.opCFlash = 0;
        goto L1dc0d1c;
    L1dc0d14:
        r[2].ud[0] = 0xff;
        w.opCFlashLevel = r[2].uw[0];
    L1dc0d1c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dc0d34))
            return;
    L1dc0d34:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x42;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0dd8;
        r[2].ud[0] = 0x41;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0dd8;
        r[2].ud[0] = 0x40;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0dd8;
        r[2].ud[0] = 0x3f;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0dd8;
        r[2].ud[0] = 0x3e;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0db0;
        r[2].ud[0] = 0x47;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0e20;
        r[2].ud[0] = 0x46;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0e20;
        r[2].ud[0] = 0x3c;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0e20;
        r[2].ud[0] = 0x3a;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0e20;
        goto L1dc0e00;
    L1dc0db0:
        r[4].ud[0] = sx(call.sp() + 0x230);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7590));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x20;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dc0dd0))
            return;
    L1dc0dd0:
        goto L1dc0e20;
    L1dc0dd8:
        r[4].ud[0] = sx(call.sp() + 0x238);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7588));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x40;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dc0df8))
            return;
    L1dc0df8:
        goto L1dc0e20;
    L1dc0e00:
        r[4].ud[0] = sx(call.sp() + 0x240);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7580));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x30;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dc0e20))
            return;
    L1dc0e20:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc0ecc;
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1b00));
        r[1].ud[0] = sd(r[2].ud[0]) < 77 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1dc0ecc;
        r[1].ud[0] = sd(r[2].ud[0]) < 86 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1dc0ecc;
        r[4].ud[0] = sx(call.sp() + 0x248);
        if (call.callGuest(8, 0x12f1a0, 0x1dc0e60))
            return;
    L1dc0e60:
        r[4].ud[0] = sx(call.sp() + 0x170);
        if (call.callGuest(8, 0x130ef0, 0x1dc0e6c))
            return;
    L1dc0e6c:
        r[2].ud[0] = sx(call.sp() + 0x248);
        r[2].ud[0] = dword(call, r[2].uw[0]);
        dword(call, call.sp() + 0x198) = r[2].ud[0];
        word(call, call.sp() + 0x220) = 0;
        word(call, call.sp() + 0x224) = 0;
        r[3].ud[0] = 0x280;
        word(call, call.sp() + 0x228) = r[3].uw[0];
        r[2].ud[0] = 0xe0;
        word(call, call.sp() + 0x22c) = r[2].uw[0];
        word(call, call.sp() + 0x210) = 0;
        word(call, call.sp() + 0x214) = 0;
        word(call, call.sp() + 0x218) = r[3].uw[0];
        r[2].ud[0] = 0x1c0;
        word(call, call.sp() + 0x21c) = r[2].uw[0];
        r[4].ud[0] = 0;
        r[5].ud[0] = sx(call.sp() + 0x170);
        r[6].ud[0] = sx(call.sp() + 0x210);
        r[7].ud[0] = sx(call.sp() + 0x220);
        r[8].ud[0] = 0x80;
        r[9] = r[8];
        r[10] = r[8];
        r[11].ud[0] = 0x69;
        if (call.callGuest(8, 0x15c630, 0x1dc0ecc))
            return;
    L1dc0ecc:
        r[16] = {};
        goto L1dc0ffc;
    L1dc0ed8:
        r[4] = r[16];
        if (call.callGuest(8, 0x1dc3480, 0x1dc0ee4)) // KageCheck__Fi
            return;
    L1dc0ee4:
        if (r[2].ud[0] == 0)
            goto L1dc0ff8;
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b30;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = byte(call, r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto L1dc0ff8;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dc0f30))
            return;
    L1dc0f30:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf938;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dc0f4c))
            return;
    L1dc0f4c:
        r[4].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x1308a0, 0x1dc0f58))
            return;
    L1dc0f58:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dc0f80;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x138c90, 0x1dc0f80))
            return;
    L1dc0f80:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc0fd0;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc0fb8))
            return;
    L1dc0fb8:
        f[12] = word(call, call.sp() + 0x1c0);
        f[13] = word(call, call.sp() + 0x1c4);
        f[14] = word(call, call.sp() + 0x1c8);
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x1dc35b0, 0x1dc0fd0)) // LightSet__Ffffi
            return;
    L1dc0fd0:
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x139700, 0x1dc0fec))
            return;
    L1dc0fec:
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dc0ff8))
            return;
    L1dc0ff8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0ffc:
        r[2].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc0ed8))
                return;
            goto L1dc0ed8;
        }
        r[16] = {};
        goto L1dc111c;
    L1dc1014:
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b30;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = byte(call, r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto L1dc1118;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e095b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1dc1064))
            return;
    L1dc1064:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dc10a0;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[17];
        if (call.callGuest(8, 0x138530, 0x1dc1090))
            return;
    L1dc1090:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x138e50, 0x1dc10a0))
            return;
    L1dc10a0:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc10f0;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x1d0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc10d8))
            return;
    L1dc10d8:
        f[12] = word(call, call.sp() + 0x1d0);
        f[13] = word(call, call.sp() + 0x1d4);
        f[14] = word(call, call.sp() + 0x1d8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc10f0)) // LightSet__Ffffi
            return;
    L1dc10f0:
        r[4] = r[16];
        if (call.callGuest(8, 0x1dc3c90, 0x1dc10fc)) // FaceChange__Fi
            return;
    L1dc10fc:
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x139310, 0x1dc1118))
            return;
    L1dc1118:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc111c:
        r[2].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc1014))
                return;
            goto L1dc1014;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc114c;
        if (call.callGuest(8, 0x1dc1ee0, 0x1dc1144)) // InchikiShadow__Fv
            return;
    L1dc1144:
        if (call.callGuest(8, 0x1dc1a00, 0x1dc114c)) // DrawDancer__Fv
            return;
    L1dc114c:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1b00));
        r[1].ud[0] = sd(r[2].ud[0]) < 67 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1dc118c;
        r[1].ud[0] = sd(r[2].ud[0]) < 69 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1dc118c;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dc1184))
            return;
    L1dc1184:
        if (call.callGuest(8, 0x1dc32a0, 0x1dc118c)) // WaterProcess__Fv
            return;
    L1dc118c:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc12f4;
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1b00));
        r[1].ud[0] = sd(r[2].ud[0]) < 60 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1dc12f4;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dc11cc))
            return;
    L1dc11cc:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf938;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dc11e8))
            return;
    L1dc11e8:
        r[4].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x1308a0, 0x1dc11f4))
            return;
    L1dc11f4:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 7;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc127c;
        r[16] = {};
        goto L1dc1268;
    L1dc1214:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f6b0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x1e0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc123c))
            return;
    L1dc123c:
        f[12] = word(call, call.sp() + 0x1e0);
        f[13] = word(call, call.sp() + 0x1e4);
        f[14] = word(call, call.sp() + 0x1e8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc1254)) // LightSet__Ffffi
            return;
    L1dc1254:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x157760, 0x1dc1264))
            return;
    L1dc1264:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc1268:
        r[2].ud[0] = sd(r[16].ud[0]) < 75 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc1214))
                return;
            goto L1dc1214;
        }
        goto L1dc12e8;
    L1dc127c:
        r[16] = {};
        goto L1dc12dc;
    L1dc1288:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f6b0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x1f0);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1dc12b0))
            return;
    L1dc12b0:
        f[12] = word(call, call.sp() + 0x1f0);
        f[13] = word(call, call.sp() + 0x1f4);
        f[14] = word(call, call.sp() + 0x1f8);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc12c8)) // LightSet__Ffffi
            return;
    L1dc12c8:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x157760, 0x1dc12d8))
            return;
    L1dc12d8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc12dc:
        r[2].ud[0] = sd(r[16].ud[0]) < 76 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc1288))
                return;
            goto L1dc1288;
        }
    L1dc12e8:
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dc12f4))
            return;
    L1dc12f4:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc1684;
        r[2].ud[0] = sx(world().opObjCount);
        if (sd(r[2].ud[0]) <= 0)
            goto L1dc1684;
        if (call.callGuest(8, 0x12e280, 0x1dc131c))
            return;
    L1dc131c:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1dc1334))
            return;
    L1dc1334:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dc1370;
        f[1] = w.opCGlow;
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc1370;
        }
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab30;
        if (call.callGuest(8, 0x1616f0, 0x1dc1370))
            return;
    L1dc1370:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab30;
        if (call.callGuest(8, 0x1617c0, 0x1dc1380))
            return;
    L1dc1380:
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        world().opBScene = r[2].uw[0];
        r[2].ud[0] = sx(world().opBScene);
        r[4].ud[0] = sx(call.sp() + 0x200);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dc13b4))
            return;
    L1dc13b4:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 7;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc1530;
        r[16] = {};
        goto L1dc151c;
    L1dc13d4:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d728;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[3] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d724;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[2] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d720;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab50) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[2]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab54) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab58) = f[0];
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab5c) = r[2].uw[0];
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dea0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[6].ud[0] = 1;
        if (r[2].ud[0] != r[6].ud[0])
            goto L1dc14dc;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[20] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x402e0000;
        r[17].ud[0] = r[2].ud[0] << 32;
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x1dc1488))
            return;
    L1dc1488:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1dc1498))
            return;
    L1dc1498:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1dc14a4))
            return;
    L1dc14a4:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab30;
        r[5].ud[0] = 1;
        r[6] = r[5];
        r[2].ud[0] = 0x1e10000;
        r[7].ud[0] = 0x1e095e0;
        r[8].ud[0] = sx(call.sp() + 0x200);
        f[12] = f[20];
        r[9].ud[0] = 3;
        f[13] = f[0];
        if (call.callGuest(8, 0x161ac0, 0x1dc14d4))
            return;
    L1dc14d4:
        goto L1dc1518;
    L1dc14dc:
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab30;
        r[5] = r[6];
        r[2].ud[0] = 0x1e10000;
        r[7].ud[0] = 0x1e095e0;
        r[8].ud[0] = sx(call.sp() + 0x200);
        f[12] = word(call, r[3].uw[0]);
        r[9].ud[0] = 2;
        if (call.callGuest(8, 0x161ac0, 0x1dc1518))
            return;
    L1dc1518:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc151c:
        r[2].ud[0] = sd(r[16].ud[0]) < 22 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc13d4))
                return;
            goto L1dc13d4;
        }
        goto L1dc1684;
    L1dc1530:
        r[16] = {};
        goto L1dc1674;
    L1dc153c:
        r[1].ud[0] = sd(r[16].ud[0]) < 22 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1dc1560;
        r[4].ud[0] = 0xffffffffc2c80000ull;
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d724;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
    L1dc1560:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d728;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[3] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d724;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[2] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d720;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab50) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[2]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab54) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab58) = f[0];
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ab5c) = r[2].uw[0];
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dea0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = 1;
        if (r[2].ud[0] != r[5].ud[0])
            goto L1dc1634;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab30;
        r[6] = r[5];
        r[2].ud[0] = 0x1e10000;
        r[7].ud[0] = 0x1e095e0;
        r[8].ud[0] = sx(call.sp() + 0x200);
        f[12] = word(call, r[3].uw[0]);
        r[9].ud[0] = 3;
        if (call.callGuest(8, 0x161ac0, 0x1dc162c))
            return;
    L1dc162c:
        goto L1dc1670;
    L1dc1634:
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2ab30;
        r[6] = r[5];
        r[2].ud[0] = 0x1e10000;
        r[7].ud[0] = 0x1e095e0;
        r[8].ud[0] = sx(call.sp() + 0x200);
        f[12] = word(call, r[3].uw[0]);
        r[9].ud[0] = 2;
        if (call.callGuest(8, 0x161ac0, 0x1dc1670))
            return;
    L1dc1670:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc1674:
        r[2].ud[0] = sx(world().opObjCount);
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc153c))
                return;
            goto L1dc153c;
        }
    L1dc1684:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1dc1728;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x4d;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc1720;
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e09bc0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x42160000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc1720;
        }
        r[2].ud[0] = sx(w.opCCuePlayed);
        if (r[2].ud[0] != 0)
            goto L1dc1720;
        r[2].ud[0] = 1;
        w.opCCuePlayed = r[2].uw[0];
        w.opBgmStop = 0;
        if (call.callGuest(8, 0x1db0eb0, 0x1dc1704))
            return;
    L1dc1704:
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6] = {};
        if (call.callGuest(8, 0x145bf0, 0x1dc1720))
            return;
    L1dc1720:
        if (call.callGuest(8, 0x1dc24a0, 0x1dc1728)) // MajinBeemProcess__Fv
            return;
    L1dc1728:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 7;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc175c;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x11;
        if (call.callGuest(8, 0x133070, 0x1dc1754))
            return;
    L1dc1754:
        if (call.callGuest(8, 0x1dc2d30, 0x1dc175c))
            return;
    L1dc175c:
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1dc1990;
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de2014);
        if (r[2].ud[0] == 0)
            goto L1dc18e0;
        r[1].ud[0] = 0x1de0000;
        r[16].ud[0] = sx(word(call, 0x1de2010));
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de2050;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[20] = word(call, r[2].uw[0]);
        r[17] = {};
        goto L1dc1864;
    L1dc17a8:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ba90;
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b00;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x520);
        if (call.callGuest(8, 0x121830, 0x1dc17e4))
            return;
    L1dc17e4:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bb10;
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(0 - r[3].uw[0]);
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2bb30;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[4].ud[0] = 0x43000000;
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2bb70;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2bb50;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0]) = f[20];
        r[4].ud[0] = 1;
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2bb90;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1dc1864:
        r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc17a8))
                return;
            goto L1dc17a8;
        }
        r[3].ud[0] = 2;
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bb10;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 1;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bb14;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x42000000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bb84;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bb88;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bb8c;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[1].ud[0] = 0x1de0000;
        byte(call, 0x1de2014) = static_cast<uint8_t>(0);
    L1dc18e0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x11;
        if (call.callGuest(8, 0x133070, 0x1dc18f8))
            return;
    L1dc18f8:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b00));
        r[2].ud[0] = 0x64;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc1918;
        r[16].ud[0] = 1;
        goto L1dc191c;
    L1dc1918:
        r[16] = {};
    L1dc191c:
        r[17] = {};
        goto L1dc1984;
    L1dc1928:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dc1954;
        r[2].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ba90;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1dad9c0, 0x1dc1954)) // Step__11CBombEffectFv
            return;
    L1dc1954:
        r[2].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ba90;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[5].ud[0] = 0x1e095e0;
        r[6] = r[16];
        if (call.callGuest(8, 0x1dad610, 0x1dc1980)) // Draw__11CBombEffectFP7CCamerai
            return;
    L1dc1980:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1dc1984:
        r[2].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc1928))
                return;
            goto L1dc1928;
        }
    L1dc1990:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251b80;
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121840, 0x1dc19a4))
            return;
    L1dc19a4:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251c00;
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121830, 0x1dc19b8))
            return;
    L1dc19b8:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251b80;
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251bc0;
        if (call.callGuest(8, 0x12dc20, 0x1dc19d0))
            return;
    L1dc19d0:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x12dd00, 0x1dc19e0))
            return;
    L1dc19e0:
        f[20] = word(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x250, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc0550, 0x1dc057c, 0x1dc0590, 0x1dc067c, 0x1dc06ac, 0x1dc06dc, 0x1dc070c, 0x1dc074c,
                              0x1dc0780, 0x1dc0758, 0x1dc07bc, 0x1dc07dc, 0x1dc0810, 0x1dc0828, 0x1dc083c, 0x1dc07e8,
                              0x1dc08b0, 0x1dc08c8, 0x1dc08dc, 0x1dc08fc, 0x1dc0914, 0x1dc0928, 0x1dc0940, 0x1dc0974,
                              0x1dc098c, 0x1dc09a0, 0x1dc094c, 0x1dc09c8, 0x1dc09fc, 0x1dc0a14, 0x1dc0a28, 0x1dc09d4,
                              0x1dc0a58, 0x1dc0a8c, 0x1dc0aa4, 0x1dc0ab8, 0x1dc0a64, 0x1dc0ae0, 0x1dc0b14, 0x1dc0b2c,
                              0x1dc0b40, 0x1dc0aec, 0x1dc0b68, 0x1dc0b9c, 0x1dc0bb4, 0x1dc0bc8, 0x1dc0b74, 0x1dc0c58,
                              0x1dc0d00, 0x1dc0d34, 0x1dc0dd0, 0x1dc0df8, 0x1dc0e20, 0x1dc0e60, 0x1dc0e6c, 0x1dc0ecc,
                              0x1dc0ee4, 0x1dc0f30, 0x1dc0f4c, 0x1dc0f58, 0x1dc0f80, 0x1dc0fb8, 0x1dc0fd0, 0x1dc0fec,
                              0x1dc0ff8, 0x1dc0ed8, 0x1dc1064, 0x1dc1090, 0x1dc10a0, 0x1dc10d8, 0x1dc10f0, 0x1dc10fc,
                              0x1dc1118, 0x1dc1014, 0x1dc1144, 0x1dc114c, 0x1dc1184, 0x1dc118c, 0x1dc11cc, 0x1dc11e8,
                              0x1dc11f4, 0x1dc123c, 0x1dc1254, 0x1dc1264, 0x1dc1214, 0x1dc12b0, 0x1dc12c8, 0x1dc12d8,
                              0x1dc1288, 0x1dc12f4, 0x1dc131c, 0x1dc1334, 0x1dc1370, 0x1dc1380, 0x1dc13b4, 0x1dc1488,
                              0x1dc1498, 0x1dc14a4, 0x1dc14d4, 0x1dc1518, 0x1dc13d4, 0x1dc162c, 0x1dc1670, 0x1dc153c,
                              0x1dc1704, 0x1dc1720, 0x1dc1728, 0x1dc1754, 0x1dc175c, 0x1dc17e4, 0x1dc17a8, 0x1dc18f8,
                              0x1dc1954, 0x1dc1980, 0x1dc1928, 0x1dc19a4, 0x1dc19b8, 0x1dc19d0, 0x1dc19e0);

    // void OpB_InitProcess(): opening scene B's set-up. The scene's table (0x1DD6A20, 9 x 32 bytes) copied to the
    // frame; the background reads waited out (ReadBGSync), the scene's pack read (0x1DDE848), the camera and the sound
    // (four channels to volume 0, the music's stop word cleared: opBgmStop; OpBgmPlay, the scene's sounds and
    // OpPlayVolSE), the scene's list read (OPAnalyz, OPMdsLoad); its models loaded (0x1262B0; the fifth and sixth:
    // opBEntryModel) and their objects made, the characters' motions, the map's models; the effects (0x165C90,
    // 0x165D00) for the scene's twelve entries; a word (opBClearedWord) and 0x1DE1B20 cleared. Its words left guest RAM
    // for the native world (world.h: opBgmStop, opBEntryModel, opBClearedWord).
    DC_OVERLAY_ROUTINE(title, 0x1db9470, "OpB_InitProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db94a4: goto L1db94a4;
        case 0x1db94d0: goto L1db94d0;
        case 0x1db94c8: goto L1db94c8;
        case 0x1db94f0: goto L1db94f0;
        case 0x1db950c: goto L1db950c;
        case 0x1db9528: goto L1db9528;
        case 0x1db9544: goto L1db9544;
        case 0x1db9560: goto L1db9560;
        case 0x1db957c: goto L1db957c;
        case 0x1db9598: goto L1db9598;
        case 0x1db95b4: goto L1db95b4;
        case 0x1db95d0: goto L1db95d0;
        case 0x1db95ec: goto L1db95ec;
        case 0x1db9608: goto L1db9608;
        case 0x1db9624: goto L1db9624;
        case 0x1db9640: goto L1db9640;
        case 0x1db965c: goto L1db965c;
        case 0x1db9678: goto L1db9678;
        case 0x1db9694: goto L1db9694;
        case 0x1db96b0: goto L1db96b0;
        case 0x1db96cc: goto L1db96cc;
        case 0x1db96e4: goto L1db96e4;
        case 0x1db96fc: goto L1db96fc;
        case 0x1db973c: goto L1db973c;
        case 0x1db9754: goto L1db9754;
        case 0x1db976c: goto L1db976c;
        case 0x1db9780: goto L1db9780;
        case 0x1db9794: goto L1db9794;
        case 0x1db97a8: goto L1db97a8;
        case 0x1db97bc: goto L1db97bc;
        case 0x1db97c8: goto L1db97c8;
        case 0x1db97dc: goto L1db97dc;
        case 0x1db97f4: goto L1db97f4;
        case 0x1db9800: goto L1db9800;
        case 0x1db981c: goto L1db981c;
        case 0x1db9830: goto L1db9830;
        case 0x1db9838: goto L1db9838;
        case 0x1db9848: goto L1db9848;
        case 0x1db9878: goto L1db9878;
        case 0x1db98b8: goto L1db98b8;
        case 0x1db98d8: goto L1db98d8;
        case 0x1db9940: goto L1db9940;
        case 0x1db9950: goto L1db9950;
        case 0x1db9974: goto L1db9974;
        case 0x1db9988: goto L1db9988;
        case 0x1db99f0: goto L1db99f0;
        case 0x1db9a00: goto L1db9a00;
        case 0x1db9a10: goto L1db9a10;
        case 0x1db9a20: goto L1db9a20;
        case 0x1db9a30: goto L1db9a30;
        case 0x1db9a40: goto L1db9a40;
        case 0x1db9a50: goto L1db9a50;
        case 0x1db9a60: goto L1db9a60;
        case 0x1db9a70: goto L1db9a70;
        case 0x1db9a80: goto L1db9a80;
        case 0x1db9a90: goto L1db9a90;
        case 0x1db9aa0: goto L1db9aa0;
        case 0x1db9ab0: goto L1db9ab0;
        case 0x1db9ac0: goto L1db9ac0;
        case 0x1db9ad0: goto L1db9ad0;
        case 0x1db9adc: goto L1db9adc;
        case 0x1db9aec: goto L1db9aec;
        case 0x1db9afc: goto L1db9afc;
        case 0x1db9b18: goto L1db9b18;
        case 0x1db9b38: goto L1db9b38;
        case 0x1db9b58: goto L1db9b58;
        case 0x1db9b78: goto L1db9b78;
        case 0x1db9b98: goto L1db9b98;
        case 0x1db9894: goto L1db9894;
        case 0x1db9bc4: goto L1db9bc4;
        case 0x1db9c18: goto L1db9c18;
        case 0x1db9c38: goto L1db9c38;
        case 0x1db9c5c: goto L1db9c5c;
        case 0x1db9c6c: goto L1db9c6c;
        case 0x1db9c88: goto L1db9c88;
        case 0x1db9c9c: goto L1db9c9c;
        case 0x1db9cdc: goto L1db9cdc;
        case 0x1db9d00: goto L1db9d00;
        case 0x1db9d14: goto L1db9d14;
        case 0x1db9d7c: goto L1db9d7c;
        case 0x1db9d8c: goto L1db9d8c;
        case 0x1db9d9c: goto L1db9d9c;
        case 0x1db9dac: goto L1db9dac;
        case 0x1db9dbc: goto L1db9dbc;
        case 0x1db9dcc: goto L1db9dcc;
        case 0x1db9ddc: goto L1db9ddc;
        case 0x1db9dec: goto L1db9dec;
        case 0x1db9dfc: goto L1db9dfc;
        case 0x1db9e0c: goto L1db9e0c;
        case 0x1db9e1c: goto L1db9e1c;
        case 0x1db9e2c: goto L1db9e2c;
        case 0x1db9e3c: goto L1db9e3c;
        case 0x1db9e4c: goto L1db9e4c;
        case 0x1db9e5c: goto L1db9e5c;
        case 0x1db9e68: goto L1db9e68;
        case 0x1db9e78: goto L1db9e78;
        case 0x1db9e88: goto L1db9e88;
        case 0x1db9ea4: goto L1db9ea4;
        case 0x1db9bf4: goto L1db9bf4;
        case 0x1db9ecc: goto L1db9ecc;
        case 0x1db9efc: goto L1db9efc;
        case 0x1db9f08: goto L1db9f08;
        case 0x1db9f28: goto L1db9f28;
        case 0x1db9f60: goto L1db9f60;
        case 0x1db9fd4: goto L1db9fd4;
        case 0x1db9fe8: goto L1db9fe8;
        case 0x1db9ff8: goto L1db9ff8;
        case 0x1dba06c: goto L1dba06c;
        case 0x1dba080: goto L1dba080;
        case 0x1dba0b0: goto L1dba0b0;
        case 0x1dba154: goto L1dba154;
        case 0x1dba174: goto L1dba174;
        case 0x1dba08c: goto L1dba08c;
        default: break;
        }
        call.open(0xe10, saves);
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6a20;
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[4].ud[0] = 9;
    L1db94a4:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db94a4))
                return;
            goto L1db94a4;
        }
    L1db94c8:
        if (call.callGuest(8, 0x13ee30, 0x1db94d0))
            return;
    L1db94d0:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db94c8))
                return;
            goto L1db94c8;
        }
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde848;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db94f0))
            return;
    L1db94f0:
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde858;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db950c))
            return;
    L1db950c:
        word(call, call.sp() + 0xc8) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde868;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9528))
            return;
    L1db9528:
        word(call, call.sp() + 0xd4) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde878;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9544))
            return;
    L1db9544:
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde888;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9560))
            return;
    L1db9560:
        word(call, call.sp() + 0xec) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde898;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db957c))
            return;
    L1db957c:
        word(call, call.sp() + 0xf8) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde8a8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9598))
            return;
    L1db9598:
        word(call, call.sp() + 0x104) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde8b8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db95b4))
            return;
    L1db95b4:
        word(call, call.sp() + 0x110) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde8c8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db95d0))
            return;
    L1db95d0:
        word(call, call.sp() + 0x11c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde8d8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db95ec))
            return;
    L1db95ec:
        word(call, call.sp() + 0x128) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde8e8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9608))
            return;
    L1db9608:
        word(call, call.sp() + 0x134) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde8f8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9624))
            return;
    L1db9624:
        word(call, call.sp() + 0x140) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde908;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9640))
            return;
    L1db9640:
        word(call, call.sp() + 0x14c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde918;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db965c))
            return;
    L1db965c:
        word(call, call.sp() + 0x158) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde928;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9678))
            return;
    L1db9678:
        word(call, call.sp() + 0x164) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde938;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db9694))
            return;
    L1db9694:
        word(call, call.sp() + 0x170) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde948;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db96b0))
            return;
    L1db96b0:
        word(call, call.sp() + 0x17c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde958;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db96cc))
            return;
    L1db96cc:
        word(call, call.sp() + 0x188) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1db96e4))
            return;
    L1db96e4:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x133f20, 0x1db96fc))
            return;
    L1db96fc:
        r[2].ud[0] = 2;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b9) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x16;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bb) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b8) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095ba) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        r[6].ud[0] = 4;
        r[7].ud[0] = 0x1e;
        if (call.callGuest(8, 0x143c50, 0x1db973c))
            return;
    L1db973c:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6].ud[0] = 4;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x143c50, 0x1db9754))
            return;
    L1db9754:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde968;
        r[6].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1440d0, 0x1db976c))
            return;
    L1db976c:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db9780))
            return;
    L1db9780:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xe;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db9794))
            return;
    L1db9794:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xd;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db97a8))
            return;
    L1db97a8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xc;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db97bc))
            return;
    L1db97bc:
        w.opBgmStop = 0;
        if (call.callGuest(8, 0x1db0eb0, 0x1db97c8))
            return;
    L1db97c8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        r[6] = {};
        if (call.callGuest(8, 0x145220, 0x1db97dc))
            return;
    L1db97dc:
        r[4].ud[0] = 0xf;
        r[5].ud[0] = 0x10;
        r[6].ud[0] = 0x16;
        f[12] = gpWord(call, -0x7f60);
        if (call.callGuest(8, 0x1db1210, 0x1db97f4)) // OpPlayVolSE__Fiiif
            return;
    L1db97f4:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x145f20, 0x1db9800))
            return;
    L1db9800:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x10;
        r[7].ud[0] = 0x15;
        r[8] = {};
        if (call.callGuest(8, 0x145850, 0x1db981c))
            return;
    L1db981c:
        world().opObjCount = 0;
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1dde978;
        if (call.callGuest(8, 0x1db1400, 0x1db9830)) // OPAnalyz__FPc
            return;
    L1db9830:
        if (call.callGuest(8, 0x1db2930, 0x1db9838))
            return;
    L1db9838:
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6b40;
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[4].ud[0] = 0x44;
    L1db9848:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db9848))
                return;
            goto L1db9848;
        }
        r[4].ud[0] = sx(call.sp() + 0xa20);
        if (call.callGuest(8, 0x127d40, 0x1db9878))
            return;
    L1db9878:
        r[2].ud[0] = 1;
        byte(call, call.sp() + 0xa2c) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1defeb8) = 0;
        r[17] = {};
        goto L1db9ba8;
    L1db9894:
        r[18].ud[0] = sx(r[17].uw[0] << 5);
        r[2].ud[0] = sx(r[18].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x1a0));
        if (r[4].ud[0] == 0)
            goto L1db98dc;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db98b8))
            return;
    L1db98b8:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1db98d8))
            return;
    L1db98d8:
        r[16] = r[2];
    L1db98dc:
        r[2].ud[0] = 4;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db98ec;
        w.opBEntryModel[0] = r[16].uw[0];
    L1db98ec:
        r[2].ud[0] = 5;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1db98fc;
        w.opBEntryModel[1] = r[16].uw[0];
    L1db98fc:
        r[2].ud[0] = sd(r[17].ud[0]) < 54 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1db9928;
        r[1].ud[0] = sd(r[17].ud[0]) < 66 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db9928;
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a278;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[16].uw[0];
    L1db9928:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0xa20);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db9940))
            return;
    L1db9940:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db9950))
            return;
    L1db9950:
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f6b0;
        r[21].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[4] = r[21];
        if (call.callGuest(8, 0x157910, 0x1db9974))
            return;
    L1db9974:
        r[4] = r[21];
        r[5] = r[16];
        r[6] = {};
        if (call.callGuest(8, 0x1570c0, 0x1db9988))
            return;
    L1db9988:
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f798;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f794;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[18].uw[0] + call.sp());
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0x1b0);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0x1ac);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0x1a8);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xdd0) = f[0];
        word(call, call.sp() + 0xdd4) = f[2];
        word(call, call.sp() + 0xdd8) = f[3];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xdd0);
        r[25].ud[0] = sx(word(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1db99f0))
            return;
    L1db99f0:
        r[2].ud[0] = sx(r[18].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0x1bc);
        if (call.callGuest(8, 0x111240, 0x1db9a00))
            return;
    L1db9a00:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9a10))
            return;
    L1db9a10:
        r[19] = r[2];
        r[4].ud[0] = 0xb4;
        if (call.callGuest(8, 0x1103f0, 0x1db9a20))
            return;
    L1db9a20:
        r[4] = r[19];
        r[5] = r[2];
        if (call.callGuest(8, 0x110120, 0x1db9a30))
            return;
    L1db9a30:
        r[20] = r[2];
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9a40))
            return;
    L1db9a40:
        r[2].ud[0] = sx(r[18].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0x1b8);
        if (call.callGuest(8, 0x111240, 0x1db9a50))
            return;
    L1db9a50:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9a60))
            return;
    L1db9a60:
        r[19] = r[2];
        r[4].ud[0] = 0xb4;
        if (call.callGuest(8, 0x1103f0, 0x1db9a70))
            return;
    L1db9a70:
        r[4] = r[19];
        r[5] = r[2];
        if (call.callGuest(8, 0x110120, 0x1db9a80))
            return;
    L1db9a80:
        r[19] = r[2];
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9a90))
            return;
    L1db9a90:
        r[2].ud[0] = sx(r[18].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0x1b4);
        if (call.callGuest(8, 0x111240, 0x1db9aa0))
            return;
    L1db9aa0:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9ab0))
            return;
    L1db9ab0:
        r[22] = r[2];
        r[4].ud[0] = 0xb4;
        if (call.callGuest(8, 0x1103f0, 0x1db9ac0))
            return;
    L1db9ac0:
        r[4] = r[22];
        r[5] = r[2];
        if (call.callGuest(8, 0x110120, 0x1db9ad0))
            return;
    L1db9ad0:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9adc))
            return;
    L1db9adc:
        word(call, call.sp() + 0xde0) = f[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x110648, 0x1db9aec))
            return;
    L1db9aec:
        word(call, call.sp() + 0xde4) = f[0];
        r[4] = r[20];
        if (call.callGuest(8, 0x110648, 0x1db9afc))
            return;
    L1db9afc:
        word(call, call.sp() + 0xde8) = f[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xde0);
        r[25].ud[0] = sx(word(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1db9b18))
            return;
    L1db9b18:
        r[4] = r[21];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde988;
        r[6] = {};
        r[25].ud[0] = sx(word(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1db9b38))
            return;
    L1db9b38:
        r[4] = r[21];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde990;
        r[6] = {};
        r[25].ud[0] = sx(word(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1db9b58))
            return;
    L1db9b58:
        r[2].ud[0] = sx(r[18].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x1a4));
        if (r[4].ud[0] == 0)
            goto L1db9ba4;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db9b78))
            return;
    L1db9b78:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 0xe;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1db9b98))
            return;
    L1db9b98:
        word(call, r[21].uw[0] + 0xd4) = r[2].uw[0];
        r[2].ud[0] = 0xffffffffc1a00000ull;
        word(call, r[21].uw[0] + 0xe0) = r[2].uw[0];
    L1db9ba4:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1db9ba8:
        r[2].ud[0] = sd(r[17].ud[0]) < 68 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db9894))
                return;
            goto L1db9894;
        }
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd73c0;
        r[5].ud[0] = sx(call.sp() + 0xa80);
        r[4].ud[0] = 0x17;
    L1db9bc4:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db9bc4))
                return;
            goto L1db9bc4;
        }
        r[17] = {};
        goto L1db9ea8;
    L1db9bf4:
        r[19].ud[0] = sx(r[17].uw[0] << 5);
        r[2].ud[0] = sx(r[19].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xa80));
        if (r[4].ud[0] == 0)
            goto L1db9c3c;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db9c18))
            return;
    L1db9c18:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defeb0;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1db9c38))
            return;
    L1db9c38:
        r[16] = r[2];
    L1db9c3c:
        if (sd(r[17].ud[0]) <= 0)
            goto L1db9c6c;
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0xa20);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1db9c5c))
            return;
    L1db9c5c:
        r[4] = r[16];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1db9c6c))
            return;
    L1db9c6c:
        if (r[17].ud[0] != 0)
            goto L1db9cdc;
        r[4] = r[16];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde998;
        if (call.callGuest(8, 0x128700, 0x1db9c88))
            return;
    L1db9c88:
        r[18] = r[2];
        r[4].ud[0] = sx(call.sp() + 0xd60);
        r[5].ud[0] = sx(r[18].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1db9c9c))
            return;
    L1db9c9c:
        f[1] = word(call, call.sp() + 0xd64);
        r[2].ud[0] = 0x41f00000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xd64) = f[0];
        f[1] = word(call, call.sp() + 0xd68);
        r[2].ud[0] = 0x43960000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xd68) = f[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0xd60);
        if (call.callGuest(8, 0x127ee0, 0x1db9cdc))
            return;
    L1db9cdc:
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23df0;
        r[21].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[4] = r[21];
        if (call.callGuest(8, 0x157910, 0x1db9d00))
            return;
    L1db9d00:
        r[4] = r[21];
        r[5] = r[16];
        r[6] = {};
        if (call.callGuest(8, 0x1570c0, 0x1db9d14))
            return;
    L1db9d14:
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23ed8;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23ed4;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[19].uw[0] + call.sp());
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0xa90);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xa8c);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xa88);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xdf0) = f[0];
        word(call, call.sp() + 0xdf4) = f[2];
        word(call, call.sp() + 0xdf8) = f[3];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xdf0);
        r[25].ud[0] = sx(word(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1db9d7c))
            return;
    L1db9d7c:
        r[2].ud[0] = sx(r[19].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0xa9c);
        if (call.callGuest(8, 0x111240, 0x1db9d8c))
            return;
    L1db9d8c:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9d9c))
            return;
    L1db9d9c:
        r[18] = r[2];
        r[4].ud[0] = 0xb4;
        if (call.callGuest(8, 0x1103f0, 0x1db9dac))
            return;
    L1db9dac:
        r[4] = r[18];
        r[5] = r[2];
        if (call.callGuest(8, 0x110120, 0x1db9dbc))
            return;
    L1db9dbc:
        r[20] = r[2];
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9dcc))
            return;
    L1db9dcc:
        r[2].ud[0] = sx(r[19].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0xa98);
        if (call.callGuest(8, 0x111240, 0x1db9ddc))
            return;
    L1db9ddc:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9dec))
            return;
    L1db9dec:
        r[18] = r[2];
        r[4].ud[0] = 0xb4;
        if (call.callGuest(8, 0x1103f0, 0x1db9dfc))
            return;
    L1db9dfc:
        r[4] = r[18];
        r[5] = r[2];
        if (call.callGuest(8, 0x110120, 0x1db9e0c))
            return;
    L1db9e0c:
        r[18] = r[2];
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9e1c))
            return;
    L1db9e1c:
        r[2].ud[0] = sx(r[19].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0xa94);
        if (call.callGuest(8, 0x111240, 0x1db9e2c))
            return;
    L1db9e2c:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9e3c))
            return;
    L1db9e3c:
        r[19] = r[2];
        r[4].ud[0] = 0xb4;
        if (call.callGuest(8, 0x1103f0, 0x1db9e4c))
            return;
    L1db9e4c:
        r[4] = r[19];
        r[5] = r[2];
        if (call.callGuest(8, 0x110120, 0x1db9e5c))
            return;
    L1db9e5c:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9e68))
            return;
    L1db9e68:
        word(call, call.sp() + 0xe00) = f[0];
        r[4] = r[18];
        if (call.callGuest(8, 0x110648, 0x1db9e78))
            return;
    L1db9e78:
        word(call, call.sp() + 0xe04) = f[0];
        r[4] = r[20];
        if (call.callGuest(8, 0x110648, 0x1db9e88))
            return;
    L1db9e88:
        word(call, call.sp() + 0xe08) = f[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xe00);
        r[25].ud[0] = sx(word(call, r[21].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1db9ea4))
            return;
    L1db9ea4:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1db9ea8:
        r[2].ud[0] = sd(r[17].ud[0]) < 23 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db9bf4))
                return;
            goto L1db9bf4;
        }
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1dde9a0;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db9ecc))
            return;
    L1db9ecc:
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1defe68) = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1df9e10;
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1dde9b8;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1db9efc))
            return;
    L1db9efc:
        r[4].ud[0] = sx(call.sp() + 0xd70);
        if (call.callGuest(8, 0x127d40, 0x1db9f08))
            return;
    L1db9f08:
        byte(call, call.sp() + 0xd78) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1df9ecc));
        r[5].ud[0] = sx(call.sp() + 0xd70);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1db9f28))
            return;
    L1db9f28:
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfa100) = r[2].uw[0];
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfa108) = f[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfa114) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfa118) = 0;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a200;
        if (call.callGuest(8, 0x165c90, 0x1db9f60))
            return;
    L1db9f60:
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a210) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a214) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a228) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a224) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a220) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a238) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a234) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a230) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a244) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a240) = 0;
        r[2].ud[0] = 0xffffffffbf000000ull;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a248) = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a200;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde9c8;
        if (call.callGuest(8, 0x105568, 0x1db9fd4))
            return;
    L1db9fd4:
        r[4].ud[0] = sx(w.opBEntryModel[0]);
        r[2].ud[0] = 0x1e30000;
        r[5].ud[0] = 0x1e2a200;
        if (call.callGuest(8, 0x165d00, 0x1db9fe8))
            return;
    L1db9fe8:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a290;
        if (call.callGuest(8, 0x165c90, 0x1db9ff8))
            return;
    L1db9ff8:
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2a0) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2a4) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2b8) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2b4) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2b0) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2c8) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2c4) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2c0) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2d4) = 0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2d0) = 0;
        r[2].ud[0] = 0xffffffffbf000000ull;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2a2d8) = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2a290;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde9c8;
        if (call.callGuest(8, 0x105568, 0x1dba06c))
            return;
    L1dba06c:
        r[4].ud[0] = sx(w.opBEntryModel[1]);
        r[2].ud[0] = 0x1e30000;
        r[5].ud[0] = 0x1e2a290;
        if (call.callGuest(8, 0x165d00, 0x1dba080))
            return;
    L1dba080:
        r[16] = {};
        goto L1dba178;
    L1dba08c:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a380;
        r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x165c90, 0x1dba0b0))
            return;
    L1dba0b0:
        r[3].ud[0] = 3;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a390;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 4;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a394;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x42a00000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a3a8;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a3a4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a3a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x43000000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a3b8;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a3b4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a3b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[4] = r[18];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dde9d0;
        if (call.callGuest(8, 0x105568, 0x1dba154))
            return;
    L1dba154:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2a350;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5] = r[18];
        if (call.callGuest(8, 0x165d00, 0x1dba174))
            return;
    L1dba174:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dba178:
        r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dba08c))
                return;
            goto L1dba08c;
        }
        w.opBClearedWord = 0;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b20) = 0;
        call.close(0xe10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db9470, 0x1db94a4, 0x1db94d0, 0x1db94c8, 0x1db94f0, 0x1db950c, 0x1db9528, 0x1db9544,
                              0x1db9560, 0x1db957c, 0x1db9598, 0x1db95b4, 0x1db95d0, 0x1db95ec, 0x1db9608, 0x1db9624,
                              0x1db9640, 0x1db965c, 0x1db9678, 0x1db9694, 0x1db96b0, 0x1db96cc, 0x1db96e4, 0x1db96fc,
                              0x1db973c, 0x1db9754, 0x1db976c, 0x1db9780, 0x1db9794, 0x1db97a8, 0x1db97bc, 0x1db97c8,
                              0x1db97dc, 0x1db97f4, 0x1db9800, 0x1db981c, 0x1db9830, 0x1db9838, 0x1db9848, 0x1db9878,
                              0x1db98b8, 0x1db98d8, 0x1db9940, 0x1db9950, 0x1db9974, 0x1db9988, 0x1db99f0, 0x1db9a00,
                              0x1db9a10, 0x1db9a20, 0x1db9a30, 0x1db9a40, 0x1db9a50, 0x1db9a60, 0x1db9a70, 0x1db9a80,
                              0x1db9a90, 0x1db9aa0, 0x1db9ab0, 0x1db9ac0, 0x1db9ad0, 0x1db9adc, 0x1db9aec, 0x1db9afc,
                              0x1db9b18, 0x1db9b38, 0x1db9b58, 0x1db9b78, 0x1db9b98, 0x1db9894, 0x1db9bc4, 0x1db9c18,
                              0x1db9c38, 0x1db9c5c, 0x1db9c6c, 0x1db9c88, 0x1db9c9c, 0x1db9cdc, 0x1db9d00, 0x1db9d14,
                              0x1db9d7c, 0x1db9d8c, 0x1db9d9c, 0x1db9dac, 0x1db9dbc, 0x1db9dcc, 0x1db9ddc, 0x1db9dec,
                              0x1db9dfc, 0x1db9e0c, 0x1db9e1c, 0x1db9e2c, 0x1db9e3c, 0x1db9e4c, 0x1db9e5c, 0x1db9e68,
                              0x1db9e78, 0x1db9e88, 0x1db9ea4, 0x1db9bf4, 0x1db9ecc, 0x1db9efc, 0x1db9f08, 0x1db9f28,
                              0x1db9f60, 0x1db9fd4, 0x1db9fe8, 0x1db9ff8, 0x1dba06c, 0x1dba080, 0x1dba0b0, 0x1dba154,
                              0x1dba174, 0x1dba08c);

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
    L1dbc04c:
        if (call.callGuest(8, 0x13ee30, 0x1dbc054)) // ReadBGSync
            return;
    L1dbc054:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbc04c))
                return;
            goto L1dbc04c;
        }
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd7b60;
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[4].ud[0] = 9;
    L1dbc06c:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbc06c))
                return;
            goto L1dbc06c;
        }
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded08;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc0a8)) // GetPackFile
            return;
    L1dbc0a8:
        r[16].ud[0] = sx(call.sp() + 0xa8);
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded18;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc0c8)) // GetPackFile
            return;
    L1dbc0c8:
        r[17].ud[0] = sx(call.sp() + 0xb4);
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded28;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc0e8)) // GetPackFile
            return;
    L1dbc0e8:
        r[18].ud[0] = sx(call.sp() + 0xc0);
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded38;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc108)) // GetPackFile
            return;
    L1dbc108:
        r[19].ud[0] = sx(call.sp() + 0xcc);
        word(call, r[19].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc128)) // GetPackFile
            return;
    L1dbc128:
        r[20].ud[0] = sx(call.sp() + 0xd8);
        word(call, r[20].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc148)) // GetPackFile
            return;
    L1dbc148:
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc164)) // GetPackFile
            return;
    L1dbc164:
        word(call, call.sp() + 0xf0) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc180)) // GetPackFile
            return;
    L1dbc180:
        word(call, call.sp() + 0xfc) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc19c)) // GetPackFile
            return;
    L1dbc19c:
        word(call, call.sp() + 0x108) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc1b8)) // GetPackFile
            return;
    L1dbc1b8:
        word(call, call.sp() + 0x114) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeda8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc1d4)) // GetPackFile
            return;
    L1dbc1d4:
        word(call, call.sp() + 0x120) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedb8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc1f0)) // GetPackFile
            return;
    L1dbc1f0:
        word(call, call.sp() + 0x12c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedc8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc20c)) // GetPackFile
            return;
    L1dbc20c:
        word(call, call.sp() + 0x138) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedd8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc228)) // GetPackFile
            return;
    L1dbc228:
        word(call, call.sp() + 0x144) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddede8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc244)) // GetPackFile
            return;
    L1dbc244:
        word(call, call.sp() + 0x150) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddedf8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc260)) // GetPackFile
            return;
    L1dbc260:
        word(call, call.sp() + 0x15c) = r[2].uw[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee08;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc27c)) // GetPackFile
            return;
    L1dbc27c:
        word(call, call.sp() + 0x168) = r[2].uw[0];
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
        word(call, call.sp() + 0x60) = r[2].uw[0];
        r[2].ud[0] = 0xc;
        word(call, call.sp() + 0x64) = r[2].uw[0];
        word(call, call.sp() + 0x68) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc304)) // GetPackFile
            return;
    L1dbc304:
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[2].ud[0] = 0xc;
        word(call, call.sp() + 0x70) = r[2].uw[0];
        word(call, call.sp() + 0x74) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc32c)) // GetPackFile
            return;
    L1dbc32c:
        word(call, call.sp() + 0x78) = r[2].uw[0];
        r[2].ud[0] = 2;
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        word(call, call.sp() + 0x80) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc354)) // GetPackFile
            return;
    L1dbc354:
        word(call, call.sp() + 0x84) = r[2].uw[0];
        r[2].ud[0] = 2;
        word(call, call.sp() + 0x88) = r[2].uw[0];
        word(call, call.sp() + 0x8c) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc37c)) // GetPackFile
            return;
    L1dbc37c:
        word(call, call.sp() + 0x90) = r[2].uw[0];
        r[2].ud[0] = 0xd;
        word(call, call.sp() + 0x94) = r[2].uw[0];
        word(call, call.sp() + 0x98) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc3a4)) // GetPackFile
            return;
    L1dbc3a4:
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[2].ud[0] = 0xe;
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        word(call, call.sp() + 0xa4) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddee98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc3cc)) // GetPackFile
            return;
    L1dbc3cc:
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 7;
        word(call, call.sp() + 0xac) = r[2].uw[0];
        word(call, call.sp() + 0xb0) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeea8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc3f4)) // GetPackFile
            return;
    L1dbc3f4:
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 7;
        word(call, call.sp() + 0xb8) = r[2].uw[0];
        word(call, call.sp() + 0xbc) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeeb8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc41c)) // GetPackFile
            return;
    L1dbc41c:
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 8;
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        word(call, call.sp() + 0xc8) = 0;
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeec8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbc444)) // GetPackFile
            return;
    L1dbc444:
        word(call, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 8;
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        word(call, call.sp() + 0xd4) = 0;
        word(call, r[20].uw[0]) = 0;
        word(call, call.sp() + 0xdc) = 0;
        word(call, call.sp() + 0xe0) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x133f20, 0x1dbc478)) // CTextureManager::LoadTextureBlock
            return;
    L1dbc478:
        r[4].ud[0] = 2;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bb) = static_cast<uint8_t>(r[4].uw[0]);
        r[3].ud[0] = 0xd;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bc) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bd) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = 3;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b9) = static_cast<uint8_t>(r[6].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bb) = static_cast<uint8_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bc) = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bd) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095be) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095bf) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095c0) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095c1) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 8;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095c2) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 9;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095c3) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095c4) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0xf;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b1) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b4) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x10;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b3) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 0x11;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b5) = static_cast<uint8_t>(r[2].uw[0]);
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
        r[2].ud[0] = 0x42480000;
        f[12] = r[2].uw[0];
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
        r[2].ud[0] = 0x42480000;
        f[12] = r[2].uw[0];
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
        r[2].ud[0] = 0x42c80000;
        f[12] = r[2].uw[0];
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
        word(call, 0x1defe08) = 0;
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
        byte(call, call.sp() + 0x1b8) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1dfc22c));
        r[5].ud[0] = sx(call.sp() + 0x1b0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc6fc)) // CFrame::SetAttr
            return;
    L1dbc6fc:
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfc460) = r[2].uw[0];
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfc468) = f[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfc474) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfc478) = 0;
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
        byte(call, call.sp() + 0x218) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1e02c4c));
        r[5].ud[0] = sx(call.sp() + 0x210);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc778)) // CFrame::SetAttr
            return;
    L1dbc778:
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e02e80) = r[2].uw[0];
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e02e88) = f[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e02e94) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e02e98) = 0;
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
        byte(call, call.sp() + 0x278) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1e03dfc));
        r[5].ud[0] = sx(call.sp() + 0x270);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc7f4)) // CFrame::SetAttr
            return;
    L1dbc7f4:
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e04030) = r[2].uw[0];
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e04038) = f[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e04044) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e04048) = 0;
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
        byte(call, call.sp() + 0x2d8) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1dfd3dc));
        r[5].ud[0] = sx(call.sp() + 0x2d0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc870)) // CFrame::SetAttr
            return;
    L1dbc870:
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfd610) = r[2].uw[0];
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfd618) = f[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfd624) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfd628) = 0;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1defe68) = 0;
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
        byte(call, call.sp() + 0x338) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1dfe58c));
        r[5].ud[0] = sx(call.sp() + 0x330);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbc8f4)) // CFrame::SetAttr
            return;
    L1dbc8f4:
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfe7c0) = r[2].uw[0];
        f[0] = gpWord(call, -0x7d6c);
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfe7c8) = f[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfe7d4) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dfe7d8) = 0;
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
    L1dbc94c:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ab70;
        r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x165c90, 0x1dbc970)) // OBJ_ANIME_SEQ::Initialize
            return;
    L1dbc970:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ab80;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ab84;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ab98;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ab94;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ab90;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2aba8;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2aba4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2aba0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2abb4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2abb0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = 0xffffffffbf000000ull;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2abb8;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbc94c))
                return;
            goto L1dbc94c;
        }
        r[16] = {};
        goto L1dbcb5c;
    L1dbca70:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2acf0;
        r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x165c90, 0x1dbca94)) // OBJ_ANIME_SEQ::Initialize
            return;
    L1dbca94:
        r[3].ud[0] = 3;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad00;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 4;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad04;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x42a00000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad18;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad14;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad10;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x43000000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad28;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad24;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2ad20;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[4] = r[18];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddef58;
        if (call.callGuest(8, 0x105568, 0x1dbcb38)) // strcpy
            return;
    L1dbcb38:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2acc0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5] = r[18];
        if (call.callGuest(8, 0x165d00, 0x1dbcb58)) // InitObjAnime
            return;
    L1dbcb58:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbcb5c:
        r[2].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbca70))
                return;
            goto L1dbca70;
        }
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b170;
        if (call.callGuest(8, 0x165c90, 0x1dbcb78)) // OBJ_ANIME_SEQ::Initialize
            return;
    L1dbcb78:
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b180) = r[2].uw[0];
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b184) = r[2].uw[0];
        r[2].ud[0] = 0x42dc0000;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b190) = r[2].uw[0];
        r[2].ud[0] = 0x42f00000;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b198) = r[2].uw[0];
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b194) = r[2].uw[0];
        r[2].ud[0] = 0x43000000;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b1a0) = r[2].uw[0];
        r[2].ud[0] = 0x42fa0000;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b1a8) = r[2].uw[0];
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2b1a4) = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b170;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddef60;
        if (call.callGuest(8, 0x105568, 0x1dbcbe8)) // strcpy
            return;
    L1dbcbe8:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2ace0));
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
        r[2].ud[0] = 0x40000000;
        f[15] = r[2].uw[0];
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
    L1dbccf4:
        r[6] = {};
        goto L1dbcd28;
    L1dbcd00:
        r[3].ud[0] = sx(r[5].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2bb90;
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1dbcd28:
        r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbcd00))
                return;
            goto L1dbcd00;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dbcd38:
        r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbccf4))
                return;
            goto L1dbccf4;
        }
        r[5] = {};
        goto L1dbcd88;
    L1dbcd50:
        r[3].ud[0] = sx(r[5].uw[0] << 3);
        r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 6);
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2c494;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2c490;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dbcd88:
        r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbcd50))
                return;
            goto L1dbcd50;
        }
        w.opCBeamPoint = 0;
        r[3].ud[0] = 0x3f800000;
        w.opCGlow = r[3].uw[0];
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b20) = 0;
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
        word(call, call.sp()) = f[20];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dda960;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 2;
    L1dc24cc:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dc24cc))
                return;
            goto L1dc24cc;
        }
        r[2].ud[0] = dword(call, r[5].uw[0]);
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de2064);
        if (r[2].ud[0] == 0)
            goto L1dc2b6c;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc2524;
        r[2].ud[0] = 0x40900000;
        f[20] = r[2].uw[0];
        goto L1dc252c;
    L1dc2524:
        r[2].ud[0] = 0x41000000;
        f[20] = r[2].uw[0];
    L1dc252c:
        r[1].ud[0] = 0x1de0000;
        r[16].ud[0] = sx(word(call, 0x1de2060));
        r[1].ud[0] = 0x1de0000;
        r[2].ud[0] = byte(call, 0x1de2065);
        if (r[2].ud[0] == 0)
            goto L1dc29ac;
        r[2].ud[0] = sx(w.opCBeamPoint);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(word(call, 0x1df114c));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
        if (call.callGuest(8, 0x128700, 0x1dc2564)) // CFrame::SearchFrame
            return;
    L1dc2564:
        r[3].ud[0] = sx(w.opCBeamPoint);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        w.opCBeamPoint = r[3].uw[0];
        if (r[2].ud[0] == 0)
            goto L1dc25ac;
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1281b0, 0x1dc2588)) // CFrame::GetLWMatrix
            return;
    L1dc2588:
        f[0] = word(call, call.sp() + 0xc0);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1dda990) = f[0];
        f[0] = word(call, call.sp() + 0xc4);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1dda994) = f[0];
        f[0] = word(call, call.sp() + 0xc8);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1dda998) = f[0];
    L1dc25ac:
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf9b0;
        if (call.callGuest(8, 0x128700, 0x1dc25d8)) // CFrame::SearchFrame
            return;
    L1dc25d8:
        if (r[2].ud[0] == 0)
            goto L1dc2614;
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1281b0, 0x1dc25f0)) // CFrame::GetLWMatrix
            return;
    L1dc25f0:
        f[0] = word(call, call.sp() + 0xc0);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1dda9a0) = f[0];
        f[0] = word(call, call.sp() + 0xc4);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1dda9a4) = f[0];
        f[0] = word(call, call.sp() + 0xc8);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1dda9a8) = f[0];
    L1dc2614:
        r[2].ud[0] = sx(w.opCBeamPoint);
        r[3].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dc2634;
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dc27f0;
    L1dc2634:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bdf0;
        r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(r[18].uw[0] + 0x3c0);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dda9a0;
        if (call.callGuest(8, 0x121830, 0x1dc2668)) // sceVu0CopyVector
            return;
    L1dc2668:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c4a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[20];
        r[16] = {};
        goto L1dc277c;
    L1dc2684:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dda990;
        if (call.callGuest(8, 0x121830, 0x1dc269c)) // sceVu0CopyVector
            return;
    L1dc269c:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c1c0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(0 - r[16].uw[0]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c1c4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c3a4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        if (r[2].ud[0] != 0)
            goto L1dc2710;
        call.ctx->pc = 0x1dc270c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1dc2710:
        r[2].ud[0] = call.ctx->lo;
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c2b4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[1];
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc2764;
        }
        word(call, r[3].uw[0]) = r[2].uw[0];
    L1dc2764:
        r[3].ud[0] = 1;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c494;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc277c:
        r[2].ud[0] = sd(r[16].ud[0]) < 60 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc2684))
                return;
            goto L1dc2684;
        }
        r[5] = {};
        goto L1dc27b4;
    L1dc2794:
        r[4].ud[0] = 0x41a00000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c2b4;
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dc27b4:
        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc2794))
                return;
            goto L1dc2794;
        }
        r[3].ud[0] = 0x43000000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c490;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x42400000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c3a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        goto L1dc2b64;
    L1dc27f0:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bdf0;
        r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(r[18].uw[0] + 0x3c0);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dda9a0;
        if (call.callGuest(8, 0x121830, 0x1dc2824)) // sceVu0CopyVector
            return;
    L1dc2824:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c4a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[20];
        r[16] = {};
        goto L1dc2938;
    L1dc2840:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dda990;
        if (call.callGuest(8, 0x121830, 0x1dc2858)) // sceVu0CopyVector
            return;
    L1dc2858:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c1c0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(0 - r[16].uw[0]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c1c4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c3a4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        if (r[2].ud[0] != 0)
            goto L1dc28cc;
        call.ctx->pc = 0x1dc28c8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1dc28cc:
        r[2].ud[0] = call.ctx->lo;
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c2b4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[1];
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc2920;
        }
        word(call, r[3].uw[0]) = r[2].uw[0];
    L1dc2920:
        r[3].ud[0] = 1;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c494;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc2938:
        r[2].ud[0] = sd(r[16].ud[0]) < 60 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc2840))
                return;
            goto L1dc2840;
        }
        r[5] = {};
        goto L1dc2970;
    L1dc2950:
        r[4].ud[0] = 0x41a00000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c2b4;
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dc2970:
        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc2950))
                return;
            goto L1dc2950;
        }
        r[3].ud[0] = 0x43000000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c490;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 0x42000000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c3a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        goto L1dc2b64;
    L1dc29ac:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bdf0;
        r[19].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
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
        r[2].ud[0] = 0x1e2c4a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[20];
        r[16] = {};
        goto L1dc2afc;
    L1dc2a08:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[4].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[18].uw[0] + 0x570);
        if (call.callGuest(8, 0x121830, 0x1dc2a1c)) // sceVu0CopyVector
            return;
    L1dc2a1c:
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c1c0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(0 - r[16].uw[0]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c1c4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c3a4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        if (r[2].ud[0] != 0)
            goto L1dc2a90;
        call.ctx->pc = 0x1dc2a8c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1dc2a90:
        r[2].ud[0] = call.ctx->lo;
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c2b4;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[3].uw[0]) = f[1];
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc2ae4;
        }
        word(call, r[3].uw[0]) = r[2].uw[0];
    L1dc2ae4:
        r[3].ud[0] = 1;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c494;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc2afc:
        r[2].ud[0] = sd(r[16].ud[0]) < 60 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc2a08))
                return;
            goto L1dc2a08;
        }
        r[5] = {};
        goto L1dc2b34;
    L1dc2b14:
        r[4].ud[0] = 0x41a00000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c2b4;
        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dc2b34:
        r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc2b14))
                return;
            goto L1dc2b14;
        }
        r[3].ud[0] = 0x43000000;
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c490;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2c3a0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
    L1dc2b64:
        r[1].ud[0] = 0x1de0000;
        byte(call, 0x1de2064) = static_cast<uint8_t>(0);
    L1dc2b6c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x11;
        if (call.callGuest(8, 0x133070, 0x1dc2b84)) // CTextureManager::ReloadTexture
            return;
    L1dc2b84:
        r[16] = {};
        goto L1dc2bf8;
    L1dc2b90:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dc2bc4;
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bdf0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1dae340, 0x1dc2bc4)) // CMajinBeem::Step
            return;
    L1dc2bc4:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bdf0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[5].ud[0] = 0x1e095e0;
        if (call.callGuest(8, 0x1dadd50, 0x1dc2bf4)) // CMajinBeem::Draw
            return;
    L1dc2bf4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc2bf8:
        r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc2b90))
                return;
            goto L1dc2b90;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = byte(call, 0x1de1b64);
        if (r[3].ud[0] == 0)
            goto L1dc2d0c;
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[3].ud[0] = 5;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1dc2d0c;
        r[3].ud[0] = sx(w.opCBeamPoint);
        r[2].ud[0] = r[3].ud[0] ^ 0;
        r[2].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
        if (r[2].ud[0] == 0)
            goto L1dc2c48;
        r[2] = {};
        goto L1dc2c4c;
    L1dc2c48:
        r[2].ud[0] = sx(r[3].uw[0] - 0x1);
    L1dc2c4c:
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(word(call, 0x1df114c));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
        if (call.callGuest(8, 0x128700, 0x1dc2c68)) // CFrame::SearchFrame
            return;
    L1dc2c68:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc2d0c;
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x1281b0, 0x1dc2c80)) // CFrame::GetLWMatrix
            return;
    L1dc2c80:
        f[0] = word(call, call.sp() + 0x110);
        word(call, call.sp() + 0xd0) = f[0];
        f[0] = word(call, call.sp() + 0x114);
        word(call, call.sp() + 0xd4) = f[0];
        f[0] = word(call, call.sp() + 0x118);
        word(call, call.sp() + 0xd8) = f[0];
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        world().opBScene = r[2].uw[0];
        r[2].ud[0] = sx(world().opBScene);
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dc2ccc)) // sceVu0CopyVector
            return;
    L1dc2ccc:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de2060));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2bdf0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[5].ud[0] = 0x1e095e0;
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x1dadfa0, 0x1dc2d0c)) // CMajinBeem::Draw2
            return;
    L1dc2d0c:
        f[20] = word(call, call.sp());
        call.close(0x130, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc24a0, 0x1dc24cc, 0x1dc2564, 0x1dc2588, 0x1dc25d8, 0x1dc25f0, 0x1dc2668, 0x1dc269c,
                              0x1dc2684, 0x1dc2794, 0x1dc2824, 0x1dc2858, 0x1dc2840, 0x1dc2950, 0x1dc29ec, 0x1dc2a1c,
                              0x1dc2a08, 0x1dc2b14, 0x1dc2b84, 0x1dc2bc4, 0x1dc2bf4, 0x1dc2b90, 0x1dc2c68, 0x1dc2c80,
                              0x1dc2ccc, 0x1dc2d0c);

    // void OpB_DrawProcess(): the opening's second part drawn: its scene (opBScene), the dancers, the map.
    DC_OVERLAY_ROUTINE(title, 0x1dbb220, "OpB_DrawProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dbb258: goto L1dbb258;
        case 0x1dbb270: goto L1dbb270;
        case 0x1dbb2cc: goto L1dbb2cc;
        case 0x1dbb2a4: goto L1dbb2a4;
        case 0x1dbb2f4: goto L1dbb2f4;
        case 0x1dbb328: goto L1dbb328;
        case 0x1dbb300: goto L1dbb300;
        case 0x1dbb348: goto L1dbb348;
        case 0x1dbb358: goto L1dbb358;
        case 0x1dbb36c: goto L1dbb36c;
        case 0x1dbb384: goto L1dbb384;
        case 0x1dbb3b8: goto L1dbb3b8;
        case 0x1dbb3d4: goto L1dbb3d4;
        case 0x1dbb3e4: goto L1dbb3e4;
        case 0x1dbb4bc: goto L1dbb4bc;
        case 0x1dbb500: goto L1dbb500;
        case 0x1dbb3f0: goto L1dbb3f0;
        case 0x1dbb540: goto L1dbb540;
        case 0x1dbb564: goto L1dbb564;
        case 0x1dbb580: goto L1dbb580;
        case 0x1dbb58c: goto L1dbb58c;
        case 0x1dbb5ec: goto L1dbb5ec;
        case 0x1dbb608: goto L1dbb608;
        case 0x1dbb598: goto L1dbb598;
        case 0x1dbb624: goto L1dbb624;
        case 0x1dbb680: goto L1dbb680;
        case 0x1dbb6ac: goto L1dbb6ac;
        case 0x1dbb6bc: goto L1dbb6bc;
        case 0x1dbb6d4: goto L1dbb6d4;
        case 0x1dbb6f0: goto L1dbb6f0;
        case 0x1dbb630: goto L1dbb630;
        case 0x1dbb72c: goto L1dbb72c;
        case 0x1dbb748: goto L1dbb748;
        case 0x1dbb758: goto L1dbb758;
        case 0x1dbb784: goto L1dbb784;
        case 0x1dbb7a0: goto L1dbb7a0;
        case 0x1dbb7ac: goto L1dbb7ac;
        case 0x1dbb804: goto L1dbb804;
        case 0x1dbb7e0: goto L1dbb7e0;
        case 0x1dbb830: goto L1dbb830;
        case 0x1dbb83c: goto L1dbb83c;
        case 0x1dbb868: goto L1dbb868;
        case 0x1dbb888: goto L1dbb888;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0xffff;
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x3f000000;
        f[13] = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        f[12] = word(call, 0x1c756c0);
        if (call.callGuest(8, 0x12d6e0, 0x1dbb258)) // MGSetRenderInfo
            return;
    L1dbb258:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x133070, 0x1dbb270)) // CTextureManager::ReloadTexture
            return;
    L1dbb270:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dbb340;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dbb298;
        goto L1dbb358;
    L1dbb298:
        r[16] = {};
        goto L1dbb2d0;
    L1dbb2a4:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f6b0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dbb2cc))
            return;
    L1dbb2cc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbb2d0:
        r[2].ud[0] = sd(r[16].ud[0]) < 68 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbb2a4))
                return;
            goto L1dbb2a4;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0xb;
        if (call.callGuest(8, 0x133070, 0x1dbb2f4)) // CTextureManager::ReloadTexture
            return;
    L1dbb2f4:
        r[16] = {};
        goto L1dbb32c;
    L1dbb300:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23df0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x94));
        if (call.callGuest(8, r[25].uw[0], 0x1dbb328))
            return;
    L1dbb328:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbb32c:
        r[2].ud[0] = sd(r[16].ud[0]) < 23 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbb300))
                return;
            goto L1dbb300;
        }
        goto L1dbb358;
    L1dbb340:
        if (call.callGuest(8, 0x1dbb8a0, 0x1dbb348)) // setTexAnime
            return;
    L1dbb348:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2aa40;
        if (call.callGuest(8, 0x1576c0, 0x1dbb358)) // CMapObject::Draw
            return;
    L1dbb358:
        r[2].ud[0] = sx(world().opObjCount);
        if (sd(r[2].ud[0]) <= 0)
            goto L1dbb514;
        if (call.callGuest(8, 0x12e280, 0x1dbb36c)) // GetVif1Packet
            return;
    L1dbb36c:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1dbb384)) // CTextureManager::ReloadTexture
            return;
    L1dbb384:
        r[3].ud[0] = sx(w.opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        w.opBScene = r[2].uw[0];
        r[2].ud[0] = sx(w.opBScene);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dbb3b8)) // sceVu0CopyVector
            return;
    L1dbb3b8:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dbb3d4;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28f80;
        if (call.callGuest(8, 0x1616f0, 0x1dbb3d4)) // CFireOmni::FireStep
            return;
    L1dbb3d4:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28f80;
        if (call.callGuest(8, 0x1617c0, 0x1dbb3e4)) // CFireOmni::FireCreate
            return;
    L1dbb3e4:
        r[16] = {};
        goto L1dbb504;
    L1dbb3f0:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d728;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[3] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d724;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[2] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1d720;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e28fa0) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[2]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e28fa4) = f[0];
        f[0] = bozo::fmul(call.ctx, f[1], f[3]);
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e28fa8) = f[0];
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e28fac) = r[2].uw[0];
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dea0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = 1;
        if (r[2].ud[0] != r[5].ud[0])
            goto L1dbb4c4;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28f80;
        r[6] = r[5];
        r[2].ud[0] = 0x1e10000;
        r[7].ud[0] = 0x1e095e0;
        r[8].ud[0] = sx(call.sp() + 0x40);
        f[12] = word(call, r[3].uw[0]);
        r[9].ud[0] = 3;
        if (call.callGuest(8, 0x161ac0, 0x1dbb4bc)) // CFireOmni::DrawFire
            return;
    L1dbb4bc:
        goto L1dbb500;
    L1dbb4c4:
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1dd20;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[13] = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28f80;
        r[6] = r[5];
        r[2].ud[0] = 0x1e10000;
        r[7].ud[0] = 0x1e095e0;
        r[8].ud[0] = sx(call.sp() + 0x40);
        f[12] = word(call, r[3].uw[0]);
        r[9].ud[0] = 2;
        if (call.callGuest(8, 0x161ac0, 0x1dbb500)) // CFireOmni::DrawFire
            return;
    L1dbb500:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbb504:
        r[2].ud[0] = sx(world().opObjCount);
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbb3f0))
                return;
            goto L1dbb3f0;
        }
    L1dbb514:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b14));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1dbb54c;
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1df8d1c));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeb48;
        if (call.callGuest(8, 0x128700, 0x1dbb540)) // CFrame::SearchFrame
            return;
    L1dbb540:
        if (r[2].ud[0] == 0)
            goto L1dbb54c;
        half(call, r[2].uw[0] + 0xb0) = static_cast<uint16_t>(0);
    L1dbb54c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dbb564)) // CTextureManager::ReloadTexture
            return;
    L1dbb564:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeb58;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dbb580)) // CTextureManager::GetTexture
            return;
    L1dbb580:
        r[4].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x1308a0, 0x1dbb58c)) // MGBeginDrawShadow
            return;
    L1dbb58c:
        r[16].ud[0] = 8;
        goto L1dbb60c;
    L1dbb598:
        r[2].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b30;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = byte(call, r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto L1dbb608;
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dbb5ec;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x138c90, 0x1dbb5ec)) // CCharacter::ShadowStep
            return;
    L1dbb5ec:
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x139700, 0x1dbb608)) // CCharacter::DrawShadow
            return;
    L1dbb608:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbb60c:
        r[2].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbb598))
                return;
            goto L1dbb598;
        }
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dbb624)) // MGEndDrawShadow
            return;
    L1dbb624:
        r[16].ud[0] = 8;
        goto L1dbb6f4;
    L1dbb630:
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de1b30;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = byte(call, r[3].uw[0]);
        if (r[3].ud[0] == 0)
            goto L1dbb6f0;
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e095b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1dbb680)) // CTextureManager::ReloadTexture
            return;
    L1dbb680:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dbb6bc;
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4] = r[17];
        if (call.callGuest(8, 0x138530, 0x1dbb6ac)) // CCharacter::Step
            return;
    L1dbb6ac:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x138e50, 0x1dbb6bc)) // CCharacter::ClothStep
            return;
    L1dbb6bc:
        r[2].ud[0] = 9;
        if (r[16].ud[0] != r[2].ud[0])
            goto L1dbb6d4;
        r[4] = r[16];
        if (call.callGuest(8, 0x1dbba90, 0x1dbb6d4)) // FaceChange
            return;
    L1dbb6d4:
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x139310, 0x1dbb6f0)) // CCharacter::Draw
            return;
    L1dbb6f0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbb6f4:
        r[3].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbb630))
                return;
            goto L1dbb630;
        }
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1dbb758;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x16;
        if (call.callGuest(8, 0x133070, 0x1dbb72c)) // CTextureManager::ReloadTexture
            return;
    L1dbb72c:
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] != 0)
            goto L1dbb748;
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28fc0;
        if (call.callGuest(8, 0x138530, 0x1dbb748)) // CCharacter::Step
            return;
    L1dbb748:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e28fc0;
        if (call.callGuest(8, 0x139310, 0x1dbb758)) // CCharacter::Draw
            return;
    L1dbb758:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1dbb83c;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x17;
        if (call.callGuest(8, 0x133070, 0x1dbb784)) // CTextureManager::ReloadTexture
            return;
    L1dbb784:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeb58;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dbb7a0)) // CTextureManager::GetTexture
            return;
    L1dbb7a0:
        r[4].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x1308a0, 0x1dbb7ac)) // MGBeginDrawShadow
            return;
    L1dbb7ac:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dbb81c;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dbb7d4;
        goto L1dbb830;
    L1dbb7d4:
        r[16] = {};
        goto L1dbb808;
    L1dbb7e0:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f6b0;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5] = {};
        if (call.callGuest(8, 0x157760, 0x1dbb804)) // CMapObject::DrawShadow
            return;
    L1dbb804:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbb808:
        r[2].ud[0] = sd(r[16].ud[0]) < 68 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbb7e0))
                return;
            goto L1dbb7e0;
        }
        goto L1dbb830;
    L1dbb81c:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2aa40;
        r[5] = {};
        if (call.callGuest(8, 0x157760, 0x1dbb830)) // CMapObject::DrawShadow
            return;
    L1dbb830:
        r[4].ud[0] = 0x34;
        if (call.callGuest(8, 0x130b30, 0x1dbb83c)) // MGEndDrawShadow
            return;
    L1dbb83c:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1dbb888;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x15;
        if (call.callGuest(8, 0x133070, 0x1dbb868)) // CTextureManager::ReloadTexture
            return;
    L1dbb868:
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7598));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = 2;
        r[6].ud[0] = 0x40;
        r[7] = {};
        if (call.callGuest(8, 0x1652c0, 0x1dbb888)) // DepthOfField
            return;
    L1dbb888:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbb220, 0x1dbb258, 0x1dbb270, 0x1dbb2cc, 0x1dbb2a4, 0x1dbb2f4, 0x1dbb328, 0x1dbb300,
                              0x1dbb348, 0x1dbb358, 0x1dbb36c, 0x1dbb384, 0x1dbb3b8, 0x1dbb3d4, 0x1dbb3e4, 0x1dbb4bc,
                              0x1dbb500, 0x1dbb3f0, 0x1dbb540, 0x1dbb564, 0x1dbb580, 0x1dbb58c, 0x1dbb5ec, 0x1dbb608,
                              0x1dbb598, 0x1dbb624, 0x1dbb680, 0x1dbb6ac, 0x1dbb6bc, 0x1dbb6d4, 0x1dbb6f0, 0x1dbb630,
                              0x1dbb72c, 0x1dbb748, 0x1dbb758, 0x1dbb784, 0x1dbb7a0, 0x1dbb7ac, 0x1dbb804, 0x1dbb7e0,
                              0x1dbb830, 0x1dbb83c, 0x1dbb868, 0x1dbb888);

    // void MoveDancers(): the opening's dancers stepped by their scene (opDancerScene).
    DC_OVERLAY_ROUTINE(title, 0x1db75d0, "MoveDancers__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db75f0: goto L1db75f0;
        case 0x1db7670: goto L1db7670;
        case 0x1db7688: goto L1db7688;
        case 0x1db76e8: goto L1db76e8;
        case 0x1db76f4: goto L1db76f4;
        case 0x1db7704: goto L1db7704;
        case 0x1db7710: goto L1db7710;
        case 0x1db7640: goto L1db7640;
        default: break;
        }
        call.open(0x100, saves);
        r[3].ud[0] = 0x1dd0000;
        r[7].ud[0] = 0x1dd6700;
        r[6].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = 4;
    L1db75f0:
        lq(call.ram, r[7].uw[0], &r[4]);
        lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        sq(call.ram, r[6].uw[0], &r[4]);
        sq(call.ram, (r[6].uw[0] + 0x10), &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db75f0))
                return;
            goto L1db75f0;
        }
        r[4].ud[0] = dword(call, r[7].uw[0]);
        f[3] = word(call, r[7].uw[0] + 0x8);
        dword(call, r[6].uw[0]) = r[4].ud[0];
        word(call, r[6].uw[0] + 0x8) = f[3];
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = byte(call, 0x1de1cac);
        if (r[3].ud[0] == 0)
            goto L1db7740;
        r[16] = {};
        goto L1db7734;
    L1db7640:
        r[3].ud[0] = sx(w.opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
        if (call.callGuest(8, 0x128700, 0x1db7670)) // CFrame::SearchFrame
            return;
    L1db7670:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1db7730;
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x1281b0, 0x1db7688)) // CFrame::GetLWMatrix
            return;
    L1db7688:
        f[0] = word(call, call.sp() + 0xf0);
        r[17].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e060;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xf4);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e064;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0xf8);
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e068;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1e290;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0]) = 0;
        f[12] = word(call, call.sp() + 0xe0);
        f[13] = word(call, call.sp() + 0xe8);
        if (call.callGuest(8, 0x11dd40, 0x1db76e8)) // atan2f
            return;
    L1db76e8:
        f[12] = f[0];
        if (call.callGuest(8, 0x111240, 0x1db76f4)) // fptodp
            return;
    L1db76f4:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x1db7704)) // dpadd
            return;
    L1db7704:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db7710)) // dptofp
            return;
    L1db7710:
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1e294;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1e20000;
        r[3].ud[0] = 0x1e1e298;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        word(call, r[3].uw[0]) = 0;
    L1db7730:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1db7734:
        r[3].ud[0] = sd(r[16].ud[0]) < 35 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db7640))
                return;
            goto L1db7640;
        }
    L1db7740:
        call.close(0x100, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db75d0, 0x1db75f0, 0x1db7670, 0x1db7688, 0x1db76e8, 0x1db76f4, 0x1db7704, 0x1db7710,
                              0x1db7640);

    // void DrawDancer(): the opening's dancers drawn.
    DC_OVERLAY_ROUTINE(title, 0x1dc1a00, "DrawDancer__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc1a44: goto L1dc1a44;
        case 0x1dc1a80: goto L1dc1a80;
        case 0x1dc1a98: goto L1dc1a98;
        case 0x1dc1aa8: goto L1dc1aa8;
        case 0x1dc1ac8: goto L1dc1ac8;
        case 0x1dc1af0: goto L1dc1af0;
        case 0x1dc1b08: goto L1dc1b08;
        case 0x1dc1b18: goto L1dc1b18;
        case 0x1dc1b30: goto L1dc1b30;
        case 0x1dc1b48: goto L1dc1b48;
        case 0x1dc1b60: goto L1dc1b60;
        case 0x1dc1b78: goto L1dc1b78;
        case 0x1dc1b90: goto L1dc1b90;
        case 0x1dc1ba8: goto L1dc1ba8;
        case 0x1dc1bc4: goto L1dc1bc4;
        case 0x1dc1c00: goto L1dc1c00;
        case 0x1dc1c18: goto L1dc1c18;
        case 0x1dc1c2c: goto L1dc1c2c;
        case 0x1dc1c48: goto L1dc1c48;
        case 0x1dc1c70: goto L1dc1c70;
        case 0x1dc1c88: goto L1dc1c88;
        case 0x1dc1c98: goto L1dc1c98;
        case 0x1dc1cb0: goto L1dc1cb0;
        case 0x1dc1cc8: goto L1dc1cc8;
        case 0x1dc1ce0: goto L1dc1ce0;
        case 0x1dc1cf8: goto L1dc1cf8;
        case 0x1dc1d10: goto L1dc1d10;
        case 0x1dc1d28: goto L1dc1d28;
        case 0x1dc1d54: goto L1dc1d54;
        case 0x1dc1d90: goto L1dc1d90;
        case 0x1dc1da8: goto L1dc1da8;
        case 0x1dc1db8: goto L1dc1db8;
        case 0x1dc1dd8: goto L1dc1dd8;
        case 0x1dc1e00: goto L1dc1e00;
        case 0x1dc1e18: goto L1dc1e18;
        case 0x1dc1e28: goto L1dc1e28;
        case 0x1dc1e40: goto L1dc1e40;
        case 0x1dc1e58: goto L1dc1e58;
        case 0x1dc1e70: goto L1dc1e70;
        case 0x1dc1e88: goto L1dc1e88;
        case 0x1dc1ea0: goto L1dc1ea0;
        case 0x1dc1eb8: goto L1dc1eb8;
        default: break;
        }
        call.open(0xd0, saves);
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = byte(call, 0x1de1f0c);
        if (r[3].ud[0] == 0)
            goto L1dc1d28;
        r[1].ud[0] = 0x1e10000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1e095c3)));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1dc1a44)) // CTextureManager::ReloadTexture
            return;
    L1dc1a44:
        r[1].ud[0] = 0x1e00000;
        r[2].ud[0] = sx(word(call, 0x1e04fac));
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2d270) = r[2].uw[0];
        r[3].ud[0] = sx(w.opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf948;
        if (call.callGuest(8, 0x128700, 0x1dc1a80)) // CFrame::SearchFrame
            return;
    L1dc1a80:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1ba8;
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1dc1a98)) // CFrame::GetLWMatrix
            return;
    L1dc1a98:
        f[12] = word(call, call.sp() + 0x70);
        f[13] = word(call, call.sp() + 0x78);
        if (call.callGuest(8, 0x11dd40, 0x1dc1aa8)) // atan2f
            return;
    L1dc1aa8:
        f[14] = 0;
        f[12] = f[14];
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d270));
        f[13] = f[0];
        if (call.callGuest(8, 0x128dc0, 0x1dc1ac8)) // CFrame::SetRotation
            return;
    L1dc1ac8:
        r[18].ud[0] = sx(call.sp() + 0x80);
        f[12] = word(call, r[18].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0x84);
        f[13] = word(call, r[17].uw[0]);
        r[16].ud[0] = sx(call.sp() + 0x88);
        f[14] = word(call, r[16].uw[0]);
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d270));
        if (call.callGuest(8, 0x127e80, 0x1dc1af0)) // CFrame::SetPosition
            return;
    L1dc1af0:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc1b08)) // LightSet
            return;
    L1dc1b08:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d270));
        if (call.callGuest(8, 0x12ed80, 0x1dc1b18)) // MGDraw
            return;
    L1dc1b18:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d270));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf950;
        if (call.callGuest(8, 0x128700, 0x1dc1b30)) // CFrame::SearchFrame
            return;
    L1dc1b30:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1b60;
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1dc1b48)) // CFrame::GetLWMatrix
            return;
    L1dc1b48:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4].ud[0] = 0xa;
        if (call.callGuest(8, 0x1dc2360, 0x1dc1b60)) // DrawShadow
            return;
    L1dc1b60:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d270));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf958;
        if (call.callGuest(8, 0x128700, 0x1dc1b78)) // CFrame::SearchFrame
            return;
    L1dc1b78:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1ba8;
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1dc1b90)) // CFrame::GetLWMatrix
            return;
    L1dc1b90:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4].ud[0] = 0xb;
        if (call.callGuest(8, 0x1dc2360, 0x1dc1ba8)) // DrawShadow
            return;
    L1dc1ba8:
        r[1].ud[0] = 0x1e10000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1e095c3)));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1dc1bc4)) // CTextureManager::ReloadTexture
            return;
    L1dc1bc4:
        r[1].ud[0] = 0x1e00000;
        r[2].ud[0] = sx(word(call, 0x1e04fac));
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2d274) = r[2].uw[0];
        r[3].ud[0] = sx(w.opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf960;
        if (call.callGuest(8, 0x128700, 0x1dc1c00)) // CFrame::SearchFrame
            return;
    L1dc1c00:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1d28;
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1dc1c18)) // CFrame::GetLWMatrix
            return;
    L1dc1c18:
        f[20] = 0;
        f[12] = word(call, call.sp() + 0x70);
        f[13] = word(call, call.sp() + 0x78);
        if (call.callGuest(8, 0x11dd40, 0x1dc1c2c)) // atan2f
            return;
    L1dc1c2c:
        f[14] = f[20];
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d274));
        f[12] = f[20];
        f[13] = f[0];
        if (call.callGuest(8, 0x128dc0, 0x1dc1c48)) // CFrame::SetRotation
            return;
    L1dc1c48:
        r[18].ud[0] = sx(call.sp() + 0x80);
        f[12] = word(call, r[18].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0x84);
        f[13] = word(call, r[17].uw[0]);
        r[16].ud[0] = sx(call.sp() + 0x88);
        f[14] = word(call, r[16].uw[0]);
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d274));
        if (call.callGuest(8, 0x127e80, 0x1dc1c70)) // CFrame::SetPosition
            return;
    L1dc1c70:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc1c88)) // LightSet
            return;
    L1dc1c88:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d274));
        if (call.callGuest(8, 0x12ed80, 0x1dc1c98)) // MGDraw
            return;
    L1dc1c98:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d274));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf950;
        if (call.callGuest(8, 0x128700, 0x1dc1cb0)) // CFrame::SearchFrame
            return;
    L1dc1cb0:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1ce0;
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1dc1cc8)) // CFrame::GetLWMatrix
            return;
    L1dc1cc8:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4].ud[0] = 0xc;
        if (call.callGuest(8, 0x1dc2360, 0x1dc1ce0)) // DrawShadow
            return;
    L1dc1ce0:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d274));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf958;
        if (call.callGuest(8, 0x128700, 0x1dc1cf8)) // CFrame::SearchFrame
            return;
    L1dc1cf8:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1d28;
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1dc1d10)) // CFrame::GetLWMatrix
            return;
    L1dc1d10:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4].ud[0] = 0xd;
        if (call.callGuest(8, 0x1dc2360, 0x1dc1d28)) // DrawShadow
            return;
    L1dc1d28:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = byte(call, 0x1de1f40);
        if (r[3].ud[0] == 0)
            goto L1dc1eb8;
        r[1].ud[0] = 0x1e10000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, 0x1e095c4)));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x1dc1d54)) // CTextureManager::ReloadTexture
            return;
    L1dc1d54:
        r[1].ud[0] = 0x1e00000;
        r[2].ud[0] = sx(word(call, 0x1e0615c));
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2d278) = r[2].uw[0];
        r[3].ud[0] = sx(w.opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e0998c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf968;
        if (call.callGuest(8, 0x128700, 0x1dc1d90)) // CFrame::SearchFrame
            return;
    L1dc1d90:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1eb8;
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1281b0, 0x1dc1da8)) // CFrame::GetLWMatrix
            return;
    L1dc1da8:
        f[12] = word(call, call.sp() + 0xb0);
        f[13] = word(call, call.sp() + 0xb8);
        if (call.callGuest(8, 0x11dd40, 0x1dc1db8)) // atan2f
            return;
    L1dc1db8:
        f[14] = 0;
        f[12] = f[14];
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d278));
        f[13] = f[0];
        if (call.callGuest(8, 0x128dc0, 0x1dc1dd8)) // CFrame::SetRotation
            return;
    L1dc1dd8:
        r[18].ud[0] = sx(call.sp() + 0xc0);
        f[12] = word(call, r[18].uw[0]);
        r[17].ud[0] = sx(call.sp() + 0xc4);
        f[13] = word(call, r[17].uw[0]);
        r[16].ud[0] = sx(call.sp() + 0xc8);
        f[14] = word(call, r[16].uw[0]);
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d278));
        if (call.callGuest(8, 0x127e80, 0x1dc1e00)) // CFrame::SetPosition
            return;
    L1dc1e00:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4] = {};
        if (call.callGuest(8, 0x1dc35b0, 0x1dc1e18)) // LightSet
            return;
    L1dc1e18:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d278));
        if (call.callGuest(8, 0x12ed80, 0x1dc1e28)) // MGDraw
            return;
    L1dc1e28:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d278));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf950;
        if (call.callGuest(8, 0x128700, 0x1dc1e40)) // CFrame::SearchFrame
            return;
    L1dc1e40:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1e70;
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1281b0, 0x1dc1e58)) // CFrame::GetLWMatrix
            return;
    L1dc1e58:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4].ud[0] = 0xe;
        if (call.callGuest(8, 0x1dc2360, 0x1dc1e70)) // DrawShadow
            return;
    L1dc1e70:
        r[1].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(word(call, 0x1e2d278));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf958;
        if (call.callGuest(8, 0x128700, 0x1dc1e88)) // CFrame::SearchFrame
            return;
    L1dc1e88:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1dc1eb8;
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1281b0, 0x1dc1ea0)) // CFrame::GetLWMatrix
            return;
    L1dc1ea0:
        f[12] = word(call, r[18].uw[0]);
        f[13] = word(call, r[17].uw[0]);
        f[14] = word(call, r[16].uw[0]);
        r[4].ud[0] = 0xf;
        if (call.callGuest(8, 0x1dc2360, 0x1dc1eb8)) // DrawShadow
            return;
    L1dc1eb8:
        f[20] = word(call, call.sp());
        call.close(0xd0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc1a00, 0x1dc1a44, 0x1dc1a80, 0x1dc1a98, 0x1dc1aa8, 0x1dc1ac8, 0x1dc1af0, 0x1dc1b08,
                              0x1dc1b18, 0x1dc1b30, 0x1dc1b48, 0x1dc1b60, 0x1dc1b78, 0x1dc1b90, 0x1dc1ba8, 0x1dc1bc4,
                              0x1dc1c00, 0x1dc1c18, 0x1dc1c2c, 0x1dc1c48, 0x1dc1c70, 0x1dc1c88, 0x1dc1c98, 0x1dc1cb0,
                              0x1dc1cc8, 0x1dc1ce0, 0x1dc1cf8, 0x1dc1d10, 0x1dc1d28, 0x1dc1d54, 0x1dc1d90, 0x1dc1da8,
                              0x1dc1db8, 0x1dc1dd8, 0x1dc1e00, 0x1dc1e18, 0x1dc1e28, 0x1dc1e40, 0x1dc1e58, 0x1dc1e70,
                              0x1dc1e88, 0x1dc1ea0, 0x1dc1eb8);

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
    L1dbe5d8:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbe5d8))
                return;
            goto L1dbe5d8;
        }
        r[4].ud[0] = sx(call.sp() + 0x9f0);
        if (call.callGuest(8, 0x127d40, 0x1dbe608)) // CFrameAttr::CFrameAttr
            return;
    L1dbe608:
        r[3].ud[0] = 1;
        byte(call, call.sp() + 0x9fc) = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1defeb8) = 0;
        r[17] = {};
        goto L1dbe938;
    L1dbe624:
        r[20].ud[0] = sx(r[17].uw[0] << 5);
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x90));
        if (r[4].ud[0] == 0)
            goto L1dbe66c;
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
    L1dbe66c:
        r[2].ud[0] = 4;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1dbe67c;
        w.opMapModels[0] = r[16].uw[0];
    L1dbe67c:
        r[2].ud[0] = 5;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1dbe68c;
        w.opMapModels[1] = r[16].uw[0];
    L1dbe68c:
        r[2].ud[0] = sd(r[17].ud[0]) < 67 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1dbe6b8;
        r[1].ud[0] = sd(r[17].ud[0]) < 75 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1dbe6b8;
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2abb4;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[16].uw[0];
    L1dbe6b8:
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
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[21].ud[0] = sx(r[2].uw[0] << 4);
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
        r[2].ud[0] = 0x1e1f798;
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f794;
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[20].uw[0] + call.sp());
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0xa0);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0x9c);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0x98);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x1530) = f[0];
        word(call, call.sp() + 0x1534) = f[2];
        word(call, call.sp() + 0x1538) = f[3];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x1530);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dbe780))
            return;
    L1dbe780:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0xac);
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
        f[12] = word(call, r[2].uw[0] + 0xa8);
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
        f[12] = word(call, r[2].uw[0] + 0xa4);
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
        word(call, call.sp() + 0x1540) = f[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x110648, 0x1dbe87c)) // dptofp
            return;
    L1dbe87c:
        word(call, call.sp() + 0x1544) = f[0];
        r[4] = r[23];
        if (call.callGuest(8, 0x110648, 0x1dbe88c)) // dptofp
            return;
    L1dbe88c:
        word(call, call.sp() + 0x1548) = f[0];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x1540);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dbe8a8))
            return;
    L1dbe8a8:
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf5e8;
        r[6] = {};
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1dbe8c8))
            return;
    L1dbe8c8:
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf5f0;
        r[6] = {};
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1dbe8e8))
            return;
    L1dbe8e8:
        r[3].ud[0] = sx(r[20].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x94));
        if (r[4].ud[0] == 0)
            goto L1dbe934;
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
        word(call, r[19].uw[0] + 0xd4) = r[2].uw[0];
        r[3].ud[0] = 0xffffffffc1a00000ull;
        word(call, r[19].uw[0] + 0xe0) = r[3].uw[0];
    L1dbe934:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1dbe938:
        r[3].ud[0] = sd(r[17].ud[0]) < 75 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbe624))
                return;
            goto L1dbe624;
        }
        r[3].ud[0] = 0x1de0000;
        r[7].ud[0] = 0x1dd8890;
        r[6].ud[0] = sx(call.sp() + 0xa50);
        r[5].ud[0] = 0x57;
    L1dbe954:
        lq(call.ram, r[7].uw[0], &r[4]);
        lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        sq(call.ram, r[6].uw[0], &r[4]);
        sq(call.ram, (r[6].uw[0] + 0x10), &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbe954))
                return;
            goto L1dbe954;
        }
        r[16] = {};
        goto L1dbec1c;
    L1dbe984:
        r[20].ud[0] = sx(r[16].uw[0] << 5);
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0xa50));
        if (r[4].ud[0] == 0)
            goto L1dbe9cc;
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
    L1dbe9cc:
        if (sd(r[16].ud[0]) <= 0)
            goto L1dbe9fc;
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
    L1dbe9fc:
        r[2].ud[0] = 0x29;
        if (r[16].ud[0] != r[2].ud[0])
            goto L1dbea10;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ace0) = r[18].uw[0];
    L1dbea10:
        if (r[16].ud[0] != 0)
            goto L1dbea50;
        r[4] = r[18];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf5f8;
        if (call.callGuest(8, 0x128700, 0x1dbea2c)) // CFrame::SearchFrame
            return;
    L1dbea2c:
        r[3].ud[0] = 0x43c80000;
        f[13] = r[3].uw[0];
        r[3].ud[0] = 0xffffffffc1f00000ull;
        f[14] = r[3].uw[0];
        r[3].ud[0] = 0x43d20000;
        f[12] = r[3].uw[0];
        r[4] = r[2];
        if (call.callGuest(8, 0x127e80, 0x1dbea50)) // CFrame::SetPosition
            return;
    L1dbea50:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] << 4);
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
        r[2].ud[0] = 0x1e23ed8;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23ed4;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[20].uw[0] + call.sp());
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0xa60);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xa5c);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xa58);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x1550) = f[0];
        word(call, call.sp() + 0x1554) = f[2];
        word(call, call.sp() + 0x1558) = f[3];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x1550);
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dbeaf0))
            return;
    L1dbeaf0:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0xa6c);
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
        f[12] = word(call, r[2].uw[0] + 0xa68);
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
        f[12] = word(call, r[2].uw[0] + 0xa64);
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
        word(call, call.sp() + 0x1560) = f[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x110648, 0x1dbebec)) // dptofp
            return;
    L1dbebec:
        word(call, call.sp() + 0x1564) = f[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x110648, 0x1dbebfc)) // dptofp
            return;
    L1dbebfc:
        word(call, call.sp() + 0x1568) = f[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x1560);
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dbec18))
            return;
    L1dbec18:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbec1c:
        r[3].ud[0] = sd(r[16].ud[0]) < 87 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbe984))
                return;
            goto L1dbe984;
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
    L1dbec98:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbec98))
                return;
            goto L1dbec98;
        }
        r[4].ud[0] = sx(call.sp() + 0xa10);
        if (call.callGuest(8, 0x127d40, 0x1dbecc8)) // CFrameAttr::CFrameAttr
            return;
    L1dbecc8:
        r[3].ud[0] = 1;
        byte(call, call.sp() + 0xa1c) = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1defe08) = 0;
        r[17] = {};
        goto L1dbeff8;
    L1dbece4:
        r[20].ud[0] = sx(r[17].uw[0] << 5);
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x90));
        if (r[5].ud[0] == 0)
            goto L1dbed2c;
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
    L1dbed2c:
        r[2].ud[0] = 4;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1dbed3c;
        w.opMapModels[0] = r[16].uw[0];
    L1dbed3c:
        r[2].ud[0] = 0x4a;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1dbed4c;
        w.opMapModels[1] = r[16].uw[0];
    L1dbed4c:
        r[2].ud[0] = sd(r[17].ud[0]) < 69 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1dbed78;
        r[1].ud[0] = sd(r[17].ud[0]) < 74 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1dbed78;
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = 0x1e30000;
        r[2].ud[0] = 0x1e2abac;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[16].uw[0];
    L1dbed78:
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
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[21].ud[0] = sx(r[2].uw[0] << 4);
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
        r[2].ud[0] = 0x1e1f798;
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e1f794;
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[20].uw[0] + call.sp());
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0xa0);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0x9c);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0x98);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x1230) = f[0];
        word(call, call.sp() + 0x1234) = f[2];
        word(call, call.sp() + 0x1238) = f[3];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x1230);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dbee40))
            return;
    L1dbee40:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0xac);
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
        f[12] = word(call, r[2].uw[0] + 0xa8);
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
        f[12] = word(call, r[2].uw[0] + 0xa4);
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
        word(call, call.sp() + 0x1240) = f[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x110648, 0x1dbef3c)) // dptofp
            return;
    L1dbef3c:
        word(call, call.sp() + 0x1244) = f[0];
        r[4] = r[23];
        if (call.callGuest(8, 0x110648, 0x1dbef4c)) // dptofp
            return;
    L1dbef4c:
        word(call, call.sp() + 0x1248) = f[0];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0x1240);
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dbef68))
            return;
    L1dbef68:
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf5e8;
        r[6] = {};
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1dbef88))
            return;
    L1dbef88:
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf5f0;
        r[6] = {};
        r[25].ud[0] = sx(word(call, r[19].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1dbefa8))
            return;
    L1dbefa8:
        r[3].ud[0] = sx(r[20].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x94));
        if (r[4].ud[0] == 0)
            goto L1dbeff4;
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
        word(call, r[19].uw[0] + 0xd4) = r[2].uw[0];
        r[3].ud[0] = 0xffffffffc1a00000ull;
        word(call, r[19].uw[0] + 0xe0) = r[3].uw[0];
    L1dbeff4:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1dbeff8:
        r[3].ud[0] = sd(r[17].ud[0]) < 76 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbece4))
                return;
            goto L1dbece4;
        }
        r[3].ud[0] = 0x1de0000;
        r[7].ud[0] = 0x1dd9cf0;
        r[6].ud[0] = sx(call.sp() + 0xa70);
        r[5].ud[0] = 0x3e;
    L1dbf014:
        lq(call.ram, r[7].uw[0], &r[4]);
        lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
        r[7].ud[0] = sx(r[7].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        sq(call.ram, r[6].uw[0], &r[4]);
        sq(call.ram, (r[6].uw[0] + 0x10), &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbf014))
                return;
            goto L1dbf014;
        }
        r[16] = {};
        goto L1dbf2c4;
    L1dbf044:
        r[20].ud[0] = sx(r[16].uw[0] << 5);
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xa70));
        if (r[5].ud[0] == 0)
            goto L1dbf08c;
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
    L1dbf08c:
        if (sd(r[16].ud[0]) <= 0)
            goto L1dbf0bc;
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
    L1dbf0bc:
        r[2].ud[0] = 0x1a;
        if (r[16].ud[0] != r[2].ud[0])
            goto L1dbf0d0;
        r[1].ud[0] = 0x1e30000;
        word(call, 0x1e2ace0) = r[18].uw[0];
    L1dbf0d0:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] << 4);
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
        r[2].ud[0] = 0x1e23ed8;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1e20000;
        r[2].ud[0] = 0x1e23ed4;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[3].ud[0] = sx(r[20].uw[0] + call.sp());
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0xa80);
        f[3] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xa7c);
        f[2] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, r[3].uw[0] + 0xa78);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x1250) = f[0];
        word(call, call.sp() + 0x1254) = f[2];
        word(call, call.sp() + 0x1258) = f[3];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x1250);
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x1dbf170))
            return;
    L1dbf170:
        r[2].ud[0] = sx(r[20].uw[0] + call.sp());
        f[12] = word(call, r[2].uw[0] + 0xa8c);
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
        f[12] = word(call, r[2].uw[0] + 0xa88);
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
        f[12] = word(call, r[2].uw[0] + 0xa84);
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
        word(call, call.sp() + 0x1260) = f[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x110648, 0x1dbf26c)) // dptofp
            return;
    L1dbf26c:
        word(call, call.sp() + 0x1264) = f[0];
        r[4] = r[21];
        if (call.callGuest(8, 0x110648, 0x1dbf27c)) // dptofp
            return;
    L1dbf27c:
        word(call, call.sp() + 0x1268) = f[0];
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x1260);
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x2c));
        if (call.callGuest(8, r[25].uw[0], 0x1dbf298))
            return;
    L1dbf298:
        if (r[16].ud[0] != 0)
            goto L1dbf2c0;
        r[4] = r[17];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf5f8;
        r[6] = {};
        r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
        if (call.callGuest(8, r[25].uw[0], 0x1dbf2c0))
            return;
    L1dbf2c0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dbf2c4:
        r[3].ud[0] = sd(r[16].ud[0]) < 62 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbf044))
                return;
            goto L1dbf044;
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
    DC_OVERLAY_ROUTINE(title, 0x1db0780, "DrawProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db07a0: goto L1db07a0;
        case 0x1db07b0: goto L1db07b0;
        case 0x1db07c4: goto L1db07c4;
        case 0x1db07f8: goto L1db07f8;
        case 0x1db0804: goto L1db0804;
        case 0x1db0818: goto L1db0818;
        case 0x1db083c: goto L1db083c;
        case 0x1db0850: goto L1db0850;
        case 0x1db0868: goto L1db0868;
        case 0x1db0874: goto L1db0874;
        case 0x1db08a4: goto L1db08a4;
        case 0x1db08b4: goto L1db08b4;
        case 0x1db08c4: goto L1db08c4;
        case 0x1db08d4: goto L1db08d4;
        case 0x1db08e4: goto L1db08e4;
        case 0x1db08f4: goto L1db08f4;
        case 0x1db0904: goto L1db0904;
        case 0x1db0914: goto L1db0914;
        case 0x1db0924: goto L1db0924;
        case 0x1db0934: goto L1db0934;
        case 0x1db08ac: goto L1db08ac;
        case 0x1db08bc: goto L1db08bc;
        case 0x1db08cc: goto L1db08cc;
        case 0x1db08dc: goto L1db08dc;
        case 0x1db08ec: goto L1db08ec;
        case 0x1db08fc: goto L1db08fc;
        case 0x1db090c: goto L1db090c;
        case 0x1db091c: goto L1db091c;
        case 0x1db092c: goto L1db092c;
        case 0x1db093c: goto L1db093c;
        case 0x1db0944: goto L1db0944;
        case 0x1db0960: goto L1db0960;
        case 0x1db0994: goto L1db0994;
        case 0x1db09ac: goto L1db09ac;
        case 0x1db09e0: goto L1db09e0;
        case 0x1db0a00: goto L1db0a00;
        case 0x1db0a1c: goto L1db0a1c;
        case 0x1db0a28: goto L1db0a28;
        case 0x1db0a34: goto L1db0a34;
        case 0x1db0a40: goto L1db0a40;
        case 0x1db0aa0: goto L1db0aa0;
        case 0x1db0ab4: goto L1db0ab4;
        case 0x1db0ac8: goto L1db0ac8;
        default: break;
        }
        call.open(0x1a0, saves);
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e095e0;
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x124670, 0x1db07a0)) // CCamera::GetPos
            return;
    L1db07a0:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e095e0;
        if (call.callGuest(8, 0x1596f0, 0x1db07b0)) // SndSetCamera
            return;
    L1db07b0:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e095e0;
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1243e0, 0x1db07c4)) // CCamera::GetCameraMatrix
            return;
    L1db07c4:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db07e4;
        r[2].ud[0] = 8;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db07f8;
    L1db07e4:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e095e0;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1247d0, 0x1db07f8)) // CCameraFollow::Step
            return;
    L1db07f8:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1218a8, 0x1db0804)) // sceVu0UnitMatrix
            return;
    L1db0804:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1215b8, 0x1db0818)) // sceVu0MulMatrix
            return;
    L1db0818:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1b18));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db0844;
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dfa0, 0x1db083c)) // MGSetViewMatrix
            return;
    L1db083c:
        goto L1db0850;
    L1db0844:
        r[4].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x12df70, 0x1db0850)) // MGSetViewMatrix
            return;
    L1db0850:
        goto L1db0874;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[6] = {};
        if (call.callGuest(8, 0x120d70, 0x1db0868)) // sceVif1PkCall
            return;
    L1db0868:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x1db0874)) // sceVif1PkTerminate
            return;
    L1db0874:
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1b18));
        r[1].ud[0] = r[4].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db093c;
        r[2].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1ddd800;
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            switch (target)
            {
            case 0x1db08a4: goto L1db08a4;
            case 0x1db08b4: goto L1db08b4;
            case 0x1db08c4: goto L1db08c4;
            case 0x1db08d4: goto L1db08d4;
            case 0x1db08e4: goto L1db08e4;
            case 0x1db08f4: goto L1db08f4;
            case 0x1db0904: goto L1db0904;
            case 0x1db0914: goto L1db0914;
            case 0x1db0924: goto L1db0924;
            case 0x1db0934: goto L1db0934;
            default: break;
            }
            call.callGuest(8, target, 0);
            return;
        }
    L1db08a4:
        if (call.callGuest(8, 0x1db59d0, 0x1db08ac)) // OpA_DrawProcess
            return;
    L1db08ac:
        goto L1db093c;
    L1db08b4:
        if (call.callGuest(8, 0x1dbb220, 0x1db08bc)) // OpB_DrawProcess
            return;
    L1db08bc:
        goto L1db093c;
    L1db08c4:
        if (call.callGuest(8, 0x1dbb220, 0x1db08cc)) // OpB_DrawProcess
            return;
    L1db08cc:
        goto L1db093c;
    L1db08d4:
        if (call.callGuest(8, 0x1dc0550, 0x1db08dc)) // OpC_DrawProcess
            return;
    L1db08dc:
        goto L1db093c;
    L1db08e4:
        if (call.callGuest(8, 0x1dc0550, 0x1db08ec)) // OpC_DrawProcess
            return;
    L1db08ec:
        goto L1db093c;
    L1db08f4:
        if (call.callGuest(8, 0x1dc0550, 0x1db08fc)) // OpC_DrawProcess
            return;
    L1db08fc:
        goto L1db093c;
    L1db0904:
        if (call.callGuest(8, 0x1dc0550, 0x1db090c)) // OpC_DrawProcess
            return;
    L1db090c:
        goto L1db093c;
    L1db0914:
        if (call.callGuest(8, 0x1dc0550, 0x1db091c)) // OpC_DrawProcess
            return;
    L1db091c:
        goto L1db093c;
    L1db0924:
        if (call.callGuest(8, 0x1dc5b60, 0x1db092c)) // OpD_DrawProcess
            return;
    L1db092c:
        goto L1db093c;
    L1db0934:
        if (call.callGuest(8, 0x1dc5b60, 0x1db093c)) // OpD_DrawProcess
            return;
    L1db093c:
        if (call.callGuest(8, 0x1db0ae0, 0x1db0944)) // DrawMess
            return;
    L1db0944:
        r[3].ud[0] = sx(w.opPause);
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db0a28;
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1db0960)) // setbilinear
            return;
    L1db0960:
        word(call, call.sp() + 0x140) = 0;
        word(call, call.sp() + 0x144) = 0;
        r[2].ud[0] = 0x2800;
        word(call, call.sp() + 0x148) = r[2].uw[0];
        r[2].ud[0] = 0xe00;
        word(call, call.sp() + 0x14c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x140);
        r[5] = {};
        r[6] = {};
        r[7] = {};
        r[8].ud[0] = 0x40;
        if (call.callGuest(8, 0x12fa70, 0x1db0994)) // MGFillBox
            return;
    L1db0994:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x13;
        if (call.callGuest(8, 0x133070, 0x1db09ac)) // CTextureManager::ReloadTexture
            return;
    L1db09ac:
        word(call, call.sp() + 0x160) = 0;
        word(call, call.sp() + 0x164) = 0;
        r[3].ud[0] = 0x80;
        word(call, call.sp() + 0x168) = r[3].uw[0];
        word(call, call.sp() + 0x16c) = r[3].uw[0];
        r[2].ud[0] = 0x100;
        word(call, call.sp() + 0x150) = r[2].uw[0];
        r[2].ud[0] = 0xa0;
        word(call, call.sp() + 0x154) = r[2].uw[0];
        word(call, call.sp() + 0x158) = r[3].uw[0];
        word(call, call.sp() + 0x15c) = r[3].uw[0];
        if (call.callGuest(8, 0x12e280, 0x1db09e0)) // GetVif1Packet
            return;
    L1db09e0:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd7f8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1db0a00)) // CTextureManager::GetTexture
            return;
    L1db0a00:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = sx(call.sp() + 0x150);
        r[7].ud[0] = sx(call.sp() + 0x160);
        r[8].ud[0] = 0x80;
        if (call.callGuest(8, 0x15c310, 0x1db0a1c)) // set2DSprite
            return;
    L1db0a1c:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x1db0a28)) // setbilinear
            return;
    L1db0a28:
        r[4].ud[0] = sx(call.sp() + 0x198);
        if (call.callGuest(8, 0x12f1a0, 0x1db0a34)) // MGGetFBuffBackTex
            return;
    L1db0a34:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x130ef0, 0x1db0a40)) // CTexture::CTexture
            return;
    L1db0a40:
        r[2].ud[0] = sx(call.sp() + 0x198);
        r[2].ud[0] = dword(call, r[2].uw[0]);
        dword(call, call.sp() + 0x118) = r[2].ud[0];
        word(call, call.sp() + 0x180) = 0;
        word(call, call.sp() + 0x184) = 0;
        r[3].ud[0] = 0x280;
        word(call, call.sp() + 0x188) = r[3].uw[0];
        r[2].ud[0] = 0xe0;
        word(call, call.sp() + 0x18c) = r[2].uw[0];
        word(call, call.sp() + 0x170) = 0;
        word(call, call.sp() + 0x174) = 0;
        word(call, call.sp() + 0x178) = r[3].uw[0];
        r[2].ud[0] = 0x1c0;
        word(call, call.sp() + 0x17c) = r[2].uw[0];
        r[4].ud[0] = 0;
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0x170);
        r[7].ud[0] = sx(call.sp() + 0x180);
        r[8].ud[0] = 0x80;
        r[9] = r[8];
        r[10] = r[8];
        r[11].ud[0] = 0x23;
        if (call.callGuest(8, 0x15c630, 0x1db0aa0)) // set2DSprite
            return;
    L1db0aa0:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e0e5b0;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x1dad430, 0x1db0ab4)) // CDisp::FadeIn
            return;
    L1db0ab4:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e0e5b0;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x1dad250, 0x1db0ac8)) // CDisp::FadeOut
            return;
    L1db0ac8:
        call.close(0x1a0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db0780, 0x1db07a0, 0x1db07b0, 0x1db07c4, 0x1db07f8, 0x1db0804, 0x1db0818, 0x1db083c,
                              0x1db0850, 0x1db0868, 0x1db0874, 0x1db08a4, 0x1db08b4, 0x1db08c4, 0x1db08d4, 0x1db08e4,
                              0x1db08f4, 0x1db0904, 0x1db0914, 0x1db0924, 0x1db0934, 0x1db08ac, 0x1db08bc, 0x1db08cc,
                              0x1db08dc, 0x1db08ec, 0x1db08fc, 0x1db090c, 0x1db091c, 0x1db092c, 0x1db093c, 0x1db0944,
                              0x1db0960, 0x1db0994, 0x1db09ac, 0x1db09e0, 0x1db0a00, 0x1db0a1c, 0x1db0a28, 0x1db0a34,
                              0x1db0a40, 0x1db0aa0, 0x1db0ab4, 0x1db0ac8);

    // void OPAnalyz(char *): the opening's script read: its entries (opScriptEntries) and their arguments.
    DC_OVERLAY_ROUTINE(title, 0x1db1400, "OPAnalyz__FPc", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1db1438: goto L1db1438;
        case 0x1db144c: goto L1db144c;
        case 0x1db149c: goto L1db149c;
        case 0x1db14e4: goto L1db14e4;
        case 0x1db1500: goto L1db1500;
        case 0x1db1518: goto L1db1518;
        case 0x1db1534: goto L1db1534;
        case 0x1db1558: goto L1db1558;
        case 0x1db1580: goto L1db1580;
        case 0x1db1598: goto L1db1598;
        case 0x1db15b4: goto L1db15b4;
        case 0x1db15d8: goto L1db15d8;
        case 0x1db1600: goto L1db1600;
        case 0x1db1618: goto L1db1618;
        case 0x1db1634: goto L1db1634;
        case 0x1db1658: goto L1db1658;
        case 0x1db1680: goto L1db1680;
        case 0x1db1698: goto L1db1698;
        case 0x1db16b4: goto L1db16b4;
        case 0x1db16d8: goto L1db16d8;
        case 0x1db1704: goto L1db1704;
        case 0x1db1724: goto L1db1724;
        case 0x1db173c: goto L1db173c;
        case 0x1db1758: goto L1db1758;
        case 0x1db177c: goto L1db177c;
        case 0x1db17a4: goto L1db17a4;
        case 0x1db17bc: goto L1db17bc;
        case 0x1db17d8: goto L1db17d8;
        case 0x1db17fc: goto L1db17fc;
        case 0x1db1824: goto L1db1824;
        case 0x1db183c: goto L1db183c;
        case 0x1db1858: goto L1db1858;
        case 0x1db187c: goto L1db187c;
        case 0x1db18a4: goto L1db18a4;
        case 0x1db18bc: goto L1db18bc;
        case 0x1db18d8: goto L1db18d8;
        case 0x1db18fc: goto L1db18fc;
        case 0x1db1924: goto L1db1924;
        case 0x1db193c: goto L1db193c;
        case 0x1db1958: goto L1db1958;
        case 0x1db197c: goto L1db197c;
        case 0x1db19a4: goto L1db19a4;
        case 0x1db19bc: goto L1db19bc;
        case 0x1db19d8: goto L1db19d8;
        case 0x1db19fc: goto L1db19fc;
        case 0x1db1a24: goto L1db1a24;
        case 0x1db1a3c: goto L1db1a3c;
        case 0x1db1a58: goto L1db1a58;
        case 0x1db1a7c: goto L1db1a7c;
        case 0x1db1aa4: goto L1db1aa4;
        case 0x1db1abc: goto L1db1abc;
        case 0x1db1ad8: goto L1db1ad8;
        case 0x1db1afc: goto L1db1afc;
        case 0x1db1b24: goto L1db1b24;
        case 0x1db1b3c: goto L1db1b3c;
        case 0x1db1b58: goto L1db1b58;
        case 0x1db1b7c: goto L1db1b7c;
        case 0x1db1ba4: goto L1db1ba4;
        case 0x1db1bbc: goto L1db1bbc;
        case 0x1db1bd8: goto L1db1bd8;
        case 0x1db1bfc: goto L1db1bfc;
        case 0x1db1c24: goto L1db1c24;
        case 0x1db1c3c: goto L1db1c3c;
        case 0x1db1c58: goto L1db1c58;
        case 0x1db1c7c: goto L1db1c7c;
        case 0x1db1ca4: goto L1db1ca4;
        case 0x1db1cbc: goto L1db1cbc;
        case 0x1db1cd8: goto L1db1cd8;
        case 0x1db1cfc: goto L1db1cfc;
        case 0x1db1d24: goto L1db1d24;
        case 0x1db1d3c: goto L1db1d3c;
        case 0x1db1d58: goto L1db1d58;
        case 0x1db1d7c: goto L1db1d7c;
        case 0x1db1da4: goto L1db1da4;
        case 0x1db1dbc: goto L1db1dbc;
        case 0x1db1dd8: goto L1db1dd8;
        case 0x1db1dfc: goto L1db1dfc;
        case 0x1db1e24: goto L1db1e24;
        case 0x1db1e3c: goto L1db1e3c;
        case 0x1db1e58: goto L1db1e58;
        case 0x1db1e7c: goto L1db1e7c;
        case 0x1db1ea4: goto L1db1ea4;
        case 0x1db1ebc: goto L1db1ebc;
        case 0x1db1ed8: goto L1db1ed8;
        case 0x1db1efc: goto L1db1efc;
        case 0x1db1f24: goto L1db1f24;
        case 0x1db1f3c: goto L1db1f3c;
        case 0x1db1f58: goto L1db1f58;
        case 0x1db1f7c: goto L1db1f7c;
        case 0x1db1fa4: goto L1db1fa4;
        case 0x1db1fbc: goto L1db1fbc;
        case 0x1db1fd8: goto L1db1fd8;
        case 0x1db1ffc: goto L1db1ffc;
        case 0x1db2024: goto L1db2024;
        case 0x1db203c: goto L1db203c;
        case 0x1db2058: goto L1db2058;
        case 0x1db207c: goto L1db207c;
        case 0x1db20a4: goto L1db20a4;
        case 0x1db20bc: goto L1db20bc;
        case 0x1db20d8: goto L1db20d8;
        case 0x1db20fc: goto L1db20fc;
        case 0x1db2124: goto L1db2124;
        case 0x1db213c: goto L1db213c;
        case 0x1db2158: goto L1db2158;
        case 0x1db217c: goto L1db217c;
        case 0x1db21a4: goto L1db21a4;
        case 0x1db21bc: goto L1db21bc;
        case 0x1db21d8: goto L1db21d8;
        case 0x1db21fc: goto L1db21fc;
        case 0x1db2224: goto L1db2224;
        case 0x1db223c: goto L1db223c;
        case 0x1db2258: goto L1db2258;
        case 0x1db227c: goto L1db227c;
        case 0x1db22a4: goto L1db22a4;
        case 0x1db22bc: goto L1db22bc;
        case 0x1db2308: goto L1db2308;
        case 0x1db2320: goto L1db2320;
        case 0x1db236c: goto L1db236c;
        case 0x1db2384: goto L1db2384;
        case 0x1db23a0: goto L1db23a0;
        case 0x1db23c4: goto L1db23c4;
        case 0x1db23ec: goto L1db23ec;
        case 0x1db2404: goto L1db2404;
        case 0x1db2420: goto L1db2420;
        case 0x1db2444: goto L1db2444;
        case 0x1db246c: goto L1db246c;
        case 0x1db2484: goto L1db2484;
        case 0x1db24a0: goto L1db24a0;
        case 0x1db24c4: goto L1db24c4;
        case 0x1db24ec: goto L1db24ec;
        case 0x1db2504: goto L1db2504;
        case 0x1db2520: goto L1db2520;
        case 0x1db2544: goto L1db2544;
        case 0x1db256c: goto L1db256c;
        case 0x1db2584: goto L1db2584;
        case 0x1db25a0: goto L1db25a0;
        case 0x1db25c4: goto L1db25c4;
        case 0x1db25ec: goto L1db25ec;
        case 0x1db2604: goto L1db2604;
        case 0x1db2620: goto L1db2620;
        case 0x1db2644: goto L1db2644;
        case 0x1db266c: goto L1db266c;
        case 0x1db2684: goto L1db2684;
        case 0x1db26a0: goto L1db26a0;
        case 0x1db26c4: goto L1db26c4;
        case 0x1db26ec: goto L1db26ec;
        case 0x1db2704: goto L1db2704;
        case 0x1db2720: goto L1db2720;
        case 0x1db2744: goto L1db2744;
        case 0x1db276c: goto L1db276c;
        case 0x1db2784: goto L1db2784;
        case 0x1db27a0: goto L1db27a0;
        case 0x1db27c4: goto L1db27c4;
        case 0x1db27ec: goto L1db27ec;
        case 0x1db2804: goto L1db2804;
        case 0x1db2820: goto L1db2820;
        case 0x1db2844: goto L1db2844;
        case 0x1db286c: goto L1db286c;
        case 0x1db2884: goto L1db2884;
        case 0x1db28a0: goto L1db28a0;
        case 0x1db28c4: goto L1db28c4;
        case 0x1db28e8: goto L1db28e8;
        case 0x1db28f8: goto L1db28f8;
        case 0x1db14d0: goto L1db14d0;
        default: break;
        }
        call.open(0x50, saves);
        w.opScriptArgs = 0;
        r[2].ud[0] = 0x1e10000;
        r[16].ud[0] = 0x1e0f440;
        r[2].ud[0] = 0x1e10000;
        r[5].ud[0] = 0x1e0f440;
        r[6].ud[0] = sx(call.gpRelative(-0x675c));
        if (call.callGuest(8, 0x13f360, 0x1db1438)) // LoadFile
            return;
    L1db1438:
        if (r[2].ud[0] == 0)
            goto L1db290c;
        r[5] = {};
        goto L1db1480;
    L1db144c:
        r[7].ud[0] = sx(r[16].uw[0] + r[5].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1db147c;
        r[6].ud[0] = sx(r[7].uw[0] + 0x1);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0] + 0x1)));
        r[3].ud[0] = 0xa;
        if (r[4].ud[0] != r[3].ud[0])
            goto L1db147c;
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(0);
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(0);
    L1db147c:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1db1480:
        r[3].ud[0] = sx(gpWord(call, -0x675c));
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db144c))
                return;
            goto L1db144c;
        }
        r[5] = {};
        goto L1db14b4;
    L1db149c:
        r[4].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e0e810;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1db14b4:
        r[3].ud[0] = sd(r[5].ud[0]) < 96 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db149c))
                return;
            goto L1db149c;
        }
        w.opScriptEntries = 0;
        r[17] = {};
        goto L1db28fc;
    L1db14d0:
        r[18] = {};
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db14e4)) // skipSpace
            return;
    L1db14e4:
        r[17] = r[2];
        r[4].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd828;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db1500)) // memcmp
            return;
    L1db1500:
        if (r[2].ud[0] != 0)
            goto L1db1568;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1518)) // skipSpace
            return;
    L1db1518:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5c40;
        if (call.callGuest(8, 0x1db4940, 0x1db1534)) // checkArg
            return;
    L1db1534:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1548;
        r[18].ud[0] = 1;
    L1db1548:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1558)) // skipSpace
            return;
    L1db1558:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1568:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd830;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db1580)) // memcmp
            return;
    L1db1580:
        if (r[2].ud[0] != 0)
            goto L1db15e8;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1598)) // skipSpace
            return;
    L1db1598:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5c50;
        if (call.callGuest(8, 0x1db4940, 0x1db15b4)) // checkArg
            return;
    L1db15b4:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db15c8;
        r[18].ud[0] = 1;
    L1db15c8:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db15d8)) // skipSpace
            return;
    L1db15d8:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db15e8:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd838;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db1600)) // memcmp
            return;
    L1db1600:
        if (r[2].ud[0] != 0)
            goto L1db1668;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1618)) // skipSpace
            return;
    L1db1618:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5c60;
        if (call.callGuest(8, 0x1db4940, 0x1db1634)) // checkArg
            return;
    L1db1634:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1648;
        r[18].ud[0] = 1;
    L1db1648:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1658)) // skipSpace
            return;
    L1db1658:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1668:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd840;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db1680)) // memcmp
            return;
    L1db1680:
        if (r[2].ud[0] != 0)
            goto L1db16e8;
        r[5].ud[0] = sx(r[17].uw[0] + 0x3);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1698)) // skipSpace
            return;
    L1db1698:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5c80;
        if (call.callGuest(8, 0x1db4940, 0x1db16b4)) // checkArg
            return;
    L1db16b4:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db16c8;
        r[18].ud[0] = 1;
    L1db16c8:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db16d8)) // skipSpace
            return;
    L1db16d8:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db16e8:
        r[19].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd848;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db1704)) // memcmp
            return;
    L1db1704:
        if (r[2].ud[0] != 0)
            goto L1db178c;
        r[4] = r[19];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd830;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db1724)) // memcmp
            return;
    L1db1724:
        if (r[2].ud[0] == 0)
            goto L1db178c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x3);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db173c)) // skipSpace
            return;
    L1db173c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5cb0;
        if (call.callGuest(8, 0x1db4940, 0x1db1758)) // checkArg
            return;
    L1db1758:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db176c;
        r[18].ud[0] = 1;
    L1db176c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db177c)) // skipSpace
            return;
    L1db177c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db178c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd850;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db17a4)) // memcmp
            return;
    L1db17a4:
        if (r[2].ud[0] != 0)
            goto L1db180c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x3);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db17bc)) // skipSpace
            return;
    L1db17bc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5cd8;
        if (call.callGuest(8, 0x1db4940, 0x1db17d8)) // checkArg
            return;
    L1db17d8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db17ec;
        r[18].ud[0] = 1;
    L1db17ec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db17fc)) // skipSpace
            return;
    L1db17fc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db180c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd858;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db1824)) // memcmp
            return;
    L1db1824:
        if (r[2].ud[0] != 0)
            goto L1db188c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x3);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db183c)) // skipSpace
            return;
    L1db183c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5d00;
        if (call.callGuest(8, 0x1db4940, 0x1db1858)) // checkArg
            return;
    L1db1858:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db186c;
        r[18].ud[0] = 1;
    L1db186c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db187c)) // skipSpace
            return;
    L1db187c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db188c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd860;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db18a4)) // memcmp
            return;
    L1db18a4:
        if (r[2].ud[0] != 0)
            goto L1db190c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x3);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db18bc)) // skipSpace
            return;
    L1db18bc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5d10;
        if (call.callGuest(8, 0x1db4940, 0x1db18d8)) // checkArg
            return;
    L1db18d8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db18ec;
        r[18].ud[0] = 1;
    L1db18ec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db18fc)) // skipSpace
            return;
    L1db18fc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db190c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd868;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db1924)) // memcmp
            return;
    L1db1924:
        if (r[2].ud[0] != 0)
            goto L1db198c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x3);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db193c)) // skipSpace
            return;
    L1db193c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5ce8;
        if (call.callGuest(8, 0x1db4940, 0x1db1958)) // checkArg
            return;
    L1db1958:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db196c;
        r[18].ud[0] = 1;
    L1db196c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db197c)) // skipSpace
            return;
    L1db197c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db198c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd870;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db19a4)) // memcmp
            return;
    L1db19a4:
        if (r[2].ud[0] != 0)
            goto L1db1a0c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db19bc)) // skipSpace
            return;
    L1db19bc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5d40;
        if (call.callGuest(8, 0x1db4940, 0x1db19d8)) // checkArg
            return;
    L1db19d8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db19ec;
        r[18].ud[0] = 1;
    L1db19ec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db19fc)) // skipSpace
            return;
    L1db19fc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1a0c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd878;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db1a24)) // memcmp
            return;
    L1db1a24:
        if (r[2].ud[0] != 0)
            goto L1db1a8c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1a3c)) // skipSpace
            return;
    L1db1a3c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5d60;
        if (call.callGuest(8, 0x1db4940, 0x1db1a58)) // checkArg
            return;
    L1db1a58:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1a6c;
        r[18].ud[0] = 1;
    L1db1a6c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1a7c)) // skipSpace
            return;
    L1db1a7c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1a8c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd880;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db1aa4)) // memcmp
            return;
    L1db1aa4:
        if (r[2].ud[0] != 0)
            goto L1db1b0c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1abc)) // skipSpace
            return;
    L1db1abc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5d88;
        if (call.callGuest(8, 0x1db4940, 0x1db1ad8)) // checkArg
            return;
    L1db1ad8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1aec;
        r[18].ud[0] = 1;
    L1db1aec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1afc)) // skipSpace
            return;
    L1db1afc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1b0c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd888;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db1b24)) // memcmp
            return;
    L1db1b24:
        if (r[2].ud[0] != 0)
            goto L1db1b8c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x6);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1b3c)) // skipSpace
            return;
    L1db1b3c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5da0;
        if (call.callGuest(8, 0x1db4940, 0x1db1b58)) // checkArg
            return;
    L1db1b58:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1b6c;
        r[18].ud[0] = 1;
    L1db1b6c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1b7c)) // skipSpace
            return;
    L1db1b7c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1b8c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd890;
        r[6].ud[0] = 6;
        if (call.callGuest(8, 0x103318, 0x1db1ba4)) // memcmp
            return;
    L1db1ba4:
        if (r[2].ud[0] != 0)
            goto L1db1c0c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x6);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1bbc)) // skipSpace
            return;
    L1db1bbc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5dc0;
        if (call.callGuest(8, 0x1db4940, 0x1db1bd8)) // checkArg
            return;
    L1db1bd8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1bec;
        r[18].ud[0] = 1;
    L1db1bec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1bfc)) // skipSpace
            return;
    L1db1bfc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1c0c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd898;
        r[6].ud[0] = 0xe;
        if (call.callGuest(8, 0x103318, 0x1db1c24)) // memcmp
            return;
    L1db1c24:
        if (r[2].ud[0] != 0)
            goto L1db1c8c;
        r[5].ud[0] = sx(r[17].uw[0] + 0xe);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1c3c)) // skipSpace
            return;
    L1db1c3c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5dd8;
        if (call.callGuest(8, 0x1db4940, 0x1db1c58)) // checkArg
            return;
    L1db1c58:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1c6c;
        r[18].ud[0] = 1;
    L1db1c6c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1c7c)) // skipSpace
            return;
    L1db1c7c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1c8c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd8a8;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x103318, 0x1db1ca4)) // memcmp
            return;
    L1db1ca4:
        if (r[2].ud[0] != 0)
            goto L1db1d0c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x9);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1cbc)) // skipSpace
            return;
    L1db1cbc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5de8;
        if (call.callGuest(8, 0x1db4940, 0x1db1cd8)) // checkArg
            return;
    L1db1cd8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1cec;
        r[18].ud[0] = 1;
    L1db1cec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1cfc)) // skipSpace
            return;
    L1db1cfc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1d0c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd8b8;
        r[6].ud[0] = 8;
        if (call.callGuest(8, 0x103318, 0x1db1d24)) // memcmp
            return;
    L1db1d24:
        if (r[2].ud[0] != 0)
            goto L1db1d8c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x8);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1d3c)) // skipSpace
            return;
    L1db1d3c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5e00;
        if (call.callGuest(8, 0x1db4940, 0x1db1d58)) // checkArg
            return;
    L1db1d58:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1d6c;
        r[18].ud[0] = 1;
    L1db1d6c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1d7c)) // skipSpace
            return;
    L1db1d7c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1d8c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd8c8;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x103318, 0x1db1da4)) // memcmp
            return;
    L1db1da4:
        if (r[2].ud[0] != 0)
            goto L1db1e0c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x9);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1dbc)) // skipSpace
            return;
    L1db1dbc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5e30;
        if (call.callGuest(8, 0x1db4940, 0x1db1dd8)) // checkArg
            return;
    L1db1dd8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1dec;
        r[18].ud[0] = 1;
    L1db1dec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1dfc)) // skipSpace
            return;
    L1db1dfc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1e0c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd8d8;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x103318, 0x1db1e24)) // memcmp
            return;
    L1db1e24:
        if (r[2].ud[0] != 0)
            goto L1db1e8c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x9);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1e3c)) // skipSpace
            return;
    L1db1e3c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5e50;
        if (call.callGuest(8, 0x1db4940, 0x1db1e58)) // checkArg
            return;
    L1db1e58:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1e6c;
        r[18].ud[0] = 1;
    L1db1e6c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1e7c)) // skipSpace
            return;
    L1db1e7c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1e8c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd8e8;
        r[6].ud[0] = 0xb;
        if (call.callGuest(8, 0x103318, 0x1db1ea4)) // memcmp
            return;
    L1db1ea4:
        if (r[2].ud[0] != 0)
            goto L1db1f0c;
        r[5].ud[0] = sx(r[17].uw[0] + 0xb);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1ebc)) // skipSpace
            return;
    L1db1ebc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5e70;
        if (call.callGuest(8, 0x1db4940, 0x1db1ed8)) // checkArg
            return;
    L1db1ed8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1eec;
        r[18].ud[0] = 1;
    L1db1eec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1efc)) // skipSpace
            return;
    L1db1efc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1f0c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd8f8;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x103318, 0x1db1f24)) // memcmp
            return;
    L1db1f24:
        if (r[2].ud[0] != 0)
            goto L1db1f8c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x9);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1f3c)) // skipSpace
            return;
    L1db1f3c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5ea0;
        if (call.callGuest(8, 0x1db4940, 0x1db1f58)) // checkArg
            return;
    L1db1f58:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1f6c;
        r[18].ud[0] = 1;
    L1db1f6c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1f7c)) // skipSpace
            return;
    L1db1f7c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db1f8c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd908;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x103318, 0x1db1fa4)) // memcmp
            return;
    L1db1fa4:
        if (r[2].ud[0] != 0)
            goto L1db200c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x9);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db1fbc)) // skipSpace
            return;
    L1db1fbc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5eb8;
        if (call.callGuest(8, 0x1db4940, 0x1db1fd8)) // checkArg
            return;
    L1db1fd8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db1fec;
        r[18].ud[0] = 1;
    L1db1fec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db1ffc)) // skipSpace
            return;
    L1db1ffc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db200c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd918;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x103318, 0x1db2024)) // memcmp
            return;
    L1db2024:
        if (r[2].ud[0] != 0)
            goto L1db208c;
        r[5].ud[0] = sx(r[17].uw[0] + 0xa);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db203c)) // skipSpace
            return;
    L1db203c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5ed0;
        if (call.callGuest(8, 0x1db4940, 0x1db2058)) // checkArg
            return;
    L1db2058:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db206c;
        r[18].ud[0] = 1;
    L1db206c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db207c)) // skipSpace
            return;
    L1db207c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db208c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd928;
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x1db20a4)) // memcmp
            return;
    L1db20a4:
        if (r[2].ud[0] != 0)
            goto L1db210c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x4);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db20bc)) // skipSpace
            return;
    L1db20bc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5ee0;
        if (call.callGuest(8, 0x1db4940, 0x1db20d8)) // checkArg
            return;
    L1db20d8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db20ec;
        r[18].ud[0] = 1;
    L1db20ec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db20fc)) // skipSpace
            return;
    L1db20fc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db210c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd930;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db2124)) // memcmp
            return;
    L1db2124:
        if (r[2].ud[0] != 0)
            goto L1db218c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db213c)) // skipSpace
            return;
    L1db213c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5f10;
        if (call.callGuest(8, 0x1db4940, 0x1db2158)) // checkArg
            return;
    L1db2158:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db216c;
        r[18].ud[0] = 1;
    L1db216c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db217c)) // skipSpace
            return;
    L1db217c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db218c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd938;
        r[6].ud[0] = 6;
        if (call.callGuest(8, 0x103318, 0x1db21a4)) // memcmp
            return;
    L1db21a4:
        if (r[2].ud[0] != 0)
            goto L1db220c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x6);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db21bc)) // skipSpace
            return;
    L1db21bc:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5f20;
        if (call.callGuest(8, 0x1db4940, 0x1db21d8)) // checkArg
            return;
    L1db21d8:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db21ec;
        r[18].ud[0] = 1;
    L1db21ec:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db21fc)) // skipSpace
            return;
    L1db21fc:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db220c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd940;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db2224)) // memcmp
            return;
    L1db2224:
        if (r[2].ud[0] != 0)
            goto L1db228c;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db223c)) // skipSpace
            return;
    L1db223c:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5f50;
        if (call.callGuest(8, 0x1db4940, 0x1db2258)) // checkArg
            return;
    L1db2258:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db226c;
        r[18].ud[0] = 1;
    L1db226c:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db227c)) // skipSpace
            return;
    L1db227c:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db228c:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd948;
        r[6].ud[0] = 8;
        if (call.callGuest(8, 0x103318, 0x1db22a4)) // memcmp
            return;
    L1db22a4:
        if (r[2].ud[0] != 0)
            goto L1db22f0;
        r[5].ud[0] = sx(r[17].uw[0] + 0x8);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db22bc)) // skipSpace
            return;
    L1db22bc:
        r[17] = r[2];
        f[0] = gpWord(call, -0x75c0);
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12440;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[18].ud[0] = 1;
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db22f0:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd958;
        r[6].ud[0] = 8;
        if (call.callGuest(8, 0x103318, 0x1db2308)) // memcmp
            return;
    L1db2308:
        if (r[2].ud[0] != 0)
            goto L1db2354;
        r[5].ud[0] = sx(r[17].uw[0] + 0x8);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2320)) // skipSpace
            return;
    L1db2320:
        r[17] = r[2];
        f[0] = gpWord(call, -0x75b8);
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12440;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[18].ud[0] = 1;
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db2354:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd968;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db236c)) // memcmp
            return;
    L1db236c:
        if (r[2].ud[0] != 0)
            goto L1db23d4;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2384)) // skipSpace
            return;
    L1db2384:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6020;
        if (call.callGuest(8, 0x1db4940, 0x1db23a0)) // checkArg
            return;
    L1db23a0:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db23b4;
        r[18].ud[0] = 1;
    L1db23b4:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db23c4)) // skipSpace
            return;
    L1db23c4:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db23d4:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd970;
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x1db23ec)) // memcmp
            return;
    L1db23ec:
        if (r[2].ud[0] != 0)
            goto L1db2454;
        r[5].ud[0] = sx(r[17].uw[0] + 0x4);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2404)) // skipSpace
            return;
    L1db2404:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6040;
        if (call.callGuest(8, 0x1db4940, 0x1db2420)) // checkArg
            return;
    L1db2420:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db2434;
        r[18].ud[0] = 1;
    L1db2434:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db2444)) // skipSpace
            return;
    L1db2444:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db2454:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd978;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db246c)) // memcmp
            return;
    L1db246c:
        if (r[2].ud[0] != 0)
            goto L1db24d4;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2484)) // skipSpace
            return;
    L1db2484:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6030;
        if (call.callGuest(8, 0x1db4940, 0x1db24a0)) // checkArg
            return;
    L1db24a0:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db24b4;
        r[18].ud[0] = 1;
    L1db24b4:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db24c4)) // skipSpace
            return;
    L1db24c4:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db24d4:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd980;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db24ec)) // memcmp
            return;
    L1db24ec:
        if (r[2].ud[0] != 0)
            goto L1db2554;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2504)) // skipSpace
            return;
    L1db2504:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd60d0;
        if (call.callGuest(8, 0x1db4940, 0x1db2520)) // checkArg
            return;
    L1db2520:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db2534;
        r[18].ud[0] = 1;
    L1db2534:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db2544)) // skipSpace
            return;
    L1db2544:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db2554:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd988;
        r[6].ud[0] = 8;
        if (call.callGuest(8, 0x103318, 0x1db256c)) // memcmp
            return;
    L1db256c:
        if (r[2].ud[0] != 0)
            goto L1db25d4;
        r[5].ud[0] = sx(r[17].uw[0] + 0x8);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2584)) // skipSpace
            return;
    L1db2584:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd60f0;
        if (call.callGuest(8, 0x1db4940, 0x1db25a0)) // checkArg
            return;
    L1db25a0:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db25b4;
        r[18].ud[0] = 1;
    L1db25b4:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db25c4)) // skipSpace
            return;
    L1db25c4:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db25d4:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd998;
        r[6].ud[0] = 8;
        if (call.callGuest(8, 0x103318, 0x1db25ec)) // memcmp
            return;
    L1db25ec:
        if (r[2].ud[0] != 0)
            goto L1db2654;
        r[5].ud[0] = sx(r[17].uw[0] + 0x8);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2604)) // skipSpace
            return;
    L1db2604:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5f80;
        if (call.callGuest(8, 0x1db4940, 0x1db2620)) // checkArg
            return;
    L1db2620:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db2634;
        r[18].ud[0] = 1;
    L1db2634:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db2644)) // skipSpace
            return;
    L1db2644:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db2654:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9a8;
        r[6].ud[0] = 0xa;
        if (call.callGuest(8, 0x103318, 0x1db266c)) // memcmp
            return;
    L1db266c:
        if (r[2].ud[0] != 0)
            goto L1db26d4;
        r[5].ud[0] = sx(r[17].uw[0] + 0xa);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2684)) // skipSpace
            return;
    L1db2684:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5fa8;
        if (call.callGuest(8, 0x1db4940, 0x1db26a0)) // checkArg
            return;
    L1db26a0:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db26b4;
        r[18].ud[0] = 1;
    L1db26b4:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db26c4)) // skipSpace
            return;
    L1db26c4:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db26d4:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9b8;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db26ec)) // memcmp
            return;
    L1db26ec:
        if (r[2].ud[0] != 0)
            goto L1db2754;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2704)) // skipSpace
            return;
    L1db2704:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5fc0;
        if (call.callGuest(8, 0x1db4940, 0x1db2720)) // checkArg
            return;
    L1db2720:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db2734;
        r[18].ud[0] = 1;
    L1db2734:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db2744)) // skipSpace
            return;
    L1db2744:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db2754:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9c0;
        r[6].ud[0] = 7;
        if (call.callGuest(8, 0x103318, 0x1db276c)) // memcmp
            return;
    L1db276c:
        if (r[2].ud[0] != 0)
            goto L1db27d4;
        r[5].ud[0] = sx(r[17].uw[0] + 0x7);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2784)) // skipSpace
            return;
    L1db2784:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6010;
        if (call.callGuest(8, 0x1db4940, 0x1db27a0)) // checkArg
            return;
    L1db27a0:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db27b4;
        r[18].ud[0] = 1;
    L1db27b4:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db27c4)) // skipSpace
            return;
    L1db27c4:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db27d4:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9c8;
        r[6].ud[0] = 8;
        if (call.callGuest(8, 0x103318, 0x1db27ec)) // memcmp
            return;
    L1db27ec:
        if (r[2].ud[0] != 0)
            goto L1db2854;
        r[5].ud[0] = sx(r[17].uw[0] + 0x8);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2804)) // skipSpace
            return;
    L1db2804:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5c70;
        if (call.callGuest(8, 0x1db4940, 0x1db2820)) // checkArg
            return;
    L1db2820:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db2834;
        r[18].ud[0] = 1;
    L1db2834:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db2844)) // skipSpace
            return;
    L1db2844:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db2854:
        r[4].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddd9d8;
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x1db286c)) // memcmp
            return;
    L1db286c:
        if (r[2].ud[0] != 0)
            goto L1db28d4;
        r[5].ud[0] = sx(r[17].uw[0] + 0x4);
        r[4] = r[16];
        if (call.callGuest(8, 0x1db4830, 0x1db2884)) // skipSpace
            return;
    L1db2884:
        r[17] = r[2];
        r[4] = r[16];
        r[5] = r[17];
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd5ff0;
        if (call.callGuest(8, 0x1db4940, 0x1db28a0)) // checkArg
            return;
    L1db28a0:
        r[17] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[2].ud[0])
            goto L1db28b4;
        r[18].ud[0] = 1;
    L1db28b4:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db28c4)) // skipSpace
            return;
    L1db28c4:
        r[17] = r[2];
        r[2].ud[0] = sx(w.opScriptArgs);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        w.opScriptArgs = r[2].uw[0];
    L1db28d4:
        if (r[18].ud[0] != 0)
            goto L1db28e8;
        r[4].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x101770, 0x1db28e8)) // exit
            return;
    L1db28e8:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db28f8)) // skipSpace
            return;
    L1db28f8:
        r[17] = r[2];
    L1db28fc:
        r[3].ud[0] = sx(gpWord(call, -0x675c));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db14d0))
                return;
            goto L1db14d0;
        }
    L1db290c:
        call.close(0x50, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db1400, 0x1db1438, 0x1db144c, 0x1db149c, 0x1db14e4, 0x1db1500, 0x1db1518, 0x1db1534,
                              0x1db1558, 0x1db1580, 0x1db1598, 0x1db15b4, 0x1db15d8, 0x1db1600, 0x1db1618, 0x1db1634,
                              0x1db1658, 0x1db1680, 0x1db1698, 0x1db16b4, 0x1db16d8, 0x1db1704, 0x1db1724, 0x1db173c,
                              0x1db1758, 0x1db177c, 0x1db17a4, 0x1db17bc, 0x1db17d8, 0x1db17fc, 0x1db1824, 0x1db183c,
                              0x1db1858, 0x1db187c, 0x1db18a4, 0x1db18bc, 0x1db18d8, 0x1db18fc, 0x1db1924, 0x1db193c,
                              0x1db1958, 0x1db197c, 0x1db19a4, 0x1db19bc, 0x1db19d8, 0x1db19fc, 0x1db1a24, 0x1db1a3c,
                              0x1db1a58, 0x1db1a7c, 0x1db1aa4, 0x1db1abc, 0x1db1ad8, 0x1db1afc, 0x1db1b24, 0x1db1b3c,
                              0x1db1b58, 0x1db1b7c, 0x1db1ba4, 0x1db1bbc, 0x1db1bd8, 0x1db1bfc, 0x1db1c24, 0x1db1c3c,
                              0x1db1c58, 0x1db1c7c, 0x1db1ca4, 0x1db1cbc, 0x1db1cd8, 0x1db1cfc, 0x1db1d24, 0x1db1d3c,
                              0x1db1d58, 0x1db1d7c, 0x1db1da4, 0x1db1dbc, 0x1db1dd8, 0x1db1dfc, 0x1db1e24, 0x1db1e3c,
                              0x1db1e58, 0x1db1e7c, 0x1db1ea4, 0x1db1ebc, 0x1db1ed8, 0x1db1efc, 0x1db1f24, 0x1db1f3c,
                              0x1db1f58, 0x1db1f7c, 0x1db1fa4, 0x1db1fbc, 0x1db1fd8, 0x1db1ffc, 0x1db2024, 0x1db203c,
                              0x1db2058, 0x1db207c, 0x1db20a4, 0x1db20bc, 0x1db20d8, 0x1db20fc, 0x1db2124, 0x1db213c,
                              0x1db2158, 0x1db217c, 0x1db21a4, 0x1db21bc, 0x1db21d8, 0x1db21fc, 0x1db2224, 0x1db223c,
                              0x1db2258, 0x1db227c, 0x1db22a4, 0x1db22bc, 0x1db2308, 0x1db2320, 0x1db236c, 0x1db2384,
                              0x1db23a0, 0x1db23c4, 0x1db23ec, 0x1db2404, 0x1db2420, 0x1db2444, 0x1db246c, 0x1db2484,
                              0x1db24a0, 0x1db24c4, 0x1db24ec, 0x1db2504, 0x1db2520, 0x1db2544, 0x1db256c, 0x1db2584,
                              0x1db25a0, 0x1db25c4, 0x1db25ec, 0x1db2604, 0x1db2620, 0x1db2644, 0x1db266c, 0x1db2684,
                              0x1db26a0, 0x1db26c4, 0x1db26ec, 0x1db2704, 0x1db2720, 0x1db2744, 0x1db276c, 0x1db2784,
                              0x1db27a0, 0x1db27c4, 0x1db27ec, 0x1db2804, 0x1db2820, 0x1db2844, 0x1db286c, 0x1db2884,
                              0x1db28a0, 0x1db28c4, 0x1db28e8, 0x1db28f8, 0x1db14d0);

    // int checkArg(char *, int, int *): an opening script entry's arguments read (opScriptArgs).
    DC_OVERLAY_ROUTINE(title, 0x1db4940, "checkArg__FPciPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db4a14: goto L1db4a14;
        case 0x1db4aa0: goto L1db4aa0;
        case 0x1db4adc: goto L1db4adc;
        case 0x1db4afc: goto L1db4afc;
        case 0x1db4b48: goto L1db4b48;
        case 0x1db4bcc: goto L1db4bcc;
        case 0x1db4bd8: goto L1db4bd8;
        case 0x1db4c00: goto L1db4c00;
        case 0x1db4ca4: goto L1db4ca4;
        case 0x1db4cc8: goto L1db4cc8;
        case 0x1db4d14: goto L1db4d14;
        case 0x1db4d98: goto L1db4d98;
        case 0x1db4da4: goto L1db4da4;
        case 0x1db4dcc: goto L1db4dcc;
        case 0x1db4e70: goto L1db4e70;
        case 0x1db4990: goto L1db4990;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[16] = r[6];
        r[19] = r[5];
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        if (r[2].ud[0] != 0)
            goto L1db4984;
        r[2] = r[5];
        goto L1db4e8c;
    L1db4984:
        r[18] = {};
        goto L1db4e78;
    L1db4990:
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[3].ud[0] = sx(w.opScriptArgs);
        r[4].ud[0] = sx(r[3].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12440;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[20].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        r[6].ud[0] = 2;
        if (r[4].ud[0] == r[6].ud[0])
            goto L1db4cb0;
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1db4aac;
        if (r[4].ud[0] == 0)
            goto L1db49e4;
        goto L1db4e74;
    L1db49e4:
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x22;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1db4a04;
        r[2].ud[0] = sx(0xffffffff);
        goto L1db4e8c;
    L1db4a04:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[2] = {};
        goto L1db4a6c;
    L1db4a14:
        r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[4].ud[0] = 0x22;
        if (r[6].ud[0] != r[4].ud[0])
            goto L1db4a4c;
        r[4].ud[0] = sx(r[3].uw[0] << 6);
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e10440;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        goto L1db4a78;
    L1db4a4c:
        r[5].ud[0] = sx(r[3].uw[0] << 6);
        r[4].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e10440;
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1db4a6c:
        r[4].ud[0] = sd(r[2].ud[0]) < 64 ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db4a14))
                return;
            goto L1db4a14;
        }
    L1db4a78:
        r[3].ud[0] = 0x40;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1db4a90;
        r[2].ud[0] = sx(0xffffffff);
        goto L1db4e8c;
    L1db4a90:
        r[4] = r[17];
        r[5] = r[19];
        if (call.callGuest(8, 0x1db4830, 0x1db4aa0)) // skipSpace
            return;
    L1db4aa0:
        r[19] = r[2];
        goto L1db4e74;
    L1db4aac:
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x2c;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1db4acc;
        r[2].ud[0] = sx(0xffffffff);
        goto L1db4e8c;
    L1db4acc:
        r[5].ud[0] = sx(r[19].uw[0] + 0x1);
        r[4] = r[17];
        if (call.callGuest(8, 0x1db4830, 0x1db4adc)) // skipSpace
            return;
    L1db4adc:
        r[19] = r[2];
        r[21].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4] = r[21];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddda00;
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x103318, 0x1db4afc)) // memcmp
            return;
    L1db4afc:
        if (r[2].ud[0] != 0)
            goto L1db4b30;
        r[4].ud[0] = 0x3f800000;
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[19].ud[0] = sx(r[19].uw[0] + 0x2);
        goto L1db4c94;
    L1db4b30:
        r[4] = r[21];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddda08;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db4b48)) // memcmp
            return;
    L1db4b48:
        if (r[2].ud[0] != 0)
            goto L1db4b78;
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[19].ud[0] = sx(r[19].uw[0] + 0x3);
        goto L1db4c94;
    L1db4b78:
        r[3] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        r[2].ud[0] = 0x2d;
        if (r[4].ud[0] != r[2].ud[0])
            goto L1db4b90;
        r[3].ud[0] = 1;
    L1db4b90:
        r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1db4bac;
        r[1].ud[0] = sd(r[4].ud[0]) < 58 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db4bac;
        r[3].ud[0] = 1;
    L1db4bac:
        if (r[3].ud[0] != 0)
            goto L1db4bc0;
        r[2].ud[0] = sx(0xffffffff);
        goto L1db4e8c;
    L1db4bc0:
        r[4] = r[21];
        if (call.callGuest(8, 0x100218, 0x1db4bcc)) // atof
            return;
    L1db4bcc:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db4bd8)) // dptofp
            return;
    L1db4bd8:
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2] = {};
        goto L1db4c70;
    L1db4c00:
        r[3] = {};
        r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[4].ud[0] = 0x2d;
        if (r[5].ud[0] != r[4].ud[0])
            goto L1db4c20;
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[3].ud[0] = 1;
    L1db4c20:
        r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[4].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
        if (r[4].ud[0] != 0)
            goto L1db4c48;
        r[1].ud[0] = sd(r[5].ud[0]) < 58 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db4c48;
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[3].ud[0] = 1;
    L1db4c48:
        r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[4].ud[0] = 0x2e;
        if (r[5].ud[0] != r[4].ud[0])
            goto L1db4c64;
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[3].ud[0] = 1;
    L1db4c64:
        if (r[3].ud[0] == 0)
            goto L1db4c7c;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1db4c70:
        r[3].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db4c00))
                return;
            goto L1db4c00;
        }
    L1db4c7c:
        r[3].ud[0] = 0x20;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1db4c94;
        r[2].ud[0] = sx(0xffffffff);
        goto L1db4e8c;
    L1db4c94:
        r[4] = r[17];
        r[5] = r[19];
        if (call.callGuest(8, 0x1db4830, 0x1db4ca4)) // skipSpace
            return;
    L1db4ca4:
        r[19] = r[2];
        goto L1db4e74;
    L1db4cb0:
        r[21].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[4] = r[21];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddda00;
        if (call.callGuest(8, 0x103318, 0x1db4cc8)) // memcmp
            return;
    L1db4cc8:
        if (r[2].ud[0] != 0)
            goto L1db4cfc;
        r[4].ud[0] = 0x3f800000;
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[19].ud[0] = sx(r[19].uw[0] + 0x2);
        goto L1db4e60;
    L1db4cfc:
        r[4] = r[21];
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddda08;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x103318, 0x1db4d14)) // memcmp
            return;
    L1db4d14:
        if (r[2].ud[0] != 0)
            goto L1db4d44;
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[19].ud[0] = sx(r[19].uw[0] + 0x3);
        goto L1db4e60;
    L1db4d44:
        r[3] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[21].uw[0])));
        r[2].ud[0] = 0x2d;
        if (r[4].ud[0] != r[2].ud[0])
            goto L1db4d5c;
        r[3].ud[0] = 1;
    L1db4d5c:
        r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1db4d78;
        r[1].ud[0] = sd(r[4].ud[0]) < 58 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db4d78;
        r[3].ud[0] = 1;
    L1db4d78:
        if (r[3].ud[0] != 0)
            goto L1db4d8c;
        r[2].ud[0] = sx(0xffffffff);
        goto L1db4e8c;
    L1db4d8c:
        r[4] = r[21];
        if (call.callGuest(8, 0x100218, 0x1db4d98)) // atof
            return;
    L1db4d98:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db4da4)) // dptofp
            return;
    L1db4da4:
        r[2].ud[0] = sx(w.opScriptArgs);
        r[3].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e12444;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        r[2] = {};
        goto L1db4e3c;
    L1db4dcc:
        r[3] = {};
        r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[4].ud[0] = 0x2d;
        if (r[5].ud[0] != r[4].ud[0])
            goto L1db4dec;
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[3].ud[0] = 1;
    L1db4dec:
        r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[4].ud[0] = sd(r[5].ud[0]) < 48 ? 1 : 0;
        if (r[4].ud[0] != 0)
            goto L1db4e14;
        r[1].ud[0] = sd(r[5].ud[0]) < 58 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db4e14;
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[3].ud[0] = 1;
    L1db4e14:
        r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[4].ud[0] = 0x2e;
        if (r[5].ud[0] != r[4].ud[0])
            goto L1db4e30;
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[3].ud[0] = 1;
    L1db4e30:
        if (r[3].ud[0] == 0)
            goto L1db4e48;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1db4e3c:
        r[3].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db4dcc))
                return;
            goto L1db4dcc;
        }
    L1db4e48:
        r[3].ud[0] = 0x20;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1db4e60;
        r[2].ud[0] = sx(0xffffffff);
        goto L1db4e8c;
    L1db4e60:
        r[4] = r[17];
        r[5] = r[19];
        if (call.callGuest(8, 0x1db4830, 0x1db4e70)) // skipSpace
            return;
    L1db4e70:
        r[19] = r[2];
    L1db4e74:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1db4e78:
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db4990))
                return;
            goto L1db4990;
        }
        r[2] = r[19];
    L1db4e8c:
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db4940, 0x1db4a14, 0x1db4aa0, 0x1db4adc, 0x1db4afc, 0x1db4b48, 0x1db4bcc, 0x1db4bd8,
                              0x1db4c00, 0x1db4ca4, 0x1db4cc8, 0x1db4d14, 0x1db4d98, 0x1db4da4, 0x1db4dcc, 0x1db4e70,
                              0x1db4990);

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
        r[2].ud[0] = sx(r[21].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd67f0;
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1db88b4)) // CTextureManager::GetTexture
            return;
    L1db88b4:
        r[17] = r[2];
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd67f4;
        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1db88dc)) // CTextureManager::GetTexture
            return;
    L1db88dc:
        if (r[17].ud[0] == 0)
            goto L1db88ec;
        if (r[2].ud[0] != 0)
            goto L1db88f4;
    L1db88ec:
        goto L1db8ecc;
    L1db88f4:
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        r[23].ud[0] = r[3].ud[0] & 0x3fff;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x28));
        r[22].ud[0] = r[3].ud[0] & 0x3fff;
        r[3].ud[0] = dword(call, r[2].uw[0] + 0x28);
        r[3].ud[0] = r[3].ud[0] >> 14;
        r[3].ud[0] = r[3].ud[0] & 0x3f;
        r[16].ud[0] = r[3].ud[0] << 32;
        r[16].ud[0] = static_cast<uint64_t>(sd(r[16].ud[0]) >> 32);
        r[3].ud[0] = dword(call, r[17].uw[0] + 0x28);
        r[3].ud[0] = r[3].ud[0] >> 14;
        r[3].ud[0] = r[3].ud[0] & 0x3f;
        r[17].ud[0] = r[3].ud[0] << 32;
        r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 32);
        r[3].ud[0] = 1;
        if (r[21].ud[0] == r[3].ud[0])
            goto L1db8ecc;
        r[3].ud[0] = 4;
        if (r[21].ud[0] == r[3].ud[0])
            goto L1db8ecc;
        r[3].ud[0] = 5;
        if (r[21].ud[0] == r[3].ud[0])
            goto L1db8ecc;
        r[3].ud[0] = 7;
        if (r[21].ud[0] == r[3].ud[0])
            goto L1db8ecc;
        r[2].ud[0] = sx(w.opPause);
        if (r[2].ud[0] != 0)
            goto L1db8b44;
        r[2].ud[0] = sx(r[21].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b44;
        r[20].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6814;
        r[5].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(word(call, r[5].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db89b8;
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6818;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = 0;
    L1db89b8:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b48;
        r[19].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        f[0] = word(call, r[19].uw[0]);
        r[1].ud[0] = 0x1de0000;
        f[1] = word(call, 0x1de1fe4);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1db8a68;
        }
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[19].uw[0]) = f[0];
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6818;
        r[6].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(word(call, r[6].uw[0]));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db8a4c;
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1db8a18;
        goto L1db8b44;
    L1db8a18:
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[4].ud[0] = sx(word(call, r[5].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1db8b44;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[20].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        if (r[2].ud[0] != r[4].ud[0])
            goto L1db8b44;
        word(call, r[6].uw[0]) = r[3].uw[0];
        goto L1db8b44;
    L1db8a4c:
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        if (sd(r[2].ud[0]) <= 0)
            goto L1db8b44;
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        word(call, r[20].uw[0]) = r[2].uw[0];
        goto L1db8b44;
    L1db8a68:
        if (call.callGuest(8, 0x1046f8, 0x1db8a70)) // rand
            return;
    L1db8a70:
        r[3].ud[0] = 0xc8;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        if (r[2].ud[0] != 0)
            goto L1db8ad0;
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        if (r[2].ud[0] != 0)
            goto L1db8b44;
        r[3].ud[0] = 1;
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6818;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        word(call, r[20].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x41700000;
        f[1] = r[2].uw[0];
        r[1].ud[0] = 0x1de0000;
        f[0] = word(call, 0x1de1fe4);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[19].uw[0]) = f[0];
        goto L1db8b44;
    L1db8ad0:
        r[2].ud[0] = 2;
        if (r[21].ud[0] != r[2].ud[0])
            goto L1db8b30;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1bac));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db8b14;
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1bac) = r[2].uw[0];
        r[1].ud[0] = 0x1de0000;
        f[0] = word(call, 0x1de1fe4);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1bb0) = f[0];
        goto L1db8b44;
    L1db8b14:
        word(call, r[20].uw[0]) = 0;
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6818;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = 0;
        goto L1db8b44;
    L1db8b30:
        word(call, r[20].uw[0]) = 0;
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6818;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = 0;
    L1db8b44:
        r[2].ud[0] = sx(r[21].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b44;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6808;
        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[4].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd67fc;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6810;
        r[20].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[20].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        word(call, call.sp() + 0xc0) = 0;
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0xc8) = r[2].uw[0];
        word(call, call.sp() + 0xcc) = r[5].uw[0];
        dword(call, call.sp()) = 0;
        r[3].ud[0] = 0x58;
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd67f8;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        dword(call, call.sp() + 0x8) = r[2].ud[0];
        dword(call, call.sp() + 0x10) = 0;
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
        if (r[6].ud[0] != 0)
            goto L1db8cbc;
        r[1].ud[0] = 0x1de0000;
        f[1] = word(call, 0x1de1bb0);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db8c78;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1bac));
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db8c58;
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1bac) = r[2].uw[0];
    L1db8c58:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1bac));
        r[2].ud[0] = 6;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db8c78;
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1bac) = r[2].uw[0];
    L1db8c78:
        r[1].ud[0] = 0x1de0000;
        f[1] = word(call, 0x1de1be4);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db8cbc;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1be0));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db8cbc;
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1be0) = r[2].uw[0];
    L1db8cbc:
        if (r[6].ud[0] != 0)
            goto L1db8d98;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b50;
        r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[1].ud[0] = 0x1de0000;
        f[1] = word(call, 0x1de1fe4);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1db8d78;
        }
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0]) = f[0];
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = byte(call, r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto L1db8d98;
        r[2].ud[0] = 0x42c80000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db8d24)) // fptosi
            return;
    L1db8d24:
        r[3].ud[0] = 6;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        if (r[2].ud[0] != 0)
            goto L1db8d98;
        if (call.callGuest(8, 0x1046f8, 0x1db8d48)) // rand
            return;
    L1db8d48:
        r[3].ud[0] = r[2].ud[0] & 0x3;
        if (sd(r[2].ud[0]) >= 0)
            goto L1db8d60;
        if (r[3].ud[0] == 0)
            goto L1db8d60;
        r[3].ud[0] = sx(r[3].uw[0] - 0x4);
    L1db8d60:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b4c;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        goto L1db8d98;
    L1db8d78:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b4c;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
    L1db8d98:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b4c;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd680c;
        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[4].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6804;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[20].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        word(call, call.sp() + 0xd4) = r[3].uw[0];
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        word(call, call.sp() + 0xdc) = r[5].uw[0];
        dword(call, call.sp()) = 0;
        r[3].ud[0] = 0x58;
        r[2].ud[0] = 0x1dd0000;
        r[2].ud[0] = 0x1dd6800;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        dword(call, call.sp() + 0x8) = r[2].ud[0];
        dword(call, call.sp() + 0x10) = 0;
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
        if (r[2].ud[0] != 0)
            goto L1db8e68;
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(word(call, 0x1de1bb4));
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1db8e68;
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1bb4) = r[2].uw[0];
    L1db8e68:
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
        r[3].ud[0] = sx(r[20].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[19].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1dda9c0;
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        if (r[5].ud[0] == 0)
            goto L1dc4080;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dc3d5c)) // CTextureManager::GetTexture
            return;
    L1dc3d5c:
        r[18] = r[2];
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9c4;
        r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dc3d84)) // CTextureManager::GetTexture
            return;
    L1dc3d84:
        if (r[18].ud[0] == 0)
            goto L1dc3d94;
        if (r[2].ud[0] != 0)
            goto L1dc3d9c;
    L1dc3d94:
        goto L1dc4080;
    L1dc3d9c:
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        r[22].ud[0] = r[3].ud[0] & 0x3fff;
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x28));
        r[16].ud[0] = r[3].ud[0] & 0x3fff;
        r[2].ud[0] = dword(call, r[2].uw[0] + 0x28);
        r[2].ud[0] = r[2].ud[0] >> 14;
        r[2].ud[0] = r[2].ud[0] & 0x3f;
        r[17].ud[0] = r[2].ud[0] << 32;
        r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 32);
        r[2].ud[0] = dword(call, r[18].uw[0] + 0x28);
        r[2].ud[0] = r[2].ud[0] >> 14;
        r[2].ud[0] = r[2].ud[0] & 0x3f;
        r[18].ud[0] = r[2].ud[0] << 32;
        r[18].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 32);
        r[2].ud[0] = sx(r[20].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[20].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b44;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9d8;
        r[4].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[4].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9cc;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9e0;
        r[21].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(word(call, r[21].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        word(call, call.sp() + 0xa0) = 0;
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0xa8) = r[2].uw[0];
        word(call, call.sp() + 0xac) = r[5].uw[0];
        dword(call, call.sp()) = 0;
        r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9c8;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        dword(call, call.sp() + 0x8) = r[2].ud[0];
        dword(call, call.sp() + 0x10) = 0;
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
        if (r[2].ud[0] != 0)
            goto L1dc3f78;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b50;
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        r[1].ud[0] = 0x1de0000;
        f[1] = word(call, 0x1de1fe4);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1dc3f58;
        }
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0]) = f[0];
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = byte(call, r[2].uw[0]);
        if (r[2].ud[0] == 0)
            goto L1dc3f78;
        r[2].ud[0] = 0x42c80000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1dc3f04)) // fptosi
            return;
    L1dc3f04:
        r[3].ud[0] = 6;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        if (r[2].ud[0] != 0)
            goto L1dc3f78;
        if (call.callGuest(8, 0x1046f8, 0x1dc3f28)) // rand
            return;
    L1dc3f28:
        r[3].ud[0] = r[2].ud[0] & 0x3;
        if (sd(r[2].ud[0]) >= 0)
            goto L1dc3f40;
        if (r[3].ud[0] == 0)
            goto L1dc3f40;
        r[3].ud[0] = sx(r[3].uw[0] - 0x4);
    L1dc3f40:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b4c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        goto L1dc3f78;
    L1dc3f58:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b4c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b54;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
    L1dc3f78:
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1de1b4c;
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9dc;
        r[4].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[4].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9d4;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[21].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        word(call, call.sp() + 0xb4) = r[3].uw[0];
        word(call, call.sp() + 0xb8) = r[2].uw[0];
        word(call, call.sp() + 0xbc) = r[5].uw[0];
        dword(call, call.sp()) = 0;
        r[3].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[2].ud[0] = 0x1dda9d0;
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        dword(call, call.sp() + 0x8) = r[2].ud[0];
        dword(call, call.sp() + 0x10) = 0;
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
    L1dc4080:
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc3c90, 0x1dc3cc8, 0x1dc3cd8, 0x1dc3cf0, 0x1dc3d04, 0x1dc3d10, 0x1dc3d1c, 0x1dc3d5c,
                              0x1dc3d84, 0x1dc3e98, 0x1dc3f04, 0x1dc3f28, 0x1dc401c, 0x1dc402c, 0x1dc403c, 0x1dc4054,
                              0x1dc4068, 0x1dc4074, 0x1dc4080);

    // void CBombEffect::Step(): the opening's bomb effect stepped.
    DC_OVERLAY_ROUTINE(title, 0x1dad9c0, "Step__11CBombEffectFv", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1dad9cc: goto L1dad9cc;
        case 0x1dadbb4: goto L1dadbb4;
        default: break;
        }
        r[3] = {};
        goto L1dadb9c;
    L1dad9cc:
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[9].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[10].ud[0] = sx(r[9].uw[0] + 0x100);
        r[5].ud[0] = sx(word(call, r[9].uw[0] + 0x100));
        r[8].ud[0] = 1;
        if (r[5].ud[0] != r[8].ud[0])
            goto L1dadb98;
        r[5].ud[0] = sx(r[9].uw[0] + 0x80);
        r[7].ud[0] = sx(word(call, r[9].uw[0] + 0x80));
        r[6].ud[0] = 3;
        if (r[7].ud[0] == r[6].ud[0])
            goto L1dadb50;
        r[6].ud[0] = 2;
        if (r[7].ud[0] == r[6].ud[0])
            goto L1dadaf0;
        if (r[7].ud[0] == r[8].ud[0])
            goto L1dada88;
        if (r[7].ud[0] == 0)
            goto L1dada20;
        goto L1dadb98;
    L1dada20:
        r[7].ud[0] = sx(r[9].uw[0] + 0xa0);
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[6].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        r[6].ud[0] = 0x41000000;
        f[0] = r[6].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        f[1] = word(call, r[9].uw[0] + 0xe0);
        r[6].ud[0] = 0x40800000;
        f[0] = r[6].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xe0) = f[0];
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
        if (r[6].ud[0] != 0)
            goto L1dadb98;
        word(call, r[7].uw[0]) = 0;
        r[6].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[5].uw[0]) = r[6].uw[0];
        goto L1dadb98;
    L1dada88:
        r[7].ud[0] = sx(r[9].uw[0] + 0xa0);
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[6].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        r[6].ud[0] = 0x3f800000;
        f[0] = r[6].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        f[1] = word(call, r[9].uw[0] + 0xe0);
        r[6].ud[0] = 0x41000000;
        f[0] = r[6].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xe0) = f[0];
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
        if (r[6].ud[0] != 0)
            goto L1dadb98;
        word(call, r[7].uw[0]) = 0;
        r[6].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[5].uw[0]) = r[6].uw[0];
        goto L1dadb98;
    L1dadaf0:
        r[7].ud[0] = sx(r[9].uw[0] + 0xa0);
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[6].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        f[0] = gpWord(call, -0x7d70);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        f[1] = word(call, r[9].uw[0] + 0xe0);
        r[6].ud[0] = 0x40400000;
        f[0] = r[6].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xe0) = f[0];
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sd(r[6].ud[0]) < 20 ? 1 : 0;
        if (r[6].ud[0] != 0)
            goto L1dadb98;
        word(call, r[7].uw[0]) = 0;
        r[6].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[5].uw[0]) = r[6].uw[0];
        goto L1dadb98;
    L1dadb50:
        r[5].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[5].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        f[0] = gpWord(call, -0x7f80);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        f[1] = word(call, r[9].uw[0] + 0xe0);
        r[5].ud[0] = 0x40000000;
        f[0] = r[5].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xe0) = f[0];
        r[5].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[5].ud[0] = sd(r[5].ud[0]) < 80 ? 1 : 0;
        if (r[5].ud[0] != 0)
            goto L1dadb98;
        word(call, r[10].uw[0]) = 0;
    L1dadb98:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1dadb9c:
        r[5].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
        if (r[5].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dad9cc))
                return;
            goto L1dad9cc;
        }
        r[3].ud[0] = 5;
        goto L1dadd3c;
    L1dadbb4:
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[9].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[10].ud[0] = sx(r[9].uw[0] + 0x100);
        r[5].ud[0] = sx(word(call, r[9].uw[0] + 0x100));
        r[8].ud[0] = 1;
        if (r[5].ud[0] != r[8].ud[0])
            goto L1dadd38;
        r[5].ud[0] = sx(r[9].uw[0] + 0x80);
        r[7].ud[0] = sx(word(call, r[9].uw[0] + 0x80));
        r[6].ud[0] = 3;
        if (r[7].ud[0] == r[6].ud[0])
            goto L1dadcf0;
        r[6].ud[0] = 2;
        if (r[7].ud[0] == r[6].ud[0])
            goto L1dadca8;
        if (r[7].ud[0] == r[8].ud[0])
            goto L1dadc58;
        if (r[7].ud[0] == 0)
            goto L1dadc08;
        goto L1dadd38;
    L1dadc08:
        r[7].ud[0] = sx(r[9].uw[0] + 0xa0);
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[6].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        r[6].ud[0] = 0x41800000;
        f[0] = r[6].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
        if (r[6].ud[0] != 0)
            goto L1dadd38;
        word(call, r[7].uw[0]) = 0;
        r[6].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[5].uw[0]) = r[6].uw[0];
        goto L1dadd38;
    L1dadc58:
        r[7].ud[0] = sx(r[9].uw[0] + 0xa0);
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[6].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        r[6].ud[0] = 0x41000000;
        f[0] = r[6].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
        if (r[6].ud[0] != 0)
            goto L1dadd38;
        word(call, r[7].uw[0]) = 0;
        r[6].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[5].uw[0]) = r[6].uw[0];
        goto L1dadd38;
    L1dadca8:
        r[7].ud[0] = sx(r[9].uw[0] + 0xa0);
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[6].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        f[0] = gpWord(call, -0x7d70);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        r[6].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[6].ud[0] = sd(r[6].ud[0]) < 20 ? 1 : 0;
        if (r[6].ud[0] != 0)
            goto L1dadd38;
        word(call, r[7].uw[0]) = 0;
        r[6].ud[0] = sx(word(call, r[5].uw[0]));
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        word(call, r[5].uw[0]) = r[6].uw[0];
        goto L1dadd38;
    L1dadcf0:
        r[5].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        word(call, r[9].uw[0] + 0xa0) = r[5].uw[0];
        f[1] = word(call, r[9].uw[0] + 0xc0);
        f[0] = gpWord(call, -0x7f80);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xc0) = f[0];
        f[1] = word(call, r[9].uw[0] + 0xe0);
        r[5].ud[0] = 0x40000000;
        f[0] = r[5].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[9].uw[0] + 0xe0) = f[0];
        r[5].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[5].ud[0] = sd(r[5].ud[0]) < 80 ? 1 : 0;
        if (r[5].ud[0] != 0)
            goto L1dadd38;
        word(call, r[10].uw[0]) = 0;
    L1dadd38:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1dadd3c:
        r[5].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
        if (r[5].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dadbb4))
                return;
            goto L1dadbb4;
        }
        return;
    }
    DC_OVERLAY_RESUMES(title, 0x1dad9c0, 0x1dad9cc, 0x1dadbb4);

    // void OpSetVolPanSE(float *, float, float, int, int, int): an opening sound effect's volume and pan set from its
    // position.
    DC_OVERLAY_ROUTINE(title, 0x1db10a0, "OpSetVolPanSE__FPfffiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1db10dc: goto L1db10dc;
        case 0x1db113c: goto L1db113c;
        case 0x1db115c: goto L1db115c;
        case 0x1db1170: goto L1db1170;
        case 0x1db1180: goto L1db1180;
        case 0x1db11a8: goto L1db11a8;
        case 0x1db11e4: goto L1db11e4;
        default: break;
        }
        call.open(0x60, saves);
        r[2] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[5].ud[0] = sx(call.sp() + 0x5c);
        r[6] = r[2];
        if (call.callGuest(8, 0x15ac00, 0x1db10dc)) // SndGetVolPan
            return;
    L1db10dc:
        f[1] = word(call, call.sp() + 0x5c);
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1db1100;
        }
        word(call, call.sp() + 0x5c) = r[2].uw[0];
    L1db1100:
        f[1] = word(call, call.sp() + 0x5c);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1db1124;
        }
        word(call, call.sp() + 0x5c) = r[2].uw[0];
    L1db1124:
        r[2].ud[0] = 0x427c0000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0x5c);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db113c)) // fptosi
            return;
    L1db113c:
        r[8].ud[0] = sx(r[2].uw[0] + 0x40);
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = r[18];
        r[6] = r[17];
        r[7] = r[16];
        r[9] = {};
        if (call.callGuest(8, 0x145990, 0x1db115c)) // CSound::SE_SetPan
            return;
    L1db115c:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = r[17];
        r[6] = r[16];
        if (call.callGuest(8, 0x143b70, 0x1db1170)) // CSound::GetSeNo
            return;
    L1db1170:
        r[19] = r[2];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x143b60, 0x1db1180)) // CSound::GetSeInfTbl
            return;
    L1db1180:
        r[3].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, call.sp() + 0x58);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1db11a8)) // fptosi
            return;
    L1db11a8:
        if (sd(r[2].ud[0]) >= 0)
            goto L1db11b4;
        r[2] = {};
    L1db11b4:
        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1db11c4;
        r[2].ud[0] = 0x7f;
    L1db11c4:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = r[18];
        r[6] = r[17];
        r[7] = r[16];
        r[8] = r[2];
        r[9] = {};
        if (call.callGuest(8, 0x145880, 0x1db11e4)) // CSound::SE_SetVol
            return;
    L1db11e4:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db10a0, 0x1db10dc, 0x1db113c, 0x1db115c, 0x1db1170, 0x1db1180, 0x1db11a8, 0x1db11e4);

    // void OpPlayVolSE(int, int, int, float): an opening sound effect played at a volume.
    DC_OVERLAY_ROUTINE(title, 0x1db1210, "OpPlayVolSE__Fiiif", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1db1248: goto L1db1248;
        case 0x1db1258: goto L1db1258;
        case 0x1db127c: goto L1db127c;
        case 0x1db12c0: goto L1db12c0;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        f[20] = f[12];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x143b70, 0x1db1248)) // CSound::GetSeNo
            return;
    L1db1248:
        r[16] = r[2];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x143b60, 0x1db1258)) // CSound::GetSeInfTbl
            return;
    L1db1258:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1db127c)) // fptosi
            return;
    L1db127c:
        if (sd(r[2].ud[0]) >= 0)
            goto L1db1288;
        r[2] = {};
    L1db1288:
        r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1db1298;
        r[2].ud[0] = 0x7f;
    L1db1298:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = r[19];
        r[6] = r[18];
        r[7] = r[17];
        r[8].ud[0] = 0x40;
        r[9].ud[0] = 0x7f;
        r[10] = r[2];
        r[11] = {};
        if (call.callGuest(8, 0x1455f0, 0x1db12c0)) // CSound::SE_Play
            return;
    L1db12c0:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db1210, 0x1db1248, 0x1db1258, 0x1db127c, 0x1db12c0);

    // void ReaderShadow(): the opening's shadow drawn.
    DC_OVERLAY_ROUTINE(title, 0x1db7760, "ReaderShadow__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db7780: goto L1db7780;
        case 0x1db7798: goto L1db7798;
        case 0x1db77b0: goto L1db77b0;
        case 0x1db77c4: goto L1db77c4;
        case 0x1db77dc: goto L1db77dc;
        case 0x1db77f4: goto L1db77f4;
        case 0x1db7808: goto L1db7808;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 6;
        if (call.callGuest(8, 0x133070, 0x1db7780)) // CTextureManager::ReloadTexture
            return;
    L1db7780:
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(word(call, 0x1df69bc));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddf10;
        if (call.callGuest(8, 0x128700, 0x1db7798)) // CFrame::SearchFrame
            return;
    L1db7798:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1db77c4;
        r[5].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x1281b0, 0x1db77b0)) // CFrame::GetLWMatrix
            return;
    L1db77b0:
        f[12] = word(call, call.sp() + 0x40);
        f[13] = word(call, call.sp() + 0x44);
        f[14] = word(call, call.sp() + 0x48);
        if (call.callGuest(8, 0x1db7a80, 0x1db77c4)) // DrawShadow
            return;
    L1db77c4:
        r[1].ud[0] = 0x1df0000;
        r[4].ud[0] = sx(word(call, 0x1df69bc));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddf18;
        if (call.callGuest(8, 0x128700, 0x1db77dc)) // CFrame::SearchFrame
            return;
    L1db77dc:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1db7808;
        r[5].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x1281b0, 0x1db77f4)) // CFrame::GetLWMatrix
            return;
    L1db77f4:
        f[12] = word(call, call.sp() + 0x40);
        f[13] = word(call, call.sp() + 0x44);
        f[14] = word(call, call.sp() + 0x48);
        if (call.callGuest(8, 0x1db7a80, 0x1db7808)) // DrawShadow
            return;
    L1db7808:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db7760, 0x1db7780, 0x1db7798, 0x1db77b0, 0x1db77c4, 0x1db77dc, 0x1db77f4, 0x1db7808);

    // void FadeCansel(): the opening's fade cancelled (a button skips it).
    DC_OVERLAY_ROUTINE(title, 0x1db1360, "FadeCansel__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db1374: goto L1db1374;
        case 0x1db13a0: goto L1db13a0;
        case 0x1db13b4: goto L1db13b4;
        case 0x1db13c8: goto L1db13c8;
        case 0x1db13dc: goto L1db13dc;
        case 0x1db13e8: goto L1db13e8;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x143b50, 0x1db1374)) // CSound::GetMidiState
            return;
    L1db1374:
        word(call, r[2].uw[0] + 0x5c) = 0;
        word(call, r[2].uw[0] + 0x15c) = 0;
        word(call, r[2].uw[0] + 0xec) = 0;
        word(call, r[2].uw[0] + 0x26c) = 0;
        word(call, r[2].uw[0] + 0x2ec) = 0;
        word(call, r[2].uw[0] + 0x36c) = 0;
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xf;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db13a0)) // CSound::SetVol
            return;
    L1db13a0:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xe;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db13b4)) // CSound::SetVol
            return;
    L1db13b4:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xd;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db13c8)) // CSound::SetVol
            return;
    L1db13c8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xc;
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x146960, 0x1db13dc)) // CSound::SetVol
            return;
    L1db13dc:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x145f20, 0x1db13e8)) // CSound::Step
            return;
    L1db13e8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db1360, 0x1db1374, 0x1db13a0, 0x1db13b4, 0x1db13c8, 0x1db13dc, 0x1db13e8);

    // void LoadScene(): an opening scene's data read.
    DC_OVERLAY_ROUTINE(title, 0x1daf6c0, "LoadScene__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1daf718: goto L1daf718;
        case 0x1daf754: goto L1daf754;
        case 0x1daf6fc: goto L1daf6fc;
        default: break;
        }
        call.open(0x60, saves);
        r[3].ud[0] = 0x1dd0000;
        r[3].ud[0] = 0x1dd5800;
        r[5].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[3].uw[0], &r[4]);
        r[3].ud[0] = dword(call, 0x1dd5810);
        sq(call.ram, r[5].uw[0], &r[4]);
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        r[16] = {};
        goto L1daf7b4;
    L1daf6fc:
        r[17].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[17].uw[0] + call.sp());
        r[5].ud[0] = sx(w.readBuffer);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1daf718)) // LoadFile
            return;
    L1daf718:
        r[2].ud[0] = 0x11b0;
        r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = 0x1e098d0;
        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[6].ud[0] = sx(r[17].uw[0] + call.sp());
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defe80;
        r[7].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(w.readBuffer);
        r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x44));
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1daf754)) // CCharacter::LoadPackData
            return;
    L1daf754:
        r[4].ud[0] = 0x3f800000;
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e09bc0;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e09bc8;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e09bd4;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e09bd8;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e095e0;
        r[3].ud[0] = 0x1e10000;
        r[3].ud[0] = 0x1e09be0;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1daf7b4:
        r[3].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1daf6fc))
                return;
            goto L1daf6fc;
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1daf6c0, 0x1daf718, 0x1daf754, 0x1daf6fc);

    // void LoadTexture(): the opening's textures read.
    DC_OVERLAY_ROUTINE(title, 0x1db5070, "LoadTexture__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db5088: goto L1db5088;
        case 0x1db50c8: goto L1db50c8;
        case 0x1db50e0: goto L1db50e0;
        case 0x1db50f8: goto L1db50f8;
        case 0x1db5114: goto L1db5114;
        case 0x1db5130: goto L1db5130;
        case 0x1db514c: goto L1db514c;
        case 0x1db5168: goto L1db5168;
        case 0x1db5184: goto L1db5184;
        case 0x1db51a0: goto L1db51a0;
        case 0x1db51bc: goto L1db51bc;
        case 0x1db51d8: goto L1db51d8;
        case 0x1db51f4: goto L1db51f4;
        case 0x1db5210: goto L1db5210;
        case 0x1db522c: goto L1db522c;
        case 0x1db5248: goto L1db5248;
        case 0x1db5264: goto L1db5264;
        case 0x1db5280: goto L1db5280;
        case 0x1db529c: goto L1db529c;
        case 0x1db52b8: goto L1db52b8;
        case 0x1db52d4: goto L1db52d4;
        case 0x1db52f0: goto L1db52f0;
        case 0x1db530c: goto L1db530c;
        case 0x1db5328: goto L1db5328;
        case 0x1db5344: goto L1db5344;
        case 0x1db5360: goto L1db5360;
        case 0x1db537c: goto L1db537c;
        case 0x1db5398: goto L1db5398;
        case 0x1db53b4: goto L1db53b4;
        default: break;
        }
        call.open(0x180, saves);
        r[2].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6280;
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = 0xb;
    L1db5088:
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db5088))
                return;
            goto L1db5088;
        }
        r[2].ud[0] = dword(call, r[6].uw[0]);
        dword(call, r[5].uw[0]) = r[2].ud[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x3fe0;
        if (call.callGuest(8, 0x130fc0, 0x1db50c8)) // CTextureManager::Initialize
            return;
    L1db50c8:
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1dddb20;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db50e0)) // LoadFile
            return;
    L1db50e0:
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddb40;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db50f8)) // GetPackFile
            return;
    L1db50f8:
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddb50;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5114)) // GetPackFile
            return;
    L1db5114:
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddb60;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5130)) // GetPackFile
            return;
    L1db5130:
        word(call, call.sp() + 0x58) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddb70;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db514c)) // GetPackFile
            return;
    L1db514c:
        word(call, call.sp() + 0x64) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddb80;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5168)) // GetPackFile
            return;
    L1db5168:
        word(call, call.sp() + 0x70) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddb90;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5184)) // GetPackFile
            return;
    L1db5184:
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddba0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db51a0)) // GetPackFile
            return;
    L1db51a0:
        word(call, call.sp() + 0x88) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddbb0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db51bc)) // GetPackFile
            return;
    L1db51bc:
        word(call, call.sp() + 0x94) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddbc0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db51d8)) // GetPackFile
            return;
    L1db51d8:
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddbd0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db51f4)) // GetPackFile
            return;
    L1db51f4:
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddbe0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5210)) // GetPackFile
            return;
    L1db5210:
        word(call, call.sp() + 0xb8) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddbf0;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db522c)) // GetPackFile
            return;
    L1db522c:
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc00;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5248)) // GetPackFile
            return;
    L1db5248:
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc10;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5264)) // GetPackFile
            return;
    L1db5264:
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc18;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5280)) // GetPackFile
            return;
    L1db5280:
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc28;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db529c)) // GetPackFile
            return;
    L1db529c:
        word(call, call.sp() + 0xf4) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc38;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db52b8)) // GetPackFile
            return;
    L1db52b8:
        word(call, call.sp() + 0x100) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db52d4)) // GetPackFile
            return;
    L1db52d4:
        word(call, call.sp() + 0x10c) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db52f0)) // GetPackFile
            return;
    L1db52f0:
        word(call, call.sp() + 0x118) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db530c)) // GetPackFile
            return;
    L1db530c:
        word(call, call.sp() + 0x124) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5328)) // GetPackFile
            return;
    L1db5328:
        word(call, call.sp() + 0x130) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5344)) // GetPackFile
            return;
    L1db5344:
        word(call, call.sp() + 0x13c) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddc98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5360)) // GetPackFile
            return;
    L1db5360:
        word(call, call.sp() + 0x148) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddca8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db537c)) // GetPackFile
            return;
    L1db537c:
        word(call, call.sp() + 0x154) = r[2].uw[0];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dddcb8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1db5398)) // GetPackFile
            return;
    L1db5398:
        word(call, call.sp() + 0x160) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x133f20, 0x1db53b4)) // CTextureManager::LoadTextureBlock
            return;
    L1db53b4:
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b0) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = 2;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b1) = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b4) = static_cast<uint8_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b5) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = 4;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b3) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = 3;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b2) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = 5;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b6) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = 6;
        r[1].ud[0] = 0x1e10000;
        byte(call, 0x1e095b7) = static_cast<uint8_t>(r[3].uw[0]);
        goto out;
    out:
        call.close(0x180, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db5070, 0x1db5088, 0x1db50c8, 0x1db50e0, 0x1db50f8, 0x1db5114, 0x1db5130, 0x1db514c,
                              0x1db5168, 0x1db5184, 0x1db51a0, 0x1db51bc, 0x1db51d8, 0x1db51f4, 0x1db5210, 0x1db522c,
                              0x1db5248, 0x1db5264, 0x1db5280, 0x1db529c, 0x1db52b8, 0x1db52d4, 0x1db52f0, 0x1db530c,
                              0x1db5328, 0x1db5344, 0x1db5360, 0x1db537c, 0x1db5398, 0x1db53b4);

    // void SetDanceMotion(): the opening's dance motions read and set.
    DC_OVERLAY_ROUTINE(title, 0x1db5750, "SetDanceMotion__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db5770: goto L1db5770;
        case 0x1db57a0: goto L1db57a0;
        case 0x1db5808: goto L1db5808;
        case 0x1db5838: goto L1db5838;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1dddd50;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db5770)) // LoadFile
            return;
    L1db5770:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df6900;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1dddd70;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe40;
        r[2].ud[0] = 0x1df0000;
        r[8].ud[0] = 0x1defe60;
        r[9] = {};
        if (call.callGuest(8, 0x139820, 0x1db57a0)) // CCharacter::LoadPackData
            return;
    L1db57a0:
        r[2].ud[0] = 0x42f00000;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df6bf0) = r[2].uw[0];
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df6bf8) = f[0];
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df6c04) = 0;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df6c08) = 0;
        r[1].ud[0] = 0x1dd0000;
        r[3].ud[0] = sx(word(call, 0x1dd6140));
        r[1].ud[0] = 0x1df0000;
        r[2].ud[0] = sx(word(call, 0x1df6c44));
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[3].ud[0] = sx(word(call, 0x1dd6144));
        r[1].ud[0] = 0x1df0000;
        r[2].ud[0] = sx(word(call, 0x1df6c44));
        word(call, r[2].uw[0] + 0x4) = r[3].uw[0];
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1dddd80;
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db5808)) // LoadFile
            return;
    L1db5808:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df7ab0;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1dddda0;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe40;
        r[2].ud[0] = 0x1df0000;
        r[8].ud[0] = 0x1defe60;
        r[9] = {};
        if (call.callGuest(8, 0x139820, 0x1db5838)) // CCharacter::LoadPackData
            return;
    L1db5838:
        r[3].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df7da0) = r[3].uw[0];
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df7da8) = f[0];
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df7db4) = 0;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df7db8) = 0;
        r[1].ud[0] = 0x1dd0000;
        r[4].ud[0] = sx(word(call, 0x1dd61e0));
        r[1].ud[0] = 0x1df0000;
        r[3].ud[0] = sx(word(call, 0x1df7df4));
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1dd0000;
        r[4].ud[0] = sx(word(call, 0x1dd61e4));
        r[1].ud[0] = 0x1df0000;
        r[3].ud[0] = sx(word(call, 0x1df7df4));
        word(call, r[3].uw[0] + 0x4) = r[4].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db5750, 0x1db5770, 0x1db57a0, 0x1db5808, 0x1db5838);

    // void LoadCharaData(int, int): an opening character's data read.
    DC_OVERLAY_ROUTINE(title, 0x1db8f00, "LoadCharaData__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db8f38: goto L1db8f38;
        case 0x1db8fbc: goto L1db8fbc;
        case 0x1db8fd4: goto L1db8fd4;
        case 0x1db900c: goto L1db900c;
        case 0x1db904c: goto L1db904c;
        default: break;
        }
        call.open(0xa0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[3].ud[0] = 0x1dd0000;
        r[6].ud[0] = 0x1dd6950;
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[4].ud[0] = 3;
    L1db8f38:
        lq(call.ram, r[6].uw[0], &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1db8f38))
                return;
            goto L1db8f38;
        }
        r[3].ud[0] = sx(r[20].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[19].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de1b5c;
        r[16].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db8fec;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1db8fcc;
        if (r[4].ud[0] == 0)
            goto L1db8fa0;
        goto L1db90ac;
    L1db8fa0:
        r[2].ud[0] = sx(r[20].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[5].ud[0] = sx(w.readBuffer);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x70));
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1db8fbc)) // LoadFileBG
            return;
    L1db8fbc:
        r[3].ud[0] = 1;
        word(call, r[16].uw[0]) = r[3].uw[0];
        goto L1db90ac;
    L1db8fcc:
        if (call.callGuest(8, 0x13ee30, 0x1db8fd4)) // ReadBGSync
            return;
    L1db8fd4:
        if (r[2].ud[0] != 0)
            goto L1db90ac;
        r[3].ud[0] = 2;
        word(call, r[16].uw[0]) = r[3].uw[0];
        goto L1db90ac;
    L1db8fec:
        r[2].ud[0] = 0x11b0;
        r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defee0;
        r[17].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[4] = r[17];
        if (call.callGuest(8, 0x1399d0, 0x1db900c)) // CCharacter::Initialize
            return;
    L1db900c:
        r[4].ud[0] = sx(r[21].uw[0] << 4);
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defe08;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[2].ud[0] = sx(r[20].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = 0x1df0000;
        r[2].ud[0] = 0x1defe00;
        r[7].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[4] = r[17];
        r[5].ud[0] = sx(w.readBuffer);
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x74));
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1db904c)) // CCharacter::LoadPackData
            return;
    L1db904c:
        r[4].ud[0] = 0x41200000;
        r[3].ud[0] = 0x1df0000;
        r[3].ud[0] = 0x1df01d0;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        f[0] = gpWord(call, -0x7d6c);
        r[3].ud[0] = 0x1df0000;
        r[3].ud[0] = 0x1df01d8;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = 0x1df0000;
        r[3].ud[0] = 0x1df01e4;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1df0000;
        r[3].ud[0] = 0x1df01e8;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = 0x1de0000;
        r[3].ud[0] = 0x1de1b58;
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        word(call, r[16].uw[0]) = r[4].uw[0];
    L1db90ac:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db8f00, 0x1db8f38, 0x1db8fbc, 0x1db8fd4, 0x1db900c, 0x1db904c);

    // void LoadCharaMajin(): the genie's data read.
    DC_OVERLAY_ROUTINE(title, 0x1dbfb10, "LoadCharaMajin__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbfb60: goto L1dbfb60;
        case 0x1dbfb7c: goto L1dbfb7c;
        case 0x1dbfba8: goto L1dbfba8;
        case 0x1dbfbd0: goto L1dbfbd0;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, 0x1de1c2c));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1dbfb98;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1dbfb74;
        if (r[4].ud[0] == 0)
            goto L1dbfb48;
        goto L1dbfc0c;
    L1dbfb48:
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddf910;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1dbfb60)) // LoadFileBG
            return;
    L1dbfb60:
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1c2c) = r[3].uw[0];
        goto L1dbfc0c;
    L1dbfb74:
        if (call.callGuest(8, 0x13ee30, 0x1dbfb7c)) // ReadBGSync
            return;
    L1dbfb7c:
        if (r[2].ud[0] != 0)
            goto L1dbfc0c;
        r[3].ud[0] = 2;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1c2c) = r[3].uw[0];
        goto L1dbfc0c;
    L1dbfb98:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df45a0;
        if (call.callGuest(8, 0x1399d0, 0x1dbfba8)) // CCharacter::Initialize
            return;
    L1dbfba8:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df45a0;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddf928;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbfbd0)) // CCharacter::LoadPackData
            return;
    L1dbfbd0:
        r[3].ud[0] = 0x40a00000;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df4890) = r[3].uw[0];
        r[3].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df4898) = r[3].uw[0];
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df48a4) = 0;
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1df48a8) = 0;
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1c28) = r[3].uw[0];
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1c2c) = r[3].uw[0];
    L1dbfc0c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbfb10, 0x1dbfb60, 0x1dbfb7c, 0x1dbfba8, 0x1dbfbd0);

    // void OpB_LoadDataBG(): the opening's part B background read.
    DC_OVERLAY_ROUTINE(title, 0x1db93d0, "OpB_LoadDataBG__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db93e0: goto L1db93e0;
        case 0x1db93d8: goto L1db93d8;
        case 0x1db9400: goto L1db9400;
        default: break;
        }
        call.open(0x10, saves);
    L1db93d8:
        if (call.callGuest(8, 0x13ee30, 0x1db93e0)) // ReadBGSync
            return;
    L1db93e0:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db93d8))
                return;
            goto L1db93d8;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1dde3d0;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1db9400)) // LoadFileBG
            return;
    L1db9400:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db93d0, 0x1db93e0, 0x1db93d8, 0x1db9400);

    // void OpB_LoadDataBG2(): the opening's part B second background read.
    DC_OVERLAY_ROUTINE(title, 0x1db9420, "OpB_LoadDataBG2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1db9430: goto L1db9430;
        case 0x1db9428: goto L1db9428;
        case 0x1db9450: goto L1db9450;
        default: break;
        }
        call.open(0x10, saves);
    L1db9428:
        if (call.callGuest(8, 0x13ee30, 0x1db9430)) // ReadBGSync
            return;
    L1db9430:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db9428))
                return;
            goto L1db9428;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1dde3f0;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1db9450)) // LoadFileBG
            return;
    L1db9450:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db9420, 0x1db9430, 0x1db9428, 0x1db9450);

    // void OpC_LoadDataBG(): the opening's part C background read.
    DC_OVERLAY_ROUTINE(title, 0x1dbbea0, "OpC_LoadDataBG__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbbeb0: goto L1dbbeb0;
        case 0x1dbbea8: goto L1dbbea8;
        case 0x1dbbed0: goto L1dbbed0;
        default: break;
        }
        call.open(0x10, saves);
    L1dbbea8:
        if (call.callGuest(8, 0x13ee30, 0x1dbbeb0)) // ReadBGSync
            return;
    L1dbbeb0:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbbea8))
                return;
            goto L1dbbea8;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddebd0;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1dbbed0)) // LoadFileBG
            return;
    L1dbbed0:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbbea0, 0x1dbbeb0, 0x1dbbea8, 0x1dbbed0);

    // void OpC_LoadDataBG2(): the opening's part C second background read.
    DC_OVERLAY_ROUTINE(title, 0x1dbbef0, "OpC_LoadDataBG2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbbf00: goto L1dbbf00;
        case 0x1dbbef8: goto L1dbbef8;
        case 0x1dbbf20: goto L1dbbf20;
        default: break;
        }
        call.open(0x10, saves);
    L1dbbef8:
        if (call.callGuest(8, 0x13ee30, 0x1dbbf00)) // ReadBGSync
            return;
    L1dbbf00:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbbef8))
                return;
            goto L1dbbef8;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddebf0;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1dbbf20)) // LoadFileBG
            return;
    L1dbbf20:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbbef0, 0x1dbbf00, 0x1dbbef8, 0x1dbbf20);

    // void OpC_LoadDataBG3(): the opening's part C third background read.
    DC_OVERLAY_ROUTINE(title, 0x1dbbf40, "OpC_LoadDataBG3__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbbf50: goto L1dbbf50;
        case 0x1dbbf48: goto L1dbbf48;
        case 0x1dbbf70: goto L1dbbf70;
        default: break;
        }
        call.open(0x10, saves);
    L1dbbf48:
        if (call.callGuest(8, 0x13ee30, 0x1dbbf50)) // ReadBGSync
            return;
    L1dbbf50:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbbf48))
                return;
            goto L1dbbf48;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddec10;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1dbbf70)) // LoadFileBG
            return;
    L1dbbf70:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbbf40, 0x1dbbf50, 0x1dbbf48, 0x1dbbf70);

    // void OpC_LoadDataBG4(): the opening's part C fourth background read.
    DC_OVERLAY_ROUTINE(title, 0x1dbbf90, "OpC_LoadDataBG4__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbbfa0: goto L1dbbfa0;
        case 0x1dbbf98: goto L1dbbf98;
        case 0x1dbbfc0: goto L1dbbfc0;
        default: break;
        }
        call.open(0x10, saves);
    L1dbbf98:
        if (call.callGuest(8, 0x13ee30, 0x1dbbfa0)) // ReadBGSync
            return;
    L1dbbfa0:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbbf98))
                return;
            goto L1dbbf98;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddebd0;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1dbbfc0)) // LoadFileBG
            return;
    L1dbbfc0:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbbf90, 0x1dbbfa0, 0x1dbbf98, 0x1dbbfc0);

    // void OpC_LoadDataBG5(): the opening's part C fifth background read.
    DC_OVERLAY_ROUTINE(title, 0x1dbbfe0, "OpC_LoadDataBG5__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbbff0: goto L1dbbff0;
        case 0x1dbbfe8: goto L1dbbfe8;
        case 0x1dbc010: goto L1dbc010;
        default: break;
        }
        call.open(0x10, saves);
    L1dbbfe8:
        if (call.callGuest(8, 0x13ee30, 0x1dbbff0)) // ReadBGSync
            return;
    L1dbbff0:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbbfe8))
                return;
            goto L1dbbfe8;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddec30;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1dbc010)) // LoadFileBG
            return;
    L1dbc010:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbbfe0, 0x1dbbff0, 0x1dbbfe8, 0x1dbc010);

    // void OpC_InitProcess2(): the opening's part C second process set up.
    DC_OVERLAY_ROUTINE(title, 0x1dbcdd0, "OpC_InitProcess2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dbcdec: goto L1dbcdec;
        case 0x1dbcde4: goto L1dbcde4;
        case 0x1dbce08: goto L1dbce08;
        case 0x1dbce1c: goto L1dbce1c;
        case 0x1dbce2c: goto L1dbce2c;
        case 0x1dbce3c: goto L1dbce3c;
        case 0x1dbce78: goto L1dbce78;
        case 0x1dbcea4: goto L1dbcea4;
        case 0x1dbcebc: goto L1dbcebc;
        case 0x1dbceec: goto L1dbceec;
        case 0x1dbcf0c: goto L1dbcf0c;
        case 0x1dbcf2c: goto L1dbcf2c;
        case 0x1dbcf38: goto L1dbcf38;
        case 0x1dbcf74: goto L1dbcf74;
        case 0x1dbcf9c: goto L1dbcf9c;
        case 0x1dbcfc4: goto L1dbcfc4;
        case 0x1dbcfd0: goto L1dbcfd0;
        case 0x1dbcff0: goto L1dbcff0;
        case 0x1dbd02c: goto L1dbd02c;
        case 0x1dbd054: goto L1dbd054;
        case 0x1dbd07c: goto L1dbd07c;
        case 0x1dbd088: goto L1dbd088;
        case 0x1dbd0a8: goto L1dbd0a8;
        case 0x1dbd0f4: goto L1dbd0f4;
        case 0x1dbd100: goto L1dbd100;
        case 0x1dbd120: goto L1dbd120;
        case 0x1dbd15c: goto L1dbd15c;
        case 0x1dbd184: goto L1dbd184;
        case 0x1dbd1ac: goto L1dbd1ac;
        case 0x1dbd1b8: goto L1dbd1b8;
        case 0x1dbd1d8: goto L1dbd1d8;
        case 0x1dbd218: goto L1dbd218;
        case 0x1dbd240: goto L1dbd240;
        case 0x1dbd268: goto L1dbd268;
        case 0x1dbd274: goto L1dbd274;
        case 0x1dbd294: goto L1dbd294;
        default: break;
        }
        call.open(0x2e0, saves);
    L1dbcde4:
        if (call.callGuest(8, 0x13ee30, 0x1dbcdec)) // ReadBGSync
            return;
    L1dbcdec:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbcde4))
                return;
            goto L1dbcde4;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = {};
        if (call.callGuest(8, 0x133700, 0x1dbce08)) // CTextureManager::DeleteTextureBlock
            return;
    L1dbce08:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0xe;
        if (call.callGuest(8, 0x133700, 0x1dbce1c)) // CTextureManager::DeleteTextureBlock
            return;
    L1dbce1c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x1337f0, 0x1dbce2c)) // CTextureManager::CleanUpBuffer
            return;
    L1dbce2c:
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd7cf0;
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[3].ud[0] = 0xb;
    L1dbce3c:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbce3c))
                return;
            goto L1dbce3c;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded08;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbce78)) // GetPackFile
            return;
    L1dbce78:
        r[16].ud[0] = sx(call.sp() + 0x4c);
        word(call, r[16].uw[0]) = r[2].uw[0];
        word(call, call.sp() + 0x50) = 0;
        word(call, call.sp() + 0x54) = 0;
        word(call, call.sp() + 0x58) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = {};
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x133f20, 0x1dbcea4)) // CTextureManager::LoadTextureBlock
            return;
    L1dbcea4:
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddef68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbcebc)) // GetPackFile
            return;
    L1dbcebc:
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[5].ud[0] = 0x11;
        r[17].ud[0] = sx(call.sp() + 0x44);
        word(call, r[17].uw[0]) = r[5].uw[0];
        r[18].ud[0] = sx(call.sp() + 0x48);
        word(call, r[18].uw[0]) = 0;
        word(call, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x133f20, 0x1dbceec)) // CTextureManager::LoadTextureBlock
            return;
    L1dbceec:
        r[1].ud[0] = 0x1df0000;
        word(call, 0x1defe68) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddef78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbcf0c)) // GetPackFile
            return;
    L1dbcf0c:
        r[4] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[5].ud[0] = 0x1defe60;
        r[6].ud[0] = 2;
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1dbcf2c)) // LoadMDSFile
            return;
    L1dbcf2c:
        r[5] = {};
        goto L1dbcf50;
    L1dbcf38:
        r[4].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = 0x1e30000;
        r[3].ud[0] = 0x1e2d230;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1dbcf50:
        r[3].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbcf38))
                return;
            goto L1dbcf38;
        }
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddef88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbcf74)) // GetPackFile
            return;
    L1dbcf74:
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[5].ud[0] = 4;
        word(call, r[17].uw[0]) = r[5].uw[0];
        word(call, r[18].uw[0]) = 0;
        word(call, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x133f20, 0x1dbcf9c)) // CTextureManager::LoadTextureBlock
            return;
    L1dbcf9c:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1dff680;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddef98;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbcfc4)) // CCharacter::LoadPackData
            return;
    L1dbcfc4:
        r[4].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x127d40, 0x1dbcfd0)) // CFrameAttr::CFrameAttr
            return;
    L1dbcfd0:
        byte(call, call.sp() + 0x108) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1dff73c));
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbcff0)) // CFrame::SetAttr
            return;
    L1dbcff0:
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dff970) = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dff978) = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dff984) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1dff988) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddefa8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbd02c)) // GetPackFile
            return;
    L1dbd02c:
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[5].ud[0] = 9;
        word(call, r[17].uw[0]) = r[5].uw[0];
        word(call, r[18].uw[0]) = 0;
        word(call, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x133f20, 0x1dbd054)) // CTextureManager::LoadTextureBlock
            return;
    L1dbd054:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1e04ef0;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddefb8;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbd07c)) // CCharacter::LoadPackData
            return;
    L1dbd07c:
        r[4].ud[0] = sx(call.sp() + 0x160);
        if (call.callGuest(8, 0x127d40, 0x1dbd088)) // CFrameAttr::CFrameAttr
            return;
    L1dbd088:
        byte(call, call.sp() + 0x168) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1e04fac));
        r[5].ud[0] = sx(call.sp() + 0x160);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbd0a8)) // CFrame::SetAttr
            return;
    L1dbd0a8:
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e051e0) = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e051e8) = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e051f4) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e051f8) = 0;
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1e060a0;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddefc8;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbd0f4)) // CCharacter::LoadPackData
            return;
    L1dbd0f4:
        r[4].ud[0] = sx(call.sp() + 0x1c0);
        if (call.callGuest(8, 0x127d40, 0x1dbd100)) // CFrameAttr::CFrameAttr
            return;
    L1dbd100:
        byte(call, call.sp() + 0x1c8) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1e0615c));
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbd120)) // CFrame::SetAttr
            return;
    L1dbd120:
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e06390) = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e06398) = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e063a4) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e063a8) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddefd8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbd15c)) // GetPackFile
            return;
    L1dbd15c:
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[5].ud[0] = 5;
        word(call, r[17].uw[0]) = r[5].uw[0];
        word(call, r[18].uw[0]) = 0;
        word(call, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x133f20, 0x1dbd184)) // CTextureManager::LoadTextureBlock
            return;
    L1dbd184:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1e00830;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddefe8;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbd1ac)) // CCharacter::LoadPackData
            return;
    L1dbd1ac:
        r[4].ud[0] = sx(call.sp() + 0x220);
        if (call.callGuest(8, 0x127d40, 0x1dbd1b8)) // CFrameAttr::CFrameAttr
            return;
    L1dbd1b8:
        byte(call, call.sp() + 0x228) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1e008ec));
        r[5].ud[0] = sx(call.sp() + 0x220);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbd1d8)) // CFrame::SetAttr
            return;
    L1dbd1d8:
        r[2].ud[0] = 0x43960000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e00b20) = r[2].uw[0];
        r[2].ud[0] = 0x3f000000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e00b28) = r[2].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e00b34) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e00b38) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeff8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbd218)) // GetPackFile
            return;
    L1dbd218:
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[5].ud[0] = 6;
        word(call, r[17].uw[0]) = r[5].uw[0];
        word(call, r[18].uw[0]) = 0;
        word(call, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x133f20, 0x1dbd240)) // CTextureManager::LoadTextureBlock
            return;
    L1dbd240:
        r[2].ud[0] = 0x1e00000;
        r[4].ud[0] = 0x1e019e0;
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[6].ud[0] = 0x1ddf008;
        r[2].ud[0] = 0x1df0000;
        r[7].ud[0] = 0x1defe60;
        r[8] = {};
        if (call.callGuest(8, 0x1397f0, 0x1dbd268)) // CCharacter::LoadPackData
            return;
    L1dbd268:
        r[4].ud[0] = sx(call.sp() + 0x280);
        if (call.callGuest(8, 0x127d40, 0x1dbd274)) // CFrameAttr::CFrameAttr
            return;
    L1dbd274:
        byte(call, call.sp() + 0x288) = static_cast<uint8_t>(0);
        r[1].ud[0] = 0x1e00000;
        r[4].ud[0] = sx(word(call, 0x1e01a9c));
        r[5].ud[0] = sx(call.sp() + 0x280);
        r[6].ud[0] = 1;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x128b50, 0x1dbd294)) // CFrame::SetAttr
            return;
    L1dbd294:
        r[3].ud[0] = 0x43960000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e01cd0) = r[3].uw[0];
        r[3].ud[0] = 0x3f000000;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e01cd8) = r[3].uw[0];
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e01ce4) = 0;
        r[1].ud[0] = 0x1e00000;
        word(call, 0x1e01ce8) = 0;
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b20) = 0;
        goto out;
    out:
        call.close(0x2e0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbcdd0, 0x1dbcdec, 0x1dbcde4, 0x1dbce08, 0x1dbce1c, 0x1dbce2c, 0x1dbce3c, 0x1dbce78,
                              0x1dbcea4, 0x1dbcebc, 0x1dbceec, 0x1dbcf0c, 0x1dbcf2c, 0x1dbcf38, 0x1dbcf74, 0x1dbcf9c,
                              0x1dbcfc4, 0x1dbcfd0, 0x1dbcff0, 0x1dbd02c, 0x1dbd054, 0x1dbd07c, 0x1dbd088, 0x1dbd0a8,
                              0x1dbd0f4, 0x1dbd100, 0x1dbd120, 0x1dbd15c, 0x1dbd184, 0x1dbd1ac, 0x1dbd1b8, 0x1dbd1d8,
                              0x1dbd218, 0x1dbd240, 0x1dbd268, 0x1dbd274, 0x1dbd294);

    // void OpC_InitProcess4(): the opening's part C fourth process set up.
    DC_OVERLAY_ROUTINE(title, 0x1dbda20, "OpC_InitProcess4__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbda30: goto L1dbda30;
        case 0x1dbda28: goto L1dbda28;
        case 0x1dbda4c: goto L1dbda4c;
        case 0x1dbda60: goto L1dbda60;
        case 0x1dbda74: goto L1dbda74;
        case 0x1dbda84: goto L1dbda84;
        case 0x1dbda94: goto L1dbda94;
        case 0x1dbdad0: goto L1dbdad0;
        case 0x1dbdaf4: goto L1dbdaf4;
        case 0x1dbdb1c: goto L1dbdb1c;
        case 0x1dbdb44: goto L1dbdb44;
        case 0x1dbdb6c: goto L1dbdb6c;
        case 0x1dbdb94: goto L1dbdb94;
        case 0x1dbdbbc: goto L1dbdbbc;
        case 0x1dbdbe4: goto L1dbdbe4;
        case 0x1dbdc0c: goto L1dbdc0c;
        case 0x1dbdc34: goto L1dbdc34;
        case 0x1dbdc5c: goto L1dbdc5c;
        case 0x1dbdc84: goto L1dbdc84;
        case 0x1dbdcac: goto L1dbdcac;
        case 0x1dbdcd8: goto L1dbdcd8;
        default: break;
        }
        call.open(0xd0, saves);
    L1dbda28:
        if (call.callGuest(8, 0x13ee30, 0x1dbda30)) // ReadBGSync
            return;
    L1dbda30:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dbda28))
                return;
            goto L1dbda28;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = {};
        if (call.callGuest(8, 0x133700, 0x1dbda4c)) // CTextureManager::DeleteTextureBlock
            return;
    L1dbda4c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x133700, 0x1dbda60)) // CTextureManager::DeleteTextureBlock
            return;
    L1dbda60:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0xb;
        if (call.callGuest(8, 0x133700, 0x1dbda74)) // CTextureManager::DeleteTextureBlock
            return;
    L1dbda74:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x1337f0, 0x1dbda84)) // CTextureManager::CleanUpBuffer
            return;
    L1dbda84:
        r[2].ud[0] = 0x1dd0000;
        r[5].ud[0] = 0x1dd7db0;
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[3].ud[0] = 0xb;
    L1dbda94:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x1dbda94))
                return;
            goto L1dbda94;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded08;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdad0)) // GetPackFile
            return;
    L1dbdad0:
        word(call, call.sp() + 0x1c) = r[2].uw[0];
        word(call, call.sp() + 0x20) = 0;
        word(call, call.sp() + 0x24) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded18;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdaf4)) // GetPackFile
            return;
    L1dbdaf4:
        word(call, call.sp() + 0x28) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        word(call, call.sp() + 0x2c) = r[2].uw[0];
        word(call, call.sp() + 0x30) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded28;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdb1c)) // GetPackFile
            return;
    L1dbdb1c:
        word(call, call.sp() + 0x34) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        word(call, call.sp() + 0x38) = r[2].uw[0];
        word(call, call.sp() + 0x3c) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded38;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdb44)) // GetPackFile
            return;
    L1dbdb44:
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        word(call, call.sp() + 0x44) = r[2].uw[0];
        word(call, call.sp() + 0x48) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded48;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdb6c)) // GetPackFile
            return;
    L1dbdb6c:
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        word(call, call.sp() + 0x50) = r[2].uw[0];
        word(call, call.sp() + 0x54) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded58;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdb94)) // GetPackFile
            return;
    L1dbdb94:
        word(call, call.sp() + 0x58) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        word(call, call.sp() + 0x5c) = r[2].uw[0];
        word(call, call.sp() + 0x60) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded68;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdbbc)) // GetPackFile
            return;
    L1dbdbbc:
        word(call, call.sp() + 0x64) = r[2].uw[0];
        r[2].ud[0] = 0xa;
        word(call, call.sp() + 0x68) = r[2].uw[0];
        word(call, call.sp() + 0x6c) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded78;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdbe4)) // GetPackFile
            return;
    L1dbdbe4:
        word(call, call.sp() + 0x70) = r[2].uw[0];
        r[2].ud[0] = 0xb;
        word(call, call.sp() + 0x74) = r[2].uw[0];
        word(call, call.sp() + 0x78) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded88;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdc0c)) // GetPackFile
            return;
    L1dbdc0c:
        word(call, call.sp() + 0x7c) = r[2].uw[0];
        r[2].ud[0] = 0xb;
        word(call, call.sp() + 0x80) = r[2].uw[0];
        word(call, call.sp() + 0x84) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1dded98;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdc34)) // GetPackFile
            return;
    L1dbdc34:
        word(call, call.sp() + 0x88) = r[2].uw[0];
        r[2].ud[0] = 0xb;
        word(call, call.sp() + 0x8c) = r[2].uw[0];
        word(call, call.sp() + 0x90) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddeda8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdc5c)) // GetPackFile
            return;
    L1dbdc5c:
        word(call, call.sp() + 0x94) = r[2].uw[0];
        r[2].ud[0] = 0xb;
        word(call, call.sp() + 0x98) = r[2].uw[0];
        word(call, call.sp() + 0x9c) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf0e8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdc84)) // GetPackFile
            return;
    L1dbdc84:
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = 0x11;
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        word(call, call.sp() + 0xa8) = 0;
        r[4].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf0f8;
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x1dbdcac)) // GetPackFile
            return;
    L1dbdcac:
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[2].ud[0] = 0x11;
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        word(call, call.sp() + 0xb4) = 0;
        word(call, call.sp() + 0xb8) = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x133f20, 0x1dbdcd8)) // CTextureManager::LoadTextureBlock
            return;
    L1dbdcd8:
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b20) = 0;
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dbda20, 0x1dbda30, 0x1dbda28, 0x1dbda4c, 0x1dbda60, 0x1dbda74, 0x1dbda84, 0x1dbda94,
                              0x1dbdad0, 0x1dbdaf4, 0x1dbdb1c, 0x1dbdb44, 0x1dbdb6c, 0x1dbdb94, 0x1dbdbbc, 0x1dbdbe4,
                              0x1dbdc0c, 0x1dbdc34, 0x1dbdc5c, 0x1dbdc84, 0x1dbdcac, 0x1dbdcd8);

    // void OpD_LoadDataBG(): the opening's part D background read.
    DC_OVERLAY_ROUTINE(title, 0x1dc40b0, "OpD_LoadDataBG__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dc40c0: goto L1dc40c0;
        case 0x1dc40b8: goto L1dc40b8;
        case 0x1dc40e0: goto L1dc40e0;
        default: break;
        }
        call.open(0x10, saves);
    L1dc40b8:
        if (call.callGuest(8, 0x13ee30, 0x1dc40c0)) // ReadBGSync
            return;
    L1dc40c0:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc40b8))
                return;
            goto L1dc40b8;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddfa40;
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x1dc40e0)) // LoadFileBG
            return;
    L1dc40e0:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc40b0, 0x1dc40c0, 0x1dc40b8, 0x1dc40e0);

    // void OpD_LoadDataBG2(): the opening's part D second background read.
    DC_OVERLAY_ROUTINE(title, 0x1dc4100, "OpD_LoadDataBG2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dc4110: goto L1dc4110;
        case 0x1dc4108: goto L1dc4108;
        case 0x1dc4130: goto L1dc4130;
        case 0x1dc4158: goto L1dc4158;
        default: break;
        }
        call.open(0x20, saves);
    L1dc4108:
        if (call.callGuest(8, 0x13ee30, 0x1dc4110)) // ReadBGSync
            return;
    L1dc4110:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc4108))
                return;
            goto L1dc4108;
        }
        r[5].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = 0x1ddfa60;
        r[6].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x13eab0, 0x1dc4130)) // LoadFileBG
            return;
    L1dc4130:
        r[2].ud[0] = sx(word(call, call.sp() + 0x1c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(w.readBuffer);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
        r[4] = {};
        r[6] = {};
        if (call.callGuest(8, 0x1599f0, 0x1dc4158)) // SndBgmLoadBG
            return;
    L1dc4158:
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1de0000;
        word(call, 0x1de1b1c) = r[3].uw[0];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc4100, 0x1dc4110, 0x1dc4108, 0x1dc4130, 0x1dc4158);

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
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[20] = r[4];
        r[17] = r[5];
        f[21] = f[12];
        r[16] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0x160);
        r[6].ud[0] = 0 & 0x3;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x160);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x160);
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x160);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x160) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12ef90, 0x1dae644)) // MGSetGsALPHA
            return;
    L1dae644:
        r[4].ud[0] = sx(call.sp() + 0x168);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x16c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x16c) = static_cast<uint8_t>(r[2].uw[0]);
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
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] << 3);
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] != 0)
            goto L1dae6ac;
        call.ctx->pc = 0x1dae6a8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1dae6ac:
        r[4].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[18].uw[0] - r[4].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, r[20].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[20].uw[0]) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1dae6f8)) // rand
            return;
    L1dae6f8:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] != 0)
            goto L1dae708;
        call.ctx->pc = 0x1dae704; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1dae708:
        r[2].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, r[20].uw[0] + 0x4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[20].uw[0] + 0x4) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1dae740)) // rand
            return;
    L1dae740:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] != 0)
            goto L1dae750;
        call.ctx->pc = 0x1dae74c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1dae750:
        r[2].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, r[20].uw[0] + 0x8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[20].uw[0] + 0x8) = f[0];
        r[16] = {};
        goto L1daed48;
    L1dae78c:
        r[19].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x140));
        if (sd(r[2].ud[0]) < 0)
            goto L1daed44;
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = word(call, r[2].uw[0] + 0x4);
        r[23].ud[0] = sx(call.sp() + 0xa4);
        word(call, r[23].uw[0]) = f[0];
        f[0] = word(call, r[2].uw[0] + 0x8);
        r[22].ud[0] = sx(call.sp() + 0xa8);
        word(call, r[22].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xac) = r[2].uw[0];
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
        if (r[2].ud[0] != r[3].ud[0])
            goto L1dae9e4;
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb4));
        word(call, call.sp() + 0xd4) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb8));
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc4));
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
        word(call, call.sp() + 0xec) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1dae854)) // rand
            return;
    L1dae854:
        r[3].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dae978;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1dae904;
        if (r[3].ud[0] == 0)
            goto L1dae890;
        goto L1dae9e4;
    L1dae890:
        word(call, call.sp() + 0xf0) = 0;
        word(call, call.sp() + 0xf4) = 0;
        r[2].ud[0] = 0x40;
        word(call, call.sp() + 0xf8) = r[2].uw[0];
        word(call, call.sp() + 0xfc) = r[2].uw[0];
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
        f[12] = word(call, r[2].uw[0] + 0x190);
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
    L1dae904:
        word(call, call.sp() + 0x100) = 0;
        word(call, call.sp() + 0x104) = 0;
        r[2].ud[0] = 0x40;
        word(call, call.sp() + 0x108) = r[2].uw[0];
        word(call, call.sp() + 0x10c) = r[2].uw[0];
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
        f[12] = word(call, r[2].uw[0] + 0x190);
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
    L1dae978:
        word(call, call.sp() + 0x110) = 0;
        word(call, call.sp() + 0x114) = 0;
        r[2].ud[0] = 0x40;
        word(call, call.sp() + 0x118) = r[2].uw[0];
        word(call, call.sp() + 0x11c) = r[2].uw[0];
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
        f[12] = word(call, r[2].uw[0] + 0x190);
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
    L1dae9e4:
        if (call.callGuest(8, 0x1046f8, 0x1dae9ec)) // rand
            return;
    L1dae9ec:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] != 0)
            goto L1dae9fc;
        call.ctx->pc = 0x1dae9f8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1dae9fc:
        r[2].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xa0) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1daea34)) // rand
            return;
    L1daea34:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] != 0)
            goto L1daea44;
        call.ctx->pc = 0x1daea40; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1daea44:
        r[2].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, r[23].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[23].uw[0]) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1daea7c)) // rand
            return;
    L1daea7c:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        if (r[17].ud[0] != 0)
            goto L1daea8c;
        call.ctx->pc = 0x1daea88; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L1daea8c:
        r[2].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[18].uw[0] - r[2].uw[0]);
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = word(call, r[22].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[22].uw[0]) = f[0];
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
        if (r[2].ud[0] != r[3].ud[0])
            goto L1daed44;
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        word(call, call.sp() + 0xd0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb4));
        word(call, call.sp() + 0xd4) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb8));
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc4));
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
        word(call, call.sp() + 0xec) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1daeb30)) // rand
            return;
    L1daeb30:
        r[3].ud[0] = r[2].ud[0] & 0x3;
        if (sd(r[2].ud[0]) >= 0)
            goto L1daeb48;
        if (r[3].ud[0] == 0)
            goto L1daeb48;
        r[3].ud[0] = sx(r[3].uw[0] - 0x4);
    L1daeb48:
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1daecd8;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1daec64;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L1daebf0;
        if (r[3].ud[0] == 0)
            goto L1daeb7c;
        goto L1daed44;
    L1daeb7c:
        word(call, call.sp() + 0x120) = 0;
        word(call, call.sp() + 0x124) = 0;
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0x128) = r[2].uw[0];
        word(call, call.sp() + 0x12c) = r[2].uw[0];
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
        f[12] = word(call, r[2].uw[0] + 0x190);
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
    L1daebf0:
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0x130) = r[2].uw[0];
        word(call, call.sp() + 0x134) = 0;
        word(call, call.sp() + 0x138) = r[2].uw[0];
        word(call, call.sp() + 0x13c) = r[2].uw[0];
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
        f[12] = word(call, r[2].uw[0] + 0x190);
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
    L1daec64:
        word(call, call.sp() + 0x140) = 0;
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0x144) = r[2].uw[0];
        word(call, call.sp() + 0x148) = r[2].uw[0];
        word(call, call.sp() + 0x14c) = r[2].uw[0];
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
        f[12] = word(call, r[2].uw[0] + 0x190);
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
    L1daecd8:
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0x150) = r[2].uw[0];
        word(call, call.sp() + 0x154) = r[2].uw[0];
        word(call, call.sp() + 0x158) = r[2].uw[0];
        word(call, call.sp() + 0x15c) = r[2].uw[0];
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
        f[12] = word(call, r[2].uw[0] + 0x190);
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
    L1daed44:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1daed48:
        r[2].ud[0] = sd(r[16].ud[0]) < 19 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dae78c))
                return;
            goto L1dae78c;
        }
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x1daed60)) // MGSetGsALPHA
            return;
    L1daed60:
        r[4] = {};
        if (call.callGuest(8, 0x12eec0, 0x1daed6c)) // MGSetGsZBUF
            return;
    L1daed6c:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x170, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dae590, 0x1dae644, 0x1dae670, 0x1dae680, 0x1dae688, 0x1dae6f8, 0x1dae740, 0x1dae800,
                              0x1dae854, 0x1dae8c0, 0x1dae8d4, 0x1dae8fc, 0x1dae934, 0x1dae948, 0x1dae970, 0x1dae9a8,
                              0x1dae9bc, 0x1dae9e4, 0x1dae9ec, 0x1daea34, 0x1daea7c, 0x1daeadc, 0x1daeb30, 0x1daebac,
                              0x1daebc0, 0x1daebe8, 0x1daec20, 0x1daec34, 0x1daec5c, 0x1daec94, 0x1daeca8, 0x1daecd0,
                              0x1daed08, 0x1daed1c, 0x1daed44, 0x1dae78c, 0x1daed60, 0x1daed6c);

    // void CSeireiKing::Draw2(CCamera *, float *, float *): the spirit king's light drawn.
    DC_OVERLAY_ROUTINE(title, 0x1daedb0, "Draw2__11CSeireiKingFP7CCameraPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1daedf8: goto L1daedf8;
        case 0x1daee40: goto L1daee40;
        case 0x1daeee0: goto L1daeee0;
        case 0x1daef0c: goto L1daef0c;
        case 0x1daef4c: goto L1daef4c;
        case 0x1daef9c: goto L1daef9c;
        case 0x1daf050: goto L1daf050;
        case 0x1daf0a0: goto L1daf0a0;
        case 0x1daf0b0: goto L1daf0b0;
        case 0x1daf0d8: goto L1daf0d8;
        case 0x1daf0e4: goto L1daf0e4;
        case 0x1daf0f0: goto L1daf0f0;
        default: break;
        }
        call.open(0x140, saves);
        r[21] = r[4];
        r[18] = r[6];
        r[17] = r[7];
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x124670, 0x1daedf8)) // CCamera::GetPos
            return;
    L1daedf8:
        f[1] = word(call, call.sp() + 0xa0);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xa0) = f[0];
        f[1] = word(call, r[17].uw[0] + 0x4);
        r[16].ud[0] = sx(call.sp() + 0xa4);
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, r[17].uw[0] + 0x8);
        r[17].ud[0] = sx(call.sp() + 0xa8);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1daee40)) // sceVu0Normalize
            return;
    L1daee40:
        r[2].ud[0] = 0x41c80000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0]) = f[0];
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0x130);
        r[6].ud[0] = 0 & 0x3;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x130);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x130);
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x130);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12ef90, 0x1daeee0)) // MGSetGsALPHA
            return;
    L1daeee0:
        r[4].ud[0] = sx(call.sp() + 0x138);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x13c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x13c) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1daef0c)) // MGSetGsZBUF
            return;
    L1daef0c:
        f[1] = word(call, r[21].uw[0] + 0x1dc);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1daf0d8;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[21].uw[0] + 0x1dc) = f[0];
        r[4].ud[0] = sx(r[21].uw[0] + 0x130);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x1daef4c)) // sceVu0CopyVector
            return;
    L1daef4c:
        f[0] = word(call, r[21].uw[0] + 0x130);
        word(call, call.sp() + 0xb0) = f[0];
        f[0] = word(call, r[21].uw[0] + 0x134);
        r[18].ud[0] = sx(call.sp() + 0xb4);
        word(call, r[18].uw[0]) = f[0];
        f[0] = word(call, r[21].uw[0] + 0x138);
        r[19].ud[0] = sx(call.sp() + 0xb8);
        word(call, r[19].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[2].ud[0] = 0x40a00000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x40200000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1daef9c)) // MGRotTransPers3DSprite
            return;
    L1daef9c:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1daf0d8;
        r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
        word(call, call.sp() + 0x100) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc4));
        word(call, call.sp() + 0x104) = r[2].uw[0];
        r[22].ud[0] = sx(call.sp() + 0xc8);
        r[2].ud[0] = sx(word(call, r[22].uw[0]));
        r[20].ud[0] = sx(call.sp() + 0x108);
        word(call, r[20].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
        word(call, call.sp() + 0x10c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        word(call, call.sp() + 0x110) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd4));
        word(call, call.sp() + 0x114) = r[2].uw[0];
        r[30].ud[0] = sx(call.sp() + 0xd8);
        r[2].ud[0] = sx(word(call, r[30].uw[0]));
        r[23].ud[0] = sx(call.sp() + 0x118);
        word(call, r[23].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
        word(call, call.sp() + 0x11c) = r[2].uw[0];
        f[1] = word(call, call.sp() + 0xb0);
        f[0] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xb0) = f[0];
        f[1] = word(call, r[18].uw[0]);
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[18].uw[0]) = f[0];
        f[1] = word(call, r[19].uw[0]);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[19].uw[0]) = f[0];
        r[2].ud[0] = 0x40a00000;
        f[12] = r[2].uw[0];
        r[2].ud[0] = 0x40200000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1daf050)) // MGRotTransPers3DSprite
            return;
    L1daf050:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1daf070;
        r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
        word(call, r[30].uw[0]) = r[2].uw[0];
        word(call, r[23].uw[0]) = r[2].uw[0];
        word(call, r[22].uw[0]) = r[2].uw[0];
        word(call, r[20].uw[0]) = r[2].uw[0];
    L1daf070:
        word(call, call.sp() + 0x120) = 0;
        word(call, call.sp() + 0x124) = 0;
        r[2].ud[0] = 0x40;
        word(call, call.sp() + 0x128) = r[2].uw[0];
        word(call, call.sp() + 0x12c) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddbf68;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1daf0a0)) // CTextureManager::GetTexture
            return;
    L1daf0a0:
        r[16] = r[2];
        f[12] = word(call, r[21].uw[0] + 0x1dc);
        if (call.callGuest(8, 0x111140, 0x1daf0b0)) // fptoui
            return;
    L1daf0b0:
        r[4].ud[0] = 0;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = sx(call.sp() + 0xc0);
        r[8].ud[0] = sx(call.sp() + 0x100);
        r[9].ud[0] = sx(call.sp() + 0x110);
        r[10].ud[0] = sx(call.sp() + 0xd0);
        r[11] = r[2];
        if (call.callGuest(8, 0x15d470, 0x1daf0d8)) // set3DSprite
            return;
    L1daf0d8:
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x1daf0e4)) // MGSetGsALPHA
            return;
    L1daf0e4:
        r[4] = {};
        if (call.callGuest(8, 0x12eec0, 0x1daf0f0)) // MGSetGsZBUF
            return;
    L1daf0f0:
        goto out;
    out:
        call.close(0x140, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1daedb0, 0x1daedf8, 0x1daee40, 0x1daeee0, 0x1daef0c, 0x1daef4c, 0x1daef9c, 0x1daf050,
                              0x1daf0a0, 0x1daf0b0, 0x1daf0d8, 0x1daf0e4, 0x1daf0f0);

    // void CMajinBeem::Draw2(CCamera *, float *, float *): the genie's beam drawn.
    DC_OVERLAY_ROUTINE(title, 0x1dadfa0, "Draw2__10CMajinBeemFP7CCameraPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dadfe8: goto L1dadfe8;
        case 0x1dae030: goto L1dae030;
        case 0x1dae0d0: goto L1dae0d0;
        case 0x1dae0fc: goto L1dae0fc;
        case 0x1dae154: goto L1dae154;
        case 0x1dae1a8: goto L1dae1a8;
        case 0x1dae260: goto L1dae260;
        case 0x1dae2b0: goto L1dae2b0;
        case 0x1dae2c0: goto L1dae2c0;
        case 0x1dae2e8: goto L1dae2e8;
        case 0x1dae2f4: goto L1dae2f4;
        case 0x1dae300: goto L1dae300;
        default: break;
        }
        call.open(0x140, saves);
        r[21] = r[4];
        r[18] = r[6];
        r[17] = r[7];
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x124670, 0x1dadfe8)) // CCamera::GetPos
            return;
    L1dadfe8:
        f[1] = word(call, call.sp() + 0xa0);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xa0) = f[0];
        f[1] = word(call, r[17].uw[0] + 0x4);
        r[16].ud[0] = sx(call.sp() + 0xa4);
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, r[17].uw[0] + 0x8);
        r[17].ud[0] = sx(call.sp() + 0xa8);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dae030)) // sceVu0Normalize
            return;
    L1dae030:
        r[2].ud[0] = 0x41700000;
        f[1] = r[2].uw[0];
        f[0] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xa0) = f[0];
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[16].uw[0]) = f[0];
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0x130);
        r[6].ud[0] = 0 & 0x3;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x130);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x130);
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x130);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x130) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12ef90, 0x1dae0d0)) // MGSetGsALPHA
            return;
    L1dae0d0:
        r[4].ud[0] = sx(call.sp() + 0x138);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x13c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x13c) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1dae0fc)) // MGSetGsZBUF
            return;
    L1dae0fc:
        f[1] = word(call, r[21].uw[0] + 0x6a0);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dae2e8;
        }
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[21].uw[0] + 0x6a0) = f[0];
        f[1] = word(call, r[21].uw[0] + 0x5b0);
        r[2].ud[0] = 0x3e800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[21].uw[0] + 0x5b0) = f[0];
        r[4].ud[0] = sx(r[21].uw[0] + 0x3b0);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x1dae154)) // sceVu0CopyVector
            return;
    L1dae154:
        f[0] = word(call, r[21].uw[0] + 0x3b0);
        word(call, call.sp() + 0xb0) = f[0];
        f[0] = word(call, r[21].uw[0] + 0x3b4);
        r[18].ud[0] = sx(call.sp() + 0xb4);
        word(call, r[18].uw[0]) = f[0];
        f[0] = word(call, r[21].uw[0] + 0x3b8);
        r[19].ud[0] = sx(call.sp() + 0xb8);
        word(call, r[19].uw[0]) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        f[12] = word(call, r[21].uw[0] + 0x5b0);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fdiv(call.ctx, f[12], f[0]);
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1dae1a8)) // MGRotTransPers3DSprite
            return;
    L1dae1a8:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1dae2e8;
        r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
        word(call, call.sp() + 0x100) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc4));
        word(call, call.sp() + 0x104) = r[2].uw[0];
        r[22].ud[0] = sx(call.sp() + 0xc8);
        r[2].ud[0] = sx(word(call, r[22].uw[0]));
        r[20].ud[0] = sx(call.sp() + 0x108);
        word(call, r[20].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
        word(call, call.sp() + 0x10c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
        word(call, call.sp() + 0x110) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xd4));
        word(call, call.sp() + 0x114) = r[2].uw[0];
        r[30].ud[0] = sx(call.sp() + 0xd8);
        r[2].ud[0] = sx(word(call, r[30].uw[0]));
        r[23].ud[0] = sx(call.sp() + 0x118);
        word(call, r[23].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
        word(call, call.sp() + 0x11c) = r[2].uw[0];
        f[1] = word(call, call.sp() + 0xb0);
        f[0] = word(call, call.sp() + 0xa0);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xb0) = f[0];
        f[1] = word(call, r[18].uw[0]);
        f[0] = word(call, r[16].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[18].uw[0]) = f[0];
        f[1] = word(call, r[19].uw[0]);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[19].uw[0]) = f[0];
        f[12] = word(call, r[21].uw[0] + 0x5b0);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fdiv(call.ctx, f[12], f[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1dae260)) // MGRotTransPers3DSprite
            return;
    L1dae260:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1dae280;
        r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
        word(call, r[30].uw[0]) = r[2].uw[0];
        word(call, r[23].uw[0]) = r[2].uw[0];
        word(call, r[22].uw[0]) = r[2].uw[0];
        word(call, r[20].uw[0]) = r[2].uw[0];
    L1dae280:
        word(call, call.sp() + 0x120) = 0;
        word(call, call.sp() + 0x124) = 0;
        r[2].ud[0] = 0x80;
        word(call, call.sp() + 0x128) = r[2].uw[0];
        word(call, call.sp() + 0x12c) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddbf60;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dae2b0)) // CTextureManager::GetTexture
            return;
    L1dae2b0:
        r[16] = r[2];
        f[12] = word(call, r[21].uw[0] + 0x6a0);
        if (call.callGuest(8, 0x111140, 0x1dae2c0)) // fptoui
            return;
    L1dae2c0:
        r[4].ud[0] = 0;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x120);
        r[7].ud[0] = sx(call.sp() + 0xc0);
        r[8].ud[0] = sx(call.sp() + 0x100);
        r[9].ud[0] = sx(call.sp() + 0x110);
        r[10].ud[0] = sx(call.sp() + 0xd0);
        r[11] = r[2];
        if (call.callGuest(8, 0x15d470, 0x1dae2e8)) // set3DSprite
            return;
    L1dae2e8:
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x1dae2f4)) // MGSetGsALPHA
            return;
    L1dae2f4:
        r[4] = {};
        if (call.callGuest(8, 0x12eec0, 0x1dae300)) // MGSetGsZBUF
            return;
    L1dae300:
        goto out;
    out:
        call.close(0x140, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dadfa0, 0x1dadfe8, 0x1dae030, 0x1dae0d0, 0x1dae0fc, 0x1dae154, 0x1dae1a8, 0x1dae260,
                              0x1dae2b0, 0x1dae2c0, 0x1dae2e8, 0x1dae2f4, 0x1dae300);
}
