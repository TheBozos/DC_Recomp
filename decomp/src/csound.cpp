// The sound driver's EE side (CSound, the original's sound.cpp): its start (Init) and its frame (Step). What it keeps
// in globals (the IOP buffer ezMidi gave it, a first-call flag, two words it clears) left guest RAM for the native
// world (world.h: csound...); these two are its only readers and writers. The CSound object, the MIDI stream's
// tables (0x1CE7570..) and the channels' fades (0x1CE8240..) stay in guest memory.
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
        constexpr uint32_t kStream = 0x1ce7570, kBlocks = 0x1ce7600;

    }

    // int CSound::Init(int, int, int, int): the driver started (ezMidiInit, set_spu with the four), its IOP buffer
    // taken once (ezMidi(0x8010, 0x4000)), the MIDI stream's six blocks (0x200 bytes each) and the channels' states
    // set; 1 when sceMSIn_Init fails, else 0. s3..s0 the four.
    DC_FUNCTION(0x144d60, "Init__6CSoundFiiii", void, CSound_Init, (int self, int a1, int a2, int a3, int a4))
    {
        World &w = world();
        static constexpr int kChannelsBase[] = {0x1ce8240, 0x1ce82c0, 0x1ce8340, 0x1ce8440, 0x1ce83c0, 0x1ce84c0,
            0x1ce8540, 0x1ce85c0};
        static constexpr int kChannelsClear[] = {0, 0x1ce8298, 0x1ce8318, 0x1ce8398, 0x1ce8498, 0x1ce8418,
            0x1ce8518, 0x1ce8598};
        static constexpr int kChannelsSize[] = {0x5010, 0x7d010, 0x7d010, 0x16e900, 0x16e900, 0x16e900, 0x18ae20,
            0x1b6d40};
        if (!w.csoundStarted)
        {
            w.csoundFirstWord = 0;
            w.csoundStarted = 1;
        }
        printf(0x299890 /* "EzMIDI initialize...\n" */, a1, a2, a3, a4);
        ezMidiInit();
        set_spu(a1, a2, a3, a4);
        if (!w.csoundIopBuffer)
        {
            w.csoundIopBuffer = ezMidi(32784, 16384);
            sceSifInitIopHeap();
            printf(0x2998b0 /* "iopMSINBuffAddr %d\n" */, w.csoundIopBuffer);
        }
        // The MIDI stream's header (0x1CE7570): 2, its first table (0x1CE7590: 0, 0, 6, the blocks' table).
        msinCtx[4] = 0;
        msinCtx[3] = 0;
        msinCtx[2] = 0;
        *msinCtx = 2;
        msinCtx[1] = msinBfGrp.address;
        *msinBfGrp = 0;
        msinBfGrp[1] = 0;
        msinBfGrp[2] = 6;
        msinBfGrp[3] = msinBfCtx.address;
        for (int i = 0; turn(i < 6); i++)
        {
            // Block i: (0, its 0x200 bytes at 0x1CE7600 + i * 0x200), the block's size 0x200 and 0.
            msinBfCtx[i * 2] = 0;
            msinBfCtx[i * 2 + 1] = (msinBf + i * 128).address;
            msinBf[i * 128] = 512;
            msinBf[i * 128 + 1] = 0;
        }
        if (sceMSIn_Init(kStream))
        {
            printf(0x2998d0 /* "sceMSIn_Init Error\n" */);
            return;
        }
        w.csoundClearedWord = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                midi_state->bankSCount = 0;
                *Pointer<uint32_t>(AddressOf(midi_state, gap3DC[0]).address) = 0;
                midi_state->fadeChBOn = 0;
                return;
            }
            int n = i;
            if (kChannelsClear[n])
            {
                *Pointer<uint32_t>(kChannelsClear[n]) = 0;
                *Pointer<uint32_t>(kChannelsClear[n] + 4) = 0;
                *Pointer<uint32_t>(kChannelsClear[n] + 20) = 0;
            }
            *Pointer<uint32_t>(kChannelsBase[n]) = 0;
            *Pointer<uint32_t>(kChannelsBase[n] + 4) = kChannelsSize[n];
            for (int i2 = 0; turn(i2 < 10); i2++)
                *Pointer<uint32_t>(kChannelsBase[i] + 8 + i2 * 4) = 0;
            i++;
        }
    }

    // void CSound::Step(): each channel fading moved a step toward its target (stopped there: the flag cleared) and
    // its volume set (SetVol(this, channel, (int) volume)); then the MIDI stream's blocks with data sent to the IOP
    // buffer (ezTransToIOP, 0x200 bytes each; a failure printed) and emptied. s0 this; s1 the block's count.
    DC_FUNCTION(0x145f20, "Step__6CSoundFv", void, CSound_Step, (int self))
    {
        static constexpr int kFadeListChannel[] = {0, 1, 2, 15, 14, 10, 13, 12, 11};
        static constexpr int kFadeListFlag[] = {0x1ce829c, 0x1ce839c, 0x1ce849c, 0x1ce832c, 0x1ce84ac, 0x1ce842c,
            0x1ce852c, 0x1ce85ac, 0x1ce862c};
        int n;
        for (int i = 0; i < 9; i++)
        {
            uint32_t n2 = kFadeListFlag[i];
            if (*Pointer<uint32_t>(n2))
            {
                *Pointer<uint32_t>(n2 + 8) = (asFloat(*Pointer<uint32_t>(n2 + 8)) + asFloat(*Pointer<uint32_t>(n2 + 12))).bits;
                // Rising: at or past the target, there.
                if (asFloat(*Pointer<uint32_t>(n2 + 12)) > 0.0f)
                {
                    Float f2 = Float(int(*Pointer<uint32_t>(n2 + 4)));
                    if (asFloat(*Pointer<uint32_t>(n2 + 8)) > f2)
                    {
                        *Pointer<uint32_t>(n2 + 8) = f2.bits;
                        *Pointer<uint32_t>(n2) = 0;
                    }
                }
                // Falling: below it, there.
                if (asFloat(*Pointer<uint32_t>(n2 + 12)) < 0.0f)
                {
                    Float f2 = Float(int(*Pointer<uint32_t>(n2 + 4)));
                    if (asFloat(*Pointer<uint32_t>(n2 + 8)) < f2)
                    {
                        *Pointer<uint32_t>(n2 + 8) = f2.bits;
                        *Pointer<uint32_t>(n2) = 0;
                    }
                }
                int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(n2 + 8)));
                if (!kFadeListChannel[i])
                    n = 0;
                else
                    n = kFadeListChannel[i];
                CSound_SetVol(self, n, fptosi2);
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            if (msinBf[i * 128 + 1] && ezTransToIOP(world().csoundIopBuffer + i * 512, msinBf + i * 128, 512))
                printf(0x2999f0 /* "EX MIDI SEND ERR!! SIZE= %d\n" */, msinBf[i * 128 + 1]);
            msinBf[i * 128 + 1] = 0;
        }
    }

    // int CSound::SE_Play(int, int, int): a sound effect played (its table entry's volume and pan).
    DC_FUNCTION(0x1457c0, "SE_Play__6CSoundFiii", int, CSound_SE_Play, (int self, int a1, int a2, int a3))
    {
        return CSound_SE_Play4(self, a1, se_inf_tbl->entries[a2].program, se_inf_tbl->entries[a2].note, 64, 127, se_inf_tbl->entries[a2].level, a3);
    }

    // int CSound::SQ_Play(int, int): a sequence played.
    DC_FUNCTION(0x145220, "SQ_Play__6CSoundFii", int, CSound_SQ_Play, (int self, int a1, int a2))
    {
        int bankAIop = 0;
        int n = 0;
        if (a1 != 2)
        {
            if (a1 != 1)
            {
                if (!a1)
                {
                    if (a2 >= midiState().bankACount)
                        return printf(0x2998f0, a2, a2);
                    bankAIop = midi_state->bankAIop[a2];
                    n = *Pointer<uint32_t>(midi_state->bankAEe[a2] + 12);
                }
            }
            else
            {
                if (a2 >= midiState().bankECount)
                    return printf(0x2998f0, a2, a2);
                bankAIop = midi_state->bankEIop[a2];
                n = *Pointer<uint32_t>(midi_state->bankEEe[a2] + 12);
            }
        }
        else
        {
            if (a2 >= midiState().bankICount)
                return printf(0x2998f0, a2, a2);
            bankAIop = midi_state->bankIIop[a2];
            n = *Pointer<uint32_t>(midi_state->bankIEe[a2] + 12);
        }
        printf(0x299930 /* "MIDI start! port=%d \n" */, a1, a2);
        ezMidi(a1 + 64, bankAIop);
        ezMidi(a1 + 176, n);
        ezMidi(a1 + 48, 0);
        return ezMidi(a1, 0);
    }

    // int CSound::LoadSoundFileFromPack(char *, unsigned int *): a sound file found in its pack and loaded.
    DC_FUNCTION(0x1440d0, "LoadSoundFileFromPack__6CSoundFPcPUi", int, CSound_LoadSoundFileFromPack, (int self, int a1, int a2))
    {
        Frame<0x50> frame;
        Pointer<LoadSoundFileFromPackFrame> loadSoundFileFromPackFrame(frame + 0x0);
        loadSoundFileFromPackFrame->separators = *Pointer<uint16_t>(0x2a1ea0 /* "\n" */);
        printf(0x2997a8 /* "SND_INF= %s \n" */, a1, a2);
        int strtok2 = strtok(GetPackFile2(a2, a1, AddressOf(loadSoundFileFromPackFrame, size)), AddressOf(loadSoundFileFromPackFrame, separators));
        while (turn(strtok2))
        {
            strncpy(wk_name, 0x2997c0, 9);
            strncpy(wk_name2, 0x2997c0, 9);
            strncpy(wk_name, strtok2, 9);
            if (!strncmp(wk_name + 6, 0x2997e8 /* ".sq" */, 3))
            {
                if (!strncmp(wk_name + 5, 0x2997f0 /* "a" */, 1))
                {
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    CSound_LoadSeq_A(self, packFile2, loadSoundFileFromPackFrame->size);
                    int i;
                    for (i = 0; turn(i < sqInfTbl().count); i++)
                    {
                        if (!strncmp(wk_name, AddressOf(sq_inf_tbl, gap000[i * 16]), 9))
                            break;
                    }
                    if (i < sqInfTbl().count)
                    {
                        midi_state->bankAEe[midiState().bankACount] = AddressOf(sq_inf_tbl, gap000[i * 16]).address;
                        midiState().bankACount++;
                    }
                    else
                        printf(0x299800, wk_name);
                }
                if (!strncmp(wk_name + 5, 0x299840 /* "e" */, 1))
                {
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    CSound_LoadSeq_E(self, packFile2, loadSoundFileFromPackFrame->size);
                    int i;
                    for (i = 0; turn(i < sqInfTbl().count); i++)
                    {
                        if (!strncmp(wk_name, AddressOf(sq_inf_tbl, gap000[i * 16]), 9))
                            break;
                    }
                    if (i < sqInfTbl().count)
                    {
                        midi_state->bankEEe[midiState().bankECount] = AddressOf(sq_inf_tbl, gap000[i * 16]).address;
                        midiState().bankECount++;
                    }
                    else
                        printf(0x299800, wk_name);
                }
                if (!strncmp(wk_name + 5, 0x299848 /* "i" */, 1))
                {
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    CSound_LoadSeq_I(self, packFile2, loadSoundFileFromPackFrame->size);
                    int i;
                    for (i = 0; turn(i < sqInfTbl().count); i++)
                    {
                        if (!strncmp(wk_name, AddressOf(sq_inf_tbl, gap000[i * 16]), 9))
                            break;
                    }
                    if (i < sqInfTbl().count)
                    {
                        midi_state->bankIEe[midiState().bankICount] = AddressOf(sq_inf_tbl, gap000[i * 16]).address;
                        midiState().bankICount++;
                    }
                    else
                        printf(0x299800, wk_name);
                }
            }
            if (!strncmp(wk_name + 6, 0x299850 /* ".hd" */, 3))
            {
                if (!strncmp(wk_name + 5, 0x2997f0 /* "a" */, 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_A(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, 0x299860 /* "c" */, 1))
                {
                    strcpy(wk_name2, wk_name);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_C(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, 0x299840 /* "e" */, 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_E(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, 0x299848 /* "i" */, 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_I(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, 0x299868 /* "g" */, 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_G(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, 0x299870 /* "m" */, 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_M(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, 0x299878 /* "q" */, 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_Q(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, 0x299880 /* "s" */, 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, 0x299858 /* "bd" */);
                    int packFile2 = GetPackFile2(a2, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile22 = GetPackFile2(a2, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_S(self, packFile2, loadSoundFileFromPackFrame->size, packFile22, loadSoundFileFromPackFrame->bodySize);
                }
            }
            strtok2 = strtok(0, AddressOf(loadSoundFileFromPackFrame, separators));
        }
        return 0;
    }

    // int CSound::GetSeNo(int, int): a sound effect's number in the loaded table (its set and its index).
    DC_FUNCTION(0x143b70, "GetSeNo__6CSoundFii", int, CSound_GetSeNo, (int self, int a1, int a2))
    {
        int i = 0;
        int count2;
        for (;;)
        {
            count2 = seInfTbl().count;
            if (i >= count2)
                break;
            loopTurned();
            if (a1 == se_inf_tbl->entries[i].program && a2 == se_inf_tbl->entries[i].note)
                break;
            i++;
        }
        if (i < count2)
            return i;
        return -1;
    }

    // int CSound::LoadSeInf(char *, unsigned int *): the sound effects' table read from its file.
    DC_FUNCTION(0x144bc0, "LoadSeInf__6CSoundFPcPUi", void, CSound_LoadSeInf, (int self, int a1, int a2))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<FileSize> fileSize(frame + 0x28);
        Pointer<uint8_t> bytes(frame + 0x2c);
        LoadFile(a1, a2, fileSize);
        *Pointer<uint8_t>(a2 + fileSize->size) = 0;
        int n = int16_t(*Pointer<uint16_t>(0x2a1eb4));
        int n2 = *Pointer<uint8_t>(0x2a1eb6);
        values[0] = *Pointer<uint32_t>(0x2a1eb0);
        *Pointer<uint16_t>(values.address + 4) = n;
        *Pointer<uint8_t>(values.address + 6) = n2;
        seInfTbl().count = 0;
        strtok(a2, 0x299888);
        int strtok2 = strtok(0, values);
        while (turn(strtok2))
        {
            strncpy(bytes, strtok2, 4);
            int atoi2 = atoi(bytes);
            se_inf_tbl->entries[int(seInfTbl().count)].program = atoi2;
            strncpy(bytes, strtok(0, values), 4);
            int atoi3 = atoi(bytes);
            se_inf_tbl->entries[int(seInfTbl().count)].note = atoi3;
            strncpy(bytes, strtok(0, values), 4);
            int atoi4 = atoi(bytes);
            se_inf_tbl->entries[int(seInfTbl().count)].level = atoi4;
            strtok2 = strtok(0, values);
            seInfTbl().count++;
        }
    }

    // int CSound::LoadSqInf(char *, unsigned int *): the sequences' table read from its file.
    DC_FUNCTION(0x144a90, "LoadSqInf__6CSoundFPcPUi", void, CSound_LoadSqInf, (int self, int a1, int a2))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<FileSize> fileSize(frame + 0x28);
        Pointer<uint8_t> bytes(frame + 0x2c);
        LoadFile(a1, a2, fileSize);
        *Pointer<uint8_t>(a2 + fileSize->size) = 0;
        int n = int16_t(*Pointer<uint16_t>(0x2a1eac));
        int n2 = *Pointer<uint8_t>(0x2a1eae);
        values[0] = *Pointer<uint32_t>(0x2a1ea8);
        *Pointer<uint16_t>(values.address + 4) = n;
        *Pointer<uint8_t>(values.address + 6) = n2;
        strtok(a2, 0x299888);
        int strtok2 = strtok(0, values);
        while (turn(strtok2))
        {
            strncpy(AddressOf(sq_inf_tbl, gap000[sqInfTbl().count * 16]), strtok2, 9);
            strcpy(bytes, strtok(0, values));
            int atoi2 = atoi(bytes);
            *Pointer<uint32_t>(AddressOf(sq_inf_tbl, gap000[sqInfTbl().count * 16 + 12]).address) = atoi2;
            sqInfTbl().count++;
            strtok2 = strtok(0, values);
        }
    }

    // CSound::StopVoice(int): it calls sceSdRemote, printf.
    DC_FUNCTION(0x143bf0, "StopVoice__6CSoundFi", int, CSound_StopVoice, (int self, int a1))
    {
        sceSdRemote(1, 32816, a1 | 5632, GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + (g_currentDir + 383).address).address).address).address).address);
        return printf(0x2996d0 /* "voice completed Core=%d\n" */, a1);
    }

    // CSound::SetReverb(int, int, int): it calls sceSdRemote.
    DC_FUNCTION(0x143c50, "SetReverb__6CSoundFiii", int, CSound_SetReverb, (int self, int a1, int a2, int a3))
    {
        Frame<0x60> frame;
        Pointer<SetReverbFrame> setReverbFrame(frame + 0x0);
        sceSdRemote(1, 32880, 10, 128);
        sceSdRemote(1, 32848, a1 | 7424, 0x1fffff - (a1 << 17));
        setReverbFrame->attr.depthL = 0;
        setReverbFrame->attr.depthR = 0;
        setReverbFrame->attr.mode = a2 | 256;
        sceSdRemote(1, 33072, a1, frame + 0x40);
        sceSdRemote(1, 32880, a1 | 2, 1);
        int n = (a3 << 8) & 65535;
        sceSdRemote(1, 32784, a1 | 2944, n);
        sceSdRemote(1, 32784, a1 | 3200, n);
        sceSdRemote(1, 32784, a1 | 2432, 16383);
        return sceSdRemote(1, 32784, a1 | 2688, 16383);
    }

    // set_spu(int, int, int, int): it calls sceSdRemoteInit, sceSdRemote.
    DC_FUNCTION(0x143d70, "set_spu__Fiiii", int, set_spu, (int a0, int a1, int a2, int a3))
    {
        Frame<0x60> frame;
        Pointer<SetSpuFrame> setSpuFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0x50);
        argSpills->r4 = a0;
        argSpills->r5 = a1;
        argSpills->r6 = a2;
        argSpills->r7 = a3;
        sceSdRemoteInit();
        sceSdRemote(1, 32768, 0);
        int sceSdRemote2 = sceSdRemote(1, 32880, 10, 128);
        for (int i = 0; turn(i < 2); i++)
        {
            sceSdRemote(1, 32848, i | 7424, 0x1fffff - (i << 17));
            setSpuFrame->attr.depthL = 0;
            setSpuFrame->attr.depthR = 0;
            setSpuFrame->attr.mode = *Pointer<uint32_t>(i * 4 + setSpuFrame.address + 80) | 256;
            sceSdRemote(1, 33072, i, frame + 0x30);
            sceSdRemote(1, 32880, i | 2, 1);
            int n = (*Pointer<uint32_t>(i * 4 + setSpuFrame.address + 88) << 8) & 65535;
            sceSdRemote(1, 32784, i | 2944, n);
            sceSdRemote(1, 32784, i | 3200, n);
            sceSdRemote(1, 32784, i | 2432, 16383);
            sceSdRemote2 = sceSdRemote(1, 32784, i | 2688, 16383);
        }
        return sceSdRemote2;
    }

    // TransHdBd(int, int, int, int): it calls printf, sceSifInitIopHeap, sceSifAllocIopHeap, ezTransToIOP, FlushCache,
    // ezMidi, sceSifFreeIopHeap.
    DC_FUNCTION(0x143ee0, "TransHdBd__Fiiii", void, TransHdBd, (int a0, int a1, int a2, int a3))
    {
        if (!a3)
        {
            printf(0x2996f0 /* "BD LOAD Err!!!!!!!!!!!!!!!!!!!!!\n" */, a1, a2, a3);
            gBank().headSize = 0;
            gBank().bodyAddr = 0;
            return;
        }
        if (!a1)
        {
            printf(0x299720 /* "HD LOAD Err!!!!!!!!!!!!!!!!!!!!!\n" */, a1, a2, a3);
            gBank().headSize = 0;
            gBank().bodyAddr = 0;
            return;
        }
        sceSifInitIopHeap();
        int sceSifAllocIopHeap2 = sceSifAllocIopHeap(a3 + 16);
        if (!sceSifAllocIopHeap2)
        {
            printf(0x299750 /* "AllocIopHeap Err\n" */);
            return;
        }
        if (ezTransToIOP(sceSifAllocIopHeap2, a2, a3))
            printf(0x299770 /* "ezTransToIOP Err\n" */);
        gBank().headAddr = sceSifAllocIopHeap2;
        gBank().headSize = a3;
        FlushCache();
        ezMidi(36976, g_gBank.address);
        sceSifInitIopHeap();
        sceSifFreeIopHeap(sceSifAllocIopHeap2);
        sceSifInitIopHeap();
        int sceSifAllocIopHeap3 = sceSifAllocIopHeap(a1 + 16);
        if (!sceSifAllocIopHeap3)
        {
            printf(0x299750 /* "AllocIopHeap Err\n" */);
            return;
        }
        printf(0x299790 /* "AllocIopHeap %d \n" */, sceSifAllocIopHeap3);
        if (ezTransToIOP(sceSifAllocIopHeap3, a0, a1))
            printf(0x299770 /* "ezTransToIOP Err\n" */);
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
                    if (a2 >= midiState().bankACount)
                    {
                        printf(0x2998f0, a2, a2, a3);
                        return;
                    }
                    bankAIop = midi_state->bankAIop[a2];
                }
            }
            else
            {
                if (a2 >= midiState().bankECount)
                {
                    printf(0x2998f0, a2, a2, a3);
                    return;
                }
                bankAIop = midi_state->bankEIop[a2];
            }
        }
        else
        {
            if (a2 >= midiState().bankICount)
            {
                printf(0x2998f0, a2, a2, a3);
                return;
            }
            bankAIop = midi_state->bankIIop[a2];
        }
        ezMidi(a1 + 32, 0);
        printf(0x299930 /* "MIDI start! port=%d \n" */, a1);
        ezMidi(a1 + 64, bankAIop);
        ezMidi(a1 + 176, a3);
        ezMidi(a1 + 48, 0);
        ezMidi(a1, 0);
    }

    // CSound::SQ_RePlay(int): it calls printf, ezMidi.
    DC_FUNCTION(0x1455a0, "SQ_RePlay__6CSoundFi", void, CSound_SQ_RePlay, (int self, int a1))
    {
        printf(0x299950 /* "MIDI restart! port=%d \n" */, a1);
        ezMidi(a1, 0);
    }

    // CSound::SE_Play(int, int, int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x1455f0, "SE_Play__6CSoundFiiiiiii", int, CSound_SE_Play4, (int self, int a1, int a2, int a3, int a4, int a5, int a6, int a7))
    {
        Frame<0xb0> frame;
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0xa8);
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
        sceMSIn_PutMsg(msinCtx, n2, ((a2 & 127) << 8) | 192);
        hsSynthMessage->status = 249;
        hsSynthMessage->data[0] = 0;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = a6;
        hsSynthMessage->data[3] = 0;
        sceMSIn_PutHsMsg(msinCtx, n2, hsSynthMessage);
        hsSynthMessage->data[0] = 2;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = 0;
        hsSynthMessage->data[3] = 64;
        hsSynthMessage->status = 249;
        hsSynthMessage->data[0] = 1;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = a4;
        hsSynthMessage->data[3] = 0;
        sceMSIn_PutHsMsg(msinCtx, n2, hsSynthMessage);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 16;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = a3;
        hsSynthMessage->data[3] = a7;
        hsSynthMessage->data[4] = a5;
        hsSynthMessage->data[5] = 0;
        return sceMSIn_PutHsMsg(msinCtx, n2, hsSynthMessage);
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
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0x58);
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
        sceMSIn_PutMsg(msinCtx, n2, ((a2 & 127) << 8) | 192);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 0;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = a3;
        hsSynthMessage->data[3] = a5;
        hsSynthMessage->data[4] = a4;
        hsSynthMessage->data[5] = 0;
        sceMSIn_PutHsMsg(msinCtx, n2, hsSynthMessage);
    }

    // CSound::SE_SetPan(int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145990, "SE_SetPan__6CSoundFiiiii", int, CSound_SE_SetPan2, (int self, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x60> frame;
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0x58);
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
        sceMSIn_PutMsg(msinCtx, n2, ((a2 & 127) << 8) | 192);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 1;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = a3;
        hsSynthMessage->data[3] = a5;
        hsSynthMessage->data[4] = a4;
        hsSynthMessage->data[5] = 0;
        return sceMSIn_PutHsMsg(msinCtx, n2, hsSynthMessage);
    }

    // CSound::SE_SetPan(int, int, int, int): it calls CSound::SE_SetPan.
    DC_FUNCTION(0x145aa0, "SE_SetPan__6CSoundFiiii", void, CSound_SE_SetPan, (int self, int a1, int a2, int a3, int a4))
    {
        CSound_SE_SetPan2(self, a1, se_inf_tbl->entries[a2].program, se_inf_tbl->entries[a2].note, a3, a4);
    }

    // CSound::SE_Stop(int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145af0, "SE_Stop__6CSoundFiiii", int, CSound_SE_Stop, (int self, int a1, int a2, int a3, int a4))
    {
        Frame<0x50> frame;
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0x48);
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
        sceMSIn_PutMsg(msinCtx, n2, ((a2 & 127) << 8) | 192);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 16;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = a3;
        hsSynthMessage->data[3] = a4;
        hsSynthMessage->data[4] = 0;
        hsSynthMessage->data[5] = 0;
        return sceMSIn_PutHsMsg(msinCtx, n2, hsSynthMessage);
    }

    // CSound::Fade(int, float, int): it calls ezMidi.
    DC_FUNCTION(0x145bf0, "Fade__6CSoundFifi", void, CSound_Fade, (int self, int a1, Float a2, int a3))
    {
        if (a1 == 11)
        {
            midiState().fadeChBOn = 1;
            midiState().fadeChBTarget = a3;
            midiState().fadeChBStep = a2;
            midiState().fadeChBVolume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1 == 12)
        {
            midiState().fadeChCOn = 1;
            midiState().fadeChCTarget = a3;
            midiState().fadeChCStep = a2;
            midiState().fadeChCVolume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1 == 13)
        {
            midiState().fadeChDOn = 1;
            midiState().fadeChDTarget = a3;
            midiState().fadeChDStep = a2;
            midiState().fadeChDVolume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1 == 10)
        {
            midiState().fadeChAOn = 1;
            midiState().fadeChATarget = a3;
            midiState().fadeChAStep = a2;
            midiState().fadeChAVolume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1 == 14)
        {
            midiState().fadeChEOn = 1;
            midiState().fadeChETarget = a3;
            midiState().fadeChEStep = a2;
            midiState().fadeChEVolume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1 == 15)
        {
            midiState().fadeChFOn = 1;
            midiState().fadeChFTarget = a3;
            midiState().fadeChFStep = a2;
            midiState().fadeChFVolume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1 == 2)
        {
            midiState().fadeCh2On = 1;
            midiState().fadeCh2Target = a3;
            midiState().fadeCh2Step = a2;
            midiState().fadeCh2Volume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1 == 1)
        {
            midiState().fadeCh1On = 1;
            midiState().fadeCh1Target = a3;
            midiState().fadeCh1Step = a2;
            midiState().fadeCh1Volume = Float(ezMidi(a1 + 32992, 0));
            return;
        }
        if (a1)
            return;
        midiState().fadeCh0On = 1;
        midiState().fadeCh0Target = a3;
        midiState().fadeCh0Step = a2;
        midiState().fadeCh0Volume = Float(ezMidi(a1 + 32992, 0));
    }

    // CSound::Stop(int): it calls ezMidi, printf.
    DC_FUNCTION(0x146910, "Stop__6CSoundFi", void, CSound_Stop, (int self, int a1))
    {
        ezMidi(a1 + 32, 0);
        printf(0x299a10 /* "MIDI stop! %d\n" */, a1);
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
            for (int i = 0; turn(i < midiState().bankACount); i++)
            {
                if (midi_state->bankAIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankAIop[i]);
                }
            }
            midiState().bankACount = 0;
        }
        gBank().fileOffset = midiState().bankAOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankAData = gBank().bodyAddr;
        ezMidi(36944, g_gBank.address);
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
            for (int i = 0; turn(i < midiState().bankCCount); i++)
            {
                if (midi_state->bankCIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankCIop[i]);
                }
            }
            midiState().bankCCount = 0;
            for (int i = 0; turn(i < midiState().bankECount); i++)
            {
                if (midi_state->bankEIop[i])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankEIop[i]);
                }
            }
            midiState().bankECount = 0;
        }
        gBank().fileOffset = midiState().bankCOffset;
        TransHdBd(a1, a2, a3, a4);
        midiState().bankCData = gBank().bodyAddr;
        midiState().bankEOffset = midiState().bankCOffset + gBank().headSize + 16;
        ezMidi(36959, g_gBank.address);
        ezMidi(175, 12400);
        ezMidi(191, 0);
    }
}
