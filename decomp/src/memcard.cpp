// The memory card's steps (CMemoryCardAccess), one a frame: the type search (SearchMcType: sceMcGetInfo, its result,
// whether the card's format changed since the search began) and the save directory's creation (MakeDir). What they
// keep across frames (the format at the search's start; the directory's file being written, and its flag) left
// guest RAM for the native world (world.h: mc...); these routines are its only readers and writers.
#include "dc/decomp/routine.h"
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
        auto info = [&](uint32_t off) -> uint32_t & { return word(call, r[16].uw[0] + off); };
        auto step = [&]() -> uint32_t & { return word(call, r[17].uw[0] + 0xc4); };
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
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(r[4].uw[0] + r[3].uw[0] * 36);
        r[16].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xc4));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(info(8));
            w.mcWasFormatted = static_cast<int32_t>(r[2].uw[0]);
        }
        r[3].ud[0] = sx(step());
        r[2].ud[0] = r[3].ud[0] & 1;
        if (sd(r[3].ud[0]) < 0 && r[2].ud[0] != 0)
            r[2].ud[0] = sx(r[2].uw[0] - 2);
        r[4].ud[0] = 1;
        if (r[2].ud[0] == r[4].ud[0])
            goto wait;
        if (r[2].ud[0] != 0)
            goto searching;
        r[4] = r[16];
        r[5] = r[0];
        r[6].ud[0] = 4;
        if (call.callGuest(8, kMemset, 0x213e7c))
            return;
    cleared:
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(r[16].uw[0] + 4);
        r[7].ud[0] = sx(r[16].uw[0] + 0x18);
        r[8].ud[0] = sx(r[16].uw[0] + 8);
        if (call.callGuest(8, kMcGetInfo, 0x213e98))
            return;
    asked:
        r[2].ud[0] = sx(step() + (r[2].ud[0] != 0 ? 2 : 1));
        step() = r[2].uw[0];
        goto searching;
    wait:
        r[5].ud[0] = sx(call.sp() + 0x38);
        r[6].ud[0] = sx(call.sp() + 0x3c);
        if (call.callGuest(8, kMcSync, 0x213ed8))
            return;
    synced:
        if (r[2].ud[0] == 0)
            goto searching;
        r[2].ud[0] = sx(word(call, call.sp() + 0x38));
        r[4].ud[0] = 1;
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[5] = r[0];
            r[6] = r[0];
            if (call.callGuest(8, kMcSync, 0x213f00))
                return;
            goto searching;
        }
        info(0) = r[4].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
        info(0x20) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0x3c));
        r[2].ud[0] = sx(0xfffffffeu);
        if (r[3].ud[0] == r[2].ud[0])
            info(8) = 0; // -2: unformatted
        else
        {
            r[2].ud[0] = sx(0xffffffffu);
            if (r[3].ud[0] == r[2].ud[0])
                info(8) = r[4].uw[0]; // -1: formatted
            else if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < -10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    info(0) = 0; // no card
            }
        }
        r[2].ud[0] = sx(step() + 1);
        step() = r[2].uw[0];
        r[4].ud[0] = sx(step());
        r[2].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(info(0));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(info(8));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = was();
                    if (r[2].ud[0] != 0 && r[3].ud[0] != 0)
                        info(0xc) = 0;
                    r[2].ud[0] = was();
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(info(8));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            info(0xc) = 1;
                        }
                    }
                    r[2].ud[0] = 1;
                    goto done;
                }
            }
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto searching;
        r[2].ud[0] = was();
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(info(8));
            if (r[2].ud[0] != 0)
                info(0xc) = 0;
        }
        r[2].ud[0] = was();
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(info(8));
            if (r[2].ud[0] == 0)
                info(0xc) = 0;
        }
        r[2].ud[0] = was();
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(info(8));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                info(0xc) = 1;
            }
        }
        r[2].ud[0] = was();
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(info(8));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffffu);
                info(0xc) = r[2].uw[0];
            }
        }
        r[2].ud[0] = 1;
        goto done;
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
        const auto self = [&](uint32_t off) -> uint32_t & { return word(call, r[16].uw[0] + off); };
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
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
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
        r[4].ud[0] = sx(self(0xc4));
        r[1].ud[0] = r[4].ud[0] < 0x16 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto zero;
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = sx(0x29e730);
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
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
        r[4].ud[0] = sx(self(0));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(r[16].uw[0] + 0x3c);
        if (call.callGuest(8, kMcChdir, 0x214d90))
            return;
    chdirAsked:
        if (r[2].ud[0] != 0)
            goto fail;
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
        if (sd(r[2].ud[0]) < 0)
            goto fail;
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
        r[4].ud[0] = sx(self(0));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(call.sp() + 0x20);
        r[7].ud[0] = sx(r[16].uw[0] + 0x7c);
        if (call.callGuest(8, kMcMkdir, 0x214e40))
            return;
    mkdirAsked:
        if (r[2].ud[0] != 0)
            goto fail;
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
        r[4].ud[0] = sx(self(0));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(r[16].uw[0] + 0x3c);
        r[7].ud[0] = 0x202;
        if (call.callGuest(8, kMcOpen, 0x214ecc))
            return;
    iconOpened:
        local(0xac) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xac));
        if (r[2].ud[0] != 0)
            goto fail;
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
        self(0xc8) = r[2].uw[0]; // the descriptor
        self(0xe4) = 0;
        r[6].ud[0] = 0x40;
        self(0xe8) = 0x40;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da0840);
        r[5] = r[0];
        if (call.callGuest(8, kMemset, 0x214f70))
            return;
    cleared:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        *at(call.ram, 0x1da0851, 1) = 1;
        r[4].ud[0] = sx(self(0xc8));
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = sx(0x1da0840);
        r[6].ud[0] = sx(self(0xe8));
        if (call.callGuest(8, kMcWrite, 0x214f94))
            return;
    iconWritten:
        if (r[2].ud[0] != 0)
            goto fail;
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
        r[3].ud[0] = sx(self(0xe4));
        r[2].ud[0] = sx(local(0xa8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        self(0xe4) = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29e6f0);
        r[5].ud[0] = sx(self(0xe8));
        if (call.callGuest(8, kPrintf, 0x21502c))
            return;
    iconSaid:
        r[3].ud[0] = sx(self(0xe4));
        r[2].ud[0] = sx(self(0xe8));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto zero;
        r[4].ud[0] = sx(self(0xc8));
        if (call.callGuest(8, kMcClose, 0x21504c))
            return;
    iconClosed:
        if (r[2].ud[0] != 0)
            goto fail;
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
        r[4].ud[0] = sx(self(0));
        r[5].ud[0] = 1;
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29e700);
        r[7].ud[0] = 0x202;
        if (call.callGuest(8, kMcOpen, 0x2150dc))
            return;
    sysOpened:
        if (r[2].ud[0] != 0)
            goto fail;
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
        self(0xc8) = r[2].uw[0];
        self(0xe4) = 0;
        r[2].ud[0] = 0x3c4;
        self(0xe8) = 0x3c4;
        r[4].ud[0] = sx(self(0xc8));
        r[5].ud[0] = sx(r[16].uw[0] + 0xec);
        r[6].ud[0] = sx(self(0xe8));
        if (call.callGuest(8, kMcWrite, 0x215194))
            return;
    sysWritten:
        if (r[2].ud[0] != 0)
            goto fail;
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
        r[3].ud[0] = sx(self(0xe4));
        r[2].ud[0] = sx(local(0xa8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        self(0xe4) = r[2].uw[0];
        r[3].ud[0] = sx(self(0xe4));
        r[2].ud[0] = sx(self(0xe8));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto zero;
        r[4].ud[0] = sx(self(0xc8));
        if (call.callGuest(8, kMcFlush, 0x215238))
            return;
    sysFlushed:
        if (r[2].ud[0] != 0)
            goto fail;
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
        r[4].ud[0] = sx(self(0xc8));
        if (call.callGuest(8, kMcClose, 0x2152b8))
            return;
    sysClosed:
        local(0xac) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xac));
        if (r[2].ud[0] != 0)
            goto fail;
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
        r[2].ud[0] = sx(static_cast<uint32_t>(w.mcDirFile));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        w.mcDirFile = static_cast<int32_t>(r[2].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.mcDirFile));
        r[1].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            goto out;
        }
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[4].ud[0] = sx(self(0));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x4b0));
        r[7].ud[0] = 0x203;
        if (call.callGuest(8, kMcOpen, 0x215378))
            return;
    fileOpened:
        local(0xac) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xac));
        if (r[2].ud[0] != 0)
            goto fail;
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
        self(0xc8) = r[2].uw[0];
        self(0xe4) = 0;
        entry();
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4b8));
        self(0xe8) = r[2].uw[0];
        entry();
        r[4].ud[0] = sx(self(0xc8));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x4b4));
        r[6].ud[0] = sx(self(0xe8));
        if (call.callGuest(8, kMcWrite, 0x215450))
            return;
    fileWritten:
        local(0xac) = r[2].uw[0];
        r[2].ud[0] = sx(local(0xac));
        if (r[2].ud[0] != 0)
            goto fail;
        // fall through to the next step

    advance:
        r[2].ud[0] = sx(self(0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        self(0xc4) = r[2].uw[0];
    zero:
        r[2] = r[0];
        goto out;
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
        if (r[2].ud[0] == r[3].ud[0])
            goto L213620;
        if (r[2].ud[0] == 0)
            goto L213604;
        goto L213620;
    L213604:
        r[4].ud[0] = sx(r[16].uw[0] + 0x3c);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e4d0;
        if (call.callGuest(8, 0x105568, 0x213618)) // strcpy
            return;
    L213618:
        goto L213634;
    L213620:
        r[4].ud[0] = sx(r[16].uw[0] + 0x3c);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e4f0;
        if (call.callGuest(8, 0x105568, 0x213634)) // strcpy
            return;
    L213634:
        r[4].ud[0] = sx(r[16].uw[0] + 0x5c);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e508;
        if (call.callGuest(8, 0x105568, 0x213648)) // strcpy
            return;
    L213648:
        r[3] = {};
        goto L213660;
    L213654:
        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        byte(call, r[2].uw[0] + 0x7c) = static_cast<uint8_t>(0);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L213660:
        r[2].ud[0] = sd(r[3].ud[0]) < 64 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x213654))
                return;
            goto L213654;
        }
        word(call, r[16].uw[0]) = 0;
        word(call, r[16].uw[0] + 0x4) = 0;
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[16].uw[0] + 0xc8) = r[2].uw[0];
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
        r[2].ud[0] = 1;
        word(call, r[16].uw[0] + 0xbc) = r[2].uw[0];
        r[2].ud[0] = 0x3d;
        word(call, r[16].uw[0] + 0xe0) = r[2].uw[0];
        word(call, r[16].uw[0] + 0xc4) = 0;
        word(call, r[16].uw[0] + 0xd0) = 0;
        word(call, r[16].uw[0] + 0xd8) = 0;
        word(call, r[16].uw[0] + 0xdc) = 0;
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef80;
        word(call, r[16].uw[0] + 0xcc) = r[2].uw[0];
        word(call, r[16].uw[0] + 0xe4) = 0;
        word(call, r[16].uw[0] + 0xe8) = 0;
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
        word(call, r[16].uw[0] + 0x4d4) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x4f8) = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29e530;
        r[2].ud[0] = 0x10000;
        r[5].ud[0] = r[2].ud[0] | 0x31c0;
        if (call.callGuest(8, 0x104698, 0x213738)) // printf
            return;
    L213738:
        goto out;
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
        word(call, r[4].uw[0] + 0xbc) = r[5].uw[0];
        word(call, r[4].uw[0] + 0xc4) = 0;
        r[2].ud[0] = 1;
        if (r[5].ud[0] != r[2].ud[0])
            goto L213bb4;
        r[2].ud[0] = 0x3d;
        word(call, r[4].uw[0] + 0xe0) = r[2].uw[0];
    L213bb4:
        r[4].ud[0] = 1;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x11e700, 0x213bc8)) // sceMcSync
            return;
    L213bc8:
        goto out;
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
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0xbc));
        r[1].ud[0] = r[5].ud[0] < 0x10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L213d60;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x29e600;
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        {
            const uint32_t target = r[2].uw[0];
            if (call.checkpoint(8, target))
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
            call.callGuest(8, target, 0);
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
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (call.callGuest(8, 0x215b90, 0x213c94)) // CMemoryCardAccess::SaveToMc
            return;
    L213c94:
        r[17] = r[2];
        goto L213d60;
    L213ca0:
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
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
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        if (r[2].ud[0] != 0)
            goto L213cf8;
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        goto L213d00;
    L213cf8:
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
    L213d00:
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
    L213d60:
        r[5].ud[0] = 1;
        if (r[17].ud[0] != r[5].ud[0])
            goto L213d84;
        word(call, r[16].uw[0] + 0xc4) = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x213b90, 0x213d7c)) // CMemoryCardAccess::SetFuncNo
            return;
    L213d7c:
        goto L213d94;
    L213d84:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x216a50, 0x213d94)) // CMemoryCardAccess::McError
            return;
    L213d94:
        r[2] = r[17];
        goto out;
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
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc4));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2142a8;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2141ac;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto L214148;
        if (r[3].ud[0] == 0)
            goto L2140f4;
        goto L214308;
    L2140f4:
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
        word(call, r[16].uw[0] + 0x10) = 0;
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[17].uw[0] + 0xc4) = r[2].uw[0];
        goto L214308;
    L214148:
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
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7].ud[0] = sx(r[17].uw[0] + 0x7c);
        if (call.callGuest(8, 0x11eae8, 0x214184)) // sceMcChdir
            return;
    L214184:
        if (r[2].ud[0] != 0)
            goto L2141a0;
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[17].uw[0] + 0xc4) = r[2].uw[0];
        goto L214308;
    L2141a0:
        r[2].ud[0] = sx(0xffffffff);
        goto L21430c;
    L2141ac:
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(call.sp() + 0x178);
        r[6].ud[0] = sx(call.sp() + 0x17c);
        if (call.callGuest(8, 0x11e700, 0x2141c0)) // sceMcSync
            return;
    L2141c0:
        if (r[2].ud[0] == 0)
            goto L214308;
        r[3].ud[0] = sx(word(call, call.sp() + 0x178));
        r[2].ud[0] = 0xc;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2141e4;
        r[2].ud[0] = sx(0xffffffff);
        goto L21430c;
    L2141e4:
        r[3].ud[0] = sx(word(call, call.sp() + 0x17c));
        if (sd(r[3].ud[0]) >= 0)
            goto L21422c;
        r[2].ud[0] = sx(0xfffffffc);
        if (r[3].ud[0] == r[2].ud[0])
            goto L214208;
        r[2].ud[0] = sx(0xfffffffe);
        if (r[3].ud[0] != r[2].ud[0])
            goto L214214;
    L214208:
        r[2].ud[0] = 1;
        goto L21430c;
    L214214:
        r[1].ud[0] = sd(r[3].ud[0]) < -9 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L21422c;
        r[2].ud[0] = sx(0xffffffff);
        goto L21430c;
    L21422c:
        r[2].ud[0] = 1;
        word(call, r[16].uw[0] + 0x10) = r[2].uw[0];
        word(call, call.sp() + 0x17c) = 0;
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
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(call.sp() + 0x130);
        r[7] = {};
        r[8].ud[0] = 0xf;
        r[2].ud[0] = 0x1da0000;
        r[9].ud[0] = 0x1d9ef80;
        if (call.callGuest(8, 0x11e978, 0x214280)) // sceMcGetDir
            return;
    L214280:
        if (r[2].ud[0] != 0)
            goto L21429c;
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[17].uw[0] + 0xc4) = r[2].uw[0];
        goto L214308;
    L21429c:
        r[2].ud[0] = sx(0xffffffff);
        goto L21430c;
    L2142a8:
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(call.sp() + 0x178);
        r[6].ud[0] = sx(call.sp() + 0x17c);
        if (call.callGuest(8, 0x11e700, 0x2142bc)) // sceMcSync
            return;
    L2142bc:
        if (r[2].ud[0] == 0)
            goto L214308;
        r[3].ud[0] = sx(word(call, call.sp() + 0x178));
        r[2].ud[0] = 0xd;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2142e8;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2142f4;
        r[2].ud[0] = sx(word(call, call.sp() + 0x17c));
        if (sd(r[2].ud[0]) >= 0)
            goto L2142f4;
    L2142e8:
        r[2].ud[0] = sx(0xffffffff);
        goto L21430c;
    L2142f4:
        r[2].ud[0] = sx(word(call, call.sp() + 0x17c));
        word(call, r[16].uw[0] + 0x1c) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto L21430c;
    L214308:
        r[2] = {};
    L21430c:
        goto out;
    out:
        call.close(0x180, saves);
    }
    DC_RESUMES(0x214090, 0x214104, 0x214118, 0x214128, 0x214130, 0x21415c, 0x21416c, 0x214184, 0x2141c0, 0x214248,
               0x21425c, 0x214280, 0x2142bc);

    // int McCheckMCPs2(MC_CARD_INFO *): whether the card is a PS2 card.
    DC_ROUTINE(0x216d50, "McCheckMCPs2__FP12MC_CARD_INFO", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[2].ud[0] == 0)
            goto L216d6c;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L216d78;
    L216d6c:
        r[2] = {};
        goto L216d7c;
    L216d78:
        r[2].ud[0] = 1;
    L216d7c:
        return;
    }
}
