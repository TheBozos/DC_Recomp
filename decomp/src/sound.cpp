// The sound module's state (the original's snd.cpp): which sound set, voice set, SP SE set and ambience are loaded,
// the files being read for them in the background, the read buffer, the sound info the set's script fills. It left
// guest RAM for the native world (world.h: snd..., ambient...), so every routine that reads or writes it is here
// (the background music's in bgm.cpp), written register by register and resumable at each of its calls. The sound
// itself (CSound at gp - 0x72C4) stays the original's.
#include "chain.h"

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
    DC_FUNCTION(0x1591a0, "SndInit__Fv", void, SndInit, ())
    {
        World &w = world();
        if (w.sndInitDone)
            return;
        CSound_Init(0x2a252c, 0, 0, 0, 0);
        w.sndInitDone = 1;
        SndInitialize(4, 30, 4, 5);
    }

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
    DC_FUNCTION(0x159630, "SndSetReadBuffer__FPUi", void, SndSetReadBuffer, (int buffer))
    {
        int i = buffer & 63;
        if (buffer < 0 && i)
            i -= 64;
        if (i)
            buffer += 64 - i;
        world().sndReadBuffer = buffer;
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
    DC_FUNCTION(0x15a440, "SndGetNowSetNo__Fv", int, SndGetNowSetNo, ())
    {
        return world().sndSetNo;
    }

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
    DC_FUNCTION(0x15b0f0, "SndAmbientInit__Fv", int, SndAmbientInit, ())
    {
        World &w = world();
        w.ambientNo = -1;
        w.ambientPlaying = 0;
        w.ambientVol = 0;
        return 1;
    }

    // void SndAmbientPlay(int no): the ambience played (SQ_Play(1, no)) at its default volume, unless it already is.
    // s0 no.
    DC_FUNCTION(0x15b110, "SndAmbientPlay__Fi", void, SndAmbientPlay, (int no))
    {
        World &w = world();
        if (w.ambientNo == no && w.ambientPlaying == 1)
            return;
        SndAmbientStop();
        CSound_SQ_Play(0x2a252c, 1, no);
        w.ambientNo = no;
        w.ambientVol = SndGetAmbientDefaultVol();
        w.ambientPlaying = 1;
    }

    // void SndAmbientStop(): a playing ambience stopped (Stop(1)).
    DC_FUNCTION(0x15b190, "SndAmbientStop__Fv", void, SndAmbientStop, ())
    {
        World &w = world();
        if (w.ambientNo < 0)
            return;
        if (!w.ambientPlaying)
            return;
        CSound_Stop(0x2a252c, 1);
        w.ambientPlaying = 0;
    }

    // void SndAmbientSetVol(int vol): the ambience's volume (>= 128: 127) set (SetVol(1, vol)) when it changes.
    DC_FUNCTION(0x15b1e0, "SndAmbientSetVol__Fi", void, SndAmbientSetVol, (int vol))
    {
        World &w = world();
        int n = vol;
        if (w.ambientNo < 0)
            return;
        if (w.ambientVol == n)
            return;
        if (n < 0)
            return;
        if (n >= 128)
            n = 127;
        w.ambientVol = n;
        CSound_SetVol(0x2a252c, 1, n);
    }

    // void SndAmbientSetVolf(float scale): the ambience at its default volume times scale (fptosi). f20 kept at sp.
    DC_FUNCTION(0x15b240, "SndAmbientSetVolf__Ff", void, SndAmbientSetVolf, (Float scale))
    {
        if (world().ambientNo < 0)
            return;
        SndAmbientSetVol(fptosi(Float(SndGetAmbientDefaultVol()) * scale));
    }

    // int SndGetAmbientDefaultVol(): the ambience's own volume (the set's sequence table, GetMidiState + 0x130,
    // its + 0x0C), 0x40 when it has none.
    DC_FUNCTION(0x15b2a0, "SndGetAmbientDefaultVol__Fv", int, SndGetAmbientDefaultVol, ())
    {
        World &w = world();
        int midiState2 = CSound_GetMidiState(0x2a252c);
        if (!*Pointer<uint32_t>(midiState2 + (w.ambientNo << 2) + 304))
            return 64;
        int midiState3 = CSound_GetMidiState(0x2a252c);
        return *Pointer<uint32_t>(*Pointer<uint32_t>(midiState3 + (w.ambientNo << 2) + 304) + 12);
    }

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
    DC_FUNCTION(0x15bbb0, "CommandREVERBE__FPPv", void, CommandREVERBE, (Pointer<InfoArgs> a0))
    {
        uint32_t sndInfo = world().sndInfo;
        Pointer<SndInfo>(sndInfo)->reverbMode = *Pointer<uint32_t>(a0->args[0]);
        Pointer<SndInfo>(sndInfo)->reverbDepth = *Pointer<uint32_t>(*Pointer<uint32_t>(a0.address + 4));
    }

    // void CommandTABLE(void **args): the SE tables (+ 0x08, + 0x0C).
    DC_FUNCTION(0x15bbe0, "CommandTABLE__FPPv", void, CommandTABLE, (Pointer<InfoArgs> args))
    {
        uint32_t sndInfo = world().sndInfo;
        Pointer<SndInfo>(sndInfo)->seBankTable = *Pointer<uint32_t>(args->args[0]);
        Pointer<SndInfo>(sndInfo)->seMapTable = *Pointer<uint32_t>(*Pointer<uint32_t>(args.address + 4));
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
    DC_FUNCTION(0x159290, "SndExit__Fv", int, SndExit, ())
    {
        CSound_Stop(0x2a252c, 0);
        CSound_Stop(0x2a252c, 15);
        CSound_Stop(0x2a252c, 1);
        CSound_Stop(0x2a252c, 14);
        CSound_Stop(0x2a252c, 10);
        CSound_Stop(0x2a252c, 13);
        CSound_Stop(0x2a252c, 12);
        CSound_StopVoice(0x2a252c, 0);
        CSound_StopVoice(0x2a252c, 1);
        SndSeSeqInit();
        SndBgmInit();
        return SndAmbientInit();
    }

    // SndStep(): it calls SndBgmFadeInOut, SndSeSeqStep, CSound::Step.
    DC_FUNCTION(0x159350, "SndStep__Fv", void, SndStep, ())
    {
        SndBgmFadeInOut();
        SndSeSeqStep();
        CSound_Step(0x2a252c);
    }

    // SndInitSeTable(): it calls CSound::GetSeNo.
    DC_FUNCTION(0x159390, "SndInitSeTable__Fv", void, SndInitSeTable, ())
    {
        for (int i = 0; turn(i < 2800); i++)
        {
            Pointer<SeTableEntry> seTableEntry((((i << 1) + i) << 1) + 0x25dfb0);
            int program = seTableEntry->program;
            if (program >= 0)
                seTableEntry->seNo = CSound_GetSeNo(0x2a252c, program, seTableEntry->note);
        }
        Pointer<SeTableEntry> seTableEntry2;
        int program2;
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            int n = *Pointer<uint32_t>((i2 << 2) + 0x265ba0);
            if (n)
            {
                for (int i3 = 0; turn(i3 < 100); i3++)
                {
                    seTableEntry2 = Pointer<SeTableEntry>(n + (((i3 << 1) + i3) << 1));
                    program2 = seTableEntry2->program;
                    if (program2 == -128)
                        break;
                    if (program2 >= 0)
                        seTableEntry2->seNo = CSound_GetSeNo(0x2a252c, program2, seTableEntry2->note);
                }
            }
        }
        Pointer<SeTableEntry> seTableEntry3;
        int program3;
        for (int i4 = 0; turn(i4 < 2); i4++)
        {
            int n2 = *Pointer<uint32_t>((i4 << 2) + 0x2a1ed8);
            if (n2)
            {
                for (int i5 = 0; turn(i5 < 200); i5++)
                {
                    seTableEntry3 = Pointer<SeTableEntry>(n2 + (((i5 << 1) + i5) << 1));
                    program3 = seTableEntry3->program;
                    if (program3 == -128)
                        break;
                    if (program3 >= 0)
                        seTableEntry3->seNo = CSound_GetSeNo(0x2a252c, program3, seTableEntry3->note);
                }
            }
        }
        Pointer<SeTableEntry> seTableEntry4;
        int program4;
        for (int i6 = 0; turn(i6 < 10); i6++)
        {
            int n3 = *Pointer<uint32_t>((i6 << 2) + 0x266580);
            if (n3)
            {
                for (int i7 = 0; turn(i7 < 100); i7++)
                {
                    seTableEntry4 = Pointer<SeTableEntry>(n3 + (((i7 << 1) + i7) << 1));
                    program4 = seTableEntry4->program;
                    if (program4 == -128)
                        break;
                    if (program4 >= 0)
                        seTableEntry4->seNo = CSound_GetSeNo(0x2a252c, program4, seTableEntry4->note);
                }
            }
        }
        int i8 = 0;
        for (;;)
        {
            if (i8 >= 64)
                return;
            loopTurned();
            Pointer<SeTableEntry> seTableEntry5((((i8 << 1) + i8) << 1) + 0x2665b0);
            int program5 = seTableEntry5->program;
            if (program5 == -128)
                return;
            if (program5 >= 0)
                seTableEntry5->seNo = CSound_GetSeNo(0x2a252c, program5, seTableEntry5->note);
            i8++;
        }
    }

    // SndSyncBG(): it calls SndBgmSyncBG, SndSoundSyncBG, SndSPSeSyncBG, SndVoiceSyncBG.
    DC_FUNCTION(0x159670, "SndSyncBG__Fv", int, SndSyncBG, ())
    {
        if (SndBgmSyncBG())
            return 1;
        if (SndSoundSyncBG())
            return 1;
        if (SndSPSeSyncBG())
            return 1;
        int sndVoiceSyncBG = SndVoiceSyncBG();
        int n = 1;
        if (!sndVoiceSyncBG)
            n = 0;
        return n;
    }

    // SndSetCamera(CCamera *): it calls CCamera::GetPos, CCamera::GetDir.
    DC_FUNCTION(0x1596f0, "SndSetCamera__FP7CCamera", int, SndSetCamera, (int a0))
    {
        CCamera_GetPos(a0, 0x1cfb510);
        CCamera_GetDir(a0, 0x1cfb520);
        return 0x1d00000;
    }

    // GetPortNo(int): it calls GetSeInfo.
    DC_FUNCTION(0x15a200, "GetPortNo__Fi", int, GetPortNo, (int a0))
    {
        int seInfo = GetSeInfo(a0);
        int n = int8_t(*Pointer<uint8_t>(seInfo + 3));
        if (n >= 0)
            return n;
        return 14;
    }

    // GetSoundFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15a240, "GetSoundFile__FiPcPc", int, GetSoundFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        at_105058(frame + 0x30, 0x299fb0);
        at_105058(a1, 0x299fc0);
        return at_105058(a2, 0x299f78);
    }

    // SndStopAllSe(): it calls CSound::Stop, SndAmbientInit, CSound::StopVoice.
    DC_FUNCTION(0x15a450, "SndStopAllSe__Fv", int, SndStopAllSe, ())
    {
        CSound_Stop(0x2a252c, 15);
        CSound_Stop(0x2a252c, 1);
        CSound_Stop(0x2a252c, 14);
        CSound_Stop(0x2a252c, 10);
        CSound_Stop(0x2a252c, 13);
        CSound_Stop(0x2a252c, 12);
        CSound_Stop(0x2a252c, 11);
        SndAmbientInit();
        return CSound_StopVoice(0x2a252c, 1);
    }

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
    DC_FUNCTION(0x15a820, "SndSePlay__FiPfff", int, SndSePlay3, (int a0, int a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        if (a2 < 0.0f)
            a2 = 20.0f;
        if (a3 < 0.0f)
            a3 = 500.0f;
        SndGetVolPan(frame + 0x28, frame + 0x2c, a1, a2, a3);
        return SndSePlay2(a0, asFloat(Member(SndSePlayAtFrame, volume, frame + 0x28)), asFloat(Member(SndSePlayAtFrame, pan, frame + 0x2c)), 0);
    }

    // SndSeStop(int, int): it calls GetSeInfo, GetPortNo, CSound::SE_Stop.
    DC_FUNCTION(0x15a8b0, "SndSeStop__Fii", int, SndSeStop, (int a0, int a1))
    {
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return seInfo;
        int portNo = GetPortNo(a0);
        return CSound_SE_Stop(0x2a252c, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), a1);
    }

    // SndSetSeVol(int, int, int): it calls GetSeInfo, GetPortNo, CSound::SE_SetVol.
    DC_FUNCTION(0x15a900, "SndSetSeVol__Fiii", void, SndSetSeVol, (int a0, int a1, int a2))
    {
        if (a1 < 0)
            return;
        if (a1 >= 128)
            return;
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return;
        int portNo = GetPortNo(a0);
        CSound_SE_SetVol(0x2a252c, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), a1, a2);
    }

    // SndGetPanf(float): it calls fptosi.
    DC_FUNCTION(0x15aa30, "SndGetPanf__Ff", int, SndGetPanf, (Float a0))
    {
        if (a0 < -1.0f)
            a0 = -1.0f;
        if (a0 > 1.0f)
            a0 = 1.0f;
        return fptosi(63.0f * a0) + 64;
    }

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
    DC_FUNCTION(0x15ab10, "SndSetSePanf__Fifi", int, SndSetSePanf, (int a0, Float a1, int a2))
    {
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return seInfo;
        int sndGetPanf = SndGetPanf(a1);
        int portNo = GetPortNo(a0);
        return CSound_SE_SetPan2(0x2a252c, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), sndGetPanf, a2);
    }

    // SndPlayFootSound(int, int, float *): it calls SndGetVolPan, SndSePlay.
    DC_FUNCTION(0x15ab90, "SndPlayFootSound__FiiPf", int, SndPlayFootSound, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        SndGetVolPan(frame + 0x28, frame + 0x2c, a2, 50.0f, 300.0f);
        return SndSePlay2((a1 > 0) + ((a0 << 2) + 500), asFloat(Member(SndPlayFootSoundFrame, volume, frame + 0x28)), asFloat(Member(SndPlayFootSoundFrame, pan, frame + 0x2c)), 0);
    }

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
    DC_FUNCTION(0x15ae00, "InitSeSeq__FP10SND_SE_SEQ", void, InitSeSeq, (Pointer<SeSequence> a0))
    {
        a0->seNo = 65535;
    }

    // GetSeSeq(int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x15ae10, "GetSeSeq__FPiii", int, GetSeSeq, (int a0, int a1, int a2))
    {
        int n, i, i2, n2;
        Pointer<SeSequence> seSequence2, seSequence3;
        n = 0;
        *Pointer<uint32_t>(a0) = 0;
        i = 0;
        for (;;)
        {
            if (i >= 32)
                goto L1;
            loopTurned();
            seSequence2 = Pointer<SeSequence>((i << 3) + 0x1cfb530);
            if (int16_t(seSequence2->seNo) < 0)
                break;
            i++;
        }
        n = seSequence2.address;
    L1:
        if (a1 >= 0)
        {
            for (i2 = 0; turn(i2 < 32); i2++)
            {
                n2 = i2 << 3;
                seSequence3 = Pointer<SeSequence>(n2 + 0x1cfb530);
                if (a1 == int16_t(seSequence3->seNo) && a2 == int16_t(Member(SeSequence, pan, uint32_t(n2 + 0x1cfb536))))
                {
                    *Pointer<uint32_t>(a0) = 1;
                    return seSequence3.address;
                }
            }
        }
        return n;
    }

    // SndSeSeqInit(): it calls InitSeSeq.
    DC_FUNCTION(0x15aed0, "SndSeSeqInit__Fv", void, SndSeSeqInit, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            InitSeSeq((i << 3) + 0x1cfb530);
            i++;
        }
    }

    // SndSeSeqPlayStop(int, int, int): it calls GetSeSeq.
    DC_FUNCTION(0x15af20, "SndSeSeqPlayStop__Fiii", int, SndSeSeqPlayStop, (int a0, int a1, int a2))
    {
        Frame<0x20> frame;
        int seSeq = GetSeSeq(frame + 0x1c, a0, a2);
        if (!seSeq)
            return 0;
        *Pointer<uint16_t>(seSeq) = a0;
        *Pointer<uint16_t>(seSeq + 2) = a1;
        if (*Pointer<uint32_t>(frame + 0x1c))
            *Pointer<uint16_t>(seSeq + 4) = 1;
        else
            *Pointer<uint16_t>(seSeq + 4) = 0;
        *Pointer<uint16_t>(seSeq + 6) = a2;
        return 1;
    }

    // SndSeSeqStep(): it calls SndSePlay, SndSeStop, InitSeSeq.
    DC_FUNCTION(0x15afa0, "SndSeSeqStep__Fv", void, SndSeSeqStep, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<SeSequence> seSequence2((i << 3) + 0x1cfb530);
            int seNo = int16_t(seSequence2->seNo);
            if (seNo >= 0)
            {
                if (!seSequence2->count)
                    SndSePlay(seNo, -1, int16_t(seSequence2->pan));
                if (int16_t(seSequence2->count) >= int16_t(seSequence2->length))
                {
                    SndSeStop(int16_t(seSequence2->seNo), int16_t(seSequence2->pan));
                    InitSeSeq(seSequence2);
                }
                seSequence2->count++;
            }
            i++;
        }
    }

    // SndSeSeqAllStop(): it calls SndSeStop, InitSeSeq.
    DC_FUNCTION(0x15b060, "SndSeSeqAllStop__Fv", void, SndSeSeqAllStop, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            Pointer<SeSequence> seSequence2((i << 3) + 0x1cfb530);
            int seNo = int16_t(seSequence2->seNo);
            if (seNo >= 0)
            {
                SndSeStop(seNo, int16_t(seSequence2->pan));
                InitSeSeq(seSequence2);
                seSequence2->count++;
            }
            i++;
        }
    }

    // GetVoiceFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15b310, "GetVoiceFile__FiPcPc", int, GetVoiceFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        at_105058(frame + 0x30, 0x299fd8);
        at_105058(a1, 0x299fe0);
        return at_105058(a2, 0x299f78);
    }

    // GetSPInfo(int): a leaf (no calls).
    DC_FUNCTION(0x15b5b0, "GetSPInfo__Fi", int, GetSPInfo, (int a0))
    {
        if (a0 >= 0 && a0 < 64)
            return (((a0 << 1) + a0) << 1) + 0x2665b0;
        return 0;
    }

    // GetSPSeFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15b5f0, "GetSPSeFile__FiPcPc", int, GetSPSeFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        at_105058(frame + 0x30, 0x299ff8);
        at_105058(a1, 0x29a000);
        return at_105058(a2, 0x299f78);
    }

    // SndSPSePlay(int, int): it calls GetSPInfo, CSound::SE_Play.
    DC_FUNCTION(0x15b880, "SndSPSePlay__Fii", int, SndSPSePlay, (int a0, int a1))
    {
        int n = a1;
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return sPInfo.address;
        int seNo = sPInfo->seNo;
        if (seNo < 0)
            n = 64;
        if (n < 0)
            return CSound_SE_Play(0x2a252c, 12, seNo, 0);
        return CSound_SE_Play3(0x2a252c, 12, int8_t(*Pointer<uint8_t>(sPInfo.address)), int8_t(*Pointer<uint8_t>(sPInfo.address + 1)), n, 0);
    }

    // SndSPSeStop(int): it calls GetSPInfo, CSound::SE_Stop.
    DC_FUNCTION(0x15b900, "SndSPSeStop__Fi", int, SndSPSeStop, (int a0))
    {
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (sPInfo)
            return CSound_SE_Stop(0x2a252c, 12, sPInfo->program, sPInfo->note, 0);
        return sPInfo.address;
    }

    // SndSetSPSeVolf(int, float): it calls GetSPInfo, CSound::GetSeInfTbl, fptosi, CSound::SE_SetVol.
    DC_FUNCTION(0x15b950, "SndSetSPSeVolf__Fif", int, SndSetSPSeVolf, (int a0, Float a1))
    {
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return sPInfo.address;
        int seInfTbl2 = CSound_GetSeInfTbl(0x2a252c);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>((sPInfo->seNo << 2) + seInfTbl2 + 2))) * a1);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        return CSound_SE_SetVol(0x2a252c, 12, sPInfo->program, sPInfo->note, fptosi2, 0);
    }

    // SndSetSPSePanf(int, float): it calls GetSPInfo, fptosi, CSound::SE_SetPan.
    DC_FUNCTION(0x15ba00, "SndSetSPSePanf__Fif", int, SndSetSPSePanf, (int a0, Float a1))
    {
        if (a1 < -1.0f)
            a1 = -1.0f;
        if (a1 > 1.0f)
            a1 = 1.0f;
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return sPInfo.address;
        int n = fptosi(63.0f * a1) + 64;
        return CSound_SE_SetPan(0x2a252c, 12, sPInfo->seNo, n, 0);
    }
}
