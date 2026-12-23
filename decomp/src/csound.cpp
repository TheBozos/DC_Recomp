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
    DC_FUNCTION(0x144d60, "Init__6CSoundFiiii", void, CSound_Init, (int self, int r, int r2, int r3, int r4))
    {
        World &w = world();
        static constexpr int kChannelsBase[] = {0x1ce8240, 0x1ce82c0, 0x1ce8340, 0x1ce8440, 0x1ce83c0, 0x1ce84c0,
            0x1ce8540, 0x1ce85c0};
        static constexpr int kChannelsClear[] = {0, 0x1ce8298, 0x1ce8318, 0x1ce8398, 0x1ce8498, 0x1ce8418,
            0x1ce8518, 0x1ce8598};
        static constexpr int kChannelsSize[] = {0x5010, 0x7d010, 0x7d010, 0x16e900, 0x16e900, 0x16e900, 0x18ae20,
            CMotionModel_Draw.address};
        if (!w.csoundStarted)
        {
            w.csoundFirstWord = 0;
            w.csoundStarted = 1;
        }
        printf("EzMIDI initialize...\n", r, r2, r3, r4);
        ezMidiInit();
        set_spu(r, r2, r3, r4);
        if (!w.csoundIopBuffer)
        {
            w.csoundIopBuffer = ezMidi(32784, 16384);
            sceSifInitIopHeap();
            printf("iopMSINBuffAddr %d\n", w.csoundIopBuffer);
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
            printf("sceMSIn_Init Error\n");
            return;
        }
        w.csoundClearedWord = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                midi_state->bankSCount = 0;
                midi_state->word3DC = 0;
                midi_state->fadeChBOn = 0;
                return;
            }
            int channel = i;
            if (kChannelsClear[channel])
            {
                *Pointer<uint32_t>(kChannelsClear[channel]) = 0;
                *Pointer<uint32_t>(kChannelsClear[channel] + 4) = 0;
                *Pointer<uint32_t>(kChannelsClear[channel] + 20) = 0;
            }
            *Pointer<uint32_t>(kChannelsBase[channel]) = 0;
            *Pointer<uint32_t>(kChannelsBase[channel] + 4) = kChannelsSize[channel];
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
        int portNo;
        for (int i = 0; i < 9; i++)
        {
            uint32_t address = kFadeListFlag[i];
            if (*Pointer<uint32_t>(address))
            {
                *Pointer<uint32_t>(address + 8) = (asFloat(*Pointer<uint32_t>(address + 8)) + asFloat(*Pointer<uint32_t>(address + 12))).bits;
                // Rising: at or past the target, there.
                if (asFloat(*Pointer<uint32_t>(address + 12)) > 0.0f)
                {
                    Float target = Float(int(*Pointer<uint32_t>(address + 4)));
                    if (asFloat(*Pointer<uint32_t>(address + 8)) > target)
                    {
                        *Pointer<uint32_t>(address + 8) = target.bits;
                        *Pointer<uint32_t>(address) = 0;
                    }
                }
                // Falling: below it, there.
                if (asFloat(*Pointer<uint32_t>(address + 12)) < 0.0f)
                {
                    Float target = Float(int(*Pointer<uint32_t>(address + 4)));
                    if (asFloat(*Pointer<uint32_t>(address + 8)) < target)
                    {
                        *Pointer<uint32_t>(address + 8) = target.bits;
                        *Pointer<uint32_t>(address) = 0;
                    }
                }
                int ambientVol = fptosi(asFloat(*Pointer<uint32_t>(address + 8)));
                if (!kFadeListChannel[i])
                    portNo = 0;
                else
                    portNo = kFadeListChannel[i];
                CSound_SetVol(self, portNo, ambientVol);
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            if (msinBf[i * 128 + 1] && ezTransToIOP(world().csoundIopBuffer + i * 512, msinBf + i * 128, 512))
                printf("EX MIDI SEND ERR!! SIZE= %d\n", msinBf[i * 128 + 1]);
            msinBf[i * 128 + 1] = 0;
        }
    }

    // int CSound::SE_Play(int, int, int): a sound effect played (its table entry's volume and pan).
    DC_FUNCTION(0x1457c0, "SE_Play__6CSoundFiii", int, CSound_SE_Play, (int self, int portNo, int entry, int pan))
    {
        return CSound_SE_Play4(self, portNo, se_inf_tbl->entries[entry].program, se_inf_tbl->entries[entry].note, 64, 127, se_inf_tbl->entries[entry].level, pan);
    }

    // int CSound::SQ_Play(int, int): a sequence played.
    DC_FUNCTION(0x145220, "SQ_Play__6CSoundFii", int, CSound_SQ_Play, (int self, int portNo, int bankACount))
    {
        int bankAIop = 0;
        int bankAIop2 = 0;
        switch (portNo)
        {
        case 0:
            if (bankACount >= midiState().bankACount)
                return printf(0x2998f0, bankACount, bankACount);
            bankAIop = midi_state->bankAIop[bankACount];
            bankAIop2 = midi_state->bankAEe[bankACount][3];
            break;
        case 1:
            if (bankACount >= midiState().bankECount)
                return printf(0x2998f0, bankACount, bankACount);
            bankAIop = midi_state->bankEIop[bankACount];
            bankAIop2 = midi_state->bankEEe[bankACount][3];
            break;
        case 2:
            if (bankACount >= midiState().bankICount)
                return printf(0x2998f0, bankACount, bankACount);
            bankAIop = midi_state->bankIIop[bankACount];
            bankAIop2 = midi_state->bankIEe[bankACount][3];
            break;
        }
        printf("MIDI start! port=%d \n", portNo, bankACount);
        ezMidi(portNo + 64, bankAIop);
        ezMidi(portNo + 176, bankAIop2);
        ezMidi(portNo + 48, 0);
        return ezMidi(portNo, 0);
    }

    // int CSound::LoadSoundFileFromPack(char *, unsigned int *): a sound file found in its pack and loaded.
    DC_FUNCTION(0x1440d0, "LoadSoundFileFromPack__6CSoundFPcPUi", int, CSound_LoadSoundFileFromPack, (int self, Pointer<char> fileName, Pointer<int> readBuffer))
    {
        Frame<0x50> frame;
        Pointer<LoadSoundFileFromPackFrame> loadSoundFileFromPackFrame(frame + 0x0);
        loadSoundFileFromPackFrame->separators = *Pointer<uint16_t>(0x2a1ea0);
        printf("SND_INF= %s \n", fileName, readBuffer);
        int token = strtok(GetPackFile2(readBuffer, fileName, AddressOf(loadSoundFileFromPackFrame, size)), AddressOf(loadSoundFileFromPackFrame, separators));
        while (turn(token))
        {
            strncpy(wk_name, 0x2997c0, 9);
            strncpy(wk_name2, 0x2997c0, 9);
            strncpy(wk_name, token, 9);
            if (!strncmp(wk_name + 6, ".sq", 3))
            {
                if (!strncmp(wk_name + 5, "a", 1))
                {
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    CSound_LoadSeq_A(self, packFile, loadSoundFileFromPackFrame->size);
                    int count;
                    for (count = 0; turn(count < sqInfTbl().count); count++)
                    {
                        if (!strncmp(wk_name, AddressOf(sq_inf_tbl, entries[count]), 9))
                            break;
                    }
                    if (count < sqInfTbl().count)
                    {
                        midi_state->bankAEe[midiState().bankACount] = AddressOf(sq_inf_tbl, entries[count].name[0]).as<int>();
                        midiState().bankACount++;
                    }
                    else
                        printf(0x299800, wk_name);
                }
                if (!strncmp(wk_name + 5, "e", 1))
                {
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    CSound_LoadSeq_E(self, packFile, loadSoundFileFromPackFrame->size);
                    int count;
                    for (count = 0; turn(count < sqInfTbl().count); count++)
                    {
                        if (!strncmp(wk_name, AddressOf(sq_inf_tbl, entries[count]), 9))
                            break;
                    }
                    if (count < sqInfTbl().count)
                    {
                        midi_state->bankEEe[midiState().bankECount] = AddressOf(sq_inf_tbl, entries[count].name[0]).as<int>();
                        midiState().bankECount++;
                    }
                    else
                        printf(0x299800, wk_name);
                }
                if (!strncmp(wk_name + 5, "i", 1))
                {
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    CSound_LoadSeq_I(self, packFile, loadSoundFileFromPackFrame->size);
                    int count;
                    for (count = 0; turn(count < sqInfTbl().count); count++)
                    {
                        if (!strncmp(wk_name, AddressOf(sq_inf_tbl, entries[count]), 9))
                            break;
                    }
                    if (count < sqInfTbl().count)
                    {
                        midi_state->bankIEe[midiState().bankICount] = AddressOf(sq_inf_tbl, entries[count].name[0]).as<int>();
                        midiState().bankICount++;
                    }
                    else
                        printf(0x299800, wk_name);
                }
            }
            if (!strncmp(wk_name + 6, ".hd", 3))
            {
                if (!strncmp(wk_name + 5, "a", 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_A(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, "c", 1))
                {
                    strcpy(wk_name2, wk_name);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_C(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, "e", 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_E(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, "i", 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_I(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, "g", 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_G(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, "m", 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_M(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, "q", 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
                if (!strncmp(wk_name + 5, "s", 1))
                {
                    strncpy(wk_name2, wk_name, 9);
                    strcpy(wk_name2 + 7, "bd");
                    int packFile = GetPackFile2(readBuffer, wk_name, AddressOf(loadSoundFileFromPackFrame, size));
                    int packFile2 = GetPackFile2(readBuffer, wk_name2, AddressOf(loadSoundFileFromPackFrame, bodySize));
                    CSound_LoadHdBd_S(self, packFile, loadSoundFileFromPackFrame->size, packFile2, loadSoundFileFromPackFrame->bodySize);
                }
            }
            token = strtok(0, AddressOf(loadSoundFileFromPackFrame, separators));
        }
        return 0;
    }

    // int CSound::GetSeNo(int, int): a sound effect's number in the loaded table (its set and its index).
    DC_FUNCTION(0x143b70, "GetSeNo__6CSoundFii", int, CSound_GetSeNo, (int self, int program, int note))
    {
        int entry = 0;
        int count;
        for (;;)
        {
            count = seInfTbl().count;
            if (entry >= count)
                break;
            loopTurned();
            if (program == se_inf_tbl->entries[entry].program && note == se_inf_tbl->entries[entry].note)
                break;
            entry++;
        }
        if (entry < count)
            return entry;
        return -1;
    }

    // int CSound::LoadSeInf(char *, unsigned int *): the sound effects' table read from its file.
    DC_FUNCTION(0x144bc0, "LoadSeInf__6CSoundFPcPUi", void, CSound_LoadSeInf, (int self, Pointer<char> file, int readBuffer))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<FileSize> fileSize(frame + 0x28);
        Pointer<uint8_t> bytes(frame + 0x2c);
        LoadFile(file, readBuffer, fileSize);
        *Pointer<uint8_t>(readBuffer + fileSize->size) = 0;
        copyBytes(values, 0x2a1eb0 /* 32, 59, 44, 9, 10, 13, 0 */, 7);
        seInfTbl().count = 0;
        strtok(readBuffer, 0x299888);
        int token = strtok(0, values);
        while (turn(token))
        {
            strncpy(bytes, token, 4);
            int program = atoi(bytes);
            se_inf_tbl->entries[int(seInfTbl().count)].program = program;
            strncpy(bytes, strtok(0, values), 4);
            int note = atoi(bytes);
            se_inf_tbl->entries[int(seInfTbl().count)].note = note;
            strncpy(bytes, strtok(0, values), 4);
            int level = atoi(bytes);
            se_inf_tbl->entries[int(seInfTbl().count)].level = level;
            token = strtok(0, values);
            seInfTbl().count++;
        }
    }

    // int CSound::LoadSqInf(char *, unsigned int *): the sequences' table read from its file.
    DC_FUNCTION(0x144a90, "LoadSqInf__6CSoundFPcPUi", void, CSound_LoadSqInf, (int self, Pointer<char> file, int readBuffer))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> values(frame + 0x20);
        Pointer<FileSize> fileSize(frame + 0x28);
        Pointer<uint8_t> bytes(frame + 0x2c);
        LoadFile(file, readBuffer, fileSize);
        *Pointer<uint8_t>(readBuffer + fileSize->size) = 0;
        copyBytes(values, 0x2a1ea8 /* 32, 59, 44, 9, 10, 13, 0 */, 7);
        strtok(readBuffer, 0x299888);
        int token = strtok(0, values);
        while (turn(token))
        {
            strncpy(AddressOf(sq_inf_tbl, entries[sqInfTbl().count]), token, 9);
            strcpy(bytes, strtok(0, values));
            int number = atoi(bytes);
            sq_inf_tbl->entries[sqInfTbl().count].number = number;
            sqInfTbl().count++;
            token = strtok(0, values);
        }
    }

    // CSound::StopVoice(int): it calls sceSdRemote, printf.
    DC_FUNCTION(0x143bf0, "StopVoice__6CSoundFi", int, CSound_StopVoice, (int self, int core))
    {
        sceSdRemote(1, 32816, core | 5632, 0xffffff);
        return printf("voice completed Core=%d\n", core);
    }

    // CSound::SetReverb(int, int, int): it calls sceSdRemote.
    DC_FUNCTION(0x143c50, "SetReverb__6CSoundFiii", int, CSound_SetReverb, (int self, int core, int reverbMode, int reverbDepth))
    {
        Frame<0x60> frame;
        Pointer<SetReverbFrame> setReverbFrame(frame + 0x0);
        sceSdRemote(1, 32880, 10, 128);
        sceSdRemote(1, 32848, core | 7424, 0x1fffff - (core << 17));
        setReverbFrame->attr.depthL = 0;
        setReverbFrame->attr.depthR = 0;
        setReverbFrame->attr.mode = reverbMode | 256;
        sceSdRemote(1, 33072, core, frame + 0x40);
        sceSdRemote(1, 32880, core | 2, 1);
        int depth = (reverbDepth << 8) & 65535;
        sceSdRemote(1, 32784, core | 2944, depth);
        sceSdRemote(1, 32784, core | 3200, depth);
        sceSdRemote(1, 32784, core | 2432, 16383);
        return sceSdRemote(1, 32784, core | 2688, 16383);
    }

    // set_spu(int, int, int, int): it calls sceSdRemoteInit, sceSdRemote.
    DC_FUNCTION(0x143d70, "set_spu__Fiiii", int, set_spu, (int r4, int r5, int r6, int r7))
    {
        Frame<0x60> frame;
        Pointer<SetSpuFrame> setSpuFrame(frame + 0x0);
        Pointer<ArgSpills> argSpills(frame + 0x50);
        argSpills->r4 = r4;
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        argSpills->r6 = Pointer<FMatrix>(r6);
        argSpills->r7 = r7;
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
            int depth = (*Pointer<uint32_t>(i * 4 + setSpuFrame.address + 88) << 8) & 65535;
            sceSdRemote(1, 32784, i | 2944, depth);
            sceSdRemote(1, 32784, i | 3200, depth);
            sceSdRemote(1, 32784, i | 2432, 16383);
            sceSdRemote2 = sceSdRemote(1, 32784, i | 2688, 16383);
        }
        return sceSdRemote2;
    }

    // TransHdBd(int, int, int, int): it calls printf, sceSifInitIopHeap, sceSifAllocIopHeap, ezTransToIOP, FlushCache,
    // ezMidi, sceSifFreeIopHeap.
    DC_FUNCTION(0x143ee0, "TransHdBd__Fiiii", void, TransHdBd, (int packFile, int size, int packFile2, int headSize))
    {
        if (!headSize)
        {
            printf("BD LOAD Err!!!!!!!!!!!!!!!!!!!!!\n", size, packFile2, headSize);
            gBank().headSize = 0;
            gBank().bodyAddr = 0;
            return;
        }
        if (!size)
        {
            printf("HD LOAD Err!!!!!!!!!!!!!!!!!!!!!\n", size, packFile2, headSize);
            gBank().headSize = 0;
            gBank().bodyAddr = 0;
            return;
        }
        sceSifInitIopHeap();
        int iopBlock = sceSifAllocIopHeap(headSize + 16);
        if (!iopBlock)
        {
            printf("AllocIopHeap Err\n");
            return;
        }
        if (ezTransToIOP(iopBlock, packFile2, headSize))
            printf("ezTransToIOP Err\n");
        gBank().headAddr = iopBlock;
        gBank().headSize = headSize;
        FlushCache();
        ezMidi(36976, g_gBank.address);
        sceSifInitIopHeap();
        sceSifFreeIopHeap(iopBlock);
        sceSifInitIopHeap();
        iopBlock = sceSifAllocIopHeap(size + 16);
        if (!iopBlock)
        {
            printf("AllocIopHeap Err\n");
            return;
        }
        printf("AllocIopHeap %d \n", iopBlock);
        if (ezTransToIOP(iopBlock, packFile, size))
            printf("ezTransToIOP Err\n");
        gBank().bodyAddr = iopBlock;
    }

    // CSound::SQ_Play(int, int, int): it calls printf, ezMidi.
    DC_FUNCTION(0x1453f0, "SQ_Play__6CSoundFiii", void, CSound_SQ_Play2, (int self, int portNo, int bankACount, int bankAIop))
    {
        int bankAIop2 = 0;
        switch (portNo)
        {
        case 0:
            if (bankACount >= midiState().bankACount)
            {
                printf(0x2998f0, bankACount, bankACount, bankAIop);
                return;
            }
            bankAIop2 = midi_state->bankAIop[bankACount];
            break;
        case 1:
            if (bankACount >= midiState().bankECount)
            {
                printf(0x2998f0, bankACount, bankACount, bankAIop);
                return;
            }
            bankAIop2 = midi_state->bankEIop[bankACount];
            break;
        case 2:
            if (bankACount >= midiState().bankICount)
            {
                printf(0x2998f0, bankACount, bankACount, bankAIop);
                return;
            }
            bankAIop2 = midi_state->bankIIop[bankACount];
            break;
        }
        ezMidi(portNo + 32, 0);
        printf("MIDI start! port=%d \n", portNo);
        ezMidi(portNo + 64, bankAIop2);
        ezMidi(portNo + 176, bankAIop);
        ezMidi(portNo + 48, 0);
        ezMidi(portNo, 0);
    }

    // CSound::SQ_RePlay(int): it calls printf, ezMidi.
    DC_FUNCTION(0x1455a0, "SQ_RePlay__6CSoundFi", void, CSound_SQ_RePlay, (int self, int portNo))
    {
        printf("MIDI restart! port=%d \n", portNo);
        ezMidi(portNo, 0);
    }

    // CSound::SE_Play(int, int, int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x1455f0, "SE_Play__6CSoundFiiiiiii", int, CSound_SE_Play4, (int self, int portNo, int program, int note, int pan, int pan3, int volume, int pan2))
    {
        Frame<0xb0> frame;
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0xa8);
        int slot = portNo - 10;
        int midiPort = 0;
        if (uint32_t(slot) < 6)
        {
            jumpTable();
            switch (slot)
            {
            case 0:
                midiPort = 0;
                break;
            case 1:
                midiPort = 1;
                break;
            case 2:
                midiPort = 2;
                break;
            case 3:
                midiPort = 3;
                break;
            case 4:
                midiPort = 4;
                break;
            default:
                midiPort = 5;
                break;
            }
        }
        sceMSIn_PutMsg(msinCtx, midiPort, ((program & 127) << 8) | 192);
        hsSynthMessage->status = 249;
        hsSynthMessage->data[0] = 0;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = volume;
        hsSynthMessage->data[3] = 0;
        sceMSIn_PutHsMsg(msinCtx, midiPort, hsSynthMessage);
        hsSynthMessage->data[0] = 2;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = 0;
        hsSynthMessage->data[3] = 64;
        hsSynthMessage->status = 249;
        hsSynthMessage->data[0] = 1;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = pan;
        hsSynthMessage->data[3] = 0;
        sceMSIn_PutHsMsg(msinCtx, midiPort, hsSynthMessage);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 16;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = note;
        hsSynthMessage->data[3] = pan2;
        hsSynthMessage->data[4] = pan3;
        hsSynthMessage->data[5] = 0;
        return sceMSIn_PutHsMsg(msinCtx, midiPort, hsSynthMessage);
    }

    // CSound::SE_Play(int, int, int, int, int): it calls CSound::SE_Play.
    DC_FUNCTION(0x145820, "SE_Play__6CSoundFiiiii", int, CSound_SE_Play3, (int self, int portNo, int program, int note, int volume, int pan))
    {
        return CSound_SE_Play4(self, portNo, program, note, 64, 127, volume, pan);
    }

    // CSound::SE_Play(int, int, int, int): it calls CSound::SE_Play.
    DC_FUNCTION(0x145850, "SE_Play__6CSoundFiiii", void, CSound_SE_Play2, (int self, int portNo, int program, int note, int pan))
    {
        CSound_SE_Play4(self, portNo, program, note, 64, 127, 127, pan);
    }

    // CSound::SE_SetVol(int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145880, "SE_SetVol__6CSoundFiiiii", void, CSound_SE_SetVol, (int self, int portNo, int program, int note, int seNo, int volume))
    {
        Frame<0x60> frame;
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0x58);
        int slot = portNo - 10;
        int midiPort = 0;
        if (uint32_t(slot) < 6)
        {
            jumpTable();
            switch (slot)
            {
            case 0:
                midiPort = 0;
                break;
            case 1:
                midiPort = 1;
                break;
            case 2:
                midiPort = 2;
                break;
            case 3:
                midiPort = 3;
                break;
            case 4:
                midiPort = 4;
                break;
            default:
                midiPort = 5;
                break;
            }
        }
        sceMSIn_PutMsg(msinCtx, midiPort, ((program & 127) << 8) | 192);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 0;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = note;
        hsSynthMessage->data[3] = volume;
        hsSynthMessage->data[4] = seNo;
        hsSynthMessage->data[5] = 0;
        sceMSIn_PutHsMsg(msinCtx, midiPort, hsSynthMessage);
    }

    // CSound::SE_SetPan(int, int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145990, "SE_SetPan__6CSoundFiiiii", int, CSound_SE_SetPan2, (int self, int portNo, int program, int note, int sndGetPanf, int pan))
    {
        Frame<0x60> frame;
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0x58);
        int slot = portNo - 10;
        int midiPort = 0;
        if (uint32_t(slot) < 6)
        {
            jumpTable();
            switch (slot)
            {
            case 0:
                midiPort = 0;
                break;
            case 1:
                midiPort = 1;
                break;
            case 2:
                midiPort = 2;
                break;
            case 3:
                midiPort = 3;
                break;
            case 4:
                midiPort = 4;
                break;
            default:
                midiPort = 5;
                break;
            }
        }
        sceMSIn_PutMsg(msinCtx, midiPort, ((program & 127) << 8) | 192);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 1;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = note;
        hsSynthMessage->data[3] = pan;
        hsSynthMessage->data[4] = sndGetPanf;
        hsSynthMessage->data[5] = 0;
        return sceMSIn_PutHsMsg(msinCtx, midiPort, hsSynthMessage);
    }

    // CSound::SE_SetPan(int, int, int, int): it calls CSound::SE_SetPan.
    DC_FUNCTION(0x145aa0, "SE_SetPan__6CSoundFiiii", void, CSound_SE_SetPan, (int self, int portNo, int entry, int sndGetPanf, int pan))
    {
        CSound_SE_SetPan2(self, portNo, se_inf_tbl->entries[entry].program, se_inf_tbl->entries[entry].note, sndGetPanf, pan);
    }

    // CSound::SE_Stop(int, int, int, int): it calls sceMSIn_PutMsg, sceMSIn_PutHsMsg.
    DC_FUNCTION(0x145af0, "SE_Stop__6CSoundFiiii", int, CSound_SE_Stop, (int self, int portNo, int seArg, int sePlay, int pan))
    {
        Frame<0x50> frame;
        Pointer<HsSynthMessage> hsSynthMessage(frame + 0x48);
        int slot = portNo - 10;
        int midiPort = 0;
        if (uint32_t(slot) < 6)
        {
            jumpTable();
            switch (slot)
            {
            case 0:
                midiPort = 0;
                break;
            case 1:
                midiPort = 1;
                break;
            case 2:
                midiPort = 2;
                break;
            case 3:
                midiPort = 3;
                break;
            case 4:
                midiPort = 4;
                break;
            default:
                midiPort = 5;
                break;
            }
        }
        sceMSIn_PutMsg(msinCtx, midiPort, ((seArg & 127) << 8) | 192);
        hsSynthMessage->status = 253;
        hsSynthMessage->data[0] = 16;
        hsSynthMessage->data[1] = 0;
        hsSynthMessage->data[2] = sePlay;
        hsSynthMessage->data[3] = pan;
        hsSynthMessage->data[4] = 0;
        hsSynthMessage->data[5] = 0;
        return sceMSIn_PutHsMsg(msinCtx, midiPort, hsSynthMessage);
    }

    // CSound::Fade(int, float, int): it calls ezMidi.
    DC_FUNCTION(0x145bf0, "Fade__6CSoundFifi", void, CSound_Fade, (int self, int portNo, Float fadeCh0Step, int fadeCh0Target))
    {
        switch (portNo)
        {
        case 1:
            midiState().fadeCh1On = 1;
            midiState().fadeCh1Target = fadeCh0Target;
            midiState().fadeCh1Step = fadeCh0Step;
            midiState().fadeCh1Volume = Float(ezMidi(portNo + 32992, 0));
            return;
        case 2:
            midiState().fadeCh2On = 1;
            midiState().fadeCh2Target = fadeCh0Target;
            midiState().fadeCh2Step = fadeCh0Step;
            midiState().fadeCh2Volume = Float(ezMidi(portNo + 32992, 0));
            return;
        case 10:
            midiState().fadeChAOn = 1;
            midiState().fadeChATarget = fadeCh0Target;
            midiState().fadeChAStep = fadeCh0Step;
            midiState().fadeChAVolume = Float(ezMidi(portNo + 32992, 0));
            return;
        case 11:
            midiState().fadeChBOn = 1;
            midiState().fadeChBTarget = fadeCh0Target;
            midiState().fadeChBStep = fadeCh0Step;
            midiState().fadeChBVolume = Float(ezMidi(portNo + 32992, 0));
            return;
        case 12:
            midiState().fadeChCOn = 1;
            midiState().fadeChCTarget = fadeCh0Target;
            midiState().fadeChCStep = fadeCh0Step;
            midiState().fadeChCVolume = Float(ezMidi(portNo + 32992, 0));
            return;
        case 13:
            midiState().fadeChDOn = 1;
            midiState().fadeChDTarget = fadeCh0Target;
            midiState().fadeChDStep = fadeCh0Step;
            midiState().fadeChDVolume = Float(ezMidi(portNo + 32992, 0));
            return;
        case 14:
            midiState().fadeChEOn = 1;
            midiState().fadeChETarget = fadeCh0Target;
            midiState().fadeChEStep = fadeCh0Step;
            midiState().fadeChEVolume = Float(ezMidi(portNo + 32992, 0));
            return;
        case 15:
            midiState().fadeChFOn = 1;
            midiState().fadeChFTarget = fadeCh0Target;
            midiState().fadeChFStep = fadeCh0Step;
            midiState().fadeChFVolume = Float(ezMidi(portNo + 32992, 0));
            return;
        }
        if (portNo)
            return;
        midiState().fadeCh0On = 1;
        midiState().fadeCh0Target = fadeCh0Target;
        midiState().fadeCh0Step = fadeCh0Step;
        midiState().fadeCh0Volume = Float(ezMidi(portNo + 32992, 0));
    }

    // CSound::Stop(int): it calls ezMidi, printf.
    DC_FUNCTION(0x146910, "Stop__6CSoundFi", void, CSound_Stop, (int self, int portNo))
    {
        ezMidi(portNo + 32, 0);
        printf("MIDI stop! %d\n", portNo);
    }

    // CSound::SetVol(int, int): it calls ezMidi.
    DC_FUNCTION(0x146960, "SetVol__6CSoundFii", int, CSound_SetVol, (int self, int portNo, int bankAIop))
    {
        return ezMidi(portNo + 176, bankAIop);
    }

    // CSound::SetStereoMode(int): it calls ezMidi.
    DC_FUNCTION(0x146990, "SetStereoMode__6CSoundFi", void, CSound_SetStereoMode, (int self, int bankAIop))
    {
        ezMidi(192, bankAIop);
    }

    // CSound::LoadHdBd_A(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x1469c0, "LoadHdBd_A__6CSoundFiiii", void, CSound_LoadHdBd_A, (int self, int packFile, int size, int packFile2, int headSize))
    {
        if (midiState().bankAData)
        {
            if (ezMidi(32912, 0))
                ezMidi(32, 0);
            sceSifInitIopHeap();
            sceSifFreeIopHeap(midiState().bankAData);
            midiState().bankAData = 0;
            for (int bankACount = 0; turn(bankACount < midiState().bankACount); bankACount++)
            {
                if (midi_state->bankAIop[bankACount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankAIop[bankACount]);
                }
            }
            midiState().bankACount = 0;
        }
        gBank().fileOffset = midiState().bankAOffset;
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankAData = gBank().bodyAddr;
        ezMidi(36944, g_gBank.address);
        ezMidi(160, 12320);
        ezMidi(176, 0);
    }

    // CSound::LoadHdBd_C(int, int, int, int): it calls ezMidi, sceSifInitIopHeap, sceSifFreeIopHeap, TransHdBd.
    DC_FUNCTION(0x146b40, "LoadHdBd_C__6CSoundFiiii", void, CSound_LoadHdBd_C, (int self, int packFile, int size, int packFile2, int headSize))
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
            for (int bankCCount = 0; turn(bankCCount < midiState().bankCCount); bankCCount++)
            {
                if (midi_state->bankCIop[bankCCount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankCIop[bankCCount]);
                }
            }
            midiState().bankCCount = 0;
            for (int bankECount = 0; turn(bankECount < midiState().bankECount); bankECount++)
            {
                if (midi_state->bankEIop[bankECount])
                {
                    sceSifInitIopHeap();
                    sceSifFreeIopHeap(midi_state->bankEIop[bankECount]);
                }
            }
            midiState().bankECount = 0;
        }
        gBank().fileOffset = midiState().bankCOffset;
        TransHdBd(packFile, size, packFile2, headSize);
        midiState().bankCData = gBank().bodyAddr;
        midiState().bankEOffset = midiState().bankCOffset + gBank().headSize + 16;
        ezMidi(36959, g_gBank.address);
        ezMidi(175, 12400);
        ezMidi(191, 0);
    }
}
