// The Sony system libraries the game links (libkernel's helpers, libgraph, libdma, libvifpk): what is left of them here.
// BozoEngine's shared library routines answer the rest (decomp/src/shared.cpp: libcdvd, libsif's RPC client, libsdr's
// remote client, the file I/O client, libgraph's set-up...). These are all answered by the engine or the port
// (DC_REPLACED: the thread and cache calls the engine takes by name, the GIF and VIF packet builders the port's native
// renderer replaces): written out all the same, never bound. But for kputchar and sceVpu0Reset, bound here: BozoEngine
// 0.7.91's shared ones reach their hardware registers as RAM, which ends the run (the game calls neither in play).
#include "dc/decomp/ps2float.h"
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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // SyncDCache(): it calls _sceSDC.
    DC_ROUTINE(0x114bd8, "SyncDCache", calls, v0)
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
    DC_ROUTINE(0x114c50, "iSyncDCache", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffc0;
        r[5].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
        call.tailCall(0x114b30); // _sceSDC, a tail call (it returns to the caller)
        return;
    }
    DC_REPLACED(0x114c50);

    // InvalidDCache(): it calls _sceIDC.
    DC_ROUTINE(0x114d10, "InvalidDCache", calls, v0)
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
    DC_ROUTINE(0x114d88, "iInvalidDCache", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffc0;
        r[5].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[4].ud[0] = r[4].ud[0] & r[2].ud[0];
        call.tailCall(0x114c68); // _sceIDC, a tail call (it returns to the caller)
        return;
    }
    DC_REPLACED(0x114d88); // the engine answers it by name

    // iSuspendThread(): it calls _iSuspendThread, iSignalSema.
    DC_ROUTINE(0x115328, "iSuspendThread", calls, v0)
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
    DC_ROUTINE(0x120cd8, "sceVif1PkRef", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x120d14: goto L120d14;
        default: break;
        }
        call.open(0x70, saves);
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[21].ud[0];
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        r[21].ud[0] = r[8].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[20].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        r[16].ud[0] = r[9].ud[0] + 0;
        if (call.callGuest(8, 0x120c28, 0x120d14)) // sceVif1PkTerminate
            return;
    L120d14:
        r[4].ud[0] = 0x30000000;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = 0xffffffff9fff0000ull;
        r[16].ud[0] = r[16].ud[0] | (r[17].ud[0] | r[4].ud[0]);
        word(call, r[2].uw[0]) = r[16].uw[0];
        r[18].ud[0] = r[18].ud[0] & (r[3].ud[0] | 0xffff);
        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        r[3].ud[0] = sx(r[2].uw[0] + 0xc);
        word(call, r[2].uw[0]) = r[18].uw[0];
        word(call, r[19].uw[0]) = r[3].uw[0];
        word(call, r[2].uw[0] + 0x4) = r[20].uw[0];
        word(call, r[2].uw[0] + 0x8) = r[21].uw[0];
        r[21].ud[0] = dword(call, call.sp() + 0x50);
        r[20].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        call.close(0x70, saves);
    }
    DC_RESUMES(0x120cd8, 0x120d14);
    DC_REPLACED(0x120cd8);

    // sceVif1PkAddCode(): a leaf (no calls).
    DC_ROUTINE(0x121010, "sceVif1PkAddCode", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        word(call, r[2].uw[0]) = r[5].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
        word(call, r[4].uw[0]) = r[2].uw[0];
        return;
    }
    DC_REPLACED(0x121010);

    // sceVif1PkRefLoadImage(): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode, sceVif1PkAlign, sceVif1PkAddCode and others.
    DC_ROUTINE(0x121058, "sceVif1PkRefLoadImage", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1210cc: goto L1210cc;
        case 0x1210d8: goto L1210d8;
        case 0x1210e4: goto L1210e4;
        case 0x121104: goto L121104;
        case 0x12111c: goto L12111c;
        case 0x121140: goto L121140;
        case 0x121150: goto L121150;
        case 0x121158: goto L121158;
        case 0x121160: goto L121160;
        case 0x121198: goto L121198;
        case 0x1211a8: goto L1211a8;
        case 0x1211b8: goto L1211b8;
        case 0x1211c4: goto L1211c4;
        case 0x121204: goto L121204;
        case 0x121180: goto L121180;
        default: break;
        }
        call.open(0xc0, saves);
        r[2].ud[0] = 0x2a0000;
        dword(call, call.sp() + 0x90) = r[23].ud[0];
        r[3].ud[0] = 0x298c98;
        r[23].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0xa0) = r[30].ud[0];
        dword(call, call.sp() + 0x80) = r[22].ud[0];
        r[30].ud[0] = r[9].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[21].ud[0];
        r[22].ud[0] = r[10].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[20].ud[0];
        r[21].ud[0] = r[11].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[19].ud[0];
        r[20].ud[0] = r[8].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[18].ud[0];
        r[19].ud[0] = r[6].ud[0] & 0xff;
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[17].ud[0] = r[7].ud[0] & 0xffff;
        dword(call, call.sp() + 0xb0) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] & 0xffff;
        r[5].ud[0] = 0 + 0;
        r[12].ud[0] = loadImageTags(call.ram).vifTagHi;
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = loadImageTags(call.ram).vifTagLo;
        r[18].ud[0] = sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0xc0));
        r[4].ud[0] = r[23].ud[0] + 0;
        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[12].ud[0];
        if (call.callGuest(8, 0x120c80, 0x1210cc)) // sceVif1PkCnt
            return;
    L1210cc:
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x120e38, 0x1210d8)) // sceVif1PkOpenDirectCode
            return;
    L1210d8:
        lq(call.ram, call.sp(), &r[5]);
        r[4].ud[0] = r[23].ud[0] + 0;
        if (call.callGuest(8, 0x120ec0, 0x1210e4)) // sceVif1PkOpenGifTag
            return;
    L1210e4:
        r[17].ud[0] = r[17].ud[0] << 48;
        r[16].ud[0] = (r[16].ud[0] << 32) | r[17].ud[0];
        r[19].ud[0] = r[19].ud[0] << 56;
        r[6].ud[0] = r[16].ud[0] | r[19].ud[0];
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = 0x50;
        if (call.callGuest(8, 0x121028, 0x121104)) // sceVif1PkAddGsAD
            return;
    L121104:
        r[22].ud[0] = r[22].ud[0] << 32;
        r[21].ud[0] = r[21].ud[0] << 48;
        r[6].ud[0] = r[22].ud[0] | r[21].ud[0];
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = 0x51;
        if (call.callGuest(8, 0x121028, 0x12111c)) // sceVif1PkAddGsAD
            return;
    L12111c:
        r[18].ud[0] = (r[18].ud[0] << 32) >> 32;
        r[4].ud[0] = r[23].ud[0] + 0;
        r[2].ud[0] = sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0xc8)) << 32;
        r[5].ud[0] = 0x52;
        DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = r[2].ud[0];
        r[6].ud[0] = r[18].ud[0] | r[2].ud[0];
        if (call.callGuest(8, 0x121028, 0x121140)) // sceVif1PkAddGsAD
            return;
    L121140:
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = 0x53;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x121028, 0x121150)) // sceVif1PkAddGsAD
            return;
    L121150:
        r[4].ud[0] = r[23].ud[0] + 0;
        if (call.callGuest(8, 0x120ed8, 0x121158)) // sceVif1PkCloseGifTag
            return;
    L121158:
        r[4].ud[0] = r[23].ud[0] + 0;
        if (call.callGuest(8, 0x120e90, 0x121160)) // sceVif1PkCloseDirectCode
            return;
    L121160:
        {
            const bool c = r[30].ud[0] == 0;
            r[17].ud[0] = 0x7fff;
            if (c)
                goto L121210;
        }
        r[21].ud[0] = 0x8000000;
        r[21].ud[0] = (r[21].ud[0] << 32) | 0x8000;
        r[19].ud[0] = 0x8000;
        r[19].ud[0] = r[19].ud[0] << 44;
        r[18].ud[0] = 0x51000000;
    L121180:
        r[2].ud[0] = r[17].ud[0] < r[30].ud[0] ? 1 : 0;
        r[16].ud[0] = r[17].ud[0] + 0;
        if (r[2].ud[0] == 0) r[16].ud[0] = r[30].ud[0];
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x120c80, 0x121198)) // sceVif1PkCnt
            return;
    L121198:
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = 2;
        r[6].ud[0] = 3;
        if (call.callGuest(8, 0x120f90, 0x1211a8)) // sceVif1PkAlign
            return;
    L1211a8:
        r[5].ud[0] = 0x50000000;
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = r[5].ud[0] | 0x1;
        if (call.callGuest(8, 0x121010, 0x1211b8)) // sceVif1PkAddCode
            return;
    L1211b8:
        r[4].ud[0] = r[23].ud[0] + 0;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x120f78, 0x1211c4)) // sceVif1PkReserve
            return;
    L1211c4:
        r[5].ud[0] = r[16].ud[0] ^ r[30].ud[0];
        r[3].ud[0] = (r[16].ud[0] << 32) >> 32;
        r[6].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[3].ud[0] | r[21].ud[0];
        r[8].ud[0] = r[16].ud[0] | r[18].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[19].ud[0];
        dword(call, r[2].uw[0] + 0x8) = 0;
        if (r[5].ud[0] == 0) r[3].ud[0] = r[4].ud[0];
        r[7].ud[0] = 0 + 0;
        r[5].ud[0] = r[20].ud[0] + 0;
        dword(call, r[2].uw[0]) = r[3].ud[0];
        r[4].ud[0] = r[23].ud[0] + 0;
        r[9].ud[0] = 0 + 0;
        r[30].ud[0] = sx(r[30].uw[0] - r[16].uw[0]);
        if (call.callGuest(8, 0x120cd8, 0x121204)) // sceVif1PkRef
            return;
    L121204:
        r[16].ud[0] = sx(r[16].uw[0] << 4);
        {
            const bool c = r[30].ud[0] != 0;
            r[20].ud[0] = sx(r[20].uw[0] + r[16].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x121180))
                    return;
                goto L121180;
            }
        }
    L121210:
        r[31].ud[0] = dword(call, call.sp() + 0xb0);
        r[30].ud[0] = dword(call, call.sp() + 0xa0);
        r[23].ud[0] = dword(call, call.sp() + 0x90);
        r[22].ud[0] = dword(call, call.sp() + 0x80);
        r[21].ud[0] = dword(call, call.sp() + 0x70);
        r[20].ud[0] = dword(call, call.sp() + 0x60);
        r[19].ud[0] = dword(call, call.sp() + 0x50);
        r[18].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x121058, 0x1210cc, 0x1210d8, 0x1210e4, 0x121104, 0x12111c, 0x121140, 0x121150, 0x121158, 0x121160,
               0x121198, 0x1211a8, 0x1211b8, 0x1211c4, 0x121204, 0x121180);
    DC_REPLACED(0x121058);

    // iTerminateThread(): a leaf (no calls).
    DC_ROUTINE(0x114180, "iTerminateThread", leaf, v0)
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
    DC_ROUTINE(0x1142c0, "iResumeThread", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffc6);
        call.ctx->pc = 0x1142c4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }
    DC_REPLACED(0x1142c0); // the engine answers it by name

    // sceGifPkInit(): a leaf (no calls).
    DC_ROUTINE(0x120750, "sceGifPkInit", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0]) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0x4) = r[5].uw[0];
        return;
    }
    DC_REPLACED(0x120750); // the port's native renderer builds its packets

    // sceGifPkReset(): a leaf (no calls).
    DC_ROUTINE(0x120760, "sceGifPkReset", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0]) = r[2].uw[0];
        return;
    }
    DC_REPLACED(0x120760); // the port's native renderer builds its packets

    // sceGifPkTerminate(): a leaf (no calls).
    DC_ROUTINE(0x120770, "sceGifPkTerminate", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x120780: goto L120780;
        default: break;
        }
        r[5].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = r[5].ud[0] & 0xc;
        {
            const bool c = r[2].ud[0] == 0;
            r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            if (c)
                goto L12079c;
        }
        for (;;)
        {
        L120780:
            word(call, r[5].uw[0]) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x4);
            r[2].ud[0] = r[5].ud[0] & 0xc;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x120780))
                return;
        }
    L12079c:
        {
            const bool c = r[6].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] - r[6].uw[0]);
            if (c)
                goto L1207b8;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) - 0x1);
        r[3].ud[0] = sx(word(call, r[6].uw[0]) + r[2].uw[0]);
        word(call, r[6].uw[0]) = r[3].uw[0];
    L1207b8:
        word(call, r[4].uw[0] + 0x8) = 0;
        r[2].ud[0] = r[5].ud[0] + 0;
        word(call, r[4].uw[0]) = r[5].uw[0];
        return;
    }
    DC_RESUMES(0x120770, 0x120780);
    DC_REPLACED(0x120770); // the port's native renderer builds its packets

    // sceGifPkCnt(): it calls sceGifPkTerminate.
    DC_ROUTINE(0x1207c8, "sceGifPkCnt", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1207f4: goto L1207f4;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[19].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[16].ud[0] = r[7].ud[0] + 0;
        if (call.callGuest(8, 0x120770, 0x1207f4)) // sceGifPkTerminate
            return;
    L1207f4:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[4].ud[0] = 0x10000000;
        r[16].ud[0] = r[16].ud[0] | r[4].ud[0];
        word(call, r[17].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[3].uw[0]) = r[16].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x4);
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[2].ud[0] = sx(r[3].uw[0] + 0xc);
        word(call, r[3].uw[0] + 0x4) = r[18].uw[0];
        word(call, r[17].uw[0]) = r[2].uw[0];
        word(call, r[3].uw[0] + 0x8) = r[19].uw[0];
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        word(call, r[3].uw[0]) = 0;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1207c8, 0x1207f4);
    DC_REPLACED(0x1207c8); // the port's native renderer builds its packets

    // sceGifPkRef(): it calls sceGifPkTerminate.
    DC_ROUTINE(0x120840, "sceGifPkRef", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x12087c: goto L12087c;
        default: break;
        }
        call.open(0x70, saves);
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[21].ud[0];
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        r[21].ud[0] = r[8].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[20].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        r[16].ud[0] = r[9].ud[0] + 0;
        if (call.callGuest(8, 0x120770, 0x12087c)) // sceGifPkTerminate
            return;
    L12087c:
        r[4].ud[0] = 0x30000000;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[3].ud[0] = 0xffffffff9fff0000ull;
        r[16].ud[0] = r[16].ud[0] | (r[17].ud[0] | r[4].ud[0]);
        word(call, r[2].uw[0]) = r[16].uw[0];
        r[18].ud[0] = r[18].ud[0] & (r[3].ud[0] | 0xffff);
        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        r[3].ud[0] = sx(r[2].uw[0] + 0xc);
        word(call, r[2].uw[0]) = r[18].uw[0];
        word(call, r[19].uw[0]) = r[3].uw[0];
        word(call, r[2].uw[0] + 0x4) = r[20].uw[0];
        word(call, r[2].uw[0] + 0x8) = r[21].uw[0];
        r[21].ud[0] = dword(call, call.sp() + 0x50);
        r[20].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        call.close(0x70, saves);
    }
    DC_RESUMES(0x120840, 0x12087c);
    DC_REPLACED(0x120840); // the port's native renderer builds its packets

    // sceGifPkEnd(): it calls sceGifPkTerminate.
    DC_ROUTINE(0x1208d8, "sceGifPkEnd", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x120904: goto L120904;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[19].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[16].ud[0] = r[7].ud[0] + 0;
        if (call.callGuest(8, 0x120770, 0x120904)) // sceGifPkTerminate
            return;
    L120904:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[4].ud[0] = 0x70000000;
        r[16].ud[0] = r[16].ud[0] | r[4].ud[0];
        word(call, r[17].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[3].uw[0]) = r[16].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x4);
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[2].ud[0] = sx(r[3].uw[0] + 0xc);
        word(call, r[3].uw[0] + 0x4) = r[18].uw[0];
        word(call, r[17].uw[0]) = r[2].uw[0];
        word(call, r[3].uw[0] + 0x8) = r[19].uw[0];
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        word(call, r[3].uw[0]) = 0;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1208d8, 0x120904);
    DC_REPLACED(0x1208d8); // the port's native renderer builds its packets

    // sceGifPkReserve(): a leaf (no calls).
    DC_ROUTINE(0x120950, "sceGifPkReserve", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(r[2].uw[0] + (r[5].uw[0] << 2));
        word(call, r[4].uw[0]) = r[5].uw[0];
        return;
    }
    DC_REPLACED(0x120950); // the port's native renderer builds its packets

    // sceGifPkOpenGifTag(): a leaf (no calls).
    DC_ROUTINE(0x120968, "sceGifPkOpenGifTag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + 0x10);
        sq(call.ram, r[2].uw[0], &r[5]);
        word(call, r[4].uw[0]) = r[3].uw[0];
        word(call, r[4].uw[0] + 0xc) = r[2].uw[0];
        return;
    }
    DC_REPLACED(0x120968); // the port's native renderer builds its packets

    // sceGifPkCloseGifTag(): a leaf (no calls).
    DC_ROUTINE(0x120980, "sceGifPkCloseGifTag", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1209f8: goto L1209f8;
        default: break;
        }
        r[10].ud[0] = r[4].ud[0] + 0;
        r[7].ud[0] = 0xc000;
        r[8].ud[0] = sx(word(call, r[10].uw[0] + 0xc));
        r[5].ud[0] = 0x10;
        r[2].ud[0] = sx(word(call, r[10].uw[0]));
        r[6].ud[0] = dword(call, r[8].uw[0]);
        r[9].ud[0] = r[2].ud[0] + 0;
        r[7].ud[0] = r[6].ud[0] & (r[7].ud[0] << 44);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0] - r[8].uw[0]) >> 3) - 0x2);
        r[4].ud[0] = r[6].ud[0] >> 60;
        r[2].ud[0] = sx(r[3].uw[0] >> 1);
        if (r[4].ud[0] != 0) r[5].ud[0] = r[4].ud[0];
        if (r[7].ud[0] != 0) r[2].ud[0] = r[3].ud[0];
        if (r[5].ud[0] == 0)
        {
            call.ctx->pc = 0x1209c4;
            bozo_break(call.ram, call.ctx, call.rt, 0x7);
            goto L1209c8;
        }
    L1209c8:
        word(call, r[10].uw[0] + 0xc) = 0;
        r[2].ud[0] = sx((r[2].uw[0] + r[5].uw[0]) - 0x1);
        r[3].ud[0] = r[9].ud[0] & 0xc;
        bozo::divu(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        r[2].ud[0] = (r[2].ud[0] << 32) >> 32;
        r[6].ud[0] = r[6].ud[0] + r[2].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            dword(call, r[8].uw[0]) = r[6].ud[0];
            if (c)
                goto L120a14;
        }
        for (;;)
        {
        L1209f8:
            word(call, r[9].uw[0]) = 0;
            r[9].ud[0] = sx(r[9].uw[0] + 0x4);
            r[2].ud[0] = r[9].ud[0] & 0xc;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1209f8))
                return;
        }
    L120a14:
        word(call, r[10].uw[0]) = r[9].uw[0];
        return;
    }
    DC_RESUMES(0x120980, 0x1209f8);
    DC_REPLACED(0x120980); // the port's native renderer builds its packets

    // sceGifPkAddGsAD(): a leaf (no calls).
    DC_ROUTINE(0x120a20, "sceGifPkAddGsAD", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = (r[5].ud[0] << 32) >> 32;
        dword(call, r[2].uw[0]) = r[6].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x8);
        dword(call, r[2].uw[0]) = r[5].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x8);
        word(call, r[4].uw[0]) = r[2].uw[0];
        return;
    }
    DC_REPLACED(0x120a20); // the port's native renderer builds its packets

    // sceGifPkRefLoadImage(): it calls sceGifPkCnt, sceGifPkOpenGifTag, sceGifPkAddGsAD, sceGifPkCloseGifTag,
    // sceGifPkReserve, sceGifPkRef.
    DC_ROUTINE(0x120a48, "sceGifPkRefLoadImage", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x120ac4: goto L120ac4;
        case 0x120ad0: goto L120ad0;
        case 0x120af0: goto L120af0;
        case 0x120b08: goto L120b08;
        case 0x120b2c: goto L120b2c;
        case 0x120b3c: goto L120b3c;
        case 0x120b44: goto L120b44;
        case 0x120b80: goto L120b80;
        case 0x120b8c: goto L120b8c;
        case 0x120bcc: goto L120bcc;
        case 0x120b60: goto L120b60;
        default: break;
        }
        call.open(0xc0, saves);
        r[2].ud[0] = 0x2a0000;
        dword(call, call.sp() + 0xa0) = r[30].ud[0];
        r[3].ud[0] = 0x298c88;
        r[30].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x90) = r[23].ud[0];
        dword(call, call.sp() + 0x80) = r[22].ud[0];
        r[23].ud[0] = r[9].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[21].ud[0];
        r[22].ud[0] = r[10].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[20].ud[0];
        r[21].ud[0] = r[8].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[19].ud[0];
        r[20].ud[0] = r[11].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[18].ud[0];
        r[19].ud[0] = r[6].ud[0] & 0xff;
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        r[18].ud[0] = r[7].ud[0] & 0xffff;
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[6].ud[0] = 0 + 0;
        dword(call, call.sp() + 0xb0) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] & 0xffff;
        r[5].ud[0] = 0 + 0;
        r[12].ud[0] = loadImageTags(call.ram).gifTagHi;
        r[7].ud[0] = 0 + 0;
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = loadImageTags(call.ram).gifTagLo;
        r[17].ud[0] = sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0xc0));
        r[4].ud[0] = r[30].ud[0] + 0;
        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[12].ud[0];
        if (call.callGuest(8, 0x1207c8, 0x120ac4)) // sceGifPkCnt
            return;
    L120ac4:
        lq(call.ram, call.sp(), &r[5]);
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x120968, 0x120ad0)) // sceGifPkOpenGifTag
            return;
    L120ad0:
        r[18].ud[0] = r[18].ud[0] << 48;
        r[16].ud[0] = (r[16].ud[0] << 32) | r[18].ud[0];
        r[19].ud[0] = r[19].ud[0] << 56;
        r[6].ud[0] = r[16].ud[0] | r[19].ud[0];
        r[4].ud[0] = r[30].ud[0] + 0;
        r[5].ud[0] = 0x50;
        if (call.callGuest(8, 0x120a20, 0x120af0)) // sceGifPkAddGsAD
            return;
    L120af0:
        r[22].ud[0] = r[22].ud[0] << 32;
        r[20].ud[0] = r[20].ud[0] << 48;
        r[6].ud[0] = r[22].ud[0] | r[20].ud[0];
        r[4].ud[0] = r[30].ud[0] + 0;
        r[5].ud[0] = 0x51;
        if (call.callGuest(8, 0x120a20, 0x120b08)) // sceGifPkAddGsAD
            return;
    L120b08:
        r[17].ud[0] = (r[17].ud[0] << 32) >> 32;
        r[4].ud[0] = r[30].ud[0] + 0;
        r[2].ud[0] = sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0xc8)) << 32;
        r[5].ud[0] = 0x52;
        DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = r[2].ud[0];
        r[6].ud[0] = r[17].ud[0] | r[2].ud[0];
        if (call.callGuest(8, 0x120a20, 0x120b2c)) // sceGifPkAddGsAD
            return;
    L120b2c:
        r[4].ud[0] = r[30].ud[0] + 0;
        r[5].ud[0] = 0x53;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x120a20, 0x120b3c)) // sceGifPkAddGsAD
            return;
    L120b3c:
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x120980, 0x120b44)) // sceGifPkCloseGifTag
            return;
    L120b44:
        {
            const bool c = r[23].ud[0] == 0;
            r[17].ud[0] = 0x7fff;
            if (c)
                goto L120bd8;
        }
        r[19].ud[0] = 0x8000000;
        r[19].ud[0] = (r[19].ud[0] << 32) | 0x8000;
        r[18].ud[0] = 0x8000;
        r[18].ud[0] = r[18].ud[0] << 44;
    L120b60:
        r[2].ud[0] = r[17].ud[0] < r[23].ud[0] ? 1 : 0;
        r[16].ud[0] = r[17].ud[0] + 0;
        if (r[2].ud[0] == 0) r[16].ud[0] = r[23].ud[0];
        r[4].ud[0] = r[30].ud[0] + 0;
        r[5].ud[0] = 0 + 0;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1207c8, 0x120b80)) // sceGifPkCnt
            return;
    L120b80:
        r[4].ud[0] = r[30].ud[0] + 0;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x120950, 0x120b8c)) // sceGifPkReserve
            return;
    L120b8c:
        r[5].ud[0] = r[16].ud[0] ^ r[23].ud[0];
        r[3].ud[0] = (r[16].ud[0] << 32) >> 32;
        r[6].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[3].ud[0] | r[19].ud[0];
        dword(call, r[2].uw[0] + 0x8) = 0;
        r[3].ud[0] = r[3].ud[0] | r[18].ud[0];
        r[7].ud[0] = 0 + 0;
        if (r[5].ud[0] == 0) r[3].ud[0] = r[4].ud[0];
        r[8].ud[0] = 0 + 0;
        r[5].ud[0] = r[21].ud[0] + 0;
        dword(call, r[2].uw[0]) = r[3].ud[0];
        r[4].ud[0] = r[30].ud[0] + 0;
        r[9].ud[0] = 0 + 0;
        r[23].ud[0] = sx(r[23].uw[0] - r[16].uw[0]);
        if (call.callGuest(8, 0x120840, 0x120bcc)) // sceGifPkRef
            return;
    L120bcc:
        r[16].ud[0] = sx(r[16].uw[0] << 4);
        {
            const bool c = r[23].ud[0] != 0;
            r[21].ud[0] = sx(r[21].uw[0] + r[16].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x120b60))
                    return;
                goto L120b60;
            }
        }
    L120bd8:
        r[31].ud[0] = dword(call, call.sp() + 0xb0);
        r[30].ud[0] = dword(call, call.sp() + 0xa0);
        r[23].ud[0] = dword(call, call.sp() + 0x90);
        r[22].ud[0] = dword(call, call.sp() + 0x80);
        r[21].ud[0] = dword(call, call.sp() + 0x70);
        r[20].ud[0] = dword(call, call.sp() + 0x60);
        r[19].ud[0] = dword(call, call.sp() + 0x50);
        r[18].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x120a48, 0x120ac4, 0x120ad0, 0x120af0, 0x120b08, 0x120b2c, 0x120b3c, 0x120b44, 0x120b80, 0x120b8c,
               0x120bcc, 0x120b60);
    DC_REPLACED(0x120a48); // the port's native renderer builds its packets

    // sceVif1PkInit(): a leaf (no calls).
    DC_ROUTINE(0x120c08, "sceVif1PkInit", leaf, v0)
    {
        auto &r = call.ctx->r;
        word(call, r[4].uw[0]) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0x4) = r[5].uw[0];
        return;
    }
    DC_REPLACED(0x120c08); // the port's native renderer builds its packets

    // sceVif1PkReset(): a leaf (no calls).
    DC_ROUTINE(0x120c18, "sceVif1PkReset", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0]) = r[2].uw[0];
        return;
    }
    DC_REPLACED(0x120c18); // the port's native renderer builds its packets

    // sceVif1PkTerminate(): a leaf (no calls).
    DC_ROUTINE(0x120c28, "sceVif1PkTerminate", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x120c38: goto L120c38;
        default: break;
        }
        r[5].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = r[5].ud[0] & 0xc;
        {
            const bool c = r[2].ud[0] == 0;
            r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            if (c)
                goto L120c54;
        }
        for (;;)
        {
        L120c38:
            word(call, r[5].uw[0]) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x4);
            r[2].ud[0] = r[5].ud[0] & 0xc;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x120c38))
                return;
        }
    L120c54:
        {
            const bool c = r[6].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] - r[6].uw[0]);
            if (c)
                goto L120c70;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) - 0x1);
        r[3].ud[0] = sx(word(call, r[6].uw[0]) + r[2].uw[0]);
        word(call, r[6].uw[0]) = r[3].uw[0];
    L120c70:
        word(call, r[4].uw[0] + 0x8) = 0;
        r[2].ud[0] = r[5].ud[0] + 0;
        word(call, r[4].uw[0]) = r[5].uw[0];
        return;
    }
    DC_RESUMES(0x120c28, 0x120c38);
    DC_REPLACED(0x120c28); // the port's native renderer builds its packets

    // sceVif1PkCnt(): it calls sceVif1PkTerminate.
    DC_ROUTINE(0x120c80, "sceVif1PkCnt", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x120c9c: goto L120c9c;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        if (call.callGuest(8, 0x120c28, 0x120c9c)) // sceVif1PkTerminate
            return;
    L120c9c:
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = 0x10000000;
        r[16].ud[0] = r[16].ud[0] | r[3].ud[0];
        word(call, r[17].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[4].uw[0]) = r[16].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x4);
        word(call, r[17].uw[0] + 0xc) = 0;
        r[2].ud[0] = sx(r[4].uw[0] + 0x4);
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        word(call, r[4].uw[0]) = 0;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x120c80, 0x120c9c);
    DC_REPLACED(0x120c80); // the port's native renderer builds its packets

    // sceVif1PkCall(): it calls sceVif1PkTerminate.
    DC_ROUTINE(0x120d70, "sceVif1PkCall", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x120d94: goto L120d94;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[16].ud[0] = r[6].ud[0] + 0;
        if (call.callGuest(8, 0x120c28, 0x120d94)) // sceVif1PkTerminate
            return;
    L120d94:
        r[5].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = 0x50000000;
        r[16].ud[0] = r[16].ud[0] | r[3].ud[0];
        r[4].ud[0] = 0xffffffff9fff0000ull;
        word(call, r[5].uw[0]) = r[16].uw[0];
        r[4].ud[0] = r[4].ud[0] | 0xffff;
        r[5].ud[0] = sx(r[5].uw[0] + 0x4);
        r[18].ud[0] = r[18].ud[0] & r[4].ud[0];
        r[3].ud[0] = sx(r[5].uw[0] + 0x4);
        word(call, r[17].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[5].uw[0]) = r[18].uw[0];
        word(call, r[17].uw[0]) = r[3].uw[0];
        word(call, r[17].uw[0] + 0xc) = 0;
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        call.close(0x40, saves);
    }
    DC_RESUMES(0x120d70, 0x120d94);
    DC_REPLACED(0x120d70); // the port's native renderer builds its packets

    // sceVif1PkEnd(): it calls sceVif1PkTerminate.
    DC_ROUTINE(0x120de0, "sceVif1PkEnd", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x120dfc: goto L120dfc;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[16].ud[0] = r[5].ud[0] + 0;
        if (call.callGuest(8, 0x120c28, 0x120dfc)) // sceVif1PkTerminate
            return;
    L120dfc:
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = 0x70000000;
        r[16].ud[0] = r[16].ud[0] | r[3].ud[0];
        word(call, r[17].uw[0] + 0x8) = r[2].uw[0];
        word(call, r[4].uw[0]) = r[16].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x4);
        word(call, r[17].uw[0] + 0xc) = 0;
        r[2].ud[0] = sx(r[4].uw[0] + 0x4);
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        word(call, r[17].uw[0]) = r[2].uw[0];
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        word(call, r[4].uw[0]) = 0;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x120de0, 0x120dfc);
    DC_REPLACED(0x120de0); // the port's native renderer builds its packets

    // sceVif1PkOpenDirectCode(): it calls sceVif1PkAlign.
    DC_ROUTINE(0x120e38, "sceVif1PkOpenDirectCode", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x120e5c: goto L120e5c;
        default: break;
        }
        call.open(0x30, saves);
        r[6].ud[0] = 3;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[5].ud[0] = 2;
        if (call.callGuest(8, 0x120f90, 0x120e5c)) // sceVif1PkAlign
            return;
    L120e5c:
        r[5].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = 0xffffffffd0000000ull;
        r[4].ud[0] = 0x50000000;
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[3].ud[0] = sx(r[5].uw[0] + 0x4);
        if (r[17].ud[0] != 0) r[4].ud[0] = r[2].ud[0];
        word(call, r[16].uw[0]) = r[3].uw[0];
        word(call, r[16].uw[0] + 0xc) = r[5].uw[0];
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        word(call, r[5].uw[0]) = r[4].uw[0];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x120e38, 0x120e5c);
    DC_REPLACED(0x120e38); // the port's native renderer builds its packets

    // sceVif1PkCloseDirectCode(): a leaf (no calls).
    DC_ROUTINE(0x120e90, "sceVif1PkCloseDirectCode", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        r[2].ud[0] = sx(word(call, r[4].uw[0]) - 0x4);
        word(call, r[4].uw[0] + 0xc) = 0;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0] - r[5].uw[0]) >> 2) >> 2);
        r[3].ud[0] = sx(word(call, r[5].uw[0]) + r[2].uw[0]);
        word(call, r[5].uw[0]) = r[3].uw[0];
        return;
    }
    DC_REPLACED(0x120e90); // the port's native renderer builds its packets

    // sceVif1PkOpenGifTag(): a leaf (no calls).
    DC_ROUTINE(0x120ec0, "sceVif1PkOpenGifTag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + 0x10);
        sq(call.ram, r[2].uw[0], &r[5]);
        word(call, r[4].uw[0]) = r[3].uw[0];
        word(call, r[4].uw[0] + 0x14) = r[2].uw[0];
        return;
    }
    DC_REPLACED(0x120ec0); // the port's native renderer builds its packets

    // sceVif1PkCloseGifTag(): a leaf (no calls).
    DC_ROUTINE(0x120ed8, "sceVif1PkCloseGifTag", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x120f50: goto L120f50;
        default: break;
        }
        r[10].ud[0] = r[4].ud[0] + 0;
        r[7].ud[0] = 0xc000;
        r[8].ud[0] = sx(word(call, r[10].uw[0] + 0x14));
        r[5].ud[0] = 0x10;
        r[2].ud[0] = sx(word(call, r[10].uw[0]));
        r[6].ud[0] = dword(call, r[8].uw[0]);
        r[9].ud[0] = r[2].ud[0] + 0;
        r[7].ud[0] = r[6].ud[0] & (r[7].ud[0] << 44);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0] - r[8].uw[0]) >> 3) - 0x2);
        r[4].ud[0] = r[6].ud[0] >> 60;
        r[2].ud[0] = sx(r[3].uw[0] >> 1);
        if (r[4].ud[0] != 0) r[5].ud[0] = r[4].ud[0];
        if (r[7].ud[0] != 0) r[2].ud[0] = r[3].ud[0];
        if (r[5].ud[0] == 0)
        {
            call.ctx->pc = 0x120f1c;
            bozo_break(call.ram, call.ctx, call.rt, 0x7);
            goto L120f20;
        }
    L120f20:
        word(call, r[10].uw[0] + 0x14) = 0;
        r[2].ud[0] = sx((r[2].uw[0] + r[5].uw[0]) - 0x1);
        r[3].ud[0] = r[9].ud[0] & 0xc;
        bozo::divu(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        r[2].ud[0] = (r[2].ud[0] << 32) >> 32;
        r[6].ud[0] = r[6].ud[0] + r[2].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            dword(call, r[8].uw[0]) = r[6].ud[0];
            if (c)
                goto L120f6c;
        }
        for (;;)
        {
        L120f50:
            word(call, r[9].uw[0]) = 0;
            r[9].ud[0] = sx(r[9].uw[0] + 0x4);
            r[2].ud[0] = r[9].ud[0] & 0xc;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x120f50))
                return;
        }
    L120f6c:
        word(call, r[10].uw[0]) = r[9].uw[0];
        return;
    }
    DC_RESUMES(0x120ed8, 0x120f50);
    DC_REPLACED(0x120ed8); // the port's native renderer builds its packets

    // sceVif1PkReserve(): a leaf (no calls).
    DC_ROUTINE(0x120f78, "sceVif1PkReserve", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(r[2].uw[0] + (r[5].uw[0] << 2));
        word(call, r[4].uw[0]) = r[5].uw[0];
        return;
    }
    DC_REPLACED(0x120f78); // the port's native renderer builds its packets

    // sceVif1PkAlign(): a leaf (no calls).
    DC_ROUTINE(0x120f90, "sceVif1PkAlign", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x120fe8: goto L120fe8;
        default: break;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x2) & 0x1f;
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = sx(0x20u - r[5].uw[0]);
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[5].ud[0] = sx(word(call, r[4].uw[0]));
        r[7].ud[0] = sx(r[2].uw[0] >> (r[3].uw[0] & 31));
        r[2].ud[0] = ~(0 | r[7].ud[0]);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[6].ud[0] = sx(r[2].uw[0] + (r[6].uw[0] << 2));
        r[3].ud[0] = r[6].ud[0] < r[5].ud[0] ? 1 : 0;
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = sx(r[6].uw[0] + 0x1);
            if (c)
                goto L120fd0;
        }
        r[6].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
    L120fd0:
        r[2].ud[0] = r[5].ud[0] < r[6].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = sx(r[5].uw[0] + 0x4);
            if (c)
                goto L121004;
        }
        word(call, r[5].uw[0]) = 0;
        goto L120ff4;
        for (;;)
        {
        L120fe8:
            r[5].ud[0] = r[3].ud[0] + 0;
            r[3].ud[0] = sx(r[5].uw[0] + 0x4);
            word(call, r[5].uw[0]) = 0;
        L120ff4:
            word(call, r[4].uw[0]) = r[3].uw[0];
            r[2].ud[0] = r[3].ud[0] < r[6].ud[0] ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x120fe8))
                return;
        }
    L121004:
        return;
    }
    DC_RESUMES(0x120f90, 0x120fe8);
    DC_REPLACED(0x120f90); // the port's native renderer builds its packets

    // sceVif1PkAddGsAD(): a leaf (no calls).
    DC_ROUTINE(0x121028, "sceVif1PkAddGsAD", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0] << 32) >> 32);
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 32);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + 0x4);
        r[3].ud[0] = sx(r[2].uw[0] + 0xc);
        word(call, r[2].uw[0]) = r[6].uw[0];
        word(call, r[4].uw[0]) = r[3].uw[0];
        word(call, r[2].uw[0] + 0x4) = r[5].uw[0];
        word(call, r[2].uw[0] + 0x8) = 0;
        return;
    }
    DC_REPLACED(0x121028); // the port's native renderer builds its packets

    // kputchar(): a leaf (no calls).
    DC_ROUTINE(0x115aa8, "kputchar", leaf, v0)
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
    DC_ROUTINE(0x122268, "sceVpu0Reset", leaf, v0)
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
