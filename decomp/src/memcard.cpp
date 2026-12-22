// The memory card's steps (CMemoryCardAccess), one a frame: the type search (SearchMcType: sceMcGetInfo, its result,
// whether the card's format changed since the search began) and the save directory's creation (MakeDir). What they
// keep across frames (the format at the search's start; the directory's file being written, and its flag) left
// guest RAM for the native world (world.h: mc...); these routines are its only readers and writers.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int CMemoryCardAccess::SearchMcType(): the port's card info (this + 0x4D4 + port * 36: present, type, free,
    // formatted, changed, ..., the result at +0x20). Even steps clear it and ask sceMcGetInfo (the step + 1, or + 2
    // when it refuses); odd steps wait for it (sceMcSync(1)) and read it (a failure below -10: no card). From step 2
    // on with a formatted card present, or from step 16 on anyway, it answers 1 with +0xC set: 1 when the card was
    // unformatted at the start and is now formatted, -1 the other way, else 0. 0 while still searching.
    DC_FUNCTION(0x213df0, "SearchMcType__17CMemoryCardAccessFv", int, CMemoryCardAccess_SearchMcType, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x40> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x38);
        Pointer<McSyncResult> mcSyncResult(frame + 0x3c);
        World &w = world();
        int port = self->port;
        if (!self->step)
            w.mcWasFormatted = Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted;
        int step = self->step;
        int i = step & 1;
        if (step < 0 && i)
            i -= 2;
        if (i != 1)
        {
            if (!i)
            {
                memset(self.address + port * 36 + 1236, 0, 4);
                int sceMcGetInfo2 = sceMcGetInfo(self->port, 1, self.address + port * 36 + 1240, AddressOf(self, gap4D8[port * 36 + 20]), AddressOf(self, gap4D8[port * 36 + 4]));
                self->step += sceMcGetInfo2 ? 2 : 1;
            }
        }
        else if (sceMcSync(1, mcSyncCommand, mcSyncResult))
        {
            if (mcSyncCommand->command != 1)
                sceMcSync(1, 0, 0);
            else
            {
                Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->present = 1;
                Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->result = mcSyncResult->result;
                int result = mcSyncResult->result;
                if (result == -2)
                    Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted = 0;
                else if (result == -1)
                    Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted = 1;
                else if (result && result < -10)
                    Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->present = 0;
                self->step++;
                int step2 = self->step;
                if (step2 >= 2 && Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->present)
                {
                    int formatted = Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted;
                    if (formatted)
                    {
                        if (w.mcWasFormatted && formatted)
                            Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatChanged = 0;
                        if (!w.mcWasFormatted && Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted)
                            Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatChanged = 1;
                        return 1;
                    }
                }
                if (step2 >= 16)
                {
                    if (w.mcWasFormatted && Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted)
                        Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatChanged = 0;
                    if (!w.mcWasFormatted && !Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted)
                        Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatChanged = 0;
                    if (!w.mcWasFormatted && Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted)
                        Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatChanged = 1;
                    if (w.mcWasFormatted && !Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatted)
                        Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->formatChanged = -1;
                    return 1;
                }
            }
        }
        return 0;
    }

    // int CMemoryCardAccess::MakeDir(): the save directory made on the port's card, a step a call (this + 0xC4; a jump
    // table at 0x29E730, 22 steps): the directory changed to (this + 0x3C) or, when not there (sceMcSync's -4 at 11),
    // made (the name + 0x29E640's suffix); its icon file (0x202: create, write) opened, written (0x40 bytes of
    // 0x1DA0840, byte 0x11 set) and closed; the icon.sys (0x29E700) opened, written from this + 0xEC (0x3C4 bytes) and
    // flushed and closed; then the files listed at this + 0x4B0 (12 bytes each: name, data, size), each opened,
    // written and closed, the file index (world: mcDirFile) counting them up to 3. Each sync waits for its call
    // (sceMcSync(1), the command it answers checked): 0 while waiting or on to the next step, -1 on an error, 1 done.
    // s0 this; sp + 0xAC the command, sp + 0xA8 its result.
    DC_FUNCTION(0x214d20, "MakeDir__17CMemoryCardAccessFv", int, CMemoryCardAccess_MakeDir, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0xb0> frame;
        Pointer<uint8_t> bytes(frame + 0x20);
        Pointer<uint32_t> value(frame + 0xa8);
        Pointer<uint32_t> value2(frame + 0xac);
        World &w = world();
        *value = 0;
        if (!w.mcDirStarted)
        {
            w.mcDirFile = -1;
            w.mcDirStarted = 1;
        }
        int step = self->step;
        if (uint32_t(step) < 22)
        {
            jumpTable();
            switch (step)
            {
            case 0:
                if (!at_11e300(self->port, 1, int(AddressOf(self, gap01C[32]).address)))
                {
                    self->step++;
                    break;
                }
                return -1;
            case 1:
                // Not there (the chdir's -4): made; any other answer waits.
                if (!sceMcSync(1, value2, value) || *value2 != 11)
                    break;
                if (int(*value) >= 0)
                {
                    strcpy(bytes, AddressOf(self, gap01C[32]));
                    strcat(bytes, 0x29e640);
                    if (!sceMcChdir(self->port, 1, bytes.address, int(AddressOf(self, gap01C[96]).address)))
                    {
                        self->step++;
                        break;
                    }
                }
                return -1;
            case 2:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 12)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                    *value2 = sceMcOpen(self->port, 1, AddressOf(self, gap01C[32]), 514);
                    if (!*value2)
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            case 3:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 2)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                    self->fd = *value;
                    self->doneBytes = 0;
                    self->totalBytes = 64;
                    memset(mcdmybuf, 0, 64);
                    mcdmybuf[17] = 1;
                    if (!sceMcWrite(self->fd, mcdmybuf.address, self->totalBytes))
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            case 4:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 6)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                    self->doneBytes += *value;
                    printf(0x29e6f0 /* "read size = %d\n" */, self->totalBytes);
                    if (self->doneBytes < self->totalBytes)
                        break;
                    if (!sceMcClose(self->fd))
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            case 5:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 3)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                    if (!sceMcOpen(self->port, 1, 0x29e700 /* "icon.sys" */, 514))
                    {
                        w.mcDirFile = -1;
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            case 6:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 2)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    printf(0x29e710 /* "open error = %d\n" */, *value);
                    return -1;
                default:
                    self->fd = *value;
                    self->doneBytes = 0;
                    self->totalBytes = 964;
                    if (!sceMcWrite(self->fd, int(AddressOf(self, gap0EC[0]).address), self->totalBytes))
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            case 7:
            case 11:
            case 15:
            case 19:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 6)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                    self->doneBytes += *value;
                    if (self->doneBytes < self->totalBytes)
                        break;
                    if (!sceMcFlush(self->fd))
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            case 8:
            case 12:
            case 16:
            case 20:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 10)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                    *value2 = sceMcClose(self->fd);
                    if (!*value2)
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            case 10:
            case 14:
            case 18:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 2)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                    self->fd = *value;
                    self->doneBytes = 0;
                    self->totalBytes = self->files[w.mcDirFile].size;
                    *value2 = sceMcWrite(self->fd, self->files[w.mcDirFile].data, self->totalBytes);
                    if (!*value2)
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                break;
            }
            default:
            {
                int n;
                if (!sceMcSync(1, value2, value))
                    n = 0;
                else if (*value2 != 3)
                    n = 1;
                else
                    n = int(*value) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    break;
                case 1:
                    return -1;
                default:
                {
                    // The next file, or done after the third.
                    w.mcDirFile++;
                    int mcDirFile = w.mcDirFile;
                    if (mcDirFile >= 3)
                        return 1;
                    *value2 = sceMcOpen(self->port, 1, self->files[mcDirFile].name, 515);
                    if (!*value2)
                    {
                        self->step++;
                        break;
                    }
                    return -1;
                }
                }
                break;
            }
            }
        }
        return 0;
    }

    // void CMemoryCardAccess::Initialize(): the memory card access set up.
    DC_FUNCTION(0x2135d0, "Initialize__17CMemoryCardAccessFv", void, CMemoryCardAccess_Initialize, (Pointer<CMemoryCardAccess> self))
    {
        int menuLangFlag = GetMenuLangFlag();
        if (menuLangFlag != 1 && !menuLangFlag)
            strcpy(AddressOf(self, gap01C[32]), 0x29e4d0 /* "BISCPS-15004dkcloud" */);
        else
            strcpy(AddressOf(self, gap01C[32]), 0x29e4f0 /* "BASCUS-97111dkcloud" */);
        strcpy(AddressOf(self, gap01C[64]), 0x29e508 /* "darkcloud" */);
        for (int i = 0; turn(i < 64); i++)
            self->gap01C[i + 96] = 0;
        self->port = 0;
        self->fileNo = 0;
        self->fd = -1;
        memset(AddressOf(self, errorKind), 0, 20);
        CMemoryCardAccess_SetVersion(self, 0x29e520 /* "darkcloudVer1.9" */);
        self->funcNo = 1;
        self->wordE0 = 61;
        self->step = 0;
        self->saveImage = nullptr;
        self->readBuffer = nullptr;
        self->infoBuffer = nullptr;
        self->wordCC = SaveFileInfo.address;
        self->doneBytes = 0;
        self->totalBytes = 0;
        memset(AddressOf(self, cardInfo0), 0, 72);
        memset(self.address + 1308, 0, 672);
        memset(AddressOf(self, files[0]), 0, 36);
        self->cardInfo0 = 1;
        self->cardInfo1 = 1;
        printf(0x29e530 /* "SaveData size = %d\n" */, 0x131c0);
    }

    // void CMemoryCardAccess::SetFuncNo(int): the next card operation set.
    DC_FUNCTION(0x213b90, "SetFuncNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_SetFuncNo, (Pointer<CMemoryCardAccess> self, int funcNo))
    {
        self->funcNo = funcNo;
        self->step = 0;
        if (funcNo == 1)
            self->wordE0 = 61;
        return sceMcSync(1, 0, 0);
    }

    // int CMemoryCardAccess::Step(): the card operation's frame.
    DC_FUNCTION(0x213bf0, "Step__17CMemoryCardAccessFv", int, CMemoryCardAccess_Step, (Pointer<CMemoryCardAccess> self))
    {
        int mcType = 0;
        int funcNo = self->funcNo;
        if (uint32_t(funcNo) < 16)
        {
            jumpTable();
            switch (funcNo)
            {
            case 0:
                mcType = CMemoryCardAccess_SearchMcType(self);
                break;
            case 1:
            case 8:
            case 11:
                break;
            case 2:
                mcType = CMemoryCardAccess_GetDir(self);
                break;
            case 3:
                mcType = CMemoryCardAccess_MakeDir(self);
                break;
            case 4:
                mcType = CMemoryCardAccess_GetAllSaveFileInfo(self);
                break;
            case 5:
                mcType = CMemoryCardAccess_SaveToMc(self, self->fileNo);
                break;
            case 6:
                mcType = CMemoryCardAccess_LoadFromMc(self, self->fileNo);
                break;
            case 7:
            {
                int fileNo;
                if (!self->errorKind)
                    fileNo = self->fileNo;
                else
                    fileNo = self->errorFileNo;
                mcType = CMemoryCardAccess_DeleteFile(self, fileNo);
                break;
            }
            case 9:
                mcType = CMemoryCardAccess_FormatForMc(self);
                break;
            case 10:
                mcType = CMemoryCardAccess_McUnFormatForDebug(self);
                break;
            case 12:
                mcType = CMemoryCardAccess_Write(self);
                break;
            case 13:
                mcType = CMemoryCardAccess_LoadSysConfig(self);
                break;
            case 14:
                mcType = CMemoryCardAccess_SaveSysConfig(self);
                break;
            default:
                mcType = CMemoryCardAccess_Convert(self);
                break;
            }
        }
        if (mcType != 1)
        {
            CMemoryCardAccess_McError(self, mcType);
            return mcType;
        }
        self->step = 0;
        CMemoryCardAccess_SetFuncNo(self, 1);
        return mcType;
    }

    // int CMemoryCardAccess::GetDir(): the card's directory read.
    DC_FUNCTION(0x214090, "GetDir__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetDir, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x180> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        Pointer<uint8_t> bytes2(frame + 0x70);
        Pointer<uint8_t> bytes3(frame + 0xb0);
        Pointer<uint8_t> bytes4(frame + 0x130);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x178);
        Pointer<McSyncResult> mcSyncResult(frame + 0x17c);
        int port = self->port;
        switch (self->step)
        {
        case 0:
            strcpy(bytes, AddressOf(self, gap01C[32]));
            strcpy(bytes2, 0x29e640);
            strcat(bytes2, AddressOf(self, gap01C[32]));
            InitSaveFileInfoTbl();
            Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->gameDirFound = 0;
            self->step++;
            break;
        case 1:
            strcpy(bytes3, 0x29e640);
            strcat(bytes3, AddressOf(self, gap01C[32]));
            if (sceMcChdir(self->port, 1, bytes3.address, int(AddressOf(self, gap01C[96]).address)))
                return -1;
            self->step++;
            break;
        case 2:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                if (mcSyncCommand->command != 12)
                    return -1;
                int result = mcSyncResult->result;
                if (result < 0)
                {
                    if (result == -4 || result == -2)
                        return 1;
                    if (result < -9)
                        return -1;
                }
                Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->gameDirFound = 1;
                mcSyncResult->result = 0;
                strcpy(bytes4, AddressOf(self, gap01C[64]));
                strcat(bytes4, 0x29e648);
                if (sceMcGetDir(self->port, 1, bytes4, 0, 15, SaveFileInfo))
                    return -1;
                self->step++;
            }
            break;
        case 3:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 13 || (command == 13 && mcSyncResult->result < 0))
                    return -1;
                Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->dirEntries = mcSyncResult->result;
                return 1;
            }
            break;
        }
        return 0;
    }

    // int McCheckMCPs2(MC_CARD_INFO *): whether the card is a PS2 card.
    DC_FUNCTION(0x216d50, "McCheckMCPs2__FP12MC_CARD_INFO", int, McCheckMCPs2, (Pointer<McCardInfo> mcCardInfo))
    {
        if (mcCardInfo.as<MemoryCardInfo>()->present && mcCardInfo.as<MemoryCardInfo>()->cardType == 2)
            return 1;
        return 0;
    }

    // CMemoryCardAccess::MakeMcIconSysInfo(): it calls memset, strcpy, memcpy.
    DC_FUNCTION(0x213a00, "MakeMcIconSysInfo__17CMemoryCardAccessFv", int, CMemoryCardAccess_MakeMcIconSysInfo, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0xd0> frame;
        Pointer<uint8_t> bytes(frame + 0x20);
        Pointer<uint8_t> bytes2(frame + 0x60);
        Pointer<uint8_t> bytes3(frame + 0x90);
        Pointer<uint32_t> values(frame + 0xc0);
        copyBlock(bytes, 0x293d50, 64, 16);
        copyBlock(bytes2, 0x293d90, 48, 16);
        copyBlock(bytes3, 0x293dc0, 48, 16);
        copyBytes(values, 0x293df0, 16);
        memset(AddressOf(self, gap0EC[0]), 0, 964);
        strcpy(AddressOf(self, gap0EC[0]), 0x29e5d8 /* "PS2D" */);
        strcpy(AddressOf(self, gap0FC[176]), 0x29e5e0);
        self->iconOffsLF = 20;
        self->iconTransRate = 96;
        memcpy(AddressOf(self, gap0FC[0]), bytes, 16);
        memcpy(AddressOf(self, gap0FC[64]), bytes2, 16);
        memcpy(AddressOf(self, gap0FC[112]), bytes3, 16);
        memcpy(AddressOf(self, gap0FC[160]), values, 16);
        strcpy(AddressOf(self, gap0FC[244]), self->files[0].name);
        strcpy(AddressOf(self, gap0FC[308]), self->files[1].name);
        return strcpy(AddressOf(self, gap0FC[372]), self->files[2].name);
    }

    // CMemoryCardAccess::GetFuncNo(): a leaf (no calls).
    DC_FUNCTION(0x213be0, "GetFuncNo__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetFuncNo, (Pointer<CMemoryCardAccess> self))
    {
        return self->funcNo;
    }

    // CMemoryCardAccess::SetVersion(char *): it calls strcpy.
    DC_FUNCTION(0x213db0, "SetVersion__17CMemoryCardAccessFPc", void, CMemoryCardAccess_SetVersion, (Pointer<CMemoryCardAccess> self, Pointer<char> a1))
    {
        strcpy(AddressOf(self, gap01C[0]), a1);
    }

    // CMemoryCardAccess::GetVersion(): a leaf (no calls).
    DC_FUNCTION(0x213de0, "GetVersion__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetVersion, (Pointer<CMemoryCardAccess> self))
    {
        return int(AddressOf(self, gap01C[0]).address);
    }

    // CMemoryCardAccess::Write(): it calls sceMcChdir, sceMcSync, sceMcOpen, sceMcWrite, sceMcFlush, sceMcClose.
    DC_FUNCTION(0x2148e0, "Write__17CMemoryCardAccessFv", int, CMemoryCardAccess_Write, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x1c0> frame;
        Pointer<uint8_t> bytes(frame + 0x20);
        Pointer<McSyncResult> mcSyncResult(frame + 0x1b8);
        Pointer<uint8_t> bytes2(frame + 0x1bc);
        mcSyncResult->result = 0;
        sceMcChdir(self->port, 1, 0x29e640, 0);
        sceMcSync(0, bytes2, mcSyncResult);
        sceMcOpen(self->port, 1, 0x29e660 /* "test" */, 514);
        sceMcSync(0, bytes2, mcSyncResult);
        self->fd = mcSyncResult->result;
        sceMcWrite(self->fd, bytes.address, (GlobalDataBuffer + (GlobalDataBuffer + 0x219700).address).address);
        sceMcSync(0, bytes2, mcSyncResult);
        sceMcFlush(self->fd);
        sceMcSync(0, bytes2, mcSyncResult);
        sceMcClose(self->fd);
        sceMcSync(0, bytes2, mcSyncResult);
        return 1;
    }

    // CMemoryCardAccess::Convert(): it calls sceMcChdir, sceMcSync, printf, CMemoryCardAccess::MakeDir, strcpy, strcat,
    // sprintf, sceMcOpen and others.
    DC_FUNCTION(0x2149e0, "Convert__17CMemoryCardAccessFv", int, CMemoryCardAccess_Convert, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x19150> frame;
        Pointer<McSyncResult> mcSyncResult(frame + 0x48);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x4c);
        Pointer<uint8_t> bytes(frame + 0x50);
        Pointer<uint8_t> bytes2(frame + 0xd0);
        Pointer<uint8_t> bytes3(frame + 0x150);
        sceMcChdir(self->port, 1, 0x29e640, 0x29e668);
        sceMcSync(0, mcSyncCommand, mcSyncResult);
        printf(0x29e670 /* "move to dir\n" */);
        do
        {
        } while (turn(!CMemoryCardAccess_MakeDir(self)));
        printf(0x29e680 /* "create new dir\n" */);
        for (int i = 0; turn(i < 12); i++)
        {
            strcpy(bytes, 0x29e690 /* "BASCUS-97112dkcloud/" */);
            strcat(bytes, AddressOf(self, gap01C[64]));
            strcat(bytes, 0x29e6a8 /* "%d" */);
            sprintf(bytes, bytes, i);
            strcpy(bytes2, 0x29e6b0 /* "BASCUS-97111dkcloud/" */);
            strcat(bytes2, AddressOf(self, gap01C[64]));
            strcat(bytes2, 0x29e6a8 /* "%d" */);
            sprintf(bytes2, bytes2, i);
            if (!sceMcOpen(self->port, 1, bytes, 1))
            {
                sceMcSync(0, mcSyncCommand, mcSyncResult);
                int command = mcSyncCommand->command;
                if (command == 2 && (command != 2 || mcSyncResult->result >= 0))
                {
                    int result = mcSyncResult->result;
                    printf(0x29e6c8 /* "fname = %s\n" */, bytes);
                    memset(self->readBuffer, 0, 0x136e7);
                    sceMcRead(result, self->readBuffer.address, 0x136a7);
                    sceMcSync(0, mcSyncCommand, mcSyncResult);
                    sceMcClose(result);
                    sceMcSync(0, mcSyncCommand, mcSyncResult);
                    if (!sceMcOpen(self->port, 1, bytes2, 514))
                    {
                        sceMcSync(0, mcSyncCommand, mcSyncResult);
                        int command2 = mcSyncCommand->command;
                        if (command2 == 2 && (command2 != 2 || mcSyncResult->result >= 0))
                        {
                            int result2 = mcSyncResult->result;
                            printf(0x29e6c8 /* "fname = %s\n" */, bytes2);
                            memset(bytes3, 0, 0x136e7);
                            sceMcWrite(result2, self->readBuffer.address, 0x136a7);
                            sceMcSync(0, mcSyncCommand, mcSyncResult);
                            sceMcFlush(result2);
                            sceMcSync(0, mcSyncCommand, mcSyncResult);
                            printf(0x29e6d8 /* "save %d\n" */, i);
                            sceMcClose(result2);
                            sceMcSync(0, mcSyncCommand, mcSyncResult);
                        }
                    }
                }
            }
        }
        return 1;
    }

    // CMemoryCardAccess::GetSaveFileInfoFromMc(int): it calls strcpy, strcat, sprintf, sceMcOpen, sceMcSync, printf,
    // memset, sceMcRead and others.
    DC_FUNCTION(0x2154a0, "GetSaveFileInfoFromMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_GetSaveFileInfoFromMc, (Pointer<CMemoryCardAccess> self, int errorFileNo))
    {
        Frame<0x90> frame;
        Pointer<uint8_t> bytes(frame + 0x60);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x88);
        Pointer<McSyncResult> mcSyncResult(frame + 0x8c);
        int step = self->step - 1;
        int i = step & 3;
        if (step < 0 && i)
            i -= 4;
        switch (i)
        {
        case 0:
            strcpy(bytes, AddressOf(self, gap01C[64]));
            strcat(bytes, 0x29e6a8 /* "%d" */);
            sprintf(bytes, bytes, errorFileNo);
            if (sceMcOpen(self->port, 1, bytes, 1))
                return -1;
            self->step++;
            break;
        case 1:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                if (mcSyncCommand->command != 2)
                    return -1;
                int result = mcSyncResult->result;
                if (result < 0)
                {
                    if (result != -4 && result != -2)
                        return -1;
                    printf(0x29e788 /* "not found\n" */);
                    Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->used = 0;
                    self->step += 3;
                    return 1;
                }
                self->fd = result;
                self->doneBytes = 0;
                self->totalBytes = 0x136a7;
                self->waitCount = 0;
                memset(self->infoBuffer, 0, self->totalBytes);
                if (sceMcRead(self->fd, self->infoBuffer.address, self->totalBytes))
                    return -1;
                self->step++;
            }
            break;
        case 2:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 5 || (command == 5 && mcSyncResult->result < 0))
                    return -1;
                if (self->doneBytes < self->totalBytes)
                {
                    self->waitCount++;
                    if (self->waitCount >= 101)
                    {
                        printf(0x29e7a0 /* "getinfo read error \n" */);
                        if (sceMcClose(self->fd))
                            return -1;
                        self->step++;
                        return 0;
                    }
                }
                self->doneBytes += mcSyncResult->result;
                if (self->doneBytes >= self->totalBytes)
                {
                    if (sceMcClose(self->fd))
                        return -1;
                    self->step++;
                }
            }
            break;
        case 3:
            if (sceMcSync(1, mcSyncCommand, mcSyncResult))
            {
                int command = mcSyncCommand->command;
                if (command != 3 || (command == 3 && mcSyncResult->result < 0))
                    return -1;
                int totalBytes = 0;
                Pointer<CSaveData> infoBuffer = self->infoBuffer;
                while (turn(totalBytes < self->totalBytes))
                {
                    if (!memcmp(infoBuffer, 0x29e508 /* "darkcloud" */, 9))
                        break;
                    infoBuffer = AddressOf(infoBuffer, gap000[1]).as<CSaveData>();
                    totalBytes++;
                }
                if (infoBuffer->gap000[0] == 100 && strcmp(CMemoryCardAccess_GetVersion(self), infoBuffer))
                {
                    self->step++;
                    self->errorStep = self->step;
                    self->errorFileNo = errorFileNo;
                    self->errorKind = 1;
                    return 1;
                }
                if (self->doneBytes < self->totalBytes)
                {
                    self->errorKind = 3;
                    self->errorFileNo = self->fileNo;
                    self->step++;
                    printf(0x29e7c0 /* "not enough size\n" */);
                    return 1;
                }
                Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->used = 1;
                Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->number = errorFileNo + 1;
                memcpy(self.address + errorFileNo * 56 + 1316, CSaveData_GetCharaName(self->infoBuffer, 0), 32);
                Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->mapNo = self->infoBuffer->mapNo;
                Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->playTime = Float(CSaveData_GetPlayTime(self->infoBuffer));
                Pointer<CDngStatusData> dngStatus = CSaveData_GetDngStatus(self->infoBuffer);
                Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->partySize = uint8_t(dngStatus->partySize);
                Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->questSum = 0;
                for (int i2 = 0; turn(i2 < 6); i2++)
                {
                    int questDungeon = CSaveData_QuestDungeon(self->infoBuffer, i2, 0);
                    Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->questSum += questDungeon;
                }
                int questDungeon = CSaveData_QuestDungeon(self->infoBuffer, 6, 0);
                Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->questSum += questDungeon;
                if (Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->questSum >= 10000)
                    Pointer<McFileInfo>(self.address + errorFileNo * 56 + 1308)->questSum = 9999;
                self->step++;
                return 1;
            }
            break;
        }
        return 0;
    }

    // CMemoryCardAccess::DeleteFile(int): it calls sprintf, printf, sceMcDelete, sceMcSync.
    DC_FUNCTION(0x216820, "DeleteFile__17CMemoryCardAccessFi", int, CMemoryCardAccess_DeleteFile, (Pointer<CMemoryCardAccess> self, int fileNo))
    {
        Frame<0x70> frame;
        Pointer<uint8_t> bytes(frame + 0x20);
        Pointer<McSyncResult> mcSyncResult(frame + 0x68);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x6c);
        int step = self->step;
        if (step != 1)
        {
            if (!step)
            {
                copyBlock(bytes, 0x293e00 /* "darkcloud%d" */, 64, 16);
                sprintf(bytes, bytes, fileNo);
                printf(0x29e888 /* "delete:%s\n" */, bytes);
                if (!sceMcDelete(self->port, 1, bytes.address))
                    self->step++;
                else
                    sceMcSync(1, 0, 0);
            }
        }
        else if (sceMcSync(1, mcSyncCommand, mcSyncResult) && mcSyncCommand->command == 15)
        {
            if (mcSyncResult->result >= 0)
                return 1;
            self->waitCount++;
            if (self->waitCount >= 121)
            {
                printf(0x29e898 /* "delete error \n" */);
                return 1;
            }
        }
        return 0;
    }

    // CMemoryCardAccess::GetMsgNo(int): it calls CMemoryCardAccess::GetFuncNo.
    DC_FUNCTION(0x216980, "GetMsgNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_GetMsgNo, (Pointer<CMemoryCardAccess> self, int a1))
    {
        int funcNo = CMemoryCardAccess_GetFuncNo(self);
        if (uint32_t(funcNo) >= 15)
            return 0;
        switch (funcNo)
        {
        case 0:
        case 1:
        case 11:
        case 12:
            return 0;
        case 2:
            return a1 + 5;
        case 3:
            return a1 + 11;
        case 4:
            return a1 + 5;
        case 6:
        case 13:
            return a1 + 21;
        case 7:
            return a1 + 41;
        case 8:
            return a1 + 43;
        case 9:
            return a1 + 35;
        case 10:
            return a1 + 39;
        default:
            return a1 + 11;
        }
    }

    // CMemoryCardAccess::McError(int): it calls printf, CMemoryCardAccess::GetFuncNo.
    DC_FUNCTION(0x216a50, "McError__17CMemoryCardAccessFi", void, CMemoryCardAccess_McError, (Pointer<CMemoryCardAccess> self, int mcType))
    {
        switch (mcType)
        {
        case -12:
        case -2:
            printf(0x29e8f0 /* "mc is unformat\n" */, mcType);
            self->errorKind = 6;
            break;
        case -8:
            printf(0x29e970 /* "write failed\n" */, mcType);
            break;
        case -5:
            printf(0x29e950 /* "not open by write mode \n" */, mcType);
            break;
        case -4:
            printf(0x29e930 /* "file not open or not exist\n" */, mcType);
            break;
        case -3:
            printf(0x29e900 /* "memory is over or noting, break!\n" */, mcType);
            self->errorKind = 4;
            break;
        }
        if (mcType < -10)
        {
            self->errorKind = 7;
            printf(0x29e980 /* "not memory card or (read write)error = %d\n" */, mcType);
        }
        if (mcType >= 0)
            return;
        printf(0x29e9b0 /* "result = %d\n" */, mcType);
        self->errorFuncNo = CMemoryCardAccess_GetFuncNo(self);
        self->errorStep = self->step;
        printf(0x29e9c0 /* "func = %d\n" */, self->errorFuncNo);
        printf(0x29e9d0 /* "phase = %d\n" */, self->errorStep);
        self->errorFileNo = self->fileNo;
    }

    // CMemoryCardAccess::DmySync(): it calls sceMcSync.
    DC_FUNCTION(0x216bf0, "DmySync__17CMemoryCardAccessFv", void, CMemoryCardAccess_DmySync, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x20> frame;
        Pointer<uint8_t> bytes(frame + 0x18);
        Pointer<uint8_t> bytes2(frame + 0x1c);
        int sceMcSync2 = 0;
        while (turn(!sceMcSync2))
            sceMcSync2 = sceMcSync(0, bytes, bytes2);
    }

    // CMemoryCardAccess::McUnFormatForDebug(): it calls sceMcUnformat, sceMcSync, printf.
    DC_FUNCTION(0x216c40, "McUnFormatForDebug__17CMemoryCardAccessFv", int, CMemoryCardAccess_McUnFormatForDebug, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x30> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x24);
        Pointer<McSyncCommand> mcSyncCommand2(frame + 0x28);
        Pointer<McSyncResult> mcSyncResult(frame + 0x2c);
        int step = self->step;
        if (step != 1)
        {
            if (!step)
            {
                mcSyncCommand->command = sceMcUnformat(self->port, 1);
                if (!mcSyncCommand->command)
                    self->step++;
                else
                {
                    sceMcSync(1, mcSyncCommand, mcSyncResult);
                    printf(0x29e9e0 /* "dmy sync\n" */);
                }
            }
        }
        else
        {
            mcSyncCommand->command = sceMcSync(1, mcSyncCommand2, mcSyncResult);
            if (mcSyncCommand->command)
            {
                int command = mcSyncCommand2->command;
                if (command == 17 && (command != 17 || mcSyncResult->result >= 0))
                {
                    *AddressOf(self, gap4D8[self->port * 36 + 4]).as<uint32_t>() = 0;
                    return 1;
                }
            }
        }
        return 0;
    }

    // DrawObjectVibe(int, int, CTexture *, RECT, unsigned char, int): it calls DrawObjectVibe.
    DC_FUNCTION(0x216ed0, "DrawObjectVibe__FiiP8CTexture4RECTUci", void, DrawObjectVibe2, (int x, int y, Pointer<CTexture> texture, Pointer<ScreenRect> screenRect, int a4, int alpha))
    {
        Frame<0x30> frame;
        Pointer<uint32_t> values(frame + 0x10);
        Float y2 = asFloat(screenRect->y);
        Float width = asFloat(screenRect->width);
        Float height = asFloat(screenRect->height);
        values[0] = screenRect->x;
        values[1] = y2.bits;
        values[2] = width.bits;
        values[3] = height.bits;
        int h = values[3];
        int w = values[2];
        int y3 = values[1];
        DrawObjectVibe(x, y, texture, Rect(values[0], y3, w, h), a4, alpha);
    }

    // DrawMenuObjectVibe(int, int, int, int): it calls CTextureManager::GetTexture, DrawObjectVibe.
    DC_FUNCTION(0x216f40, "DrawMenuObjectVibe__Fiiii", void, DrawMenuObjectVibe, (int x, int y, int a2, int x2))
    {
        Frame<0x70> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29e9f0 /* "stayframe" */, -1);
        *intRect = {x2, 40, 32, 32};
        if (a2)
            DrawObjectVibe(x + 5, y + 3, texture, intRect, 0, 100);
        DrawObjectVibe(x, y, texture, intRect, 128, 128);
    }

    // DrawMenuHelpWindow(CTexture *, int, int, int, float, float, int): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x217010, "DrawMenuHelpWindow__FP8CTextureiiiffi", void, DrawMenuHelpWindow, (Pointer<CTexture> texture, int a1, int x, int y, Float a4, Float a5, int alpha))
    {
        int x2;
        if (!a1)
            x2 = 24;
        else if (a1 == 1)
            x2 = 0;
        else
            x2 = 48;
        Float w = 24.0f * a4;
        Float h = 24.0f * a5;
        int y2 = y + 24;
        int y3 = fptosi(Float(y2) + h);
        if (!texture)
            return;
        DrawMenu2DSprite(texture, Rect(x, y, 24, 24), Rect(x2, 0, 24, 24), alpha);
        DrawMenu2DSprite(texture, Rect(x, y2, 24, fptosi(h)), Rect(24, 24, 24, 24), alpha);
        DrawMenu2DSprite(texture, Rect(x, y3, 24, 24), Rect(24, 48, 24, 24), alpha);
        int x3 = x + 24;
        DrawMenu2DSprite(texture, Rect(x3, y, fptosi(w), 24), Rect(48, 0, 24, 24), alpha);
        DrawMenu2DSprite(texture, Rect(x3, y2, fptosi(w), fptosi(h)), Rect(48, 24, 24, 24), alpha);
        DrawMenu2DSprite(texture, Rect(x3, y3, fptosi(w), 24), Rect(48, 48, 24, 24), alpha);
        int x4 = fptosi(Float(x3) + w);
        DrawMenu2DSprite(texture, Rect(x4, y, 24, 24), Rect(72, 0, 24, 24), alpha);
        DrawMenu2DSprite(texture, Rect(x4, y2, 24, fptosi(h)), Rect(72, 24, 24, 24), alpha);
        DrawMenu2DSprite(texture, Rect(x4, y3, 24, 24), Rect(72, 48, 24, 24), alpha);
    }

    // MenuHelpWinDraw(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x2173a0, "MenuHelpWinDraw__FiiffiiiP8CTexture", void, MenuHelpWinDraw2, (int x, int y, Float helpW, Float helpH, int alpha, int x2, int y2, Pointer<CTexture> texture))
    {
        Frame<0x1e0> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        int w = fptosi(16.0f * helpW);
        int n = fptosi(22.0f * helpH);
        uint32_t h = n;
        int y3 = y + 22;
        int y4 = y3 + n;
        if (!texture)
            return;
        *intRect2 = {x2, y2, 24, 22};
        *intRect = {x, y, 24, 22};
        int n2 = alpha * 5;
        int n3 = (n2 * 20) >> 7;
        DrawMenu2DSprite(texture, intRect, intRect2, n3);
        DrawMenu2DSprite(texture, Rect(x, y3, 24, h), Rect(x2, y2 + 22, 24, 20), n3);
        DrawMenu2DSprite(texture, Rect(x, y4, 24, 22), Rect(x2, y2 + 42, 24, 22), n3);
        int x3 = x + 24;
        DrawMenu2DSprite(texture, Rect(x3, y, w, 22), Rect(x2 + 22, y2, 16, 22), n3);
        DrawMenu2DSprite(texture, Rect(x3, y3, w, h), Rect(x2 + 22, y2 + 22, 16, 20), n3);
        DrawMenu2DSprite(texture, Rect(x3, y4, w, 22), Rect(x2 + 22, y2 + 42, 16, 22), n3);
        int x4 = x3 + w;
        DrawMenu2DSprite(texture, Rect(x4, y, 24, 22), Rect(x2 + 38, y2, 24, 22), n3);
        DrawMenu2DSprite(texture, Rect(x4, y3, 24, h), Rect(x2 + 38, y2 + 22, 24, 20), n3);
        DrawMenu2DSprite(texture, Rect(x4, y4, 24, 22), Rect(x2 + 38, y2 + 42, 24, 22), n3);
    }

    // DrawObjectVibe(int, int, CTexture *, CRect<i>, unsigned char, int): it calls cosf, sinf, fptosi,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x216d90, "DrawObjectVibe__FiiP8CTexture8CRect<i>Uci", void, DrawObjectVibe, (int x, int y, Pointer<CTexture> texture, Pointer<IntRect> intRect, int a4, int alpha))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect2(frame + 0x70);
        *intRect2 = *intRect;
        Float x2 = Float(x) + 7.0f * cosf(0.08055366f * Float(world().cursorVibeCnt));
        Float y2 = Float(y) + 5.0f * sinf(0.116355285f * Float(world().cursorVibeCnt));
        int h = intRect2->h;
        int w = intRect2->w;
        DrawMenu2DSprite2(texture, Rect(fptosi(x2), fptosi(y2), w, h), intRect2, a4, a4, a4, alpha);
    }
}
