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

    DC_FUNCTION(0x159ab0, "SndBgmSyncBG__Fv", int, SndBgmSyncBG, ())
    {
        World &w = world();
        if (w.bgmBgNo < 0 || !w.bgmBgTo)
            return 0;
        if (ReadBGSync())
            return 1;
        SetBGMFile(w.bgmBgNo, w.bgmBgTo, 0x1cfb490);
        w.bgmBgNo = -1;
        w.bgmBgTo = 0;
        return 0;
    }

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

    DC_FUNCTION(0x15a4f0, "SndSoundLoad__Fi", void, SndSoundLoad, (int a0))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (w.sndSetNo == a0)
            return;
        GetSoundFile(a0, frame + 0x20, frame + 0xa0);
        if (!LoadFile2(frame + 0x20, w.sndReadBuffer, 0, 0))
            return;
        SetSoundFile(a0, w.sndReadBuffer, frame + 0xa0);
    }
    DC_FUNCTION(0x15a580, "SndSoundLoadBG__FiPUiPi", int, SndSoundLoadBG, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (a2)
            *Pointer<uint32_t>(a2) = 0;
        if (w.sndSetNo == a0)
            return 0;
        GetSoundFile(a0, frame + 0x40, 0x1cfb4b0);
        if (!LoadFileBG(frame + 0x40, a1, a2))
            return 0;
        w.sndSetBgNo = a0;
        w.sndSetBgTo = a1;
        return 1;
    }
    DC_FUNCTION(0x15a630, "SndSoundSyncBG__Fv", int, SndSoundSyncBG, ())
    {
        World &w = world();
        if (w.sndSetBgNo < 0 || !w.sndSetBgTo)
            return 0;
        if (ReadBGSync())
            return 1;
        SetSoundFile(w.sndSetBgNo, w.sndSetBgTo, 0x1cfb4b0);
        w.sndSetBgNo = -1;
        w.sndSetBgTo = 0;
        return 0;
    }

    // void SndSePlay(int se, int vol, int pan): the effect's entry (GetSeInfo; none: nothing), its port (GetPortNo);
    // a volume < 0 played with the entry's own (SE_Play(port, its + 4, pan)), else with its two bytes
    // (SE_Play(port, b0, b1, vol, pan)); an entry whose + 4 is negative plays at 0x7F. The first play ever clears
    // sePlayed. t0 vol, t1 pan, a3 the entry.
    DC_FUNCTION(0x15a6b0, "SndSePlay__Fiii", void, SndSePlay, (int se, int vol, int pan))
    {
        World &w = world();
        int n = vol;
        int seInfo = GetSeInfo(se);
        if (!seInfo)
            return;
        if (*Pointer<int16_t>(seInfo + 4) < 0)
            n = 127;
        int portNo = GetPortNo(se);
        if (!w.sePlayFirst)
        {
            w.sePlayed = 0;
            w.sePlayFirst = 1;
        }
        if (n < 0)
        {
            CSound_SE_Play(0x2a252c, portNo, *Pointer<int16_t>(seInfo + 4), pan);
            return;
        }
        CSound_SE_Play3(0x2a252c, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), n, pan);
    }

    // The ambience (channel 1): one sequence of the set's, looping.

    // int SndAmbientInit(): none, not playing, volume 0. 1.
    DC_FUNCTION(0x15b0f0, "SndAmbientInit__Fv", void, SndAmbientInit, ())
    {
        World &w = world();
        w.ambientNo = -1;
        w.ambientPlaying = 0;
        w.ambientVol = 0;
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

    DC_FUNCTION(0x15b390, "SetVoiceFile__FiPUiPc", void, SetVoiceFile, (int a0, int a1, int a2))
    {
        CSound_LoadSoundFileFromPack(0x2a252c, a2, a1);
        CSound_SetVol(0x2a252c, 11, 256);
        world().sndVoiceNo = a0;
    }
    DC_FUNCTION(0x15b3f0, "SndVoiceLoad__Fi", int, SndVoiceLoad, (int a0))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (w.sndVoiceNo == a0)
            return 0;
        GetVoiceFile(a0, frame + 0x20, frame + 0xa0);
        if (!LoadFile2(frame + 0x20, w.sndReadBuffer, 0, 0))
            return 0;
        SetVoiceFile(a0, w.sndReadBuffer, frame + 0xa0);
        return 1;
    }
    DC_FUNCTION(0x15b480, "SndVoiceLoadBG__FiPUiPi", int, SndVoiceLoadBG, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (a2)
            *Pointer<uint32_t>(a2) = 0;
        if (w.sndVoiceNo == a0)
            return 0;
        GetVoiceFile(a0, frame + 0x40, 0x1cfb4d0);
        if (!LoadFileBG(frame + 0x40, a1, a2))
            return 0;
        w.sndVoiceBgNo = a0;
        w.sndVoiceBgTo = a1;
        return 1;
    }
    DC_FUNCTION(0x15b530, "SndVoiceSyncBG__Fv", int, SndVoiceSyncBG, ())
    {
        World &w = world();
        if (w.sndVoiceBgNo < 0 || !w.sndVoiceBgTo)
            return 0;
        if (ReadBGSync())
            return 1;
        SetVoiceFile(w.sndVoiceBgNo, w.sndVoiceBgTo, 0x1cfb4d0);
        w.sndVoiceBgNo = -1;
        w.sndVoiceBgTo = 0;
        return 0;
    }

    DC_FUNCTION(0x15b670, "SetSPSeFile__FiPUiPc", void, SetSPSeFile, (int a0, int a1, int a2))
    {
        CSound_LoadSoundFileFromPack(0x2a252c, a2, a1);
        CSound_SetVol(0x2a252c, 12, 256);
        world().sndSPSeNo = a0;
    }
    DC_FUNCTION(0x15b6d0, "SndSPSeLoad__Fi", void, SndSPSeLoad, (int a0))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (w.sndSPSeNo == a0)
            return;
        GetSPSeFile(a0, frame + 0x20, frame + 0xa0);
        if (!LoadFile2(frame + 0x20, w.sndReadBuffer, 0, 0))
            return;
        SetSPSeFile(a0, w.sndReadBuffer, frame + 0xa0);
    }
    // The SP SE's background read does not check the loaded set.
    DC_FUNCTION(0x15b760, "SndSPSeLoadBG__FiPUiPi", void, SndSPSeLoadBG, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (a2)
            *Pointer<uint32_t>(a2) = 0;
        GetSPSeFile(a0, frame + 0x40, 0x1cfb4f0);
        if (!LoadFileBG(frame + 0x40, a1, a2))
            return;
        w.sndSPSeBgNo = a0;
        w.sndSPSeBgTo = a1;
    }
    DC_FUNCTION(0x15b800, "SndSPSeSyncBG__Fv", int, SndSPSeSyncBG, ())
    {
        World &w = world();
        if (w.sndSPSeBgNo < 0 || !w.sndSPSeBgTo)
            return 0;
        if (ReadBGSync())
            return 1;
        SetSPSeFile(w.sndSPSeBgNo, w.sndSPSeBgTo, 0x1cfb4f0);
        w.sndSPSeBgNo = -1;
        w.sndSPSeBgTo = 0;
        return 0;
    }

    // void LoadSoundInfo(SND_INFO *info, char *text, int size): the info cleared (memset, then again byte by byte),
    // made the one the tags fill (sndInfo), then the text's tags run (a CScriptInterpreter at sp + 0x50, the tag
    // table 0x266740, each tag's handler from the table at gp - 0x7910 with sp + 0x474). s3 info, s1 text, s2 size.
    DC_FUNCTION(0x15bab0, "LoadSoundInfo__FP8SND_INFOPci", void, LoadSoundInfo, (int info, int text, int size))
    {
        Frame<0x8e0> frame;
        World &w = world();
        int i = info;
        memset(info, 0, 16);
        for (int i2 = 0; turn(uint32_t(i2) < 16); i2++)
        {
            *Pointer<uint8_t>(i) = 0;
            i++;
        }
        w.sndInfoCount = 0;
        w.sndInfo = info;
        CScriptInterpreter_construct(frame + 0x50);
        CScriptInterpreter_SetScript(frame + 0x50, text, size);
        CScriptInterpreter_SetTAG(frame + 0x50, 0x266740, 2);
        do
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(frame + 0x50);
            if (nextTAG < 0)
                return;
            callAt<void>(*Pointer<uint32_t>((nextTAG << 2) + 0x2a1ee0), int(frame + 0x474));
        } while (turn(true));
    }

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
    DC_FUNCTION(0x15a970, "SndGetVolf__Fif", int, SndGetVolf, (int a0, Float a1))
    {
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return 0;
        int seInfTbl2 = CSound_GetSeInfTbl(0x2a252c);
        int n = 64;
        int n2 = int16_t(*Pointer<uint16_t>(seInfo + 4));
        if (n2 >= 0)
            n = int16_t(*Pointer<uint16_t>((n2 << 2) + seInfTbl2 + 2));
        int fptosi2 = fptosi(Float(n) * a1);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        return fptosi2;
    }

    // SndExit(): it calls CSound::Stop, CSound::StopVoice, SndSeSeqInit, SndBgmInit, SndAmbientInit.
    DC_FUNCTION(0x159290, "SndExit__Fv", void, SndExit, ())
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
        SndAmbientInit();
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
            Pointer<SeTableEntry> seTableEntry(i * 6 + 0x25dfb0);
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
                    seTableEntry2 = Pointer<SeTableEntry>(n + i3 * 6);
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
                    seTableEntry3 = Pointer<SeTableEntry>(n2 + i5 * 6);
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
                    seTableEntry4 = Pointer<SeTableEntry>(n3 + i7 * 6);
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
            Pointer<SeTableEntry> seTableEntry5(i8 * 6 + 0x2665b0);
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
    DC_FUNCTION(0x1596f0, "SndSetCamera__FP7CCamera", void, SndSetCamera, (int a0))
    {
        CCamera_GetPos(a0, 0x1cfb510);
        CCamera_GetDir(a0, 0x1cfb520);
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
        sprintf(int(frame + 0x30), int(0x299fb0), a0);
        sprintf(a1, int(0x299fc0), int(frame + 0x30));
        return sprintf(a2, int(0x299f78), int(frame + 0x30));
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
    DC_FUNCTION(0x15a760, "SndSePlay__Fiffi", void, SndSePlay2, (int a0, Float a1, Float a2, int a3))
    {
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return;
        int sndGetVolf = SndGetVolf(a0, a1);
        int sndGetPanf = SndGetPanf(a2);
        if (int16_t(*Pointer<uint16_t>(seInfo + 4)) < 0)
            sndGetVolf = 127;
        int portNo = GetPortNo(a0);
        CSound_SE_Play4(0x2a252c, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), sndGetPanf, 127, sndGetVolf, a3);
    }

    // SndSePlay(int, float *, float, float): it calls SndGetVolPan, SndSePlay.
    DC_FUNCTION(0x15a820, "SndSePlay__FiPfff", void, SndSePlay3, (int a0, int a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        if (a2 < 0.0f)
            a2 = 20.0f;
        if (a3 < 0.0f)
            a3 = 500.0f;
        SndGetVolPan(frame + 0x28, frame + 0x2c, a1, a2, a3);
        SndSePlay2(a0, asFloat(Member(SndSePlayAtFrame, volume, frame + 0x28)), asFloat(Member(SndSePlayAtFrame, pan, frame + 0x2c)), 0);
    }

    // SndSeStop(int, int): it calls GetSeInfo, GetPortNo, CSound::SE_Stop.
    DC_FUNCTION(0x15a8b0, "SndSeStop__Fii", void, SndSeStop, (int a0, int a1))
    {
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return;
        int portNo = GetPortNo(a0);
        CSound_SE_Stop(0x2a252c, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), a1);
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
    DC_FUNCTION(0x15aab0, "SndSetSeVolf__Fifi", void, SndSetSeVolf, (int a0, Float a1, int a2))
    {
        if (!GetSeInfo(a0))
            return;
        SndSetSeVol(a0, SndGetVolf(a0, a1), a2);
    }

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
    DC_FUNCTION(0x15ab90, "SndPlayFootSound__FiiPf", void, SndPlayFootSound, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        SndGetVolPan(frame + 0x28, frame + 0x2c, a2, 50.0f, 300.0f);
        SndSePlay2((a1 > 0) + ((a0 << 2) + 500), asFloat(Member(SndPlayFootSoundFrame, volume, frame + 0x28)), asFloat(Member(SndPlayFootSoundFrame, pan, frame + 0x2c)), 0);
    }

    // SndGetVolPan(float *, float *, float *, float, float): it calls DistVector, sceVu0CopyVector, sceVu0Normalize,
    // sceVu0SubVector, sceVu0InnerProduct.
    DC_FUNCTION(0x15ac00, "SndGetVolPan__FPfPfPfff", void, SndGetVolPan, (int a0, int a1, int a2, Float a3, Float a4))
    {
        Frame<0x80> frame;
        Float distVector2 = DistVector2(a2, 0x1cfb510);
        Float f = 1.0f - (distVector2 - a3) / (a4 - a3);
        if (distVector2 > a4)
            f = 0.0f;
        if (distVector2 < a3)
            f = 1.0f;
        *Pointer<uint32_t>(a0) = f.bits;
        *Pointer<uint32_t>(a1) = 0;
        sceVu0CopyVector(frame + 0x60, 0x1cfb520);
        int n = frame + 0x64;
        Member(FVector, y, uint32_t(n)) = 0;
        int n2 = frame + 0x60;
        sceVu0Normalize(n2, n2);
        Pointer<FVector>(frame + 0x70)->x = Member(FVector, z, frame + 0x68);
        Member(FVector, y, frame + 0x74) = 0;
        Member(FVector, z, frame + 0x78) = Pointer<FVector>(frame + 0x60)->x ^ 0x80000000;
        sceVu0SubVector(frame + 0x60, a2, 0x1cfb510);
        Member(FVector, y, uint32_t(n)) = 0;
        int n3 = frame + 0x60;
        sceVu0Normalize(n3, n3);
        Float f2 = -sceVu0InnerProduct(frame + 0x60, frame + 0x70);
        int n4 = 1;
        if (f2 < 0.0f)
            n4 = -1;
        if (f2 < 0.0f)
            f2 = -f2;
        Float f3 = f2 * f2;
        Float f4 = asFloat(*Pointer<uint32_t>(0x2a18c4)) * (Float(n4) * (f3 * f3));
        *Pointer<uint32_t>(a1) = f4.bits;
        if (f4 < 0.0f)
            f4 = -f4;
        Float f5 = asFloat(*Pointer<uint32_t>(a0)) * (asFloat(*Pointer<uint32_t>(0x2a18c4)) + asFloat(*Pointer<uint32_t>(0x2a186c)) * f4);
        *Pointer<uint32_t>(a0) = f5.bits;
        *Pointer<uint32_t>(a0) = (f5 * asFloat(*Pointer<uint32_t>(0x2a18c8))).bits;
    }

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
    DC_FUNCTION(0x15af20, "SndSeSeqPlayStop__Fiii", void, SndSeSeqPlayStop, (int a0, int a1, int a2))
    {
        Frame<0x20> frame;
        int seSeq = GetSeSeq(frame + 0x1c, a0, a2);
        if (!seSeq)
            return;
        *Pointer<uint16_t>(seSeq) = a0;
        *Pointer<uint16_t>(seSeq + 2) = a1;
        if (*Pointer<uint32_t>(frame + 0x1c))
            *Pointer<uint16_t>(seSeq + 4) = 1;
        else
            *Pointer<uint16_t>(seSeq + 4) = 0;
        *Pointer<uint16_t>(seSeq + 6) = a2;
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
        sprintf(int(frame + 0x30), int(0x299fd8), a0);
        sprintf(a1, int(0x299fe0), int(frame + 0x30));
        return sprintf(a2, int(0x299f78), int(frame + 0x30));
    }

    // GetSPInfo(int): a leaf (no calls).
    DC_FUNCTION(0x15b5b0, "GetSPInfo__Fi", int, GetSPInfo, (int a0))
    {
        if (a0 >= 0 && a0 < 64)
            return a0 * 6 + 0x2665b0;
        return 0;
    }

    // GetSPSeFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15b5f0, "GetSPSeFile__FiPcPc", int, GetSPSeFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        sprintf(int(frame + 0x30), int(0x299ff8), a0);
        sprintf(a1, int(0x29a000), int(frame + 0x30));
        return sprintf(a2, int(0x299f78), int(frame + 0x30));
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
    DC_FUNCTION(0x15b900, "SndSPSeStop__Fi", void, SndSPSeStop, (int a0))
    {
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return;
        CSound_SE_Stop(0x2a252c, 12, sPInfo->program, sPInfo->note, 0);
    }

    // SndSetSPSeVolf(int, float): it calls GetSPInfo, CSound::GetSeInfTbl, fptosi, CSound::SE_SetVol.
    DC_FUNCTION(0x15b950, "SndSetSPSeVolf__Fif", void, SndSetSPSeVolf, (int a0, Float a1))
    {
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return;
        int seInfTbl2 = CSound_GetSeInfTbl(0x2a252c);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>((sPInfo->seNo << 2) + seInfTbl2 + 2))) * a1);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_SetVol(0x2a252c, 12, sPInfo->program, sPInfo->note, fptosi2, 0);
    }

    // SndSetSPSePanf(int, float): it calls GetSPInfo, fptosi, CSound::SE_SetPan.
    DC_FUNCTION(0x15ba00, "SndSetSPSePanf__Fif", void, SndSetSPSePanf, (int a0, Float a1))
    {
        if (a1 < -1.0f)
            a1 = -1.0f;
        if (a1 > 1.0f)
            a1 = 1.0f;
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return;
        int n = fptosi(63.0f * a1) + 64;
        CSound_SE_SetPan(0x2a252c, 12, sPInfo->seNo, n, 0);
    }
}
