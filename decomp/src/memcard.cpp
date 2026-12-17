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
}
