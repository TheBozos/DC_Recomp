// The Sony system libraries the game links (libkernel's helpers, libgraph, libdma, libvifpk): what is left of them here.
// BozoEngine's shared library routines answer the rest (decomp/src/shared.cpp: libcdvd, libsif's RPC client, libsdr's
// remote client, the file I/O client, libgraph's set-up...). These are all answered by the engine or the port
// (DC_REPLACED: the thread and cache calls the engine takes by name, the GIF and VIF packet builders the port's native
// renderer replaces): written out all the same, never bound. But for kputchar and sceVpu0Reset, bound here: BozoEngine
// 0.7.91's shared ones reach their hardware registers as RAM, which ends the run (the game calls neither in play).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        // A hardware register (INTC_STAT, the serial port's, VIF0's), as the original's lw / sw reach it: through the
        // engine's memory map, as the generated code does (no view holds one).
        uint32_t ioWord(const Call &call, uint32_t a) { return bozo::load<uint32_t>(call.ram, call.ctx, call.rt, a); }
        void setIoWord(const Call &call, uint32_t a, uint32_t v)
        {
            bozo::store<uint32_t>(call.ram, call.ctx, call.rt, a, v);
        }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // SyncDCache(): it calls _sceSDC.
    DC_ROUTINE(0x114bd8, "SyncDCache", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114c00: goto L114c00;
        case 0x114c30: goto L114c30;
        default: break;
        }
        call.open(0x20, saves);
        r[6].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = sx((call.ctx->pc = 0x114be8, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = 0x10000;
        r[16].ud[0] = r[16].ud[0] & r[2].ud[0];
        {
            const bool c = r[16].ud[0] == 0;
            r[3].ud[0] = 0x10000;
            if (c)
                goto L114c1c;
        }
        for (;;)
        {
        L114c00:
            call.ctx->pc = 0x114c00; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
            /* no caches, no pipeline to drain */
            r[2].ud[0] = sx((call.ctx->pc = 0x114c08, bozo_cop0_read(call.ctx, call.rt, 12)));
            r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x114c00))
                return;
        }
    L114c1c:
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] | 0xffc0;
        r[5].ud[0] = r[5].ud[0] & r[4].ud[0];
        r[4].ud[0] = r[6].ud[0] & r[4].ud[0];
        if (call.callGuest(8, 0x114b30, 0x114c30)) // _sceSDC
            return;
    L114c30:
        {
            const bool c = r[16].ud[0] == 0;
            r[31].ud[0] = dword(call, call.sp() + 0x10);
            if (c)
                goto L114c40;
        }
        call.ctx->pc = 0x114c38; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[31].ud[0] = dword(call, call.sp() + 0x10);
    L114c40:
        r[16].ud[0] = dword(call, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x114bd8, 0x114c00, 0x114c30);
    DC_REPLACED(0x114bd8); // the engine answers it by name

    // iSyncDCache(): a leaf (no calls).
    DC_FUNCTION(0x114c50, "iSyncDCache", void, iSyncDCache, (int a0, int a1))
    {
        game_sceSDC(a0 & -64, a1 & -64);
    }
    DC_REPLACED(0x114c50);

    // InvalidDCache(): it calls _sceIDC.
    DC_ROUTINE(0x114d10, "InvalidDCache", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114d38: goto L114d38;
        case 0x114d68: goto L114d68;
        default: break;
        }
        call.open(0x20, saves);
        r[6].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = sx((call.ctx->pc = 0x114d20, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = 0x10000;
        r[16].ud[0] = r[16].ud[0] & r[2].ud[0];
        {
            const bool c = r[16].ud[0] == 0;
            r[3].ud[0] = 0x10000;
            if (c)
                goto L114d54;
        }
        for (;;)
        {
        L114d38:
            call.ctx->pc = 0x114d38; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
            /* no caches, no pipeline to drain */
            r[2].ud[0] = sx((call.ctx->pc = 0x114d40, bozo_cop0_read(call.ctx, call.rt, 12)));
            r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x114d38))
                return;
        }
    L114d54:
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] | 0xffc0;
        r[5].ud[0] = r[5].ud[0] & r[4].ud[0];
        r[4].ud[0] = r[6].ud[0] & r[4].ud[0];
        if (call.callGuest(8, 0x114c68, 0x114d68)) // _sceIDC
            return;
    L114d68:
        {
            const bool c = r[16].ud[0] == 0;
            r[31].ud[0] = dword(call, call.sp() + 0x10);
            if (c)
                goto L114d78;
        }
        call.ctx->pc = 0x114d70; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[31].ud[0] = dword(call, call.sp() + 0x10);
    L114d78:
        r[16].ud[0] = dword(call, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x114d10, 0x114d38, 0x114d68);
    DC_REPLACED(0x114d10); // the engine answers it by name

    // iInvalidDCache(): a leaf (no calls).
    DC_FUNCTION(0x114d88, "iInvalidDCache", void, iInvalidDCache, (int a0, int a1))
    {
        game_sceIDC(a0 & -64, a1 & -64);
    }
    DC_REPLACED(0x114d88); // the engine answers it by name

    // iSuspendThread(): it calls _iSuspendThread, iSignalSema.
    DC_ROUTINE(0x115328, "iSuspendThread", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115350: goto L115350;
        case 0x115390: goto L115390;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[3].ud[0] = sx(0xffffffd1);
        call.ctx->pc = 0x115338; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[16].ud[0] == r[4].ud[0];
            r[2].ud[0] = r[16].ud[0] < 0x100 ? 1 : 0;
            if (c)
                goto L115358;
        }
        if (call.callGuest(8, 0x1142a0, 0x115350)) // _iSuspendThread
            return;
    L115350:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto L115398;
    L115358:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L11536c;
        }
        r[3].ud[0] = sx(topId(call.ram).threadId);
        {
            const bool c = r[3].ud[0] != 0;
            r[5].ud[0] = 0x2a0000;
            if (c)
                goto L115374;
        }
    L11536c:
        r[2].ud[0] = sx(0xffffffff);
        goto L115394;
    L115374:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(topThreadRequest(call.ram).sema);
        r[3].ud[0] = sx(r[5].uw[0] + 0x53a0);
        r[2].ud[0] = 2;
        word(call, r[3].uw[0] + 0x4) = r[16].uw[0];
        word(call, r[5].uw[0] + 0x53a0) = r[2].uw[0];
        if (call.callGuest(8, 0x114350, 0x115390)) // iSignalSema
            return;
    L115390:
        r[2].ud[0] = r[16].ud[0] + 0;
    L115394:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
    L115398:
        r[16].ud[0] = dword(call, call.sp());
        call.close(0x20, saves);
    }
    DC_RESUMES(0x115328, 0x115350, 0x115390);
    DC_REPLACED(0x115328); // the engine answers it by name

    // sceVif1PkRef(): it calls sceVif1PkTerminate.
    DC_FUNCTION(0x120cd8, "sceVif1PkRef", void, sceVif1PkRef, (Pointer<int> vif1Packet, int a1, int a2, int a3, int a4, int a5))
    {
        sceVif1PkTerminate(vif1Packet.address);
        Pointer<int> words(*vif1Packet);
        *words = a5 | (a2 | 0x30000000);
        words[1] = a1 & 0x9fffffff;
        *vif1Packet = int((words + 4).address);
        words[2] = a3;
        words[3] = a4;
    }
    DC_REPLACED(0x120cd8);

    // sceVif1PkAddCode(): a leaf (no calls).
    DC_FUNCTION(0x121010, "sceVif1PkAddCode", void, sceVif1PkAddCode, (Pointer<int> a0, int a1))
    {
        Pointer<int> words(*a0);
        *words = a1;
        *a0 = int((words + 1).address);
    }
    DC_REPLACED(0x121010);

    // sceVif1PkRefLoadImage(): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, sceVif1PkAlign, sceVif1PkAddCode and others.
    DC_FUNCTION(0x121058, "sceVif1PkRefLoadImage", void, sceVif1PkRefLoadImage, (int vif1Packet, int a1, int a2, int a3, int blinkClut, int a5, int a6, int a7, int a8, int a9))
    {
        Frame<0xc0> frame;
        Pointer<StackArgs> stackArgs(frame + 0x0);
        int i = a5;
        int i2 = blinkClut;
        uint64_t vifTagHi = loadImageTags().vifTagHi;
        stackArgs->arg9 = loadImageTags().vifTagLo;
        stackArgs->arg10 = vifTagHi;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *stackArgs.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 80, (uint64_t(a1 & 65535) << 32) | (uint64_t(a3 & 65535) << 48) | (uint64_t(a2 & 255) << 56));
        sceVif1PkAddGsAD(vif1Packet, 81, (uint64_t(a6) << 32) | (uint64_t(a7) << 48));
        sceVif1PkAddGsAD(vif1Packet, 82, uint64_t(uint32_t(a8)) | (uint64_t(a9) << 32));
        sceVif1PkAddGsAD(vif1Packet, 83, 0);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
        if (i)
        {
            do
            {
                int n = 32767;
                if (uint32_t(i) <= 32767)
                    n = i;
                sceVif1PkCnt(vif1Packet, 0);
                sceVif1PkAlign(vif1Packet, 2, 3);
                sceVif1PkAddCode(vif1Packet, 0x50000001);
                Pointer<uint64_t> sceVif1PkReserve2 = sceVif1PkReserve(vif1Packet, 4);
                uint64_t n2 = uint64_t(uint32_t(n));
                uint64_t n3 = n2 | 0x800000000008000;
                int n4 = n | 0x51000000;
                uint64_t n5 = n2 | 0x800000000000000;
                sceVif1PkReserve2[1] = 0;
                if (!(n ^ i))
                    n5 = n3;
                *sceVif1PkReserve2 = n5;
                i -= n;
                sceVif1PkRef(vif1Packet, i2, n, 0, n4, 0);
                i2 += n << 4;
            } while (turn(i));
        }
    }
    DC_REPLACED(0x121058);

    // iTerminateThread(): a leaf (no calls).
    DC_ROUTINE(0x114180, "iTerminateThread", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffda);
        call.ctx->pc = 0x114184; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }
    DC_REPLACED(0x114180); // the engine answers it by name

    // _iSuspendThread(): a leaf (no calls).
    DC_ROUTINE(0x1142a0, "_iSuspendThread", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffc8);
        call.ctx->pc = 0x1142a4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1142b0);
    }
    DC_REPLACED(0x1142a0); // the engine answers it by name

    // iResumeThread(): a leaf (no calls).
    DC_ROUTINE(0x1142c0, "iResumeThread", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffc6);
        call.ctx->pc = 0x1142c4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }
    DC_REPLACED(0x1142c0); // the engine answers it by name

    // sceGifPkInit(): a leaf (no calls).
    DC_FUNCTION(0x120750, "sceGifPkInit", void, sceGifPkInit, (Pointer<int> out, int a1))
    {
        *out = a1;
        out[2] = 0;
        out[1] = a1;
    }
    DC_REPLACED(0x120750); // the port's native renderer builds its packets

    // sceGifPkReset(): a leaf (no calls).
    DC_FUNCTION(0x120760, "sceGifPkReset", void, sceGifPkReset, (Pointer<int> a0))
    {
        int n = a0[1];
        a0[2] = 0;
        *a0 = n;
    }
    DC_REPLACED(0x120760); // the port's native renderer builds its packets

    // sceGifPkTerminate(): a leaf (no calls).
    DC_FUNCTION(0x120770, "sceGifPkTerminate", int, sceGifPkTerminate, (Pointer<int> a0))
    {
        int i = *a0;
        Pointer<int> words(a0[2]);
        if (i & 12)
        {
            do
            {
                *Pointer<uint32_t>(i) = 0;
                i += 4;
            } while (turn(i & 12));
        }
        int n = i - words.address;
        if (words)
            *words += (n >> 4) - 1;
        a0[2] = 0;
        *a0 = i;
        return i;
    }
    DC_REPLACED(0x120770); // the port's native renderer builds its packets

    // sceGifPkCnt(): it calls sceGifPkTerminate.
    DC_FUNCTION(0x1207c8, "sceGifPkCnt", void, sceGifPkCnt, (Pointer<int> a0, int a1, int a2, int a3))
    {
        int sceGifPkTerminate2 = sceGifPkTerminate(a0.address);
        Pointer<int> words(*a0);
        a0[2] = sceGifPkTerminate2;
        *words = a3 | 0x10000000;
        words[2] = a1;
        *a0 = int((words + 4).address);
        words[3] = a2;
        words[1] = 0;
    }
    DC_REPLACED(0x1207c8); // the port's native renderer builds its packets

    // sceGifPkRef(): it calls sceGifPkTerminate.
    DC_FUNCTION(0x120840, "sceGifPkRef", void, sceGifPkRef, (Pointer<int> a0, int a1, int a2, int a3, int a4, int a5))
    {
        sceGifPkTerminate(a0.address);
        Pointer<int> words(*a0);
        *words = a5 | (a2 | 0x30000000);
        words[1] = a1 & 0x9fffffff;
        *a0 = int((words + 4).address);
        words[2] = a3;
        words[3] = a4;
    }
    DC_REPLACED(0x120840); // the port's native renderer builds its packets

    // sceGifPkEnd(): it calls sceGifPkTerminate.
    DC_FUNCTION(0x1208d8, "sceGifPkEnd", void, sceGifPkEnd, (Pointer<int> a0, int a1, int a2, int a3))
    {
        int sceGifPkTerminate2 = sceGifPkTerminate(a0.address);
        Pointer<int> words(*a0);
        a0[2] = sceGifPkTerminate2;
        *words = a3 | 0x70000000;
        words[2] = a1;
        *a0 = int((words + 4).address);
        words[3] = a2;
        words[1] = 0;
    }
    DC_REPLACED(0x1208d8); // the port's native renderer builds its packets

    // sceGifPkReserve(): a leaf (no calls).
    DC_FUNCTION(0x120950, "sceGifPkReserve", Pointer<uint64_t>, sceGifPkReserve, (Pointer<int> a0, int a1))
    {
        int n = *a0;
        *a0 = n + (a1 << 2);
        return Pointer<uint64_t>(n);
    }
    DC_REPLACED(0x120950); // the port's native renderer builds its packets

    // sceGifPkOpenGifTag(): a leaf (no calls).
    DC_FUNCTION(0x120968, "sceGifPkOpenGifTag", void, sceGifPkOpenGifTag, (Pointer<int> a0, Quad a1))
    {
        int n = *a0;
        *Pointer<Quad>(n) = a1;
        *a0 = n + 16;
        a0[3] = n;
    }
    DC_REPLACED(0x120968); // the port's native renderer builds its packets

    // sceGifPkCloseGifTag(): a leaf (no calls).
    DC_FUNCTION(0x120980, "sceGifPkCloseGifTag", void, sceGifPkCloseGifTag, (Pointer<int> a0))
    {
        Pointer<uint64_t> words(a0[3]);
        int n = 16;
        int n2 = *a0;
        uint64_t n3 = *words;
        int i = n2;
        uint64_t n4 = n3 & 0xc00000000000000;
        int n5 = ((int(n2 - words.address)) >> 3) - 2;
        uint64_t n6 = n3 >> 60;
        int n7 = uint32_t(n5) >> 1;
        if (n6)
            n = n6;
        if (n4)
            n7 = n5;
        a0[3] = 0;
        *words = n3 + uint64_t(uint32_t(n7 + n - 1) / uint32_t(n));
        if (i & 12)
        {
            do
            {
                *Pointer<uint32_t>(i) = 0;
                i += 4;
            } while (turn(i & 12));
        }
        *a0 = i;
    }
    DC_REPLACED(0x120980); // the port's native renderer builds its packets

    // sceGifPkAddGsAD(): a leaf (no calls).
    DC_FUNCTION(0x120a20, "sceGifPkAddGsAD", void, sceGifPkAddGsAD, (Pointer<int> a0, int a1, uint64_t a2))
    {
        Pointer<uint64_t> words(*a0);
        *words = a2;
        words[1] = uint64_t(uint32_t(a1));
        *a0 = int((words + 2).address);
    }
    DC_REPLACED(0x120a20); // the port's native renderer builds its packets

    // sceGifPkRefLoadImage(): it calls sceGifPkCnt, sceGifPkOpenGifTag, sceGifPkAddGsAD, sceGifPkCloseGifTag,
    // sceGifPkReserve, sceGifPkRef.
    DC_FUNCTION(0x120a48, "sceGifPkRefLoadImage", void, sceGifPkRefLoadImage, (int a0, int fixVramTop, int a2, int a3, int a4, int a5, int a6, int a7, int width, int height))
    {
        Frame<0xc0> frame;
        Pointer<StackArgs> stackArgs(frame + 0x0);
        int i = a5;
        int i2 = a4;
        uint64_t gifTagHi = loadImageTags().gifTagHi;
        stackArgs->arg9 = loadImageTags().gifTagLo;
        stackArgs->arg10 = gifTagHi;
        sceGifPkCnt(a0, 0, 0, 0);
        sceGifPkOpenGifTag(a0, *stackArgs.as<Quad>());
        sceGifPkAddGsAD(a0, 80, (uint64_t(fixVramTop & 65535) << 32) | (uint64_t(a3 & 65535) << 48) | (uint64_t(a2 & 255) << 56));
        sceGifPkAddGsAD(a0, 81, (uint64_t(a6) << 32) | (uint64_t(a7) << 48));
        sceGifPkAddGsAD(a0, 82, uint64_t(uint32_t(width)) | (uint64_t(height) << 32));
        sceGifPkAddGsAD(a0, 83, 0);
        sceGifPkCloseGifTag(a0);
        if (i)
        {
            do
            {
                int n = 32767;
                if (uint32_t(i) <= 32767)
                    n = i;
                sceGifPkCnt(a0, 0, 0, 0);
                Pointer<uint64_t> sceGifPkReserve2 = sceGifPkReserve(a0, 4);
                uint64_t n2 = uint64_t(uint32_t(n));
                uint64_t n3 = n2 | 0x800000000008000;
                sceGifPkReserve2[1] = 0;
                uint64_t n4 = n2 | 0x800000000000000;
                if (!(n ^ i))
                    n4 = n3;
                *sceGifPkReserve2 = n4;
                i -= n;
                sceGifPkRef(a0, i2, n, 0, 0, 0);
                i2 += n << 4;
            } while (turn(i));
        }
    }
    DC_REPLACED(0x120a48); // the port's native renderer builds its packets

    // sceVif1PkInit(): a leaf (no calls).
    DC_FUNCTION(0x120c08, "sceVif1PkInit", void, sceVif1PkInit, (Pointer<int> out, int a1))
    {
        *out = a1;
        out[2] = 0;
        out[1] = a1;
    }
    DC_REPLACED(0x120c08); // the port's native renderer builds its packets

    // sceVif1PkReset(): a leaf (no calls).
    DC_FUNCTION(0x120c18, "sceVif1PkReset", void, sceVif1PkReset, (Pointer<int> a0))
    {
        int n = a0[1];
        a0[2] = 0;
        *a0 = n;
    }
    DC_REPLACED(0x120c18); // the port's native renderer builds its packets

    // sceVif1PkTerminate(): a leaf (no calls).
    DC_FUNCTION(0x120c28, "sceVif1PkTerminate", int, sceVif1PkTerminate, (Pointer<int> vif1Packet))
    {
        int i = *vif1Packet;
        Pointer<int> words(vif1Packet[2]);
        if (i & 12)
        {
            do
            {
                *Pointer<uint32_t>(i) = 0;
                i += 4;
            } while (turn(i & 12));
        }
        int n = i - words.address;
        if (words)
            *words += (n >> 4) - 1;
        vif1Packet[2] = 0;
        *vif1Packet = i;
        return i;
    }
    DC_REPLACED(0x120c28); // the port's native renderer builds its packets

    // sceVif1PkCnt(): it calls sceVif1PkTerminate.
    DC_FUNCTION(0x120c80, "sceVif1PkCnt", void, sceVif1PkCnt, (Pointer<int> vif1Packet, int a1))
    {
        int sceVif1PkTerminate2 = sceVif1PkTerminate(vif1Packet.address);
        Pointer<int> words(*vif1Packet);
        vif1Packet[2] = sceVif1PkTerminate2;
        *words = a1 | 0x10000000;
        vif1Packet[3] = 0;
        *vif1Packet = int((words + 2).address);
        words[1] = 0;
    }
    DC_REPLACED(0x120c80); // the port's native renderer builds its packets

    // sceVif1PkCall(): it calls sceVif1PkTerminate.
    DC_FUNCTION(0x120d70, "sceVif1PkCall", void, sceVif1PkCall, (Pointer<int> vif1Packet, int a1, int a2))
    {
        int sceVif1PkTerminate2 = sceVif1PkTerminate(vif1Packet.address);
        Pointer<int> words(*vif1Packet);
        *words = a2 | 0x50000000;
        vif1Packet[2] = sceVif1PkTerminate2;
        words[1] = a1 & 0x9fffffff;
        *vif1Packet = int((words + 2).address);
        vif1Packet[3] = 0;
    }
    DC_REPLACED(0x120d70); // the port's native renderer builds its packets

    // sceVif1PkEnd(): it calls sceVif1PkTerminate.
    DC_FUNCTION(0x120de0, "sceVif1PkEnd", void, sceVif1PkEnd, (Pointer<int> vif1Packet, int a1))
    {
        int sceVif1PkTerminate2 = sceVif1PkTerminate(vif1Packet.address);
        Pointer<int> words(*vif1Packet);
        vif1Packet[2] = sceVif1PkTerminate2;
        *words = a1 | 0x70000000;
        vif1Packet[3] = 0;
        *vif1Packet = int((words + 2).address);
        words[1] = 0;
    }
    DC_REPLACED(0x120de0); // the port's native renderer builds its packets

    // sceVif1PkOpenDirectCode(): it calls sceVif1PkAlign.
    DC_FUNCTION(0x120e38, "sceVif1PkOpenDirectCode", void, sceVif1PkOpenDirectCode, (Pointer<int> vif1Packet, int a1))
    {
        sceVif1PkAlign(vif1Packet.address, 2, 3);
        Pointer<int> words(*vif1Packet);
        int n = 0x50000000;
        int n2 = int((words + 1).address);
        if (a1)
            n = 0xd0000000;
        *vif1Packet = n2;
        vif1Packet[3] = words.address;
        *words = n;
    }
    DC_REPLACED(0x120e38); // the port's native renderer builds its packets

    // sceVif1PkCloseDirectCode(): a leaf (no calls).
    DC_FUNCTION(0x120e90, "sceVif1PkCloseDirectCode", int, sceVif1PkCloseDirectCode, (Pointer<int> vif1Packet))
    {
        Pointer<int> words(vif1Packet[3]);
        int n = *vif1Packet - 4;
        vif1Packet[3] = 0;
        int n2 = uint32_t((int(n - words.address)) >> 2) >> 2;
        *words += n2;
        return n2;
    }
    DC_REPLACED(0x120e90); // the port's native renderer builds its packets

    // sceVif1PkOpenGifTag(): a leaf (no calls).
    DC_FUNCTION(0x120ec0, "sceVif1PkOpenGifTag", void, sceVif1PkOpenGifTag, (Pointer<int> vif1Packet, Quad a1))
    {
        int n = *vif1Packet;
        *Pointer<Quad>(n) = a1;
        *vif1Packet = n + 16;
        vif1Packet[5] = n;
    }
    DC_REPLACED(0x120ec0); // the port's native renderer builds its packets

    // sceVif1PkCloseGifTag(): a leaf (no calls).
    DC_FUNCTION(0x120ed8, "sceVif1PkCloseGifTag", void, sceVif1PkCloseGifTag, (Pointer<int> vif1Packet))
    {
        Pointer<uint64_t> words(vif1Packet[5]);
        int n = 16;
        int n2 = *vif1Packet;
        uint64_t n3 = *words;
        int i = n2;
        uint64_t n4 = n3 & 0xc00000000000000;
        int n5 = ((int(n2 - words.address)) >> 3) - 2;
        uint64_t n6 = n3 >> 60;
        int n7 = uint32_t(n5) >> 1;
        if (n6)
            n = n6;
        if (n4)
            n7 = n5;
        vif1Packet[5] = 0;
        *words = n3 + uint64_t(uint32_t(n7 + n - 1) / uint32_t(n));
        if (i & 12)
        {
            do
            {
                *Pointer<uint32_t>(i) = 0;
                i += 4;
            } while (turn(i & 12));
        }
        *vif1Packet = i;
    }
    DC_REPLACED(0x120ed8); // the port's native renderer builds its packets

    // sceVif1PkReserve(): a leaf (no calls).
    DC_FUNCTION(0x120f78, "sceVif1PkReserve", Pointer<uint64_t>, sceVif1PkReserve, (Pointer<int> vif1Packet, int drawVu))
    {
        int n = *vif1Packet;
        *vif1Packet = n + (drawVu << 2);
        return Pointer<uint64_t>(n);
    }
    DC_REPLACED(0x120f78); // the port's native renderer builds its packets

    // sceVif1PkAlign(): a leaf (no calls).
    DC_FUNCTION(0x120f90, "sceVif1PkAlign", void, sceVif1PkAlign, (Pointer<int> vif1Packet, int a1, int a2))
    {
        int n = *vif1Packet;
        int n2 = -1u >> ((32 - ((a1 + 2) & 31)) & 31);
        int n3 = (n & ~n2) + (a2 << 2);
        int n4 = n3 + 1;
        if (uint32_t(n3) < uint32_t(n))
            n3 = n4 + n2;
        int n5 = n + 4;
        if (uint32_t(n) >= uint32_t(n3))
            return;
        *Pointer<uint32_t>(n) = 0;
        for (;;)
        {
            *vif1Packet = n5;
            if (uint32_t(n5) >= uint32_t(n3))
                return;
            loopTurned();
            Pointer<int> words(n5);
            n5 = int((words + 1).address);
            *words = 0;
        }
    }
    DC_REPLACED(0x120f90); // the port's native renderer builds its packets

    // sceVif1PkAddGsAD(): a leaf (no calls).
    DC_FUNCTION(0x121028, "sceVif1PkAddGsAD", void, sceVif1PkAddGsAD, (Pointer<int> vif1Packet, int a1, uint64_t tex))
    {
        Pointer<int> words(*vif1Packet);
        *words = tex;
        words[1] = int64_t(tex) >> 32;
        *vif1Packet = int((words + 4).address);
        words[2] = a1;
        words[3] = 0;
    }
    DC_REPLACED(0x121028); // the port's native renderer builds its packets

    // kputchar(): a leaf (no calls).
    DC_ROUTINE(0x115aa8, "kputchar", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x115ab0: goto L115ab0;
        default: break;
        }
        r[3].ud[0] = 0x10000000;
        r[3].ud[0] = r[3].ud[0] | 0xf130;
    L115ab0:
        r[2].ud[0] = sx(ioWord(call, r[3].uw[0])); // SIO_ISR (0x1000F130): the transmitter busy
        r[2].ud[0] = r[2].ud[0] & 0x8000;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x115ab0))
                return;
            goto L115ab0;
        }
        r[3].ud[0] = 0x10000000;
        r[2].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = r[3].ud[0] | 0xf180;
        bozo::store<uint8_t>(call.ram, call.ctx, call.rt, r[3].uw[0], static_cast<uint8_t>(r[4].uw[0])); // SIO_TXFIFO
        return;
    }
    DC_RESUMES(0x115aa8, 0x115ab0);

    // sceVpu0Reset(): a leaf (no calls).
    DC_ROUTINE(0x122268, "sceVpu0Reset", leaf, none)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x10000000;
        r[4].ud[0] = 0x10000000;
        r[2].ud[0] = r[2].ud[0] | 0x3830;
        r[4].ud[0] = r[4].ud[0] | 0x3820;
        setIoWord(call, r[2].uw[0], 0); // VIF0_ERR (0x10003830)
        r[3].ud[0] = 0x10000000;
        setIoWord(call, r[4].uw[0], 0); // VIF0_MARK (0x10003820)
        r[3].ud[0] = r[3].ud[0] | 0x3810;
        r[2].ud[0] = 1;
        setIoWord(call, r[3].uw[0], r[2].uw[0]); // VIF0_FBRST (0x10003810): reset
        r[8].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 28));
        r[8].ud[0] = r[8].ud[0] | 0x2;
        bozo::vu0::writeControl(call.ctx, call.rt, 28, r[8].uw[0]);
        /* no caches, no pipeline to drain */
        r[4].ud[0] = 0x250000;
        r[5].ud[0] = 0x10000000;
        r[4].ud[0] = 0x250b00;
        r[5].ud[0] = r[5].ud[0] | 0x4000;
        lq(call.ram, r[4].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]); // VIF0's FIFO (0x10004000)
        lq(call.ram, (0x250b10), &r[3]);
        bozo::store128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[3]);
        return;
    }
}
