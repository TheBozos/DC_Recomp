// The sound module's state (the original's snd.cpp): which sound set, voice set, SP SE set and ambience are loaded,
// the files being read for them in the background, the read buffer, the sound info the set's script fills. It left
// guest RAM for the native world (world.h: snd..., ambient...), so every routine that reads or writes it is here
// (the background music's in bgm.cpp), written register by register and resumable at each of its calls. The sound
// itself (CSound at gp - 0x72C4) stays the original's.
#include "chain.h"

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
        constexpr int16_t kSound = -0x72c4; // gp: the CSound
        constexpr uint32_t kLoadSoundFileFromPack = 0x1440d0, kSetVol = 0x146960, kGetMidiState = 0x143b50;
        constexpr uint32_t kLoadFile2 = 0x13f3d0, kLoadFileBG = 0x13eab0, kReadBGSync = 0x13ee30;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }
        uint64_t sound(const Call &call) { return sx(call.gpRelative(kSound)); }

        // A kind of sound file the module loads: its loaded number, the background read's (number, destination),
        // where the read's file name goes, and its Get...File / Set...File.
        struct Bank
        {
            int32_t World::*no;
            int32_t World::*bgNo;
            int32_t World::*bgTo;
            uint32_t name, getFile, setFile;
        };
        constexpr Bank kBgm{&World::bgmNo, &World::bgmBgNo, &World::bgmBgTo, 0x1cfb490, 0x159790, 0x159810};
        constexpr Bank kSet{&World::sndSetNo, &World::sndSetBgNo, &World::sndSetBgTo, 0x1cfb4b0, 0x15a240, 0x15a2c0};
        constexpr Bank kVoice{&World::sndVoiceNo, &World::sndVoiceBgNo, &World::sndVoiceBgTo, 0x1cfb4d0, 0x15b310,
                              0x15b390};
        constexpr Bank kSPSe{&World::sndSPSeNo, &World::sndSPSeBgNo, &World::sndSPSeBgTo, 0x1cfb4f0, 0x15b5f0,
                             0x15b670};

        // int Snd...Load(int no): the file read whole to the read buffer (Get...File, LoadFile2) and set (Set...File),
        // unless it is the loaded one. 1 when loaded. s0 no; frame 0xC0, the name at sp + 0x20, the pack's at + 0xA0.
        void load(const Call &call, const Bank &b, const uint32_t (&site)[3])
        {
            auto &r = call.ctx->r;
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
            if (call.from == site[0])
                goto file;
            if (call.from != site[1])
            {
                if (call.from == site[2])
                    goto set;
                call.open(0xc0, saves);
                r[16] = r[4];
                r[2].ud[0] = get(world().*b.no);
                if (r[2].ud[0] == r[16].ud[0])
                {
                    r[2] = {};
                    return call.close(0xc0, saves);
                }
                r[5].ud[0] = sx(call.sp() + 0x20);
                r[6].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, b.getFile, site[0]))
                    return;
            file:
                r[4].ud[0] = sx(call.sp() + 0x20);
                r[5].ud[0] = get(world().sndReadBuffer);
                r[6] = {}, r[7] = {};
                if (call.callGuest(8, kLoadFile2, site[1]))
                    return;
            }
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                return call.close(0xc0, saves);
            }
            r[4] = r[16];
            r[5].ud[0] = get(world().sndReadBuffer);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, b.setFile, site[2]))
                return;
        set:
            r[2].ud[0] = 1;
            call.close(0xc0, saves);
        }

        // int Snd...LoadBG(int no, unsigned *to, int *done): the file's read started in the background (LoadFileBG;
        // *done cleared first) and noted for Snd...SyncBG, unless it is the loaded one (when `check`). 1 when started.
        // s2 no, s1 to, s0 done; frame 0xC0, the pack's name at sp + 0x40.
        void loadBG(const Call &call, const Bank &b, bool check, const uint32_t (&site)[2])
        {
            auto &r = call.ctx->r;
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
            if (call.from == site[0])
                goto file;
            if (call.from != site[1])
            {
                call.open(0xc0, saves);
                r[18] = r[4], r[17] = r[5], r[16] = r[6];
                if (r[16].ud[0] != 0)
                    word(call, r[16].uw[0]) = 0;
                if (check)
                {
                    r[2].ud[0] = get(world().*b.no);
                    if (r[2].ud[0] == r[18].ud[0])
                    {
                        r[2] = {};
                        return call.close(0xc0, saves);
                    }
                }
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[2].ud[0] = 0x1d00000;
                r[6].ud[0] = sx(b.name);
                if (call.callGuest(8, b.getFile, site[0]))
                    return;
            file:
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5] = r[17], r[6] = r[16];
                if (call.callGuest(8, kLoadFileBG, site[1]))
                    return;
            }
            if (r[2].ud[0] == 0)
                r[2] = {};
            else
            {
                world().*b.bgNo = as(r[18].uw[0]);
                world().*b.bgTo = as(r[17].uw[0]);
                r[2].ud[0] = 1;
            }
            call.close(0xc0, saves);
        }

        // int Snd...SyncBG(): with a background read noted, 1 while it runs (ReadBGSync); once done, the file set
        // (Set...File from the read's name) and the read forgotten. 0 then, or with none.
        void syncBG(const Call &call, const Bank &b, const uint32_t (&site)[2])
        {
            auto &r = call.ctx->r;
            World &w = world();
            if (call.from != site[0])
            {
                if (call.from == site[1])
                    goto set;
                call.open(0x10, {{31, 0}});
                r[2].ud[0] = get(w.*b.bgNo);
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[2].ud[0] = get(w.*b.bgTo);
                    if (r[2].ud[0] != 0)
                    {
                        if (call.callGuest(8, kReadBGSync, site[0]))
                            return;
                        goto synced;
                    }
                }
                r[2] = {};
                return call.close(0x10, {{31, 0}});
            }
        synced:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                return call.close(0x10, {{31, 0}});
            }
            r[4].ud[0] = get(w.*b.bgNo);
            r[5].ud[0] = get(w.*b.bgTo);
            r[2].ud[0] = 0x1d00000;
            r[6].ud[0] = sx(b.name);
            if (call.callGuest(8, b.setFile, site[1]))
                return;
        set:
            w.*b.bgNo = -1, w.*b.bgTo = 0;
            r[2] = {};
            call.close(0x10, {{31, 0}});
        }

        // void Set...File(int no, unsigned *data, char *name) for the voice and SP SE sets: the file handed to the
        // sound (LoadSoundFileFromPack), its channel's volume full (SetVol 0x100), the set noted. s0 no.
        void setFile(const Call &call, const Bank &b, uint32_t channel, const uint32_t (&site)[2])
        {
            auto &r = call.ctx->r;
            static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
            if (call.from != site[0])
            {
                if (call.from == site[1])
                    goto set;
                call.open(0x20, saves);
                r[16] = r[4];
                r[2] = r[5];
                r[4].ud[0] = sound(call);
                r[5] = r[6], r[6] = r[2];
                if (call.callGuest(8, kLoadSoundFileFromPack, site[0]))
                    return;
            }
            r[4].ud[0] = sound(call);
            r[5].ud[0] = channel, r[6].ud[0] = 0x100;
            if (call.callGuest(8, kSetVol, site[1]))
                return;
        set:
            world().*b.no = as(r[16].uw[0]);
            call.close(0x20, saves);
        }

        template <uint32_t Channel>
        void setVol(const Call &c)
        {
            c.ctx->r[4].ud[0] = sound(c);
            c.ctx->r[5].ud[0] = Channel, c.ctx->r[6].ud[0] = 0x100;
        }
    }

    // void SndInit(): once: the CSound initialised (Init(0, 0, 0, 0)), then SndInitialize(4, 30, 4, 5).
    DC_ROUTINE(0x1591a0, "SndInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1591d0: goto ready;
        case 0x1591f0: goto done;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(world().sndInitDone);
        if (r[3].ud[0] != 0)
            goto done;
        r[4].ud[0] = sound(call);
        r[5] = {}, r[6] = {}, r[7] = {}, r[8] = {};
        if (call.callGuest(8, 0x144d60, 0x1591d0)) // CSound::Init
            return;
    ready:
        r[2].ud[0] = 1;
        world().sndInitDone = 1;
        r[4].ud[0] = 4, r[5].ud[0] = 0x1e, r[6] = r[4], r[7].ud[0] = 5;
        if (call.callGuest(8, 0x159200, 0x1591f0)) // SndInitialize
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x1591a0, 0x1591d0, 0x1591f0);

    // void SndInitialize(int, int, int, int): the read buffer the loader's (readBuffer); the music, ambience and SE
    // sequences reset; no set, voice, SP SE or table loaded, no background read (their names emptied).
    DC_ROUTINE(0x159200, "SndInitialize__Fiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        switch (call.from)
        {
        case 0x159218: goto bgm;
        case 0x159220: goto ambient;
        case 0x159228: goto sequences;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[2].ud[0] = sx(world().readBuffer);
        w.sndReadBuffer = as(r[2].uw[0]);
        if (call.callGuest(8, 0x159930, 0x159218)) // SndBgmInit
            return;
    bgm:
        if (call.callGuest(8, 0x15b0f0, 0x159220)) // SndAmbientInit
            return;
    ambient:
        if (call.callGuest(8, 0x15aed0, 0x159228)) // SndSeSeqInit
            return;
    sequences:
        r[3].ud[0] = sx(0xffffffffu);
        w.sndSetNo = -1, w.sndVoiceNo = -1, w.sndSetDirty = 0, w.ambientNo = -1, w.ambientVol = -1;
        w.sndSPSeNo = -1, w.sndSeMapTable = -1, w.sndSeBankTable = -1;
        r[1].ud[0] = 0x1d00000;
        for (const Bank *b : {&kBgm, &kSet, &kVoice})
        {
            w.*b->bgNo = -1, w.*b->bgTo = 0;
            *at(call.ram, b->name, 1) = 0;
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x159200, 0x159218, 0x159220, 0x159228);

    // void SndSetReadBuffer(unsigned *buffer): the read buffer, rounded up to 64 bytes. a1 the remainder (made
    // negative for a negative address), v1 the step.
    DC_ROUTINE(0x159630, "SndSetReadBuffer__FPUi", leaf, none)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = r[4].ud[0] & 0x3f;
        if (sd(r[4].ud[0]) < 0 && r[5].ud[0] != 0)
            r[5].ud[0] = sx(r[5].uw[0] - 0x40);
        if (r[5].ud[0] != 0)
        {
            r[3].ud[0] = sx(0x40 - r[5].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        }
        world().sndReadBuffer = as(r[4].uw[0]);
    }

    DC_ROUTINE(0x159ab0, "SndBgmSyncBG__Fv", calls, v0) { syncBG(call, kBgm, {0x159ae4, 0x159b10}); }
    DC_RESUMES(0x159ab0, 0x159ae4, 0x159b10);

    // void SetSoundFile(int no, unsigned *data, char *name): the set handed to the sound, five channels' volume full
    // (SetVol 0x100: 15, 14, 10, 13, 12), the set noted, the ambience forgotten, every SE stopped; then its info file
    // (the name up to its '.' + 0x299F80's extension) looked up in the pack and, when there, read (LoadSoundInfo, at
    // sp + 0x80): its reverb set, its SE tables noted. s2 no, s1 data, s0 name.
    DC_ROUTINE(0x15a2c0, "SetSoundFile__FiPUiPc", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        static constexpr Step kHand[] = {
            {kLoadSoundFileFromPack, 0x15a2f4,
             [](const Call &c) {
                 c.ctx->r[4].ud[0] = sound(c);
                 c.ctx->r[5] = c.ctx->r[16], c.ctx->r[6] = c.ctx->r[17];
             }},
            {kSetVol, 0x15a308, setVol<0xf>},
            {kSetVol, 0x15a31c, setVol<0xe>},
            {kSetVol, 0x15a330, setVol<0xa>},
            {kSetVol, 0x15a344, setVol<0xd>},
            {kSetVol, 0x15a358, setVol<0xc>},
        };
        const uint32_t from = call.from;
        switch (from)
        {
        case 0x15a370: goto stopped;
        case 0x15a37c: goto copy;
        case 0x15a3c0: goto named;
        case 0x15a3d4: goto found;
        case 0x15a3f0: goto info;
        case 0x15a408: goto reverb;
        case 0:
            call.open(0xa0, saves);
            r[18] = r[4], r[17] = r[5], r[16] = r[6];
            break;
        default: break; // after one of the hand-over's calls
        }
        if (!chain(call, kHand, from))
            return;
        w.sndSetNo = as(r[18].uw[0]);
        w.sndSetDirty = 0;
        r[2].ud[0] = sx(0xffffffffu);
        w.ambientNo = -1;
        if (call.callGuest(8, 0x15a450, 0x15a370)) // SndStopAllSe
            return;
    stopped:
        r[4].ud[0] = sx(call.sp() + 0x40);
        for (;;)
        {
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*at(call.ram, r[16].uw[0], 1))));
            if (r[5].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x15a37c))
                return;
        copy:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(r[5].ud[0])));
            r[2].ud[0] = 0x2e;
            if (r[3].ud[0] == 0x2e)
                break;
            *at(call.ram, r[4].uw[0], 1) = static_cast<uint8_t>(r[5].uw[0]);
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        *at(call.ram, r[4].uw[0], 1) = 0;
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f80;
        if (call.callGuest(8, 0x1052f0, 0x15a3c0)) // strcat
            return;
    named:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x9c);
        if (call.callGuest(8, 0x13f720, 0x15a3d4)) // GetPackFile
            return;
    found:
        r[5] = r[2];
        if (r[5].ud[0] == 0)
            goto done;
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(DC_MEMBER(SetSoundFileFrame, infoSize, call.ram, call.sp() + 0x9c));
        if (call.callGuest(8, 0x15bab0, 0x15a3f0)) // LoadSoundInfo
            return;
    info:
        r[4].ud[0] = sound(call);
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(DC_MEMBER(SetSoundFileFrame, info.reverbMode, call.ram, call.sp() + 0x80));
        r[7].ud[0] = sx(DC_MEMBER(SetSoundFileFrame, info.reverbDepth, call.ram, call.sp() + 0x84));
        if (call.callGuest(8, 0x143c50, 0x15a408)) // CSound::SetReverb
            return;
    reverb:
        w.sndSeBankTable = as(DC_MEMBER(SetSoundFileFrame, info.seBankTable, call.ram, call.sp() + 0x88));
        r[3].ud[0] = sx(DC_MEMBER(SetSoundFileFrame, info.seMapTable, call.ram, call.sp() + 0x8c));
        w.sndSeMapTable = as(r[3].uw[0]);
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x15a2c0, 0x15a2f4, 0x15a308, 0x15a31c, 0x15a330, 0x15a344, 0x15a358, 0x15a370, 0x15a37c, 0x15a3c0,
               0x15a3d4, 0x15a3f0, 0x15a408);

    // int SndGetNowSetNo(): the loaded sound set.
    DC_ROUTINE(0x15a440, "SndGetNowSetNo__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(world().sndSetNo)); }

    DC_ROUTINE(0x15a4f0, "SndSoundLoad__Fi", calls, v0) { load(call, kSet, {0x15a528, 0x15a540, 0x15a55c}); }
    DC_RESUMES(0x15a4f0, 0x15a528, 0x15a540, 0x15a55c);
    DC_ROUTINE(0x15a580, "SndSoundLoadBG__FiPUiPi", calls, v0) { loadBG(call, kSet, true, {0x15a5dc, 0x15a5f0}); }
    DC_RESUMES(0x15a580, 0x15a5dc, 0x15a5f0);
    DC_ROUTINE(0x15a630, "SndSoundSyncBG__Fv", calls, v0) { syncBG(call, kSet, {0x15a664, 0x15a690}); }
    DC_RESUMES(0x15a630, 0x15a664, 0x15a690);

    // void SndSePlay(int se, int vol, int pan): the effect's entry (GetSeInfo; none: nothing), its port (GetPortNo);
    // a volume < 0 played with the entry's own (SE_Play(port, its + 4, pan)), else with its two bytes
    // (SE_Play(port, b0, b1, vol, pan)); an entry whose + 4 is negative plays at 0x7F. The first play ever clears
    // sePlayed. t0 vol, t1 pan, a3 the entry.
    DC_ROUTINE(0x15a6b0, "SndSePlay__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto half = [&](uint32_t a) {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        };
        auto byte = [&](uint32_t a) {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*at(call.ram, a, 1))));
        };
        switch (call.from)
        {
        case 0x15a6c8: goto entry;
        case 0x15a6ec: goto port;
        case 0x15a724:
        case 0x15a744: goto done;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[8] = r[5], r[9] = r[6];
        if (call.callGuest(8, 0x15a0b0, 0x15a6c8)) // GetSeInfo
            return;
    entry:
        r[7] = r[2];
        if (r[7].ud[0] == 0)
            goto done;
        r[2].ud[0] = half(r[7].uw[0] + 4);
        if (sd(r[2].ud[0]) < 0)
            r[8].ud[0] = 0x7f;
        if (call.callGuest(8, 0x15a200, 0x15a6ec)) // GetPortNo
            return;
    port:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(world().sePlayFirst)));
        if (r[3].ud[0] == 0)
        {
            world().sePlayed = 0;
            r[3].ud[0] = 1;
            world().sePlayFirst = 1;
        }
        if (sd(r[8].ud[0]) < 0)
        {
            r[6].ud[0] = half(r[7].uw[0] + 4);
            r[4].ud[0] = sound(call);
            r[5] = r[2], r[7] = r[9];
            if (call.callGuest(8, 0x1457c0, 0x15a724)) // CSound::SE_Play(int, int, int)
                return;
            goto done;
        }
        r[6].ud[0] = byte(r[7].uw[0]);
        r[7].ud[0] = byte(r[7].uw[0] + 1);
        r[4].ud[0] = sound(call);
        r[5] = r[2];
        if (call.callGuest(8, 0x145820, 0x15a744)) // CSound::SE_Play(int, int, int, int, int)
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x15a6b0, 0x15a6c8, 0x15a6ec, 0x15a724, 0x15a744);

    // The ambience (channel 1): one sequence of the set's, looping.

    // int SndAmbientInit(): none, not playing, volume 0. 1.
    DC_ROUTINE(0x15b0f0, "SndAmbientInit__Fv", leaf, v0)
    {
        world().ambientNo = -1, world().ambientPlaying = 0, world().ambientVol = 0;
        call.ret(1);
    }

    // void SndAmbientPlay(int no): the ambience played (SQ_Play(1, no)) at its default volume, unless it already is.
    // s0 no.
    DC_ROUTINE(0x15b110, "SndAmbientPlay__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15b144: goto stopped;
        case 0x15b158: goto played;
        case 0x15b164: goto volume;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = get(w.ambientNo);
        if (r[3].ud[0] == r[16].ud[0])
        {
            r[4].ud[0] = get(w.ambientPlaying);
            r[3].ud[0] = 1;
            if (r[4].ud[0] == 1)
                goto done;
        }
        if (call.callGuest(8, 0x15b190, 0x15b144)) // SndAmbientStop
            return;
    stopped:
        r[4].ud[0] = sound(call);
        r[5].ud[0] = 1, r[6] = r[16];
        if (call.callGuest(8, 0x145220, 0x15b158)) // CSound::SQ_Play
            return;
    played:
        w.ambientNo = as(r[16].uw[0]);
        if (call.callGuest(8, 0x15b2a0, 0x15b164)) // SndGetAmbientDefaultVol
            return;
    volume:
        w.ambientVol = as(r[2].uw[0]);
        r[3].ud[0] = 1;
        w.ambientPlaying = 1;
    done:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x15b110, 0x15b144, 0x15b158, 0x15b164);

    // void SndAmbientStop(): a playing ambience stopped (Stop(1)).
    DC_ROUTINE(0x15b190, "SndAmbientStop__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x15b1c0)
            goto stopped;
        call.open(0x10, {{31, 0}});
        r[3].ud[0] = get(world().ambientNo);
        if (sd(r[3].ud[0]) < 0)
            goto done;
        r[3].ud[0] = get(world().ambientPlaying);
        if (r[3].ud[0] == 0)
            goto done;
        r[4].ud[0] = sound(call);
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x146910, 0x15b1c0)) // CSound::Stop
            return;
    stopped:
        world().ambientPlaying = 0;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x15b190, 0x15b1c0);

    // void SndAmbientSetVol(int vol): the ambience's volume (>= 128: 127) set (SetVol(1, vol)) when it changes.
    DC_ROUTINE(0x15b1e0, "SndAmbientSetVol__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x15b230)
            goto done;
        call.open(0x10, {{31, 0}});
        r[6] = r[4];
        r[3].ud[0] = get(world().ambientNo);
        if (sd(r[3].ud[0]) < 0)
            goto done;
        r[3].ud[0] = get(world().ambientVol);
        if (r[3].ud[0] == r[6].ud[0] || sd(r[6].ud[0]) < 0)
            goto done;
        r[1].ud[0] = sd(r[6].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[6].ud[0] = 0x7f;
        world().ambientVol = as(r[6].uw[0]);
        r[4].ud[0] = sound(call);
        r[5].ud[0] = 1;
        if (call.callGuest(8, kSetVol, 0x15b230))
            return;
    done:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x15b1e0, 0x15b230);

    // void SndAmbientSetVolf(float scale): the ambience at its default volume times scale (fptosi). f20 kept at sp.
    DC_ROUTINE(0x15b240, "SndAmbientSetVolf__Ff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x15b264: goto volume;
        case 0x15b27c: goto rounded;
        case 0x15b288: goto done;
        default: break;
        }
        call.open(0x20, {{31, 0x10}});
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        r[3].ud[0] = get(world().ambientNo);
        if (sd(r[3].ud[0]) < 0)
            goto done;
        if (call.callGuest(8, 0x15b2a0, 0x15b264)) // SndGetAmbientDefaultVol
            return;
    volume:
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = ps2::bits(ps2::mul(ps2::value(f[0]), ps2::value(f[20])));
        if (call.callGuest(8, 0x1110b0, 0x15b27c)) // fptosi
            return;
    rounded:
        r[4] = r[2];
        if (call.callGuest(8, 0x15b1e0, 0x15b288)) // SndAmbientSetVol
            return;
    done:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x20, {{31, 0x10}});
    }
    DC_RESUMES(0x15b240, 0x15b264, 0x15b27c, 0x15b288);

    // int SndGetAmbientDefaultVol(): the ambience's own volume (the set's sequence table, GetMidiState + 0x130,
    // its + 0x0C), 0x40 when it has none.
    DC_ROUTINE(0x15b2a0, "SndGetAmbientDefaultVol__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto entry = [&] {
            r[3].ud[0] = get(world().ambientNo);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(word(call, (r[2].uw[0] + r[3].uw[0]) + 0x130));
        };
        switch (call.from)
        {
        case 0x15b2b4: goto state;
        case 0x15b2d8: goto again;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[4].ud[0] = sound(call);
        if (call.callGuest(8, kGetMidiState, 0x15b2b4))
            return;
    state:
        entry();
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x40;
            return call.close(0x10, {{31, 0}});
        }
        r[4].ud[0] = sound(call);
        if (call.callGuest(8, kGetMidiState, 0x15b2d8))
            return;
    again:
        entry();
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x15b2a0, 0x15b2b4, 0x15b2d8);

    DC_ROUTINE(0x15b390, "SetVoiceFile__FiPUiPc", calls, none) { setFile(call, kVoice, 0xb, {0x15b3b8, 0x15b3cc}); }
    DC_RESUMES(0x15b390, 0x15b3b8, 0x15b3cc);
    DC_ROUTINE(0x15b3f0, "SndVoiceLoad__Fi", calls, v0) { load(call, kVoice, {0x15b428, 0x15b440, 0x15b45c}); }
    DC_RESUMES(0x15b3f0, 0x15b428, 0x15b440, 0x15b45c);
    DC_ROUTINE(0x15b480, "SndVoiceLoadBG__FiPUiPi", calls, v0) { loadBG(call, kVoice, true, {0x15b4dc, 0x15b4f0}); }
    DC_RESUMES(0x15b480, 0x15b4dc, 0x15b4f0);
    DC_ROUTINE(0x15b530, "SndVoiceSyncBG__Fv", calls, v0) { syncBG(call, kVoice, {0x15b564, 0x15b590}); }
    DC_RESUMES(0x15b530, 0x15b564, 0x15b590);

    DC_ROUTINE(0x15b670, "SetSPSeFile__FiPUiPc", calls, none) { setFile(call, kSPSe, 0xc, {0x15b698, 0x15b6ac}); }
    DC_RESUMES(0x15b670, 0x15b698, 0x15b6ac);
    DC_ROUTINE(0x15b6d0, "SndSPSeLoad__Fi", calls, v0) { load(call, kSPSe, {0x15b708, 0x15b720, 0x15b73c}); }
    DC_RESUMES(0x15b6d0, 0x15b708, 0x15b720, 0x15b73c);
    // The SP SE's background read does not check the loaded set.
    DC_ROUTINE(0x15b760, "SndSPSeLoadBG__FiPUiPi", calls, v0) { loadBG(call, kSPSe, false, {0x15b7a4, 0x15b7b8}); }
    DC_RESUMES(0x15b760, 0x15b7a4, 0x15b7b8);
    DC_ROUTINE(0x15b800, "SndSPSeSyncBG__Fv", calls, v0) { syncBG(call, kSPSe, {0x15b834, 0x15b860}); }
    DC_RESUMES(0x15b800, 0x15b834, 0x15b860);

    // void LoadSoundInfo(SND_INFO *info, char *text, int size): the info cleared (memset, then again byte by byte),
    // made the one the tags fill (sndInfo), then the text's tags run (a CScriptInterpreter at sp + 0x50, the tag
    // table 0x266740, each tag's handler from the table at gp - 0x7910 with sp + 0x474). s3 info, s1 text, s2 size.
    DC_ROUTINE(0x15bab0, "LoadSoundInfo__FP8SND_INFOPci", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15bae8: goto cleared;
        case 0x15baf4: goto clear;
        case 0x15bb20: goto made;
        case 0x15bb34: goto script;
        case 0x15bb4c: goto next;
        case 0x15bb58: goto tag;
        case 0x15bb7c: goto handled;
        default: break;
        }
        call.open(0x8e0, saves);
        r[19] = r[4], r[18] = r[6], r[17] = r[5], r[16] = r[19];
        r[5] = {};
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x103568, 0x15bae8)) // memset
            return;
    cleared:
        r[3] = {};
        for (;;)
        {
            r[2].ud[0] = r[3].ud[0] < 0x10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x15baf4))
                return;
        clear:
            *at(call.ram, r[16].uw[0], 1) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        }
        world().sndInfoCount = 0;
        world().sndInfo = as(r[19].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x15f2b0, 0x15bb20)) // CScriptInterpreter::CScriptInterpreter
            return;
    made:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5] = r[17], r[6] = r[18];
        if (call.callGuest(8, 0x15f270, 0x15bb34)) // SetScript
            return;
    script:
        r[2].ud[0] = 0x260000;
        r[5].ud[0] = 0x266740;
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x15f250, 0x15bb4c)) // SetTAG
            return;
        for (;;)
        {
        next:
            r[4].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x15f100, 0x15bb58)) // GetNextTAG
                return;
        tag:
            if (sd(r[2].ud[0]) < 0)
                break;
            r[4].ud[0] = sx(call.sp() + 0x474);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(word(call, call.gpRelative(-0x7910) + r[3].uw[0]));
            if (call.callGuest(8, r[2].uw[0], 0x15bb7c))
                return;
        handled:
            if (call.checkpoint(32, 0x15bb4c))
                return;
        }
        call.close(0x8e0, saves);
    }
    DC_RESUMES(0x15bab0, 0x15bae8, 0x15baf4, 0x15bb20, 0x15bb34, 0x15bb4c, 0x15bb58, 0x15bb7c);

    // The sound info's tags: each copies its two values (the words its arguments point at) to the info.
    // void CommandREVERBE(void **args): the reverb (+ 0x00, + 0x04).
    DC_ROUTINE(0x15bbb0, "CommandREVERBE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        const uint32_t info = static_cast<uint32_t>(world().sndInfo);
        r[5].ud[0] = sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])));
        DC_FIELD(SndInfo, reverbMode, call.ram, info) = r[5].uw[0];
        r[4].ud[0] = sx(word(call, word(call, r[4].uw[0] + 4)));
        r[3].ud[0] = sx(info);
        DC_FIELD(SndInfo, reverbDepth, call.ram, info) = r[4].uw[0];
    }

    // void CommandTABLE(void **args): the SE tables (+ 0x08, + 0x0C).
    DC_ROUTINE(0x15bbe0, "CommandTABLE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        const uint32_t info = static_cast<uint32_t>(world().sndInfo);
        r[5].ud[0] = sx(word(call, DC_FIELD(InfoArgs, args[0], call.ram, r[4].uw[0])));
        DC_FIELD(SndInfo, seBankTable, call.ram, info) = r[5].uw[0];
        r[4].ud[0] = sx(word(call, word(call, r[4].uw[0] + 4)));
        r[3].ud[0] = sx(info);
        DC_FIELD(SndInfo, seMapTable, call.ram, info) = r[4].uw[0];
    }

    // float SndGetVolf(int, float): a sound effect's volume, from its table.
    DC_ROUTINE(0x15a970, "SndGetVolf__Fif", calls, f0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x15a98c: goto L15a98c;
        case 0x15a9b0: goto L15a9b0;
        case 0x15a9e8: goto L15a9e8;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        if (call.callGuest(8, 0x15a0b0, 0x15a98c)) // GetSeInfo
            return;
    L15a98c:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            if (call.callGuest(8, 0x143b60, 0x15a9b0)) // CSound::GetSeInfTbl
                return;
        L15a9b0:
            r[6].ud[0] = 0x40;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x4)));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
            }
            f[0] = bozo::ps2f::fromInt(r[6].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x15a9e8)) // fptosi
                return;
        L15a9e8:
            r[6] = r[2];
            if (sd(r[6].ud[0]) < 0)
            {
                r[6] = {};
            }
            r[1].ud[0] = sd(r[6].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[6].ud[0] = 0x7f;
            }
            r[2] = r[6];
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15a970, 0x15a98c, 0x15a9b0, 0x15a9e8);

    // SndExit(): it calls CSound::Stop, CSound::StopVoice, SndSeSeqInit, SndBgmInit, SndAmbientInit.
    DC_ROUTINE(0x159290, "SndExit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1592a8: goto L1592a8;
        case 0x1592b8: goto L1592b8;
        case 0x1592c8: goto L1592c8;
        case 0x1592d8: goto L1592d8;
        case 0x1592e8: goto L1592e8;
        case 0x1592f8: goto L1592f8;
        case 0x159308: goto L159308;
        case 0x159318: goto L159318;
        case 0x159328: goto L159328;
        case 0x159330: goto L159330;
        case 0x159338: goto L159338;
        case 0x159340: goto L159340;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        if (call.callGuest(8, 0x146910, 0x1592a8)) // CSound::Stop
            return;
    L1592a8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xf;
        if (call.callGuest(8, 0x146910, 0x1592b8)) // CSound::Stop
            return;
    L1592b8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x146910, 0x1592c8)) // CSound::Stop
            return;
    L1592c8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xe;
        if (call.callGuest(8, 0x146910, 0x1592d8)) // CSound::Stop
            return;
    L1592d8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x146910, 0x1592e8)) // CSound::Stop
            return;
    L1592e8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xd;
        if (call.callGuest(8, 0x146910, 0x1592f8)) // CSound::Stop
            return;
    L1592f8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xc;
        if (call.callGuest(8, 0x146910, 0x159308)) // CSound::Stop
            return;
    L159308:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        if (call.callGuest(8, 0x143bf0, 0x159318)) // CSound::StopVoice
            return;
    L159318:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x143bf0, 0x159328)) // CSound::StopVoice
            return;
    L159328:
        if (call.callGuest(8, 0x15aed0, 0x159330)) // SndSeSeqInit
            return;
    L159330:
        if (call.callGuest(8, 0x159930, 0x159338)) // SndBgmInit
            return;
    L159338:
        if (call.callGuest(8, 0x15b0f0, 0x159340)) // SndAmbientInit
            return;
    L159340:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x159290, 0x1592a8, 0x1592b8, 0x1592c8, 0x1592d8, 0x1592e8, 0x1592f8, 0x159308, 0x159318, 0x159328,
               0x159330, 0x159338, 0x159340);

    // SndStep(): it calls SndBgmFadeInOut, SndSeSeqStep, CSound::Step.
    DC_ROUTINE(0x159350, "SndStep__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x159360: goto L159360;
        case 0x159368: goto L159368;
        case 0x159374: goto L159374;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x159f90, 0x159360)) // SndBgmFadeInOut
            return;
    L159360:
        if (call.callGuest(8, 0x15afa0, 0x159368)) // SndSeSeqStep
            return;
    L159368:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x145f20, 0x159374)) // CSound::Step
            return;
    L159374:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x159350, 0x159360, 0x159368, 0x159374);

    // SndInitSeTable(): it calls CSound::GetSeNo.
    DC_ROUTINE(0x159390, "SndInitSeTable__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1593e8: goto L1593e8;
        case 0x1593b4: goto L1593b4;
        case 0x159468: goto L159468;
        case 0x159430: goto L159430;
        case 0x159408: goto L159408;
        case 0x1594f4: goto L1594f4;
        case 0x1594bc: goto L1594bc;
        case 0x159498: goto L159498;
        case 0x159584: goto L159584;
        case 0x15954c: goto L15954c;
        case 0x159524: goto L159524;
        case 0x1595f4: goto L1595f4;
        case 0x1595b4: goto L1595b4;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        goto L1593f0;
        for (;;)
        {
        L1593b4:
            r[4].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 1);
            r[3].ud[0] = 0x260000;
            r[3].ud[0] = 0x25dfb0;
            r[17].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SeTableEntry, program, call.ram, r[17].uw[0])));
            if (sd(r[5].ud[0]) >= 0)
            {
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SeTableEntry, note, call.ram, r[17].uw[0] + 0x1)));
                r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                if (call.callGuest(8, 0x143b70, 0x1593e8)) // CSound::GetSeNo
                    return;
            L1593e8:
                DC_FIELD(SeTableEntry, seNo, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1593f0:
            r[3].ud[0] = sd(r[16].ud[0]) < 2800 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1593b4))
                return;
        }
        r[17] = {};
        goto L159480;
        for (;;)
        {
        L159408:
            r[4].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = 0x260000;
            r[3].ud[0] = sx(0x265ba0u + r[4].uw[0]);
            r[18].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[18].ud[0] != 0)
            {
                r[16] = {};
                goto L159470;
            L159430:
                r[19].ud[0] = sx(r[18].uw[0] + (((r[16].uw[0] << 1) + r[16].uw[0]) << 1));
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SeTableEntry, program, call.ram, r[19].uw[0])));
                r[3].ud[0] = sx(0xffffff80);
                if (r[5].ud[0] != r[3].ud[0])
                {
                    if (sd(r[5].ud[0]) >= 0)
                    {
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SeTableEntry, note, call.ram, r[19].uw[0] + 0x1)));
                        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                        if (call.callGuest(8, 0x143b70, 0x159468)) // CSound::GetSeNo
                            return;
                    L159468:
                        DC_FIELD(SeTableEntry, seNo, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L159470:
                    r[3].ud[0] = sd(r[16].ud[0]) < 100 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x159430))
                            return;
                        goto L159430;
                    }
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L159480:
            r[3].ud[0] = sd(r[17].ud[0]) < 100 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x159408))
                return;
        }
        r[17] = {};
        goto L15950c;
        for (;;)
        {
        L159498:
            r[4].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(call.gpRelative(-0x7918) + r[4].uw[0]);
            r[18].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[18].ud[0] != 0)
            {
                r[16] = {};
                goto L1594fc;
            L1594bc:
                r[19].ud[0] = sx(r[18].uw[0] + (((r[16].uw[0] << 1) + r[16].uw[0]) << 1));
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SeTableEntry, program, call.ram, r[19].uw[0])));
                r[3].ud[0] = sx(0xffffff80);
                if (r[5].ud[0] != r[3].ud[0])
                {
                    if (sd(r[5].ud[0]) >= 0)
                    {
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SeTableEntry, note, call.ram, r[19].uw[0] + 0x1)));
                        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                        if (call.callGuest(8, 0x143b70, 0x1594f4)) // CSound::GetSeNo
                            return;
                    L1594f4:
                        DC_FIELD(SeTableEntry, seNo, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1594fc:
                    r[3].ud[0] = sd(r[16].ud[0]) < 200 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1594bc))
                            return;
                        goto L1594bc;
                    }
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L15950c:
            r[3].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x159498))
                return;
        }
        r[17] = {};
        goto L15959c;
        for (;;)
        {
        L159524:
            r[4].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = 0x260000;
            r[3].ud[0] = sx(0x266580u + r[4].uw[0]);
            r[18].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[18].ud[0] != 0)
            {
                r[16] = {};
                goto L15958c;
            L15954c:
                r[19].ud[0] = sx(r[18].uw[0] + (((r[16].uw[0] << 1) + r[16].uw[0]) << 1));
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SeTableEntry, program, call.ram, r[19].uw[0])));
                r[3].ud[0] = sx(0xffffff80);
                if (r[5].ud[0] != r[3].ud[0])
                {
                    if (sd(r[5].ud[0]) >= 0)
                    {
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SeTableEntry, note, call.ram, r[19].uw[0] + 0x1)));
                        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                        if (call.callGuest(8, 0x143b70, 0x159584)) // CSound::GetSeNo
                            return;
                    L159584:
                        DC_FIELD(SeTableEntry, seNo, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L15958c:
                    r[3].ud[0] = sd(r[16].ud[0]) < 100 ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x15954c))
                            return;
                        goto L15954c;
                    }
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L15959c:
            r[3].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x159524))
                return;
        }
        r[16] = {};
        goto L1595fc;
    L1595b4:
        r[4].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 1);
        r[3].ud[0] = 0x260000;
        r[17].ud[0] = sx(0x2665b0u + r[4].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SeTableEntry, program, call.ram, r[17].uw[0])));
        r[3].ud[0] = sx(0xffffff80);
        if (r[5].ud[0] != r[3].ud[0])
        {
            if (sd(r[5].ud[0]) >= 0)
            {
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SeTableEntry, note, call.ram, r[17].uw[0] + 0x1)));
                r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                if (call.callGuest(8, 0x143b70, 0x1595f4)) // CSound::GetSeNo
                    return;
            L1595f4:
                DC_FIELD(SeTableEntry, seNo, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1595fc:
            r[3].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1595b4))
                    return;
                goto L1595b4;
            }
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x159390, 0x1593e8, 0x1593b4, 0x159468, 0x159430, 0x159408, 0x1594f4, 0x1594bc, 0x159498, 0x159584,
               0x15954c, 0x159524, 0x1595f4, 0x1595b4);

    // SndSyncBG(): it calls SndBgmSyncBG, SndSoundSyncBG, SndSPSeSyncBG, SndVoiceSyncBG.
    DC_ROUTINE(0x159670, "SndSyncBG__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x159680: goto L159680;
        case 0x15969c: goto L15969c;
        case 0x1596b8: goto L1596b8;
        case 0x1596d4: goto L1596d4;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x159ab0, 0x159680)) // SndBgmSyncBG
            return;
    L159680:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            if (call.callGuest(8, 0x15a630, 0x15969c)) // SndSoundSyncBG
                return;
        L15969c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L1596e0;
            }
            if (call.callGuest(8, 0x15b800, 0x1596b8)) // SndSPSeSyncBG
                return;
        L1596b8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L1596e0;
            }
            if (call.callGuest(8, 0x15b530, 0x1596d4)) // SndVoiceSyncBG
                return;
        L1596d4:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
    L1596e0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x159670, 0x159680, 0x15969c, 0x1596b8, 0x1596d4);

    // SndSetCamera(CCamera *): it calls CCamera::GetPos, CCamera::GetDir.
    DC_ROUTINE(0x1596f0, "SndSetCamera__FP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x159710: goto L159710;
        case 0x159724: goto L159724;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = 0x1cfb510;
        if (call.callGuest(8, 0x124670, 0x159710)) // CCamera::GetPos
            return;
    L159710:
        r[4] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = 0x1cfb520;
        if (call.callGuest(8, 0x1243a0, 0x159724)) // CCamera::GetDir
            return;
    L159724:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1596f0, 0x159710, 0x159724);

    // GetPortNo(int): it calls GetSeInfo.
    DC_ROUTINE(0x15a200, "GetPortNo__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15a210: goto L15a210;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x15a0b0, 0x15a210)) // GetSeInfo
            return;
    L15a210:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x3)));
        if (sd(r[2].ud[0]) >= 0)
        {
        }
        else
        {
            r[2].ud[0] = 0xe;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15a200, 0x15a210);

    // GetSoundFile(int, char *, char *): it calls sprintf.
    DC_ROUTINE(0x15a240, "GetSoundFile__FiPcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15a274: goto L15a274;
        case 0x15a28c: goto L15a28c;
        case 0x15a2a4: goto L15a2a4;
        default: break;
        }
        call.open(0x40, saves);
        r[3] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299fb0;
        r[6] = r[3];
        if (call.callGuest(8, 0x105058, 0x15a274)) // sprintf
            return;
    L15a274:
        r[4] = r[17];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299fc0;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x15a28c)) // sprintf
            return;
    L15a28c:
        r[4] = r[16];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f78;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x15a2a4)) // sprintf
            return;
    L15a2a4:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x15a240, 0x15a274, 0x15a28c, 0x15a2a4);

    // SndStopAllSe(): it calls CSound::Stop, SndAmbientInit, CSound::StopVoice.
    DC_ROUTINE(0x15a450, "SndStopAllSe__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15a468: goto L15a468;
        case 0x15a478: goto L15a478;
        case 0x15a488: goto L15a488;
        case 0x15a498: goto L15a498;
        case 0x15a4a8: goto L15a4a8;
        case 0x15a4b8: goto L15a4b8;
        case 0x15a4c8: goto L15a4c8;
        case 0x15a4d0: goto L15a4d0;
        case 0x15a4e0: goto L15a4e0;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xf;
        if (call.callGuest(8, 0x146910, 0x15a468)) // CSound::Stop
            return;
    L15a468:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x146910, 0x15a478)) // CSound::Stop
            return;
    L15a478:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xe;
        if (call.callGuest(8, 0x146910, 0x15a488)) // CSound::Stop
            return;
    L15a488:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x146910, 0x15a498)) // CSound::Stop
            return;
    L15a498:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xd;
        if (call.callGuest(8, 0x146910, 0x15a4a8)) // CSound::Stop
            return;
    L15a4a8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xc;
        if (call.callGuest(8, 0x146910, 0x15a4b8)) // CSound::Stop
            return;
    L15a4b8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 0xb;
        if (call.callGuest(8, 0x146910, 0x15a4c8)) // CSound::Stop
            return;
    L15a4c8:
        if (call.callGuest(8, 0x15b0f0, 0x15a4d0)) // SndAmbientInit
            return;
    L15a4d0:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x143bf0, 0x15a4e0)) // CSound::StopVoice
            return;
    L15a4e0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15a450, 0x15a468, 0x15a478, 0x15a488, 0x15a498, 0x15a4a8, 0x15a4b8, 0x15a4c8, 0x15a4d0, 0x15a4e0);

    // SndSePlay(int, float, float, int): it calls GetSeInfo, SndGetVolf, SndGetPanf, GetPortNo, CSound::SE_Play.
    DC_ROUTINE(0x15a760, "SndSePlay__Fiffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x15a790: goto L15a790;
        case 0x15a7a4: goto L15a7a4;
        case 0x15a7b4: goto L15a7b4;
        case 0x15a7d4: goto L15a7d4;
        case 0x15a7f8: goto L15a7f8;
        default: break;
        }
        call.open(0x60, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        f[20] = f[13];
        r[18] = r[5];
        if (call.callGuest(8, 0x15a0b0, 0x15a790)) // GetSeInfo
            return;
    L15a790:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            if (call.callGuest(8, 0x15a970, 0x15a7a4)) // SndGetVolf
                return;
        L15a7a4:
            r[17] = r[2];
            f[12] = f[20];
            if (call.callGuest(8, 0x15aa30, 0x15a7b4)) // SndGetPanf
                return;
        L15a7b4:
            r[8] = r[2];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x4)));
            if (sd(r[2].ud[0]) < 0)
            {
                r[17].ud[0] = 0x7f;
            }
            r[4] = r[19];
            if (call.callGuest(8, 0x15a200, 0x15a7d4)) // GetPortNo
                return;
        L15a7d4:
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0] + 0x1)));
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5] = r[2];
            r[9].ud[0] = 0x7f;
            r[10] = r[17];
            r[11] = r[18];
            if (call.callGuest(8, 0x1455f0, 0x15a7f8)) // CSound::SE_Play
                return;
        }
    L15a7f8:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x60, saves);
    }
    DC_RESUMES(0x15a760, 0x15a790, 0x15a7a4, 0x15a7b4, 0x15a7d4, 0x15a7f8);

    // SndSePlay(int, float *, float, float): it calls SndGetVolPan, SndSePlay.
    DC_ROUTINE(0x15a820, "SndSePlay__FiPfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15a884: goto L15a884;
        case 0x15a89c: goto L15a89c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[6] = r[5];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15a854;
        }
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
    L15a854:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[13], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15a874;
        }
        r[2].ud[0] = 0x43fa0000;
        f[13] = r[2].uw[0];
    L15a874:
        r[4].ud[0] = sx(call.sp() + 0x28);
        r[5].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x15ac00, 0x15a884)) // SndGetVolPan
            return;
    L15a884:
        r[4] = r[16];
        f[12] = DC_MEMBER(SndSePlayAtFrame, volume, call.ram, call.sp() + 0x28);
        f[13] = DC_MEMBER(SndSePlayAtFrame, pan, call.ram, call.sp() + 0x2c);
        r[5] = {};
        if (call.callGuest(8, 0x15a760, 0x15a89c)) // SndSePlay
            return;
    L15a89c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15a820, 0x15a884, 0x15a89c);

    // SndSeStop(int, int): it calls GetSeInfo, GetPortNo, CSound::SE_Stop.
    DC_ROUTINE(0x15a8b0, "SndSeStop__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15a8c4: goto L15a8c4;
        case 0x15a8d8: goto L15a8d8;
        case 0x15a8f0: goto L15a8f0;
        default: break;
        }
        call.open(0x10, saves);
        r[8] = r[5];
        if (call.callGuest(8, 0x15a0b0, 0x15a8c4)) // GetSeInfo
            return;
    L15a8c4:
        r[7] = r[2];
        if (r[7].ud[0] != 0)
        {
            if (call.callGuest(8, 0x15a200, 0x15a8d8)) // GetPortNo
                return;
        L15a8d8:
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0] + 0x1)));
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5] = r[2];
            if (call.callGuest(8, 0x145af0, 0x15a8f0)) // CSound::SE_Stop
                return;
        }
    L15a8f0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15a8b0, 0x15a8c4, 0x15a8d8, 0x15a8f0);

    // SndSetSeVol(int, int, int): it calls GetSeInfo, GetPortNo, CSound::SE_SetVol.
    DC_ROUTINE(0x15a900, "SndSetSeVol__Fiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15a934: goto L15a934;
        case 0x15a948: goto L15a948;
        case 0x15a960: goto L15a960;
        default: break;
        }
        call.open(0x10, saves);
        r[8] = r[5];
        r[9] = r[6];
        if (sd(r[8].ud[0]) < 0)
            goto L15a924;
        r[1].ud[0] = sd(r[8].ud[0]) < 128 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L15a924:
        }
        else
        {
            if (call.callGuest(8, 0x15a0b0, 0x15a934)) // GetSeInfo
                return;
        L15a934:
            r[7] = r[2];
            if (r[7].ud[0] != 0)
            {
                if (call.callGuest(8, 0x15a200, 0x15a948)) // GetPortNo
                    return;
            L15a948:
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0])));
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[7].uw[0] + 0x1)));
                r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                r[5] = r[2];
                if (call.callGuest(8, 0x145880, 0x15a960)) // CSound::SE_SetVol
                    return;
            }
        }
    L15a960:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15a900, 0x15a934, 0x15a948, 0x15a960);

    // SndGetPanf(float): it calls fptosi.
    DC_ROUTINE(0x15aa30, "SndGetPanf__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15aa90: goto L15aa90;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15aa58;
        }
        f[12] = f[0];
    L15aa58:
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L15aa78;
        }
        f[12] = f[0];
    L15aa78:
        r[2].ud[0] = 0x427c0000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[12]);
        if (call.callGuest(8, 0x1110b0, 0x15aa90)) // fptosi
            return;
    L15aa90:
        r[2].ud[0] = sx(r[2].uw[0] + 0x40);
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15aa30, 0x15aa90);

    // SndSetSeVolf(int, float, int): it calls GetSeInfo, SndGetVolf, SndSetSeVol.
    DC_ROUTINE(0x15aab0, "SndSetSeVolf__Fifi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15aad0: goto L15aad0;
        case 0x15aae0: goto L15aae0;
        case 0x15aaf4: goto L15aaf4;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x15a0b0, 0x15aad0)) // GetSeInfo
            return;
    L15aad0:
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x15a970, 0x15aae0)) // SndGetVolf
                return;
        L15aae0:
            r[4] = r[17];
            r[5] = r[2];
            r[6] = r[16];
            if (call.callGuest(8, 0x15a900, 0x15aaf4)) // SndSetSeVol
                return;
        }
    L15aaf4:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15aab0, 0x15aad0, 0x15aae0, 0x15aaf4);

    // SndSetSePanf(int, float, int): it calls GetSeInfo, SndGetPanf, GetPortNo, CSound::SE_SetPan.
    DC_ROUTINE(0x15ab10, "SndSetSePanf__Fifi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15ab34: goto L15ab34;
        case 0x15ab48: goto L15ab48;
        case 0x15ab58: goto L15ab58;
        case 0x15ab74: goto L15ab74;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        if (call.callGuest(8, 0x15a0b0, 0x15ab34)) // GetSeInfo
            return;
    L15ab34:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            if (call.callGuest(8, 0x15aa30, 0x15ab48)) // SndGetPanf
                return;
        L15ab48:
            r[8] = r[2];
            r[4] = r[18];
            if (call.callGuest(8, 0x15a200, 0x15ab58)) // GetPortNo
                return;
        L15ab58:
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0] + 0x1)));
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5] = r[2];
            r[9] = r[17];
            if (call.callGuest(8, 0x145990, 0x15ab74)) // CSound::SE_SetPan
                return;
        }
    L15ab74:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x15ab10, 0x15ab34, 0x15ab48, 0x15ab58, 0x15ab74);

    // SndPlayFootSound(int, int, float *): it calls SndGetVolPan, SndSePlay.
    DC_ROUTINE(0x15ab90, "SndPlayFootSound__FiiPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15abcc: goto L15abcc;
        case 0x15abe4: goto L15abe4;
        default: break;
        }
        call.open(0x30, saves);
        r[3].ud[0] = sd(r[0].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        r[16].ud[0] = sx(r[3].uw[0] + ((r[4].uw[0] << 2) + 0x1f4));
        f[13] = 0x43960000;
        r[2].ud[0] = 0x42480000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x28);
        r[5].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x15ac00, 0x15abcc)) // SndGetVolPan
            return;
    L15abcc:
        r[4] = r[16];
        f[12] = DC_MEMBER(SndPlayFootSoundFrame, volume, call.ram, call.sp() + 0x28);
        f[13] = DC_MEMBER(SndPlayFootSoundFrame, pan, call.ram, call.sp() + 0x2c);
        r[5] = {};
        if (call.callGuest(8, 0x15a760, 0x15abe4)) // SndSePlay
            return;
    L15abe4:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15ab90, 0x15abcc, 0x15abe4);

    // SndGetVolPan(float *, float *, float *, float, float): it calls DistVector, sceVu0CopyVector, sceVu0Normalize,
    // sceVu0SubVector, sceVu0InnerProduct.
    DC_ROUTINE(0x15ac00, "SndGetVolPan__FPfPfPfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x15ac48: goto L15ac48;
        case 0x15acac: goto L15acac;
        case 0x15acc4: goto L15acc4;
        case 0x15acf4: goto L15acf4;
        case 0x15ad08: goto L15ad08;
        case 0x15ad18: goto L15ad18;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        f[21] = f[12];
        f[20] = f[13];
        r[4] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = 0x1cfb510;
        if (call.callGuest(8, 0x123590, 0x15ac48)) // DistVector
            return;
    L15ac48:
        f[2] = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[0], f[21]), bozo::fsub(call.ctx, f[20], f[21]));
        r[2].ud[0] = 0x3f800000;
        f[1] = bozo::fsub(call.ctx, r[2].uw[0], f[2]);
        {
            const bool c = bozo::ps2f::le(f[0], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L15ac78;
        }
        f[1] = 0;
    L15ac78:
        {
            const bool c = bozo::ps2f::lt(f[0], f[21]);
            call.leaveCondition(c);
            if (!c)
                goto L15ac90;
        }
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
    L15ac90:
        word(call, r[18].uw[0]) = f[1];
        word(call, r[17].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1d00000;
        r[5].ud[0] = 0x1cfb520;
        if (call.callGuest(8, 0x121830, 0x15acac)) // sceVu0CopyVector
            return;
    L15acac:
        r[19].ud[0] = sx(call.sp() + 0x64);
        DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x15acc4)) // sceVu0Normalize
            return;
    L15acc4:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74) = 0;
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) ^ 0x80000000;
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[16];
        r[2].ud[0] = 0x1d00000;
        r[6].ud[0] = 0x1cfb510;
        if (call.callGuest(8, 0x1217b8, 0x15acf4)) // sceVu0SubVector
            return;
    L15acf4:
        DC_MEMBER(FVector, y, call.ram, r[19].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x15ad08)) // sceVu0Normalize
            return;
    L15ad08:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121620, 0x15ad18)) // sceVu0InnerProduct
            return;
    L15ad18:
        f[1] = f[0] ^ 0x80000000;
        r[3].ud[0] = 1;
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15ad3c;
        }
        r[3].ud[0] = sx(0xffffffff);
    L15ad3c:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15ad60;
        }
        f[1] = f[1] ^ 0x80000000;
    L15ad60:
        f[1] = bozo::fmul(call.ctx, f[1], f[1]);
        f[0] = gpWord(call, -0x7f2c);
        f[1] = bozo::fmul(call.ctx, f[0], bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[3].uw[0]), bozo::fmul(call.ctx, f[1], f[1])));
        word(call, r[17].uw[0]) = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15ada8;
        }
        f[1] = f[1] ^ 0x80000000;
    L15ada8:
        f[0] = word(call, r[18].uw[0]);
        f[1] = bozo::fmul(call.ctx, f[0], bozo::fadd(call.ctx, gpWord(call, -0x7f2c), bozo::fmul(call.ctx, gpWord(call, -0x7f84), f[1])));
        word(call, r[18].uw[0]) = f[1];
        f[0] = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7f28));
        word(call, r[18].uw[0]) = f[0];
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x15ac00, 0x15ac48, 0x15acac, 0x15acc4, 0x15acf4, 0x15ad08, 0x15ad18);

    // InitSeSeq(SND_SE_SEQ *): a leaf (no calls).
    DC_ROUTINE(0x15ae00, "InitSeSeq__FP10SND_SE_SEQ", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(SeSequence, seNo, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        return;
    }

    // GetSeSeq(int *, int, int): a leaf (no calls).
    DC_ROUTINE(0x15ae10, "GetSeSeq__FPiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x15ae24: goto L15ae24;
        case 0x15ae70: goto L15ae70;
        default: break;
        }
        r[8] = {};
        word(call, r[4].uw[0]) = 0;
        r[7] = {};
        goto L15ae50;
    L15ae24:
        r[2].ud[0] = 0x1d00000;
        r[3].ud[0] = sx(0x1cfb530u + (r[7].uw[0] << 3));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, seNo, call.ram, r[3].uw[0])));
        if (sd(r[2].ud[0]) < 0)
        {
            r[8] = r[3];
        }
        else
        {
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L15ae50:
            r[2].ud[0] = sd(r[7].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15ae24))
                    return;
                goto L15ae24;
            }
        }
        if (sd(r[5].ud[0]) >= 0)
        {
            r[7] = {};
            goto L15aeb8;
            for (;;)
            {
            L15ae70:
                r[9].ud[0] = sx(r[7].uw[0] << 3);
                r[2].ud[0] = 0x1d00000;
                r[2].ud[0] = sx(0x1cfb530u + r[9].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, seNo, call.ram, r[2].uw[0])));
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = 0x1d00000;
                    r[3].ud[0] = sx(0x1cfb536u + r[9].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(SeSequence, pan, call.ram, r[3].uw[0])));
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        word(call, r[4].uw[0]) = r[3].uw[0];
                        goto L15aec8;
                    }
                }
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L15aeb8:
                r[2].ud[0] = sd(r[7].ud[0]) < 32 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x15ae70))
                    return;
            }
        }
        r[2] = r[8];
    L15aec8:
        return;
    }
    DC_RESUMES(0x15ae10, 0x15ae24, 0x15ae70);

    // SndSeSeqInit(): it calls InitSeSeq.
    DC_ROUTINE(0x15aed0, "SndSeSeqInit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15aefc: goto L15aefc;
        case 0x15aee4: goto L15aee4;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = {};
        goto L15af00;
        for (;;)
        {
        L15aee4:
            r[3].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cfb530;
            r[4].ud[0] = sx(r[3].uw[0] + (r[5].uw[0] << 3));
            if (call.callGuest(8, 0x15ae00, 0x15aefc)) // InitSeSeq
                return;
        L15aefc:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L15af00:
            r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x15aee4))
                return;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15aed0, 0x15aefc, 0x15aee4);

    // SndSeSeqPlayStop(int, int, int): it calls GetSeSeq.
    DC_ROUTINE(0x15af20, "SndSeSeqPlayStop__Fiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15af40: goto L15af40;
        default: break;
        }
        call.open(0x20, saves);
        r[11] = r[4];
        r[10] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x1c);
        r[5] = r[11];
        if (call.callGuest(8, 0x15ae10, 0x15af40)) // GetSeSeq
            return;
    L15af40:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[11].uw[0]);
            half(call, r[2].uw[0] + 0x2) = static_cast<uint16_t>(r[10].uw[0]);
            r[3].ud[0] = sx(word(call, call.sp() + 0x1c));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 1;
                half(call, r[2].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
            }
            else
            {
                half(call, r[2].uw[0] + 0x4) = static_cast<uint16_t>(0);
            }
            half(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(r[6].uw[0]);
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x15af20, 0x15af40);

    // SndSeSeqStep(): it calls SndSePlay, SndSeStop, InitSeSeq.
    DC_ROUTINE(0x15afa0, "SndSeSeqStep__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15aff4: goto L15aff4;
        case 0x15b018: goto L15b018;
        case 0x15b024: goto L15b024;
        case 0x15afbc: goto L15afbc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        goto L15b034;
        for (;;)
        {
        L15afbc:
            r[3].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cfb530;
            r[17].ud[0] = sx(r[3].uw[0] + (r[16].uw[0] << 3));
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, seNo, call.ram, r[17].uw[0])));
            if (sd(r[4].ud[0]) >= 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, count, call.ram, r[17].uw[0])));
                if (r[3].ud[0] == 0)
                {
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, pan, call.ram, r[17].uw[0])));
                    r[5].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x15a6b0, 0x15aff4)) // SndSePlay
                        return;
                }
            L15aff4:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, count, call.ram, r[17].uw[0])));
                r[3].ud[0] = sd(r[4].ud[0]) < sd(static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, length, call.ram, r[17].uw[0])))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, seNo, call.ram, r[17].uw[0])));
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, pan, call.ram, r[17].uw[0])));
                    if (call.callGuest(8, 0x15a8b0, 0x15b018)) // SndSeStop
                        return;
                L15b018:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x15ae00, 0x15b024)) // InitSeSeq
                        return;
                }
            L15b024:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, count, call.ram, r[17].uw[0])));
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                DC_FIELD(SeSequence, count, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L15b034:
            r[3].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x15afbc))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15afa0, 0x15aff4, 0x15b018, 0x15b024, 0x15afbc);

    // SndSeSeqAllStop(): it calls SndSeStop, InitSeSeq.
    DC_ROUTINE(0x15b060, "SndSeSeqAllStop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15b0a4: goto L15b0a4;
        case 0x15b0b0: goto L15b0b0;
        case 0x15b07c: goto L15b07c;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = {};
        goto L15b0c0;
        for (;;)
        {
        L15b07c:
            r[3].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cfb530;
            r[16].ud[0] = sx(r[3].uw[0] + (r[17].uw[0] << 3));
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, seNo, call.ram, r[16].uw[0])));
            if (sd(r[4].ud[0]) >= 0)
            {
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, pan, call.ram, r[16].uw[0])));
                if (call.callGuest(8, 0x15a8b0, 0x15b0a4)) // SndSeStop
                    return;
            L15b0a4:
                r[4] = r[16];
                if (call.callGuest(8, 0x15ae00, 0x15b0b0)) // InitSeSeq
                    return;
            L15b0b0:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeSequence, count, call.ram, r[16].uw[0])));
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                DC_FIELD(SeSequence, count, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L15b0c0:
            r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x15b07c))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15b060, 0x15b0a4, 0x15b0b0, 0x15b07c);

    // GetVoiceFile(int, char *, char *): it calls sprintf.
    DC_ROUTINE(0x15b310, "GetVoiceFile__FiPcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15b344: goto L15b344;
        case 0x15b35c: goto L15b35c;
        case 0x15b374: goto L15b374;
        default: break;
        }
        call.open(0x40, saves);
        r[3] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299fd8;
        r[6] = r[3];
        if (call.callGuest(8, 0x105058, 0x15b344)) // sprintf
            return;
    L15b344:
        r[4] = r[17];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299fe0;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x15b35c)) // sprintf
            return;
    L15b35c:
        r[4] = r[16];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f78;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x15b374)) // sprintf
            return;
    L15b374:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x15b310, 0x15b344, 0x15b35c, 0x15b374);

    // GetSPInfo(int): a leaf (no calls).
    DC_ROUTINE(0x15b5b0, "GetSPInfo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L15b5d0;
        }
        r[2] = {};
        goto L15b5e8;
    L15b5d0:
        r[3].ud[0] = sx(((r[4].uw[0] << 1) + r[4].uw[0]) << 1);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = sx(0x2665b0u + r[3].uw[0]);
    L15b5e8:
        return;
    }

    // GetSPSeFile(int, char *, char *): it calls sprintf.
    DC_ROUTINE(0x15b5f0, "GetSPSeFile__FiPcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15b624: goto L15b624;
        case 0x15b63c: goto L15b63c;
        case 0x15b654: goto L15b654;
        default: break;
        }
        call.open(0x40, saves);
        r[3] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299ff8;
        r[6] = r[3];
        if (call.callGuest(8, 0x105058, 0x15b624)) // sprintf
            return;
    L15b624:
        r[4] = r[17];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a000;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x15b63c)) // sprintf
            return;
    L15b63c:
        r[4] = r[16];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299f78;
        r[6].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x105058, 0x15b654)) // sprintf
            return;
    L15b654:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x15b5f0, 0x15b624, 0x15b63c, 0x15b654);

    // SndSPSePlay(int, int): it calls GetSPInfo, CSound::SE_Play.
    DC_ROUTINE(0x15b880, "SndSPSePlay__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15b894: goto L15b894;
        case 0x15b8c8: goto L15b8c8;
        case 0x15b8ec: goto L15b8ec;
        default: break;
        }
        call.open(0x10, saves);
        r[8] = r[5];
        if (call.callGuest(8, 0x15b5b0, 0x15b894)) // GetSPInfo
            return;
    L15b894:
        if (r[2].ud[0] != 0)
        {
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SeTableEntry, seNo, call.ram, r[2].uw[0])));
            if (sd(r[6].ud[0]) < 0)
            {
                r[8].ud[0] = 0x40;
            }
            if (sd(r[8].ud[0]) < 0)
            {
                r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                r[5].ud[0] = 0xc;
                r[7] = {};
                if (call.callGuest(8, 0x1457c0, 0x15b8c8)) // CSound::SE_Play
                    return;
            L15b8c8:
                goto L15b8ec;
            }
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1)));
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5].ud[0] = 0xc;
            r[9] = {};
            if (call.callGuest(8, 0x145820, 0x15b8ec)) // CSound::SE_Play
                return;
        }
    L15b8ec:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15b880, 0x15b894, 0x15b8c8, 0x15b8ec);

    // SndSPSeStop(int): it calls GetSPInfo, CSound::SE_Stop.
    DC_ROUTINE(0x15b900, "SndSPSeStop__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x15b910: goto L15b910;
        case 0x15b934: goto L15b934;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x15b5b0, 0x15b910)) // GetSPInfo
            return;
    L15b910:
        if (r[2].ud[0] != 0)
        {
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SeTableEntry, program, call.ram, r[2].uw[0])));
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SeTableEntry, note, call.ram, r[2].uw[0] + 0x1)));
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5].ud[0] = 0xc;
            r[8] = {};
            if (call.callGuest(8, 0x145af0, 0x15b934)) // CSound::SE_Stop
                return;
        }
    L15b934:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x15b900, 0x15b910, 0x15b934);

    // SndSetSPSeVolf(int, float): it calls GetSPInfo, CSound::GetSeInfTbl, fptosi, CSound::SE_SetVol.
    DC_ROUTINE(0x15b950, "SndSetSPSeVolf__Fif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x15b96c: goto L15b96c;
        case 0x15b984: goto L15b984;
        case 0x15b9ac: goto L15b9ac;
        case 0x15b9e8: goto L15b9e8;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        if (call.callGuest(8, 0x15b5b0, 0x15b96c)) // GetSPInfo
            return;
    L15b96c:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            if (call.callGuest(8, 0x143b60, 0x15b984)) // CSound::GetSeInfTbl
                return;
        L15b984:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(SeTableEntry, seNo, call.ram, r[16].uw[0] + 0x4)));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (r[3].uw[0] + r[2].uw[0]) + 0x2)));
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x15b9ac)) // fptosi
                return;
        L15b9ac:
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
            }
            r[1].ud[0] = sd(r[2].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x7f;
            }
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(SeTableEntry, program, call.ram, r[16].uw[0])));
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(SeTableEntry, note, call.ram, r[16].uw[0] + 0x1)));
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5].ud[0] = 0xc;
            r[8] = r[2];
            r[9] = {};
            if (call.callGuest(8, 0x145880, 0x15b9e8)) // CSound::SE_SetVol
                return;
        }
    L15b9e8:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_RESUMES(0x15b950, 0x15b96c, 0x15b984, 0x15b9ac, 0x15b9e8);

    // SndSetSPSePanf(int, float): it calls GetSPInfo, fptosi, CSound::SE_SetPan.
    DC_ROUTINE(0x15ba00, "SndSetSPSePanf__Fif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x15ba54: goto L15ba54;
        case 0x15ba78: goto L15ba78;
        case 0x15ba94: goto L15ba94;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L15ba2c;
        }
        f[12] = f[0];
    L15ba2c:
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L15ba4c;
        }
        f[12] = f[0];
    L15ba4c:
        if (call.callGuest(8, 0x15b5b0, 0x15ba54)) // GetSPInfo
            return;
    L15ba54:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 0x427c0000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[12]);
            if (call.callGuest(8, 0x1110b0, 0x15ba78)) // fptosi
                return;
        L15ba78:
            r[7].ud[0] = sx(r[2].uw[0] + 0x40);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(SeTableEntry, seNo, call.ram, r[16].uw[0] + 0x4)));
            r[4].ud[0] = sx(call.gpRelative(-0x72c4));
            r[5].ud[0] = 0xc;
            r[8] = {};
            if (call.callGuest(8, 0x145aa0, 0x15ba94)) // CSound::SE_SetPan
                return;
        }
    L15ba94:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x15ba00, 0x15ba54, 0x15ba78, 0x15ba94);
}
