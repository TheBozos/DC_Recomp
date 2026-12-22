// The title overlay's wait for a key (WaitKeyProcess: while the title waits (0x1DE1B24), the first frame keeps the
// scene's start alpha; then START or the cross opens the menu (CMenu at 0x1E0CDF0: 5 brightens it and starts it,
// 3 ends the wait, anything else dims it)) and the spirit king's effect (EffectSeireiKing: the scene's spirit king
// placed at its model's position, stepped every other frame, drawn), and the demo's pause (PauseProcess). Their frame
// counters, the pause's state and the first-call bytes (function statics) left guest RAM for the native world
// (world.h: titleWait..., seireiKing..., titlePause...).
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
        constexpr uint32_t kMenu = 0x1e0cdf0,
                           kPad = 0x1cbc540, kKing = 0x1e2e490, kScenes = 0x1e09bc0, kSceneModels = 0x1e0998c;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void WaitKeyProcess(): see above. The scene (gp - 0x67FC, 0x11B0 bytes each from 0x1E09BC0) gives the alpha
    // (gp - 0x67E0); nothing while opPause is set; the pad at 0x1CBC540 (0x12B870: 0x20 START, 0x40 the cross);
    // the subtitle window's state (0x14E080), its start (0x14E170), its two text speeds (opMes1's textSpeed, textSpeedNormal).
    DC_OVERLAY_ROUTINE(title, 0x1daff10, "WaitKeyProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1daffac: goto start;
        case 0x1daffc8: goto cross;
        case 0x1daffe0: goto state;
        case 0x1db0010: goto out;
        case 0x1db0028: goto state2;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleWaitStarted)));
        if (r[3].ud[0] == 0)
        {
            w.titleWait = 0;
            r[3].ud[0] = 1;
            w.titleWaitStarted = 1;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleWait2Started)));
        if (r[3].ud[0] == 0)
        {
            w.titleWait2 = 0;
            r[3].ud[0] = 1;
            w.titleWait2Started = 1;
        }
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).waiting);
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(w.titleWait);
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().opDancerScene);
                r[3].ud[0] = 0x11b0;
                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                r[3].ud[0] = 0x1e10000;
                r[3].ud[0] = sx(kScenes);
                f[0] = word(call, r[3].uw[0] + r[4].uw[0]);
                w.opMotionEnd = f[0];
                r[3].ud[0] = 1;
                w.titleWait = 1;
            }
            r[3].ud[0] = sx(world().opPause);
            if (r[3].ud[0] != 0)
                goto out;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x1daffac))
                return;
        start:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = sx(kPad);
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x1daffc8))
                    return;
            cross:
                if (r[2].ud[0] == 0)
                    goto out;
            }
            r[2].ud[0] = 0x1e10000;
            r[4].ud[0] = sx(kMenu);
            if (call.callGuest(8, 0x14e080, 0x1daffe0))
                return;
        state:
            r[3].ud[0] = 5;
            if (r[2].ud[0] == 5)
            {
                r[2].ud[0] = 0x3f800000;
                r[1].ud[0] = 0x1e10000;
                opMes1(call.ram).textSpeed = 0x3f800000;
                opMes1(call.ram).textSpeedNormal = 0x3f800000;
                r[2].ud[0] = 0x1e10000;
                r[4].ud[0] = sx(kMenu);
                if (call.callGuest(8, 0x14e170, 0x1db0010))
                    return;
                goto out;
            }
            r[2].ud[0] = 0x1e10000;
            r[4].ud[0] = sx(kMenu);
            if (call.callGuest(8, 0x14e080, 0x1db0028))
                return;
        state2:
            r[3].ud[0] = 3;
            if (r[2].ud[0] == 3)
            {
                r[1].ud[0] = 0x1de0000;
                opScript(call.ram).waiting = 0;
                w.titleWait = 0;
                goto out;
            }
            r[1].ud[0] = 0x1e10000;
            opMes1(call.ram).textSpeed = 0;
            opMes1(call.ram).textSpeedNormal = 0;
            goto out;
        }
        w.titleWait = 0;
        w.titleWait2 = 0;
        r[3].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1e10000;
        opMes1(call.ram).textSpeed = 0x3f800000;
        opMes1(call.ram).textSpeedNormal = 0x3f800000;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1daff10, 0x1daffac, 0x1daffc8, 0x1daffe0, 0x1db0010, 0x1db0028);

    // void EffectSeireiKing(float alpha): the scene's model (its name at 0x1E0998C + 0x11B0 * scene) looked up
    // (0x128700 with 0x1DDFE18), its position into sp + 0x20 (0x1281B0) and copied to sp + 0x60; the texture block
    // 0..4 set (0x133070); unless paused (opPause), CSeireiKing::Step at 0x1E2E490 every other frame; then its
    // Draw(sp + 0x60, alpha, 2). f20 the alpha (at sp + 0).
    DC_OVERLAY_ROUTINE(title, 0x1dc6c70, "EffectSeireiKing__Ff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1dc6cac: goto found;
        case 0x1dc6cc4: goto placed;
        case 0x1dc6cdc: goto block;
        case 0x1dc6d54: goto draw;
        case 0x1dc6d70: goto out;
        default: break;
        }
        call.open(0x70, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        r[3].ud[0] = sx(world().opDancerScene);
        r[2].ud[0] = 0x11b0;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x1e10000;
        r[2].ud[0] = sx(kSceneModels);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + r[3].uw[0]));
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = sx(0x1ddfe18);
        if (call.callGuest(8, 0x128700, 0x1dc6cac))
            return;
    found:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto out;
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1281b0, 0x1dc6cc4))
            return;
    placed:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5].ud[0] = 0;
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x133070, 0x1dc6cdc))
            return;
    block:
        for (uint32_t i = 0; i < 3; ++i)
        {
            f[0] = word(call, call.sp() + 0x50 + 4 * i);
            word(call, call.sp() + 0x60 + 4 * i) = f[0];
        }
        r[2].ud[0] = sx(world().opPause);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.seireiKingStarted)));
            if (r[2].ud[0] == 0)
            {
                w.seireiKingFrames = 0;
                r[2].ud[0] = 1;
                w.seireiKingStarted = 1;
            }
            w.seireiKingFrames = w.seireiKingFrames + 1;
            r[2].ud[0] = sx(w.seireiKingFrames);
            r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
                w.seireiKingFrames = 0;
            r[2].ud[0] = sx(w.seireiKingFrames);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1e30000;
                r[4].ud[0] = sx(kKing);
                if (call.callGuest(8, 0x1daf130, 0x1dc6d54)) // CSeireiKing::Step
                    return;
            draw:
            }
        }
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = sx(kKing);
        r[5].ud[0] = sx(call.sp() + 0x60);
        f[12] = f[20];
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x1dae590, 0x1dc6d70)) // CSeireiKing::Draw
            return;
    out:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc6c70, 0x1dc6cac, 0x1dc6cc4, 0x1dc6cdc, 0x1dc6d54, 0x1dc6d70);
    // void PauseProcess(): the title demo's pause, while no fade runs (CDispFade at 0x1E0E5B0 at rate 0) and the
    // demo is not ending (world.h: opEnding). A frame after a resume (the state set) the pause ends (it and opPause
    // cleared). Else not paused: START pauses (the four channels 12 to 15 of the sound (0x146960 on gp - 0x72C4) to
    // volume 0 with 0x146910 (0, and 1 when 0x1DE1B18 is set) first), opPause set, the scene's alpha (gp -
    // 0x67FC, 0x11B0 bytes each from 0x1E09BC0) kept in opMotionEnd. Paused: START resumes (the channels back to
    // 0x100, 0x1455A0 with 1 when 0x1DE1B18 is set and 0 unless opBgmStop is -1); the cross ends the demo (the
    // background reads waited out, opEnding set, a fade out over one second).
    DC_OVERLAY_ROUTINE(title, 0x1dafc50, "PauseProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kFade = 0x1e0e5b0;
        const uint32_t sound = call.gpRelative(-0x72c4);
        // 0x146960(sound, channel, volume): the four channels 15 to 12, from step `from` (0 to 3).
        const auto channels = [&](uint32_t volume, uint32_t step, const uint32_t (&sites)[4]) {
            for (; step < 4; ++step)
            {
                r[4].ud[0] = sx(sound);
                r[5].ud[0] = 0xf - step;
                if (volume == 0)
                    r[6] = {};
                else
                    r[6].ud[0] = volume;
                if (call.callGuest(8, 0x146960, sites[step]))
                    return true;
            }
            return false;
        };
        static constexpr uint32_t kMuted[4] = {0x1dafd28, 0x1dafd3c, 0x1dafd50, 0x1dafd64};
        static constexpr uint32_t kRestored[4] = {0x1dafddc, 0x1dafdf0, 0x1dafe04, 0x1dafe18};
        switch (call.from)
        {
        case 0x1dafc80: goto rate;
        case 0x1dafc8c: goto widened;
        case 0x1dafc9c: goto compared;
        case 0x1dafcdc: goto start;
        case 0x1dafcf4: goto stopped;
        case 0x1dafd14: goto stopped2;
        case 0x1dafd28: if (channels(0, 1, kMuted)) return; goto muted;
        case 0x1dafd3c: if (channels(0, 2, kMuted)) return; goto muted;
        case 0x1dafd50: if (channels(0, 3, kMuted)) return; goto muted;
        case 0x1dafd64: goto muted;
        case 0x1dafdb8: goto resume;
        case 0x1dafddc: if (channels(0x100, 1, kRestored)) return; goto restored;
        case 0x1dafdf0: if (channels(0x100, 2, kRestored)) return; goto restored;
        case 0x1dafe04: if (channels(0x100, 3, kRestored)) return; goto restored;
        case 0x1dafe18: goto restored;
        case 0x1dafe38: goto restarted;
        case 0x1dafe58: case 0x1dafeb0: goto out;
        case 0x1dafe74: goto cross;
        case 0x1dafe7c: goto sync;
        case 0x1dafe84: goto synced;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titlePauseStarted)));
        if (r[2].ud[0] == 0)
        {
            w.titlePause = 0;
            r[2].ud[0] = 1;
            w.titlePauseStarted = 1;
        }
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kFade);
        if (call.callGuest(8, 0x1dad240, 0x1dafc80)) // CDispFade::GetRate
            return;
    rate:
        f[12] = f[0];
        if (call.callGuest(8, 0x111240, 0x1dafc8c)) // fptodp
            return;
    widened:
        r[4] = {};
        r[5] = r[2];
        if (call.callGuest(8, 0x1000f0, 0x1dafc9c)) // the double compare (the rate against 0)
            return;
    compared:
        if (r[2].ud[0] != 0)
            goto out;
        r[3].ud[0] = sx(w.titlePause);
        if (r[3].ud[0] != 0)
        {
            w.titlePause = 0;
            world().opPause = 0;
            goto out;
        }
        r[3].ud[0] = w.opEnding;
        if (r[3].ud[0] != 0)
            goto out;
        r[4].ud[0] = sx(world().opPause);
        if (r[4].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = 0x800;
            if (call.callGuest(8, 0x12b870, 0x1dafcdc)) // CGamePad::Down
                return;
        start:
            if (r[2].ud[0] == 0)
                goto out;
            r[4].ud[0] = sx(sound);
            r[5] = {};
            if (call.callGuest(8, 0x146910, 0x1dafcf4))
                return;
        stopped:
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(opScript(call.ram).act);
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(sound);
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x146910, 0x1dafd14))
                    return;
            }
        stopped2:
            if (channels(0, 0, kMuted))
                return;
        muted:
            r[3].ud[0] = 1;
            world().opPause = 1;
            w.titlePause = 0;
            r[4].ud[0] = sx(world().opDancerScene);
            r[3].ud[0] = 0x11b0;
            r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
            r[3].ud[0] = 0x1e10000;
            r[3].ud[0] = sx(kScenes);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            f[0] = word(call, r[3].uw[0]);
            w.opMotionEnd = f[0];
            goto out;
        }
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto out;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1dafdb8)) // CGamePad::Down
            return;
    resume:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x1dafe74)) // CGamePad::Down
                return;
            goto cross;
        }
        r[2].ud[0] = 1;
        w.titlePause = 1;
        if (channels(0x100, 0, kRestored))
            return;
    restored:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).act);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(sound);
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x1455a0, 0x1dafe38))
                return;
        }
    restarted:
        r[4].ud[0] = sx(world().opBgmStop);
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[3].ud[0])
            goto out;
        r[4].ud[0] = sx(sound);
        r[5] = {};
        if (call.callGuest(8, 0x1455a0, 0x1dafe58))
            return;
        goto out;
    cross:
        if (r[2].ud[0] == 0)
            goto out;
        for (;;)
        {
        sync:
            if (call.callGuest(8, 0x13ee30, 0x1dafe84)) // ReadBGSync
                return;
        synced:
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1dafe7c))
                return;
        }
        r[2].ud[0] = 1;
        w.opEnding = 1;
        r[2].ud[0] = 0x3f800000;
        f[12] = 0x3f800000; // 1
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = sx(kFade);
        r[5] = {};
        if (call.callGuest(8, 0x1dad1e0, 0x1dafeb0)) // CDispFade::FadeOutStart
            return;
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dafc50, 0x1dafc80, 0x1dafc8c, 0x1dafc9c, 0x1dafcdc, 0x1dafcf4, 0x1dafd14, 0x1dafd28,
                       0x1dafd3c, 0x1dafd50, 0x1dafd64, 0x1dafdb8, 0x1dafddc, 0x1dafdf0, 0x1dafe04, 0x1dafe18,
                       0x1dafe38, 0x1dafe58, 0x1dafe74, 0x1dafe7c, 0x1dafe84, 0x1dafeb0);

    // SoundStop(): it calls SndStopAllSe, CSound::Stop, CSound::StopVoice.
    DC_OVERLAY_ROUTINE(title, 0x1dafed0, "SoundStop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dafee0: goto L1dafee0;
        case 0x1dafef0: goto L1dafef0;
        case 0x1daff00: goto L1daff00;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x15a450, 0x1dafee0)) // SndStopAllSe
            return;
    L1dafee0:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        if (call.callGuest(8, 0x146910, 0x1dafef0)) // CSound::Stop
            return;
    L1dafef0:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        if (call.callGuest(8, 0x143bf0, 0x1daff00)) // CSound::StopVoice
            return;
    L1daff00:
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dafed0, 0x1dafee0, 0x1dafef0, 0x1daff00);
}
