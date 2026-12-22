// The sound driver's EE side (CSound, the original's sound.cpp): its start (Init) and its frame (Step). What it keeps
// in globals (the IOP buffer ezMidi gave it, a first-call flag, two words it clears) left guest RAM for the native
// world (world.h: csound...); these two are its only readers and writers. The CSound object, the MIDI stream's
// tables (0x1CE7570..) and the channels' fades (0x1CE8240..) stay in guest memory.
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
    DC_ROUTINE(0x144d60, "Init__6CSoundFiiii", calls, none)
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
        if (r[2].ud[0] == 0)
        {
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
        }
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
            r[3].ud[0] = sx(kBlocks);
            r[4].ud[0] = sx(r[3].uw[0] + (r[2].uw[0] << 9));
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
                word(call, a + 8) = bozo::fadd(call.ctx, word(call, a + 8), word(call, a + 0xc));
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
    DC_FUNCTION(0x1457c0, "SE_Play__6CSoundFiii", int, CSound_SE_Play, (int self, int a1, int a2, int a3))
    {
        int n = a2 << 2;
        return CSound_SE_Play4(self, a1, Member(SeInfTbl, entries[0].program, uint32_t(n + 0x1ce9f50)), Member(SeInfTbl, entries[0].note, uint32_t(n + 0x1ce9f51)), 64, 127, Member(SeInfTbl, entries[0].level, uint32_t(n + 0x1ce9f52)), a3);
    }

    // int CSound::SQ_Play(int, int): a sequence played.
    DC_FUNCTION(0x145220, "SQ_Play__6CSoundFii", int, CSound_SQ_Play, (int self, int a1, int a2))
    {
        int bankAIop = 0;
        int n2 = 0;
        if (a1 != 2)
        {
            if (a1 != 1)
            {
                if (!a1)
                {
                    if (a2 >= int(midiState().bankACount))
                        return printf(int(0x2998f0), a2, a2);
                    int n = a2 << 2;
                    bankAIop = Element(MidiState, bankAIop, uint32_t(n + 0x1ce8248));
                    n2 = *Pointer<uint32_t>(Element(MidiState, bankAEe, uint32_t(n + 0x1ce8270)) + 12);
                }
            }
            else
            {
                if (a2 >= int(midiState().bankECount))
                    return printf(int(0x2998f0), a2, a2);
                int n3 = a2 << 2;
                bankAIop = Element(MidiState, bankEIop, uint32_t(n3 + 0x1ce8348));
                n2 = *Pointer<uint32_t>(Element(MidiState, bankEEe, uint32_t(n3 + 0x1ce8370)) + 12);
            }
        }
        else
        {
            if (a2 >= int(midiState().bankICount))
                return printf(int(0x2998f0), a2, a2);
            int n4 = a2 << 2;
            bankAIop = Element(MidiState, bankIIop, uint32_t(n4 + 0x1ce8448));
            n2 = *Pointer<uint32_t>(Element(MidiState, bankIEe, uint32_t(n4 + 0x1ce8470)) + 12);
        }
        printf(int(0x299930), a1, a2);
        ezMidi(a1 + 64, bankAIop);
        ezMidi(a1 + 176, n2);
        ezMidi(a1 + 48, 0);
        return ezMidi(a1, 0);
    }

    // int CSound::LoadSoundFileFromPack(char *, unsigned int *): a sound file found in its pack and loaded.
    DC_FUNCTION(0x1440d0, "LoadSoundFileFromPack__6CSoundFPcPUi", int, CSound_LoadSoundFileFromPack, (int self, int a1, int a2))
    {
        Frame<0x50> frame;
        Member(LoadSoundFileFromPackFrame, separators, frame + 0x4c) = *Pointer<uint16_t>(0x2a1ea0);
        printf(int(0x2997a8), a1, a2);
        int strtok2 = strtok(GetPackFile2(a2, a1, frame + 0x44), frame + 0x4c);
        for (;;)
        {
            if (!strtok2)
                return 0;
            loopTurned();
            strncpy(0x1cece40, 0x2997c0, 9);
            strncpy(0x1cece60, 0x2997c0, 9);
            strncpy(0x1cece40, strtok2, 9);
            if (!strncmp(0x1cece46, 0x2997e8, 3))
            {
                if (!strncmp(0x1cece45, 0x2997f0, 1))
                {
                    int packFile2 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    CSound_LoadSeq_A(self, packFile2, Member(LoadSoundFileFromPackFrame, size, frame + 0x44));
                    int i;
                    for (i = 0; turn(i < int(sqInfTbl().count)); i++)
                    {
                        if (!strncmp(0x1cece40, (i << 4) + 0x1ce8640, 9))
                            break;
                    }
                    if (i < int(sqInfTbl().count))
                    {
                        Element(MidiState, bankAEe, uint32_t((midiState().bankACount << 2) + 0x1ce8270)) = (i << 4) + 0x1ce8640;
                        midiState().bankACount++;
                    }
                    else
                        printf(int(0x299800), int(0x1cece40));
                }
                if (!strncmp(0x1cece45, 0x299840, 1))
                {
                    int packFile22 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    CSound_LoadSeq_E(self, packFile22, Member(LoadSoundFileFromPackFrame, size, frame + 0x44));
                    int i2;
                    for (i2 = 0; turn(i2 < int(sqInfTbl().count)); i2++)
                    {
                        if (!strncmp(0x1cece40, (i2 << 4) + 0x1ce8640, 9))
                            break;
                    }
                    if (i2 < int(sqInfTbl().count))
                    {
                        Element(MidiState, bankEEe, uint32_t((midiState().bankECount << 2) + 0x1ce8370)) = (i2 << 4) + 0x1ce8640;
                        midiState().bankECount++;
                    }
                    else
                        printf(int(0x299800), int(0x1cece40));
                }
                if (!strncmp(0x1cece45, 0x299848, 1))
                {
                    int packFile23 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    CSound_LoadSeq_I(self, packFile23, Member(LoadSoundFileFromPackFrame, size, frame + 0x44));
                    int i3;
                    for (i3 = 0; turn(i3 < int(sqInfTbl().count)); i3++)
                    {
                        if (!strncmp(0x1cece40, (i3 << 4) + 0x1ce8640, 9))
                            break;
                    }
                    if (i3 < int(sqInfTbl().count))
                    {
                        Element(MidiState, bankIEe, uint32_t((midiState().bankICount << 2) + 0x1ce8470)) = (i3 << 4) + 0x1ce8640;
                        midiState().bankICount++;
                    }
                    else
                        printf(int(0x299800), int(0x1cece40));
                }
            }
            if (!strncmp(0x1cece46, 0x299850, 3))
            {
                if (!strncmp(0x1cece45, 0x2997f0, 1))
                {
                    strncpy(0x1cece60, 0x1cece40, 9);
                    strcpy(0x1cece67, 0x299858);
                    int packFile24 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile25 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_A(self, packFile24, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile25, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
                if (!strncmp(0x1cece45, 0x299860, 1))
                {
                    strcpy(0x1cece60, 0x1cece40);
                    strcpy(0x1cece67, 0x299858);
                    int packFile26 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile27 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_C(self, packFile26, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile27, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
                if (!strncmp(0x1cece45, 0x299840, 1))
                {
                    strncpy(0x1cece60, 0x1cece40, 9);
                    strcpy(0x1cece67, 0x299858);
                    int packFile28 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile29 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_E(self, packFile28, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile29, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
                if (!strncmp(0x1cece45, 0x299848, 1))
                {
                    strncpy(0x1cece60, 0x1cece40, 9);
                    strcpy(0x1cece67, 0x299858);
                    int packFile210 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile211 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_I(self, packFile210, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile211, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
                if (!strncmp(0x1cece45, 0x299868, 1))
                {
                    strncpy(0x1cece60, 0x1cece40, 9);
                    strcpy(0x1cece67, 0x299858);
                    int packFile212 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile213 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_G(self, packFile212, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile213, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
                if (!strncmp(0x1cece45, 2726000, 1))
                {
                    strncpy(0x1cece60, 0x1cece40, 9);
                    strcpy(0x1cece67, 0x299858);
                    int packFile214 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile215 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_M(self, packFile214, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile215, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
                if (!strncmp(0x1cece45, 0x299878, 1))
                {
                    strncpy(0x1cece60, 0x1cece40, 9);
                    strcpy(0x1cece67, 0x299858);
                    int packFile216 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile217 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_Q(self, packFile216, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile217, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
                if (!strncmp(0x1cece45, 0x299880, 1))
                {
                    strncpy(0x1cece60, 0x1cece40, 9);
                    strcpy(0x1cece67, 0x299858);
                    int packFile218 = GetPackFile2(a2, 0x1cece40, frame + 0x44);
                    int packFile219 = GetPackFile2(a2, 0x1cece60, frame + 0x48);
                    CSound_LoadHdBd_S(self, packFile218, Member(LoadSoundFileFromPackFrame, size, frame + 0x44), packFile219, Member(LoadSoundFileFromPackFrame, bodySize, frame + 0x48));
                }
            }
            strtok2 = strtok(0, frame + 0x4c);
        }
    }

    // int CSound::GetSeNo(int, int): a sound effect's number in the loaded table (its set and its index).
    DC_FUNCTION(0x143b70, "GetSeNo__6CSoundFii", int, CSound_GetSeNo, (int self, int a1, int a2))
    {
        int i = 0;
        int count;
        for (;;)
        {
            count = seInfTbl().count;
            if (i >= count)
                break;
            loopTurned();
            int n = i << 2;
            if (a1 == Member(SeInfTbl, entries[0].program, uint32_t(n + 0x1ce9f50)) && a2 == Member(SeInfTbl, entries[0].note, uint32_t(n + 0x1ce9f51)))
                break;
            i++;
        }
        if (i < count)
            return i;
        return -1;
    }

    // int CSound::LoadSeInf(char *, unsigned int *): the sound effects' table read from its file.
    DC_FUNCTION(0x144bc0, "LoadSeInf__6CSoundFPcPUi", void, CSound_LoadSeInf, (int self, int a1, int a2))
    {
        Frame<0x30> frame;
        LoadFile(a1, a2, frame + 0x28);
        *Pointer<uint8_t>(a2 + Pointer<FileSize>(frame + 0x28)->size) = 0;
        int n = frame + 0x20;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a1eb4));
        int n3 = *Pointer<uint8_t>(0x2a1eb6);
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a1eb0);
        *Pointer<uint16_t>(n + 4) = n2;
        *Pointer<uint8_t>(n + 6) = n3;
        seInfTbl().count = 0;
        strtok(a2, 0x299888);
        int strtok2 = strtok(0, frame + 0x20);
        for (;;)
        {
            if (!strtok2)
                return;
            loopTurned();
            strncpy(frame + 0x2c, strtok2, 4);
            int atoi2 = atoi(frame + 0x2c);
            Member(SeInfTbl, entries[0].program, uint32_t((seInfTbl().count << 2) + 0x1ce9f50)) = atoi2;
            strncpy(frame + 0x2c, strtok(0, frame + 0x20), 4);
            int atoi3 = atoi(frame + 0x2c);
            Member(SeInfTbl, entries[0].note, uint32_t((seInfTbl().count << 2) + 0x1ce9f51)) = atoi3;
            strncpy(frame + 0x2c, strtok(0, frame + 0x20), 4);
            int atoi4 = atoi(frame + 0x2c);
            Member(SeInfTbl, entries[0].level, uint32_t((seInfTbl().count << 2) + 0x1ce9f52)) = atoi4;
            strtok2 = strtok(0, frame + 0x20);
            seInfTbl().count++;
        }
    }

    // int CSound::LoadSqInf(char *, unsigned int *): the sequences' table read from its file.
    DC_FUNCTION(0x144a90, "LoadSqInf__6CSoundFPcPUi", void, CSound_LoadSqInf, (int self, int a1, int a2))
    {
        Frame<0x30> frame;
        LoadFile(a1, a2, frame + 0x28);
        *Pointer<uint8_t>(a2 + Pointer<FileSize>(frame + 0x28)->size) = 0;
        int n = frame + 0x20;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a1eac));
        int n3 = *Pointer<uint8_t>(0x2a1eae);
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a1ea8);
        *Pointer<uint16_t>(n + 4) = n2;
        *Pointer<uint8_t>(n + 6) = n3;
        strtok(a2, 0x299888);
        int strtok2 = strtok(0, frame + 0x20);
        for (;;)
        {
            if (!strtok2)
                return;
            loopTurned();
            strncpy((sqInfTbl().count << 4) + 0x1ce8640, strtok2, 9);
            strcpy(frame + 0x2c, strtok(0, frame + 0x20));
            int atoi2 = atoi(frame + 0x2c);
            *Pointer<uint32_t>((sqInfTbl().count << 4) + 0x1ce864c) = atoi2;
            sqInfTbl().count++;
            strtok2 = strtok(0, frame + 0x20);
        }
    }

    // CSound::StopVoice(int): it calls sceSdRemote, printf.
    DC_FUNCTION(0x143bf0, "StopVoice__6CSoundFi", int, CSound_StopVoice, (int self, int a1))
    {
        sceSdRemote(1, 32816, int(a1 | 5632), int(0xffffff));
        return printf(int(0x2996d0), a1);
    }

    // CSound::SetReverb(int, int, int): it calls sceSdRemote.
    DC_FUNCTION(0x143c50, "SetReverb__6CSoundFiii", int, CSound_SetReverb, (int self, int a1, int a2, int a3))
    {
        Frame<0x60> frame;
        sceSdRemote(1, 32880, 10, 128);
        sceSdRemote(1, 32848, int(a1 | 7424), int(0x1fffff - (a1 << 17)));
        Member(SetReverbFrame, attr.depthL, frame + 0x48) = 0;
        Member(SetReverbFrame, attr.depthR, frame + 0x4a) = 0;
        Member(SetReverbFrame, attr.mode, frame + 0x44) = a2 | 256;
        sceSdRemote(1, 33072, a1, int(frame + 0x40));
        sceSdRemote(1, 32880, int(a1 | 2), 1);
        int n = (a3 << 8) & 65535;
        sceSdRemote(1, 32784, int(a1 | 2944), n);
        sceSdRemote(1, 32784, int(a1 | 3200), n);
        sceSdRemote(1, 32784, int(a1 | 2432), 16383);
        return sceSdRemote(1, 32784, int(a1 | 2688), 16383);
    }

    // set_spu(int, int, int, int): it calls sceSdRemoteInit, sceSdRemote.
    DC_FUNCTION(0x143d70, "set_spu__Fiiii", int, set_spu, (int a0, int a1, int a2, int a3))
    {
        Frame<0x60> frame;
        Pointer<ArgSpills>(frame + 0x50)->r4 = a0;
        Member(ArgSpills, r5, frame + 0x54) = a1;
        Member(ArgSpills, r6, frame + 0x58) = a2;
        Member(ArgSpills, r7, frame + 0x5c) = a3;
        sceSdRemoteInit();
        sceSdRemote(1, 32768, 0);
        int sceSdRemote2 = sceSdRemote(1, 32880, 10, 128);
        int i = 0;
        for (;;)
        {
            if (i >= 2)
                return sceSdRemote2;
            loopTurned();
            sceSdRemote(1, 32848, int(i | 7424), int(0x1fffff - (i << 17)));
            Member(SetSpuFrame, attr.depthL, frame + 0x38) = 0;
            Member(SetSpuFrame, attr.depthR, frame + 0x3a) = 0;
            int n = i << 2;
            Member(SetSpuFrame, attr.mode, frame + 0x34) = *Pointer<uint32_t>(n + (frame + 0) + 80) | 256;
            sceSdRemote(1, 33072, i, int(frame + 0x30));
            sceSdRemote(1, 32880, int(i | 2), 1);
            int n2 = (*Pointer<uint32_t>(n + (frame + 0) + 88) << 8) & 65535;
            sceSdRemote(1, 32784, int(i | 2944), n2);
            sceSdRemote(1, 32784, int(i | 3200), n2);
            sceSdRemote(1, 32784, int(i | 2432), 16383);
            sceSdRemote2 = sceSdRemote(1, 32784, int(i | 2688), 16383);
            i++;
        }
    }

    // TransHdBd(int, int, int, int): it calls printf, sceSifInitIopHeap, sceSifAllocIopHeap, ezTransToIOP, FlushCache,
    // ezMidi, sceSifFreeIopHeap.
    DC_FUNCTION(0x143ee0, "TransHdBd__Fiiii", void, TransHdBd, (int a0, int a1, int a2, int a3))
    {
        if (!a3)
        {
            printf(int(0x2996f0), a1, a2, a3);
            gBank().headSize = 0;
            gBank().bodyAddr = 0;
            return;
        }
        if (!a1)
        {
            printf(int(0x299720), a1, a2, a3);
            gBank().headSize = 0;
            gBank().bodyAddr = 0;
            return;
        }
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(a3 + 16);
        if (!sceSifAllocIopHeap2)
        {
            printf(int(0x299750));
            return;
        }
        if (ezTransToIOP(sceSifAllocIopHeap2, a2, a3))
            printf(int(0x299770));
        gBank().headAddr = sceSifAllocIopHeap2;
        gBank().headSize = a3;
        FlushCache();
        ezMidi(36976, 0x1ce8200);
        sceSifInitIopHeap();
        sceSifFreeIopHeap(sceSifAllocIopHeap2);
        sceSifInitIopHeap();
        int sceSifAllocIopHeap3 = sceSifAllocIopHeap(a1 + 16);
        if (!sceSifAllocIopHeap3)
        {
            printf(int(0x299750));
            return;
        }
        printf(int(0x299790), sceSifAllocIopHeap3);
        if (ezTransToIOP(sceSifAllocIopHeap3, a0, a1))
            printf(int(0x299770));
        gBank().bodyAddr = sceSifAllocIopHeap3;
    }

    // CSound::SQ_Play(int, int, int): it calls printf, ezMidi.
    DC_FUNCTION(0x1453f0, "SQ_Play__6CSoundFiii", void, CSound_SQ_Play2, (int self, int a1, int a2, int a3))
    {
        int bankAIop = 0;
        if (a1 != 2)
        {
            if (a1 != 1)
            {
                if (!a1)
                {
                    if (a2 >= int(midiState().bankACount))
                    {
                        printf(int(0x2998f0), a2, a2, a3);
                        return;
                    }
                    bankAIop = Element(MidiState, bankAIop, uint32_t((a2 << 2) + 0x1ce8248));
                }
            }
            else
            {
                if (a2 >= int(midiState().bankECount))
                {
                    printf(int(0x2998f0), a2, a2, a3);
                    return;
                }
                bankAIop = Element(MidiState, bankEIop, uint32_t((a2 << 2) + 0x1ce8348));
            }
        }
        else
        {
            if (a2 >= int(midiState().bankICount))
            {
                printf(int(0x2998f0), a2, a2, a3);
                return;
            }
            bankAIop = Element(MidiState, bankIIop, uint32_t((a2 << 2) + 0x1ce8448));
        }
        ezMidi(a1 + 32, 0);
        printf(int(0x299930), a1);
        ezMidi(a1 + 64, bankAIop);
        ezMidi(a1 + 176, a3);
        ezMidi(a1 + 48, 0);
        ezMidi(a1, 0);
    }

    // CSound::SQ_RePlay(int): it calls printf, ezMidi.
    DC_FUNCTION(0x1455a0, "SQ_RePlay__6CSoundFi", int, CSound_SQ_RePlay, (int self, int a1))
    {
        printf(int(0x299950), a1);
        return ezMidi(a1, 0);
    }

    // CSound::SE_Play(int, int, int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x1455f0, "SE_Play__6CSoundFiiiiiii", int, CSound_SE_Play4, (int self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xb0> frame;
        int n = a1 - 10;
        int n2 = 0;
        if (uint32_t(n) < 6)
        {
            jumpTable();
            switch (n)
            {
            case 0:
                n2 = 0;
                break;
            case 1:
                n2 = 1;
                break;
            case 2:
                n2 = 2;
                break;
            case 3:
                n2 = 3;
                break;
            case 4:
                n2 = 4;
                break;
            default:
                n2 = 5;
                break;
            }
        }
        sceMSIn_PutMsg(0x1ce7570, n2, ((a2 & 127) << 8) | 192);
        Pointer<HsSynthMessage>(frame + 0xa8)->status = 249;
        int n3 = frame + 0xa9;
        Member(HsSynthMessage, data[0], uint32_t(n3)) = 0;
        int n4 = frame + 0xaa;
        Member(HsSynthMessage, data[1], uint32_t(n4)) = 0;
        int n5 = frame + 0xab;
        Member(HsSynthMessage, data[2], uint32_t(n5)) = a6;
        int n6 = frame + 0xac;
        Member(HsSynthMessage, data[3], uint32_t(n6)) = 0;
        sceMSIn_PutHsMsg(0x1ce7570, n2, frame + 0xa8);
        Member(HsSynthMessage, data[0], uint32_t(n3)) = 2;
        Member(HsSynthMessage, data[1], uint32_t(n4)) = 0;
        Member(HsSynthMessage, data[2], uint32_t(n5)) = 0;
        Member(HsSynthMessage, data[3], uint32_t(n6)) = 64;
        Pointer<HsSynthMessage>(frame + 0xa8)->status = 249;
        Member(HsSynthMessage, data[0], uint32_t(n3)) = 1;
        Member(HsSynthMessage, data[1], uint32_t(n4)) = 0;
        Member(HsSynthMessage, data[2], uint32_t(n5)) = a4;
        Member(HsSynthMessage, data[3], uint32_t(n6)) = 0;
        sceMSIn_PutHsMsg(0x1ce7570, n2, frame + 0xa8);
        Pointer<HsSynthMessage>(frame + 0xa8)->status = 253;
        Member(HsSynthMessage, data[0], uint32_t(n3)) = 16;
        Member(HsSynthMessage, data[1], uint32_t(n4)) = 0;
        Member(HsSynthMessage, data[2], uint32_t(n5)) = a3;
        Member(HsSynthMessage, data[3], uint32_t(n6)) = a7;
        Member(HsSynthMessage, data[4], frame + 0xad) = a5;
        Member(HsSynthMessage, data[5], frame + 0xae) = 0;
        return sceMSIn_PutHsMsg(0x1ce7570, n2, frame + 0xa8);
    }

    // CSound::SE_Play(int, int, int, int, int): it calls CSound::SE_Play.
    DC_FUNCTION(0x145820, "SE_Play__6CSoundFiiiii", int, CSound_SE_Play3, (int self, int a1, int a2, int a3, int a4, int a5))
    {
        return CSound_SE_Play4(self, a1, a2, a3, 64, 127, a4, a5);
    }

    // CSound::SE_Play(int, int, int, int): it calls CSound::SE_Play.
    DC_FUNCTION(0x145850, "SE_Play__6CSoundFiiii", void, CSound_SE_Play2, (int self, int a1, int a2, int a3, int a4))
    {
        CSound_SE_Play4(self, a1, a2, a3, 64, 127, 127, a4);
    }

    // CSound::SE_SetVol(int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145880, "SE_SetVol__6CSoundFiiiii", void, CSound_SE_SetVol, (int self, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x60> frame;
        int n = a1 - 10;
        int n2 = 0;
        if (uint32_t(n) < 6)
        {
            jumpTable();
            switch (n)
            {
            case 0:
                n2 = 0;
                break;
            case 1:
                n2 = 1;
                break;
            case 2:
                n2 = 2;
                break;
            case 3:
                n2 = 3;
                break;
            case 4:
                n2 = 4;
                break;
            default:
                n2 = 5;
                break;
            }
        }
        sceMSIn_PutMsg(0x1ce7570, n2, ((a2 & 127) << 8) | 192);
        Pointer<HsSynthMessage>(frame + 0x58)->status = 253;
        Member(HsSynthMessage, data[0], frame + 0x59) = 0;
        Member(HsSynthMessage, data[1], frame + 0x5a) = 0;
        Member(HsSynthMessage, data[2], frame + 0x5b) = a3;
        Member(HsSynthMessage, data[3], frame + 0x5c) = a5;
        Member(HsSynthMessage, data[4], frame + 0x5d) = a4;
        Member(HsSynthMessage, data[5], frame + 0x5e) = 0;
        sceMSIn_PutHsMsg(0x1ce7570, n2, frame + 0x58);
    }

    // CSound::SE_SetPan(int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145990, "SE_SetPan__6CSoundFiiiii", int, CSound_SE_SetPan2, (int self, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x60> frame;
        int n = a1 - 10;
        int n2 = 0;
        if (uint32_t(n) < 6)
        {
            jumpTable();
            switch (n)
            {
            case 0:
                n2 = 0;
                break;
            case 1:
                n2 = 1;
                break;
            case 2:
                n2 = 2;
                break;
            case 3:
                n2 = 3;
                break;
            case 4:
                n2 = 4;
                break;
            default:
                n2 = 5;
                break;
            }
        }
        sceMSIn_PutMsg(0x1ce7570, n2, ((a2 & 127) << 8) | 192);
        Pointer<HsSynthMessage>(frame + 0x58)->status = 253;
        Member(HsSynthMessage, data[0], frame + 0x59) = 1;
        Member(HsSynthMessage, data[1], frame + 0x5a) = 0;
        Member(HsSynthMessage, data[2], frame + 0x5b) = a3;
        Member(HsSynthMessage, data[3], frame + 0x5c) = a5;
        Member(HsSynthMessage, data[4], frame + 0x5d) = a4;
        Member(HsSynthMessage, data[5], frame + 0x5e) = 0;
        return sceMSIn_PutHsMsg(0x1ce7570, n2, frame + 0x58);
    }

    // CSound::SE_SetPan(int, int, int, int): it calls CSound::SE_SetPan.
    DC_FUNCTION(0x145aa0, "SE_SetPan__6CSoundFiiii", void, CSound_SE_SetPan, (int self, int a1, int a2, int a3, int a4))
    {
        int n = a2 << 2;
        CSound_SE_SetPan2(self, a1, Member(SeInfTbl, entries[0].program, uint32_t(n + 0x1ce9f50)), Member(SeInfTbl, entries[0].note, uint32_t(n + 0x1ce9f51)), a3, a4);
    }

    // CSound::SE_Stop(int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145af0, "SE_Stop__6CSoundFiiii", int, CSound_SE_Stop, (int self, int a1, int a2, int a3, int a4))
    {
        Frame<0x50> frame;
        int n = a1 - 10;
        int n2 = 0;
        if (uint32_t(n) < 6)
        {
            jumpTable();
            switch (n)
            {
            case 0:
                n2 = 0;
                break;
            case 1:
                n2 = 1;
                break;
            case 2:
                n2 = 2;
                break;
            case 3:
                n2 = 3;
                break;
            case 4:
                n2 = 4;
                break;
            default:
                n2 = 5;
                break;
            }
        }
        sceMSIn_PutMsg(0x1ce7570, n2, ((a2 & 127) << 8) | 192);
        Pointer<HsSynthMessage>(frame + 0x48)->status = 253;
        Member(HsSynthMessage, data[0], frame + 0x49) = 16;
        Member(HsSynthMessage, data[1], frame + 0x4a) = 0;
        Member(HsSynthMessage, data[2], frame + 0x4b) = a3;
        Member(HsSynthMessage, data[3], frame + 0x4c) = a4;
        Member(HsSynthMessage, data[4], frame + 0x4d) = 0;
        Member(HsSynthMessage, data[5], frame + 0x4e) = 0;
        return sceMSIn_PutHsMsg(0x1ce7570, n2, frame + 0x48);
    }

    // CSound::Fade(int, float, int): it calls ezMidi.
    DC_FUNCTION(0x145bf0, "Fade__6CSoundFifi", void, CSound_Fade, (int self, int a1, Float a2, int a3))
    {
        if (a1 == 11)
        {
            midiState().fadeChBOn = 1;
            midiState().fadeChBTarget = a3;
            midiState().fadeChBStep = a2.bits;
            midiState().fadeChBVolume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1 == 12)
        {
            midiState().fadeChCOn = 1;
            midiState().fadeChCTarget = a3;
            midiState().fadeChCStep = a2.bits;
            midiState().fadeChCVolume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1 == 13)
        {
            midiState().fadeChDOn = 1;
            midiState().fadeChDTarget = a3;
            midiState().fadeChDStep = a2.bits;
            midiState().fadeChDVolume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1 == 10)
        {
            midiState().fadeChAOn = 1;
            midiState().fadeChATarget = a3;
            midiState().fadeChAStep = a2.bits;
            midiState().fadeChAVolume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1 == 14)
        {
            midiState().fadeChEOn = 1;
            midiState().fadeChETarget = a3;
            midiState().fadeChEStep = a2.bits;
            midiState().fadeChEVolume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1 == 15)
        {
            midiState().fadeChFOn = 1;
            midiState().fadeChFTarget = a3;
            midiState().fadeChFStep = a2.bits;
            midiState().fadeChFVolume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1 == 2)
        {
            midiState().fadeCh2On = 1;
            midiState().fadeCh2Target = a3;
            midiState().fadeCh2Step = a2.bits;
            midiState().fadeCh2Volume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1 == 1)
        {
            midiState().fadeCh1On = 1;
            midiState().fadeCh1Target = a3;
            midiState().fadeCh1Step = a2.bits;
            midiState().fadeCh1Volume = Float(ezMidi(a1 + 32992, 0)).bits;
            return;
        }
        if (a1)
            return;
        midiState().fadeCh0On = 1;
        midiState().fadeCh0Target = a3;
        midiState().fadeCh0Step = a2.bits;
        midiState().fadeCh0Volume = Float(ezMidi(a1 + 32992, 0)).bits;
    }

    // CSound::Stop(int): it calls ezMidi, printf.
    DC_FUNCTION(0x146910, "Stop__6CSoundFi", int, CSound_Stop, (int self, int a1))
    {
        ezMidi(a1 + 32, 0);
        return printf(int(0x299a10), a1);
    }

    // CSound::SetVol(int, int): it calls ezMidi.
    DC_FUNCTION(0x146960, "SetVol__6CSoundFii", int, CSound_SetVol, (int self, int a1, int a2))
    {
        return ezMidi(a1 + 176, a2);
    }

    // CSound::SetStereoMode(int): it calls ezMidi.
    DC_FUNCTION(0x146990, "SetStereoMode__6CSoundFi", void, CSound_SetStereoMode, (int self, int a1))
    {
        ezMidi(192, a1);
    }

    // CSound::LoadHdBd_A(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x1469c0, "LoadHdBd_A__6CSoundFiiii", void, CSound_LoadHdBd_A, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankAData)
        {
            if (ezMidi(32912, 0))
                ezMidi(32, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankAData);
            midiState().bankAData = 0;
            for (int i = 0; turn(i < int(midiState().bankACount)); i++)
            {
                int n = (i << 2) + 0x1ce8248;
                if (Element(MidiState, bankAIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankAIop, uint32_t(n)));
                }
            }
            midiState().bankACount = 0;
        }
        gBank().fileOffset = midiState().bankAOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankAData = gBank().bodyAddr;
        ezMidi(36944, 0x1ce8200);
        ezMidi(160, 12320);
        ezMidi(176, 0);
    }

    // CSound::LoadHdBd_C(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x146b40, "LoadHdBd_C__6CSoundFiiii", void, CSound_LoadHdBd_C, (int self, int a1, int a2, int a3, int a4))
    {
        if (midiState().bankCData)
        {
            ezMidi(47, 0);
            ezMidi(33, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankCData);
            midiState().bankCData = 0;
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankEData);
            midiState().bankEData = 0;
            midiState().bankCOffset = 0x7d010;
            midiState().bankEOffset = 0x7d010;
            for (int i = 0; turn(i < int(midiState().bankCCount)); i++)
            {
                int n = (i << 2) + 0x1ce82c8;
                if (Element(MidiState, bankCIop, uint32_t(n)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankCIop, uint32_t(n)));
                }
            }
            midiState().bankCCount = 0;
            for (int i2 = 0; turn(i2 < int(midiState().bankECount)); i2++)
            {
                int n2 = (i2 << 2) + 0x1ce8348;
                if (Element(MidiState, bankEIop, uint32_t(n2)))
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(Element(MidiState, bankEIop, uint32_t(n2)));
                }
            }
            midiState().bankECount = 0;
        }
        gBank().fileOffset = midiState().bankCOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankCData = gBank().bodyAddr;
        midiState().bankEOffset = midiState().bankCOffset + gBank().headSize + 16;
        ezMidi(36959, 0x1ce8200);
        ezMidi(175, 12400);
        ezMidi(191, 0);
    }
}
