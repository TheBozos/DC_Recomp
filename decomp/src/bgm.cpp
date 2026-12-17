// The background music: which tune is loaded (and from which pack file), whether it plays, its volume and its fade.
// That state left guest RAM for the native world (world.h: bgm...), so every routine that reads or writes it is here,
// written register by register (the sound code's callers read what they leave) and resumable at each of its calls.
// The sound itself (CSound at gp - 0x72C4: SQ_Play, Stop, SetVol...) stays the original's.
#include "dc/decomp/ps2float.h"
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
        constexpr int16_t kSound = -0x72c4;     // gp: the CSound
        constexpr int16_t kFadeEnd = -0x7f58;   // gp (.sdata 1e-4): a fade step below this is none
        constexpr uint32_t kSetBGMFile = 0x159810, kGetBGMFile = 0x159790, kBgmStop = 0x159ba0;
        constexpr uint32_t kGetBgmVol = 0x159de0, kGetDefaultBgmVol = 0x159df0, kSetBgmVol = 0x159d20;
        constexpr uint32_t kPrintf = 0x104698;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        uint64_t sound(const Call &call) { return sx(call.gpRelative(kSound)); }

        // The FPU's: an int word to a float (cvt.s.w), a division that notes a zero divisor (as bozo::fdiv).
        uint32_t fromInt(uint32_t i) { return bozo::ps2f::fromInt(i); }
        uint32_t fdiv(const Call &call, uint32_t a, uint32_t b)
        {
            if (bozo::ps2f::isZero(b))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            return ps2::bits(ps2::div(ps2::value(a), ps2::value(b)));
        }
        uint32_t fsub(uint32_t a, uint32_t b) { return ps2::bits(ps2::sub(ps2::value(a), ps2::value(b))); }
        uint32_t fadd(uint32_t a, uint32_t b) { return ps2::bits(ps2::add(ps2::value(a), ps2::value(b))); }
    }

    // void SetBGMFile(int no, unsigned *data, char *name): the playing tune stopped, the pack's sequence handed to
    // the sound (LoadSoundFileFromPack), the tune noted (not playing); then its info file (the name up to its '.',
    // + 0x299F80's extension) looked up in the pack and, when there, its reverb set. s2 no, s0 data, s1 name; a0 the
    // name's copy at sp + 0x40.
    DC_ROUTINE(0x159810, "SetBGMFile__FiPUiPc", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x159838: goto stopped;
        case 0x15984c: goto handed;
        case 0x159860: goto copy;
        case 0x1598a4: goto named;
        case 0x1598b8: goto found;
        case 0x1598d4: goto info;
        case 0x1598f0: goto reverb;
        case 0x159908: goto done;
        default: break;
        }
        call.open(0xa0, saves);
        r[18] = r[4], r[16] = r[5], r[17] = r[6];
        if (call.callGuest(8, kBgmStop, 0x159838))
            return;
    stopped:
        r[4].ud[0] = sound(call);
        r[5] = r[17], r[6] = r[16];
        if (call.callGuest(8, 0x1440d0, 0x15984c)) // CSound::LoadSoundFileFromPack
            return;
    handed:
        world().bgmNo = static_cast<int32_t>(r[18].uw[0]);
        world().bgmState = 0;
        r[4].ud[0] = sx(call.sp() + 0x40);
        for (;;)
        {
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*at(call.ram, r[17].uw[0], 1))));
            if (r[5].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x159860))
                return;
        copy:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(r[5].ud[0])));
            r[2].ud[0] = 0x2e;
            if (r[3].ud[0] == 0x2e)
                break;
            *at(call.ram, r[4].uw[0], 1) = static_cast<uint8_t>(r[5].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + 1);
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        *at(call.ram, r[4].uw[0], 1) = 0;
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f80;
        if (call.callGuest(8, 0x1052f0, 0x1598a4)) // strcat
            return;
    named:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x9c);
        if (call.callGuest(8, 0x13f720, 0x1598b8)) // GetPackFile
            return;
    found:
        r[5] = r[2];
        if (r[5].ud[0] == 0)
            goto done;
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(word(call, call.sp() + 0x9c));
        if (call.callGuest(8, 0x15bab0, 0x1598d4)) // LoadSoundInfo
            return;
    info:
        r[16].ud[0] = sx(call.sp() + 0x84);
        r[4].ud[0] = sound(call);
        r[5] = {};
        r[6].ud[0] = sx(word(call, call.sp() + 0x80));
        r[7].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, 0x143c50, 0x1598f0)) // CSound::SetReverb
            return;
    reverb:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x299f90;
        r[5].ud[0] = sx(word(call, call.sp() + 0x80));
        r[6].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, kPrintf, 0x159908))
            return;
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x159810, 0x159838, 0x15984c, 0x159860, 0x1598a4, 0x1598b8, 0x1598d4, 0x1598f0, 0x159908);

    // int SndBgmInit(): no tune, nothing playing, volume and fade cleared. 1.
    DC_ROUTINE(0x159930, "SndBgmInit__Fv", leaf, v0)
    {
        World &w = world();
        w.bgmNo = -1, w.bgmState = 0, w.bgmVol = 0;
        w.bgmFade = 0, w.bgmFadeTo = 0, w.bgmFadeStep = 0, w.bgmFadeVol = 0;
        call.ret(1);
    }

    // int SndBgmLoad(int no): the tune loaded (unless it is already): its file (GetBGMFile) read to the buffer, then
    // SetBGMFile. 1 when loaded. s0 no.
    DC_ROUTINE(0x159960, "SndBgmLoad__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x159998: goto file;
        case 0x1599b0: goto read;
        case 0x1599cc: goto set;
        default: break;
        }
        call.open(0xb0, saves);
        r[16] = r[4];
        r[2].ud[0] = get(world().bgmNo);
        if (r[2].ud[0] == r[16].ud[0])
        {
            r[2] = {};
            return call.close(0xb0, saves);
        }
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, kGetBGMFile, 0x159998))
            return;
    file:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = get(world().sndReadBuffer);
        r[6] = {}, r[7] = {};
        if (call.callGuest(8, 0x13f3d0, 0x1599b0)) // LoadFile2
            return;
    read:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            return call.close(0xb0, saves);
        }
        r[4] = r[16];
        r[5].ud[0] = get(world().sndReadBuffer);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, kSetBGMFile, 0x1599cc))
            return;
    set:
        r[2].ud[0] = 1;
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x159960, 0x159998, 0x1599b0, 0x1599cc);

    // int SndBgmLoadBG(int no, unsigned *to, int *done): the tune's file read in the background (LoadFileBG) unless
    // it is the loaded one (*done cleared first); the read noted (bgmBgNo, bgmBgTo) for SndBgmSyncBG.
    // 1 when started. s2 no, s1 to, s0 done.
    DC_ROUTINE(0x1599f0, "SndBgmLoadBG__FiPUiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x159a4c: goto file;
        case 0x159a60: goto printed;
        case 0x159a74: goto started;
        default: break;
        }
        call.open(0xc0, saves);
        r[18] = r[4], r[17] = r[5], r[16] = r[6];
        if (r[16].ud[0] != 0)
            word(call, r[16].uw[0]) = 0;
        r[2].ud[0] = get(world().bgmNo);
        if (r[2].ud[0] == r[18].ud[0])
        {
            r[2] = {};
            return call.close(0xc0, saves);
        }
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1d00000;
        r[6].ud[0] = 0x1cfb490;
        if (call.callGuest(8, kGetBGMFile, 0x159a4c))
            return;
    file:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x299fa8;
        r[5] = r[18];
        if (call.callGuest(8, kPrintf, 0x159a60))
            return;
    printed:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[17], r[6] = r[16];
        if (call.callGuest(8, 0x13eab0, 0x159a74)) // LoadFileBG
            return;
    started:
        if (r[2].ud[0] == 0)
            r[2] = {};
        else
        {
            world().bgmBgNo = static_cast<int32_t>(r[18].uw[0]);
            world().bgmBgTo = static_cast<int32_t>(r[17].uw[0]);
            r[2].ud[0] = 1;
        }
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1599f0, 0x159a4c, 0x159a60, 0x159a74);

    // void SndBgmPlay(int): the loaded tune played (SQ_Play) at its default volume, unless locked, none or playing.
    // a2 the argument (unused).
    DC_ROUTINE(0x159b30, "SndBgmPlay__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x159b74: goto played;
        case 0x159b7c: goto volume;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[6] = r[4];
        r[3].ud[0] = get(world().sndBgmLocked);
        if (r[3].ud[0] != 0)
            goto done;
        r[3].ud[0] = get(world().bgmNo);
        if (sd(r[3].ud[0]) < 0)
            goto done;
        r[4].ud[0] = get(world().bgmState);
        r[3].ud[0] = 1;
        if (r[4].ud[0] == 1)
            goto done;
        r[4].ud[0] = sound(call);
        r[5] = {};
        if (call.callGuest(8, 0x145220, 0x159b74)) // CSound::SQ_Play
            return;
    played:
        if (call.callGuest(8, kGetDefaultBgmVol, 0x159b7c))
            return;
    volume:
        world().bgmVol = static_cast<int32_t>(r[2].uw[0]);
        r[3].ud[0] = 1;
        world().bgmState = 1;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x159b30, 0x159b74, 0x159b7c);

    // void SndBgmStop(): a playing (or paused) tune stopped (Stop, StopVoice), its volume 0.
    DC_ROUTINE(0x159ba0, "SndBgmStop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x159bd0: goto stopped;
        case 0x159be0: goto voice;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(world().bgmNo);
        if (sd(r[3].ud[0]) < 0)
            goto done;
        r[3].ud[0] = get(world().bgmState);
        if (r[3].ud[0] == 0)
            goto done;
        r[4].ud[0] = sound(call);
        r[5] = {};
        if (call.callGuest(8, 0x146910, 0x159bd0)) // CSound::Stop
            return;
    stopped:
        r[4].ud[0] = sound(call);
        r[5] = {};
        if (call.callGuest(8, 0x143bf0, 0x159be0)) // CSound::StopVoice
            return;
    voice:
        world().bgmVol = 0, world().bgmState = 0;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x159ba0, 0x159bd0, 0x159be0);

    // void SndBgmRePlay(): a paused tune (state 2) played on (SQ_RePlay).
    DC_ROUTINE(0x159c00, "SndBgmRePlay__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x159c34)
            goto replayed;
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(world().bgmNo);
        if (sd(r[3].ud[0]) < 0)
            goto done;
        r[4].ud[0] = get(world().bgmState);
        r[3].ud[0] = 2;
        if (r[4].ud[0] != 2)
            goto done;
        r[4].ud[0] = sound(call);
        r[5] = {};
        if (call.callGuest(8, 0x1455a0, 0x159c34)) // CSound::SQ_RePlay
            return;
    replayed:
        r[3].ud[0] = 1;
        world().bgmState = 1;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x159c00, 0x159c34);

    // int SndBgmCheck(): the tune's state (0 stopped, 1 playing, 2 paused).
    DC_ROUTINE(0x159d00, "SndBgmCheck__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(world().bgmState)); }

    // int SndGetBgmNo(): the loaded tune, -1 none.
    DC_ROUTINE(0x159d10, "SndGetBgmNo__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(world().bgmNo)); }

    // void SndSetBgmVol(int vol): a playing tune's volume (0..127) changed (SetVol), when it changes.
    DC_ROUTINE(0x159d20, "SndSetBgmVol__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x159d80)
            goto done;
        call.open(0x10, {{31, 0}});
        r[6] = r[4];
        r[3].ud[0] = get(world().bgmNo);
        if (sd(r[3].ud[0]) < 0)
            goto done;
        r[3].ud[0] = get(world().bgmVol);
        if (r[3].ud[0] == r[6].ud[0] || sd(r[6].ud[0]) < 0)
            goto done;
        r[1].ud[0] = sd(r[6].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto done;
        r[3].ud[0] = get(world().bgmState);
        if (r[3].ud[0] == 0)
            goto done;
        world().bgmVol = static_cast<int32_t>(r[6].uw[0]);
        r[4].ud[0] = sound(call);
        r[5] = {};
        if (call.callGuest(8, 0x146960, 0x159d80)) // CSound::SetVol
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x159d20, 0x159d80);

    // int SndGetBgmVol(): the tune's volume.
    DC_ROUTINE(0x159de0, "SndGetBgmVol__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(world().bgmVol)); }

    // int SndGetDefaultBgmVol(): the loaded tune's own volume (its sequence's header: + 0x30, then + 0x0C, of
    // GetMidiState's), 0 with none.
    DC_ROUTINE(0x159df0, "SndGetDefaultBgmVol__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x159e1c)
            goto state;
        call.open(0x10, {{31, 0}});
        r[2].ud[0] = get(world().bgmNo);
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
            return call.close(0x10, {{31, 0}});
        }
        r[4].ud[0] = sound(call);
        if (call.callGuest(8, 0x143b50, 0x159e1c)) // CSound::GetMidiState
            return;
    state:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x30));
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x159df0, 0x159e1c);

    // void SndBgmFadeIn(int frames, int to, int from): a fade up to `to` (< 0: the default volume) from `from`
    // (< 0: the volume now), when they differ from the default: the fade's volume starts at from / default (as the
    // original divides), its step (to - that) / frames. s1 frames, s0 from; a1 to.
    DC_ROUTINE(0x159e40, "SndBgmFadeIn__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x159e70: goto toDefault;
        case 0x159e88: goto fromNow;
        case 0x159e94: goto compared;
        case 0x159ea4: goto fade;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4], r[16] = r[6];
        if (sd(r[17].ud[0]) <= 0)
            goto done;
        if (sd(r[5].ud[0]) >= 0)
            goto to;
        if (call.callGuest(8, kGetDefaultBgmVol, 0x159e70))
            return;
    toDefault:
        r[5] = r[2];
    to:
        w.bgmFadeTo = static_cast<int32_t>(r[5].uw[0]);
        if (sd(r[16].ud[0]) >= 0)
            goto from;
        if (call.callGuest(8, kGetBgmVol, 0x159e88))
            return;
    fromNow:
        r[16] = r[2];
    from:
        if (call.callGuest(8, kGetDefaultBgmVol, 0x159e94))
            return;
    compared:
        if (r[16].ud[0] == r[2].ud[0])
            goto done;
        if (call.callGuest(8, kGetDefaultBgmVol, 0x159ea4))
            return;
    fade:
        f[1] = fromInt(r[2].uw[0]);
        f[0] = fdiv(call, fromInt(r[16].uw[0]), f[1]);
        w.bgmFadeVol = f[0];
        r[3].ud[0] = 1;
        w.bgmFade = 1;
        f[1] = fsub(fromInt(static_cast<uint32_t>(w.bgmFadeTo)), w.bgmFadeVol);
        f[0] = fdiv(call, f[1], fromInt(r[17].uw[0]));
        w.bgmFadeStep = f[0];
    done:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x159e40, 0x159e70, 0x159e88, 0x159e94, 0x159ea4);

    // void SndBgmFadeOut(int frames, int to): a fade down to `to` from the volume now. s0 frames.
    DC_ROUTINE(0x159f10, "SndBgmFadeOut__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        if (call.from == 0x159f34)
            goto now;
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[16].ud[0]) <= 0)
            goto done;
        w.bgmFadeTo = static_cast<int32_t>(r[5].uw[0]);
        if (call.callGuest(8, kGetBgmVol, 0x159f34))
            return;
    now:
        f[0] = fromInt(r[2].uw[0]);
        w.bgmFadeVol = f[0];
        r[3].ud[0] = sx(0xffffffffu);
        w.bgmFade = -1;
        f[1] = fsub(fromInt(static_cast<uint32_t>(w.bgmFadeTo)), w.bgmFadeVol);
        f[0] = fdiv(call, f[1], fromInt(r[16].uw[0]));
        w.bgmFadeStep = f[0];
    done:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x159f10, 0x159f34);

    // void SndBgmFadeInOut(): a frame of the fade: the volume steps; a step below 1e-4 (either way) ends it, as does
    // reaching the target (then the volume is the target); the volume set (fptosi, SndSetBgmVol).
    DC_ROUTINE(0x159f90, "SndBgmFadeInOut__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        auto cond = [&](bool c) { call.leaveCondition(c); return c; };
        switch (call.from)
        {
        case 0x15a068: goto rounded;
        case 0x15a074: goto done;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(w.bgmFade);
        if (r[3].ud[0] == 0)
            goto done;
        f[1] = w.bgmFadeStep;
        f[0] = fadd(w.bgmFadeVol, f[1]);
        w.bgmFadeVol = f[0];
        f[0] = 0;
        if (cond(bozo::ps2f::lt(f[1], f[0])))
            f[1] ^= 0x80000000u;
        f[0] = word(call, call.gpRelative(kFadeEnd));
        if (cond(bozo::ps2f::lt(f[1], f[0])))
            w.bgmFade = 0;
        r[2].ud[0] = get(w.bgmFade);
        f[1] = w.bgmFadeVol;
        r[2].ud[0] = get(w.bgmFadeTo);
        f[0] = fromInt(r[2].uw[0]);
        if (sd(get(w.bgmFade)) > 0 ? !cond(bozo::ps2f::lt(f[1], f[0])) : cond(bozo::ps2f::le(f[1], f[0])))
            w.bgmFadeVol = f[0], w.bgmFade = 0;
        f[12] = w.bgmFadeVol;
        if (call.callGuest(8, 0x1110b0, 0x15a068)) // fptosi
            return;
    rounded:
        r[4] = r[2];
        if (call.callGuest(8, kSetBgmVol, 0x15a074))
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x159f90, 0x15a068, 0x15a074);

    // int SndCheckFade(): 1 when no fade runs.
    DC_ROUTINE(0x15a090, "SndCheckFade__Fv", leaf, v0) { call.ret(world().bgmFade == 0 ? 1 : 0); }

    // The battle music's mix: as enemies come near (closer than 100) the battle tune's level rises, and falls again
    // once none is within 110 (after a wait that nothing sets); the level (0..the cap at gp - 0x7F7C) splits the
    // volumes, music 1 - level and ambience level.

    // void BtBattleMusic_Init(): off, level 0.
    DC_ROUTINE(0x1b7620, "BtBattleMusic_Init__Fv", leaf, none)
    {
        world().battleMusicOn = 0, world().battleMusicWait = 0, world().battleMusicLevel = 0;
    }

    // void BtBattleMusic_Stop(): when on, the music back to full (SndSetBgmVolf(1)), the ambience silent, off.
    DC_ROUTINE(0x1b7640, "BtBattleMusic_Stop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1b7664: goto music;
        case 0x1b7670: goto ambience;
        case 0x1b7678: goto done;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(world().battleMusicOn);
        if (r[3].ud[0] == 0)
            goto done;
        r[2].ud[0] = 0x3f800000;
        f[12] = 0x3f800000;
        if (call.callGuest(8, 0x159d90, 0x1b7664)) // SndSetBgmVolf
            return;
    music:
        f[12] = 0;
        if (call.callGuest(8, 0x15b240, 0x1b7670)) // SndAmbientSetVolf
            return;
    ambience:
        if (call.callGuest(8, 0x1b7620, 0x1b7678)) // BtBattleMusic_Init
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1b7640, 0x1b7664, 0x1b7670, 0x1b7678);

    // void BtBattleMusic_Excg(float nearest, float *music, float *ambience): a frame of the mix (step gp - 0x7BA4,
    // off below gp - 0x7F80).
    DC_ROUTINE(0x1b7690, "BtBattleMusic_Excg__FfPfPf", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        auto cond = [&](bool c) { call.leaveCondition(c); return c; };
        auto gpFloat = [&](int16_t o) { return word(call, call.gpRelative(o)); };
        const uint32_t nearest = f[12];
        r[3].ud[0] = get(w.battleMusicOn);
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = 0x42dc0000;
            f[0] = 0x42dc0000;
            if (cond(bozo::ps2f::lt(nearest, f[0])))
            {
                f[1] = w.battleMusicLevel;
                f[0] = gpFloat(-0x7f7c);
                if (cond(bozo::ps2f::lt(f[1], f[0])))
                {
                    f[0] = gpFloat(-0x7ba4);
                    f[0] = fadd(f[1], f[0]);
                    w.battleMusicLevel = f[0];
                }
            }
            else
            {
                r[3].ud[0] = get(w.battleMusicWait);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 1);
                    w.battleMusicWait = static_cast<int32_t>(r[3].uw[0]);
                }
                else
                {
                    f[1] = w.battleMusicLevel;
                    f[0] = gpFloat(-0x7ba4);
                    f[1] = fsub(f[1], f[0]);
                    w.battleMusicLevel = f[1];
                    f[0] = gpFloat(-0x7f80);
                    if (cond(bozo::ps2f::lt(f[1], f[0])))
                        w.battleMusicOn = 0, w.battleMusicLevel = 0;
                }
            }
        }
        r[3].ud[0] = get(w.battleMusicOn);
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 0x42c80000;
            f[0] = 0x42c80000;
            if (cond(bozo::ps2f::le(nearest, f[0])))
            {
                r[3].ud[0] = 1;
                w.battleMusicOn = 1;
            }
        }
        f[1] = w.battleMusicLevel;
        f[0] = gpFloat(-0x7f7c);
        if (!cond(bozo::ps2f::lt(f[1], f[0])))
            w.battleMusicLevel = f[0];
        f[1] = w.battleMusicLevel;
        f[0] = 0;
        if (cond(bozo::ps2f::le(f[1], f[0])))
            w.battleMusicLevel = 0;
        r[3].ud[0] = 0x3f800000;
        f[1] = 0x3f800000;
        f[0] = w.battleMusicLevel;
        f[0] = fsub(f[1], f[0]);
        word(call, r[4].uw[0]) = f[0];
        f[0] = w.battleMusicLevel;
        word(call, r[5].uw[0]) = f[0];
    }
}
