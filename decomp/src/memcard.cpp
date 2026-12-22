// The memory card's steps (CMemoryCardAccess), one a frame: the type search (SearchMcType: sceMcGetInfo, its result,
// whether the card's format changed since the search began) and the save directory's creation (MakeDir). What they
// keep across frames (the format at the search's start; the directory's file being written, and its flag) left
// guest RAM for the native world (world.h: mc...); these routines are its only readers and writers.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kMemset = 0x103568, kMcGetInfo = 0x11e840, kMcSync = 0x11e700;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
    }

    // int CMemoryCardAccess::SearchMcType(): the port's card info (this + 0x4D4 + port * 36: present, type, free,
    // formatted, changed, ..., the result at +0x20). Even steps clear it and ask sceMcGetInfo (the step + 1, or + 2
    // when it refuses); odd steps wait for it (sceMcSync(1)) and read it (a failure below -10: no card). From step 2
    // on with a formatted card present, or from step 16 on anyway, it answers 1 with +0xC set: 1 when the card was
    // unformatted at the start and is now formatted, -1 the other way, else 0. 0 while still searching.
    DC_FUNCTION(0x213df0, "SearchMcType__17CMemoryCardAccessFv", int, CMemoryCardAccess_SearchMcType, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x40> frame;
        World &w = world();
        Pointer<MemoryCardInfo> memoryCardInfo(self.address + self->port * 36 + 1236);
        if (!self->step)
            w.mcWasFormatted = memoryCardInfo->formatted;
        int step = self->step;
        int i = step & 1;
        if (step < 0 && i)
            i -= 2;
        if (i != 1)
        {
            if (!i)
            {
                memset(memoryCardInfo.address, 0, 4);
                int sceMcGetInfo2 = sceMcGetInfo(self->port, 1, memoryCardInfo.address + 4, memoryCardInfo.address + 24, memoryCardInfo.address + 8);
                self->step += sceMcGetInfo2 ? 2 : 1;
            }
        }
        else if (sceMcSync(1, frame + 0x38, frame + 0x3c))
        {
            if (Pointer<McSyncCommand>(frame + 0x38)->command != 1)
                sceMcSync(1, 0, 0);
            else
            {
                memoryCardInfo->present = 1;
                memoryCardInfo->result = Pointer<McSyncResult>(frame + 0x3c)->result;
                int result = Pointer<McSyncResult>(frame + 0x3c)->result;
                if (result == -2)
                    memoryCardInfo->formatted = 0;
                else if (result == -1)
                    memoryCardInfo->formatted = 1;
                else if (result && result < -10)
                    memoryCardInfo->present = 0;
                self->step++;
                int step2 = self->step;
                if (step2 >= 2 && memoryCardInfo->present)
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
                if (step2 >= 16)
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

    namespace
    {
        constexpr uint32_t kMcChdir = 0x11e300, kMcMkdir = 0x11eae8, kMcOpen = 0x11e218, kMcWrite = 0x11e5c0,
                           kMcClose = 0x11e338, kMcFlush = 0x11ed38, kStrcpy = 0x105568, kStrcat = 0x1052f0,
                           kPrintf = 0x104698;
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
        int step, n, n2, n3, n4, n5, n6, n7, n8, mcDirFile;
        int mcDirFile2, n9, mcDirFile3;
        *Pointer<uint32_t>(frame + 0xa8) = 0;
        if (!w.mcDirStarted)
        {
            w.mcDirFile = -1;
            w.mcDirStarted = 1;
        }
        step = self->step;
        if (uint32_t(step) < 22)
        {
            jumpTable();
            switch (step)
            {
            case 0:
                if (!at_11e300(self->port, 1, self.address + 60))
                    goto L1;
                break;
            case 1:
                // Not there (the chdir's -4): made; any other answer waits.
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8) || *Pointer<uint32_t>(frame + 0xac) != 11)
                    goto L2;
                if (int(*Pointer<uint32_t>(frame + 0xa8)) >= 0)
                {
                    strcpy(frame + 0x20, self.address + 60);
                    strcat(frame + 0x20, 0x29e640);
                    if (!sceMcChdir(self->port, 1, frame + 0x20, self.address + 124))
                        goto L1;
                }
                break;
            case 2:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 12)
                    n = 1;
                else
                    n = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    *Pointer<uint32_t>(frame + 0xac) = sceMcOpen(self->port, 1, self.address + 60, 514);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                break;
            case 3:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n2 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 2)
                    n2 = 1;
                else
                    n2 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n2)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    self->fd = *Pointer<uint32_t>(frame + 0xa8);
                    self->doneBytes = 0;
                    self->totalBytes = 64;
                    memset(0x1da0840, 0, 64);
                    *Pointer<uint8_t>(0x1da0851) = 1;
                    if (!sceMcWrite(self->fd, 0x1da0840, self->totalBytes))
                        goto L1;
                    break;
                }
                break;
            case 4:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n3 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 6)
                    n3 = 1;
                else
                    n3 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n3)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    self->doneBytes += *Pointer<uint32_t>(frame + 0xa8);
                    printf(int(0x29e6f0), int(self->totalBytes));
                    if (int(self->doneBytes) < int(self->totalBytes))
                        goto L2;
                    if (!sceMcClose(self->fd))
                        goto L1;
                    break;
                }
                break;
            case 5:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n4 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 3)
                    n4 = 1;
                else
                    n4 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n4)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    if (!sceMcOpen(self->port, 1, 0x29e700, 514))
                    {
                        w.mcDirFile = -1;
                        goto L1;
                    }
                    break;
                }
                break;
            case 6:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n5 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 2)
                    n5 = 1;
                else
                    n5 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n5)
                {
                case 0:
                    goto L2;
                case 1:
                    printf(int(0x29e710), int(*Pointer<uint32_t>(frame + 0xa8)));
                    break;
                default:
                    self->fd = *Pointer<uint32_t>(frame + 0xa8);
                    self->doneBytes = 0;
                    self->totalBytes = 964;
                    if (!sceMcWrite(self->fd, self.address + 236, self->totalBytes))
                        goto L1;
                    break;
                }
                break;
            case 7:
            case 11:
            case 15:
            case 19:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n6 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 6)
                    n6 = 1;
                else
                    n6 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n6)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    self->doneBytes += *Pointer<uint32_t>(frame + 0xa8);
                    if (int(self->doneBytes) < int(self->totalBytes))
                        goto L2;
                    if (!sceMcFlush(self->fd))
                        goto L1;
                    break;
                }
                break;
            case 8:
            case 12:
            case 16:
            case 20:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n7 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 10)
                    n7 = 1;
                else
                    n7 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n7)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    *Pointer<uint32_t>(frame + 0xac) = sceMcClose(self->fd);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                break;
            case 10:
            case 14:
            case 18:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n8 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 2)
                    n8 = 1;
                else
                    n8 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n8)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    self->fd = *Pointer<uint32_t>(frame + 0xa8);
                    self->doneBytes = 0;
                    mcDirFile = w.mcDirFile;
                    self->totalBytes = self->files[mcDirFile].size;
                    mcDirFile2 = w.mcDirFile;
                    *Pointer<uint32_t>(frame + 0xac) = sceMcWrite(self->fd, self->files[mcDirFile2].data, self->totalBytes);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                break;
            default:
                if (!sceMcSync(1, frame + 0xac, frame + 0xa8))
                    n9 = 0;
                else if (*Pointer<uint32_t>(frame + 0xac) != 3)
                    n9 = 1;
                else
                    n9 = int(*Pointer<uint32_t>(frame + 0xa8)) >= 0 ? 2 : 1;
                switch (n9)
                {
                case 0:
                    goto L2;
                case 1:
                    break;
                default:
                    // The next file, or done after the third.
                    w.mcDirFile++;
                    mcDirFile3 = w.mcDirFile;
                    if (mcDirFile3 >= 3)
                        return 1;
                    *Pointer<uint32_t>(frame + 0xac) = sceMcOpen(self->port, 1, self->files[mcDirFile3].name, 515);
                    if (!*Pointer<uint32_t>(frame + 0xac))
                        goto L1;
                    break;
                }
                break;
            }
            return -1;
        L1:
            self->step++;
        }
    L2:
        return 0;
    }

    // void CMemoryCardAccess::Initialize(): the memory card access set up.
    DC_FUNCTION(0x2135d0, "Initialize__17CMemoryCardAccessFv", void, CMemoryCardAccess_Initialize, (Pointer<CMemoryCardAccess> self))
    {
        int menuLangFlag = GetMenuLangFlag();
        if (menuLangFlag != 1 && !menuLangFlag)
            strcpy(self.address + 60, 0x29e4d0);
        else
            strcpy(self.address + 60, 0x29e4f0);
        strcpy(self.address + 92, 0x29e508);
        for (int i = 0; turn(i < 64); i++)
            *Pointer<uint8_t>(i + self.address + 124) = 0;
        self->port = 0;
        self->fileNo = 0;
        self->fd = -1;
        memset(self.address + 8, 0, 20);
        CMemoryCardAccess_SetVersion(self, 0x29e520);
        self->funcNo = 1;
        self->wordE0 = 61;
        self->step = 0;
        self->saveImage = 0;
        self->readBuffer = 0;
        self->infoBuffer = 0;
        self->wordCC = 0x1d9ef80;
        self->doneBytes = 0;
        self->totalBytes = 0;
        memset(self.address + 1236, 0, 72);
        memset(self.address + 1308, 0, 672);
        memset(self.address + 1200, 0, 36);
        self->cardInfo0 = 1;
        self->cardInfo1 = 1;
        printf(int(0x29e530), int(0x131c0));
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
        int port = self->port;
        Pointer<MemoryCardInfo> memoryCardInfo(self.address + port * 36 + 1236);
        int step = self->step;
        if (step == 3)
        {
            if (sceMcSync(1, frame + 0x178, frame + 0x17c))
            {
                int command = Pointer<McSyncCommand>(frame + 0x178)->command;
                if (command != 13 || (command == 13 && int(Pointer<McSyncResult>(frame + 0x17c)->result) < 0))
                    return -1;
                memoryCardInfo->dirEntries = Pointer<McSyncResult>(frame + 0x17c)->result;
                return 1;
            }
        }
        else if (step != 2)
        {
            if (step != 1)
            {
                if (!step)
                {
                    strcpy(frame + 0x30, self.address + 60);
                    strcpy(frame + 0x70, 0x29e640);
                    strcat(frame + 0x70, self.address + 60);
                    InitSaveFileInfoTbl();
                    memoryCardInfo->gameDirFound = 0;
                    self->step++;
                }
            }
            else
            {
                strcpy(frame + 0xb0, 0x29e640);
                strcat(frame + 0xb0, self.address + 60);
                if (sceMcChdir(self->port, 1, frame + 0xb0, self.address + 124))
                    return -1;
                self->step++;
            }
        }
        else if (sceMcSync(1, frame + 0x178, frame + 0x17c))
        {
            if (Pointer<McSyncCommand>(frame + 0x178)->command != 12)
                return -1;
            int result = Pointer<McSyncResult>(frame + 0x17c)->result;
            if (result < 0)
            {
                if (result == -4 || result == -2)
                    return 1;
                if (result < -9)
                    return -1;
            }
            memoryCardInfo->gameDirFound = 1;
            Pointer<McSyncResult>(frame + 0x17c)->result = 0;
            strcpy(frame + 0x130, self.address + 92);
            strcat(frame + 0x130, 0x29e648);
            if (sceMcGetDir(self->port, 1, frame + 0x130, 0, 15, 0x1d9ef80))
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
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        int i7 = 0x293dc0;
        int i8 = frame + 0x90;
        int i9 = 3;
        do
        {
            Quad quad3 = *Pointer<Quad>(i7);
            i7 += 16;
            i9--;
            *Pointer<Quad>(i8) = quad3;
            i8 += 16;
        } while (turn(i9 > 0));
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x293df0);
        memset(self.address + 236, 0, 964);
        strcpy(self.address + 236, 0x29e5d8);
        strcpy(self.address + 428, 0x29e5e0);
        self->iconOffsLF = 20;
        self->iconTransRate = 96;
        memcpy(self.address + 252, frame + 0x20, 16);
        memcpy(self.address + 316, frame + 0x60, 16);
        memcpy(self.address + 364, frame + 0x90, 16);
        memcpy(self.address + 412, frame + 0xc0, 16);
        strcpy(self.address + 496, self->files[0].name);
        strcpy(self.address + 560, self->files[1].name);
        return strcpy(self.address + 624, self->files[2].name);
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
        Pointer<McSyncResult>(frame + 0x1b8)->result = 0;
        sceMcChdir(self->port, 1, 0x29e640, 0);
        sceMcSync(0, frame + 0x1bc, frame + 0x1b8);
        sceMcOpen(self->port, 1, 0x29e660, 514);
        sceMcSync(0, frame + 0x1bc, frame + 0x1b8);
        self->fd = Pointer<McSyncResult>(frame + 0x1b8)->result;
        sceMcWrite(self->fd, frame + 0x20, 0x76f800);
        sceMcSync(0, frame + 0x1bc, frame + 0x1b8);
        sceMcFlush(self->fd);
        sceMcSync(0, frame + 0x1bc, frame + 0x1b8);
        sceMcClose(self->fd);
        sceMcSync(0, frame + 0x1bc, frame + 0x1b8);
        return 1;
    }

    // CMemoryCardAccess::Convert(): it calls sceMcChdir, sceMcSync, printf, CMemoryCardAccess::MakeDir, strcpy, strcat,
    // sprintf, sceMcOpen and others.
    DC_FUNCTION(0x2149e0, "Convert__17CMemoryCardAccessFv", int, CMemoryCardAccess_Convert, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x19150> frame;
        sceMcChdir(self->port, 1, 0x29e640, 0x29e668);
        sceMcSync(0, frame + 0x4c, frame + 0x48);
        printf(int(0x29e670));
        do
        {
        } while (turn(!CMemoryCardAccess_MakeDir(self)));
        printf(int(0x29e680));
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return 1;
            loopTurned();
            strcpy(frame + 0x50, 2746000);
            strcat(frame + 0x50, self.address + 92);
            strcat(frame + 0x50, 0x29e6a8);
            int n = frame + 0x50;
            sprintf(n, n, i);
            strcpy(frame + 0xd0, 0x29e6b0);
            strcat(frame + 0xd0, self.address + 92);
            strcat(frame + 0xd0, 0x29e6a8);
            int n2 = frame + 0xd0;
            sprintf(n2, n2, i);
            if (!sceMcOpen(self->port, 1, frame + 0x50, 1))
            {
                sceMcSync(0, frame + 0x4c, frame + 0x48);
                int command = Pointer<McSyncCommand>(frame + 0x4c)->command;
                if (command == 2 && (command != 2 || int(Pointer<McSyncResult>(frame + 0x48)->result) >= 0))
                {
                    int result = Pointer<McSyncResult>(frame + 0x48)->result;
                    printf(int(0x29e6c8), int(frame + 0x50));
                    memset(self->readBuffer, 0, 0x136e7);
                    sceMcRead(result, self->readBuffer, 0x136a7);
                    sceMcSync(0, frame + 0x4c, frame + 0x48);
                    sceMcClose(result);
                    sceMcSync(0, frame + 0x4c, frame + 0x48);
                    if (!sceMcOpen(self->port, 1, frame + 0xd0, 514))
                    {
                        sceMcSync(0, frame + 0x4c, frame + 0x48);
                        int command2 = Pointer<McSyncCommand>(frame + 0x4c)->command;
                        if (command2 == 2 && (command2 != 2 || int(Pointer<McSyncResult>(frame + 0x48)->result) >= 0))
                        {
                            int result2 = Pointer<McSyncResult>(frame + 0x48)->result;
                            printf(int(0x29e6c8), int(frame + 0xd0));
                            memset(frame + 0x150, 0, 0x136e7);
                            sceMcWrite(result2, self->readBuffer, 0x136a7);
                            sceMcSync(0, frame + 0x4c, frame + 0x48);
                            sceMcFlush(result2);
                            sceMcSync(0, frame + 0x4c, frame + 0x48);
                            printf(int(0x29e6d8), i);
                            sceMcClose(result2);
                            sceMcSync(0, frame + 0x4c, frame + 0x48);
                        }
                    }
                }
            }
            i++;
        }
    }

    // CMemoryCardAccess::GetSaveFileInfoFromMc(int): it calls strcpy, strcat, sprintf, sceMcOpen, sceMcSync, printf,
    // memset, sceMcRead and others.
    DC_FUNCTION(0x2154a0, "GetSaveFileInfoFromMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_GetSaveFileInfoFromMc, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0x90> frame;
        Pointer<McFileInfo> mcFileInfo;
        int n, i, command, i2, infoBuffer, n2, i3, questDungeon, questDungeon2, n3;
        int result, command2;
        Pointer<CDngStatusData> dngStatus;
        mcFileInfo = Pointer<McFileInfo>(self.address + a1 * 56 + 1308);
        n = self->step - 1;
        i = n & 3;
        if (n < 0 && i)
            i -= 4;
        if (i == 3)
        {
            if (sceMcSync(1, frame + 0x88, frame + 0x8c))
            {
                command = Pointer<McSyncCommand>(frame + 0x88)->command;
                if (command != 3 || (command == 3 && int(Pointer<McSyncResult>(frame + 0x8c)->result) < 0))
                    return -1;
                i2 = 0;
                infoBuffer = self->infoBuffer;
                while (turn(i2 < int(self->totalBytes)))
                {
                    if (!memcmp(infoBuffer, 0x29e508, 9))
                        break;
                    infoBuffer++;
                    i2++;
                }
                n2 = self.address + 8;
                if (int8_t(*Pointer<uint8_t>(infoBuffer)) == 100 && strcmp(CMemoryCardAccess_GetVersion(self), infoBuffer))
                {
                    self->step++;
                    Member(CMemoryCardAccess, errorStep, uint32_t(n2 + 12)) = self->step;
                    Member(CMemoryCardAccess, errorFileNo, uint32_t(n2 + 8)) = a1;
                    Member(CMemoryCardAccess, errorKind, uint32_t(n2)) = 1;
                    return 1;
                }
                if (int(self->doneBytes) < int(self->totalBytes))
                {
                    Member(CMemoryCardAccess, errorKind, uint32_t(n2)) = 3;
                    Member(CMemoryCardAccess, errorFileNo, uint32_t(n2 + 8)) = self->fileNo;
                    self->step++;
                    printf(int(0x29e7c0));
                    return 1;
                }
                mcFileInfo->used = 1;
                mcFileInfo->number = a1 + 1;
                memcpy(mcFileInfo.address + 8, CSaveData_GetCharaName(self->infoBuffer, 0), 32);
                mcFileInfo->mapNo = Pointer<CSaveData>(self->infoBuffer)->mapNo;
                mcFileInfo->playTime = Float(CSaveData_GetPlayTime(self->infoBuffer)).bits;
                dngStatus = Pointer<CDngStatusData>(CSaveData_GetDngStatus(self->infoBuffer));
                mcFileInfo->partySize = dngStatus->partySize;
                mcFileInfo->questSum = 0;
                for (i3 = 0; turn(i3 < 6); i3++)
                {
                    questDungeon = CSaveData_QuestDungeon(self->infoBuffer, i3, 0);
                    mcFileInfo->questSum += questDungeon;
                }
                questDungeon2 = CSaveData_QuestDungeon(self->infoBuffer, 6, 0);
                mcFileInfo->questSum += questDungeon2;
                if (int(mcFileInfo->questSum) >= 10000)
                    mcFileInfo->questSum = 9999;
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
                    strcpy(frame + 0x60, self.address + 92);
                    strcat(frame + 0x60, 0x29e6a8);
                    n3 = frame + 0x60;
                    sprintf(n3, n3, a1);
                    if (sceMcOpen(self->port, 1, frame + 0x60, 1))
                        return -1;
                    self->step++;
                }
            }
            else if (sceMcSync(1, frame + 0x88, frame + 0x8c))
            {
                if (Pointer<McSyncCommand>(frame + 0x88)->command != 2)
                    return -1;
                result = Pointer<McSyncResult>(frame + 0x8c)->result;
                if (result < 0)
                {
                    if (result != -4 && result != -2)
                        return -1;
                    printf(int(0x29e788));
                    mcFileInfo->used = 0;
                    self->step += 3;
                    return 1;
                }
                self->fd = result;
                self->doneBytes = 0;
                self->totalBytes = 0x136a7;
                self->waitCount = 0;
                memset(self->infoBuffer, 0, self->totalBytes);
                if (sceMcRead(self->fd, self->infoBuffer, self->totalBytes))
                    return -1;
                self->step++;
            }
        }
        else if (sceMcSync(1, frame + 0x88, frame + 0x8c))
        {
            command2 = Pointer<McSyncCommand>(frame + 0x88)->command;
            if (command2 != 5 || (command2 == 5 && int(Pointer<McSyncResult>(frame + 0x8c)->result) < 0))
                return -1;
            if (int(self->doneBytes) < int(self->totalBytes))
            {
                self->waitCount++;
                if (int(self->waitCount) >= 101)
                {
                    printf(int(0x29e7a0));
                    if (sceMcClose(self->fd))
                        return -1;
                    self->step++;
                    goto L1;
                }
            }
            self->doneBytes += Pointer<McSyncResult>(frame + 0x8c)->result;
            if (int(self->doneBytes) >= int(self->totalBytes))
            {
                if (sceMcClose(self->fd))
                    return -1;
                self->step++;
            }
        }
    L1:
        return 0;
    }

    // CMemoryCardAccess::DeleteFile(int): it calls sprintf, printf, sceMcDelete, sceMcSync.
    DC_FUNCTION(0x216820, "DeleteFile__17CMemoryCardAccessFi", int, CMemoryCardAccess_DeleteFile, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0x70> frame;
        int step = self->step;
        if (step != 1)
        {
            if (!step)
            {
                int i = 0x293e00;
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
                int n = frame + 0x20;
                sprintf(n, n, a1);
                printf(int(0x29e888), int(frame + 0x20));
                if (!sceMcDelete(self->port, 1, frame + 0x20))
                    self->step++;
                else
                    sceMcSync(1, 0, 0);
            }
        }
        else if (sceMcSync(1, frame + 0x6c, frame + 0x68) && Pointer<McSyncCommand>(frame + 0x6c)->command == 15)
        {
            if (int(Pointer<McSyncResult>(frame + 0x68)->result) >= 0)
                return 1;
            self->waitCount++;
            if (int(self->waitCount) >= 121)
            {
                printf(int(0x29e898));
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
        switch (int(*Pointer<uint32_t>((funcNo << 2) + 0x29e8b0)))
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
        int n = self.address + 8;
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
                            printf(int(0x29e8f0), a1);
                            Member(CMemoryCardAccess, errorKind, uint32_t(n)) = 6;
                        }
                    }
                    else
                    {
                        printf(int(0x29e900), a1);
                        Member(CMemoryCardAccess, errorKind, uint32_t(n)) = 4;
                    }
                }
                else
                    printf(int(0x29e930), a1);
            }
            else
                printf(int(0x29e950), a1);
        }
        else
            printf(int(0x29e970), a1);
        if (a1 < -10)
        {
            Member(CMemoryCardAccess, errorKind, uint32_t(n)) = 7;
            printf(int(0x29e980), a1);
        }
        if (a1 >= 0)
            return;
        printf(int(0x29e9b0), a1);
        Member(CMemoryCardAccess, errorFuncNo, uint32_t(n + 4)) = CMemoryCardAccess_GetFuncNo(self);
        Member(CMemoryCardAccess, errorStep, uint32_t(n + 12)) = self->step;
        printf(int(0x29e9c0), int(Member(CMemoryCardAccess, errorFuncNo, uint32_t(n + 4))));
        printf(int(0x29e9d0), int(Member(CMemoryCardAccess, errorStep, uint32_t(n + 12))));
        Member(CMemoryCardAccess, errorFileNo, uint32_t(n + 8)) = self->fileNo;
    }

    // CMemoryCardAccess::DmySync(): it calls sceMcSync.
    DC_FUNCTION(0x216bf0, "DmySync__17CMemoryCardAccessFv", void, CMemoryCardAccess_DmySync, (int self))
    {
        Frame<0x20> frame;
        int sceMcSync2 = 0;
        for (;;)
        {
            if (sceMcSync2)
                return;
            loopTurned();
            sceMcSync2 = sceMcSync(0, frame + 0x18, frame + 0x1c);
        }
    }

    // CMemoryCardAccess::McUnFormatForDebug(): it calls sceMcUnformat, sceMcSync, printf.
    DC_FUNCTION(0x216c40, "McUnFormatForDebug__17CMemoryCardAccessFv", int, CMemoryCardAccess_McUnFormatForDebug, (Pointer<CMemoryCardAccess> self))
    {
        Frame<0x30> frame;
        int step = self->step;
        if (step != 1)
        {
            if (!step)
            {
                Pointer<McSyncCommand>(frame + 0x24)->command = sceMcUnformat(self->port, 1);
                if (!Pointer<McSyncCommand>(frame + 0x24)->command)
                    self->step++;
                else
                {
                    sceMcSync(1, frame + 0x24, frame + 0x2c);
                    printf(int(0x29e9e0));
                }
            }
        }
        else
        {
            Pointer<McSyncCommand>(frame + 0x24)->command = sceMcSync(1, frame + 0x28, frame + 0x2c);
            if (Pointer<McSyncCommand>(frame + 0x24)->command)
            {
                int command = Pointer<McSyncCommand>(frame + 0x28)->command;
                if (command == 17 && (command != 17 || int(Pointer<McSyncResult>(frame + 0x2c)->result) >= 0))
                {
                    int port = self->port;
                    *Pointer<uint32_t>(port * 36 + self.address + 1244) = 0;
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
        int n = frame + 0x10;
        Float y = asFloat(a3->y);
        Float width = asFloat(a3->width);
        Float height = asFloat(a3->height);
        *Pointer<uint32_t>(n) = a3->x;
        *Pointer<uint32_t>(n + 4) = y.bits;
        *Pointer<uint32_t>(n + 8) = width.bits;
        *Pointer<uint32_t>(n + 12) = height.bits;
        int n2 = *Pointer<uint32_t>(frame + 0x1c);
        int n3 = *Pointer<uint32_t>(frame + 0x18);
        int n4 = *Pointer<uint32_t>(frame + 0x14);
        Pointer<IntRect>(frame + 0x20)->x = *Pointer<uint32_t>(frame + 0x10);
        Member(IntRect, y, frame + 0x24) = n4;
        Member(IntRect, w, frame + 0x28) = n3;
        Member(IntRect, h, frame + 0x2c) = n2;
        DrawObjectVibe(a0, a1, a2, frame + 0x20, a4, a5);
    }

    // DrawMenuObjectVibe(int, int, int, int): it calls CTextureManager::GetTexture, DrawObjectVibe.
    DC_FUNCTION(0x216f40, "DrawMenuObjectVibe__Fiiii", void, DrawMenuObjectVibe, (int a0, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29e9f0, -1);
        Pointer<IntRect>(frame + 0x60)->x = a3;
        Member(IntRect, y, frame + 0x64) = Float(Float::raw(0x28)).bits;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x6c) = Float(Float::raw(0x20)).bits;
        if (a2)
            DrawObjectVibe(a0 + 5, a1 + 3, texture2, frame + 0x60, 0, 100);
        DrawObjectVibe(a0, a1, texture2, frame + 0x60, 128, 128);
    }

    // DrawMenuHelpWindow(CTexture *, int, int, int, float, float, int): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x217010, "DrawMenuHelpWindow__FP8CTextureiiiffi", void, DrawMenuHelpWindow, (int a0, int a1, int a2, int a3, Float a4, Float a5, int a6))
    {
        Frame<0x1b0> frame;
        int n;
        if (!a1)
            n = 24;
        else if (a1 == 1)
            n = 0;
        else
            n = 48;
        Float f = 24.0f * a4;
        Float f2 = 24.0f * a5;
        int n2 = a3 + 24;
        int fptosi2 = fptosi(Float(n2) + f2);
        if (!a0)
            return;
        Pointer<IntRect>(frame + 0xa0)->x = n;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x90)->x = a2;
        Member(IntRect, y, frame + 0x94) = a3;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x18)).bits;
        DrawMenu2DSprite(a0, frame + 0x90, frame + 0xa0, a6);
        Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x18)).bits;
        Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0x18)).bits;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0xb0)->x = a2;
        Member(IntRect, y, frame + 0xb4) = n2;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xbc) = fptosi(f2);
        DrawMenu2DSprite(a0, frame + 0xb0, frame + 0xc0, a6);
        Pointer<IntRect>(frame + 0xe0)->x = Float(Float::raw(0x18)).bits;
        Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0x30)).bits;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0xd0)->x = a2;
        Member(IntRect, y, frame + 0xd4) = fptosi2;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x18)).bits;
        DrawMenu2DSprite(a0, frame + 0xd0, frame + 0xe0, a6);
        int n3 = a2 + 24;
        Pointer<IntRect>(frame + 0x100)->x = Float(Float::raw(0x30)).bits;
        Member(IntRect, y, frame + 0x104) = 0;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0xf0)->x = n3;
        Member(IntRect, y, frame + 0xf4) = a3;
        Member(IntRect, w, frame + 0xf8) = fptosi(f);
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x18)).bits;
        DrawMenu2DSprite(a0, frame + 0xf0, frame + 0x100, a6);
        Pointer<IntRect>(frame + 0x120)->x = Float(Float::raw(0x30)).bits;
        Member(IntRect, y, frame + 0x124) = Float(Float::raw(0x18)).bits;
        Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x110)->x = n3;
        Member(IntRect, y, frame + 0x114) = n2;
        Member(IntRect, w, frame + 0x118) = fptosi(f);
        Member(IntRect, h, frame + 0x11c) = fptosi(f2);
        DrawMenu2DSprite(a0, frame + 0x110, frame + 0x120, a6);
        Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x30)).bits;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x30)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x130)->x = n3;
        Member(IntRect, y, frame + 0x134) = fptosi2;
        Member(IntRect, w, frame + 0x138) = fptosi(f);
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x18)).bits;
        DrawMenu2DSprite(a0, frame + 0x130, frame + 0x140, a6);
        int fptosi3 = fptosi(Float(n3) + f);
        Pointer<IntRect>(frame + 0x160)->x = Float(Float::raw(0x48)).bits;
        Member(IntRect, y, frame + 0x164) = 0;
        Member(IntRect, w, frame + 0x168) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x150)->x = fptosi3;
        Member(IntRect, y, frame + 0x154) = a3;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x18)).bits;
        DrawMenu2DSprite(a0, frame + 0x150, frame + 0x160, a6);
        Pointer<IntRect>(frame + 0x180)->x = Float(Float::raw(0x48)).bits;
        Member(IntRect, y, frame + 0x184) = Float(Float::raw(0x18)).bits;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x170)->x = fptosi3;
        Member(IntRect, y, frame + 0x174) = n2;
        Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x17c) = fptosi(f2);
        DrawMenu2DSprite(a0, frame + 0x170, frame + 0x180, a6);
        Pointer<IntRect>(frame + 0x1a0)->x = Float(Float::raw(0x48)).bits;
        Member(IntRect, y, frame + 0x1a4) = Float(Float::raw(0x30)).bits;
        Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1ac) = Float(Float::raw(0x18)).bits;
        Pointer<IntRect>(frame + 0x190)->x = fptosi3;
        Member(IntRect, y, frame + 0x194) = fptosi2;
        Member(IntRect, w, frame + 0x198) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x18)).bits;
        DrawMenu2DSprite(a0, frame + 0x190, frame + 0x1a0, a6);
    }

    // MenuHelpWinDraw(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x2173a0, "MenuHelpWinDraw__FiiffiiiP8CTexture", void, MenuHelpWinDraw2, (int a0, int a1, Float a2, Float a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x1e0> frame;
        int fptosi2 = fptosi(16.0f * a2);
        int fptosi3 = fptosi(22.0f * a3);
        uint32_t n = fptosi3;
        int n2 = a1 + 22;
        int n3 = n2 + fptosi3;
        if (!a7)
            return;
        Pointer<IntRect>(frame + 0xd0)->x = a5;
        Member(IntRect, y, frame + 0xd4) = a6;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0xc0)->x = a0;
        Member(IntRect, y, frame + 0xc4) = a1;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x16)).bits;
        int n4 = a4 * 5;
        int n5 = (n4 * 20) >> 7;
        DrawMenu2DSprite(a7, frame + 0xc0, frame + 0xd0, n5);
        Pointer<IntRect>(frame + 0xf0)->x = a5;
        Member(IntRect, y, frame + 0xf4) = a6 + 22;
        Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0xe0)->x = a0;
        Member(IntRect, y, frame + 0xe4) = n2;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xec) = n;
        DrawMenu2DSprite(a7, frame + 0xe0, frame + 0xf0, n5);
        Pointer<IntRect>(frame + 0x110)->x = a5;
        Member(IntRect, y, frame + 0x114) = a6 + 42;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x100)->x = a0;
        Member(IntRect, y, frame + 0x104) = n3;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x100, frame + 0x110, n5);
        int n6 = a0 + 24;
        Pointer<IntRect>(frame + 0x130)->x = a5 + 22;
        Member(IntRect, y, frame + 0x134) = a6;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x120)->x = n6;
        Member(IntRect, y, frame + 0x124) = a1;
        Member(IntRect, w, frame + 0x128) = fptosi2;
        Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x120, frame + 0x130, n5);
        Pointer<IntRect>(frame + 0x150)->x = a5 + 22;
        Member(IntRect, y, frame + 0x154) = a6 + 22;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0x140)->x = n6;
        Member(IntRect, y, frame + 0x144) = n2;
        Member(IntRect, w, frame + 0x148) = fptosi2;
        Member(IntRect, h, frame + 0x14c) = n;
        DrawMenu2DSprite(a7, frame + 0x140, frame + 0x150, n5);
        Pointer<IntRect>(frame + 0x170)->x = a5 + 22;
        Member(IntRect, y, frame + 0x174) = a6 + 42;
        Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x160)->x = n6;
        Member(IntRect, y, frame + 0x164) = n3;
        Member(IntRect, w, frame + 0x168) = fptosi2;
        Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x160, frame + 0x170, n5);
        int n7 = n6 + fptosi2;
        Pointer<IntRect>(frame + 0x190)->x = a5 + 38;
        Member(IntRect, y, frame + 0x194) = a6;
        Member(IntRect, w, frame + 0x198) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x180)->x = n7;
        Member(IntRect, y, frame + 0x184) = a1;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x180, frame + 0x190, n5);
        Pointer<IntRect>(frame + 0x1b0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1b4) = a6 + 22;
        Member(IntRect, w, frame + 0x1b8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1bc) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0x1a0)->x = n7;
        Member(IntRect, y, frame + 0x1a4) = n2;
        Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1ac) = n;
        DrawMenu2DSprite(a7, frame + 0x1a0, frame + 0x1b0, n5);
        Pointer<IntRect>(frame + 0x1d0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1d4) = a6 + 42;
        Member(IntRect, w, frame + 0x1d8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1dc) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x1c0)->x = n7;
        Member(IntRect, y, frame + 0x1c4) = n3;
        Member(IntRect, w, frame + 0x1c8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1cc) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x1c0, frame + 0x1d0, n5);
    }

    // DrawObjectVibe(int, int, CTexture *, CRect<i>, unsigned char, int): it calls cosf, sinf, fptosi,
    // DrawMenu2DSprite.
    DC_FUNCTION(0x216d90, "DrawObjectVibe__FiiP8CTexture8CRect<i>Uci", void, DrawObjectVibe, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x90> frame;
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(a3);
        Float f = Float(a0) + 7.0f * cosf(asFloat(*Pointer<uint32_t>(0x2a19a4)) * Float(int(world().cursorVibeCnt)));
        Float f2 = Float(a1) + 5.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a19a8)) * Float(int(world().cursorVibeCnt)));
        int h = Member(IntRect, h, frame + 0x7c);
        int w = Member(IntRect, w, frame + 0x78);
        Pointer<IntRect>(frame + 0x80)->x = fptosi(f);
        Member(IntRect, y, frame + 0x84) = fptosi(f2);
        Member(IntRect, w, frame + 0x88) = w;
        Member(IntRect, h, frame + 0x8c) = h;
        DrawMenu2DSprite2(a2, frame + 0x80, frame + 0x70, a4, a4, a4, a5);
    }
}
