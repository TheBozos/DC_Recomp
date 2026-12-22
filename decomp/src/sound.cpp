// The sound module's state (the original's snd.cpp): which sound set, voice set, SP SE set and ambience are loaded,
// the files being read for them in the background, the read buffer, the sound info the set's script fills. It left
// guest RAM for the native world (world.h: snd..., ambient...), so every routine that reads or writes it is here
// (the background music's in bgm.cpp), written register by register and resumable at each of its calls. The sound
// itself (CSound at gp - 0x72C4) stays the original's.
#include "chain.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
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

    }

    // void SndInit(): once: the CSound initialised (Init(0, 0, 0, 0)), then SndInitialize(4, 30, 4, 5).
    DC_FUNCTION(0x1591a0, "SndInit__Fv", void, SndInit, ())
    {
        World &w = world();
        if (w.sndInitDone)
            return;
        CSound_Init(CSnd, 0, 0, 0, 0);
        w.sndInitDone = 1;
        SndInitialize(4, 30, 4, 5);
    }

    // void SndInitialize(int, int, int, int): the read buffer the loader's (readBuffer); the music, ambience and SE
    // sequences reset; no set, voice, SP SE or table loaded, no background read (their names emptied).
    DC_FUNCTION(0x159200, "SndInitialize__Fiiii", void, SndInitialize, (int, int, int, int))
    {
        World &w = world();
        w.sndReadBuffer = w.readBuffer;
        SndBgmInit();
        SndAmbientInit();
        SndSeSeqInit();
        w.sndSetNo = -1;
        w.sndVoiceNo = -1;
        w.sndSetDirty = 0;
        w.ambientNo = -1;
        w.ambientVol = -1;
        w.sndSPSeNo = -1;
        w.sndSeMapTable = -1;
        w.sndSeBankTable = -1;
        for (const Bank *bank : {&kBgm, &kSet, &kVoice})
        {
            w.*bank->bgNo = -1;
            w.*bank->bgTo = 0;
            *Pointer<char>(bank->name) = 0;
        }
    }

    // void SndSetReadBuffer(unsigned *buffer): the read buffer, rounded up to 64 bytes. a1 the remainder (made
    // negative for a negative address), v1 the step.
    DC_FUNCTION(0x159630, "SndSetReadBuffer__FPUi", void, SndSetReadBuffer, (int buffer2))
    {
        int i = buffer2 & 63;
        if (buffer2 < 0 && i)
            i -= 64;
        if (i)
            buffer2 += 64 - i;
        world().sndReadBuffer = buffer2;
    }

    DC_FUNCTION(0x159ab0, "SndBgmSyncBG__Fv", int, SndBgmSyncBG, ())
    {
        World &w = world();
        if (w.bgmBgNo < 0 || !w.bgmBgTo)
            return 0;
        if (ReadBGSync())
            return 1;
        SetBGMFile(w.bgmBgNo, w.bgmBgTo, bgm_cfg_file);
        w.bgmBgNo = -1;
        w.bgmBgTo = 0;
        return 0;
    }

    // void SetSoundFile(int no, unsigned *data, char *name): the set handed to the sound, five channels' volume full
    // (SetVol 0x100: 15, 14, 10, 13, 12), the set noted, the ambience forgotten, every SE stopped; then its info file
    // (the name up to its '.' + 0x299F80's extension) looked up in the pack and, when there, read (LoadSoundInfo, at
    // sp + 0x80): its reverb set, its SE tables noted. s2 no, s1 data, s0 name.
    DC_FUNCTION(0x15a2c0, "SetSoundFile__FiPUiPc", void, SetSoundFile, (int no, Address pack, Pointer<signed char> name))
    {
        World &w = world();
        const int sound = 0x2a252c;
        CSound_LoadSoundFileFromPack(sound, name, pack);
        for (int channel : {15, 14, 10, 13, 12})
            CSound_SetVol(sound, channel, 256);
        w.sndSetNo = no;
        w.sndSetDirty = 0;
        w.ambientNo = -1;
        SndStopAllSe();
        // The info file's name: the set's, its extension replaced.
        Local<SetSoundFileFrame> frame;
        const uint32_t infoName = (&frame).address + uint32_t(offsetof(SetSoundFileFrame, infoName));
        const uint32_t infoSize = (&frame).address + uint32_t(offsetof(SetSoundFileFrame, infoSize));
        const uint32_t soundInfo = (&frame).address + uint32_t(offsetof(SetSoundFileFrame, info));
        Pointer<signed char> to(infoName);
        while (turn(*name != 0))
        {
            if (*name == '.')
                break;
            *to = *name;
            ++name;
            ++to;
        }
        *to = 0;
        strcat(infoName, 0x299f80);
        const int info = GetPackFile2(pack, infoName, infoSize);
        if (!info)
            return;
        LoadSoundInfo(soundInfo, info, frame->infoSize);
        CSound_SetReverb(sound, 1, frame->info.reverbMode, frame->info.reverbDepth);
        w.sndSeBankTable = frame->info.seBankTable;
        w.sndSeMapTable = frame->info.seMapTable;
    }

    // int SndGetNowSetNo(): the loaded sound set.
    DC_FUNCTION(0x15a440, "SndGetNowSetNo__Fv", int, SndGetNowSetNo, ())
    {
        return world().sndSetNo;
    }

    DC_FUNCTION(0x15a4f0, "SndSoundLoad__Fi", void, SndSoundLoad, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x20);
        Pointer<char> text2(frame + 0xa0);
        World &w = world();
        if (w.sndSetNo == a0)
            return;
        GetSoundFile(a0, text, text2);
        if (!LoadFile2(text, w.sndReadBuffer, 0, 0))
            return;
        SetSoundFile(a0, w.sndReadBuffer, text2);
    }
    DC_FUNCTION(0x15a580, "SndSoundLoadBG__FiPUiPi", int, SndSoundLoadBG, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x40);
        World &w = world();
        if (a2)
            *Pointer<uint32_t>(a2) = 0;
        if (w.sndSetNo == a0)
            return 0;
        GetSoundFile(a0, text, snd_cfg_file);
        if (!LoadFileBG(text, a1, a2))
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
        SetSoundFile(w.sndSetBgNo, w.sndSetBgTo, snd_cfg_file);
        w.sndSetBgNo = -1;
        w.sndSetBgTo = 0;
        return 0;
    }

    // void SndSePlay(int se, int vol, int pan): the effect's entry (GetSeInfo; none: nothing), its port (GetPortNo);
    // a volume < 0 played with the entry's own (SE_Play(port, its + 4, pan)), else with its two bytes
    // (SE_Play(port, b0, b1, vol, pan)); an entry whose + 4 is negative plays at 0x7F. The first play ever clears
    // sePlayed. t0 vol, t1 pan, a3 the entry.
    DC_FUNCTION(0x15a6b0, "SndSePlay__Fiii", void, SndSePlay, (int se2, int vol2, int pan))
    {
        World &w = world();
        int n = vol2;
        int seInfo = GetSeInfo(se2);
        if (!seInfo)
            return;
        if (*Pointer<int16_t>(seInfo + 4) < 0)
            n = 127;
        int portNo = GetPortNo(se2);
        if (!w.sePlayFirst)
        {
            w.sePlayed = 0;
            w.sePlayFirst = 1;
        }
        if (n < 0)
        {
            CSound_SE_Play(CSnd, portNo, *Pointer<int16_t>(seInfo + 4), pan);
            return;
        }
        CSound_SE_Play3(CSnd, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), n, pan);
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
    DC_FUNCTION(0x15b110, "SndAmbientPlay__Fi", void, SndAmbientPlay, (int no2))
    {
        World &w = world();
        if (w.ambientNo == no2 && w.ambientPlaying == 1)
            return;
        SndAmbientStop();
        CSound_SQ_Play(CSnd, 1, no2);
        w.ambientNo = no2;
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
        CSound_Stop(CSnd, 1);
        w.ambientPlaying = 0;
    }

    // void SndAmbientSetVol(int vol): the ambience's volume (>= 128: 127) set (SetVol(1, vol)) when it changes.
    DC_FUNCTION(0x15b1e0, "SndAmbientSetVol__Fi", void, SndAmbientSetVol, (int vol2))
    {
        World &w = world();
        int n = vol2;
        if (w.ambientNo < 0)
            return;
        if (w.ambientVol == n)
            return;
        if (n < 0)
            return;
        if (n >= 128)
            n = 127;
        w.ambientVol = n;
        CSound_SetVol(CSnd, 1, n);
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
        int midiState2 = CSound_GetMidiState(CSnd);
        if (!*Pointer<uint32_t>(midiState2 + (w.ambientNo << 2) + 304))
            return 64;
        int midiState3 = CSound_GetMidiState(CSnd);
        return *Pointer<uint32_t>(*Pointer<uint32_t>(midiState3 + (w.ambientNo << 2) + 304) + 12);
    }

    DC_FUNCTION(0x15b390, "SetVoiceFile__FiPUiPc", void, SetVoiceFile, (int a0, int a1, int a2))
    {
        CSound_LoadSoundFileFromPack(CSnd, a2, a1);
        CSound_SetVol(CSnd, 11, 256);
        world().sndVoiceNo = a0;
    }
    DC_FUNCTION(0x15b3f0, "SndVoiceLoad__Fi", int, SndVoiceLoad, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x20);
        Pointer<char> text2(frame + 0xa0);
        World &w = world();
        if (w.sndVoiceNo == a0)
            return 0;
        GetVoiceFile(a0, text, text2);
        if (!LoadFile2(text, w.sndReadBuffer, 0, 0))
            return 0;
        SetVoiceFile(a0, w.sndReadBuffer, text2);
        return 1;
    }
    DC_FUNCTION(0x15b480, "SndVoiceLoadBG__FiPUiPi", int, SndVoiceLoadBG, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x40);
        World &w = world();
        if (a2)
            *Pointer<uint32_t>(a2) = 0;
        if (w.sndVoiceNo == a0)
            return 0;
        GetVoiceFile(a0, text, voice_cfg_file);
        if (!LoadFileBG(text, a1, a2))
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
        SetVoiceFile(w.sndVoiceBgNo, w.sndVoiceBgTo, voice_cfg_file);
        w.sndVoiceBgNo = -1;
        w.sndVoiceBgTo = 0;
        return 0;
    }

    DC_FUNCTION(0x15b670, "SetSPSeFile__FiPUiPc", void, SetSPSeFile, (int a0, int a1, int a2))
    {
        CSound_LoadSoundFileFromPack(CSnd, a2, a1);
        CSound_SetVol(CSnd, 12, 256);
        world().sndSPSeNo = a0;
    }
    DC_FUNCTION(0x15b6d0, "SndSPSeLoad__Fi", void, SndSPSeLoad, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x20);
        Pointer<char> text2(frame + 0xa0);
        World &w = world();
        if (w.sndSPSeNo == a0)
            return;
        GetSPSeFile(a0, text, text2);
        if (!LoadFile2(text, w.sndReadBuffer, 0, 0))
            return;
        SetSPSeFile(a0, w.sndReadBuffer, text2);
    }
    // The SP SE's background read does not check the loaded set.
    DC_FUNCTION(0x15b760, "SndSPSeLoadBG__FiPUiPi", void, SndSPSeLoadBG, (int a0, int a1, int a2))
    {
        Frame<0xc0> frame;
        Pointer<char> text(frame + 0x40);
        World &w = world();
        if (a2)
            *Pointer<uint32_t>(a2) = 0;
        GetSPSeFile(a0, text, sp_cfg_file);
        if (!LoadFileBG(text, a1, a2))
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
        SetSPSeFile(w.sndSPSeBgNo, w.sndSPSeBgTo, sp_cfg_file);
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
        Pointer<uint8_t> bytes(frame + 0x50);
        Pointer<uint8_t> bytes2(frame + 0x474);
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
        CScriptInterpreter_construct(bytes);
        CScriptInterpreter_SetScript(bytes, text, size);
        CScriptInterpreter_SetTAG(bytes, Command_3, 2);
        do
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(bytes);
            if (nextTAG < 0)
                return;
            callAt<void>(CommandExe_6[nextTAG], bytes2);
        } while (turn(true));
    }

    // The sound info's tags: each copies its two values (the words its arguments point at) to the info.
    // void CommandREVERBE(void **args): the reverb (+ 0x00, + 0x04).
    DC_FUNCTION(0x15bbb0, "CommandREVERBE__FPPv", void, CommandREVERBE, (Pointer<InfoArgs> a0))
    {
        uint32_t sndInfo = world().sndInfo;
        Pointer<SndInfo>(sndInfo)->reverbMode = *Pointer<uint32_t>(a0->args[0]);
        Pointer<SndInfo>(sndInfo)->reverbDepth = *Pointer<uint32_t>(a0->args[1]);
    }

    // void CommandTABLE(void **args): the SE tables (+ 0x08, + 0x0C).
    DC_FUNCTION(0x15bbe0, "CommandTABLE__FPPv", void, CommandTABLE, (Pointer<InfoArgs> args))
    {
        uint32_t sndInfo = world().sndInfo;
        Pointer<SndInfo>(sndInfo)->seBankTable = *Pointer<uint32_t>(args->args[0]);
        Pointer<SndInfo>(sndInfo)->seMapTable = *Pointer<uint32_t>(args->args[1]);
    }

    // float SndGetVolf(int, float): a sound effect's volume, from its table.
    DC_FUNCTION(0x15a970, "SndGetVolf__Fif", int, SndGetVolf, (int a0, Float a1))
    {
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return 0;
        int seInfTbl2 = CSound_GetSeInfTbl(CSnd);
        int n = 64;
        int n2 = int16_t(*Pointer<uint16_t>(seInfo + 4));
        if (n2 >= 0)
            n = int16_t(*Pointer<uint16_t>(n2 * 4 + seInfTbl2 + 2));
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
        CSound_Stop(CSnd, 0);
        CSound_Stop(CSnd, 15);
        CSound_Stop(CSnd, 1);
        CSound_Stop(CSnd, 14);
        CSound_Stop(CSnd, 10);
        CSound_Stop(CSnd, 13);
        CSound_Stop(CSnd, 12);
        CSound_StopVoice(CSnd, 0);
        CSound_StopVoice(CSnd, 1);
        SndSeSeqInit();
        SndBgmInit();
        SndAmbientInit();
    }

    // SndStep(): it calls SndBgmFadeInOut, SndSeSeqStep, CSound::Step.
    DC_FUNCTION(0x159350, "SndStep__Fv", void, SndStep, ())
    {
        SndBgmFadeInOut();
        SndSeSeqStep();
        CSound_Step(CSnd);
    }

    // SndInitSeTable(): it calls CSound::GetSeNo.
    DC_FUNCTION(0x159390, "SndInitSeTable__Fv", void, SndInitSeTable, ())
    {
        for (int i = 0; turn(i < 2800); i++)
        {
            int program = se_info[i].program;
            if (program >= 0)
                se_info[i].seNo = CSound_GetSeNo(CSnd, program, se_info[i].note);
        }
        for (int i = 0; turn(i < 100); i++)
        {
            Pointer<SeTableEntry> seTableEntry(cap_se_info[i]);
            if (seTableEntry)
            {
                for (int i2 = 0; turn(i2 < 100); i2++)
                {
                    int program = seTableEntry[i2].program;
                    if (program == -128)
                        break;
                    if (program >= 0)
                        seTableEntry[i2].seNo = CSound_GetSeNo(CSnd, program, seTableEntry[i2].note);
                }
            }
        }
        for (int i = 0; turn(i < 2); i++)
        {
            Pointer<SeTableEntry> seTableEntry(basic_se_info[i]);
            if (seTableEntry)
            {
                for (int i2 = 0; turn(i2 < 200); i2++)
                {
                    int program = seTableEntry[i2].program;
                    if (program == -128)
                        break;
                    if (program >= 0)
                        seTableEntry[i2].seNo = CSound_GetSeNo(CSnd, program, seTableEntry[i2].note);
                }
            }
        }
        for (int i = 0; turn(i < 10); i++)
        {
            Pointer<SeTableEntry> seTableEntry(voice_info[i]);
            if (seTableEntry)
            {
                for (int i2 = 0; turn(i2 < 100); i2++)
                {
                    int program = seTableEntry[i2].program;
                    if (program == -128)
                        break;
                    if (program >= 0)
                        seTableEntry[i2].seNo = CSound_GetSeNo(CSnd, program, seTableEntry[i2].note);
                }
            }
        }
        for (int i = 0; turn(i < 64); i++)
        {
            int program = special_se_info[i].program;
            if (program == -128)
                return;
            if (program >= 0)
                special_se_info[i].seNo = CSound_GetSeNo(CSnd, program, special_se_info[i].note);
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
        CCamera_GetPos(a0, camera_pos);
        CCamera_GetDir(a0, camera_dir);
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
        Pointer<uint8_t> bytes(frame + 0x30);
        sprintf(bytes, 0x299fb0 /* "snd%d" */, a0);
        sprintf(a1, 0x299fc0 /* "sound/set/%s.snd" */, bytes);
        return sprintf(a2, 0x299f78 /* "%s.txt" */, bytes);
    }

    // SndStopAllSe(): it calls CSound::Stop, SndAmbientInit, CSound::StopVoice.
    DC_FUNCTION(0x15a450, "SndStopAllSe__Fv", int, SndStopAllSe, ())
    {
        CSound_Stop(CSnd, 15);
        CSound_Stop(CSnd, 1);
        CSound_Stop(CSnd, 14);
        CSound_Stop(CSnd, 10);
        CSound_Stop(CSnd, 13);
        CSound_Stop(CSnd, 12);
        CSound_Stop(CSnd, 11);
        SndAmbientInit();
        return CSound_StopVoice(CSnd, 1);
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
        CSound_SE_Play4(CSnd, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), sndGetPanf, 127, sndGetVolf, a3);
    }

    // SndSePlay(int, float *, float, float): it calls SndGetVolPan, SndSePlay.
    DC_FUNCTION(0x15a820, "SndSePlay__FiPfff", void, SndSePlay3, (int a0, int a1, Float a2, Float a3))
    {
        Frame<0x30> frame;
        Pointer<SndSePlayAtFrame> sndSePlayAtFrame(frame + 0x0);
        if (a2 < 0.0f)
            a2 = 20.0f;
        if (a3 < 0.0f)
            a3 = 500.0f;
        SndGetVolPan(AddressOf(sndSePlayAtFrame, volume), AddressOf(sndSePlayAtFrame, pan), a1, a2, a3);
        SndSePlay2(a0, sndSePlayAtFrame->volume, sndSePlayAtFrame->pan, 0);
    }

    // SndSeStop(int, int): it calls GetSeInfo, GetPortNo, CSound::SE_Stop.
    DC_FUNCTION(0x15a8b0, "SndSeStop__Fii", void, SndSeStop, (int a0, int a1))
    {
        int seInfo = GetSeInfo(a0);
        if (!seInfo)
            return;
        int portNo = GetPortNo(a0);
        CSound_SE_Stop(CSnd, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), a1);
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
        CSound_SE_SetVol(CSnd, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), a1, a2);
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
        return CSound_SE_SetPan2(CSnd, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), sndGetPanf, a2);
    }

    // SndPlayFootSound(int, int, float *): it calls SndGetVolPan, SndSePlay.
    DC_FUNCTION(0x15ab90, "SndPlayFootSound__FiiPf", void, SndPlayFootSound, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        Pointer<SndPlayFootSoundFrame> sndPlayFootSoundFrame(frame + 0x0);
        SndGetVolPan(AddressOf(sndPlayFootSoundFrame, volume), AddressOf(sndPlayFootSoundFrame, pan), a2, 50.0f, 300.0f);
        SndSePlay2((a1 > 0) + ((a0 << 2) + 500), sndPlayFootSoundFrame->volume, sndPlayFootSoundFrame->pan, 0);
    }

    // SndGetVolPan(float *, float *, float *, float, float): it calls DistVector, sceVu0CopyVector, sceVu0Normalize,
    // sceVu0SubVector, sceVu0InnerProduct.
    DC_FUNCTION(0x15ac00, "SndGetVolPan__FPfPfPfff", void, SndGetVolPan, (int a0, int a1, int a2, Float a3, Float a4))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Float distVector2 = DistVector2(a2, camera_pos);
        Float f2 = 1.0f - (distVector2 - a3) / (a4 - a3);
        if (distVector2 > a4)
            f2 = 0.0f;
        if (distVector2 < a3)
            f2 = 1.0f;
        *Pointer<uint32_t>(a0) = f2.bits;
        *Pointer<uint32_t>(a1) = 0;
        sceVu0CopyVector(vector, camera_dir);
        vector->y = 0.0f;
        sceVu0Normalize(vector, vector);
        vector2->x = vector->z;
        vector2->y = 0.0f;
        vector2->z = -vector->x;
        sceVu0SubVector(vector, a2, camera_pos);
        vector->y = 0.0f;
        sceVu0Normalize(vector, vector);
        Float f3 = -sceVu0InnerProduct(vector, vector2);
        int n = 1;
        if (f3 < 0.0f)
            n = -1;
        if (f3 < 0.0f)
            f3 = -f3;
        Float f4 = f3 * f3;
        Float f5 = 0.7f * (Float(n) * (f4 * f4));
        *Pointer<uint32_t>(a1) = f5.bits;
        if (f5 < 0.0f)
            f5 = -f5;
        Float f6 = asFloat(*Pointer<uint32_t>(a0)) * (0.7f + 0.3f * f5);
        *Pointer<uint32_t>(a0) = f6.bits;
        *Pointer<uint32_t>(a0) = (f6 * 1.4f).bits;
    }

    // InitSeSeq(SND_SE_SEQ *): a leaf (no calls).
    DC_FUNCTION(0x15ae00, "InitSeSeq__FP10SND_SE_SEQ", void, InitSeSeq, (Pointer<SeSequence> a0))
    {
        a0->seNo = -1;
    }

    // GetSeSeq(int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x15ae10, "GetSeSeq__FPiii", int, GetSeSeq, (int a0, int a1, int a2))
    {
        int n = 0;
        *Pointer<uint32_t>(a0) = 0;
        for (int i = 0; turn(i < 32); i++)
        {
            if (se_seq[i].seNo < 0)
            {
                n = (se_seq + i).address;
                break;
            }
        }
        if (a1 >= 0)
        {
            for (int i = 0; turn(i < 32); i++)
            {
                if (a1 == se_seq[i].seNo && a2 == se_seq[i].pan)
                {
                    *Pointer<uint32_t>(a0) = 1;
                    return (se_seq + i).address;
                }
            }
        }
        return n;
    }

    // SndSeSeqInit(): it calls InitSeSeq.
    DC_FUNCTION(0x15aed0, "SndSeSeqInit__Fv", void, SndSeSeqInit, ())
    {
        for (int i = 0; turn(i < 32); i++)
            InitSeSeq(se_seq + i);
    }

    // SndSeSeqPlayStop(int, int, int): it calls GetSeSeq.
    DC_FUNCTION(0x15af20, "SndSeSeqPlayStop__Fiii", void, SndSeSeqPlayStop, (int a0, int a1, int a2))
    {
        Frame<0x20> frame;
        Pointer<int> value(frame + 0x1c);
        int seSeq = GetSeSeq(value, a0, a2);
        if (!seSeq)
            return;
        *Pointer<uint16_t>(seSeq) = a0;
        *Pointer<uint16_t>(seSeq + 2) = a1;
        if (*value)
            *Pointer<uint16_t>(seSeq + 4) = 1;
        else
            *Pointer<uint16_t>(seSeq + 4) = 0;
        *Pointer<uint16_t>(seSeq + 6) = a2;
    }

    // SndSeSeqStep(): it calls SndSePlay, SndSeStop, InitSeSeq.
    DC_FUNCTION(0x15afa0, "SndSeSeqStep__Fv", void, SndSeSeqStep, ())
    {
        for (int i = 0; turn(i < 32); i++)
        {
            int seNo = se_seq[i].seNo;
            if (seNo >= 0)
            {
                if (!se_seq[i].count)
                    SndSePlay(seNo, -1, se_seq[i].pan);
                if (se_seq[i].count >= se_seq[i].length)
                {
                    SndSeStop(se_seq[i].seNo, se_seq[i].pan);
                    InitSeSeq(se_seq + i);
                }
                se_seq[i].count++;
            }
        }
    }

    // SndSeSeqAllStop(): it calls SndSeStop, InitSeSeq.
    DC_FUNCTION(0x15b060, "SndSeSeqAllStop__Fv", void, SndSeSeqAllStop, ())
    {
        for (int i = 0; turn(i < 32); i++)
        {
            int seNo = se_seq[i].seNo;
            if (seNo >= 0)
            {
                SndSeStop(seNo, se_seq[i].pan);
                InitSeSeq(se_seq + i);
                se_seq[i].count++;
            }
        }
    }

    // GetVoiceFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15b310, "GetVoiceFile__FiPcPc", int, GetVoiceFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        sprintf(bytes, 0x299fd8 /* "voice%d" */, a0);
        sprintf(a1, 0x299fe0 /* "sound/voice/%s.snd" */, bytes);
        return sprintf(a2, 0x299f78 /* "%s.txt" */, bytes);
    }

    // GetSPInfo(int): a leaf (no calls).
    DC_FUNCTION(0x15b5b0, "GetSPInfo__Fi", int, GetSPInfo, (int a0))
    {
        if (a0 >= 0 && a0 < 64)
            return (special_se_info + a0).address;
        return 0;
    }

    // GetSPSeFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15b5f0, "GetSPSeFile__FiPcPc", int, GetSPSeFile, (int a0, int a1, int a2))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        sprintf(bytes, 0x299ff8 /* "sp%d" */, a0);
        sprintf(a1, 0x29a000 /* "sound/special/%s.snd" */, bytes);
        return sprintf(a2, 0x299f78 /* "%s.txt" */, bytes);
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
            return CSound_SE_Play(CSnd, 12, seNo, 0);
        return CSound_SE_Play3(CSnd, 12, int8_t(uint8_t(sPInfo->program)), int8_t(uint8_t(sPInfo->note)), n, 0);
    }

    // SndSPSeStop(int): it calls GetSPInfo, CSound::SE_Stop.
    DC_FUNCTION(0x15b900, "SndSPSeStop__Fi", void, SndSPSeStop, (int a0))
    {
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return;
        CSound_SE_Stop(CSnd, 12, sPInfo->program, sPInfo->note, 0);
    }

    // SndSetSPSeVolf(int, float): it calls GetSPInfo, CSound::GetSeInfTbl, fptosi, CSound::SE_SetVol.
    DC_FUNCTION(0x15b950, "SndSetSPSeVolf__Fif", void, SndSetSPSeVolf, (int a0, Float a1))
    {
        Pointer<SeTableEntry> sPInfo(GetSPInfo(a0));
        if (!sPInfo)
            return;
        int seInfTbl2 = CSound_GetSeInfTbl(CSnd);
        int fptosi2 = fptosi(Float(int16_t(*Pointer<uint16_t>((sPInfo->seNo << 2) + seInfTbl2 + 2))) * a1);
        if (fptosi2 < 0)
            fptosi2 = 0;
        if (fptosi2 >= 128)
            fptosi2 = 127;
        CSound_SE_SetVol(CSnd, 12, sPInfo->program, sPInfo->note, fptosi2, 0);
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
        CSound_SE_SetPan(CSnd, 12, sPInfo->seNo, n, 0);
    }
}
