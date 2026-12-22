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
                at_103568(memoryCardInfo.address, 0, 4);
                int at_11e8402 = at_11e840(self->port, 1, memoryCardInfo.address + 4, memoryCardInfo.address + 24, memoryCardInfo.address + 8);
                self->step += at_11e8402 ? 2 : 1;
            }
        }
        else if (at_11e700(1, frame + 0x38, frame + 0x3c))
        {
            if (Pointer<McSyncCommand>(frame + 0x38)->command != 1)
                at_11e700(1, 0, 0);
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
    DC_ROUTINE(0x214d20, "MakeDir__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto syncArgs = [&] {
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0xac);
            r[6].ud[0] = sx(call.sp() + 0xa8);
        };
        // After sceMcSync: 0 still waiting (return 0), 1 an error (return -1), 2 the command `command` answered.
        const auto synced = [&](uint32_t command) -> int {
            if (r[2].ud[0] == 0)
                return 0;
            r[3].ud[0] = sx(local(0xac));
            r[2].ud[0] = command;
            if (r[3].ud[0] != r[2].ud[0])
                return 1;
            r[2].ud[0] = sx(local(0xa8));
            return sd(r[2].ud[0]) >= 0 ? 2 : 1;
        };
        // The file's 12-byte entry (this + index * 12): r2.
        const auto entry = [&] {
            r[3].ud[0] = sx(static_cast<uint32_t>(w.mcDirFile));
            r[2].ud[0] = sx((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + r[16].uw[0]);
        };
        switch (call.from)
        {
        case 0x214d7c: goto chdir;
        case 0x214d90: goto chdirAsked;
        case 0x214db8: goto chdirSync;
        case 0x214dcc: goto chdirSynced;
        case 0x214e14: goto copied;
        case 0x214e28: goto named;
        case 0x214e40: goto mkdirAsked;
        case 0x214e68: goto mkdirSync;
        case 0x214e7c: goto mkdirSynced;
        case 0x214ecc: goto iconOpened;
        case 0x214efc: goto iconOpenSync;
        case 0x214f10: goto iconOpenSynced;
        case 0x214f70: goto cleared;
        case 0x214f94: goto iconWritten;
        case 0x214fbc: goto iconWriteSync;
        case 0x214fd0: goto iconWriteSynced;
        case 0x21502c: goto iconSaid;
        case 0x21504c: goto iconClosed;
        case 0x215074: goto iconCloseSync;
        case 0x215088: goto iconCloseSynced;
        case 0x2150dc: goto sysOpened;
        case 0x21510c: goto sysOpenSync;
        case 0x215120: goto sysOpenSynced;
        case 0x215160: goto sysOpenSaid;
        case 0x215194: goto sysWritten;
        case 0x2151bc: goto sysWriteSync;
        case 0x2151d0: goto sysWriteSynced;
        case 0x215238: goto sysFlushed;
        case 0x215260: goto sysFlushSync;
        case 0x215274: goto sysFlushSynced;
        case 0x2152b8: goto sysClosed;
        case 0x2152e8: goto fileCloseSync;
        case 0x2152fc: goto fileCloseSynced;
        case 0x215378: goto fileOpened;
        case 0x2153b4: goto fileOpenSync;
        case 0x2153c8: goto fileOpenSynced;
        case 0x215450: goto fileWritten;
        default: break;
        }
        call.open(0xb0, saves);
        r[16] = r[4];
        local(0xa8) = 0;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.mcDirStarted)));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffffu);
            w.mcDirFile = -1;
            r[2].ud[0] = 1;
            w.mcDirStarted = 1;
        }
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
        r[1].ud[0] = r[4].ud[0] < 0x16 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto zero;
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = sx(0x29e730);
            r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
            switch (target)
            {
            case 0x214d7c: goto chdir;
            case 0x214db8: goto chdirSync;
            case 0x214e68: goto mkdirSync;
            case 0x214efc: goto iconOpenSync;
            case 0x214fbc: goto iconWriteSync;
            case 0x215074: goto iconCloseSync;
            case 0x21510c: goto sysOpenSync;
            case 0x2151bc: goto sysWriteSync;
            case 0x215260: goto sysFlushSync;
            case 0x2152e8: goto fileCloseSync;
            case 0x2153b4: goto fileOpenSync;
            default: goto zero; // the table is the ELF's own (.rodata): these eleven
            }
        }

    chdir:
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(r[16].uw[0] + 0x3c);
        if (call.callGuest(8, kMcChdir, 0x214d90))
            return;
    chdirAsked:
        if (r[2].ud[0] == 0)
        {
            goto advance;

        chdirSync:
            syncArgs();
            if (call.callGuest(8, kMcSync, 0x214dcc))
                return;
        chdirSynced:
            // Not there (the chdir's -4): made; any other answer waits.
            if (r[2].ud[0] == 0)
                goto zero;
            r[3].ud[0] = sx(local(0xac));
            r[2].ud[0] = 0xb;
            if (r[3].ud[0] != r[2].ud[0])
                goto zero;
            r[2].ud[0] = sx(local(0xa8));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x20);
                r[5].ud[0] = sx(r[16].uw[0] + 0x3c);
                if (call.callGuest(8, kStrcpy, 0x214e14))
                    return;
            copied:
                r[4].ud[0] = sx(call.sp() + 0x20);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(0x29e640);
                if (call.callGuest(8, kStrcat, 0x214e28))
                    return;
            named:
                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
                r[5].ud[0] = 1;
                r[6].ud[0] = sx(call.sp() + 0x20);
                r[7].ud[0] = sx(r[16].uw[0] + 0x7c);
                if (call.callGuest(8, kMcMkdir, 0x214e40))
                    return;
            mkdirAsked:
                if (r[2].ud[0] == 0)
                {
                    goto advance;

                mkdirSync:
                    syncArgs();
                    if (call.callGuest(8, kMcSync, 0x214e7c))
                        return;
                mkdirSynced:
                    switch (synced(0xc))
                    {
                    case 0: goto zero;
                    case 1: goto fail;
                    default: break;
                    }
                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
                    r[5].ud[0] = 1;
                    r[6].ud[0] = sx(r[16].uw[0] + 0x3c);
                    r[7].ud[0] = 0x202;
                    if (call.callGuest(8, kMcOpen, 0x214ecc))
                        return;
                iconOpened:
                    local(0xac) = r[2].uw[0];
                    r[2].ud[0] = sx(local(0xac));
                    if (r[2].ud[0] == 0)
                    {
                        goto advance;

                    iconOpenSync:
                        syncArgs();
                        if (call.callGuest(8, kMcSync, 0x214f10))
                            return;
                    iconOpenSynced:
                        switch (synced(2))
                        {
                        case 0: goto zero;
                        case 1: goto fail;
                        default: break;
                        }
                        r[2].ud[0] = sx(local(0xa8));
                        DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = r[2].uw[0]; // the descriptor
                        DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = 0;
                        r[6].ud[0] = 0x40;
                        DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]) = 0x40;
                        r[2].ud[0] = 0x1da0000;
                        r[4].ud[0] = sx(0x1da0840);
                        r[5] = r[0];
                        if (call.callGuest(8, kMemset, 0x214f70))
                            return;
                    cleared:
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1da0000;
                        *at(call.ram, 0x1da0851, 1) = 1;
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                        r[2].ud[0] = 0x1da0000;
                        r[5].ud[0] = sx(0x1da0840);
                        r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
                        if (call.callGuest(8, kMcWrite, 0x214f94))
                            return;
                    iconWritten:
                        if (r[2].ud[0] == 0)
                        {
                            goto advance;

                        iconWriteSync:
                            syncArgs();
                            if (call.callGuest(8, kMcSync, 0x214fd0))
                                return;
                        iconWriteSynced:
                            switch (synced(6))
                            {
                            case 0: goto zero;
                            case 1: goto fail;
                            default: break;
                            }
                            r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                            r[2].ud[0] = sx(local(0xa8));
                            DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = r[3].uw[0] + r[2].uw[0];
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = sx(0x29e6f0);
                            r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
                            if (call.callGuest(8, kPrintf, 0x21502c))
                                return;
                        iconSaid:
                            r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                            r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]))) ? 1 : 0;
                            if (r[2].ud[0] != 0)
                                goto zero;
                            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                            if (call.callGuest(8, kMcClose, 0x21504c))
                                return;
                        iconClosed:
                            if (r[2].ud[0] == 0)
                            {
                                goto advance;

                            iconCloseSync:
                                syncArgs();
                                if (call.callGuest(8, kMcSync, 0x215088))
                                    return;
                            iconCloseSynced:
                                switch (synced(3))
                                {
                                case 0: goto zero;
                                case 1: goto fail;
                                default: break;
                                }
                                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
                                r[5].ud[0] = 1;
                                r[2].ud[0] = 0x2a0000;
                                r[6].ud[0] = sx(0x29e700);
                                r[7].ud[0] = 0x202;
                                if (call.callGuest(8, kMcOpen, 0x2150dc))
                                    return;
                            sysOpened:
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sx(0xffffffffu);
                                    w.mcDirFile = -1;
                                    goto advance;

                                sysOpenSync:
                                    syncArgs();
                                    if (call.callGuest(8, kMcSync, 0x215120))
                                        return;
                                sysOpenSynced:
                                    switch (synced(2))
                                    {
                                    case 0: goto zero;
                                    case 1:
                                        r[2].ud[0] = 0x2a0000;
                                        r[4].ud[0] = sx(0x29e710);
                                        r[5].ud[0] = sx(local(0xa8));
                                        if (call.callGuest(8, kPrintf, 0x215160))
                                            return;
                                        goto sysOpenSaid;
                                    default: break;
                                    }
                                    r[2].ud[0] = sx(local(0xa8));
                                    DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = r[2].uw[0];
                                    DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = 0;
                                    r[2].ud[0] = 0x3c4;
                                    DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]) = 0x3c4;
                                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                                    r[5].ud[0] = sx(r[16].uw[0] + 0xec);
                                    r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
                                    if (call.callGuest(8, kMcWrite, 0x215194))
                                        return;
                                sysWritten:
                                    if (r[2].ud[0] == 0)
                                    {
                                        goto advance;
                                    sysOpenSaid:
                                        goto fail;

                                    sysWriteSync:
                                        syncArgs();
                                        if (call.callGuest(8, kMcSync, 0x2151d0))
                                            return;
                                    sysWriteSynced:
                                        switch (synced(6))
                                        {
                                        case 0: goto zero;
                                        case 1: goto fail;
                                        default: break;
                                        }
                                        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                                        r[2].ud[0] = sx(local(0xa8));
                                        DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = r[3].uw[0] + r[2].uw[0];
                                        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                                        r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]))) ? 1 : 0;
                                        if (r[2].ud[0] != 0)
                                            goto zero;
                                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                                        if (call.callGuest(8, kMcFlush, 0x215238))
                                            return;
                                    sysFlushed:
                                        if (r[2].ud[0] == 0)
                                        {
                                            goto advance;

                                        sysFlushSync:
                                            syncArgs();
                                            if (call.callGuest(8, kMcSync, 0x215274))
                                                return;
                                        sysFlushSynced:
                                            switch (synced(0xa))
                                            {
                                            case 0: goto zero;
                                            case 1: goto fail;
                                            default: break;
                                            }
                                            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                                            if (call.callGuest(8, kMcClose, 0x2152b8))
                                                return;
                                        sysClosed:
                                            local(0xac) = r[2].uw[0];
                                            r[2].ud[0] = sx(local(0xac));
                                            if (r[2].ud[0] == 0)
                                            {
                                                goto advance;

                                            fileCloseSync:
                                                syncArgs();
                                                if (call.callGuest(8, kMcSync, 0x2152fc))
                                                    return;
                                            fileCloseSynced:
                                                switch (synced(3))
                                                {
                                                case 0: goto zero;
                                                case 1: goto fail;
                                                default: break;
                                                }
                                                // The next file, or done after the third.
                                                r[2].ud[0] = sx(static_cast<uint32_t>(w.mcDirFile) + 1);
                                                w.mcDirFile = static_cast<int32_t>(r[2].uw[0]);
                                                r[3].ud[0] = sx(static_cast<uint32_t>(w.mcDirFile));
                                                r[1].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                                                if (r[1].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 1;
                                                    goto out;
                                                }
                                                r[2].ud[0] = sx((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + r[16].uw[0]);
                                                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
                                                r[5].ud[0] = 1;
                                                r[6].ud[0] = sx(DC_MEMBER(CMemoryCardAccess, files[0].name, call.ram, r[2].uw[0] + 0x4b0));
                                                r[7].ud[0] = 0x203;
                                                if (call.callGuest(8, kMcOpen, 0x215378))
                                                    return;
                                            fileOpened:
                                                local(0xac) = r[2].uw[0];
                                                r[2].ud[0] = sx(local(0xac));
                                                if (r[2].ud[0] == 0)
                                                {
                                                    goto advance;

                                                fileOpenSync:
                                                    syncArgs();
                                                    if (call.callGuest(8, kMcSync, 0x2153c8))
                                                        return;
                                                fileOpenSynced:
                                                    switch (synced(2))
                                                    {
                                                    case 0: goto zero;
                                                    case 1: goto fail;
                                                    default: break;
                                                    }
                                                    r[2].ud[0] = sx(local(0xa8));
                                                    DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = r[2].uw[0];
                                                    DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = 0;
                                                    entry();
                                                    r[2].ud[0] = sx(DC_MEMBER(CMemoryCardAccess, files[0].size, call.ram, r[2].uw[0] + 0x4b8));
                                                    DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]) = r[2].uw[0];
                                                    entry();
                                                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                                                    r[5].ud[0] = sx(DC_MEMBER(CMemoryCardAccess, files[0].data, call.ram, r[2].uw[0] + 0x4b4));
                                                    r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
                                                    if (call.callGuest(8, kMcWrite, 0x215450))
                                                        return;
                                                fileWritten:
                                                    local(0xac) = r[2].uw[0];
                                                    r[2].ud[0] = sx(local(0xac));
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        // fall through to the next step

                                                    advance:
                                                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                                                        r[2].ud[0] = sx(r[2].uw[0] + 1);
                                                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                                                    zero:
                                                        r[2] = r[0];
                                                        goto out;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    fail:
        r[2].ud[0] = sx(0xffffffffu);
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x214d20, 0x214d7c, 0x214d90, 0x214db8, 0x214dcc, 0x214e14, 0x214e28, 0x214e40, 0x214e68, 0x214e7c,
        0x214ecc, 0x214efc, 0x214f10, 0x214f70, 0x214f94, 0x214fbc, 0x214fd0, 0x21502c, 0x21504c, 0x215074, 0x215088,
        0x2150dc, 0x21510c, 0x215120, 0x215160, 0x215194, 0x2151bc, 0x2151d0, 0x215238, 0x215260, 0x215274, 0x2152b8,
        0x2152e8, 0x2152fc, 0x215378, 0x2153b4, 0x2153c8, 0x215450);

    // void CMemoryCardAccess::Initialize(): the memory card access set up.
    DC_FUNCTION(0x2135d0, "Initialize__17CMemoryCardAccessFv", int, CMemoryCardAccess_Initialize, (Pointer<CMemoryCardAccess> self))
    {
        int menuLangFlag = GetMenuLangFlag();
        at_105568(self.address + 60);
        at_105568(self.address + 92);
        for (int i = 0; turn(i < 64); i++)
            *Pointer<uint8_t>(i + self.address + 124) = 0;
        self->port = 0;
        self->fileNo = 0;
        self->fd = -1;
        at_103568(self.address + 8, 0, 20);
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
        at_103568(self.address + 1236, 0, 72);
        at_103568(self.address + 1308, 0, 672);
        at_103568(self.address + 1200, 0, 36);
        self->cardInfo0 = 1;
        self->cardInfo1 = 1;
        return at_104698(0x29e530);
    }

    // void CMemoryCardAccess::SetFuncNo(int): the next card operation set.
    DC_FUNCTION(0x213b90, "SetFuncNo__17CMemoryCardAccessFi", int, CMemoryCardAccess_SetFuncNo, (Pointer<CMemoryCardAccess> self, int a1))
    {
        self->funcNo = a1;
        self->step = 0;
        if (a1 == 1)
            self->wordE0 = 61;
        return at_11e700(1, 0, 0);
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
        Pointer<MemoryCardInfo> memoryCardInfo(self.address + (((port << 3) + port) << 2) + 1236);
        int step = self->step;
        if (step == 3)
        {
            if (at_11e700(1, frame + 0x178, frame + 0x17c))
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
                    at_105568(frame + 0x30);
                    at_105568(frame + 0x70);
                    strcat(frame + 0x70, self.address + 60);
                    InitSaveFileInfoTbl();
                    memoryCardInfo->gameDirFound = 0;
                    self->step++;
                }
            }
            else
            {
                at_105568(frame + 0xb0);
                strcat(frame + 0xb0, self.address + 60);
                if (at_11eae8(self->port, 1, frame + 0xb0, self.address + 124))
                    return -1;
                self->step++;
            }
        }
        else if (at_11e700(1, frame + 0x178, frame + 0x17c))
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
            at_105568(frame + 0x130);
            strcat(frame + 0x130, 0x29e648);
            if (at_11e978(self->port, 1, frame + 0x130, 0, 15, 0x1d9ef80))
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
        at_103568(self.address + 236, 0, 964);
        at_105568(self.address + 236);
        at_105568(self.address + 428);
        self->iconOffsLF = 20;
        self->iconTransRate = 96;
        at_1033b0(self.address + 252, frame + 0x20, 16);
        at_1033b0(self.address + 316, frame + 0x60, 16);
        at_1033b0(self.address + 364, frame + 0x90, 16);
        at_1033b0(self.address + 412, frame + 0xc0, 16);
        at_105568(self.address + 496);
        at_105568(self.address + 560);
        return at_105568(self.address + 624);
    }

    // CMemoryCardAccess::GetFuncNo(): a leaf (no calls).
    DC_FUNCTION(0x213be0, "GetFuncNo__17CMemoryCardAccessFv", int, CMemoryCardAccess_GetFuncNo, (Pointer<CMemoryCardAccess> self))
    {
        return self->funcNo;
    }

    // CMemoryCardAccess::SetVersion(char *): it calls strcpy.
    DC_FUNCTION(0x213db0, "SetVersion__17CMemoryCardAccessFPc", int, CMemoryCardAccess_SetVersion, (int self, int a1))
    {
        return at_105568(self + 28);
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
        at_11eae8(self->port, 1, 0x29e640, 0);
        at_11e700(0, frame + 0x1bc, frame + 0x1b8);
        at_11e218(self->port, 1, 0x29e660, 514);
        at_11e700(0, frame + 0x1bc, frame + 0x1b8);
        self->fd = Pointer<McSyncResult>(frame + 0x1b8)->result;
        at_11e5c0(self->fd, frame + 0x20, 0x76f800);
        at_11e700(0, frame + 0x1bc, frame + 0x1b8);
        at_11ed38(self->fd);
        at_11e700(0, frame + 0x1bc, frame + 0x1b8);
        at_11e338(self->fd);
        at_11e700(0, frame + 0x1bc, frame + 0x1b8);
        return 1;
    }

    // CMemoryCardAccess::Convert(): it calls sceMcChdir, sceMcSync, printf, CMemoryCardAccess::MakeDir, strcpy, strcat,
    // sprintf, sceMcOpen and others.
    DC_ROUTINE(0x2149e0, "Convert__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x214a20: goto L214a20;
        case 0x214a34: goto L214a34;
        case 0x214a44: goto L214a44;
        case 0x214a50: goto L214a50;
        case 0x214a68: goto L214a68;
        case 0x214a88: goto L214a88;
        case 0x214a98: goto L214a98;
        case 0x214aac: goto L214aac;
        case 0x214ac0: goto L214ac0;
        case 0x214ad4: goto L214ad4;
        case 0x214ae4: goto L214ae4;
        case 0x214af8: goto L214af8;
        case 0x214b0c: goto L214b0c;
        case 0x214b24: goto L214b24;
        case 0x214b40: goto L214b40;
        case 0x214b7c: goto L214b7c;
        case 0x214b94: goto L214b94;
        case 0x214bac: goto L214bac;
        case 0x214bc0: goto L214bc0;
        case 0x214bcc: goto L214bcc;
        case 0x214be0: goto L214be0;
        case 0x214bf8: goto L214bf8;
        case 0x214c14: goto L214c14;
        case 0x214c50: goto L214c50;
        case 0x214c68: goto L214c68;
        case 0x214c80: goto L214c80;
        case 0x214c94: goto L214c94;
        case 0x214ca0: goto L214ca0;
        case 0x214cb4: goto L214cb4;
        case 0x214cc8: goto L214cc8;
        case 0x214cd4: goto L214cd4;
        case 0x214ce8: goto L214ce8;
        case 0x214a74: goto L214a74;
        default: break;
        }
        r[1].ud[0] = 0xfffffffffffe0000ull;
        r[1].ud[0] = r[1].ud[0] | 0x6eb0;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        sq(call.ram, (call.sp() + 0x30), &r[31]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[18] = r[4];
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[4].uw[0]));
        r[5].ud[0] = 1;
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29e640;
        r[2].ud[0] = 0x2a0000;
        r[7].ud[0] = 0x29e668;
        if (call.callGuest(8, 0x11eae8, 0x214a20)) // sceMcChdir
            return;
    L214a20:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x4c);
        r[6].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x11e700, 0x214a34)) // sceMcSync
            return;
    L214a34:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29e670;
        if (call.callGuest(8, 0x104698, 0x214a44)) // printf
            return;
        for (;;)
        {
        L214a44:
            r[4] = r[18];
            if (call.callGuest(8, 0x214d20, 0x214a50)) // CMemoryCardAccess::MakeDir
                return;
        L214a50:
            if (r[2].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x214a44))
                return;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29e680;
        if (call.callGuest(8, 0x104698, 0x214a68)) // printf
            return;
    L214a68:
        r[16] = {};
        goto L214cec;
        for (;;)
        {
        L214a74:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e690;
            if (call.callGuest(8, 0x105568, 0x214a88)) // strcpy
                return;
        L214a88:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(r[18].uw[0] + 0x5c);
            if (call.callGuest(8, 0x1052f0, 0x214a98)) // strcat
                return;
        L214a98:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e6a8;
            if (call.callGuest(8, 0x1052f0, 0x214aac)) // strcat
                return;
        L214aac:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[4];
            r[6] = r[16];
            if (call.callGuest(8, 0x105058, 0x214ac0)) // sprintf
                return;
        L214ac0:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e6b0;
            if (call.callGuest(8, 0x105568, 0x214ad4)) // strcpy
                return;
        L214ad4:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(r[18].uw[0] + 0x5c);
            if (call.callGuest(8, 0x1052f0, 0x214ae4)) // strcat
                return;
        L214ae4:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e6a8;
            if (call.callGuest(8, 0x1052f0, 0x214af8)) // strcat
                return;
        L214af8:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5] = r[4];
            r[6] = r[16];
            if (call.callGuest(8, 0x105058, 0x214b0c)) // sprintf
                return;
        L214b0c:
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(call.sp() + 0x50);
            r[7] = r[5];
            if (call.callGuest(8, 0x11e218, 0x214b24)) // sceMcOpen
                return;
        L214b24:
            if (r[2].ud[0] == 0)
            {
                r[4] = {};
                r[5].ud[0] = sx(call.sp() + 0x4c);
                r[6].ud[0] = sx(call.sp() + 0x48);
                if (call.callGuest(8, 0x11e700, 0x214b40)) // sceMcSync
                    return;
            L214b40:
                r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x4c));
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x48));
                        if (sd(r[2].ud[0]) < 0)
                            goto L214ce8;
                    }
                    r[17].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x48));
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e6c8;
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x104698, 0x214b7c)) // printf
                        return;
                L214b7c:
                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[18].uw[0]));
                    r[5] = {};
                    r[2].ud[0] = 0x10000;
                    r[6].ud[0] = r[2].ud[0] | 0x36e7;
                    if (call.callGuest(8, 0x103568, 0x214b94)) // memset
                        return;
                L214b94:
                    r[4] = r[17];
                    r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[18].uw[0]));
                    r[2].ud[0] = 0x10000;
                    r[6].ud[0] = r[2].ud[0] | 0x36a7;
                    if (call.callGuest(8, 0x11e4e8, 0x214bac)) // sceMcRead
                        return;
                L214bac:
                    r[4] = {};
                    r[5].ud[0] = sx(call.sp() + 0x4c);
                    r[6].ud[0] = sx(call.sp() + 0x48);
                    if (call.callGuest(8, 0x11e700, 0x214bc0)) // sceMcSync
                        return;
                L214bc0:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x11e338, 0x214bcc)) // sceMcClose
                        return;
                L214bcc:
                    r[4] = {};
                    r[5].ud[0] = sx(call.sp() + 0x4c);
                    r[6].ud[0] = sx(call.sp() + 0x48);
                    if (call.callGuest(8, 0x11e700, 0x214be0)) // sceMcSync
                        return;
                L214be0:
                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
                    r[5].ud[0] = 1;
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    r[7].ud[0] = 0x202;
                    if (call.callGuest(8, 0x11e218, 0x214bf8)) // sceMcOpen
                        return;
                L214bf8:
                    if (r[2].ud[0] == 0)
                    {
                        r[4] = {};
                        r[5].ud[0] = sx(call.sp() + 0x4c);
                        r[6].ud[0] = sx(call.sp() + 0x48);
                        if (call.callGuest(8, 0x11e700, 0x214c14)) // sceMcSync
                            return;
                    L214c14:
                        r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x4c));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x48));
                                if (sd(r[2].ud[0]) < 0)
                                    goto L214ce8;
                            }
                            r[17].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x48));
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29e6c8;
                            r[5].ud[0] = sx(call.sp() + 0xd0);
                            if (call.callGuest(8, 0x104698, 0x214c50)) // printf
                                return;
                        L214c50:
                            r[4].ud[0] = sx(call.sp() + 0x150);
                            r[5] = {};
                            r[2].ud[0] = 0x10000;
                            r[6].ud[0] = r[2].ud[0] | 0x36e7;
                            if (call.callGuest(8, 0x103568, 0x214c68)) // memset
                                return;
                        L214c68:
                            r[4] = r[17];
                            r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[18].uw[0]));
                            r[2].ud[0] = 0x10000;
                            r[6].ud[0] = r[2].ud[0] | 0x36a7;
                            if (call.callGuest(8, 0x11e5c0, 0x214c80)) // sceMcWrite
                                return;
                        L214c80:
                            r[4] = {};
                            r[5].ud[0] = sx(call.sp() + 0x4c);
                            r[6].ud[0] = sx(call.sp() + 0x48);
                            if (call.callGuest(8, 0x11e700, 0x214c94)) // sceMcSync
                                return;
                        L214c94:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x11ed38, 0x214ca0)) // sceMcFlush
                                return;
                        L214ca0:
                            r[4] = {};
                            r[5].ud[0] = sx(call.sp() + 0x4c);
                            r[6].ud[0] = sx(call.sp() + 0x48);
                            if (call.callGuest(8, 0x11e700, 0x214cb4)) // sceMcSync
                                return;
                        L214cb4:
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29e6d8;
                            r[5] = r[16];
                            if (call.callGuest(8, 0x104698, 0x214cc8)) // printf
                                return;
                        L214cc8:
                            r[4] = r[17];
                            if (call.callGuest(8, 0x11e338, 0x214cd4)) // sceMcClose
                                return;
                        L214cd4:
                            r[4] = {};
                            r[5].ud[0] = sx(call.sp() + 0x4c);
                            r[6].ud[0] = sx(call.sp() + 0x48);
                            if (call.callGuest(8, 0x11e700, 0x214ce8)) // sceMcSync
                                return;
                        }
                    }
                }
            }
        L214ce8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L214cec:
            r[2].ud[0] = sd(r[16].ud[0]) < 12 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x214a74))
                return;
        }
        r[2].ud[0] = 1;
        lq(call.ram, (call.sp() + 0x30), &r[31]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x9150;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        return;
    }
    DC_RESUMES(0x2149e0, 0x214a20, 0x214a34, 0x214a44, 0x214a50, 0x214a68, 0x214a88, 0x214a98, 0x214aac, 0x214ac0,
               0x214ad4, 0x214ae4, 0x214af8, 0x214b0c, 0x214b24, 0x214b40, 0x214b7c, 0x214b94, 0x214bac, 0x214bc0,
               0x214bcc, 0x214be0, 0x214bf8, 0x214c14, 0x214c50, 0x214c68, 0x214c80, 0x214c94, 0x214ca0, 0x214cb4,
               0x214cc8, 0x214cd4, 0x214ce8, 0x214a74);

    // CMemoryCardAccess::GetSaveFileInfoFromMc(int): it calls strcpy, strcat, sprintf, sceMcOpen, sceMcSync, printf,
    // memset, sceMcRead and others.
    DC_FUNCTION(0x2154a0, "GetSaveFileInfoFromMc__17CMemoryCardAccessFi", int, CMemoryCardAccess_GetSaveFileInfoFromMc, (Pointer<CMemoryCardAccess> self, int a1))
    {
        Frame<0x90> frame;
        Pointer<McFileInfo> mcFileInfo;
        int n, i, command, i2, infoBuffer, n2, i3, questDungeon, questDungeon2, n3;
        int result, command2;
        Pointer<CDngStatusData> dngStatus;
        mcFileInfo = Pointer<McFileInfo>(self.address + (((a1 << 3) - a1) << 3) + 1308);
        n = self->step - 1;
        i = n & 3;
        if (n < 0 && i)
            i -= 4;
        if (i == 3)
        {
            if (at_11e700(1, frame + 0x88, frame + 0x8c))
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
                if (int8_t(*Pointer<uint8_t>(infoBuffer)) == 100 && at_105420(CMemoryCardAccess_GetVersion(self), infoBuffer))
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
                    at_104698(0x29e7c0);
                    return 1;
                }
                mcFileInfo->used = 1;
                mcFileInfo->number = a1 + 1;
                at_1033b0(mcFileInfo.address + 8, CSaveData_GetCharaName(self->infoBuffer, 0), 32);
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
                    at_105568(frame + 0x60);
                    strcat(frame + 0x60, 0x29e6a8);
                    n3 = frame + 0x60;
                    at_105058(n3, n3);
                    if (at_11e218(self->port, 1, frame + 0x60, 1))
                        return -1;
                    self->step++;
                }
            }
            else if (at_11e700(1, frame + 0x88, frame + 0x8c))
            {
                if (Pointer<McSyncCommand>(frame + 0x88)->command != 2)
                    return -1;
                result = Pointer<McSyncResult>(frame + 0x8c)->result;
                if (result < 0)
                {
                    if (result != -4 && result != -2)
                        return -1;
                    at_104698(0x29e788);
                    mcFileInfo->used = 0;
                    self->step += 3;
                    return 1;
                }
                self->fd = result;
                self->doneBytes = 0;
                self->totalBytes = 0x136a7;
                self->waitCount = 0;
                at_103568(self->infoBuffer, 0, self->totalBytes);
                if (at_11e4e8(self->fd, self->infoBuffer, self->totalBytes))
                    return -1;
                self->step++;
            }
        }
        else if (at_11e700(1, frame + 0x88, frame + 0x8c))
        {
            command2 = Pointer<McSyncCommand>(frame + 0x88)->command;
            if (command2 != 5 || (command2 == 5 && int(Pointer<McSyncResult>(frame + 0x8c)->result) < 0))
                return -1;
            if (int(self->doneBytes) < int(self->totalBytes))
            {
                self->waitCount++;
                if (int(self->waitCount) >= 101)
                {
                    at_104698(0x29e7a0);
                    if (at_11e338(self->fd))
                        return -1;
                    self->step++;
                    goto L1;
                }
            }
            self->doneBytes += Pointer<McSyncResult>(frame + 0x8c)->result;
            if (int(self->doneBytes) >= int(self->totalBytes))
            {
                if (at_11e338(self->fd))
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
                at_105058(n, n);
                at_104698(0x29e888);
                if (!at_11ec60(self->port, 1, frame + 0x20))
                    self->step++;
                else
                    at_11e700(1, 0, 0);
            }
        }
        else if (at_11e700(1, frame + 0x6c, frame + 0x68) && Pointer<McSyncCommand>(frame + 0x6c)->command == 15)
        {
            if (int(Pointer<McSyncResult>(frame + 0x68)->result) >= 0)
                return 1;
            self->waitCount++;
            if (int(self->waitCount) >= 121)
            {
                at_104698(0x29e898);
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
    DC_FUNCTION(0x216a50, "McError__17CMemoryCardAccessFi", int, CMemoryCardAccess_McError, (Pointer<CMemoryCardAccess> self, int a1))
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
                            at_104698(0x29e8f0);
                            Member(CMemoryCardAccess, errorKind, uint32_t(n)) = 6;
                        }
                    }
                    else
                    {
                        at_104698(0x29e900);
                        Member(CMemoryCardAccess, errorKind, uint32_t(n)) = 4;
                    }
                }
                else
                    at_104698(0x29e930);
            }
            else
                at_104698(0x29e950);
        }
        else
            at_104698(0x29e970);
        if (a1 < -10)
        {
            Member(CMemoryCardAccess, errorKind, uint32_t(n)) = 7;
            at_104698(0x29e980);
        }
        if (a1 >= 0)
            return 0;
        at_104698(0x29e9b0);
        Member(CMemoryCardAccess, errorFuncNo, uint32_t(n + 4)) = CMemoryCardAccess_GetFuncNo(self);
        Member(CMemoryCardAccess, errorStep, uint32_t(n + 12)) = self->step;
        at_104698(0x29e9c0);
        at_104698(0x29e9d0);
        Member(CMemoryCardAccess, errorFileNo, uint32_t(n + 8)) = self->fileNo;
        return 0;
    }

    // CMemoryCardAccess::DmySync(): it calls sceMcSync.
    DC_FUNCTION(0x216bf0, "DmySync__17CMemoryCardAccessFv", void, CMemoryCardAccess_DmySync, (int self))
    {
        Frame<0x20> frame;
        int at_11e7002 = 0;
        for (;;)
        {
            if (at_11e7002)
                return;
            loopTurned();
            at_11e7002 = at_11e700(0, frame + 0x18, frame + 0x1c);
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
                Pointer<McSyncCommand>(frame + 0x24)->command = at_11f020(self->port, 1);
                if (!Pointer<McSyncCommand>(frame + 0x24)->command)
                    self->step++;
                else
                {
                    at_11e700(1, frame + 0x24, frame + 0x2c);
                    at_104698(0x29e9e0);
                }
            }
        }
        else
        {
            Pointer<McSyncCommand>(frame + 0x24)->command = at_11e700(1, frame + 0x28, frame + 0x2c);
            if (Pointer<McSyncCommand>(frame + 0x24)->command)
            {
                int command = Pointer<McSyncCommand>(frame + 0x28)->command;
                if (command == 17 && (command != 17 || int(Pointer<McSyncResult>(frame + 0x2c)->result) >= 0))
                {
                    int port = self->port;
                    *Pointer<uint32_t>((((port << 3) + port) << 2) + self.address + 1244) = 0;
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
        Member(IntRect, y, frame + 0x64) = 40;
        Member(IntRect, w, frame + 0x68) = 32;
        Member(IntRect, h, frame + 0x6c) = 32;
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
        Member(IntRect, w, frame + 0xa8) = 24;
        Member(IntRect, h, frame + 0xac) = 24;
        Pointer<IntRect>(frame + 0x90)->x = a2;
        Member(IntRect, y, frame + 0x94) = a3;
        Member(IntRect, w, frame + 0x98) = 24;
        Member(IntRect, h, frame + 0x9c) = 24;
        DrawMenu2DSprite(a0, frame + 0x90, frame + 0xa0, a6);
        Pointer<IntRect>(frame + 0xc0)->x = 24;
        Member(IntRect, y, frame + 0xc4) = 24;
        Member(IntRect, w, frame + 0xc8) = 24;
        Member(IntRect, h, frame + 0xcc) = 24;
        Pointer<IntRect>(frame + 0xb0)->x = a2;
        Member(IntRect, y, frame + 0xb4) = n2;
        Member(IntRect, w, frame + 0xb8) = 24;
        Member(IntRect, h, frame + 0xbc) = fptosi(f2);
        DrawMenu2DSprite(a0, frame + 0xb0, frame + 0xc0, a6);
        Pointer<IntRect>(frame + 0xe0)->x = 24;
        Member(IntRect, y, frame + 0xe4) = 48;
        Member(IntRect, w, frame + 0xe8) = 24;
        Member(IntRect, h, frame + 0xec) = 24;
        Pointer<IntRect>(frame + 0xd0)->x = a2;
        Member(IntRect, y, frame + 0xd4) = fptosi2;
        Member(IntRect, w, frame + 0xd8) = 24;
        Member(IntRect, h, frame + 0xdc) = 24;
        DrawMenu2DSprite(a0, frame + 0xd0, frame + 0xe0, a6);
        int n3 = a2 + 24;
        Pointer<IntRect>(frame + 0x100)->x = 48;
        Member(IntRect, y, frame + 0x104) = 0;
        Member(IntRect, w, frame + 0x108) = 24;
        Member(IntRect, h, frame + 0x10c) = 24;
        Pointer<IntRect>(frame + 0xf0)->x = n3;
        Member(IntRect, y, frame + 0xf4) = a3;
        Member(IntRect, w, frame + 0xf8) = fptosi(f);
        Member(IntRect, h, frame + 0xfc) = 24;
        DrawMenu2DSprite(a0, frame + 0xf0, frame + 0x100, a6);
        Pointer<IntRect>(frame + 0x120)->x = 48;
        Member(IntRect, y, frame + 0x124) = 24;
        Member(IntRect, w, frame + 0x128) = 24;
        Member(IntRect, h, frame + 0x12c) = 24;
        Pointer<IntRect>(frame + 0x110)->x = n3;
        Member(IntRect, y, frame + 0x114) = n2;
        Member(IntRect, w, frame + 0x118) = fptosi(f);
        Member(IntRect, h, frame + 0x11c) = fptosi(f2);
        DrawMenu2DSprite(a0, frame + 0x110, frame + 0x120, a6);
        Pointer<IntRect>(frame + 0x140)->x = 48;
        Member(IntRect, y, frame + 0x144) = 48;
        Member(IntRect, w, frame + 0x148) = 24;
        Member(IntRect, h, frame + 0x14c) = 24;
        Pointer<IntRect>(frame + 0x130)->x = n3;
        Member(IntRect, y, frame + 0x134) = fptosi2;
        Member(IntRect, w, frame + 0x138) = fptosi(f);
        Member(IntRect, h, frame + 0x13c) = 24;
        DrawMenu2DSprite(a0, frame + 0x130, frame + 0x140, a6);
        int fptosi3 = fptosi(Float(n3) + f);
        Pointer<IntRect>(frame + 0x160)->x = 72;
        Member(IntRect, y, frame + 0x164) = 0;
        Member(IntRect, w, frame + 0x168) = 24;
        Member(IntRect, h, frame + 0x16c) = 24;
        Pointer<IntRect>(frame + 0x150)->x = fptosi3;
        Member(IntRect, y, frame + 0x154) = a3;
        Member(IntRect, w, frame + 0x158) = 24;
        Member(IntRect, h, frame + 0x15c) = 24;
        DrawMenu2DSprite(a0, frame + 0x150, frame + 0x160, a6);
        Pointer<IntRect>(frame + 0x180)->x = 72;
        Member(IntRect, y, frame + 0x184) = 24;
        Member(IntRect, w, frame + 0x188) = 24;
        Member(IntRect, h, frame + 0x18c) = 24;
        Pointer<IntRect>(frame + 0x170)->x = fptosi3;
        Member(IntRect, y, frame + 0x174) = n2;
        Member(IntRect, w, frame + 0x178) = 24;
        Member(IntRect, h, frame + 0x17c) = fptosi(f2);
        DrawMenu2DSprite(a0, frame + 0x170, frame + 0x180, a6);
        Pointer<IntRect>(frame + 0x1a0)->x = 72;
        Member(IntRect, y, frame + 0x1a4) = 48;
        Member(IntRect, w, frame + 0x1a8) = 24;
        Member(IntRect, h, frame + 0x1ac) = 24;
        Pointer<IntRect>(frame + 0x190)->x = fptosi3;
        Member(IntRect, y, frame + 0x194) = fptosi2;
        Member(IntRect, w, frame + 0x198) = 24;
        Member(IntRect, h, frame + 0x19c) = 24;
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
        Member(IntRect, w, frame + 0xd8) = 24;
        Member(IntRect, h, frame + 0xdc) = 22;
        Pointer<IntRect>(frame + 0xc0)->x = a0;
        Member(IntRect, y, frame + 0xc4) = a1;
        Member(IntRect, w, frame + 0xc8) = 24;
        Member(IntRect, h, frame + 0xcc) = 22;
        int n4 = (a4 << 2) + a4;
        int n5 = ((n4 + (n4 << 2)) << 2) >> 7;
        DrawMenu2DSprite(a7, frame + 0xc0, frame + 0xd0, n5);
        Pointer<IntRect>(frame + 0xf0)->x = a5;
        Member(IntRect, y, frame + 0xf4) = a6 + 22;
        Member(IntRect, w, frame + 0xf8) = 24;
        Member(IntRect, h, frame + 0xfc) = 20;
        Pointer<IntRect>(frame + 0xe0)->x = a0;
        Member(IntRect, y, frame + 0xe4) = n2;
        Member(IntRect, w, frame + 0xe8) = 24;
        Member(IntRect, h, frame + 0xec) = n;
        DrawMenu2DSprite(a7, frame + 0xe0, frame + 0xf0, n5);
        Pointer<IntRect>(frame + 0x110)->x = a5;
        Member(IntRect, y, frame + 0x114) = a6 + 42;
        Member(IntRect, w, frame + 0x118) = 24;
        Member(IntRect, h, frame + 0x11c) = 22;
        Pointer<IntRect>(frame + 0x100)->x = a0;
        Member(IntRect, y, frame + 0x104) = n3;
        Member(IntRect, w, frame + 0x108) = 24;
        Member(IntRect, h, frame + 0x10c) = 22;
        DrawMenu2DSprite(a7, frame + 0x100, frame + 0x110, n5);
        int n6 = a0 + 24;
        Pointer<IntRect>(frame + 0x130)->x = a5 + 22;
        Member(IntRect, y, frame + 0x134) = a6;
        Member(IntRect, w, frame + 0x138) = 16;
        Member(IntRect, h, frame + 0x13c) = 22;
        Pointer<IntRect>(frame + 0x120)->x = n6;
        Member(IntRect, y, frame + 0x124) = a1;
        Member(IntRect, w, frame + 0x128) = fptosi2;
        Member(IntRect, h, frame + 0x12c) = 22;
        DrawMenu2DSprite(a7, frame + 0x120, frame + 0x130, n5);
        Pointer<IntRect>(frame + 0x150)->x = a5 + 22;
        Member(IntRect, y, frame + 0x154) = a6 + 22;
        Member(IntRect, w, frame + 0x158) = 16;
        Member(IntRect, h, frame + 0x15c) = 20;
        Pointer<IntRect>(frame + 0x140)->x = n6;
        Member(IntRect, y, frame + 0x144) = n2;
        Member(IntRect, w, frame + 0x148) = fptosi2;
        Member(IntRect, h, frame + 0x14c) = n;
        DrawMenu2DSprite(a7, frame + 0x140, frame + 0x150, n5);
        Pointer<IntRect>(frame + 0x170)->x = a5 + 22;
        Member(IntRect, y, frame + 0x174) = a6 + 42;
        Member(IntRect, w, frame + 0x178) = 16;
        Member(IntRect, h, frame + 0x17c) = 22;
        Pointer<IntRect>(frame + 0x160)->x = n6;
        Member(IntRect, y, frame + 0x164) = n3;
        Member(IntRect, w, frame + 0x168) = fptosi2;
        Member(IntRect, h, frame + 0x16c) = 22;
        DrawMenu2DSprite(a7, frame + 0x160, frame + 0x170, n5);
        int n7 = n6 + fptosi2;
        Pointer<IntRect>(frame + 0x190)->x = a5 + 38;
        Member(IntRect, y, frame + 0x194) = a6;
        Member(IntRect, w, frame + 0x198) = 24;
        Member(IntRect, h, frame + 0x19c) = 22;
        Pointer<IntRect>(frame + 0x180)->x = n7;
        Member(IntRect, y, frame + 0x184) = a1;
        Member(IntRect, w, frame + 0x188) = 24;
        Member(IntRect, h, frame + 0x18c) = 22;
        DrawMenu2DSprite(a7, frame + 0x180, frame + 0x190, n5);
        Pointer<IntRect>(frame + 0x1b0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1b4) = a6 + 22;
        Member(IntRect, w, frame + 0x1b8) = 24;
        Member(IntRect, h, frame + 0x1bc) = 20;
        Pointer<IntRect>(frame + 0x1a0)->x = n7;
        Member(IntRect, y, frame + 0x1a4) = n2;
        Member(IntRect, w, frame + 0x1a8) = 24;
        Member(IntRect, h, frame + 0x1ac) = n;
        DrawMenu2DSprite(a7, frame + 0x1a0, frame + 0x1b0, n5);
        Pointer<IntRect>(frame + 0x1d0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1d4) = a6 + 42;
        Member(IntRect, w, frame + 0x1d8) = 24;
        Member(IntRect, h, frame + 0x1dc) = 22;
        Pointer<IntRect>(frame + 0x1c0)->x = n7;
        Member(IntRect, y, frame + 0x1c4) = n3;
        Member(IntRect, w, frame + 0x1c8) = 24;
        Member(IntRect, h, frame + 0x1cc) = 22;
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
