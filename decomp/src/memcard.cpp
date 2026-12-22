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
        Pointer<MemoryCardInfo> memoryCardInfo(self.address + self->port * 36 + 1236);
        if (!self->step)
            w.mcWasFormatted = memoryCardInfo->formatted;
        int step2 = self->step;
        int i = step2 & 1;
        if (step2 < 0 && i)
            i -= 2;
        if (i != 1)
        {
            if (!i)
            {
                memset(memoryCardInfo.address, 0, 4);
                int sceMcGetInfo2 = sceMcGetInfo(self->port, 1, int(AddressOf(memoryCardInfo, cardType).address), int(AddressOf(memoryCardInfo, freeClusters).address), int(AddressOf(memoryCardInfo, formatted).address));
                self->step += sceMcGetInfo2 ? 2 : 1;
            }
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
        {
            if (mcSyncCommand->command != 1)
                sceMcSync(1, 0, 0);
            else
            {
                memoryCardInfo->present = 1;
                memoryCardInfo->result = mcSyncResult->result;
                int result = mcSyncResult->result;
                if (result == -2)
                    memoryCardInfo->formatted = 0;
                else if (result == -1)
                    memoryCardInfo->formatted = 1;
                else if (result && result < -10)
                    memoryCardInfo->present = 0;
                self->step++;
                int step3 = self->step;
                if (step3 >= 2 && memoryCardInfo->present)
                {
                    int formatted = memoryCardInfo->formatted;
                    if (formatted)
                    {
                        if (w.mcWasFormatted && formatted)
                            memoryCardInfo->formatChanged = 0;
                        if (!w.mcWasFormatted && memoryCardInfo->formatted)
                            memoryCardInfo->formatChanged = 1;
                        return 1;
                    }
                }
                if (step3 >= 16)
                {
                    if (w.mcWasFormatted && memoryCardInfo->formatted)
                        memoryCardInfo->formatChanged = 0;
                    if (!w.mcWasFormatted && !memoryCardInfo->formatted)
                        memoryCardInfo->formatChanged = 0;
                    if (!w.mcWasFormatted && memoryCardInfo->formatted)
                        memoryCardInfo->formatChanged = 1;
                    if (w.mcWasFormatted && !memoryCardInfo->formatted)
                        memoryCardInfo->formatChanged = -1;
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
        World &w = world();
        *Pointer<uint32_t>(frame + 0xa8) = 0;
        if (!w.mcDirStarted)
        {
            w.mcDirFile = -1;
            w.mcDirStarted = 1;
        }
        int step2 = self->step;
        if (uint32_t(step2) < 22)
        {
            jumpTable();
            switch (step2)
            {
            case 0:
                if (!at_11e300(self->port, 1, int(AddressOf(self, gap01C[32]).address)))
                    goto L1;
                break;
            case 1:
                // Not there (the chdir's -4): made; any other answer waits.
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8) || *Pointer<uint32_t>(frame + 0xac) != 11)
                    return 0;
                if (int(*Pointer<uint32_t>(frame + 0xa8)) >= 0)
                {
                    strcpy(frame + 0x20, int(AddressOf(self, gap01C[32]).address));
                    strcat(frame + 0x20, 0x29e640);
                    if (!sceMcChdir(self->port, 1, frame + 0x20, int(AddressOf(self, gap01C[96]).address)))
                        goto L1;
                }
                break;
            case 2:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 12)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                    *Pointer<uint32_t>(frame + 0xac) = sceMcOpen(self->port, 1, int(AddressOf(self, gap01C[32]).address), 514);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                break;
            }
            case 3:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 2)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                    self->fd = *Pointer<uint32_t>(frame + 0xa8);
                    self->doneBytes = 0;
                    self->totalBytes = 64;
                    memset(mcdmybuf.address, 0, 64);
                    mcdmybuf[17] = 1;
                    if (!sceMcWrite(self->fd, mcdmybuf.address, self->totalBytes))
                        goto L1;
                    break;
                }
                break;
            }
            case 4:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 6)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                    self->doneBytes += *Pointer<uint32_t>(frame + 0xa8);
                    printf(int(0x29e6f0 /* "read size = %d\n" */), int(self->totalBytes));
                    if (self->doneBytes < self->totalBytes)
                        return 0;
                    if (!sceMcClose(self->fd))
                        goto L1;
                    break;
                }
                break;
            }
            case 5:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 3)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                    if (!sceMcOpen(self->port, 1, 0x29e700 /* "icon.sys" */, 514))
                    {
                        w.mcDirFile = -1;
                        goto L1;
                    }
                    break;
                }
                break;
            }
            case 6:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 2)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    printf(int(0x29e710 /* "open error = %d\n" */), int(*Pointer<uint32_t>(frame + 0xa8)));
                    break;
                default:
                    self->fd = *Pointer<uint32_t>(frame + 0xa8);
                    self->doneBytes = 0;
                    self->totalBytes = 964;
                    if (!sceMcWrite(self->fd, int(AddressOf(self, gap0EC[0]).address), self->totalBytes))
                        goto L1;
                    break;
                }
                break;
            }
            case 7:
            case 11:
            case 15:
            case 19:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 6)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                    self->doneBytes += *Pointer<uint32_t>(frame + 0xa8);
                    if (self->doneBytes < self->totalBytes)
                        return 0;
                    if (!sceMcFlush(self->fd))
                        goto L1;
                    break;
                }
                break;
            }
            case 8:
            case 12:
            case 16:
            case 20:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 10)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                    *Pointer<uint32_t>(frame + 0xac) = sceMcClose(self->fd);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                break;
            }
            case 10:
            case 14:
            case 18:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 2)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                    self->fd = *Pointer<uint32_t>(frame + 0xa8);
                    self->doneBytes = 0;
                    self->totalBytes = self->files[w.mcDirFile].size;
                    *Pointer<uint32_t>(frame + 0xac) = sceMcWrite(self->fd, self->files[w.mcDirFile].data, self->totalBytes);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                break;
            }
            default:
            {
                int n;
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 3)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    return 0;
                case 1:
                    break;
                default:
                {
                    // The next file, or done after the third.
                    w.mcDirFile++;
                    int mcDirFile = w.mcDirFile;
                    if (mcDirFile >= 3)
                        return 1;
                    *Pointer<uint32_t>(frame + 0xac) = sceMcOpen(self->port, 1, self->files[mcDirFile].name, 515);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                }
                break;
            }
            }
            return -1;
        L1:
            self->step++;
        }
        return 0;
    }

    // void CMemoryCardAccess::Initialize(): the memory card access set up.
    DC_FUNCTION(0x2135d0, "Initialize__17CMemoryCardAccessFv", void, CMemoryCardAccess_Initialize, (Pointer<CMemoryCardAccess> self))
    {
        int menuLangFlag = GetMenuLangFlag();
        if (menuLangFlag != 1 && !menuLangFlag)
            strcpy(int(AddressOf(self, gap01C[32]).address), 0x29e4d0 /* "BISCPS-15004dkcloud" */);
        else
            strcpy(int(AddressOf(self, gap01C[32]).address), 0x29e4f0 /* "BASCUS-97111dkcloud" */);
        strcpy(int(AddressOf(self, gap01C[64]).address), 0x29e508 /* "darkcloud" */);
        for (int i = 0; turn(i < 64); i++)
            self->gap01C[i + 96] = 0;
        self->port = 0;
        self->fileNo = 0;
        self->fd = -1;
        memset(int(AddressOf(self, errorKind).address), 0, 20);
        CMemoryCardAccess_SetVersion(self, 0x29e520 /* "darkcloudVer1.9" */);
        self->funcNo = 1;
        self->wordE0 = 61;
        self->step = 0;
        self->saveImage = 0;
        self->readBuffer = 0;
        self->infoBuffer = nullptr;
        self->wordCC = SaveFileInfo.address;
        self->doneBytes = 0;
        self->totalBytes = 0;
        memset(int(AddressOf(self, cardInfo0).address), 0, 72);
        memset(self.address + 1308, 0, 672);
        memset(int(AddressOf(self, files[0]).address), 0, 36);
        self->cardInfo0 = 1;
        self->cardInfo1 = 1;
        printf(int(0x29e530 /* "SaveData size = %d\n" */), int(0x131c0));
    }

    // void CMemoryCardAccess::SetFuncNo(int): the next card operation set.
    DC_FUNCTION(0x213b90, "SetFuncNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_SetFuncNo, (Pointer<CMemoryCardAccess> self, int a1))
    {
        self->funcNo = a1;
        self->step = 0;
        if (a1 == 1)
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
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x178);
        Pointer<McSyncResult> mcSyncResult(frame + 0x17c);
        int port = self->port;
        int step2 = self->step;
        if (step2 == 3)
        {
            if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
            {
                int command = mcSyncCommand->command;
                if (command != 13 || (command == 13 && mcSyncResult->result < 0))
                    return -1;
                Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->dirEntries = mcSyncResult->result;
                return 1;
            }
        }
        else if (step2 != 2)
        {
            if (step2 != 1)
            {
                if (!step2)
                {
                    strcpy(frame + 0x30, int(AddressOf(self, gap01C[32]).address));
                    strcpy(frame + 0x70, 0x29e640);
                    strcat(frame + 0x70, int(AddressOf(self, gap01C[32]).address));
                    InitSaveFileInfoTbl();
                    Pointer<MemoryCardInfo>(self.address + port * 36 + 1236)->gameDirFound = 0;
                    self->step++;
                }
            }
            else
            {
                strcpy(frame + 0xb0, 0x29e640);
                strcat(frame + 0xb0, int(AddressOf(self, gap01C[32]).address));
                if (sceMcChdir(self->port, 1, frame + 0xb0, int(AddressOf(self, gap01C[96]).address)))
                    return -1;
                self->step++;
            }
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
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
            strcpy(frame + 0x130, int(AddressOf(self, gap01C[64]).address));
            strcat(frame + 0x130, 0x29e648);
            if (sceMcGetDir(self->port, 1, frame + 0x130, 0, 15, SaveFileInfo.address))
                return -1;
            self->step++;
        }
        return 0;
    }

    // int McCheckMCPs2(MC_CARD_INFO *): whether the card is a PS2 card.
    DC_FUNCTION(0x216d50, "McCheckMCPs2__FP12MC_CARD_INFO", int, McCheckMCPs2, (Pointer<MemoryCardInfo> a0))
    {
        if (a0->present && a0->cardType == 2)
            return 1;
        return 0;
    }

    // CMemoryCardAccess::MakeMcIconSysInfo(): it calls memset, strcpy, memcpy.
    DC_FUNCTION(0x213a00, "MakeMcIconSysInfo__17CMemoryCardAccessFv", int, CMemoryCardAccess_MakeMcIconSysInfo, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0xd0> frame;
        int i = 0x293d50;
        int i2 = frame + 0x20;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int i4 = 0x293d90;
        int i5 = frame + 0x60;
        int i6 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        int i7 = 0x293dc0;
        int i8 = frame + 0x90;
        int i9 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i7);
            i7 += 16;
            i9--;
            *Pointer<Quad>(i8) = quad;
            i8 += 16;
        } while (turn(i9 > 0));
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x293df0);
        memset(int(AddressOf(self, gap0EC[0]).address), 0, 964);
        strcpy(int(AddressOf(self, gap0EC[0]).address), 0x29e5d8 /* "PS2D" */);
        strcpy(int(AddressOf(self, gap0FC[176]).address), 0x29e5e0);
        self->iconOffsLF = 20;
        self->iconTransRate = 96;
        memcpy(int(AddressOf(self, gap0FC[0]).address), frame + 0x20, 16);
        memcpy(int(AddressOf(self, gap0FC[64]).address), frame + 0x60, 16);
        memcpy(int(AddressOf(self, gap0FC[112]).address), frame + 0x90, 16);
        memcpy(int(AddressOf(self, gap0FC[160]).address), frame + 0xc0, 16);
        strcpy(int(AddressOf(self, gap0FC[244]).address), self->files[0].name);
        strcpy(int(AddressOf(self, gap0FC[308]).address), self->files[1].name);
        return strcpy(int(AddressOf(self, gap0FC[372]).address), self->files[2].name);
    }

    // CMemoryCardAccess::GetFuncNo(): a leaf (no calls).
    DC_FUNCTION(0x213be0, "GetFuncNo__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetFuncNo, (Pointer<CMemoryCardAccess> self))
    {
        return self->funcNo;
    }

    // CMemoryCardAccess::SetVersion(char *): it calls strcpy.
    DC_FUNCTION(0x213db0, "SetVersion__17CMemoryCardAccessFPc", void, CMemoryCardAccess_SetVersion, (int self, int a1))
    {
        strcpy(self + 28, a1);
    }

    // CMemoryCardAccess::GetVersion(): a leaf (no calls).
    DC_FUNCTION(0x213de0, "GetVersion__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetVersion, (int self))
    {
        return self + 28;
    }

    // CMemoryCardAccess::Write(): it calls sceMcChdir, sceMcSync, sceMcOpen, sceMcWrite, sceMcFlush, sceMcClose.
    DC_FUNCTION(0x2148e0, "Write__17CMemoryCardAccessFv", int, CMemoryCardAccess_Write, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x1c0> frame;
        Pointer<McSyncResult> mcSyncResult(frame + 0x1b8);
        mcSyncResult->result = 0;
        sceMcChdir(self->port, 1, 0x29e640, 0);
        sceMcSync(0, frame + 0x1bc, mcSyncResult.address);
        sceMcOpen(self->port, 1, 0x29e660 /* "test" */, 514);
        sceMcSync(0, frame + 0x1bc, mcSyncResult.address);
        self->fd = mcSyncResult->result;
        sceMcWrite(self->fd, frame + 0x20, 0x76f800);
        sceMcSync(0, frame + 0x1bc, mcSyncResult.address);
        sceMcFlush(self->fd);
        sceMcSync(0, frame + 0x1bc, mcSyncResult.address);
        sceMcClose(self->fd);
        sceMcSync(0, frame + 0x1bc, mcSyncResult.address);
        return 1;
    }

    // CMemoryCardAccess::Convert(): it calls sceMcChdir, sceMcSync, printf, CMemoryCardAccess::MakeDir, strcpy, strcat,
    // sprintf, sceMcOpen and others.
    DC_FUNCTION(0x2149e0, "Convert__17CMemoryCardAccessFv", int, CMemoryCardAccess_Convert, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x19150> frame;
        Pointer<McSyncResult> mcSyncResult(frame + 0x48);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x4c);
        sceMcChdir(self->port, 1, 0x29e640, 0x29e668);
        sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
        printf(int(0x29e670 /* "move to dir\n" */));
        do
        {
        } while (turn(!CMemoryCardAccess_MakeDir(self)));
        printf(int(0x29e680 /* "create new dir\n" */));
        for (int i = 0; turn(i < 12); i++)
        {
            strcpy(frame + 0x50, 0x29e690 /* "BASCUS-97112dkcloud/" */);
            strcat(frame + 0x50, int(AddressOf(self, gap01C[64]).address));
            strcat(frame + 0x50, 0x29e6a8 /* "%d" */);
            sprintf(int(frame + 0x50), int(frame + 0x50), i);
            strcpy(frame + 0xd0, 0x29e6b0 /* "BASCUS-97111dkcloud/" */);
            strcat(frame + 0xd0, int(AddressOf(self, gap01C[64]).address));
            strcat(frame + 0xd0, 0x29e6a8 /* "%d" */);
            sprintf(int(frame + 0xd0), int(frame + 0xd0), i);
            if (!sceMcOpen(self->port, 1, frame + 0x50, 1))
            {
                sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
                int command = mcSyncCommand->command;
                if (command == 2 && (command != 2 || mcSyncResult->result >= 0))
                {
                    int result = mcSyncResult->result;
                    printf(int(0x29e6c8 /* "fname = %s\n" */), int(frame + 0x50));
                    memset(self->readBuffer, 0, 0x136e7);
                    sceMcRead(result, self->readBuffer, 0x136a7);
                    sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
                    sceMcClose(result);
                    sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
                    if (!sceMcOpen(self->port, 1, frame + 0xd0, 514))
                    {
                        sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
                        int command2 = mcSyncCommand->command;
                        if (command2 == 2 && (command2 != 2 || mcSyncResult->result >= 0))
                        {
                            int result2 = mcSyncResult->result;
                            printf(int(0x29e6c8 /* "fname = %s\n" */), int(frame + 0xd0));
                            memset(frame + 0x150, 0, 0x136e7);
                            sceMcWrite(result2, self->readBuffer, 0x136a7);
                            sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
                            sceMcFlush(result2);
                            sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
                            printf(int(0x29e6d8 /* "save %d\n" */), i);
                            sceMcClose(result2);
                            sceMcSync(0, mcSyncCommand.address, mcSyncResult.address);
                        }
                    }
                }
            }
        }
        return 1;
    }

    // CMemoryCardAccess::GetSaveFileInfoFromMc(int): it calls strcpy, strcat, sprintf, sceMcOpen, sceMcSync, printf,
    // memset, sceMcRead and others.
    DC_FUNCTION(0x2154a0, "GetSaveFileInfoFromMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_GetSaveFileInfoFromMc, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0x90> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x88);
        Pointer<McSyncResult> mcSyncResult(frame + 0x8c);
        int n = self->step - 1;
        int i = n & 3;
        if (n < 0 && i)
            i -= 4;
        if (i == 3)
        {
            if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
            {
                int command = mcSyncCommand->command;
                if (command != 3 || (command == 3 && mcSyncResult->result < 0))
                    return -1;
                int i2 = 0;
                int infoBuffer = self->infoBuffer.address;
                while (turn(i2 < self->totalBytes))
                {
                    if (!memcmp(infoBuffer, 0x29e508 /* "darkcloud" */, 9))
                        break;
                    infoBuffer++;
                    i2++;
                }
                if (int8_t(*Pointer<uint8_t>(infoBuffer)) == 100 && strcmp(CMemoryCardAccess_GetVersion(self), infoBuffer))
                {
                    self->step++;
                    self->errorStep = self->step;
                    self->errorFileNo = a1;
                    self->errorKind = 1;
                    return 1;
                }
                if (self->doneBytes < self->totalBytes)
                {
                    self->errorKind = 3;
                    self->errorFileNo = self->fileNo;
                    self->step++;
                    printf(int(0x29e7c0 /* "not enough size\n" */));
                    return 1;
                }
                Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->used = 1;
                Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->number = a1 + 1;
                memcpy(self.address + a1 * 56 + 1316, CSaveData_GetCharaName(self->infoBuffer, 0), 32);
                Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->mapNo = self->infoBuffer->mapNo;
                Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->playTime = Float(CSaveData_GetPlayTime(self->infoBuffer));
                Pointer<CDngStatusData> dngStatus(CSaveData_GetDngStatus(self->infoBuffer));
                Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->partySize = uint8_t(dngStatus->partySize);
                Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->questSum = 0;
                for (int i3 = 0; turn(i3 < 6); i3++)
                {
                    int questDungeon = CSaveData_QuestDungeon(self->infoBuffer, i3, 0);
                    Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->questSum += questDungeon;
                }
                int questDungeon = CSaveData_QuestDungeon(self->infoBuffer, 6, 0);
                Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->questSum += questDungeon;
                if (Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->questSum >= 10000)
                    Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->questSum = 9999;
                self->step++;
                return 1;
            }
        }
        else if (i != 2)
        {
            if (i != 1)
            {
                if (!i)
                {
                    strcpy(frame + 0x60, int(AddressOf(self, gap01C[64]).address));
                    strcat(frame + 0x60, 0x29e6a8 /* "%d" */);
                    sprintf(int(frame + 0x60), int(frame + 0x60), a1);
                    if (sceMcOpen(self->port, 1, frame + 0x60, 1))
                        return -1;
                    self->step++;
                }
            }
            else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
            {
                if (mcSyncCommand->command != 2)
                    return -1;
                int result = mcSyncResult->result;
                if (result < 0)
                {
                    if (result != -4 && result != -2)
                        return -1;
                    printf(int(0x29e788 /* "not found\n" */));
                    Pointer<McFileInfo>(self.address + a1 * 56 + 1308)->used = 0;
                    self->step += 3;
                    return 1;
                }
                self->fd = result;
                self->doneBytes = 0;
                self->totalBytes = 0x136a7;
                self->waitCount = 0;
                memset(self->infoBuffer.address, 0, self->totalBytes);
                if (sceMcRead(self->fd, self->infoBuffer.address, self->totalBytes))
                    return -1;
                self->step++;
            }
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address))
        {
            int command = mcSyncCommand->command;
            if (command != 5 || (command == 5 && mcSyncResult->result < 0))
                return -1;
            if (self->doneBytes < self->totalBytes)
            {
                self->waitCount++;
                if (self->waitCount >= 101)
                {
                    printf(int(0x29e7a0 /* "getinfo read error \n" */));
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
        return 0;
    }

    // CMemoryCardAccess::DeleteFile(int): it calls sprintf, printf, sceMcDelete, sceMcSync.
    DC_FUNCTION(0x216820, "DeleteFile__17CMemoryCardAccessFi", int, CMemoryCardAccess_DeleteFile, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0x70> frame;
        Pointer<McSyncResult> mcSyncResult(frame + 0x68);
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x6c);
        int step2 = self->step;
        if (step2 != 1)
        {
            if (!step2)
            {
                int i = 0x293e00 /* "darkcloud%d" */;
                int i2 = frame + 0x20;
                int i3 = 4;
                do
                {
                    Quad quad = *Pointer<Quad>(i);
                    i += 16;
                    i3--;
                    *Pointer<Quad>(i2) = quad;
                    i2 += 16;
                } while (turn(i3 > 0));
                sprintf(int(frame + 0x20), int(frame + 0x20), a1);
                printf(int(0x29e888 /* "delete:%s\n" */), int(frame + 0x20));
                if (!sceMcDelete(self->port, 1, frame + 0x20))
                    self->step++;
                else
                    sceMcSync(1, 0, 0);
            }
        }
        else if (sceMcSync(1, mcSyncCommand.address, mcSyncResult.address) && mcSyncCommand->command == 15)
        {
            if (mcSyncResult->result >= 0)
                return 1;
            self->waitCount++;
            if (self->waitCount >= 121)
            {
                printf(int(0x29e898 /* "delete error \n" */));
                return 1;
            }
        }
        return 0;
    }

    // CMemoryCardAccess::GetMsgNo(int): it calls CMemoryCardAccess::GetFuncNo.
    DC_FUNCTION(0x216980, "GetMsgNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_GetMsgNo, (int self, int a1))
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
    DC_FUNCTION(0x216a50, "McError__17CMemoryCardAccessFi", void, CMemoryCardAccess_McError, (Pointer<CMemoryCardAccess> self, int a1))
    {
        if (a1 != -8)
        {
            if (a1 != -5)
            {
                if (a1 != -4)
                {
                    if (a1 != -3)
                    {
                        if (a1 == -12 || a1 == -2)
                        {
                            printf(int(0x29e8f0 /* "mc is unformat\n" */), a1);
                            self->errorKind = 6;
                        }
                    }
                    else
                    {
                        printf(int(0x29e900 /* "memory is over or noting, break!\n" */), a1);
                        self->errorKind = 4;
                    }
                }
                else
                    printf(int(0x29e930 /* "file not open or not exist\n" */), a1);
            }
            else
                printf(int(0x29e950 /* "not open by write mode \n" */), a1);
        }
        else
            printf(int(0x29e970 /* "write failed\n" */), a1);
        if (a1 < -10)
        {
            self->errorKind = 7;
            printf(int(0x29e980 /* "not memory card or (read write)error = %d\n" */), a1);
        }
        if (a1 >= 0)
            return;
        printf(int(0x29e9b0 /* "result = %d\n" */), a1);
        self->errorFuncNo = CMemoryCardAccess_GetFuncNo(self);
        self->errorStep = self->step;
        printf(int(0x29e9c0 /* "func = %d\n" */), int(self->errorFuncNo));
        printf(int(0x29e9d0 /* "phase = %d\n" */), int(self->errorStep));
        self->errorFileNo = self->fileNo;
    }

    // CMemoryCardAccess::DmySync(): it calls sceMcSync.
    DC_FUNCTION(0x216bf0, "DmySync__17CMemoryCardAccessFv", void, CMemoryCardAccess_DmySync, (int self))
    {
        Frame<0x20> frame;
        int sceMcSync2 = 0;
        while (turn(!sceMcSync2))
            sceMcSync2 = sceMcSync(0, frame + 0x18, frame + 0x1c);
    }

    // CMemoryCardAccess::McUnFormatForDebug(): it calls sceMcUnformat, sceMcSync, printf.
    DC_FUNCTION(0x216c40, "McUnFormatForDebug__17CMemoryCardAccessFv", int, CMemoryCardAccess_McUnFormatForDebug, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x30> frame;
        Pointer<McSyncCommand> mcSyncCommand(frame + 0x24);
        Pointer<McSyncCommand> mcSyncCommand2(frame + 0x28);
        Pointer<McSyncResult> mcSyncResult(frame + 0x2c);
        int step2 = self->step;
        if (step2 != 1)
        {
            if (!step2)
            {
                mcSyncCommand->command = sceMcUnformat(self->port, 1);
                if (!mcSyncCommand->command)
                    self->step++;
                else
                {
                    sceMcSync(1, mcSyncCommand.address, mcSyncResult.address);
                    printf(int(0x29e9e0 /* "dmy sync\n" */));
                }
            }
        }
        else
        {
            mcSyncCommand->command = sceMcSync(1, mcSyncCommand2.address, mcSyncResult.address);
            if (mcSyncCommand->command)
            {
                int command = mcSyncCommand2->command;
                if (command == 17 && (command != 17 || mcSyncResult->result >= 0))
                {
                    *Pointer<uint32_t>(int(AddressOf(self, gap4D8[self->port * 36 + 4]).address)) = 0;
                    return 1;
                }
            }
        }
        return 0;
    }

    // DrawObjectVibe(int, int, CTexture *, RECT, unsigned char, int): it calls DrawObjectVibe.
    DC_FUNCTION(0x216ed0, "DrawObjectVibe__FiiP8CTexture4RECTUci", void, DrawObjectVibe2, (int a0, int a1, int a2, Pointer<ScreenRect> a3, int a4, int a5))
    {
        Frame<0x30> frame;
        Pointer<IntRect> intRect(frame + 0x20);
        Float y4 = asFloat(a3->y);
        Float width = asFloat(a3->width);
        Float height = asFloat(a3->height);
        *Pointer<uint32_t>(frame + 0x10) = a3->x;
        *Pointer<uint32_t>(frame + 0x10 + 4) = y4.bits;
        *Pointer<uint32_t>(frame + 0x10 + 8) = width.bits;
        *Pointer<uint32_t>(frame + 0x10 + 12) = height.bits;
        int n = *Pointer<uint32_t>(frame + 0x1c);
        int n2 = *Pointer<uint32_t>(frame + 0x18);
        int n3 = *Pointer<uint32_t>(frame + 0x14);
        intRect->x = *Pointer<uint32_t>(frame + 0x10);
        intRect->y = n3;
        intRect->w = n2;
        intRect->h = n;
        DrawObjectVibe(a0, a1, a2, intRect, a4, a5);
    }

    // DrawMenuObjectVibe(int, int, int, int): it calls CTextureManager::GetTexture, DrawObjectVibe.
    DC_FUNCTION(0x216f40, "DrawMenuObjectVibe__Fiiii", void, DrawMenuObjectVibe, (int a0, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29e9f0 /* "stayframe" */, -1);
        intRect->x = a3;
        intRect->y = 40;
        intRect->w = 32;
        intRect->h = 32;
        if (a2)
            DrawObjectVibe(a0 + 5, a1 + 3, texture2, intRect, 0, 100);
        DrawObjectVibe(a0, a1, texture2, intRect, 128, 128);
    }

    // DrawMenuHelpWindow(CTexture *, int, int, int, float, float, int): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x217010, "DrawMenuHelpWindow__FP8CTextureiiiffi", void, DrawMenuHelpWindow, (int a0, int a1, int a2, int a3, Float a4, Float a5, int a6))
    {
        Frame<0x1b0> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        Pointer<IntRect> intRect6(frame + 0xe0);
        Pointer<IntRect> intRect7(frame + 0xf0);
        Pointer<IntRect> intRect8(frame + 0x100);
        Pointer<IntRect> intRect9(frame + 0x110);
        Pointer<IntRect> intRect10(frame + 0x120);
        Pointer<IntRect> intRect11(frame + 0x130);
        Pointer<IntRect> intRect12(frame + 0x140);
        Pointer<IntRect> intRect13(frame + 0x150);
        Pointer<IntRect> intRect14(frame + 0x160);
        Pointer<IntRect> intRect15(frame + 0x170);
        Pointer<IntRect> intRect16(frame + 0x180);
        Pointer<IntRect> intRect17(frame + 0x190);
        Pointer<IntRect> intRect18(frame + 0x1a0);
        int n;
        if (!a1)
            n = 24;
        else if (a1 == 1)
            n = 0;
        else
            n = 48;
        Float f2 = 24.0f * a4;
        Float f3 = 24.0f * a5;
        int n2 = a3 + 24;
        int fptosi2 = fptosi(Float(n2) + f3);
        if (!a0)
            return;
        intRect2->x = n;
        intRect2->y = 0;
        intRect2->w = 24;
        intRect2->h = 24;
        intRect->x = a2;
        intRect->y = a3;
        intRect->w = 24;
        intRect->h = 24;
        DrawMenu2DSprite(a0, intRect, intRect2, a6);
        intRect4->x = 24;
        intRect4->y = 24;
        intRect4->w = 24;
        intRect4->h = 24;
        intRect3->x = a2;
        intRect3->y = n2;
        intRect3->w = 24;
        intRect3->h = fptosi(f3);
        DrawMenu2DSprite(a0, intRect3, intRect4, a6);
        intRect6->x = 24;
        intRect6->y = 48;
        intRect6->w = 24;
        intRect6->h = 24;
        intRect5->x = a2;
        intRect5->y = fptosi2;
        intRect5->w = 24;
        intRect5->h = 24;
        DrawMenu2DSprite(a0, intRect5, intRect6, a6);
        int n3 = a2 + 24;
        intRect8->x = 48;
        intRect8->y = 0;
        intRect8->w = 24;
        intRect8->h = 24;
        intRect7->x = n3;
        intRect7->y = a3;
        intRect7->w = fptosi(f2);
        intRect7->h = 24;
        DrawMenu2DSprite(a0, intRect7, intRect8, a6);
        intRect10->x = 48;
        intRect10->y = 24;
        intRect10->w = 24;
        intRect10->h = 24;
        intRect9->x = n3;
        intRect9->y = n2;
        intRect9->w = fptosi(f2);
        intRect9->h = fptosi(f3);
        DrawMenu2DSprite(a0, intRect9, intRect10, a6);
        intRect12->x = 48;
        intRect12->y = 48;
        intRect12->w = 24;
        intRect12->h = 24;
        intRect11->x = n3;
        intRect11->y = fptosi2;
        intRect11->w = fptosi(f2);
        intRect11->h = 24;
        DrawMenu2DSprite(a0, intRect11, intRect12, a6);
        int fptosi3 = fptosi(Float(n3) + f2);
        intRect14->x = 72;
        intRect14->y = 0;
        intRect14->w = 24;
        intRect14->h = 24;
        intRect13->x = fptosi3;
        intRect13->y = a3;
        intRect13->w = 24;
        intRect13->h = 24;
        DrawMenu2DSprite(a0, intRect13, intRect14, a6);
        intRect16->x = 72;
        intRect16->y = 24;
        intRect16->w = 24;
        intRect16->h = 24;
        intRect15->x = fptosi3;
        intRect15->y = n2;
        intRect15->w = 24;
        intRect15->h = fptosi(f3);
        DrawMenu2DSprite(a0, intRect15, intRect16, a6);
        intRect18->x = 72;
        intRect18->y = 48;
        intRect18->w = 24;
        intRect18->h = 24;
        intRect17->x = fptosi3;
        intRect17->y = fptosi2;
        intRect17->w = 24;
        intRect17->h = 24;
        DrawMenu2DSprite(a0, intRect17, intRect18, a6);
    }

    // MenuHelpWinDraw(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x2173a0, "MenuHelpWinDraw__FiiffiiiP8CTexture", void, MenuHelpWinDraw2, (int a0, int a1, Float a2, Float a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x1e0> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<IntRect> intRect5(frame + 0x100);
        Pointer<IntRect> intRect6(frame + 0x110);
        Pointer<IntRect> intRect7(frame + 0x120);
        Pointer<IntRect> intRect8(frame + 0x130);
        Pointer<IntRect> intRect9(frame + 0x140);
        Pointer<IntRect> intRect10(frame + 0x150);
        Pointer<IntRect> intRect11(frame + 0x160);
        Pointer<IntRect> intRect12(frame + 0x170);
        Pointer<IntRect> intRect13(frame + 0x180);
        Pointer<IntRect> intRect14(frame + 0x190);
        Pointer<IntRect> intRect15(frame + 0x1a0);
        Pointer<IntRect> intRect16(frame + 0x1b0);
        Pointer<IntRect> intRect17(frame + 0x1c0);
        Pointer<IntRect> intRect18(frame + 0x1d0);
        int fptosi2 = fptosi(16.0f * a2);
        int fptosi3 = fptosi(22.0f * a3);
        uint32_t n = fptosi3;
        int n2 = a1 + 22;
        int n3 = n2 + fptosi3;
        if (!a7)
            return;
        intRect2->x = a5;
        intRect2->y = a6;
        intRect2->w = 24;
        intRect2->h = 22;
        intRect->x = a0;
        intRect->y = a1;
        intRect->w = 24;
        intRect->h = 22;
        int n4 = a4 * 5;
        int n5 = (n4 * 20) >> 7;
        DrawMenu2DSprite(a7, intRect, intRect2, n5);
        intRect4->x = a5;
        intRect4->y = a6 + 22;
        intRect4->w = 24;
        intRect4->h = 20;
        intRect3->x = a0;
        intRect3->y = n2;
        intRect3->w = 24;
        intRect3->h = n;
        DrawMenu2DSprite(a7, intRect3, intRect4, n5);
        intRect6->x = a5;
        intRect6->y = a6 + 42;
        intRect6->w = 24;
        intRect6->h = 22;
        intRect5->x = a0;
        intRect5->y = n3;
        intRect5->w = 24;
        intRect5->h = 22;
        DrawMenu2DSprite(a7, intRect5, intRect6, n5);
        int n6 = a0 + 24;
        intRect8->x = a5 + 22;
        intRect8->y = a6;
        intRect8->w = 16;
        intRect8->h = 22;
        intRect7->x = n6;
        intRect7->y = a1;
        intRect7->w = fptosi2;
        intRect7->h = 22;
        DrawMenu2DSprite(a7, intRect7, intRect8, n5);
        intRect10->x = a5 + 22;
        intRect10->y = a6 + 22;
        intRect10->w = 16;
        intRect10->h = 20;
        intRect9->x = n6;
        intRect9->y = n2;
        intRect9->w = fptosi2;
        intRect9->h = n;
        DrawMenu2DSprite(a7, intRect9, intRect10, n5);
        intRect12->x = a5 + 22;
        intRect12->y = a6 + 42;
        intRect12->w = 16;
        intRect12->h = 22;
        intRect11->x = n6;
        intRect11->y = n3;
        intRect11->w = fptosi2;
        intRect11->h = 22;
        DrawMenu2DSprite(a7, intRect11, intRect12, n5);
        int n7 = n6 + fptosi2;
        intRect14->x = a5 + 38;
        intRect14->y = a6;
        intRect14->w = 24;
        intRect14->h = 22;
        intRect13->x = n7;
        intRect13->y = a1;
        intRect13->w = 24;
        intRect13->h = 22;
        DrawMenu2DSprite(a7, intRect13, intRect14, n5);
        intRect16->x = a5 + 38;
        intRect16->y = a6 + 22;
        intRect16->w = 24;
        intRect16->h = 20;
        intRect15->x = n7;
        intRect15->y = n2;
        intRect15->w = 24;
        intRect15->h = n;
        DrawMenu2DSprite(a7, intRect15, intRect16, n5);
        intRect18->x = a5 + 38;
        intRect18->y = a6 + 42;
        intRect18->w = 24;
        intRect18->h = 22;
        intRect17->x = n7;
        intRect17->y = n3;
        intRect17->w = 24;
        intRect17->h = 22;
        DrawMenu2DSprite(a7, intRect17, intRect18, n5);
    }

    // DrawObjectVibe(int, int, CTexture *, CRect<i>, unsigned char, int): it calls cosf, sinf, fptosi,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x216d90, "DrawObjectVibe__FiiP8CTexture8CRect<i>Uci", void, DrawObjectVibe, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        *Pointer<Quad>(intRect.address) = *Pointer<Quad>(a3);
        Float f2 = Float(a0) + 7.0f * cosf(0.08055366f * Float(world().cursorVibeCnt));
        Float f3 = Float(a1) + 5.0f * sinf(0.116355285f * Float(world().cursorVibeCnt));
        int h = intRect->h;
        int w = intRect->w;
        intRect2->x = fptosi(f2);
        intRect2->y = fptosi(f3);
        intRect2->w = w;
        intRect2->h = h;
        DrawMenu2DSprite2(a2, intRect2, intRect, a4, a4, a4, a5);
    }
}
