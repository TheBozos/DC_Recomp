// The background music: which tune is loaded (and from which pack file), whether it plays, its volume and its fade.
// That state left guest RAM for the native world (world.h: bgm...), so every routine that reads or writes it is here,
// written register by register (the sound code's callers read what they leave) and resumable at each of its calls.
// The sound itself (CSound at gp - 0x72C4: SQ_Play, Stop, SetVol...) stays the original's.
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
        constexpr int16_t kSound = -0x72c4;     // gp: the CSound
        constexpr int16_t kFadeEnd = -0x7f58;   // gp (.sdata 1e-4): a fade step below this is none
        constexpr uint32_t kSetBGMFile = 0x159810, kGetBGMFile = 0x159790, kBgmStop = 0x159ba0;
        constexpr uint32_t kGetBgmVol = 0x159de0, kGetDefaultBgmVol = 0x159df0, kSetBgmVol = 0x159d20;
        constexpr uint32_t kPrintf = 0x104698;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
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
        if (call.from != 0x159c34)
        {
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
        }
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
        if (call.from != 0x159e1c)
        {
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
        }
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
        if (sd(r[5].ud[0]) < 0)
        {
            if (call.callGuest(8, kGetDefaultBgmVol, 0x159e70))
                return;
        toDefault:
            r[5] = r[2];
        }
        w.bgmFadeTo = static_cast<int32_t>(r[5].uw[0]);
        if (sd(r[16].ud[0]) < 0)
        {
            if (call.callGuest(8, kGetBgmVol, 0x159e88))
                return;
        fromNow:
            r[16] = r[2];
        }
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
        if (call.from != 0x159f34)
        {
            call.open(0x20, saves);
            r[16] = r[4];
            if (sd(r[16].ud[0]) <= 0)
                goto done;
            w.bgmFadeTo = static_cast<int32_t>(r[5].uw[0]);
            if (call.callGuest(8, kGetBgmVol, 0x159f34))
                return;
        }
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

    // SndSetCamera(float *, float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x159740, "SndSetCamera__FPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x159768: goto L159768;
        case 0x15977c: goto L15977c;
        default: break;
        }
        call.open(0x20, saves);
        r[3] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb510;
        r[5] = r[3];
        if (call.callGuest(8, 0x121830, 0x159768)) // sceVu0CopyVector
            return;
    L159768:
        r[2].ud[0] = 0x1d00000;
        r[4].ud[0] = 0x1cfb520;
        r[5] = r[16];
        if (call.callGuest(8, 0x121830, 0x15977c)) // sceVu0CopyVector
            return;
    L15977c:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x159740, 0x159768, 0x15977c);

    // GetBGMFile(int, char *, char *): it calls sprintf.
    DC_ROUTINE(0x159790, "GetBGMFile__FiPcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1597c4: goto L1597c4;
        case 0x1597dc: goto L1597dc;
        case 0x1597f4: goto L1597f4;
        default: break;
        }
        call.open(0x40, saves);
        r[3] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f50;
        r[6] = r[3];
        if (call.callGuest(8, 0x105058, 0x1597c4)) // sprintf
            return;
    L1597c4:
        r[4] = r[17];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f60;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x1597dc)) // sprintf
            return;
    L1597dc:
        r[4] = r[16];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f78;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x1597f4)) // sprintf
            return;
    L1597f4:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x159790, 0x1597c4, 0x1597dc, 0x1597f4);

    // SndBgmFadeOutStop(): it calls SndGetBgmVol, sceGsSyncV, fptosi, SndSetBgmVol, SndStep, SndBgmStop.
    DC_ROUTINE(0x159c50, "SndBgmFadeOutStop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x159c6c: goto L159c6c;
        case 0x159ca0: goto L159ca0;
        case 0x159cb0: goto L159cb0;
        case 0x159cbc: goto L159cbc;
        case 0x159cc4: goto L159cc4;
        case 0x159c94: goto L159c94;
        case 0x159cdc: goto L159cdc;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        if (call.callGuest(8, 0x159de0, 0x159c6c)) // SndGetBgmVol
            return;
    L159c6c:
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[21] = bozo::fdiv(call.ctx, f[20], f[0]);
        r[16] = {};
        goto L159cc8;
    L159c94:
        r[4] = {};
        if (call.callGuest(8, 0x112f00, 0x159ca0)) // sceGsSyncV
            return;
    L159ca0:
        f[20] = bozo::fsub(call.ctx, f[20], f[21]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x159cb0)) // fptosi
            return;
    L159cb0:
        r[4] = r[2];
        if (call.callGuest(8, 0x159d20, 0x159cbc)) // SndSetBgmVol
            return;
    L159cbc:
        if (call.callGuest(8, 0x159350, 0x159cc4)) // SndStep
            return;
    L159cc4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L159cc8:
        r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x159c94))
                return;
            goto L159c94;
        }
        if (call.callGuest(8, 0x159ba0, 0x159cdc)) // SndBgmStop
            return;
    L159cdc:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x159c50, 0x159c6c, 0x159ca0, 0x159cb0, 0x159cbc, 0x159cc4, 0x159c94, 0x159cdc);
    // It waits for vblanks (sceGsSyncV) as the music fades: frames end inside it, so the check runs it as on does.
    DC_WAITS(0x159c50);

    // SndSetBgmVolf(float): it calls SndGetDefaultBgmVol, fptosi, SndSetBgmVol.
    DC_ROUTINE(0x159d90, "SndSetBgmVolf__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x159da8: goto L159da8;
        case 0x159dc0: goto L159dc0;
        case 0x159dcc: goto L159dcc;
        default: break;
        }
        call.open(0x20, saves);
        word(call, call.sp()) = f[20];
        f[20] = f[12];
        if (call.callGuest(8, 0x159df0, 0x159da8)) // SndGetDefaultBgmVol
            return;
    L159da8:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x159dc0)) // fptosi
            return;
    L159dc0:
        r[4] = r[2];
        if (call.callGuest(8, 0x159d20, 0x159dcc)) // SndSetBgmVol
            return;
    L159dcc:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x159d90, 0x159da8, 0x159dc0, 0x159dcc);

    // BtGetFloorLevel(int): a leaf (no calls).
    DC_ROUTINE(0x1b77c0, "BtGetFloorLevel__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 25 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = 0x26b250;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                goto L1b77f4;
            }
        }
        r[2] = {};
    L1b77f4:
        return;
    }

    // CWeaponElement::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x1b7800, "Initialize__14CWeaponElementFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1b780c: goto L1b780c;
        default: break;
        }
        r[6] = {};
        goto L1b7824;
    L1b780c:
        r[5].ud[0] = 0x3f800000;
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x420) = r[5].uw[0];
        word(call, r[3].uw[0] + 0x520) = r[5].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1b7824:
        r[3].ud[0] = sd(r[6].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b780c))
                return;
            goto L1b780c;
        }
        half(call, r[4].uw[0] + 0x5ac) = static_cast<uint16_t>(0);
        return;
    }
    DC_RESUMES(0x1b7800, 0x1b780c);

    // CWeaponElement::Set(float (*)[4], float *, float, int, float): it calls CWeaponElement::Init_Cold,
    // CWeaponElement::Init_Wind, CWeaponElement::Init_Fire, CWeaponElement::Init_Thunder, CWeaponElement::Init_Holy.
    DC_ROUTINE(0x1b7840, "Set__14CWeaponElementFPA4_fPffif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b78c8: goto L1b78c8;
        case 0x1b78dc: goto L1b78dc;
        case 0x1b78f0: goto L1b78f0;
        case 0x1b7904: goto L1b7904;
        case 0x1b7918: goto L1b7918;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[12]);
        f[0] = gpWord(call, -0x7bec);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        DC_FIELD(CWeaponElement, power, call.ram, r[4].uw[0]) = f[0];
        DC_FIELD(CWeaponElement, kind, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[7].uw[0]);
        DC_FIELD(CWeaponElement, spread, call.ram, r[4].uw[0]) = f[13];
        DC_FIELD(CWeaponElement, anchor, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[2].ud[0] = 4;
        if (r[7].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[7].ud[0] != r[2].ud[0])
            {
                if (r[7].ud[0] != 0)
                {
                    r[2].ud[0] = 3;
                    if (r[7].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[7].ud[0] != r[2].ud[0])
                        {
                            goto L1b78b8;
                        }
                    L1b78b8:
                        r[4] = r[16];
                        r[5] = r[6];
                        if (call.callGuest(8, 0x1b8480, 0x1b78c8)) // CWeaponElement::Init_Cold
                            return;
                    L1b78c8:
                        goto L1b7918;
                    }
                    r[5] = r[6];
                    if (call.callGuest(8, 0x1b8e90, 0x1b78dc)) // CWeaponElement::Init_Wind
                        return;
                L1b78dc:
                    goto L1b7918;
                }
                r[5] = r[6];
                if (call.callGuest(8, 0x1b9ac0, 0x1b78f0)) // CWeaponElement::Init_Fire
                    return;
            L1b78f0:
                goto L1b7918;
            }
            r[5] = r[6];
            if (call.callGuest(8, 0x1ba4f0, 0x1b7904)) // CWeaponElement::Init_Thunder
                return;
        L1b7904:
        }
        else
        {
            r[5] = r[6];
            if (call.callGuest(8, 0x1b7aa0, 0x1b7918)) // CWeaponElement::Init_Holy
                return;
        }
    L1b7918:
        r[3].ud[0] = 1;
        DC_FIELD(CWeaponElement, active, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1b7840, 0x1b78c8, 0x1b78dc, 0x1b78f0, 0x1b7904, 0x1b7918);

    // CWeaponElement::Step(): it calls CWeaponElement::Step_Cold, CWeaponElement::Step_Wind, CWeaponElement::Step_Fire,
    // CWeaponElement::Step_Thunder, CWeaponElement::Step_Holy.
    DC_ROUTINE(0x1b7940, "Step__14CWeaponElementFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1b79a0: goto L1b79a0;
        case 0x1b79b0: goto L1b79b0;
        case 0x1b79c0: goto L1b79c0;
        case 0x1b79d0: goto L1b79d0;
        case 0x1b79e0: goto L1b79e0;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, active, call.ram, r[4].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, kind, call.ram, r[4].uw[0])));
            r[2].ud[0] = 4;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1b7998;
                            }
                        L1b7998:
                            if (call.callGuest(8, 0x1b87c0, 0x1b79a0)) // CWeaponElement::Step_Cold
                                return;
                        L1b79a0:
                            goto L1b79e0;
                        }
                        if (call.callGuest(8, 0x1b92d0, 0x1b79b0)) // CWeaponElement::Step_Wind
                            return;
                    L1b79b0:
                        goto L1b79e0;
                    }
                    if (call.callGuest(8, 0x1b9e20, 0x1b79c0)) // CWeaponElement::Step_Fire
                        return;
                L1b79c0:
                    goto L1b79e0;
                }
                if (call.callGuest(8, 0x1baa20, 0x1b79d0)) // CWeaponElement::Step_Thunder
                    return;
            L1b79d0:
                goto L1b79e0;
            }
            if (call.callGuest(8, 0x1b7de0, 0x1b79e0)) // CWeaponElement::Step_Holy
                return;
        }
    L1b79e0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1b7940, 0x1b79a0, 0x1b79b0, 0x1b79c0, 0x1b79d0, 0x1b79e0);

    // CWeaponElement::Draw(): it calls CWeaponElement::Draw_Cold, CWeaponElement::Draw_Wind, CWeaponElement::Draw_Fire,
    // CWeaponElement::Draw_Thunder, CWeaponElement::Draw_Holy.
    DC_ROUTINE(0x1b79f0, "Draw__14CWeaponElementFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1b7a50: goto L1b7a50;
        case 0x1b7a60: goto L1b7a60;
        case 0x1b7a70: goto L1b7a70;
        case 0x1b7a80: goto L1b7a80;
        case 0x1b7a90: goto L1b7a90;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, active, call.ram, r[4].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, kind, call.ram, r[4].uw[0])));
            r[2].ud[0] = 4;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1b7a48;
                            }
                        L1b7a48:
                            if (call.callGuest(8, 0x1b8ca0, 0x1b7a50)) // CWeaponElement::Draw_Cold
                                return;
                        L1b7a50:
                            goto L1b7a90;
                        }
                        if (call.callGuest(8, 0x1b9880, 0x1b7a60)) // CWeaponElement::Draw_Wind
                            return;
                    L1b7a60:
                        goto L1b7a90;
                    }
                    if (call.callGuest(8, 0x1ba300, 0x1b7a70)) // CWeaponElement::Draw_Fire
                        return;
                L1b7a70:
                    goto L1b7a90;
                }
                if (call.callGuest(8, 0x1bad00, 0x1b7a80)) // CWeaponElement::Draw_Thunder
                    return;
            L1b7a80:
                goto L1b7a90;
            }
            if (call.callGuest(8, 0x1b8290, 0x1b7a90)) // CWeaponElement::Draw_Holy
                return;
        }
    L1b7a90:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1b79f0, 0x1b7a50, 0x1b7a60, 0x1b7a70, 0x1b7a80, 0x1b7a90);

    // CWeaponElement::Init_Holy(float *): it calls fptosi, fptodp, dpadd, dptofp, rand.
    DC_ROUTINE(0x1b7aa0, "Init_Holy__14CWeaponElementFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1b7ad8: goto L1b7ad8;
        case 0x1b7af8: goto L1b7af8;
        case 0x1b7b18: goto L1b7b18;
        case 0x1b7b44: goto L1b7b44;
        case 0x1b7b54: goto L1b7b54;
        case 0x1b7b60: goto L1b7b60;
        case 0x1b7b98: goto L1b7b98;
        case 0x1b7bcc: goto L1b7bcc;
        case 0x1b7c24: goto L1b7c24;
        case 0x1b7c80: goto L1b7c80;
        case 0x1b7ccc: goto L1b7ccc;
        case 0x1b7d14: goto L1b7d14;
        case 0x1b7d60: goto L1b7d60;
        case 0x1b7d94: goto L1b7d94;
        case 0x1b7bc4: goto L1b7bc4;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[2].ud[0] = 0x41400000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[4].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b7ad8)) // fptosi
            return;
    L1b7ad8:
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        DC_FIELD(CWeaponElement, count, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x41a00000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b7af8)) // fptosi
            return;
    L1b7af8:
        r[2].ud[0] = sx(r[2].uw[0] + 0xa);
        DC_FIELD(CWeaponElement, emitTime, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x40400000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b7b18)) // fptosi
            return;
    L1b7b18:
        r[3].ud[0] = 6;
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        DC_FIELD(CWeaponElement, emitInterval, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(CWeaponElement, emitWait, call.ram, r[19].uw[0]) = static_cast<uint16_t>(0);
        r[2].ud[0] = 4;
        DC_FIELD(CWeaponElement, cellTimer, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        f[1] = gpWord(call, -0x7c94);
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x111240, 0x1b7b44)) // fptodp
            return;
    L1b7b44:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7f98));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x1b7b54)) // dpadd
            return;
    L1b7b54:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1b7b60)) // dptofp
            return;
    L1b7b60:
        f[1] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7f2c);
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x3f000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(CWeaponElement, sizeScale, call.ram, r[19].uw[0]) = f[0];
        r[4] = {};
        goto L1b7bac;
    L1b7b98:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x4a0) = 0;
        word(call, r[3].uw[0] + 0x520) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1b7bac:
        r[3].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b7b98))
                return;
            goto L1b7b98;
        }
        r[16] = {};
        goto L1b7dac;
    L1b7bc4:
        if (call.callGuest(8, 0x1046f8, 0x1b7bcc)) // rand
            return;
    L1b7bcc:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40c00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[17].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x420) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x4a0) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1b7c24)) // rand
            return;
    L1b7c24:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42400000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0] + 0x520) = f[0];
        r[18].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
        half(call, r[2].uw[0] + 0x6ba) = static_cast<uint16_t>(0);
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b7c80)) // rand
            return;
    L1b7c80:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[17].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0] + 0x20) = f[0];
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b7ccc)) // rand
            return;
    L1b7ccc:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[20], f[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0] + 0x24) = f[0];
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b7d14)) // rand
            return;
    L1b7d14:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[3].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x28) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x2c) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1b7d60)) // rand
            return;
    L1b7d60:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b7d94)) // fptosi
            return;
    L1b7d94:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
        half(call, r[3].uw[0] + 0x6fa) = static_cast<uint16_t>(r[4].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1b7dac:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, count, call.ram, r[19].uw[0])));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b7bc4))
                return;
            goto L1b7bc4;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1b7aa0, 0x1b7ad8, 0x1b7af8, 0x1b7b18, 0x1b7b44, 0x1b7b54, 0x1b7b60, 0x1b7b98, 0x1b7bcc, 0x1b7c24,
               0x1b7c80, 0x1b7ccc, 0x1b7d14, 0x1b7d60, 0x1b7d94, 0x1b7bc4);

    // CWeaponElement::Step_Holy(): it calls rand, fptosi.
    DC_ROUTINE(0x1b7de0, "Step_Holy__14CWeaponElementFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b7eac: goto L1b7eac;
        case 0x1b7ee0: goto L1b7ee0;
        case 0x1b7e14: goto L1b7e14;
        case 0x1b8020: goto L1b8020;
        case 0x1b8074: goto L1b8074;
        case 0x1b80cc: goto L1b80cc;
        case 0x1b8118: goto L1b8118;
        case 0x1b8160: goto L1b8160;
        case 0x1b81ac: goto L1b81ac;
        case 0x1b81e0: goto L1b81e0;
        case 0x1b81fc: goto L1b81fc;
        case 0x1b8234: goto L1b8234;
        case 0x1b7ff0: goto L1b7ff0;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[17] = {};
        r[18] = {};
        goto L1b7f8c;
    L1b7e14:
        r[3].ud[0] = sx(r[18].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[19].ud[0] = sx(r[5].uw[0] + 0x520);
        f[0] = word(call, r[5].uw[0] + 0x520);
        f[2] = 0;
        {
            const bool c = bozo::ps2f::le(f[0], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L1b7e48;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        goto L1b7f88;
    L1b7e48:
        r[3].ud[0] = sx(r[18].uw[0] << 4);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        f[1] = word(call, r[4].uw[0] + 0x24);
        r[3].ud[0] = 0x3f000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0] + 0x24) = f[0];
        r[3].ud[0] = sx(r[5].uw[0] + 0x4a0);
        f[1] = word(call, r[5].uw[0] + 0x4a0);
        f[0] = gpWord(call, -0x7bec);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[5].uw[0] + 0x4a0) = f[0];
        {
            const bool c = bozo::ps2f::le(f[0], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L1b7e94;
        }
        word(call, r[3].uw[0]) = 0;
        word(call, r[19].uw[0]) = 0;
    L1b7e94:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        r[3].ud[0] = 4;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x1046f8, 0x1b7eac)) // rand
                return;
        L1b7eac:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40a00000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1b7ee0)) // fptosi
                return;
        L1b7ee0:
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[18].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            half(call, r[3].uw[0] + 0x6fa) = static_cast<uint16_t>(r[4].uw[0]);
        }
        r[3].ud[0] = sx(r[18].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x6ba);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6ba)));
        if (r[3].ud[0] != 0)
        {
            f[1] = word(call, r[19].uw[0]);
            r[3].ud[0] = 0x41000000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[19].uw[0]) = f[1];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b7f88;
            }
            word(call, r[19].uw[0]) = 0;
        }
        else
        {
            f[1] = word(call, r[19].uw[0]);
            r[3].ud[0] = 0x41800000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[19].uw[0]) = f[1];
            r[3].ud[0] = 0x43000000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1b7f88;
            }
            r[3].ud[0] = 1;
            half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L1b7f88:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1b7f8c:
        r[3].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b7e14))
                return;
            goto L1b7e14;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 4;
            DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitTime, call.ram, r[16].uw[0])));
        if (sd(r[3].ud[0]) > 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            DC_FIELD(CWeaponElement, emitTime, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0])));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[18] = {};
                goto L1b8248;
            L1b7ff0:
                r[19].ud[0] = sx(r[18].uw[0] << 2);
                r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                r[20].ud[0] = sx(r[3].uw[0] + 0x520);
                f[1] = word(call, r[3].uw[0] + 0x520);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::eq(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1b8244;
                }
                if (call.callGuest(8, 0x1046f8, 0x1b8020)) // rand
                    return;
            L1b8020:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40c00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                word(call, r[3].uw[0] + 0x420) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, r[3].uw[0] + 0x4a0) = r[2].uw[0];
                if (call.callGuest(8, 0x1046f8, 0x1b8074)) // rand
                    return;
            L1b8074:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x42400000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[20].uw[0]) = f[0];
                r[19].ud[0] = sx(r[18].uw[0] << 1);
                r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                half(call, r[2].uw[0] + 0x6ba) = static_cast<uint16_t>(0);
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b80cc)) // rand
                    return;
            L1b80cc:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                r[18].ud[0] = sx(r[18].uw[0] << 4);
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x20) = f[0];
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b8118)) // rand
                    return;
            L1b8118:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[20], f[0]);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x24) = f[0];
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b8160)) // rand
                    return;
            L1b8160:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                r[3].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[3].uw[0] + 0x28) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, r[3].uw[0] + 0x2c) = r[2].uw[0];
                if (call.callGuest(8, 0x1046f8, 0x1b81ac)) // rand
                    return;
            L1b81ac:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1b81e0)) // fptosi
                    return;
            L1b81e0:
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                half(call, r[2].uw[0] + 0x6fa) = static_cast<uint16_t>(r[3].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b81fc)) // rand
                    return;
            L1b81fc:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitInterval, call.ram, r[16].uw[0])));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1b8234)) // fptosi
                    return;
            L1b8234:
                r[3].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                goto L1b8254;
            L1b8244:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1b8248:
                r[3].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b7ff0))
                        return;
                    goto L1b7ff0;
                }
            }
        }
    L1b8254:
        r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(CWeaponElement, active, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1b7de0, 0x1b7eac, 0x1b7ee0, 0x1b7e14, 0x1b8020, 0x1b8074, 0x1b80cc, 0x1b8118, 0x1b8160, 0x1b81ac,
               0x1b81e0, 0x1b81fc, 0x1b8234, 0x1b7ff0);

    // CWeaponElement::Draw_Holy(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_ROUTINE(0x1b8290, "Draw_Holy__14CWeaponElementFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b82d8: goto L1b82d8;
        case 0x1b82ec: goto L1b82ec;
        case 0x1b83ac: goto L1b83ac;
        case 0x1b8414: goto L1b8414;
        case 0x1b843c: goto L1b843c;
        case 0x1b8300: goto L1b8300;
        default: break;
        }
        call.open(0x100, saves);
        r[21] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bc88;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b82d8)) // CTextureManager::GetTexture
            return;
    L1b82d8:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(DC_FIELD(CWeaponElement, anchor, call.ram, r[21].uw[0]));
        if (call.callGuest(8, 0x121830, 0x1b82ec)) // sceVu0CopyVector
            return;
    L1b82ec:
        r[3].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xec) = r[3].uw[0];
        r[17] = {};
        goto L1b8440;
    L1b8300:
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6fa)));
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[20].ud[0] = sx(r[3].uw[0] + 0x520);
        f[1] = word(call, r[3].uw[0] + 0x520);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b843c;
        }
        f[1] = word(call, r[3].uw[0] + 0x420);
        f[0] = word(call, r[3].uw[0] + 0x4a0);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = DC_FIELD(CWeaponElement, sizeScale, call.ram, r[21].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0x20);
        f[0] = word(call, call.sp() + 0xd0);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xe0) = f[0];
        f[1] = word(call, r[2].uw[0] + 0x24);
        f[0] = word(call, call.sp() + 0xd4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xe4) = f[0];
        f[1] = word(call, r[2].uw[0] + 0x28);
        f[0] = word(call, call.sp() + 0xd8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xe8) = f[0];
        r[19].ud[0] = sx(call.sp() + 0xc0);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fdiv(call.ctx, f[12], f[0]);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[19];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1b83ac)) // MGRotTransPers3DSprite
            return;
    L1b83ac:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[22].ud[0] = sx(call.sp() + 0xa0);
            word(call, r[22].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x94));
            word(call, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x98));
            word(call, call.sp() + 0xa8) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x90));
            r[23].ud[0] = sx(call.sp() + 0xb0);
            word(call, r[23].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xc4));
            word(call, call.sp() + 0xb4) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
            word(call, call.sp() + 0xb8) = r[2].uw[0];
            r[2].ud[0] = 0xd0;
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            word(call, call.sp() + 0xf4) = r[18].uw[0];
            r[2].ud[0] = 0x30;
            word(call, call.sp() + 0xf8) = r[2].uw[0];
            word(call, call.sp() + 0xfc) = r[2].uw[0];
            f[12] = word(call, r[20].uw[0]);
            if (call.callGuest(8, 0x111140, 0x1b8414)) // fptoui
                return;
        L1b8414:
            r[4].ud[0] = 0;
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7].ud[0] = sx(call.sp() + 0x90);
            r[8] = r[22];
            r[9] = r[23];
            r[10] = r[19];
            r[11] = r[2];
            if (call.callGuest(8, 0x15d470, 0x1b843c)) // set3DSprite
                return;
        }
    L1b843c:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1b8440:
        r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b8300))
                return;
            goto L1b8300;
        }
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1b8290, 0x1b82d8, 0x1b82ec, 0x1b83ac, 0x1b8414, 0x1b843c, 0x1b8300);

    // CWeaponElement::Init_Cold(float *): it calls fptosi, fptodp, dpadd, dptofp, rand.
    DC_ROUTINE(0x1b8480, "Init_Cold__14CWeaponElementFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1b84b8: goto L1b84b8;
        case 0x1b84d8: goto L1b84d8;
        case 0x1b84f8: goto L1b84f8;
        case 0x1b8524: goto L1b8524;
        case 0x1b8534: goto L1b8534;
        case 0x1b8540: goto L1b8540;
        case 0x1b8578: goto L1b8578;
        case 0x1b85ac: goto L1b85ac;
        case 0x1b8604: goto L1b8604;
        case 0x1b8660: goto L1b8660;
        case 0x1b86ac: goto L1b86ac;
        case 0x1b86f4: goto L1b86f4;
        case 0x1b8740: goto L1b8740;
        case 0x1b8774: goto L1b8774;
        case 0x1b85a4: goto L1b85a4;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[2].ud[0] = 0x41400000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[4].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b84b8)) // fptosi
            return;
    L1b84b8:
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        DC_FIELD(CWeaponElement, count, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x41a00000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b84d8)) // fptosi
            return;
    L1b84d8:
        r[2].ud[0] = sx(r[2].uw[0] + 0xa);
        DC_FIELD(CWeaponElement, emitTime, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x40400000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b84f8)) // fptosi
            return;
    L1b84f8:
        r[3].ud[0] = 6;
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        DC_FIELD(CWeaponElement, emitInterval, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(CWeaponElement, emitWait, call.ram, r[19].uw[0]) = static_cast<uint16_t>(0);
        r[2].ud[0] = 4;
        DC_FIELD(CWeaponElement, cellTimer, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        f[1] = gpWord(call, -0x7c94);
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x111240, 0x1b8524)) // fptodp
            return;
    L1b8524:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7f98));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x1b8534)) // dpadd
            return;
    L1b8534:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1b8540)) // dptofp
            return;
    L1b8540:
        f[1] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7f2c);
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[19].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x3f000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(CWeaponElement, sizeScale, call.ram, r[19].uw[0]) = f[0];
        r[4] = {};
        goto L1b858c;
    L1b8578:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x4a0) = 0;
        word(call, r[3].uw[0] + 0x520) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1b858c:
        r[3].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b8578))
                return;
            goto L1b8578;
        }
        r[16] = {};
        goto L1b878c;
    L1b85a4:
        if (call.callGuest(8, 0x1046f8, 0x1b85ac)) // rand
            return;
    L1b85ac:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40c00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[17].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x420) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x4a0) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1b8604)) // rand
            return;
    L1b8604:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42400000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0] + 0x520) = f[0];
        r[18].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
        half(call, r[2].uw[0] + 0x6ba) = static_cast<uint16_t>(0);
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b8660)) // rand
            return;
    L1b8660:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[17].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0] + 0x20) = f[0];
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b86ac)) // rand
            return;
    L1b86ac:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[20], f[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0] + 0x24) = f[0];
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[19].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b86f4)) // rand
            return;
    L1b86f4:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[3].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        word(call, r[3].uw[0] + 0x28) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x2c) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1b8740)) // rand
            return;
    L1b8740:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b8774)) // fptosi
            return;
    L1b8774:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
        half(call, r[3].uw[0] + 0x6fa) = static_cast<uint16_t>(r[4].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1b878c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, count, call.ram, r[19].uw[0])));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b85a4))
                return;
            goto L1b85a4;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1b8480, 0x1b84b8, 0x1b84d8, 0x1b84f8, 0x1b8524, 0x1b8534, 0x1b8540, 0x1b8578, 0x1b85ac, 0x1b8604,
               0x1b8660, 0x1b86ac, 0x1b86f4, 0x1b8740, 0x1b8774, 0x1b85a4);

    // CWeaponElement::Step_Cold(): it calls rand, fptosi.
    DC_ROUTINE(0x1b87c0, "Step_Cold__14CWeaponElementFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b8830: goto L1b8830;
        case 0x1b88c0: goto L1b88c0;
        case 0x1b88f4: goto L1b88f4;
        case 0x1b87f4: goto L1b87f4;
        case 0x1b8a34: goto L1b8a34;
        case 0x1b8a88: goto L1b8a88;
        case 0x1b8ae0: goto L1b8ae0;
        case 0x1b8b2c: goto L1b8b2c;
        case 0x1b8b74: goto L1b8b74;
        case 0x1b8bc0: goto L1b8bc0;
        case 0x1b8bf4: goto L1b8bf4;
        case 0x1b8c10: goto L1b8c10;
        case 0x1b8c48: goto L1b8c48;
        case 0x1b8a04: goto L1b8a04;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[17] = {};
        r[18] = {};
        goto L1b89a0;
    L1b87f4:
        r[19].ud[0] = sx(r[18].uw[0] << 2);
        r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
        r[20].ud[0] = sx(r[3].uw[0] + 0x520);
        f[1] = word(call, r[3].uw[0] + 0x520);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b8828;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        goto L1b899c;
    L1b8828:
        if (call.callGuest(8, 0x1046f8, 0x1b8830)) // rand
            return;
    L1b8830:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7d70);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x4f000000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7f80);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        r[3].ud[0] = sx(r[18].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        f[0] = word(call, r[3].uw[0] + 0x24);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x24) = f[0];
        r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x4a0);
        f[1] = word(call, r[3].uw[0] + 0x4a0);
        f[0] = gpWord(call, -0x7bec);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0] + 0x4a0) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b88a8;
        }
        word(call, r[4].uw[0]) = 0;
        word(call, r[20].uw[0]) = 0;
    L1b88a8:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        r[3].ud[0] = 4;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x1046f8, 0x1b88c0)) // rand
                return;
        L1b88c0:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40a00000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1b88f4)) // fptosi
                return;
        L1b88f4:
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[18].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            half(call, r[3].uw[0] + 0x6fa) = static_cast<uint16_t>(r[4].uw[0]);
        }
        r[3].ud[0] = sx(r[18].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x6ba);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6ba)));
        if (r[3].ud[0] != 0)
        {
            f[1] = word(call, r[20].uw[0]);
            r[3].ud[0] = 0x40c00000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[20].uw[0]) = f[1];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b899c;
            }
            word(call, r[20].uw[0]) = 0;
        }
        else
        {
            f[1] = word(call, r[20].uw[0]);
            r[3].ud[0] = 0x41400000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[20].uw[0]) = f[1];
            r[3].ud[0] = 0x43000000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1b899c;
            }
            r[3].ud[0] = 1;
            half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L1b899c:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1b89a0:
        r[3].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b87f4))
                return;
            goto L1b87f4;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 4;
            DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitTime, call.ram, r[16].uw[0])));
        if (sd(r[3].ud[0]) > 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            DC_FIELD(CWeaponElement, emitTime, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0])));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[18] = {};
                goto L1b8c5c;
            L1b8a04:
                r[19].ud[0] = sx(r[18].uw[0] << 2);
                r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                r[20].ud[0] = sx(r[3].uw[0] + 0x520);
                f[1] = word(call, r[3].uw[0] + 0x520);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::eq(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1b8c58;
                }
                if (call.callGuest(8, 0x1046f8, 0x1b8a34)) // rand
                    return;
            L1b8a34:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40c00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40400000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                word(call, r[3].uw[0] + 0x420) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, r[3].uw[0] + 0x4a0) = r[2].uw[0];
                if (call.callGuest(8, 0x1046f8, 0x1b8a88)) // rand
                    return;
            L1b8a88:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x42400000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[20].uw[0]) = f[0];
                r[19].ud[0] = sx(r[18].uw[0] << 1);
                r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                half(call, r[2].uw[0] + 0x6ba) = static_cast<uint16_t>(0);
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b8ae0)) // rand
                    return;
            L1b8ae0:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                r[18].ud[0] = sx(r[18].uw[0] << 4);
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x20) = f[0];
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b8b2c)) // rand
                    return;
            L1b8b2c:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[20], f[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x24) = f[0];
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b8b74)) // rand
                    return;
            L1b8b74:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                r[3].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[3].uw[0] + 0x28) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, r[3].uw[0] + 0x2c) = r[2].uw[0];
                if (call.callGuest(8, 0x1046f8, 0x1b8bc0)) // rand
                    return;
            L1b8bc0:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1b8bf4)) // fptosi
                    return;
            L1b8bf4:
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                half(call, r[2].uw[0] + 0x6fa) = static_cast<uint16_t>(r[3].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b8c10)) // rand
                    return;
            L1b8c10:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitInterval, call.ram, r[16].uw[0])));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1b8c48)) // fptosi
                    return;
            L1b8c48:
                r[3].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                goto L1b8c68;
            L1b8c58:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1b8c5c:
                r[3].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b8a04))
                        return;
                    goto L1b8a04;
                }
            }
        }
    L1b8c68:
        r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(CWeaponElement, active, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1b87c0, 0x1b8830, 0x1b88c0, 0x1b88f4, 0x1b87f4, 0x1b8a34, 0x1b8a88, 0x1b8ae0, 0x1b8b2c, 0x1b8b74,
               0x1b8bc0, 0x1b8bf4, 0x1b8c10, 0x1b8c48, 0x1b8a04);

    // CWeaponElement::Draw_Cold(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_ROUTINE(0x1b8ca0, "Draw_Cold__14CWeaponElementFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b8ce8: goto L1b8ce8;
        case 0x1b8cfc: goto L1b8cfc;
        case 0x1b8dbc: goto L1b8dbc;
        case 0x1b8e24: goto L1b8e24;
        case 0x1b8e4c: goto L1b8e4c;
        case 0x1b8d10: goto L1b8d10;
        default: break;
        }
        call.open(0x100, saves);
        r[21] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bc88;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b8ce8)) // CTextureManager::GetTexture
            return;
    L1b8ce8:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(DC_FIELD(CWeaponElement, anchor, call.ram, r[21].uw[0]));
        if (call.callGuest(8, 0x121830, 0x1b8cfc)) // sceVu0CopyVector
            return;
    L1b8cfc:
        r[3].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xec) = r[3].uw[0];
        r[17] = {};
        goto L1b8e50;
    L1b8d10:
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6fa)));
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
        r[20].ud[0] = sx(r[3].uw[0] + 0x520);
        f[1] = word(call, r[3].uw[0] + 0x520);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b8e4c;
        }
        f[1] = word(call, r[3].uw[0] + 0x420);
        f[0] = word(call, r[3].uw[0] + 0x4a0);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = DC_FIELD(CWeaponElement, sizeScale, call.ram, r[21].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(r[17].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        f[1] = word(call, r[2].uw[0] + 0x20);
        f[0] = word(call, call.sp() + 0xd0);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xe0) = f[0];
        f[1] = word(call, r[2].uw[0] + 0x24);
        f[0] = word(call, call.sp() + 0xd4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xe4) = f[0];
        f[1] = word(call, r[2].uw[0] + 0x28);
        f[0] = word(call, call.sp() + 0xd8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xe8) = f[0];
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fdiv(call.ctx, f[12], f[0]);
        r[19].ud[0] = sx(call.sp() + 0xc0);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[19];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1b8dbc)) // MGRotTransPers3DSprite
            return;
    L1b8dbc:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[19].uw[0]));
            r[22].ud[0] = sx(call.sp() + 0xa0);
            word(call, r[22].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x94));
            word(call, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x98));
            word(call, call.sp() + 0xa8) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x90));
            r[23].ud[0] = sx(call.sp() + 0xb0);
            word(call, r[23].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xc4));
            word(call, call.sp() + 0xb4) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
            word(call, call.sp() + 0xb8) = r[2].uw[0];
            r[2].ud[0] = 0xa0;
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            word(call, call.sp() + 0xf4) = r[18].uw[0];
            r[2].ud[0] = 0x30;
            word(call, call.sp() + 0xf8) = r[2].uw[0];
            word(call, call.sp() + 0xfc) = r[2].uw[0];
            f[12] = word(call, r[20].uw[0]);
            if (call.callGuest(8, 0x111140, 0x1b8e24)) // fptoui
                return;
        L1b8e24:
            r[4].ud[0] = 0;
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7].ud[0] = sx(call.sp() + 0x90);
            r[8] = r[22];
            r[9] = r[23];
            r[10] = r[19];
            r[11] = r[2];
            if (call.callGuest(8, 0x15d470, 0x1b8e4c)) // set3DSprite
                return;
        }
    L1b8e4c:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1b8e50:
        r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b8d10))
                return;
            goto L1b8d10;
        }
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1b8ca0, 0x1b8ce8, 0x1b8cfc, 0x1b8dbc, 0x1b8e24, 0x1b8e4c, 0x1b8d10);

    // CWeaponElement::Init_Wind(float *): it calls fptosi, fptodp, dpadd, dptofp, rand, sceVu0CopyVector,
    // sceVu0Normalize, sceVu0ScaleVector.
    DC_ROUTINE(0x1b8e90, "Init_Wind__14CWeaponElementFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b8ecc: goto L1b8ecc;
        case 0x1b8eec: goto L1b8eec;
        case 0x1b8f0c: goto L1b8f0c;
        case 0x1b8f38: goto L1b8f38;
        case 0x1b8f48: goto L1b8f48;
        case 0x1b8f54: goto L1b8f54;
        case 0x1b8f94: goto L1b8f94;
        case 0x1b8fc8: goto L1b8fc8;
        case 0x1b9020: goto L1b9020;
        case 0x1b907c: goto L1b907c;
        case 0x1b90c8: goto L1b90c8;
        case 0x1b9110: goto L1b9110;
        case 0x1b9168: goto L1b9168;
        case 0x1b9178: goto L1b9178;
        case 0x1b9180: goto L1b9180;
        case 0x1b91b4: goto L1b91b4;
        case 0x1b91bc: goto L1b91bc;
        case 0x1b9204: goto L1b9204;
        case 0x1b9240: goto L1b9240;
        case 0x1b9274: goto L1b9274;
        case 0x1b8fc0: goto L1b8fc0;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[20] = r[4];
        r[2].ud[0] = 0x41200000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[4].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b8ecc)) // fptosi
            return;
    L1b8ecc:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        DC_FIELD(CWeaponElement, count, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x41a00000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[20].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b8eec)) // fptosi
            return;
    L1b8eec:
        r[2].ud[0] = sx(r[2].uw[0] + 0xa);
        DC_FIELD(CWeaponElement, emitTime, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x40800000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[20].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b8f0c)) // fptosi
            return;
    L1b8f0c:
        r[3].ud[0] = 8;
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        DC_FIELD(CWeaponElement, emitInterval, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(CWeaponElement, emitWait, call.ram, r[20].uw[0]) = static_cast<uint16_t>(0);
        r[2].ud[0] = 4;
        DC_FIELD(CWeaponElement, cellTimer, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        f[1] = gpWord(call, -0x7c94);
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[20].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x111240, 0x1b8f38)) // fptodp
            return;
    L1b8f38:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7f98));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x1b8f48)) // dpadd
            return;
    L1b8f48:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1b8f54)) // dptofp
            return;
    L1b8f54:
        f[1] = DC_FIELD(CWeaponElement, spread, call.ram, r[20].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        DC_FIELD(CWeaponElement, spread, call.ram, r[20].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7f2c);
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[20].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7a78);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x3f000000;
        f[0] = r[3].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        DC_FIELD(CWeaponElement, sizeScale, call.ram, r[20].uw[0]) = f[0];
        r[4] = {};
        goto L1b8fa8;
    L1b8f94:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        word(call, r[3].uw[0] + 0x4a0) = 0;
        word(call, r[3].uw[0] + 0x520) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1b8fa8:
        r[3].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b8f94))
                return;
            goto L1b8f94;
        }
        r[16] = {};
        goto L1b928c;
    L1b8fc0:
        if (call.callGuest(8, 0x1046f8, 0x1b8fc8)) // rand
            return;
    L1b8fc8:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[17].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        word(call, r[3].uw[0] + 0x420) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x4a0) = r[2].uw[0];
        if (call.callGuest(8, 0x1046f8, 0x1b9020)) // rand
            return;
    L1b9020:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42400000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0] + 0x520) = f[0];
        r[19].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
        half(call, r[2].uw[0] + 0x6ba) = static_cast<uint16_t>(0);
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b907c)) // rand
            return;
    L1b907c:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[18].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0] + 0x20) = f[0];
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b90c8)) // rand
            return;
    L1b90c8:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0] + 0x24) = f[0];
        f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[20].uw[0]);
        if (call.callGuest(8, 0x1046f8, 0x1b9110)) // rand
            return;
    L1b9110:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[20]);
        r[3].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        word(call, r[3].uw[0] + 0x28) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[3].uw[0] + 0x2c) = r[2].uw[0];
        r[18].ud[0] = sx(r[3].uw[0] + 0x220);
        r[4] = r[18];
        r[5].ud[0] = sx(r[3].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x1b9168)) // sceVu0CopyVector
            return;
    L1b9168:
        r[4] = r[18];
        r[5] = r[18];
        if (call.callGuest(8, 0x121648, 0x1b9178)) // sceVu0Normalize
            return;
    L1b9178:
        if (call.callGuest(8, 0x1046f8, 0x1b9180)) // rand
            return;
    L1b9180:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7d70);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[4] = r[18];
        r[5] = r[18];
        if (call.callGuest(8, 0x1217e8, 0x1b91b4)) // sceVu0ScaleVector
            return;
    L1b91b4:
        if (call.callGuest(8, 0x1046f8, 0x1b91bc)) // rand
            return;
    L1b91bc:
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[2] = gpWord(call, -0x7bbc);
        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0] + 0x5b4) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1b9204)) // rand
            return;
    L1b9204:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7a74);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7a70);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        word(call, r[2].uw[0] + 0x634) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1b9240)) // rand
            return;
    L1b9240:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b9274)) // fptosi
            return;
    L1b9274:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
        half(call, r[3].uw[0] + 0x6fa) = static_cast<uint16_t>(r[4].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1b928c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, count, call.ram, r[20].uw[0])));
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b8fc0))
                return;
            goto L1b8fc0;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1b8e90, 0x1b8ecc, 0x1b8eec, 0x1b8f0c, 0x1b8f38, 0x1b8f48, 0x1b8f54, 0x1b8f94, 0x1b8fc8, 0x1b9020,
               0x1b907c, 0x1b90c8, 0x1b9110, 0x1b9168, 0x1b9178, 0x1b9180, 0x1b91b4, 0x1b91bc, 0x1b9204, 0x1b9240,
               0x1b9274, 0x1b8fc0);

    // CWeaponElement::Step_Wind(): it calls rand, fptosi, sceVu0CopyVector, sceVu0Normalize, sceVu0ScaleVector.
    DC_ROUTINE(0x1b92d0, "Step_Wind__14CWeaponElementFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b93d8: goto L1b93d8;
        case 0x1b940c: goto L1b940c;
        case 0x1b9304: goto L1b9304;
        case 0x1b952c: goto L1b952c;
        case 0x1b9580: goto L1b9580;
        case 0x1b95d8: goto L1b95d8;
        case 0x1b9624: goto L1b9624;
        case 0x1b966c: goto L1b966c;
        case 0x1b96c4: goto L1b96c4;
        case 0x1b96d4: goto L1b96d4;
        case 0x1b96dc: goto L1b96dc;
        case 0x1b9710: goto L1b9710;
        case 0x1b9718: goto L1b9718;
        case 0x1b9760: goto L1b9760;
        case 0x1b979c: goto L1b979c;
        case 0x1b97d0: goto L1b97d0;
        case 0x1b97ec: goto L1b97ec;
        case 0x1b9824: goto L1b9824;
        case 0x1b94fc: goto L1b94fc;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[17] = {};
        r[18] = {};
        goto L1b9498;
    L1b9304:
        r[20].ud[0] = sx(r[18].uw[0] << 2);
        r[3].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x520);
        f[0] = word(call, r[3].uw[0] + 0x520);
        f[2] = 0;
        {
            const bool c = bozo::ps2f::le(f[0], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L1b9338;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        goto L1b9494;
    L1b9338:
        r[19].ud[0] = sx(r[18].uw[0] << 1);
        r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + 0x6ba);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6ba)));
        if (r[3].ud[0] != 0)
        {
            f[1] = word(call, r[4].uw[0]);
            r[3].ud[0] = 0x40800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[4].uw[0]) = f[0];
            {
                const bool c = bozo::ps2f::le(f[0], f[2]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b93c0;
            }
            word(call, r[4].uw[0]) = 0;
        }
        else
        {
            f[1] = word(call, r[4].uw[0]);
            r[3].ud[0] = 0x42000000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[4].uw[0]) = f[1];
            r[3].ud[0] = 0x43000000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1b93c0;
            }
            r[3].ud[0] = 1;
            half(call, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L1b93c0:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        r[3].ud[0] = 4;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x1046f8, 0x1b93d8)) // rand
                return;
        L1b93d8:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40a00000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1b940c)) // fptosi
                return;
        L1b940c:
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
            half(call, r[3].uw[0] + 0x6fa) = static_cast<uint16_t>(r[4].uw[0]);
        }
        r[3].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
        f[1] = word(call, r[3].uw[0] + 0x634);
        r[4].ud[0] = sx(r[3].uw[0] + 0x5b4);
        f[0] = word(call, r[3].uw[0] + 0x5b4);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x5b4) = f[1];
        f[0] = gpWord(call, -0x7bbc);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b945c;
        }
        f[1] = word(call, r[4].uw[0]);
        f[0] = gpWord(call, -0x7a5c);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0]) = f[0];
    L1b945c:
        r[3].ud[0] = sx(r[18].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        f[1] = word(call, r[3].uw[0] + 0x220);
        f[0] = word(call, r[3].uw[0] + 0x20);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x20) = f[0];
        f[1] = word(call, r[3].uw[0] + 0x24);
        f[0] = gpWord(call, -0x7ae4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0] + 0x24) = f[0];
        f[1] = word(call, r[3].uw[0] + 0x228);
        f[0] = word(call, r[3].uw[0] + 0x28);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x28) = f[0];
    L1b9494:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1b9498:
        r[3].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b9304))
                return;
            goto L1b9304;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 4;
            DC_FIELD(CWeaponElement, cellTimer, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitTime, call.ram, r[16].uw[0])));
        if (sd(r[3].ud[0]) > 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            DC_FIELD(CWeaponElement, emitTime, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0])));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[18] = {};
                goto L1b9838;
            L1b94fc:
                r[19].ud[0] = sx(r[18].uw[0] << 2);
                r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                r[20].ud[0] = sx(r[3].uw[0] + 0x520);
                f[1] = word(call, r[3].uw[0] + 0x520);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::eq(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1b9834;
                }
                if (call.callGuest(8, 0x1046f8, 0x1b952c)) // rand
                    return;
            L1b952c:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40800000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                r[3].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                word(call, r[3].uw[0] + 0x420) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, r[3].uw[0] + 0x4a0) = r[2].uw[0];
                if (call.callGuest(8, 0x1046f8, 0x1b9580)) // rand
                    return;
            L1b9580:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x42400000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[20].uw[0]) = f[0];
                r[20].ud[0] = sx(r[18].uw[0] << 1);
                r[2].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                half(call, r[2].uw[0] + 0x6ba) = static_cast<uint16_t>(0);
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b95d8)) // rand
                    return;
            L1b95d8:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                r[18].ud[0] = sx(r[18].uw[0] << 4);
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x20) = f[0];
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b9624)) // rand
                    return;
            L1b9624:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x24) = f[0];
                f[20] = DC_FIELD(CWeaponElement, spread, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b966c)) // rand
                    return;
            L1b966c:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                r[3].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
                word(call, r[3].uw[0] + 0x28) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, r[3].uw[0] + 0x2c) = r[2].uw[0];
                r[18].ud[0] = sx(r[3].uw[0] + 0x220);
                r[4] = r[18];
                r[5].ud[0] = sx(r[3].uw[0] + 0x20);
                if (call.callGuest(8, 0x121830, 0x1b96c4)) // sceVu0CopyVector
                    return;
            L1b96c4:
                r[4] = r[18];
                r[5] = r[18];
                if (call.callGuest(8, 0x121648, 0x1b96d4)) // sceVu0Normalize
                    return;
            L1b96d4:
                if (call.callGuest(8, 0x1046f8, 0x1b96dc)) // rand
                    return;
            L1b96dc:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7d70);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4] = r[18];
                r[5] = r[18];
                if (call.callGuest(8, 0x1217e8, 0x1b9710)) // sceVu0ScaleVector
                    return;
            L1b9710:
                if (call.callGuest(8, 0x1046f8, 0x1b9718)) // rand
                    return;
            L1b9718:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[2] = gpWord(call, -0x7bbc);
                f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[2]);
                r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x5b4) = f[0];
                if (call.callGuest(8, 0x1046f8, 0x1b9760)) // rand
                    return;
            L1b9760:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7a74);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = gpWord(call, -0x7a70);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                r[2].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
                word(call, r[2].uw[0] + 0x634) = f[0];
                if (call.callGuest(8, 0x1046f8, 0x1b979c)) // rand
                    return;
            L1b979c:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1b97d0)) // fptosi
                    return;
            L1b97d0:
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
                half(call, r[2].uw[0] + 0x6fa) = static_cast<uint16_t>(r[3].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1b97ec)) // rand
                    return;
            L1b97ec:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, emitInterval, call.ram, r[16].uw[0])));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1b9824)) // fptosi
                    return;
            L1b9824:
                r[3].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CWeaponElement, emitWait, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                goto L1b9844;
            L1b9834:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1b9838:
                r[3].ud[0] = sd(r[18].ud[0]) < 32 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b94fc))
                        return;
                    goto L1b94fc;
                }
            }
        }
    L1b9844:
        r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            DC_FIELD(CWeaponElement, active, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1b92d0, 0x1b93d8, 0x1b940c, 0x1b9304, 0x1b952c, 0x1b9580, 0x1b95d8, 0x1b9624, 0x1b966c, 0x1b96c4,
               0x1b96d4, 0x1b96dc, 0x1b9710, 0x1b9718, 0x1b9760, 0x1b979c, 0x1b97d0, 0x1b97ec, 0x1b9824, 0x1b94fc);
}
