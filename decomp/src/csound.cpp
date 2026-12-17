// The sound driver's EE side (CSound, the original's sound.cpp): its start (Init) and its frame (Step). What it keeps
// in globals (the IOP buffer ezMidi gave it, a first-call flag, two words it clears) left guest RAM for the native
// world (world.h: csound...); these two are its only readers and writers. The CSound object, the MIDI stream's
// tables (0x1CE7570..) and the channels' fades (0x1CE8240..) stay in guest memory.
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
        constexpr uint32_t kPrintf = 0x104698, kEzMidiInit = 0x147970, kSetSpu = 0x143d70, kEzMidi = 0x147a00,
                           kFlushCache = 0x118888, kMsInInit = 0x11f168, kFptosi = 0x1110b0, kSetVol = 0x146960,
                           kTransToIOP = 0x147ae0;
        constexpr uint32_t kStream = 0x1ce7570, kBlocks = 0x1ce7600;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }

        // A channel's fade (Step): its flag, the target volume (an int) at + 4, the volume at + 8, the step at + 0xC;
        // the channel SetVol gets, and the two calls' return sites.
        struct Fade
        {
            uint32_t flag;
            uint32_t channel;
            uint32_t converted, set;
        };
        constexpr Fade kFadeList[] = {
            {0x1ce829c, 0, 0x146028, 0x14603c}, {0x1ce839c, 1, 0x146130, 0x146144},
            {0x1ce849c, 2, 0x146238, 0x14624c}, {0x1ce832c, 0xf, 0x146340, 0x146354},
            {0x1ce84ac, 0xe, 0x146448, 0x14645c}, {0x1ce842c, 0xa, 0x146550, 0x146564},
            {0x1ce852c, 0xd, 0x146658, 0x14666c}, {0x1ce85ac, 0xc, 0x146760, 0x146774},
            {0x1ce862c, 0xb, 0x146868, 0x14687c}};
        constexpr int kFadeCount = sizeof(kFadeList) / sizeof(kFadeList[0]);

        // A channel's state Init sets (from 0x1CE8240): three words of the one before it cleared (none for the
        // first), then its own: a word cleared, its size, ten cleared (the loop's head).
        struct Channel
        {
            uint32_t clear; // the earlier channel's (+ 0, + 4, + 0x14), or 0
            uint32_t base;
            uint32_t size;
            uint32_t head;
        };
        constexpr Channel kChannels[] = {
            {0, 0x1ce8240, 0x5010, 0x144f20}, {0x1ce8298, 0x1ce82c0, 0x7d010, 0x144f80},
            {0x1ce8318, 0x1ce8340, 0x7d010, 0x144fe0}, {0x1ce8398, 0x1ce8440, 0x16e900, 0x145040},
            {0x1ce8498, 0x1ce83c0, 0x16e900, 0x1450a0}, {0x1ce8418, 0x1ce84c0, 0x16e900, 0x145100},
            {0x1ce8518, 0x1ce8540, 0x18ae20, 0x145160}, {0x1ce8598, 0x1ce85c0, 0x1b6d40, 0x1451c0}};
        constexpr int kChannelCount = sizeof(kChannels) / sizeof(kChannels[0]);
        constexpr uint32_t kLastClear = 0x1ce8618;
    }

    // int CSound::Init(int, int, int, int): the driver started (ezMidiInit, set_spu with the four), its IOP buffer
    // taken once (ezMidi(0x8010, 0x4000)), the MIDI stream's six blocks (0x200 bytes each) and the channels' states
    // set; 1 when sceMSIn_Init fails, else 0. s3..s0 the four.
    DC_ROUTINE(0x144d60, "Init__6CSoundFiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
            {16, 0}};
        int stage = 0;
        switch (call.from)
        {
        case 0x144db0: goto said;
        case 0x144db8: goto midiStarted;
        case 0x144dd0: goto spuSet;
        case 0x144dec: goto bufferTaken;
        case 0x144df8: goto flushed;
        case 0x144e0c: goto stream;
        case 0x144e78: goto block;
        case 0x144ed8: goto streamStarted;
        case 0x144ef0: goto failSaid;
        default:
            for (int i = 0; i < kChannelCount; ++i)
                if (call.from == kChannels[i].head)
                {
                    stage = i;
                    goto channelWord;
                }
            break;
        }
        call.open(0x50, saves);
        r[19] = r[5], r[18] = r[6], r[17] = r[7], r[16] = r[8];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.csoundStarted)));
        if (r[2].ud[0] == 0)
        {
            w.csoundFirstWord = 0;
            r[2].ud[0] = 1;
            w.csoundStarted = 1;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x299890);
        if (call.callGuest(8, kPrintf, 0x144db0))
            return;
    said:
        if (call.callGuest(8, kEzMidiInit, 0x144db8))
            return;
    midiStarted:
        r[4] = r[19], r[5] = r[18], r[6] = r[17], r[7] = r[16];
        if (call.callGuest(8, kSetSpu, 0x144dd0))
            return;
    spuSet:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.csoundIopBuffer));
        if (r[2].ud[0] != 0)
            goto stream;
        r[4].ud[0] = 0x8010;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, kEzMidi, 0x144dec))
            return;
    bufferTaken:
        w.csoundIopBuffer = static_cast<int32_t>(r[2].uw[0]);
        if (call.callGuest(8, kFlushCache, 0x144df8))
            return;
    flushed:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x2998b0);
        r[5].ud[0] = sx(static_cast<uint32_t>(w.csoundIopBuffer));
        if (call.callGuest(8, kPrintf, 0x144e0c))
            return;
    stream:
        // The MIDI stream's header (0x1CE7570): 2, its first table (0x1CE7590: 0, 0, 6, the blocks' table).
        r[1].ud[0] = 0x1ce0000;
        word(call, kStream + 0x10) = 0;
        word(call, kStream + 0xc) = 0;
        word(call, kStream + 8) = 0;
        r[2].ud[0] = 2;
        word(call, kStream) = 2;
        r[2].ud[0] = sx(kStream + 0x20);
        word(call, kStream + 4) = r[2].uw[0];
        word(call, kStream + 0x20) = 0;
        word(call, kStream + 0x24) = 0;
        r[2].ud[0] = 6;
        word(call, kStream + 0x28) = 6;
        r[2].ud[0] = sx(kStream + 0x30);
        word(call, kStream + 0x2c) = r[2].uw[0];
        r[2] = r[0];
        for (;;)
        {
            r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x144e78))
                return;
        block:
            // Block i: (0, its 0x200 bytes at 0x1CE7600 + i * 0x200), the block's size 0x200 and 0.
            r[5].ud[0] = sx(r[2].uw[0] << 3);
            r[3].ud[0] = sx(kStream + 0x30 + r[5].uw[0]);
            word(call, r[3].uw[0]) = 0;
            r[4].ud[0] = sx(r[2].uw[0] << 9);
            r[3].ud[0] = sx(kBlocks);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(kStream + 0x34 + r[5].uw[0]);
            word(call, r[3].uw[0]) = r[4].uw[0];
            r[3].ud[0] = 0x200;
            word(call, r[4].uw[0]) = 0x200;
            word(call, r[4].uw[0] + 4) = 0;
            r[2].ud[0] = sx(r[2].uw[0] + 1);
        }
        r[2].ud[0] = 0x1ce0000;
        r[4].ud[0] = sx(kStream);
        if (call.callGuest(8, kMsInInit, 0x144ed8))
            return;
    streamStarted:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x2998d0);
            if (call.callGuest(8, kPrintf, 0x144ef0))
                return;
        failSaid:
            r[2].ud[0] = 1;
            goto out;
        }
        w.csoundClearedWord = 0;
        for (stage = 0; stage < kChannelCount; ++stage)
        {
            {
                const Channel &c = kChannels[stage];
                r[1].ud[0] = 0x1cf0000;
                if (c.clear != 0)
                {
                    word(call, c.clear) = 0;
                    word(call, c.clear + 4) = 0;
                    word(call, c.clear + 0x14) = 0;
                }
                word(call, c.base) = 0;
                r[2].ud[0] = sx(c.size);
                word(call, c.base + 4) = c.size;
                r[2] = r[0];
            }
            for (;;)
            {
                r[3].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, kChannels[stage].head))
                    return;
            channelWord:
                r[4].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(kChannels[stage].base + 8);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[3].uw[0]) = 0;
                r[2].ud[0] = sx(r[2].uw[0] + 1);
            }
        }
        r[1].ud[0] = 0x1cf0000;
        word(call, kLastClear) = 0;
        word(call, kLastClear + 4) = 0;
        word(call, kLastClear + 0x14) = 0;
        r[2] = r[0];
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x144d60, 0x144db0, 0x144db8, 0x144dd0, 0x144dec, 0x144df8, 0x144e0c, 0x144e78, 0x144ed8, 0x144ef0,
        0x144f20, 0x144f80, 0x144fe0, 0x145040, 0x1450a0, 0x145100, 0x145160, 0x1451c0);

    // void CSound::Step(): each channel fading moved a step toward its target (stopped there: the flag cleared) and
    // its volume set (SetVol(this, channel, (int) volume)); then the MIDI stream's blocks with data sent to the IOP
    // buffer (ezTransToIOP, 0x200 bytes each; a failure printed) and emptied. s0 this; s1 the block's count.
    DC_ROUTINE(0x145f20, "Step__6CSoundFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto cond = [&](bool c) { call.leaveCondition(c); return c; };
        int i = 0;
        switch (call.from)
        {
        case 0x146888: goto block;
        case 0x1468bc: goto sent;
        case 0x1468d8: goto emptied;
        default:
            for (i = 0; i < kFadeCount; ++i)
            {
                if (call.from == kFadeList[i].converted)
                    goto converted;
                if (call.from == kFadeList[i].set)
                    goto set;
            }
            break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        for (i = 0; i < kFadeCount; ++i)
        {
            {
                const uint32_t a = kFadeList[i].flag;
                r[1].ud[0] = 0x1cf0000;
                r[3].ud[0] = sx(word(call, a));
                if (r[3].ud[0] == 0)
                    continue;
                f[1] = word(call, a + 8);
                f[0] = word(call, a + 0xc);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, a + 8) = f[0];
                // Rising: at or past the target, there.
                f[1] = word(call, a + 0xc);
                f[0] = 0;
                if (!cond(bozo::ps2f::le(f[1], f[0])))
                {
                    f[1] = word(call, a + 8);
                    r[2].ud[0] = sx(word(call, a + 4));
                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                    if (!cond(bozo::ps2f::le(f[1], f[0])))
                    {
                        word(call, a + 8) = f[0];
                        word(call, a) = 0;
                    }
                }
                // Falling: below it, there.
                f[1] = word(call, a + 0xc);
                f[0] = 0;
                if (cond(bozo::ps2f::lt(f[1], f[0])))
                {
                    f[1] = word(call, a + 8);
                    r[2].ud[0] = sx(word(call, a + 4));
                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                    if (cond(bozo::ps2f::lt(f[1], f[0])))
                    {
                        word(call, a + 8) = f[0];
                        word(call, a) = 0;
                    }
                }
                f[12] = word(call, a + 8);
            }
            if (call.callGuest(8, kFptosi, kFadeList[i].converted))
                return;
        converted:
            r[4] = r[16];
            if (kFadeList[i].channel == 0)
                r[5] = r[0];
            else
                r[5].ud[0] = kFadeList[i].channel;
            r[6] = r[2];
            if (call.callGuest(8, kSetVol, kFadeList[i].set))
                return;
        set:;
        }
        r[16] = r[0];
        for (;;)
        {
            r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x146888))
                return;
        block:
            r[4].ud[0] = sx(r[16].uw[0] << 9);
            r[3].ud[0] = sx(kBlocks);
            r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[17].ud[0] = sx(r[5].uw[0] + 4);
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 4));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(w.csoundIopBuffer));
                r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[6].ud[0] = 0x200;
                if (call.callGuest(8, kTransToIOP, 0x1468bc))
                    return;
            sent:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = sx(0x2999f0);
                    r[5].ud[0] = sx(word(call, r[17].uw[0]));
                    if (call.callGuest(8, kPrintf, 0x1468d8))
                        return;
                }
            }
        emptied:
            word(call, r[17].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x145f20, 0x146028, 0x14603c, 0x146130, 0x146144, 0x146238, 0x14624c, 0x146340, 0x146354, 0x146448,
        0x14645c, 0x146550, 0x146564, 0x146658, 0x14666c, 0x146760, 0x146774, 0x146868, 0x14687c, 0x146888, 0x1468bc,
        0x1468d8);
}
