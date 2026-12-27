// The sound module's state (the original's snd.cpp): which sound set, voice set, SP SE set and ambience are loaded,
// the files being read for them in the background, the read buffer, the sound info the set's script fills. It left
// guest RAM for the native world (world.h: snd..., ambient...), so every routine that reads or writes it is here
// (the background music's in bgm.cpp), written register by register and resumable at each of its calls. The sound
// itself (CSound at gp - 0x72C4) stays the original's.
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
        // A kind of sound file the module loads: its loaded number, the background read's (number, destination),
        // where the read's file name goes, and its Get...File / Set...File.
        struct Bank
        {
            int32_t World::*no;
            int32_t World::*bgNo;
            int32_t World::*bgTo;
            uint32_t name, getFile, setFile;
        };
        constexpr Bank kBgm{&World::bgmNo, &World::bgmBgNo, &World::bgmBgTo, 0x1cfb490, GetBGMFile.address, SetBGMFile.address};
        constexpr Bank kSet{&World::sndSetNo, &World::sndSetBgNo, &World::sndSetBgTo, 0x1cfb4b0, GetSoundFile.address, SetSoundFile.address};
        constexpr Bank kVoice{&World::sndVoiceNo, &World::sndVoiceBgNo, &World::sndVoiceBgTo, 0x1cfb4d0, GetVoiceFile.address,
                              SetVoiceFile.address};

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
    DC_FUNCTION(0x159200, "SndInitialize__Fiiii", void, SndInitialize, (int unused, int unused2, int unused3, int unused4))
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

    DC_FUNCTION(0x15a4f0, "SndSoundLoad__Fi", void, SndSoundLoad, (int no))
    {
        Frame<0xc0> frame;
        Pointer<char> soundFile(frame + 0x20);
        Pointer<char> soundFile2(frame + 0xa0);
        World &w = world();
        if (w.sndSetNo == no)
            return;
        GetSoundFile(no, soundFile, soundFile2);
        if (!LoadFile2(soundFile, w.sndReadBuffer, 0, 0))
            return;
        SetSoundFile(no, w.sndReadBuffer, soundFile2);
    }
    DC_FUNCTION(0x15a580, "SndSoundLoadBG__FiPUiPi", int, SndSoundLoadBG, (int sndSetBgNo, Pointer<int> sndSetBgTo, Pointer<int> size))
    {
        Frame<0xc0> frame;
        Pointer<char> path(frame + 0x40);
        World &w = world();
        if (size)
            *size = 0;
        if (w.sndSetNo == sndSetBgNo)
            return 0;
        GetSoundFile(sndSetBgNo, path, snd_cfg_file);
        if (!LoadFileBG(path, sndSetBgTo, size))
            return 0;
        w.sndSetBgNo = sndSetBgNo;
        w.sndSetBgTo = sndSetBgTo.address;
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
    DC_FUNCTION(0x15a6b0, "SndSePlay__Fiii", void, SndSePlay, (int se, int vol, int pan))
    {
        World &w = world();
        int volume = vol;
        int seInfo = GetSeInfo(se);
        if (!seInfo)
            return;
        if (*Pointer<int16_t>(seInfo + 4) < 0)
            volume = 127;
        int portNo = GetPortNo(se);
        if (!w.sePlayFirst)
        {
            w.sePlayed = 0;
            w.sePlayFirst = 1;
        }
        if (volume < 0)
        {
            CSound_SE_Play(CSnd, portNo, *Pointer<int16_t>(seInfo + 4), pan);
            return;
        }
        CSound_SE_Play3(CSnd, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), volume, pan);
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
        CSound_SQ_Play(CSnd, 1, no);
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
        CSound_Stop(CSnd, 1);
        w.ambientPlaying = 0;
    }

    // void SndAmbientSetVol(int vol): the ambience's volume (>= 128: 127) set (SetVol(1, vol)) when it changes.
    DC_FUNCTION(0x15b1e0, "SndAmbientSetVol__Fi", void, SndAmbientSetVol, (int vol))
    {
        World &w = world();
        int ambientVol = vol;
        if (w.ambientNo < 0)
            return;
        if (w.ambientVol == ambientVol)
            return;
        if (ambientVol < 0)
            return;
        if (ambientVol >= 128)
            ambientVol = 127;
        w.ambientVol = ambientVol;
        CSound_SetVol(CSnd, 1, ambientVol);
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
        Pointer<int> midiState(CSound_GetMidiState(CSnd));
        if (!midiState[w.ambientNo + 76])
            return 64;
        Pointer<Pointer<int>> midiState2(CSound_GetMidiState(CSnd));
        return midiState2[w.ambientNo + 76][3];
    }

    DC_FUNCTION(0x15b390, "SetVoiceFile__FiPUiPc", void, SetVoiceFile, (int sndVoiceNo, Pointer<int> sndReadBuffer, Pointer<char> fileName))
    {
        CSound_LoadSoundFileFromPack(CSnd, fileName, sndReadBuffer);
        CSound_SetVol(CSnd, 11, 256);
        world().sndVoiceNo = sndVoiceNo;
    }
    DC_FUNCTION(0x15b3f0, "SndVoiceLoad__Fi", int, SndVoiceLoad, (int sndVoiceNo))
    {
        Frame<0xc0> frame;
        Pointer<char> voiceFile(frame + 0x20);
        Pointer<char> voiceFile2(frame + 0xa0);
        World &w = world();
        if (w.sndVoiceNo == sndVoiceNo)
            return 0;
        GetVoiceFile(sndVoiceNo, voiceFile, voiceFile2);
        if (!LoadFile2(voiceFile, w.sndReadBuffer, 0, 0))
            return 0;
        SetVoiceFile(sndVoiceNo, w.sndReadBuffer, voiceFile2);
        return 1;
    }
    DC_FUNCTION(0x15b480, "SndVoiceLoadBG__FiPUiPi", int, SndVoiceLoadBG, (int sndVoiceBgNo, Pointer<int> sndVoiceBgTo, Pointer<int> size))
    {
        Frame<0xc0> frame;
        Pointer<char> path(frame + 0x40);
        World &w = world();
        if (size)
            *size = 0;
        if (w.sndVoiceNo == sndVoiceBgNo)
            return 0;
        GetVoiceFile(sndVoiceBgNo, path, voice_cfg_file);
        if (!LoadFileBG(path, sndVoiceBgTo, size))
            return 0;
        w.sndVoiceBgNo = sndVoiceBgNo;
        w.sndVoiceBgTo = sndVoiceBgTo.address;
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

    DC_FUNCTION(0x15b670, "SetSPSeFile__FiPUiPc", void, SetSPSeFile, (int sndSPSeNo, Pointer<int> sndReadBuffer, Pointer<char> fileName))
    {
        CSound_LoadSoundFileFromPack(CSnd, fileName, sndReadBuffer);
        CSound_SetVol(CSnd, 12, 256);
        world().sndSPSeNo = sndSPSeNo;
    }
    DC_FUNCTION(0x15b6d0, "SndSPSeLoad__Fi", void, SndSPSeLoad, (int sndSPSeNo))
    {
        Frame<0xc0> frame;
        Pointer<char> sPSeFile(frame + 0x20);
        Pointer<char> sPSeFile2(frame + 0xa0);
        World &w = world();
        if (w.sndSPSeNo == sndSPSeNo)
            return;
        GetSPSeFile(sndSPSeNo, sPSeFile, sPSeFile2);
        if (!LoadFile2(sPSeFile, w.sndReadBuffer, 0, 0))
            return;
        SetSPSeFile(sndSPSeNo, w.sndReadBuffer, sPSeFile2);
    }
    // The SP SE's background read does not check the loaded set.
    DC_FUNCTION(0x15b760, "SndSPSeLoadBG__FiPUiPi", void, SndSPSeLoadBG, (int sndSPSeBgNo, Pointer<int> sndSPSeBgTo, Pointer<int> size))
    {
        Frame<0xc0> frame;
        Pointer<char> path(frame + 0x40);
        World &w = world();
        if (size)
            *size = 0;
        GetSPSeFile(sndSPSeBgNo, path, sp_cfg_file);
        if (!LoadFileBG(path, sndSPSeBgTo, size))
            return;
        w.sndSPSeBgNo = sndSPSeBgNo;
        w.sndSPSeBgTo = sndSPSeBgTo.address;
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
    DC_FUNCTION(0x15bab0, "LoadSoundInfo__FP8SND_INFOPci", void, LoadSoundInfo, (Pointer<SndInfo> info, Pointer<char> text, int size))
    {
        Frame<0x8e0> frame;
        Pointer<uint8_t> bytes(frame + 0x50);
        Pointer<uint8_t> bytes2(frame + 0x474);
        World &w = world();
        Pointer<SndInfo> sndInfo = info;
        memset(info, 0, 16);
        for (int i = 0; turn(uint32_t(i) < 16); i++)
        {
            *sndInfo.as<uint8_t>() = 0;
            sndInfo = Pointer<SndInfo>(sndInfo.address + 1);
        }
        w.sndInfoCount = 0;
        w.sndInfo = info;
        CScriptInterpreter_construct(bytes);
        CScriptInterpreter_SetScript(bytes, text, size);
        CScriptInterpreter_SetTAG(bytes, Command_3, 2);
        for (;; loopTurned())
        {
            int nextTAG = CScriptInterpreter_GetNextTAG(bytes);
            if (nextTAG < 0)
                return;
            callAt<void>(CommandExe_6[nextTAG], bytes2);
        }
    }

    // The sound info's tags: each copies its two values (the words its arguments point at) to the info.
    // void CommandREVERBE(void **args): the reverb (+ 0x00, + 0x04).
    DC_FUNCTION(0x15bbb0, "CommandREVERBE__FPPv", void, CommandREVERBE, (Pointer<Pointer<int>> args))
    {
        uint32_t sndInfo = world().sndInfo.address;
        Pointer<SndInfo>(sndInfo)->reverbMode = **args;
        Pointer<SndInfo>(sndInfo)->reverbDepth = *args[1];
    }

    // void CommandTABLE(void **args): the SE tables (+ 0x08, + 0x0C).
    DC_FUNCTION(0x15bbe0, "CommandTABLE__FPPv", void, CommandTABLE, (Pointer<Pointer<int>> args))
    {
        uint32_t sndInfo = world().sndInfo.address;
        Pointer<SndInfo>(sndInfo)->seBankTable = **args;
        Pointer<SndInfo>(sndInfo)->seMapTable = *args[1];
    }

    // float SndGetVolf(int, float): a sound effect's volume, from its table.
    DC_FUNCTION(0x15a970, "SndGetVolf__Fif", int, SndGetVolf, (int se, Float volume))
    {
        Pointer<uint16_t> seInfo(GetSeInfo(se));
        if (!seInfo)
            return 0;
        Pointer<uint16_t> seInfTbl = CSound_GetSeInfTbl(CSnd);
        int total = 64;
        int bankSe = int16_t(seInfo[2]);
        if (bankSe >= 0)
            total = int16_t(seInfTbl[bankSe * 2 + 1]);
        total = fptosi(Float(total) * volume);
        if (total < 0)
            total = 0;
        if (total >= 128)
            total = 127;
        return total;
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
        int flag = 1;
        if (!sndVoiceSyncBG)
            flag = 0;
        return flag;
    }

    // SndSetCamera(CCamera *): it calls CCamera::GetPos, CCamera::GetDir.
    DC_FUNCTION(0x1596f0, "SndSetCamera__FP7CCamera", void, SndSetCamera, (Pointer<CCamera> camera2))
    {
        CCamera_GetPos(camera2, camera_pos);
        CCamera_GetDir(camera2, camera_dir);
    }

    // GetPortNo(int): it calls GetSeInfo.
    DC_FUNCTION(0x15a200, "GetPortNo__Fi", int, GetPortNo, (int se))
    {
        Pointer<uint8_t> seInfo(GetSeInfo(se));
        int result = int8_t(seInfo[3]);
        if (result >= 0)
            return result;
        return 14;
    }

    // GetSoundFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15a240, "GetSoundFile__FiPcPc", int, GetSoundFile, (int no, Pointer<char> packFile, Pointer<char> fileName))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> text(frame + 0x30);
        sprintf(text, "snd%d", no);
        sprintf(packFile, "sound/set/%s.snd", text);
        return sprintf(fileName, "%s.txt", text);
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
    DC_FUNCTION(0x15a760, "SndSePlay__Fiffi", void, SndSePlay2, (int se, Float volume, Float pan, int a3))
    {
        int seInfo = GetSeInfo(se);
        if (!seInfo)
            return;
        int sndGetVolf = SndGetVolf(se, volume);
        int panned = SndGetPanf(pan);
        if (int16_t(*Pointer<uint16_t>(seInfo + 4)) < 0)
            sndGetVolf = 127;
        int portNo = GetPortNo(se);
        CSound_SE_Play4(CSnd, portNo, int8_t(*Pointer<uint8_t>(seInfo)), int8_t(*Pointer<uint8_t>(seInfo + 1)), panned, 127, sndGetVolf, a3);
    }

    // SndSePlay(int, float *, float, float): it calls SndGetVolPan, SndSePlay.
    DC_FUNCTION(0x15a820, "SndSePlay__FiPfff", void, SndSePlay3, (int se, Pointer<Float> soundPos, Float x, Float soundFar))
    {
        Frame<0x30> frame;
        Pointer<SndSePlayAtFrame> sndSePlayAtFrame(frame + 0x0);
        if (x < 0.0f)
            x = 20.0f;
        if (soundFar < 0.0f)
            soundFar = 500.0f;
        SndGetVolPan(AddressOf(sndSePlayAtFrame, volume), AddressOf(sndSePlayAtFrame, pan), soundPos, x, soundFar);
        SndSePlay2(se, sndSePlayAtFrame->volume, sndSePlayAtFrame->pan, 0);
    }

    // SndSeStop(int, int): it calls GetSeInfo, GetPortNo, CSound::SE_Stop.
    DC_FUNCTION(0x15a8b0, "SndSeStop__Fii", void, SndSeStop, (int se, int pan))
    {
        Pointer<uint8_t> seInfo(GetSeInfo(se));
        if (!seInfo)
            return;
        int portNo = GetPortNo(se);
        CSound_SE_Stop(CSnd, portNo, int8_t(*seInfo), int8_t(seInfo[1]), pan);
    }

    // SndSetSeVol(int, int, int): it calls GetSeInfo, GetPortNo, CSound::SE_SetVol.
    DC_FUNCTION(0x15a900, "SndSetSeVol__Fiii", void, SndSetSeVol, (int se, int seNo, int volume))
    {
        if (seNo < 0)
            return;
        if (seNo >= 128)
            return;
        Pointer<uint8_t> seInfo(GetSeInfo(se));
        if (!seInfo)
            return;
        int portNo = GetPortNo(se);
        CSound_SE_SetVol(CSnd, portNo, int8_t(*seInfo), int8_t(seInfo[1]), seNo, volume);
    }

    // SndGetPanf(float): it calls fptosi.
    DC_FUNCTION(0x15aa30, "SndGetPanf__Ff", int, SndGetPanf, (Float pan))
    {
        if (pan < -1.0f)
            pan = -1.0f;
        if (pan > 1.0f)
            pan = 1.0f;
        return fptosi(63.0f * pan) + 64;
    }

    // SndSetSeVolf(int, float, int): it calls GetSeInfo, SndGetVolf, SndSetSeVol.
    DC_FUNCTION(0x15aab0, "SndSetSeVolf__Fifi", void, SndSetSeVolf, (int se, Float volume, int pan))
    {
        if (!GetSeInfo(se))
            return;
        SndSetSeVol(se, SndGetVolf(se, volume), pan);
    }

    // SndSetSePanf(int, float, int): it calls GetSeInfo, SndGetPanf, GetPortNo, CSound::SE_SetPan.
    DC_FUNCTION(0x15ab10, "SndSetSePanf__Fifi", Pointer<uint8_t>, SndSetSePanf, (int se, Float pan, int volume))
    {
        Pointer<uint8_t> seInfo(GetSeInfo(se));
        if (!seInfo)
            return seInfo;
        int panned = SndGetPanf(pan);
        int portNo = GetPortNo(se);
        return Pointer<uint8_t>(CSound_SE_SetPan2(CSnd, portNo, int8_t(*seInfo), int8_t(seInfo[1]), panned, volume));
    }

    // SndPlayFootSound(int, int, float *): it calls SndGetVolPan, SndSePlay.
    DC_FUNCTION(0x15ab90, "SndPlayFootSound__FiiPf", void, SndPlayFootSound, (int footSoundId, int foot, Pointer<Float> soundPos))
    {
        Frame<0x30> frame;
        Pointer<SndPlayFootSoundFrame> sndPlayFootSoundFrame(frame + 0x0);
        SndGetVolPan(AddressOf(sndPlayFootSoundFrame, volume), AddressOf(sndPlayFootSoundFrame, pan), soundPos, 50.0f, 300.0f);
        SndSePlay2((foot > 0) + ((footSoundId << 2) + 500), sndPlayFootSoundFrame->volume, sndPlayFootSoundFrame->pan, 0);
    }

    // SndGetVolPan(float *, float *, float *, float, float): it calls DistVector, sceVu0CopyVector, sceVu0Normalize,
    // sceVu0SubVector, sceVu0InnerProduct.
    DC_FUNCTION(0x15ac00, "SndGetVolPan__FPfPfPfff", void, SndGetVolPan, (Pointer<Float> volume, Pointer<Float> out, Pointer<Float> soundPos, Float x, Float soundFar))
    {
        Frame<0x80> frame;
        Pointer<FVector> direction(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Float distance = DistVector2(soundPos, camera_pos);
        Float loudness = 1.0f - (distance - x) / (soundFar - x);
        if (distance > soundFar)
            loudness = 0.0f;
        if (distance < x)
            loudness = 1.0f;
        *volume = loudness;
        *out = 0.0f;
        sceVu0CopyVector(direction, camera_dir);
        direction->y = 0.0f;
        sceVu0Normalize(direction, direction);
        vector->x = direction->z;
        vector->y = 0.0f;
        vector->z = -direction->x;
        sceVu0SubVector(direction, soundPos, camera_pos);
        direction->y = 0.0f;
        sceVu0Normalize(direction, direction);
        Float sceVu0InnerProduct2 = -sceVu0InnerProduct(direction, vector);
        int side = 1;
        if (sceVu0InnerProduct2 < 0.0f)
            side = -1;
        if (sceVu0InnerProduct2 < 0.0f)
            sceVu0InnerProduct2 = -sceVu0InnerProduct2;
        loudness = sceVu0InnerProduct2 * sceVu0InnerProduct2;
        loudness = 0.7f * (Float(side) * (loudness * loudness));
        *out = loudness;
        if (loudness < 0.0f)
            loudness = -loudness;
        loudness = *volume * (0.7f + 0.3f * loudness);
        *volume = loudness;
        *volume = loudness * 1.4f;
    }

    // InitSeSeq(SND_SE_SEQ *): a leaf (no calls).
    DC_FUNCTION(0x15ae00, "InitSeSeq__FP10SND_SE_SEQ", void, InitSeSeq, (Pointer<SeSequence> seSequence2))
    {
        seSequence2->seNo = -1;
    }

    // GetSeSeq(int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x15ae10, "GetSeSeq__FPiii", Pointer<uint16_t>, GetSeSeq, (Pointer<int> out, int seNo, int pan))
    {
        int seqEntry = 0;
        *out = 0;
        for (int i = 0; turn(i < 32); i++)
        {
            if (se_seq[i].seNo < 0)
            {
                seqEntry = (se_seq + i).address;
                break;
            }
        }
        if (seNo >= 0)
        {
            for (int i = 0; turn(i < 32); i++)
            {
                if (seNo == se_seq[i].seNo && pan == se_seq[i].pan)
                {
                    *out = 1;
                    return AddressOf(se_seq + i, seNo).as<uint16_t>();
                }
            }
        }
        return Pointer<uint16_t>(seqEntry);
    }

    // SndSeSeqInit(): it calls InitSeSeq.
    DC_FUNCTION(0x15aed0, "SndSeSeqInit__Fv", void, SndSeSeqInit, ())
    {
        for (int i = 0; turn(i < 32); i++)
            InitSeSeq(se_seq + i);
    }

    // SndSeSeqPlayStop(int, int, int): it calls GetSeSeq.
    DC_FUNCTION(0x15af20, "SndSeSeqPlayStop__Fiii", void, SndSeSeqPlayStop, (int seNo, int loopLength, int pan))
    {
        Frame<0x20> frame;
        Pointer<int> out(frame + 0x1c);
        Pointer<uint16_t> seSeq = GetSeSeq(out, seNo, pan);
        if (!seSeq)
            return;
        *seSeq = seNo;
        seSeq[1] = loopLength;
        if (*out)
            seSeq[2] = 1;
        else
            seSeq[2] = 0;
        seSeq[3] = pan;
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
    DC_FUNCTION(0x15b310, "GetVoiceFile__FiPcPc", int, GetVoiceFile, (int sndVoiceBgNo, Pointer<char> packFile, Pointer<char> fileName))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> text(frame + 0x30);
        sprintf(text, "voice%d", sndVoiceBgNo);
        sprintf(packFile, "sound/voice/%s.snd", text);
        return sprintf(fileName, "%s.txt", text);
    }

    // GetSPInfo(int): a leaf (no calls).
    DC_FUNCTION(0x15b5b0, "GetSPInfo__Fi", Pointer<SeTableEntry>, GetSPInfo, (int spSeNo))
    {
        if (spSeNo >= 0 && spSeNo < 64)
            return special_se_info + spSeNo;
        return nullptr;
    }

    // GetSPSeFile(int, char *, char *): it calls sprintf.
    DC_FUNCTION(0x15b5f0, "GetSPSeFile__FiPcPc", int, GetSPSeFile, (int sndSPSeBgNo, Pointer<char> packFile, Pointer<char> fileName))
    {
        Frame<0x40> frame;
        Pointer<uint8_t> text(frame + 0x30);
        sprintf(text, "sp%d", sndSPSeBgNo);
        sprintf(packFile, "sound/special/%s.snd", text);
        return sprintf(fileName, "%s.txt", text);
    }

    // SndSPSePlay(int, int): it calls GetSPInfo, CSound::SE_Play.
    DC_FUNCTION(0x15b880, "SndSPSePlay__Fii", Pointer<SeTableEntry>, SndSPSePlay, (int spSeNo, int volume))
    {
        int volume2 = volume;
        Pointer<SeTableEntry> sPInfo = GetSPInfo(spSeNo);
        if (!sPInfo)
            return sPInfo;
        int seNo = sPInfo->seNo;
        if (seNo < 0)
            volume2 = 64;
        if (volume2 < 0)
            return Pointer<SeTableEntry>(CSound_SE_Play(CSnd, 12, seNo, 0));
        return Pointer<SeTableEntry>(CSound_SE_Play3(CSnd, 12, int8_t(uint8_t(sPInfo->program)), int8_t(uint8_t(sPInfo->note)), volume2, 0));
    }

    // SndSPSeStop(int): it calls GetSPInfo, CSound::SE_Stop.
    DC_FUNCTION(0x15b900, "SndSPSeStop__Fi", void, SndSPSeStop, (int spSeNo))
    {
        Pointer<SeTableEntry> sPInfo = GetSPInfo(spSeNo);
        if (!sPInfo)
            return;
        CSound_SE_Stop(CSnd, 12, sPInfo->program, sPInfo->note, 0);
    }

    // SndSetSPSeVolf(int, float): it calls GetSPInfo, CSound::GetSeInfTbl, fptosi, CSound::SE_SetVol.
    DC_FUNCTION(0x15b950, "SndSetSPSeVolf__Fif", void, SndSetSPSeVolf, (int spSeNo, Float volume))
    {
        Pointer<SeTableEntry> sPInfo = GetSPInfo(spSeNo);
        if (!sPInfo)
            return;
        Pointer<uint16_t> seInfTbl = CSound_GetSeInfTbl(CSnd);
        int seNo = fptosi(Float(int16_t(seInfTbl[sPInfo->seNo * 2 + 1])) * volume);
        if (seNo < 0)
            seNo = 0;
        if (seNo >= 128)
            seNo = 127;
        CSound_SE_SetVol(CSnd, 12, sPInfo->program, sPInfo->note, seNo, 0);
    }

    // SndSetSPSePanf(int, float): it calls GetSPInfo, fptosi, CSound::SE_SetPan.
    DC_FUNCTION(0x15ba00, "SndSetSPSePanf__Fif", void, SndSetSPSePanf, (int spSeNo, Float pan))
    {
        if (pan < -1.0f)
            pan = -1.0f;
        if (pan > 1.0f)
            pan = 1.0f;
        Pointer<SeTableEntry> sPInfo = GetSPInfo(spSeNo);
        if (!sPInfo)
            return;
        int pan2 = fptosi(63.0f * pan) + 64;
        CSound_SE_SetPan(CSnd, 12, sPInfo->seNo, pan2, 0);
    }
}
