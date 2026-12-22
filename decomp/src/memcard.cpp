// The memory card's steps (CMemoryCardAccess), one a frame: the type search (SearchMcType: sceMcGetInfo, its result,
// whether the card's format changed since the search began) and the save directory's creation (MakeDir). What they
// keep across frames (the format at the search's start; the directory's file being written, and its flag) left
// guest RAM for the native world (world.h: mc...); these routines are its only readers and writers.
#include "dc/decomp/ps2float.h"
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
    DC_ROUTINE(0x213df0, "SearchMcType__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        auto step = [&]() -> uint32_t & { return DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]); };
        auto was = [&] { return sx(static_cast<uint32_t>(w.mcWasFormatted)); };
        switch (call.from)
        {
        case 0x213e7c: goto cleared;
        case 0x213e98: goto asked;
        case 0x213ed8: goto synced;
        case 0x213f00: goto searching;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[4].uw[0]));
        r[16].ud[0] = sx((r[4].uw[0] + r[3].uw[0] * 36) + 0x4d4);
        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]));
            w.mcWasFormatted = static_cast<int32_t>(r[2].uw[0]);
        }
        r[3].ud[0] = sx(step());
        r[2].ud[0] = r[3].ud[0] & 1;
        if (sd(r[3].ud[0]) < 0 && r[2].ud[0] != 0)
            r[2].ud[0] = sx(r[2].uw[0] - 2);
        r[4].ud[0] = 1;
        if (r[2].ud[0] != r[4].ud[0])
        {
            if (r[2].ud[0] != 0)
                goto searching;
            r[4] = r[16];
            r[5] = r[0];
            r[6].ud[0] = 4;
            if (call.callGuest(8, kMemset, 0x213e7c))
                return;
        cleared:
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[17].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(r[16].uw[0] + 4);
            r[7].ud[0] = sx(r[16].uw[0] + 0x18);
            r[8].ud[0] = sx(r[16].uw[0] + 8);
            if (call.callGuest(8, kMcGetInfo, 0x213e98))
                return;
        asked:
            r[2].ud[0] = sx(step() + (r[2].ud[0] != 0 ? 2 : 1));
            step() = r[2].uw[0];
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0x38);
            r[6].ud[0] = sx(call.sp() + 0x3c);
            if (call.callGuest(8, kMcSync, 0x213ed8))
                return;
        synced:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x38));
                r[4].ud[0] = 1;
                if (r[2].ud[0] != r[4].ud[0])
                {
                    r[5] = r[0];
                    r[6] = r[0];
                    if (call.callGuest(8, kMcSync, 0x213f00))
                        return;
                    goto searching;
                }
                DC_FIELD(MemoryCardInfo, present, call.ram, r[16].uw[0]) = r[4].uw[0];
                DC_FIELD(MemoryCardInfo, result, call.ram, r[16].uw[0]) = DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x3c);
                r[3].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x3c));
                r[2].ud[0] = sx(0xfffffffeu);
                if (r[3].ud[0] == r[2].ud[0])
                    DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]) = 0; // -2: unformatted
                else
                {
                    r[2].ud[0] = sx(0xffffffffu);
                    if (r[3].ud[0] == r[2].ud[0])
                        DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]) = r[4].uw[0]; // -1: formatted
                    else if (r[3].ud[0] != 0)
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < -10 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                            DC_FIELD(MemoryCardInfo, present, call.ram, r[16].uw[0]) = 0; // no card
                    }
                }
                r[2].ud[0] = sx(step() + 1);
                step() = r[2].uw[0];
                r[4].ud[0] = sx(step());
                r[2].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, present, call.ram, r[16].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = was();
                            if (r[2].ud[0] != 0 && r[3].ud[0] != 0)
                                DC_FIELD(MemoryCardInfo, formatChanged, call.ram, r[16].uw[0]) = 0;
                            r[2].ud[0] = was();
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]));
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = 1;
                                    DC_FIELD(MemoryCardInfo, formatChanged, call.ram, r[16].uw[0]) = 1;
                                }
                            }
                            r[2].ud[0] = 1;
                            goto done;
                        }
                    }
                }
                r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = was();
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]));
                        if (r[2].ud[0] != 0)
                            DC_FIELD(MemoryCardInfo, formatChanged, call.ram, r[16].uw[0]) = 0;
                    }
                    r[2].ud[0] = was();
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]));
                        if (r[2].ud[0] == 0)
                            DC_FIELD(MemoryCardInfo, formatChanged, call.ram, r[16].uw[0]) = 0;
                    }
                    r[2].ud[0] = was();
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            DC_FIELD(MemoryCardInfo, formatChanged, call.ram, r[16].uw[0]) = 1;
                        }
                    }
                    r[2].ud[0] = was();
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, formatted, call.ram, r[16].uw[0]));
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(0xffffffffu);
                            DC_FIELD(MemoryCardInfo, formatChanged, call.ram, r[16].uw[0]) = r[2].uw[0];
                        }
                    }
                    r[2].ud[0] = 1;
                    goto done;
                }
            }
        }
    searching:
        r[2] = r[0];
    done:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x213df0, 0x213e7c, 0x213e98, 0x213ed8, 0x213f00);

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
    DC_ROUTINE(0x2135d0, "Initialize__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2135e8: goto L2135e8;
        case 0x213618: goto L213618;
        case 0x213634: goto L213634;
        case 0x213648: goto L213648;
        case 0x213654: goto L213654;
        case 0x213690: goto L213690;
        case 0x2136a4: goto L2136a4;
        case 0x2136ec: goto L2136ec;
        case 0x213700: goto L213700;
        case 0x213714: goto L213714;
        case 0x213738: goto L213738;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x22ba00, 0x2135e8)) // GetMenuLangFlag
            return;
    L2135e8:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (r[2].ud[0] != 0)
            {
                goto L213620;
            }
            r[4].ud[0] = sx(r[16].uw[0] + 0x3c);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e4d0;
            if (call.callGuest(8, 0x105568, 0x213618)) // strcpy
                return;
        L213618:
        }
        else
        {
        L213620:
            r[4].ud[0] = sx(r[16].uw[0] + 0x3c);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e4f0;
            if (call.callGuest(8, 0x105568, 0x213634)) // strcpy
                return;
        }
    L213634:
        r[4].ud[0] = sx(r[16].uw[0] + 0x5c);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e508;
        if (call.callGuest(8, 0x105568, 0x213648)) // strcpy
            return;
    L213648:
        r[3] = {};
        goto L213660;
        for (;;)
        {
        L213654:
            r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            byte(call, r[2].uw[0] + 0x7c) = static_cast<uint8_t>(0);
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L213660:
            r[2].ud[0] = sd(r[3].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x213654))
                return;
        }
        DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMemoryCardAccess, fileNo, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0x8);
        r[5] = {};
        r[6].ud[0] = 0x14;
        if (call.callGuest(8, 0x103568, 0x213690)) // memset
            return;
    L213690:
        r[4] = r[16];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e520;
        if (call.callGuest(8, 0x213db0, 0x2136a4)) // CMemoryCardAccess::SetVersion
            return;
    L2136a4:
        DC_FIELD(CMemoryCardAccess, funcNo, call.ram, r[16].uw[0]) = 1;
        DC_FIELD(CMemoryCardAccess, wordE0, call.ram, r[16].uw[0]) = 0x3d;
        DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef80;
        DC_FIELD(CMemoryCardAccess, wordCC, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]) = 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0x4d4);
        r[5] = {};
        r[6].ud[0] = 0x48;
        if (call.callGuest(8, 0x103568, 0x2136ec)) // memset
            return;
    L2136ec:
        r[4].ud[0] = sx(r[16].uw[0] + 0x51c);
        r[5] = {};
        r[6].ud[0] = 0x2a0;
        if (call.callGuest(8, 0x103568, 0x213700)) // memset
            return;
    L213700:
        r[4].ud[0] = sx(r[16].uw[0] + 0x4b0);
        r[5] = {};
        r[6].ud[0] = 0x24;
        if (call.callGuest(8, 0x103568, 0x213714)) // memset
            return;
    L213714:
        r[2].ud[0] = 1;
        DC_FIELD(CMemoryCardAccess, cardInfo0, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(CMemoryCardAccess, cardInfo1, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29e530;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x31c0;
        if (call.callGuest(8, 0x104698, 0x213738)) // printf
            return;
    L213738:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2135d0, 0x2135e8, 0x213618, 0x213634, 0x213648, 0x213654, 0x213690, 0x2136a4, 0x2136ec, 0x213700,
               0x213714, 0x213738);

    // void CMemoryCardAccess::SetFuncNo(int): the next card operation set.
    DC_ROUTINE(0x213b90, "SetFuncNo__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x213bc8: goto L213bc8;
        default: break;
        }
        call.open(0x10, saves);
        DC_FIELD(CMemoryCardAccess, funcNo, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 1;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x3d;
            DC_FIELD(CMemoryCardAccess, wordE0, call.ram, r[4].uw[0]) = r[2].uw[0];
        }
        r[4].ud[0] = 1;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x11e700, 0x213bc8)) // sceMcSync
            return;
    L213bc8:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x213b90, 0x213bc8);

    // int CMemoryCardAccess::Step(): the card operation's frame.
    DC_ROUTINE(0x213bf0, "Step__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213c34: goto L213c34;
        case 0x213d60: goto L213d60;
        case 0x213c4c: goto L213c4c;
        case 0x213c60: goto L213c60;
        case 0x213c74: goto L213c74;
        case 0x213c88: goto L213c88;
        case 0x213ca0: goto L213ca0;
        case 0x213ce0: goto L213ce0;
        case 0x213cb8: goto L213cb8;
        case 0x213ccc: goto L213ccc;
        case 0x213d40: goto L213d40;
        case 0x213d18: goto L213d18;
        case 0x213d2c: goto L213d2c;
        case 0x213d54: goto L213d54;
        case 0x213c40: goto L213c40;
        case 0x213c54: goto L213c54;
        case 0x213c68: goto L213c68;
        case 0x213c7c: goto L213c7c;
        case 0x213c94: goto L213c94;
        case 0x213cac: goto L213cac;
        case 0x213cc0: goto L213cc0;
        case 0x213cd4: goto L213cd4;
        case 0x213d0c: goto L213d0c;
        case 0x213d20: goto L213d20;
        case 0x213d34: goto L213d34;
        case 0x213d48: goto L213d48;
        case 0x213d5c: goto L213d5c;
        case 0x213d7c: goto L213d7c;
        case 0x213d94: goto L213d94;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[17] = {};
        r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, funcNo, call.ram, r[4].uw[0]));
        r[1].ud[0] = r[5].ud[0] < 0x10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29e600;
            r[2].ud[0] = sx(word(call, (r[5].uw[0] << 2) + r[3].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x213c34: goto L213c34;
                case 0x213d60: goto L213d60;
                case 0x213c4c: goto L213c4c;
                case 0x213c60: goto L213c60;
                case 0x213c74: goto L213c74;
                case 0x213c88: goto L213c88;
                case 0x213ca0: goto L213ca0;
                case 0x213ce0: goto L213ce0;
                case 0x213cb8: goto L213cb8;
                case 0x213ccc: goto L213ccc;
                case 0x213d40: goto L213d40;
                case 0x213d18: goto L213d18;
                case 0x213d2c: goto L213d2c;
                case 0x213d54: goto L213d54;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L213c34:
            r[4] = r[16];
            if (call.callGuest(8, 0x213df0, 0x213c40)) // CMemoryCardAccess::SearchMcType
                return;
        L213c40:
            r[17] = r[2];
            goto L213d60;
        L213c4c:
            if (call.callGuest(8, 0x214090, 0x213c54)) // CMemoryCardAccess::GetDir
                return;
        L213c54:
            r[17] = r[2];
            goto L213d60;
        L213c60:
            if (call.callGuest(8, 0x214d20, 0x213c68)) // CMemoryCardAccess::MakeDir
                return;
        L213c68:
            r[17] = r[2];
            goto L213d60;
        L213c74:
            if (call.callGuest(8, 0x215a30, 0x213c7c)) // CMemoryCardAccess::GetAllSaveFileInfo
                return;
        L213c7c:
            r[17] = r[2];
            goto L213d60;
        L213c88:
            r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fileNo, call.ram, r[16].uw[0]));
            if (call.callGuest(8, 0x215b90, 0x213c94)) // CMemoryCardAccess::SaveToMc
                return;
        L213c94:
            r[17] = r[2];
            goto L213d60;
        L213ca0:
            r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fileNo, call.ram, r[16].uw[0]));
            if (call.callGuest(8, 0x216240, 0x213cac)) // CMemoryCardAccess::LoadFromMc
                return;
        L213cac:
            r[17] = r[2];
            goto L213d60;
        L213cb8:
            if (call.callGuest(8, 0x216650, 0x213cc0)) // CMemoryCardAccess::FormatForMc
                return;
        L213cc0:
            r[17] = r[2];
            goto L213d60;
        L213ccc:
            if (call.callGuest(8, 0x216c40, 0x213cd4)) // CMemoryCardAccess::McUnFormatForDebug
                return;
        L213cd4:
            r[17] = r[2];
            goto L213d60;
        L213ce0:
            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, errorKind, call.ram, r[16].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fileNo, call.ram, r[16].uw[0]));
            }
            else
            {
                r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, errorFileNo, call.ram, r[16].uw[0]));
            }
            r[4] = r[16];
            if (call.callGuest(8, 0x216820, 0x213d0c)) // CMemoryCardAccess::DeleteFile
                return;
        L213d0c:
            r[17] = r[2];
            goto L213d60;
        L213d18:
            if (call.callGuest(8, 0x214330, 0x213d20)) // CMemoryCardAccess::LoadSysConfig
                return;
        L213d20:
            r[17] = r[2];
            goto L213d60;
        L213d2c:
            if (call.callGuest(8, 0x2145d0, 0x213d34)) // CMemoryCardAccess::SaveSysConfig
                return;
        L213d34:
            r[17] = r[2];
            goto L213d60;
        L213d40:
            if (call.callGuest(8, 0x2148e0, 0x213d48)) // CMemoryCardAccess::Write
                return;
        L213d48:
            r[17] = r[2];
            goto L213d60;
        L213d54:
            if (call.callGuest(8, 0x2149e0, 0x213d5c)) // CMemoryCardAccess::Convert
                return;
        L213d5c:
            r[17] = r[2];
        }
    L213d60:
        r[5].ud[0] = 1;
        if (r[17].ud[0] == r[5].ud[0])
        {
            DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = 0;
            r[4] = r[16];
            if (call.callGuest(8, 0x213b90, 0x213d7c)) // CMemoryCardAccess::SetFuncNo
                return;
        L213d7c:
        }
        else
        {
            r[4] = r[16];
            r[5] = r[17];
            if (call.callGuest(8, 0x216a50, 0x213d94)) // CMemoryCardAccess::McError
                return;
        }
    L213d94:
        r[2] = r[17];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x213bf0, 0x213c34, 0x213d60, 0x213c4c, 0x213c60, 0x213c74, 0x213c88, 0x213ca0, 0x213ce0, 0x213cb8,
               0x213ccc, 0x213d40, 0x213d18, 0x213d2c, 0x213d54, 0x213c40, 0x213c54, 0x213c68, 0x213c7c, 0x213c94,
               0x213cac, 0x213cc0, 0x213cd4, 0x213d0c, 0x213d20, 0x213d34, 0x213d48, 0x213d5c, 0x213d7c, 0x213d94);

    // int CMemoryCardAccess::GetDir(): the card's directory read.
    DC_ROUTINE(0x214090, "GetDir__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x214104: goto L214104;
        case 0x214118: goto L214118;
        case 0x214128: goto L214128;
        case 0x214130: goto L214130;
        case 0x21415c: goto L21415c;
        case 0x21416c: goto L21416c;
        case 0x214184: goto L214184;
        case 0x2141c0: goto L2141c0;
        case 0x214248: goto L214248;
        case 0x21425c: goto L21425c;
        case 0x214280: goto L214280;
        case 0x2142bc: goto L2142bc;
        default: break;
        }
        call.open(0x180, saves);
        r[17] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[4].uw[0]));
        r[16].ud[0] = sx((r[4].uw[0] + (((r[3].uw[0] << 3) + r[3].uw[0]) << 2)) + 0x4d4);
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2142a8;
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L214308;
                }
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[5].ud[0] = sx(r[17].uw[0] + 0x3c);
                if (call.callGuest(8, 0x105568, 0x214104)) // strcpy
                    return;
            L214104:
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29e640;
                if (call.callGuest(8, 0x105568, 0x214118)) // strcpy
                    return;
            L214118:
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5].ud[0] = sx(r[17].uw[0] + 0x3c);
                if (call.callGuest(8, 0x1052f0, 0x214128)) // strcat
                    return;
            L214128:
                if (call.callGuest(8, 0x2134c0, 0x214130)) // InitSaveFileInfoTbl
                    return;
            L214130:
                DC_FIELD(MemoryCardInfo, gameDirFound, call.ram, r[16].uw[0]) = 0;
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]) + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]) = r[2].uw[0];
                goto L214308;
            }
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e640;
            if (call.callGuest(8, 0x105568, 0x21415c)) // strcpy
                return;
        L21415c:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5].ud[0] = sx(r[17].uw[0] + 0x3c);
            if (call.callGuest(8, 0x1052f0, 0x21416c)) // strcat
                return;
        L21416c:
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[17].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7].ud[0] = sx(r[17].uw[0] + 0x7c);
            if (call.callGuest(8, 0x11eae8, 0x214184)) // sceMcChdir
                return;
        L214184:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]) + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]) = r[2].uw[0];
                goto L214308;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0x178);
            r[6].ud[0] = sx(call.sp() + 0x17c);
            if (call.callGuest(8, 0x11e700, 0x2141c0)) // sceMcSync
                return;
        L2141c0:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x178));
                r[2].ud[0] = 0xc;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L21430c;
                }
                r[3].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x17c));
                if (sd(r[3].ud[0]) < 0)
                {
                    r[2].ud[0] = sx(0xfffffffc);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xfffffffe);
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L214214;
                    }
                    r[2].ud[0] = 1;
                    goto L21430c;
                L214214:
                    r[1].ud[0] = sd(r[3].ud[0]) < -9 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        goto L21430c;
                    }
                }
                r[2].ud[0] = 1;
                DC_FIELD(MemoryCardInfo, gameDirFound, call.ram, r[16].uw[0]) = r[2].uw[0];
                DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x17c) = 0;
                r[4].ud[0] = sx(call.sp() + 0x130);
                r[5].ud[0] = sx(r[17].uw[0] + 0x5c);
                if (call.callGuest(8, 0x105568, 0x214248)) // strcpy
                    return;
            L214248:
                r[4].ud[0] = sx(call.sp() + 0x130);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29e648;
                if (call.callGuest(8, 0x1052f0, 0x21425c)) // strcat
                    return;
            L21425c:
                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[17].uw[0]));
                r[5].ud[0] = 1;
                r[6].ud[0] = sx(call.sp() + 0x130);
                r[7] = {};
                r[8].ud[0] = 0xf;
                r[2].ud[0] = 0x1da0000;
                r[9].ud[0] = 0x1d9ef80;
                if (call.callGuest(8, 0x11e978, 0x214280)) // sceMcGetDir
                    return;
            L214280:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]) + 0x1);
                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]) = r[2].uw[0];
                    goto L214308;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L21430c;
            L2142a8:
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(call.sp() + 0x178);
                r[6].ud[0] = sx(call.sp() + 0x17c);
                if (call.callGuest(8, 0x11e700, 0x2142bc)) // sceMcSync
                    return;
            L2142bc:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x178));
                    r[2].ud[0] = 0xd;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L2142e8;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x17c));
                        if (sd(r[2].ud[0]) < 0)
                        {
                        L2142e8:
                            r[2].ud[0] = sx(0xffffffff);
                            goto L21430c;
                        }
                    }
                    DC_FIELD(MemoryCardInfo, dirEntries, call.ram, r[16].uw[0]) = DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x17c);
                    r[2].ud[0] = 1;
                    goto L21430c;
                }
            }
        L214308:
            r[2] = {};
        }
    L21430c:
    out:
        call.close(0x180, saves);
    }
    DC_RESUMES(0x214090, 0x214104, 0x214118, 0x214128, 0x214130, 0x21415c, 0x21416c, 0x214184, 0x2141c0, 0x214248,
               0x21425c, 0x214280, 0x2142bc);

    // int McCheckMCPs2(MC_CARD_INFO *): whether the card is a PS2 card.
    DC_ROUTINE(0x216d50, "McCheckMCPs2__FP12MC_CARD_INFO", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(MemoryCardInfo, present, call.ram, r[4].uw[0]));
        if (r[2].ud[0] == 0)
            goto L216d6c;
        r[3].ud[0] = sx(DC_FIELD(MemoryCardInfo, cardType, call.ram, r[4].uw[0]));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
        L216d6c:
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // CMemoryCardAccess::MakeMcIconSysInfo(): it calls memset, strcpy, memcpy.
    DC_ROUTINE(0x213a00, "MakeMcIconSysInfo__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213a20: goto L213a20;
        case 0x213a4c: goto L213a4c;
        case 0x213a78: goto L213a78;
        case 0x213abc: goto L213abc;
        case 0x213ad0: goto L213ad0;
        case 0x213ae4: goto L213ae4;
        case 0x213b08: goto L213b08;
        case 0x213b1c: goto L213b1c;
        case 0x213b30: goto L213b30;
        case 0x213b44: goto L213b44;
        case 0x213b54: goto L213b54;
        case 0x213b64: goto L213b64;
        case 0x213b74: goto L213b74;
        default: break;
        }
        call.open(0xd0, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293d50;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 4;
        for (;;)
        {
        L213a20:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x213a20))
                return;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293d90;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[3].ud[0] = 3;
        for (;;)
        {
        L213a4c:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x213a4c))
                return;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293dc0;
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[3].ud[0] = 3;
        for (;;)
        {
        L213a78:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x213a78))
                return;
        }
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x293df0;
        r[3].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(r[16].uw[0] + 0xec);
        r[5] = {};
        r[6].ud[0] = 0x3c4;
        if (call.callGuest(8, 0x103568, 0x213abc)) // memset
            return;
    L213abc:
        r[4].ud[0] = sx(r[16].uw[0] + 0xec);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e5d8;
        if (call.callGuest(8, 0x105568, 0x213ad0)) // strcpy
            return;
    L213ad0:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1ac);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e5e0;
        if (call.callGuest(8, 0x105568, 0x213ae4)) // strcpy
            return;
    L213ae4:
        DC_FIELD(CMemoryCardAccess, iconOffsLF, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0x14);
        r[2].ud[0] = 0x60;
        DC_FIELD(CMemoryCardAccess, iconTransRate, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[16].uw[0] + 0xfc);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x213b08)) // memcpy
            return;
    L213b08:
        r[4].ud[0] = sx(r[16].uw[0] + 0x13c);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x213b1c)) // memcpy
            return;
    L213b1c:
        r[4].ud[0] = sx(r[16].uw[0] + 0x16c);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x213b30)) // memcpy
            return;
    L213b30:
        r[4].ud[0] = sx(r[16].uw[0] + 0x19c);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x1033b0, 0x213b44)) // memcpy
            return;
    L213b44:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1f0);
        r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, files[0].name, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x105568, 0x213b54)) // strcpy
            return;
    L213b54:
        r[4].ud[0] = sx(r[16].uw[0] + 0x230);
        r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, files[1].name, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x105568, 0x213b64)) // strcpy
            return;
    L213b64:
        r[4].ud[0] = sx(r[16].uw[0] + 0x270);
        r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, files[2].name, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x105568, 0x213b74)) // strcpy
            return;
    L213b74:
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x213a00, 0x213a20, 0x213a4c, 0x213a78, 0x213abc, 0x213ad0, 0x213ae4, 0x213b08, 0x213b1c, 0x213b30,
               0x213b44, 0x213b54, 0x213b64, 0x213b74);

    // CMemoryCardAccess::GetFuncNo(): a leaf (no calls).
    DC_ROUTINE(0x213be0, "GetFuncNo__17CMemoryCardAccessFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, funcNo, call.ram, r[4].uw[0]));
        return;
    }

    // CMemoryCardAccess::SetVersion(char *): it calls strcpy.
    DC_ROUTINE(0x213db0, "SetVersion__17CMemoryCardAccessFPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x213dc4: goto L213dc4;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
        if (call.callGuest(8, 0x105568, 0x213dc4)) // strcpy
            return;
    L213dc4:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x213db0, 0x213dc4);

    // CMemoryCardAccess::GetVersion(): a leaf (no calls).
    DC_ROUTINE(0x213de0, "GetVersion__17CMemoryCardAccessFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(r[4].uw[0] + 0x1c);
        return;
    }

    // CMemoryCardAccess::Write(): it calls sceMcChdir, sceMcSync, sceMcOpen, sceMcWrite, sceMcFlush, sceMcClose.
    DC_ROUTINE(0x2148e0, "Write__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x214910: goto L214910;
        case 0x214924: goto L214924;
        case 0x214940: goto L214940;
        case 0x214954: goto L214954;
        case 0x214974: goto L214974;
        case 0x214988: goto L214988;
        case 0x214994: goto L214994;
        case 0x2149a8: goto L2149a8;
        case 0x2149b4: goto L2149b4;
        case 0x2149c8: goto L2149c8;
        default: break;
        }
        call.open(0x1c0, saves);
        r[16] = r[4];
        DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x1b8) = 0;
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[4].uw[0]));
        r[5].ud[0] = 1;
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29e640;
        r[7] = {};
        if (call.callGuest(8, 0x11eae8, 0x214910)) // sceMcChdir
            return;
    L214910:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x1bc);
        r[6].ud[0] = sx(call.sp() + 0x1b8);
        if (call.callGuest(8, 0x11e700, 0x214924)) // sceMcSync
            return;
    L214924:
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
        r[5].ud[0] = 1;
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29e660;
        r[7].ud[0] = 0x202;
        if (call.callGuest(8, 0x11e218, 0x214940)) // sceMcOpen
            return;
    L214940:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x1bc);
        r[6].ud[0] = sx(call.sp() + 0x1b8);
        if (call.callGuest(8, 0x11e700, 0x214954)) // sceMcSync
            return;
    L214954:
        DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x1b8);
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x760000;
        r[6].ud[0] = r[2].ud[0] | 0xf800;
        if (call.callGuest(8, 0x11e5c0, 0x214974)) // sceMcWrite
            return;
    L214974:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x1bc);
        r[6].ud[0] = sx(call.sp() + 0x1b8);
        if (call.callGuest(8, 0x11e700, 0x214988)) // sceMcSync
            return;
    L214988:
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x11ed38, 0x214994)) // sceMcFlush
            return;
    L214994:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x1bc);
        r[6].ud[0] = sx(call.sp() + 0x1b8);
        if (call.callGuest(8, 0x11e700, 0x2149a8)) // sceMcSync
            return;
    L2149a8:
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
        if (call.callGuest(8, 0x11e338, 0x2149b4)) // sceMcClose
            return;
    L2149b4:
        r[4] = {};
        r[5].ud[0] = sx(call.sp() + 0x1bc);
        r[6].ud[0] = sx(call.sp() + 0x1b8);
        if (call.callGuest(8, 0x11e700, 0x2149c8)) // sceMcSync
            return;
    L2149c8:
        r[2].ud[0] = 1;
    out:
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x2148e0, 0x214910, 0x214924, 0x214940, 0x214954, 0x214974, 0x214988, 0x214994, 0x2149a8, 0x2149b4,
               0x2149c8);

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
    DC_ROUTINE(0x2154a0, "GetSaveFileInfoFromMc__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21553c: goto L21553c;
        case 0x215550: goto L215550;
        case 0x215564: goto L215564;
        case 0x21557c: goto L21557c;
        case 0x2155b4: goto L2155b4;
        case 0x21560c: goto L21560c;
        case 0x215660: goto L215660;
        case 0x215674: goto L215674;
        case 0x2156b0: goto L2156b0;
        case 0x215728: goto L215728;
        case 0x215734: goto L215734;
        case 0x21578c: goto L21578c;
        case 0x2157c8: goto L2157c8;
        case 0x215828: goto L215828;
        case 0x215810: goto L215810;
        case 0x215870: goto L215870;
        case 0x215880: goto L215880;
        case 0x2158f0: goto L2158f0;
        case 0x21591c: goto L21591c;
        case 0x215930: goto L215930;
        case 0x215948: goto L215948;
        case 0x215964: goto L215964;
        case 0x215990: goto L215990;
        case 0x21597c: goto L21597c;
        case 0x2159c0: goto L2159c0;
        default: break;
        }
        call.open(0x90, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[17].ud[0] = sx((r[4].uw[0] + (((r[5].uw[0] << 3) - r[19].uw[0]) << 3)) + 0x51c); // &files[slot]
        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]) - 0x1);
        r[3].ud[0] = r[2].ud[0] & 0x3;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x4);
            }
        }
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2157b4;
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = 1;
            if (r[3].ud[0] != r[4].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L2159fc;
                }
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(r[20].uw[0] + 0x5c);
                if (call.callGuest(8, 0x105568, 0x21553c)) // strcpy
                    return;
            L21553c:
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29e6a8;
                if (call.callGuest(8, 0x1052f0, 0x215550)) // strcat
                    return;
            L215550:
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5] = r[4];
                r[6] = r[19];
                if (call.callGuest(8, 0x105058, 0x215564)) // sprintf
                    return;
            L215564:
                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[20].uw[0]));
                r[5].ud[0] = 1;
                r[6].ud[0] = sx(call.sp() + 0x60);
                r[7] = r[5];
                if (call.callGuest(8, 0x11e218, 0x21557c)) // sceMcOpen
                    return;
            L21557c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x1);
                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = r[2].uw[0];
                    goto L2159fc;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L215a00;
            }
            r[5].ud[0] = sx(call.sp() + 0x88);
            r[6].ud[0] = sx(call.sp() + 0x8c);
            if (call.callGuest(8, 0x11e700, 0x2155b4)) // sceMcSync
                return;
        L2155b4:
            if (r[2].ud[0] == 0)
                goto L2159fc;
            r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x88));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L215a00;
            }
            r[3].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x8c));
            if (sd(r[3].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xfffffffc);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xfffffffe);
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L215628;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e788;
                if (call.callGuest(8, 0x104698, 0x21560c)) // printf
                    return;
            L21560c:
                DC_FIELD(McFileInfo, used, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x3;
                r[2].ud[0] = 1;
                goto L215a00;
            L215628:
                r[2].ud[0] = sx(0xffffffff);
                goto L215a00;
            }
            DC_FIELD(CMemoryCardAccess, fd, call.ram, r[20].uw[0]) = r[3].uw[0];
            DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[20].uw[0]) = 0;
            r[2].ud[0] = 0x10000;
            r[2].ud[0] = r[2].ud[0] | 0x36a7;
            DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[20].uw[0]) = r[2].uw[0];
            DC_FIELD(CMemoryCardAccess, waitCount, call.ram, r[20].uw[0]) = 0;
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
            r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[20].uw[0]));
            r[5] = {};
            if (call.callGuest(8, 0x103568, 0x215660)) // memset
                return;
        L215660:
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[20].uw[0]));
            r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
            r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[20].uw[0]));
            if (call.callGuest(8, 0x11e4e8, 0x215674)) // sceMcRead
                return;
        L215674:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = r[2].uw[0];
                goto L2159fc;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0x88);
            r[6].ud[0] = sx(call.sp() + 0x8c);
            if (call.callGuest(8, 0x11e700, 0x2156b0)) // sceMcSync
                return;
        L2156b0:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x88));
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L2156dc;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x8c));
                    if (sd(r[2].ud[0]) < 0)
                    {
                    L2156dc:
                        r[2].ud[0] = sx(0xffffffff);
                        goto L215a00;
                    }
                }
                r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[20].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[20].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, waitCount, call.ram, r[20].uw[0]) + 0x1);
                    DC_FIELD(CMemoryCardAccess, waitCount, call.ram, r[20].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, waitCount, call.ram, r[20].uw[0]));
                    r[1].ud[0] = sd(r[2].ud[0]) < 101 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29e7a0;
                        if (call.callGuest(8, 0x104698, 0x215728)) // printf
                            return;
                    L215728:
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[20].uw[0]));
                        if (call.callGuest(8, 0x11e338, 0x215734)) // sceMcClose
                            return;
                    L215734:
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x1);
                            DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = r[2].uw[0];
                            goto L2159fc;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        goto L215a00;
                    }
                }
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[20].uw[0]) + DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x8c));
                DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[20].uw[0]) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[20].uw[0]));
                r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[20].uw[0]))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[20].uw[0]));
                    if (call.callGuest(8, 0x11e338, 0x21578c)) // sceMcClose
                        return;
                L21578c:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x1);
                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = r[2].uw[0];
                        goto L2159fc;
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    goto L215a00;
                L2157b4:
                    r[4].ud[0] = 1;
                    r[5].ud[0] = sx(call.sp() + 0x88);
                    r[6].ud[0] = sx(call.sp() + 0x8c);
                    if (call.callGuest(8, 0x11e700, 0x2157c8)) // sceMcSync
                        return;
                L2157c8:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x88));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L2157f4;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x8c));
                            if (sd(r[2].ud[0]) < 0)
                            {
                            L2157f4:
                                r[2].ud[0] = sx(0xffffffff);
                                goto L215a00;
                            }
                        }
                        r[18] = {};
                        r[16].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
                        goto L215840;
                    L215810:
                        r[4] = r[16];
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = 0x29e508;
                        r[6].ud[0] = 9;
                        if (call.callGuest(8, 0x103318, 0x215828)) // memcmp
                            return;
                    L215828:
                        if (r[2].ud[0] == 0)
                        {
                        }
                        else
                        {
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                        L215840:
                            r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[20].uw[0]))) ? 1 : 0;
                            if (r[2].ud[0] != 0)
                            {
                                if (call.checkpoint(32, 0x215810))
                                    return;
                                goto L215810;
                            }
                        }
                        r[18].ud[0] = sx(r[20].uw[0] + 0x8);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
                        r[2].ud[0] = 0x64;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[4] = r[20];
                            if (call.callGuest(8, 0x213de0, 0x215870)) // CMemoryCardAccess::GetVersion
                                return;
                        L215870:
                            r[4] = r[2];
                            r[5] = r[16];
                            if (call.callGuest(8, 0x105420, 0x215880)) // strcmp
                                return;
                        L215880:
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x1);
                                DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = r[2].uw[0];
                                DC_MEMBER(CMemoryCardAccess, errorStep, call.ram, r[18].uw[0] + 0xc) = DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]);
                                DC_MEMBER(CMemoryCardAccess, errorFileNo, call.ram, r[18].uw[0] + 0x8) = r[19].uw[0];
                                r[2].ud[0] = 1;
                                DC_MEMBER(CMemoryCardAccess, errorKind, call.ram, r[18].uw[0]) = r[2].uw[0];
                                goto L215a00;
                            }
                        }
                        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[20].uw[0]));
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[20].uw[0]));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            DC_MEMBER(CMemoryCardAccess, errorKind, call.ram, r[18].uw[0]) = 3;
                            DC_MEMBER(CMemoryCardAccess, errorFileNo, call.ram, r[18].uw[0] + 0x8) = DC_FIELD(CMemoryCardAccess, fileNo, call.ram, r[20].uw[0]);
                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x1);
                            DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = r[2].uw[0];
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29e7c0;
                            if (call.callGuest(8, 0x104698, 0x2158f0)) // printf
                                return;
                        L2158f0:
                            r[2].ud[0] = 1;
                            goto L215a00;
                        }
                        DC_FIELD(McFileInfo, used, call.ram, r[17].uw[0]) = 1;
                        r[2].ud[0] = sx(r[19].uw[0] + 0x1);
                        DC_FIELD(McFileInfo, number, call.ram, r[17].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
                        r[5] = {};
                        if (call.callGuest(8, 0x157b50, 0x21591c)) // CSaveData::GetCharaName
                            return;
                    L21591c:
                        r[4].ud[0] = sx(r[17].uw[0] + 0x8);
                        r[5] = r[2];
                        r[6].ud[0] = 0x20;
                        if (call.callGuest(8, 0x1033b0, 0x215930)) // memcpy
                            return;
                    L215930:
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
                        r[2].ud[0] = sx(DC_FIELD(CSaveData, mapNo, call.ram, r[2].uw[0]));
                        DC_FIELD(McFileInfo, mapNo, call.ram, r[17].uw[0]) = r[2].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
                        if (call.callGuest(8, 0x157bb0, 0x215948)) // CSaveData::GetPlayTime
                            return;
                    L215948:
                        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                        DC_FIELD(McFileInfo, playTime, call.ram, r[17].uw[0]) = f[0];
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
                        if (call.callGuest(8, 0x1581e0, 0x215964)) // CSaveData::GetDngStatus
                            return;
                    L215964:
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
                        DC_FIELD(McFileInfo, partySize, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                        DC_FIELD(McFileInfo, questSum, call.ram, r[17].uw[0]) = 0;
                        r[16] = {};
                        goto L2159a0;
                        for (;;)
                        {
                        L21597c:
                            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
                            r[5] = r[16];
                            r[6] = {};
                            if (call.callGuest(8, 0x158870, 0x215990)) // CSaveData::QuestDungeon
                                return;
                        L215990:
                            r[3].ud[0] = sx(DC_FIELD(McFileInfo, questSum, call.ram, r[17].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            DC_FIELD(McFileInfo, questSum, call.ram, r[17].uw[0]) = r[2].uw[0];
                            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                        L2159a0:
                            r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x21597c))
                                return;
                        }
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[20].uw[0]));
                        r[5].ud[0] = 6;
                        r[6] = {};
                        if (call.callGuest(8, 0x158870, 0x2159c0)) // CSaveData::QuestDungeon
                            return;
                    L2159c0:
                        r[3].ud[0] = sx(DC_FIELD(McFileInfo, questSum, call.ram, r[17].uw[0]));
                        DC_FIELD(McFileInfo, questSum, call.ram, r[17].uw[0]) = r[3].uw[0] + r[2].uw[0];
                        r[2].ud[0] = sx(DC_FIELD(McFileInfo, questSum, call.ram, r[17].uw[0]));
                        r[1].ud[0] = sd(r[2].ud[0]) < 10000 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x270f;
                            DC_FIELD(McFileInfo, questSum, call.ram, r[17].uw[0]) = r[2].uw[0];
                        }
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) + 0x1);
                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[20].uw[0]) = r[2].uw[0];
                        r[2].ud[0] = 1;
                        goto L215a00;
                    }
                }
            }
        L2159fc:
            r[2] = {};
        }
    L215a00:
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x2154a0, 0x21553c, 0x215550, 0x215564, 0x21557c, 0x2155b4, 0x21560c, 0x215660, 0x215674, 0x2156b0,
               0x215728, 0x215734, 0x21578c, 0x2157c8, 0x215828, 0x215810, 0x215870, 0x215880, 0x2158f0, 0x21591c,
               0x215930, 0x215948, 0x215964, 0x215990, 0x21597c, 0x2159c0);

    // CMemoryCardAccess::DeleteFile(int): it calls sprintf, printf, sceMcDelete, sceMcSync.
    DC_ROUTINE(0x216820, "DeleteFile__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x216864: goto L216864;
        case 0x216890: goto L216890;
        case 0x2168a4: goto L2168a4;
        case 0x2168b8: goto L2168b8;
        case 0x2168e8: goto L2168e8;
        case 0x216900: goto L216900;
        case 0x216950: goto L216950;
        default: break;
        }
        call.open(0x70, saves);
        r[16] = r[4];
        r[6] = r[5];
        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]));
        r[4].ud[0] = 1;
        if (r[2].ud[0] != r[4].ud[0])
        {
            if (r[2].ud[0] != 0)
            {
                goto L216968;
            }
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = 0x293e00;
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[3].ud[0] = 4;
            for (;;)
            {
            L216864:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x216864))
                    return;
            }
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5] = r[4];
            if (call.callGuest(8, 0x105058, 0x216890)) // sprintf
                return;
        L216890:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e888;
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x104698, 0x2168a4)) // printf
                return;
        L2168a4:
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x11ec60, 0x2168b8)) // sceMcDelete
                return;
        L2168b8:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L216968;
            }
            r[4].ud[0] = 1;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, 0x11e700, 0x2168e8)) // sceMcSync
                return;
        L2168e8:
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0x6c);
            r[6].ud[0] = sx(call.sp() + 0x68);
            if (call.callGuest(8, 0x11e700, 0x216900)) // sceMcSync
                return;
        L216900:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x6c));
                r[2].ud[0] = 0xf;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x68));
                    if (sd(r[2].ud[0]) >= 0)
                        goto L21695c;
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, waitCount, call.ram, r[16].uw[0]) + 0x1);
                    DC_FIELD(CMemoryCardAccess, waitCount, call.ram, r[16].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, waitCount, call.ram, r[16].uw[0]));
                    r[1].ud[0] = sd(r[2].ud[0]) < 121 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29e898;
                        if (call.callGuest(8, 0x104698, 0x216950)) // printf
                            return;
                    L216950:
                        r[2].ud[0] = 1;
                        goto L21696c;
                    L21695c:
                        r[2].ud[0] = 1;
                        goto L21696c;
                    }
                }
            }
        }
    L216968:
        r[2] = {};
    L21696c:
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x216820, 0x216864, 0x216890, 0x2168a4, 0x2168b8, 0x2168e8, 0x216900, 0x216950);

    // CMemoryCardAccess::GetMsgNo(int): it calls CMemoryCardAccess::GetFuncNo.
    DC_ROUTINE(0x216980, "GetMsgNo__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2169a0: goto L2169a0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        r[16] = {};
        if (call.callGuest(8, 0x213be0, 0x2169a0)) // CMemoryCardAccess::GetFuncNo
            return;
    L2169a0:
        r[1].ud[0] = r[2].ud[0] < 0xf ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29e8b0;
            r[2].ud[0] = sx(word(call, (r[2].uw[0] << 2) + r[3].uw[0]));
            switch (r[2].uw[0]) // a jump table
            {
            case 0x216a2c: goto L216a2c;
            case 0x2169c8: goto L2169c8;
            case 0x2169d4: goto L2169d4;
            case 0x2169e0: goto L2169e0;
            case 0x2169ec: goto L2169ec;
            case 0x2169f8: goto L2169f8;
            case 0x216a1c: goto L216a1c;
            case 0x216a28: goto L216a28;
            case 0x216a04: goto L216a04;
            case 0x216a10: goto L216a10;
            default: break;
            }
            call.tailCall(r[2].uw[0]); // not a case of the table: dispatched (bozo_call_indirect)
            return;
        L2169c8:
            r[16].ud[0] = sx(r[17].uw[0] + 0x5);
            goto L216a2c;
        L2169d4:
            r[16].ud[0] = sx(r[17].uw[0] + 0xb);
            goto L216a2c;
        L2169e0:
            r[16].ud[0] = sx(r[17].uw[0] + 0x5);
            goto L216a2c;
        L2169ec:
            r[16].ud[0] = sx(r[17].uw[0] + 0xb);
            goto L216a2c;
        L2169f8:
            r[16].ud[0] = sx(r[17].uw[0] + 0x15);
            goto L216a2c;
        L216a04:
            r[16].ud[0] = sx(r[17].uw[0] + 0x23);
            goto L216a2c;
        L216a10:
            r[16].ud[0] = sx(r[17].uw[0] + 0x27);
            goto L216a2c;
        L216a1c:
            r[16].ud[0] = sx(r[17].uw[0] + 0x29);
            goto L216a2c;
        L216a28:
            r[16].ud[0] = sx(r[17].uw[0] + 0x2b);
        }
    L216a2c:
        r[2] = r[16];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x216980, 0x2169a0);

    // CMemoryCardAccess::McError(int): it calls printf, CMemoryCardAccess::GetFuncNo.
    DC_ROUTINE(0x216a50, "McError__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x216ad0: goto L216ad0;
        case 0x216af0: goto L216af0;
        case 0x216b10: goto L216b10;
        case 0x216b28: goto L216b28;
        case 0x216b40: goto L216b40;
        case 0x216b68: goto L216b68;
        case 0x216b84: goto L216b84;
        case 0x216b90: goto L216b90;
        case 0x216bb0: goto L216bb0;
        case 0x216bc4: goto L216bc4;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16].ud[0] = sx(r[18].uw[0] + 0x8);
        r[2].ud[0] = sx(0xfffffff8);
        if (r[17].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(0xfffffffb);
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xfffffffc);
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xfffffffd);
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xfffffff4);
                        if (r[17].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = sx(0xfffffffe);
                            if (r[17].ud[0] != r[2].ud[0])
                            {
                                goto L216b40;
                            }
                        }
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29e8f0;
                        if (call.callGuest(8, 0x104698, 0x216ad0)) // printf
                            return;
                    L216ad0:
                        r[2].ud[0] = 6;
                        DC_MEMBER(CMemoryCardAccess, errorKind, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L216b40;
                    }
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e900;
                    if (call.callGuest(8, 0x104698, 0x216af0)) // printf
                        return;
                L216af0:
                    r[2].ud[0] = 4;
                    DC_MEMBER(CMemoryCardAccess, errorKind, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L216b40;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e930;
                if (call.callGuest(8, 0x104698, 0x216b10)) // printf
                    return;
            L216b10:
                goto L216b40;
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e950;
            if (call.callGuest(8, 0x104698, 0x216b28)) // printf
                return;
        L216b28:
        }
        else
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e970;
            if (call.callGuest(8, 0x104698, 0x216b40)) // printf
                return;
        }
    L216b40:
        r[1].ud[0] = sd(r[17].ud[0]) < -10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_MEMBER(CMemoryCardAccess, errorKind, call.ram, r[16].uw[0]) = 7;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e980;
            r[5] = r[17];
            if (call.callGuest(8, 0x104698, 0x216b68)) // printf
                return;
        }
    L216b68:
        if (sd(r[17].ud[0]) < 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e9b0;
            r[5] = r[17];
            if (call.callGuest(8, 0x104698, 0x216b84)) // printf
                return;
        L216b84:
            r[4] = r[18];
            if (call.callGuest(8, 0x213be0, 0x216b90)) // CMemoryCardAccess::GetFuncNo
                return;
        L216b90:
            DC_MEMBER(CMemoryCardAccess, errorFuncNo, call.ram, r[16].uw[0] + 0x4) = r[2].uw[0];
            DC_MEMBER(CMemoryCardAccess, errorStep, call.ram, r[16].uw[0] + 0xc) = DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e9c0;
            r[5].ud[0] = sx(DC_MEMBER(CMemoryCardAccess, errorFuncNo, call.ram, r[16].uw[0] + 0x4));
            if (call.callGuest(8, 0x104698, 0x216bb0)) // printf
                return;
        L216bb0:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e9d0;
            r[5].ud[0] = sx(DC_MEMBER(CMemoryCardAccess, errorStep, call.ram, r[16].uw[0] + 0xc));
            if (call.callGuest(8, 0x104698, 0x216bc4)) // printf
                return;
        L216bc4:
            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fileNo, call.ram, r[18].uw[0]));
            DC_MEMBER(CMemoryCardAccess, errorFileNo, call.ram, r[16].uw[0] + 0x8) = r[2].uw[0];
        }
        r[2] = {};
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x216a50, 0x216ad0, 0x216af0, 0x216b10, 0x216b28, 0x216b40, 0x216b68, 0x216b84, 0x216b90, 0x216bb0,
               0x216bc4);

    // CMemoryCardAccess::DmySync(): it calls sceMcSync.
    DC_ROUTINE(0x216bf0, "DmySync__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x216c18: goto L216c18;
        case 0x216c04: goto L216c04;
        default: break;
        }
        call.open(0x20, saves);
        r[3] = {};
        goto L216c1c;
        for (;;)
        {
        L216c04:
            r[4] = {};
            r[5].ud[0] = sx(call.sp() + 0x18);
            r[6].ud[0] = sx(call.sp() + 0x1c);
            if (call.callGuest(8, 0x11e700, 0x216c18)) // sceMcSync
                return;
        L216c18:
            r[3] = r[2];
        L216c1c:
            if (r[3].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x216c04))
                return;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x216bf0, 0x216c18, 0x216c04);

    // CMemoryCardAccess::McUnFormatForDebug(): it calls sceMcUnformat, sceMcSync, printf.
    DC_ROUTINE(0x216c40, "McUnFormatForDebug__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x216c7c: goto L216c7c;
        case 0x216cb4: goto L216cb4;
        case 0x216cc4: goto L216cc4;
        case 0x216ce0: goto L216ce0;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]));
        r[5].ud[0] = 1;
        if (r[2].ud[0] != r[5].ud[0])
        {
            if (r[2].ud[0] != 0)
            {
                goto L216d38;
            }
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
            if (call.callGuest(8, 0x11f020, 0x216c7c)) // sceMcUnformat
                return;
        L216c7c:
            DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x24) = r[2].uw[0];
            r[2].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x24));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L216d38;
            }
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0x24);
            r[6].ud[0] = sx(call.sp() + 0x2c);
            if (call.callGuest(8, 0x11e700, 0x216cb4)) // sceMcSync
                return;
        L216cb4:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e9e0;
            if (call.callGuest(8, 0x104698, 0x216cc4)) // printf
                return;
        L216cc4:
        }
        else
        {
            r[4] = r[5];
            r[5].ud[0] = sx(call.sp() + 0x28);
            r[6].ud[0] = sx(call.sp() + 0x2c);
            if (call.callGuest(8, 0x11e700, 0x216ce0)) // sceMcSync
                return;
        L216ce0:
            DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x24) = r[2].uw[0];
            r[2].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x24));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(McSyncCommand, command, call.ram, call.sp() + 0x28));
                r[2].ud[0] = 0x11;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(DC_MEMBER(McSyncResult, result, call.ram, call.sp() + 0x2c));
                        if (sd(r[2].ud[0]) < 0)
                            goto L216d38;
                    }
                    r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[16].uw[0]));
                    word(call, ((((r[3].uw[0] << 3) + r[3].uw[0]) << 2) + r[16].uw[0]) + 0x4dc) = 0;
                    r[2].ud[0] = 1;
                    goto L216d3c;
                }
            }
        }
    L216d38:
        r[2] = {};
    L216d3c:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x216c40, 0x216c7c, 0x216cb4, 0x216cc4, 0x216ce0);

    // DrawObjectVibe(int, int, CTexture *, RECT, unsigned char, int): it calls DrawObjectVibe.
    DC_ROUTINE(0x216ed0, "DrawObjectVibe__FiiP8CTexture4RECTUci", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x216f28: goto L216f28;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(call.sp() + 0x10);
        f[3] = DC_FIELD(ScreenRect, x, call.ram, r[7].uw[0]);
        f[2] = DC_FIELD(ScreenRect, y, call.ram, r[7].uw[0]);
        f[1] = DC_FIELD(ScreenRect, width, call.ram, r[7].uw[0]);
        f[0] = DC_FIELD(ScreenRect, height, call.ram, r[7].uw[0]);
        word(call, r[2].uw[0]) = f[3];
        word(call, r[2].uw[0] + 0x4) = f[2];
        word(call, r[2].uw[0] + 0x8) = f[1];
        word(call, r[2].uw[0] + 0xc) = f[0];
        r[10].ud[0] = sx(word(call, call.sp() + 0x1c));
        r[7].ud[0] = sx(word(call, call.sp() + 0x18));
        r[3].ud[0] = sx(word(call, call.sp() + 0x14));
        r[2].ud[0] = sx(word(call, call.sp() + 0x10));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = r[3].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = r[7].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = r[10].uw[0];
        r[7].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x216d90, 0x216f28)) // DrawObjectVibe
            return;
    L216f28:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x216ed0, 0x216f28);

    // DrawMenuObjectVibe(int, int, int, int): it calls CTextureManager::GetTexture, DrawObjectVibe.
    DC_ROUTINE(0x216f40, "DrawMenuObjectVibe__Fiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x216f88: goto L216f88;
        case 0x216fcc: goto L216fcc;
        case 0x216fec: goto L216fec;
        default: break;
        }
        call.open(0x70, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[20] = r[7];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e9f0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x216f88)) // CTextureManager::GetTexture
            return;
    L216f88:
        r[19] = r[2];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[20].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0x28;
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[2].uw[0];
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[18].uw[0] + 0x5);
            r[5].ud[0] = sx(r[17].uw[0] + 0x3);
            r[6] = r[19];
            r[7].ud[0] = sx(call.sp() + 0x60);
            r[8] = {};
            r[9].ud[0] = 0x64;
            if (call.callGuest(8, 0x216d90, 0x216fcc)) // DrawObjectVibe
                return;
        }
    L216fcc:
        r[4] = r[18];
        r[5] = r[17];
        r[6] = r[19];
        r[7].ud[0] = sx(call.sp() + 0x60);
        r[8].ud[0] = 0x80;
        r[9] = r[8];
        if (call.callGuest(8, 0x216d90, 0x216fec)) // DrawObjectVibe
            return;
    L216fec:
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x216f40, 0x216f88, 0x216fcc, 0x216fec);

    // DrawMenuHelpWindow(CTexture *, int, int, int, float, float, int): it calls fptosi, DrawMenu2DSprite.
    DC_ROUTINE(0x217010, "DrawMenuHelpWindow__FP8CTextureiiiffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x2170ac: goto L2170ac;
        case 0x2170f4: goto L2170f4;
        case 0x217120: goto L217120;
        case 0x21713c: goto L21713c;
        case 0x21717c: goto L21717c;
        case 0x2171ac: goto L2171ac;
        case 0x2171d0: goto L2171d0;
        case 0x2171fc: goto L2171fc;
        case 0x21720c: goto L21720c;
        case 0x217228: goto L217228;
        case 0x217254: goto L217254;
        case 0x217278: goto L217278;
        case 0x217290: goto L217290;
        case 0x2172d4: goto L2172d4;
        case 0x217304: goto L217304;
        case 0x217320: goto L217320;
        case 0x217364: goto L217364;
        default: break;
        }
        call.open(0x1b0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        if (r[5].ud[0] == 0)
        {
            r[16].ud[0] = 0x18;
        }
        else
        {
            r[2].ud[0] = 1;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[16] = {};
                goto L21707c;
            }
            r[16].ud[0] = 0x30;
        }
    L21707c:
        r[2].ud[0] = 0x41c00000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fmul(call.ctx, f[0], f[12]);
        f[21] = bozo::fmul(call.ctx, f[0], f[13]);
        r[17].ud[0] = sx(r[20].uw[0] + 0x18);
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[21]);
        if (call.callGuest(8, 0x1110b0, 0x2170ac)) // fptosi
            return;
    L2170ac:
        r[18] = r[2];
        if (r[22].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[16].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x2170f4)) // DrawMenu2DSprite
                return;
        L2170f4:
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x217120)) // fptosi
                return;
        L217120:
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x21713c)) // DrawMenu2DSprite
                return;
        L21713c:
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[3].uw[0];
            r[2].ud[0] = 0x30;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[18].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6].ud[0] = sx(call.sp() + 0xe0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x21717c)) // DrawMenu2DSprite
                return;
        L21717c:
            r[21].ud[0] = sx(r[21].uw[0] + 0x18);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0x30;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0;
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[20].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x2171ac)) // fptosi
                return;
        L2171ac:
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[2].uw[0];
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = sx(call.sp() + 0x100);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x2171d0)) // DrawMenu2DSprite
                return;
        L2171d0:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0x30;
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[17].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x2171fc)) // fptosi
                return;
        L2171fc:
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[2].uw[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x21720c)) // fptosi
                return;
        L21720c:
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0x110);
            r[6].ud[0] = sx(call.sp() + 0x120);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x217228)) // DrawMenu2DSprite
                return;
        L217228:
            r[2].ud[0] = 0x30;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[2].uw[0];
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[18].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x217254)) // fptosi
                return;
        L217254:
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[2].uw[0];
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0x130);
            r[6].ud[0] = sx(call.sp() + 0x140);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x217278)) // DrawMenu2DSprite
                return;
        L217278:
            f[0] = bozo::ps2f::fromInt(r[21].uw[0]);
            f[12] = bozo::fadd(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x217290)) // fptosi
                return;
        L217290:
            r[21] = r[2];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = 0x48;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = 0;
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0x150);
            r[6].ud[0] = sx(call.sp() + 0x160);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x2172d4)) // DrawMenu2DSprite
                return;
        L2172d4:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = 0x48;
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[17].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[2].uw[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x217304)) // fptosi
                return;
        L217304:
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0x170);
            r[6].ud[0] = sx(call.sp() + 0x180);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x217320)) // DrawMenu2DSprite
                return;
        L217320:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = 0x48;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = 0x30;
            r[2].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[18].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
            r[4] = r[22];
            r[5].ud[0] = sx(call.sp() + 0x190);
            r[6].ud[0] = sx(call.sp() + 0x1a0);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x217364)) // DrawMenu2DSprite
                return;
        }
    L217364:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x217010, 0x2170ac, 0x2170f4, 0x217120, 0x21713c, 0x21717c, 0x2171ac, 0x2171d0, 0x2171fc, 0x21720c,
               0x217228, 0x217254, 0x217278, 0x217290, 0x2172d4, 0x217304, 0x217320, 0x217364);

    // MenuHelpWinDraw(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_ROUTINE(0x2173a0, "MenuHelpWinDraw__FiiffiiiP8CTexture", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x217404: goto L217404;
        case 0x217420: goto L217420;
        case 0x21748c: goto L21748c;
        case 0x2174d4: goto L2174d4;
        case 0x217518: goto L217518;
        case 0x217560: goto L217560;
        case 0x2175ac: goto L2175ac;
        case 0x2175f4: goto L2175f4;
        case 0x21763c: goto L21763c;
        case 0x217688: goto L217688;
        case 0x2176d0: goto L2176d0;
        default: break;
        }
        call.open(0x1e0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[5];
        f[20] = f[13];
        r[17] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[18] = r[9];
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[12]);
        if (call.callGuest(8, 0x1110b0, 0x217404)) // fptosi
            return;
    L217404:
        r[23] = r[2];
        r[2].ud[0] = 0x41b00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x217420)) // fptosi
            return;
    L217420:
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[16].ud[0] = sx(r[21].uw[0] + 0x16);
        r[30].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        if (r[18].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[19].uw[0];
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            r[3].ud[0] = sx((r[17].uw[0] << 2) + r[17].uw[0]);
            r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x21748c)) // DrawMenu2DSprite
                return;
        L21748c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[19].uw[0] + 0x16;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = 0x14;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2174d4)) // DrawMenu2DSprite
                return;
        L2174d4:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[19].uw[0] + 0x2a;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[30].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0x110);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217518)) // DrawMenu2DSprite
                return;
        L217518:
            r[22].ud[0] = sx(r[22].uw[0] + 0x18);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[20].uw[0] + 0x16;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[19].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = 0x10;
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x120);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217560)) // DrawMenu2DSprite
                return;
        L217560:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[20].uw[0] + 0x16;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[19].uw[0] + 0x16;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = 0x10;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = 0x14;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[23].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x140);
            r[6].ud[0] = sx(call.sp() + 0x150);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2175ac)) // DrawMenu2DSprite
                return;
        L2175ac:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[20].uw[0] + 0x16;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[19].uw[0] + 0x2a;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = 0x10;
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[30].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x160);
            r[6].ud[0] = sx(call.sp() + 0x170);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2175f4)) // DrawMenu2DSprite
                return;
        L2175f4:
            r[22].ud[0] = sx(r[22].uw[0] + r[23].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[20].uw[0] + 0x26;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[19].uw[0];
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x180);
            r[6].ud[0] = sx(call.sp() + 0x190);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x21763c)) // DrawMenu2DSprite
                return;
        L21763c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[20].uw[0] + 0x26;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = r[19].uw[0] + 0x16;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = 0x14;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x1a0);
            r[6].ud[0] = sx(call.sp() + 0x1b0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217688)) // DrawMenu2DSprite
                return;
        L217688:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1d0) = r[20].uw[0] + 0x26;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1d4) = r[19].uw[0] + 0x2a;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1d8) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1dc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1c4) = r[30].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            r[6].ud[0] = sx(call.sp() + 0x1d0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2176d0)) // DrawMenu2DSprite
                return;
        }
    L2176d0:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x1e0, saves);
    }
    DC_RESUMES(0x2173a0, 0x217404, 0x217420, 0x21748c, 0x2174d4, 0x217518, 0x217560, 0x2175ac, 0x2175f4, 0x21763c,
               0x217688, 0x2176d0);

    // DrawObjectVibe(int, int, CTexture *, CRect<i>, unsigned char, int): it calls cosf, sinf, fptosi,
    // DrawMenu2DSprite.
    DC_ROUTINE(0x216d90, "DrawObjectVibe__FiiP8CTexture8CRect<i>Uci", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x216dec: goto L216dec;
        case 0x216e24: goto L216e24;
        case 0x216e58: goto L216e58;
        case 0x216e68: goto L216e68;
        case 0x216e98: goto L216e98;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[8];
        r[16] = r[9];
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[7].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        f[1] = bozo::ps2f::fromInt(world().cursorVibeCnt);
        f[0] = gpWord(call, -0x7e4c);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x11d6b0, 0x216dec)) // cosf
            return;
    L216dec:
        r[2].ud[0] = 0x40e00000;
        f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[0]);
        f[20] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(r[20].uw[0]), f[1]);
        f[1] = bozo::ps2f::fromInt(world().cursorVibeCnt);
        f[0] = gpWord(call, -0x7e48);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x11d8a0, 0x216e24)) // sinf
            return;
    L216e24:
        r[2].ud[0] = 0x40a00000;
        f[1] = bozo::fmul(call.ctx, r[2].uw[0], f[0]);
        f[0] = bozo::ps2f::fromInt(r[19].uw[0]);
        f[21] = bozo::fadd(call.ctx, f[0], f[1]);
        r[20].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c));
        r[19].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78));
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x216e58)) // fptosi
            return;
    L216e58:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = r[2].uw[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x216e68)) // fptosi
            return;
    L216e68:
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[19].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[20].uw[0];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7] = r[17];
        r[8] = r[17];
        r[9] = r[17];
        r[10] = r[16];
        if (call.callGuest(8, 0x22cf90, 0x216e98)) // DrawMenu2DSprite
            return;
    L216e98:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x216d90, 0x216dec, 0x216e24, 0x216e58, 0x216e68, 0x216e98);
}
