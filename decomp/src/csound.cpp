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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }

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

    // int CSound::SE_Play(int, int, int): a sound effect played (its table entry's volume and pan).
    DC_ROUTINE(0x1457c0, "SE_Play__6CSoundFiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x145810: goto L145810;
        default: break;
        }
        call.open(0x10, saves);
        r[11] = r[7];
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce9f50;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce9f51;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce9f52;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[10].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[8].ud[0] = 0x40;
        r[9].ud[0] = 0x7f;
        if (call.callGuest(8, 0x1455f0, 0x145810)) // CSound::SE_Play
            return;
    L145810:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1457c0, 0x145810);

    // int CSound::SQ_Play(int, int): a sequence played.
    DC_ROUTINE(0x145220, "SQ_Play__6CSoundFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1452b8: goto L1452b8;
        case 0x145318: goto L145318;
        case 0x145378: goto L145378;
        case 0x145394: goto L145394;
        case 0x1453a4: goto L1453a4;
        case 0x1453b4: goto L1453b4;
        case 0x1453c4: goto L1453c4;
        case 0x1453d4: goto L1453d4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[2].ud[0] = 2;
        if (r[17].ud[0] == r[2].ud[0])
            goto L145320;
        r[2].ud[0] = 1;
        if (r[17].ud[0] == r[2].ud[0])
            goto L1452c0;
        if (r[17].ud[0] == 0)
            goto L145260;
        goto L145380;
    L145260:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8298));
        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1452a4;
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8248;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8270;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[18].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        goto L145380;
    L1452a4:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2998f0;
        r[5] = r[6];
        if (call.callGuest(8, 0x104698, 0x1452b8)) // printf
            return;
    L1452b8:
        goto L1453d4;
    L1452c0:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8398));
        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L145304;
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8348;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8370;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[18].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        goto L145380;
    L145304:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2998f0;
        r[5] = r[6];
        if (call.callGuest(8, 0x104698, 0x145318)) // printf
            return;
    L145318:
        goto L1453d4;
    L145320:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8498));
        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L145364;
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8448;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8470;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[18].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        goto L145380;
    L145364:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2998f0;
        r[5] = r[6];
        if (call.callGuest(8, 0x104698, 0x145378)) // printf
            return;
    L145378:
        goto L1453d4;
    L145380:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x299930;
        r[5] = r[17];
        if (call.callGuest(8, 0x104698, 0x145394)) // printf
            return;
    L145394:
        r[4].ud[0] = sx(r[17].uw[0] + 0x40);
        r[5] = r[16];
        if (call.callGuest(8, 0x147a00, 0x1453a4)) // ezMidi
            return;
    L1453a4:
        r[4].ud[0] = sx(r[17].uw[0] + 0xb0);
        r[5] = r[18];
        if (call.callGuest(8, 0x147a00, 0x1453b4)) // ezMidi
            return;
    L1453b4:
        r[4].ud[0] = sx(r[17].uw[0] + 0x30);
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x1453c4)) // ezMidi
            return;
    L1453c4:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x147a00, 0x1453d4)) // ezMidi
            return;
    L1453d4:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x145220, 0x1452b8, 0x145318, 0x145378, 0x145394, 0x1453a4, 0x1453b4, 0x1453c4, 0x1453d4);

    // int CSound::LoadSoundFileFromPack(char *, unsigned int *): a sound file found in its pack and loaded.
    DC_ROUTINE(0x1440d0, "LoadSoundFileFromPack__6CSoundFPcPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14410c: goto L14410c;
        case 0x144120: goto L144120;
        case 0x144130: goto L144130;
        case 0x144158: goto L144158;
        case 0x144174: goto L144174;
        case 0x14418c: goto L14418c;
        case 0x1441a8: goto L1441a8;
        case 0x1441cc: goto L1441cc;
        case 0x1441ec: goto L1441ec;
        case 0x144200: goto L144200;
        case 0x144230: goto L144230;
        case 0x14420c: goto L14420c;
        case 0x1442c4: goto L1442c4;
        case 0x1442e0: goto L1442e0;
        case 0x144300: goto L144300;
        case 0x144314: goto L144314;
        case 0x144344: goto L144344;
        case 0x144320: goto L144320;
        case 0x1443d8: goto L1443d8;
        case 0x1443f4: goto L1443f4;
        case 0x144414: goto L144414;
        case 0x144428: goto L144428;
        case 0x144458: goto L144458;
        case 0x144434: goto L144434;
        case 0x1444ec: goto L1444ec;
        case 0x144508: goto L144508;
        case 0x14452c: goto L14452c;
        case 0x144550: goto L144550;
        case 0x144568: goto L144568;
        case 0x144580: goto L144580;
        case 0x14459c: goto L14459c;
        case 0x1445b8: goto L1445b8;
        case 0x1445d4: goto L1445d4;
        case 0x1445f4: goto L1445f4;
        case 0x14460c: goto L14460c;
        case 0x144624: goto L144624;
        case 0x144640: goto L144640;
        case 0x14465c: goto L14465c;
        case 0x144678: goto L144678;
        case 0x14469c: goto L14469c;
        case 0x1446b4: goto L1446b4;
        case 0x1446cc: goto L1446cc;
        case 0x1446e8: goto L1446e8;
        case 0x144704: goto L144704;
        case 0x144720: goto L144720;
        case 0x144744: goto L144744;
        case 0x14475c: goto L14475c;
        case 0x144774: goto L144774;
        case 0x144790: goto L144790;
        case 0x1447ac: goto L1447ac;
        case 0x1447c8: goto L1447c8;
        case 0x1447ec: goto L1447ec;
        case 0x144804: goto L144804;
        case 0x14481c: goto L14481c;
        case 0x144838: goto L144838;
        case 0x144854: goto L144854;
        case 0x144870: goto L144870;
        case 0x144894: goto L144894;
        case 0x1448ac: goto L1448ac;
        case 0x1448c4: goto L1448c4;
        case 0x1448e0: goto L1448e0;
        case 0x1448fc: goto L1448fc;
        case 0x144918: goto L144918;
        case 0x14493c: goto L14493c;
        case 0x144954: goto L144954;
        case 0x14496c: goto L14496c;
        case 0x144988: goto L144988;
        case 0x1449a4: goto L1449a4;
        case 0x1449c0: goto L1449c0;
        case 0x1449e4: goto L1449e4;
        case 0x1449fc: goto L1449fc;
        case 0x144a14: goto L144a14;
        case 0x144a30: goto L144a30;
        case 0x144a4c: goto L144a4c;
        case 0x144a5c: goto L144a5c;
        case 0x14413c: goto L14413c;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[16] = r[5];
        r[17] = r[6];
        r[3].ud[0] = sx(call.sp() + 0x4c);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7950))));
        half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2997a8;
        if (call.callGuest(8, 0x104698, 0x14410c)) // printf
            return;
    L14410c:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x144120)) // GetPackFile
            return;
    L144120:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x4c);
        if (call.callGuest(8, 0x106a88, 0x144130)) // strtok
            return;
    L144130:
        r[16] = r[2];
        goto L144a60;
    L14413c:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece40;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2997c0;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x144158)) // strncpy
            return;
    L144158:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2997c0;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x144174)) // strncpy
            return;
    L144174:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece40;
        r[5] = r[16];
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x14418c)) // strncpy
            return;
    L14418c:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece46;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2997e8;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x1057b8, 0x1441a8)) // strncmp
            return;
    L1441a8:
        if (r[2].ud[0] != 0)
            goto L1444ec;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2997f0;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x1441cc)) // strncmp
            return;
    L1441cc:
        if (r[2].ud[0] != 0)
            goto L1442c4;
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x1441ec)) // GetPackFile
            return;
    L1441ec:
        r[4] = r[18];
        r[5] = r[2];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        if (call.callGuest(8, 0x147730, 0x144200)) // CSound::LoadSeq_A
            return;
    L144200:
        r[16] = {};
        goto L14423c;
    L14420c:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8640;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x1057b8, 0x144230)) // strncmp
            return;
    L144230:
        if (r[2].ud[0] == 0)
            goto L144250;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L14423c:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce9f40));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14420c))
                return;
            goto L14420c;
        }
    L144250:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce9f40));
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1442ac;
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8640;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8298));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8270;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8298));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1cf0000;
        word(call, 0x1ce8298) = r[2].uw[0];
        goto L1442c4;
    L1442ac:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x299800;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        if (call.callGuest(8, 0x104698, 0x1442c4)) // printf
            return;
    L1442c4:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299840;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x1442e0)) // strncmp
            return;
    L1442e0:
        if (r[2].ud[0] != 0)
            goto L1443d8;
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x144300)) // GetPackFile
            return;
    L144300:
        r[4] = r[18];
        r[5] = r[2];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        if (call.callGuest(8, 0x1477f0, 0x144314)) // CSound::LoadSeq_E
            return;
    L144314:
        r[16] = {};
        goto L144350;
    L144320:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8640;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x1057b8, 0x144344)) // strncmp
            return;
    L144344:
        if (r[2].ud[0] == 0)
            goto L144364;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L144350:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce9f40));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x144320))
                return;
            goto L144320;
        }
    L144364:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce9f40));
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1443c0;
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8640;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8398));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8370;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8398));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1cf0000;
        word(call, 0x1ce8398) = r[2].uw[0];
        goto L1443d8;
    L1443c0:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x299800;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        if (call.callGuest(8, 0x104698, 0x1443d8)) // printf
            return;
    L1443d8:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299848;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x1443f4)) // strncmp
            return;
    L1443f4:
        if (r[2].ud[0] != 0)
            goto L1444ec;
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x144414)) // GetPackFile
            return;
    L144414:
        r[4] = r[18];
        r[5] = r[2];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        if (call.callGuest(8, 0x1478b0, 0x144428)) // CSound::LoadSeq_I
            return;
    L144428:
        r[16] = {};
        goto L144464;
    L144434:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8640;
        r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x1057b8, 0x144458)) // strncmp
            return;
    L144458:
        if (r[2].ud[0] == 0)
            goto L144478;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L144464:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce9f40));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x144434))
                return;
            goto L144434;
        }
    L144478:
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce9f40));
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1444d4;
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8640;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8498));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1cf0000;
        r[2].ud[0] = 0x1ce8470;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce8498));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1cf0000;
        word(call, 0x1ce8498) = r[2].uw[0];
        goto L1444ec;
    L1444d4:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x299800;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        if (call.callGuest(8, 0x104698, 0x1444ec)) // printf
            return;
    L1444ec:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece46;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299850;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x1057b8, 0x144508)) // strncmp
            return;
    L144508:
        if (r[2].ud[0] != 0)
            goto L144a4c;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x2997f0;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x14452c)) // strncmp
            return;
    L14452c:
        if (r[2].ud[0] != 0)
            goto L1445b8;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x144550)) // strncpy
            return;
    L144550:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x144568)) // strcpy
            return;
    L144568:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x144580)) // GetPackFile
            return;
    L144580:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x14459c)) // GetPackFile
            return;
    L14459c:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x1469c0, 0x1445b8)) // CSound::LoadHdBd_A
            return;
    L1445b8:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299860;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x1445d4)) // strncmp
            return;
    L1445d4:
        if (r[2].ud[0] != 0)
            goto L14465c;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        if (call.callGuest(8, 0x105568, 0x1445f4)) // strcpy
            return;
    L1445f4:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x14460c)) // strcpy
            return;
    L14460c:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x144624)) // GetPackFile
            return;
    L144624:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x144640)) // GetPackFile
            return;
    L144640:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x146b40, 0x14465c)) // CSound::LoadHdBd_C
            return;
    L14465c:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299840;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x144678)) // strncmp
            return;
    L144678:
        if (r[2].ud[0] != 0)
            goto L144704;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x14469c)) // strncpy
            return;
    L14469c:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x1446b4)) // strcpy
            return;
    L1446b4:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x1446cc)) // GetPackFile
            return;
    L1446cc:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x1446e8)) // GetPackFile
            return;
    L1446e8:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x146d70, 0x144704)) // CSound::LoadHdBd_E
            return;
    L144704:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299848;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x144720)) // strncmp
            return;
    L144720:
        if (r[2].ud[0] != 0)
            goto L1447ac;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x144744)) // strncpy
            return;
    L144744:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x14475c)) // strcpy
            return;
    L14475c:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x144774)) // GetPackFile
            return;
    L144774:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x144790)) // GetPackFile
            return;
    L144790:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x147070, 0x1447ac)) // CSound::LoadHdBd_I
            return;
    L1447ac:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299868;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x1447c8)) // strncmp
            return;
    L1447c8:
        if (r[2].ud[0] != 0)
            goto L144854;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x1447ec)) // strncpy
            return;
    L1447ec:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x144804)) // strcpy
            return;
    L144804:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x14481c)) // GetPackFile
            return;
    L14481c:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x144838)) // GetPackFile
            return;
    L144838:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x146ef0, 0x144854)) // CSound::LoadHdBd_G
            return;
    L144854:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299870;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x144870)) // strncmp
            return;
    L144870:
        if (r[2].ud[0] != 0)
            goto L1448fc;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x144894)) // strncpy
            return;
    L144894:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x1448ac)) // strcpy
            return;
    L1448ac:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x1448c4)) // GetPackFile
            return;
    L1448c4:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x1448e0)) // GetPackFile
            return;
    L1448e0:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x1472e0, 0x1448fc)) // CSound::LoadHdBd_M
            return;
    L1448fc:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299878;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x144918)) // strncmp
            return;
    L144918:
        if (r[2].ud[0] != 0)
            goto L1449a4;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x14493c)) // strncpy
            return;
    L14493c:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x144954)) // strcpy
            return;
    L144954:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x14496c)) // GetPackFile
            return;
    L14496c:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x144988)) // GetPackFile
            return;
    L144988:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x147450, 0x1449a4)) // CSound::LoadHdBd_Q
            return;
    L1449a4:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece45;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299880;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x1057b8, 0x1449c0)) // strncmp
            return;
    L1449c0:
        if (r[2].ud[0] != 0)
            goto L144a4c;
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece60;
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x1449e4)) // strncpy
            return;
    L1449e4:
        r[2].ud[0] = 0x1cf0000;
        r[4].ud[0] = 0x1cece67;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299858;
        if (call.callGuest(8, 0x105568, 0x1449fc)) // strcpy
            return;
    L1449fc:
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece40;
        r[6].ud[0] = sx(call.sp() + 0x44);
        if (call.callGuest(8, 0x13f720, 0x144a14)) // GetPackFile
            return;
    L144a14:
        r[16] = r[2];
        r[4] = r[17];
        r[2].ud[0] = 0x1cf0000;
        r[5].ud[0] = 0x1cece60;
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x13f720, 0x144a30)) // GetPackFile
            return;
    L144a30:
        r[4] = r[18];
        r[5] = r[16];
        r[6].ud[0] = sx(word(call, call.sp() + 0x44));
        r[7] = r[2];
        r[8].ud[0] = sx(word(call, call.sp() + 0x48));
        if (call.callGuest(8, 0x1475c0, 0x144a4c)) // CSound::LoadHdBd_S
            return;
    L144a4c:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x4c);
        if (call.callGuest(8, 0x106a88, 0x144a5c)) // strtok
            return;
    L144a5c:
        r[16] = r[2];
    L144a60:
        if (r[16].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14413c))
                return;
            goto L14413c;
        }
        r[2] = {};
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1440d0, 0x14410c, 0x144120, 0x144130, 0x144158, 0x144174, 0x14418c, 0x1441a8, 0x1441cc, 0x1441ec,
               0x144200, 0x144230, 0x14420c, 0x1442c4, 0x1442e0, 0x144300, 0x144314, 0x144344, 0x144320, 0x1443d8,
               0x1443f4, 0x144414, 0x144428, 0x144458, 0x144434, 0x1444ec, 0x144508, 0x14452c, 0x144550, 0x144568,
               0x144580, 0x14459c, 0x1445b8, 0x1445d4, 0x1445f4, 0x14460c, 0x144624, 0x144640, 0x14465c, 0x144678,
               0x14469c, 0x1446b4, 0x1446cc, 0x1446e8, 0x144704, 0x144720, 0x144744, 0x14475c, 0x144774, 0x144790,
               0x1447ac, 0x1447c8, 0x1447ec, 0x144804, 0x14481c, 0x144838, 0x144854, 0x144870, 0x144894, 0x1448ac,
               0x1448c4, 0x1448e0, 0x1448fc, 0x144918, 0x14493c, 0x144954, 0x14496c, 0x144988, 0x1449a4, 0x1449c0,
               0x1449e4, 0x1449fc, 0x144a14, 0x144a30, 0x144a4c, 0x144a5c, 0x14413c);

    // int CSound::GetSeNo(int, int): a sound effect's number in the loaded table (its set and its index).
    DC_ROUTINE(0x143b70, "GetSeNo__6CSoundFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x143b7c: goto L143b7c;
        default: break;
        }
        r[2] = {};
        goto L143bb4;
    L143b7c:
        r[4].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = 0x1cf0000;
        r[3].ud[0] = 0x1ce9f50;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        if (r[5].ud[0] != r[3].ud[0])
            goto L143bb0;
        r[3].ud[0] = 0x1cf0000;
        r[3].ud[0] = 0x1ce9f51;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        if (r[6].ud[0] == r[3].ud[0])
            goto L143bc8;
    L143bb0:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L143bb4:
        r[1].ud[0] = 0x1cf0000;
        r[7].ud[0] = sx(word(call, 0x1cece30));
        r[3].ud[0] = sd(r[2].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x143b7c))
                return;
            goto L143b7c;
        }
    L143bc8:
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L143bdc;
        goto L143be0;
    L143bdc:
        r[2].ud[0] = sx(0xffffffff);
    L143be0:
        return;
    }
    DC_RESUMES(0x143b70, 0x143b7c);

    // int CSound::LoadSeInf(char *, unsigned int *): the sound effects' table read from its file.
    DC_ROUTINE(0x144bc0, "LoadSeInf__6CSoundFPcPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x144be4: goto L144be4;
        case 0x144c28: goto L144c28;
        case 0x144c38: goto L144c38;
        case 0x144c54: goto L144c54;
        case 0x144c60: goto L144c60;
        case 0x144c8c: goto L144c8c;
        case 0x144ca0: goto L144ca0;
        case 0x144cac: goto L144cac;
        case 0x144cd8: goto L144cd8;
        case 0x144cec: goto L144cec;
        case 0x144cf8: goto L144cf8;
        case 0x144d24: goto L144d24;
        case 0x144c40: goto L144c40;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[6];
        r[4] = r[5];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x28);
        if (call.callGuest(8, 0x13f360, 0x144be4)) // LoadFile
            return;
    L144be4:
        r[2].ud[0] = sx(word(call, call.sp() + 0x28));
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
        r[4].ud[0] = sx(call.sp() + 0x20);
        f[0] = gpWord(call, -0x7940);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x793c))));
        r[2].ud[0] = byte(call, call.gpRelative(-0x793a));
        word(call, r[4].uw[0]) = f[0];
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
        byte(call, r[4].uw[0] + 0x6) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1cf0000;
        word(call, 0x1cece30) = 0;
        r[4] = r[16];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299888;
        if (call.callGuest(8, 0x106a88, 0x144c28)) // strtok
            return;
    L144c28:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x106a88, 0x144c38)) // strtok
            return;
    L144c38:
        goto L144d38;
    L144c40:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        r[5] = r[2];
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x105970, 0x144c54)) // strncpy
            return;
    L144c54:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x100238, 0x144c60)) // atoi
            return;
    L144c60:
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(word(call, 0x1cece30));
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1cf0000;
        r[3].ud[0] = 0x1ce9f50;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x106a88, 0x144c8c)) // strtok
            return;
    L144c8c:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        r[5] = r[2];
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x105970, 0x144ca0)) // strncpy
            return;
    L144ca0:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x100238, 0x144cac)) // atoi
            return;
    L144cac:
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(word(call, 0x1cece30));
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1cf0000;
        r[3].ud[0] = 0x1ce9f51;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x106a88, 0x144cd8)) // strtok
            return;
    L144cd8:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        r[5] = r[2];
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x105970, 0x144cec)) // strncpy
            return;
    L144cec:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x100238, 0x144cf8)) // atoi
            return;
    L144cf8:
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(word(call, 0x1cece30));
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1cf0000;
        r[3].ud[0] = 0x1ce9f52;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x106a88, 0x144d24)) // strtok
            return;
    L144d24:
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(word(call, 0x1cece30));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = 0x1cf0000;
        word(call, 0x1cece30) = r[3].uw[0];
    L144d38:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x144c40))
                return;
            goto L144c40;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x28));
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x144bc0, 0x144be4, 0x144c28, 0x144c38, 0x144c54, 0x144c60, 0x144c8c, 0x144ca0, 0x144cac, 0x144cd8,
               0x144cec, 0x144cf8, 0x144d24, 0x144c40);

    // int CSound::LoadSqInf(char *, unsigned int *): the sequences' table read from its file.
    DC_ROUTINE(0x144a90, "LoadSqInf__6CSoundFPcPUi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x144ab4: goto L144ab4;
        case 0x144af0: goto L144af0;
        case 0x144b00: goto L144b00;
        case 0x144b30: goto L144b30;
        case 0x144b40: goto L144b40;
        case 0x144b50: goto L144b50;
        case 0x144b5c: goto L144b5c;
        case 0x144b9c: goto L144b9c;
        case 0x144b08: goto L144b08;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[6];
        r[4] = r[5];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x28);
        if (call.callGuest(8, 0x13f360, 0x144ab4)) // LoadFile
            return;
    L144ab4:
        r[2].ud[0] = sx(word(call, call.sp() + 0x28));
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(0);
        r[4].ud[0] = sx(call.sp() + 0x20);
        f[0] = gpWord(call, -0x7948);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7944))));
        r[2].ud[0] = byte(call, call.gpRelative(-0x7942));
        word(call, r[4].uw[0]) = f[0];
        half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
        byte(call, r[4].uw[0] + 0x6) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[16];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299888;
        if (call.callGuest(8, 0x106a88, 0x144af0)) // strtok
            return;
    L144af0:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x106a88, 0x144b00)) // strtok
            return;
    L144b00:
        goto L144b9c;
    L144b08:
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(word(call, 0x1ce9f40));
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = 0x1cf0000;
        r[3].ud[0] = 0x1ce8640;
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[5] = r[2];
        r[6].ud[0] = 9;
        if (call.callGuest(8, 0x105970, 0x144b30)) // strncpy
            return;
    L144b30:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x106a88, 0x144b40)) // strtok
            return;
    L144b40:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        r[5] = r[2];
        if (call.callGuest(8, 0x105568, 0x144b50)) // strcpy
            return;
    L144b50:
        r[4].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x100238, 0x144b5c)) // atoi
            return;
    L144b5c:
        r[1].ud[0] = 0x1cf0000;
        r[3].ud[0] = sx(word(call, 0x1ce9f40));
        r[4].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = 0x1cf0000;
        r[3].ud[0] = 0x1ce864c;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[1].ud[0] = 0x1cf0000;
        r[2].ud[0] = sx(word(call, 0x1ce9f40));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1cf0000;
        word(call, 0x1ce9f40) = r[2].uw[0];
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x106a88, 0x144b9c)) // strtok
            return;
    L144b9c:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x144b08))
                return;
            goto L144b08;
        }
        r[2].ud[0] = sx(word(call, call.sp() + 0x28));
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x144a90, 0x144ab4, 0x144af0, 0x144b00, 0x144b30, 0x144b40, 0x144b50, 0x144b5c, 0x144b9c, 0x144b08);
}
