// The Sony system libraries the game links (libkernel's helpers, libgraph, libcdvd, libsif's RPC client, libsdr's
// remote client, the file I/O client): the routines the engine's own handlers do not take, as the original runs them.
// The kernel itself (its syscalls) and the IOP stay the engine's: a syscall here calls it as the original does.
// Hardware registers (INTC_STAT) are reached through the engine's memory map, as the generated code reaches them.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
    }

    // sceGsSetHalfOffset(): a leaf (no calls).
    DC_ROUTINE(0x113e48, "sceGsSetHalfOffset", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = dword(call, r[4].uw[0] + 0x30);
        r[5].ud[0] = sx(r[5].uw[0] << 16);
        r[6].ud[0] = sx(r[6].uw[0] << 16);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 16));
        r[3].ud[0] = r[2].ud[0] >> 16;
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 16));
        r[2].ud[0] = r[2].ud[0] >> 48;
        r[3].ud[0] = r[3].ud[0] & 0x7ff;
        r[2].ud[0] = r[2].ud[0] & 0x7ff;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[6].ud[0] << 48;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[5].ud[0] = r[5].ud[0] << 48;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[2].ud[0] = r[2].ud[0] >> 1;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 48);
        r[3].ud[0] = r[3].ud[0] >> 1;
        r[6].ud[0] = r[6].ud[0] - r[2].ud[0];
        r[5].ud[0] = r[5].ud[0] - r[3].ud[0];
        r[2].ud[0] = r[6].ud[0] << 4;
        r[7].ud[0] = sx(r[7].uw[0] << 16);
        {
            const bool c = r[7].ud[0] == 0;
            r[5].ud[0] = r[5].ud[0] << 4;
            if (c)
                goto L113ec0;
        }
        r[2].ud[0] = r[2].ud[0] + 0x8;
        r[2].ud[0] = r[2].ud[0] << 32;
        goto L113ec4;
    L113ec0:
        r[2].ud[0] = r[6].ud[0] << 36;
    L113ec4:
        r[2].ud[0] = r[5].ud[0] | r[2].ud[0];
        dword(call, r[4].uw[0] + 0x20) = r[2].ud[0];
        return;
    }

    // CB_DelayTh(): a leaf (no calls).
    DC_ROUTINE(0x109598, "CB_DelayTh", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[4].ud[0] = r[6].ud[0] + 0; bozo_tail_call(call.ram, call.ctx, call.rt, 0x114350); return;
    }

    // cd_callback(): it calls iSignalSema.
    DC_ROUTINE(0x109648, "cd_callback", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1096ac: goto L1096ac;
        case 0x1096d4: goto L1096d4;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = 0x250000;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[16].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = 0x250000;
        word(call, 0x2502c0) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, 0x2502c0));
        word(call, 0x2502c4) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, 0x250290));
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L1096a0;
        }
        r[3].ud[0] = sx(word(call, 0x2502c0));
        r[2].ud[0] = 0xb;
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x250000;
            if (c)
                goto L1096a0;
        }
        word(call, 0x2502c0) = 0;
        r[2].ud[0] = 0x250000;
        word(call, 0x25028c) = 0;
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto L1096ec;
    L1096a0:
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x280));
        if (call.callGuest(8, 0x114350, 0x1096ac)) // iSignalSema
            return;
    L1096ac:
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x25027c));
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L1096dc;
        }
        r[3].ud[0] = sx(word(call, 0x2502bc));
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L1096dc;
        }
        r[4].ud[0] = sx(word(call, 0x250288));
        if (call.callGuest(8, 0x114350, 0x1096d4)) // iSignalSema
            return;
    L1096d4:
        goto L1096e4;
    L1096dc:
        r[2].ud[0] = 0x250000;
        word(call, 0x25028c) = 0;
    L1096e4:
        word(call, r[16].uw[0] + 0x2c0) = 0;
        r[31].ud[0] = dword(call, call.sp() + 0x10);
    L1096ec:
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x109648, 0x1096ac, 0x1096d4);

    // _Cdvd_cbLoop(): it calls WaitSema, ExitDeleteThread, printf, PowerOffCB.
    DC_ROUTINE(0x1096f8, "_Cdvd_cbLoop", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x109748: goto L109748;
        case 0x109768: goto L109768;
        case 0x109780: goto L109780;
        case 0x1097a0: goto L1097a0;
        case 0x1097b8: goto L1097b8;
        case 0x109740: goto L109740;
        default: break;
        }
        call.open(0x90, saves);
        dword(call, call.sp() + 0x70) = r[23].ud[0];
        dword(call, call.sp() + 0x60) = r[22].ud[0];
        r[23].ud[0] = 0x250000;
        dword(call, call.sp() + 0x50) = r[21].ud[0];
        r[22].ud[0] = 0x250000;
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        r[21].ud[0] = 0x250000;
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        r[20].ud[0] = 0x290000;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[19].ud[0] = 0x250000;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = 0x250000;
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = 0x250000;
        dword(call, call.sp() + 0x80) = r[31].ud[0];
        r[16].ud[0] = 0x250000;
    L109740:
        r[4].ud[0] = sx(word(call, r[23].uw[0] + 0x288));
        if (call.callGuest(8, 0x114360, 0x109748)) // WaitSema
            return;
    L109748:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x2c0));
        r[2].ud[0] = sx(0xffffffff);
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x270));
            if (c)
                goto L10976c;
        }
        word(call, r[18].uw[0] + 0x28c) = 0;
        word(call, r[22].uw[0] + 0x27c) = 0;
        word(call, r[19].uw[0] + 0x2c0) = 0;
        if (call.callGuest(8, 0x114160, 0x109768)) // ExitDeleteThread
            return;
    L109768:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x270));
    L10976c:
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[4].ud[0] = sx(r[20].uw[0] + 0x6f98);
            if (c)
                goto L109780;
        }
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x2bc));
        r[6].ud[0] = sx(word(call, r[16].uw[0] + 0x2c4));
        if (call.callGuest(8, 0x104698, 0x109780)) // printf
            return;
    L109780:
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x2bc));
        if (r[3].ud[0] == 0)
            goto L1097a0;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x2c4));
        if (r[2].ud[0] == 0)
            goto L1097a0;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x2c4));
        if (call.callGuest(8, r[3].uw[0], 0x1097a0))
            return;
    L1097a0:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x2c4));
        r[2].ud[0] = 0xb;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1097b8;
        if (call.callGuest(8, 0x109b60, 0x1097b8)) // PowerOffCB
            return;
    L1097b8:
        word(call, r[18].uw[0] + 0x28c) = 0;
        if (call.checkpoint(32, 0x109740))
            return;
        goto L109740;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1097c0);
    }
    DC_RESUMES(0x1096f8, 0x109748, 0x109768, 0x109780, 0x1097a0, 0x1097b8, 0x109740);

    // cd_read_intr(): a leaf (no calls).
    DC_ROUTINE(0x109898, "cd_read_intr", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1098c8: goto L1098c8;
        case 0x109910: goto L109910;
        default: break;
        }
        r[2].ud[0] = 0x20000000;
        r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[9].ud[0] = 0x250000;
            if (c)
                goto L1098f0;
        }
        r[8].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L1098f0;
        }
        r[7].ud[0] = sx(r[6].uw[0] + 0x10);
        r[9].ud[0] = 0x250000;
        r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
    L1098c8:
        r[4].ud[0] = sx(r[8].uw[0] + r[5].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x1098c8))
                    return;
                goto L1098c8;
            }
        }
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        goto L1098f4;
    L1098f0:
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
    L1098f4:
        if (sd(r[2].ud[0]) <= 0)
            goto L109930;
        r[8].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L109930;
        }
        r[7].ud[0] = sx(r[6].uw[0] + 0x50);
        r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
    L109910:
        r[4].ud[0] = sx(r[8].uw[0] + r[5].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x109910))
                    return;
                goto L109910;
            }
        }
    L109930:
        r[4].ud[0] = sx(r[9].uw[0] + 0x2c0);
        call.tailCall(0x109648); // cd_callback, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x109898, 0x1098c8, 0x109910);

    // cmd_sem_init(): it calls CreateSema.
    DC_ROUTINE(0x109938, "cmd_sem_init", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10998c: goto L10998c;
        case 0x109998: goto L109998;
        case 0x1099a8: goto L1099a8;
        default: break;
        }
        call.open(0x50, saves);
        r[3].ud[0] = sx(0xffffffff);
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        r[17].ud[0] = 0x250000;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[2].ud[0] = sx(word(call, 0x250280));
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            dword(call, call.sp() + 0x20) = r[16].ud[0];
            if (c)
                goto L109970;
        }
        r[16].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x250284));
        {
            const bool c = r[2].ud[0] != r[3].ud[0];
            r[31].ud[0] = dword(call, call.sp() + 0x40);
            if (c)
                goto L1099bc;
        }
        r[2].ud[0] = 1;
        goto L109978;
    L109970:
        r[16].ud[0] = 0x250000;
        r[2].ud[0] = 1;
    L109978:
        word(call, call.sp() + 0x14) = 0;
        word(call, call.sp() + 0x4) = r[2].uw[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x8) = r[2].uw[0];
        if (call.callGuest(8, 0x114320, 0x10998c)) // CreateSema
            return;
    L10998c:
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, r[17].uw[0] + 0x280) = r[2].uw[0];
        if (call.callGuest(8, 0x114320, 0x109998)) // CreateSema
            return;
    L109998:
        word(call, r[16].uw[0] + 0x284) = r[2].uw[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x8) = 0;
        if (call.callGuest(8, 0x114320, 0x1099a8)) // CreateSema
            return;
    L1099a8:
        r[3].ud[0] = 0x250000;
        word(call, 0x250288) = r[2].uw[0];
        r[2].ud[0] = 0x250000;
        word(call, 0x25028c) = 0;
        r[31].ud[0] = dword(call, call.sp() + 0x40);
    L1099bc:
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x109938, 0x10998c, 0x109998, 0x1099a8);

    // cdvd_exit(): it calls SignalSema, DeleteSema.
    DC_ROUTINE(0x1099d0, "cdvd_exit", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x109a00: goto L109a00;
        case 0x109a18: goto L109a18;
        case 0x109a24: goto L109a24;
        default: break;
        }
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xffffffe0);
        r[3].ud[0] = sx(word(call, 0x25027c));
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            dword(call, call.sp()) = r[16].ud[0];
            if (c)
                goto L109a08;
        }
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = sx(0xffffffff);
        word(call, 0x2502c0) = r[2].uw[0];
        r[16].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250288));
        if (call.callGuest(8, 0x114340, 0x109a00)) // SignalSema
            return;
    L109a00:
        r[2].ud[0] = 0x250000;
        goto L109a10;
    L109a08:
        r[16].ud[0] = 0x250000;
        r[2].ud[0] = 0x250000;
    L109a10:
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x280));
        if (call.callGuest(8, 0x114330, 0x109a18)) // DeleteSema
            return;
    L109a18:
        r[3].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250284));
        if (call.callGuest(8, 0x114330, 0x109a24)) // DeleteSema
            return;
    L109a24:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x288));
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x20); bozo_tail_call(call.ram, call.ctx, call.rt, 0x114330); return;
    }
    DC_RESUMES(0x1099d0, 0x109a00, 0x109a18, 0x109a24);

    // PowerOffCB(): it calls sceSifInitRpc, sceSifBindRpc, printf, sceSifCallRpc.
    DC_ROUTINE(0x109b60, "PowerOffCB", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x109b84: goto L109b84;
        case 0x109ba0: goto L109ba0;
        case 0x109bec: goto L109bec;
        case 0x109c10: goto L109c10;
        case 0x109c18: goto L109c18;
        case 0x109bd8: goto L109bd8;
        case 0x109b98: goto L109b98;
        case 0x109c84: goto L109c84;
        default: break;
        }
        call.open(0x60, saves);
        r[4].ud[0] = 0 + 0;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[18].ud[0] = 0x250000;
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        if (call.callGuest(8, 0x116c48, 0x109b84)) // sceSifInitRpc
            return;
    L109b84:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x294));
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[19].ud[0] = 0x2a0000;
            if (c)
                goto L109c48;
        }
        r[17].ud[0] = 0 + 0;
        goto L109bd4;
    L109b98:
        r[4].ud[0] = sx(r[17].uw[0] + 0x1);
        r[3].ud[0] = sx(0xffffffff);
    L109ba0:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x109ba0))
                return;
            goto L109ba0;
        }
        r[2].ud[0] = r[17].ud[0] + 0;
        r[2].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[17].ud[0] = r[4].ud[0] + 0;
            if (c)
                goto L109bd4;
        }
        r[2].ud[0] = 0 + 0;
        goto L109c8c;
    L109bd4:
        r[16].ud[0] = sx(r[19].uw[0] + 0x39e0);
    L109bd8:
        r[5].ud[0] = 0xffffffff80000000ull;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[5].ud[0] | 0x596;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1172d8, 0x109bec)) // sceSifBindRpc
            return;
    L109bec:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x24));
            goto L109c3c;
        }
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, 0x250270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[2].ud[0] = 0x100000;
            if (c)
                goto L109c14;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x296fc0;
        if (call.callGuest(8, 0x104698, 0x109c10)) // printf
            return;
    L109c10:
        r[2].ud[0] = 0x100000;
    L109c14:
        r[3].ud[0] = sx(0xffffffff);
    L109c18:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x109c18))
                return;
            goto L109c18;
        }
        r[16].ud[0] = sx(r[19].uw[0] + 0x39e0);
        if (call.checkpoint(32, 0x109bd8))
            return;
        goto L109bd8;
    L109c3c:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x100000;
            if (c)
            {
                if (call.checkpoint(32, 0x109b98))
                    return;
                goto L109b98;
            }
        }
        word(call, r[18].uw[0] + 0x294) = 0;
    L109c48:
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0xb;
        r[5].ud[0] = 0x2a3a08;
        r[11].ud[0] = 0x110000;
        word(call, call.sp()) = r[5].uw[0];
        r[4].ud[0] = sx(r[19].uw[0] + 0x39e0);
        word(call, 0x2a3a08) = r[3].uw[0];
        r[11].ud[0] = 0x109648;
        r[5].ud[0] = 1;
        r[6].ud[0] = 1;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0 + 0;
        r[10].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x109c84)) // sceSifCallRpc
            return;
    L109c84:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
    L109c8c:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x109ca8);
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x109b60, 0x109b84, 0x109ba0, 0x109bec, 0x109c10, 0x109c18, 0x109bd8, 0x109b98, 0x109c84);

    // ncmd_prechk(): it calls cmd_sem_init, PollSema, printf, ReferThreadStatus, sceCdSync, SignalSema, sceSifInitRpc,
    // sceSifBindRpc.
    DC_ROUTINE(0x109f98, "ncmd_prechk", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x109fb8: goto L109fb8;
        case 0x109fc4: goto L109fc4;
        case 0x109ff0: goto L109ff0;
        case 0x10a014: goto L10a014;
        case 0x10a01c: goto L10a01c;
        case 0x10a030: goto L10a030;
        case 0x10a040: goto L10a040;
        case 0x10a060: goto L10a060;
        case 0x10a094: goto L10a094;
        case 0x10a0b8: goto L10a0b8;
        case 0x10a0c0: goto L10a0c0;
        case 0x10a080: goto L10a080;
        case 0x10a058: goto L10a058;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[16].ud[0] = 0x250000;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        if (call.callGuest(8, 0x109938, 0x109fb8)) // cmd_sem_init
            return;
    L109fb8:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x280));
        if (call.callGuest(8, 0x114370, 0x109fc4)) // PollSema
            return;
    L109fc4:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x280));
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = 0x250000;
            if (c)
                goto L109ff8;
        }
        r[3].ud[0] = sx(word(call, 0x250270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L10a030;
        }
        r[4].ud[0] = 0x290000;
        r[6].ud[0] = sx(word(call, 0x250278));
        r[4].ud[0] = 0x297050;
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x104698, 0x109ff0)) // printf
            return;
    L109ff0:
        r[2].ud[0] = 0 + 0;
        goto L10a0f0;
    L109ff8:
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x2a3900));
        r[5].ud[0] = 0x2a0000;
        word(call, 0x250278) = r[17].uw[0];
        r[5].ud[0] = 0x2a3908;
        if (call.callGuest(8, 0x114220, 0x10a014)) // ReferThreadStatus
            return;
    L10a014:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x10ad98, 0x10a01c)) // sceCdSync
            return;
    L10a01c:
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = 0 + 0;
            if (c)
                goto L10a038;
        }
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x280));
        if (call.callGuest(8, 0x114340, 0x10a030)) // SignalSema
            return;
    L10a030:
        r[2].ud[0] = 0 + 0;
        goto L10a0f0;
    L10a038:
        r[18].ud[0] = 0x250000;
        if (call.callGuest(8, 0x116c48, 0x10a040)) // sceSifInitRpc
            return;
    L10a040:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x29c));
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = 1;
            if (c)
                goto L10a0f0;
        }
        r[17].ud[0] = 0x2a0000;
        goto L10a07c;
    L10a058:
        r[2].ud[0] = 0x100000;
        r[3].ud[0] = sx(0xffffffff);
    L10a060:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x10a060))
                return;
            goto L10a060;
        }
    L10a07c:
        r[16].ud[0] = sx(r[17].uw[0] + 0x3c00);
    L10a080:
        r[5].ud[0] = 0xffffffff80000000ull;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[5].ud[0] | 0x595;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1172d8, 0x10a094)) // sceSifBindRpc
            return;
    L10a094:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x24));
            goto L10a0e4;
        }
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, 0x250270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[2].ud[0] = 0x100000;
            if (c)
                goto L10a0bc;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x297078;
        if (call.callGuest(8, 0x104698, 0x10a0b8)) // printf
            return;
    L10a0b8:
        r[2].ud[0] = 0x100000;
    L10a0bc:
        r[3].ud[0] = sx(0xffffffff);
    L10a0c0:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x10a0c0))
                return;
            goto L10a0c0;
        }
        r[16].ud[0] = sx(r[17].uw[0] + 0x3c00);
        if (call.checkpoint(32, 0x10a080))
            return;
        goto L10a080;
    L10a0e4:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
            {
                if (call.checkpoint(32, 0x10a058))
                    return;
                goto L10a058;
            }
        }
        word(call, r[18].uw[0] + 0x29c) = 0;
    L10a0f0:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x10a108);
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x109f98, 0x109fb8, 0x109fc4, 0x109ff0, 0x10a014, 0x10a01c, 0x10a030, 0x10a040, 0x10a060, 0x10a094,
               0x10a0b8, 0x10a0c0, 0x10a080, 0x10a058);

    // scmd_prechk(): it calls cmd_sem_init, PollSema, printf, ReferThreadStatus, sceCdSyncS, SignalSema, sceSifInitRpc,
    // sceSifBindRpc.
    DC_ROUTINE(0x10aea0, "scmd_prechk", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10aec0: goto L10aec0;
        case 0x10aecc: goto L10aecc;
        case 0x10aef8: goto L10aef8;
        case 0x10af1c: goto L10af1c;
        case 0x10af24: goto L10af24;
        case 0x10af38: goto L10af38;
        case 0x10af48: goto L10af48;
        case 0x10af68: goto L10af68;
        case 0x10af9c: goto L10af9c;
        case 0x10afc0: goto L10afc0;
        case 0x10afc8: goto L10afc8;
        case 0x10af88: goto L10af88;
        case 0x10af60: goto L10af60;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[16].ud[0] = 0x250000;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        if (call.callGuest(8, 0x109938, 0x10aec0)) // cmd_sem_init
            return;
    L10aec0:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x284));
        if (call.callGuest(8, 0x114370, 0x10aecc)) // PollSema
            return;
    L10aecc:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x284));
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = 0x250000;
            if (c)
                goto L10af00;
        }
        r[3].ud[0] = sx(word(call, 0x250270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L10af38;
        }
        r[4].ud[0] = 0x290000;
        r[6].ud[0] = sx(word(call, 0x250274));
        r[4].ud[0] = 0x297150;
        r[5].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x104698, 0x10aef8)) // printf
            return;
    L10aef8:
        r[2].ud[0] = 0 + 0;
        goto L10aff8;
    L10af00:
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x2a3900));
        r[5].ud[0] = 0x2a0000;
        word(call, 0x250274) = r[17].uw[0];
        r[5].ud[0] = 0x2a3908;
        if (call.callGuest(8, 0x114220, 0x10af1c)) // ReferThreadStatus
            return;
    L10af1c:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x10ae38, 0x10af24)) // sceCdSyncS
            return;
    L10af24:
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = 0 + 0;
            if (c)
                goto L10af40;
        }
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x284));
        if (call.callGuest(8, 0x114340, 0x10af38)) // SignalSema
            return;
    L10af38:
        r[2].ud[0] = 0 + 0;
        goto L10aff8;
    L10af40:
        r[18].ud[0] = 0x250000;
        if (call.callGuest(8, 0x116c48, 0x10af48)) // sceSifInitRpc
            return;
    L10af48:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x2a4));
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = 1;
            if (c)
                goto L10aff8;
        }
        r[17].ud[0] = 0x2a0000;
        goto L10af84;
    L10af60:
        r[2].ud[0] = 0x100000;
        r[3].ud[0] = sx(0xffffffff);
    L10af68:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x10af68))
                return;
            goto L10af68;
        }
    L10af84:
        r[16].ud[0] = sx(r[17].uw[0] + 0x4d60);
    L10af88:
        r[5].ud[0] = 0xffffffff80000000ull;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[5].ud[0] | 0x593;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1172d8, 0x10af9c)) // sceSifBindRpc
            return;
    L10af9c:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x24));
            goto L10afec;
        }
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, 0x250270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[2].ud[0] = 0x100000;
            if (c)
                goto L10afc4;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x297178;
        if (call.callGuest(8, 0x104698, 0x10afc0)) // printf
            return;
    L10afc0:
        r[2].ud[0] = 0x100000;
    L10afc4:
        r[3].ud[0] = sx(0xffffffff);
    L10afc8:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x10afc8))
                return;
            goto L10afc8;
        }
        r[16].ud[0] = sx(r[17].uw[0] + 0x4d60);
        if (call.checkpoint(32, 0x10af88))
            return;
        goto L10af88;
    L10afec:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
            {
                if (call.checkpoint(32, 0x10af60))
                    return;
                goto L10af60;
            }
        }
        word(call, r[18].uw[0] + 0x2a4) = 0;
    L10aff8:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x10b010);
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x10aea0, 0x10aec0, 0x10aecc, 0x10aef8, 0x10af1c, 0x10af24, 0x10af38, 0x10af48, 0x10af68, 0x10af9c,
               0x10afc0, 0x10afc8, 0x10af88, 0x10af60);

    // VSync(): a leaf (no calls).
    DC_ROUTINE(0x1147a0, "VSync", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1147b0: goto L1147b0;
        default: break;
        }
        r[2].ud[0] = 0x10000000;
        r[3].ud[0] = 4;
        r[2].ud[0] = r[2].ud[0] | 0xf000;
        setIoWord(call, r[2].uw[0], r[3].uw[0]); // INTC_STAT (0x1000F000): the vblank-start bit cleared
    L1147b0:
        r[2].ud[0] = 0x10010000;
        r[2].ud[0] = sx(ioWord(call, 0x1000f000)) /* INTC_STAT */;
        r[2].ud[0] = r[2].ud[0] & 0x4;
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1147b0))
                return;
            goto L1147b0;
        }
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x10010000;
        setIoWord(call, 0x1000f000, r[2].uw[0]); // INTC_STAT: the vblank-start bit cleared
        return;
    }
    DC_RESUMES(0x1147a0, 0x1147b0);

    // VSync2(): it calls SetVSyncFlag.
    DC_ROUTINE(0x1147e0, "VSync2", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1147f4: goto L1147f4;
        case 0x114808: goto L114808;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] | 0x8;
        if (call.callGuest(8, 0x114690, 0x1147f4)) // SetVSyncFlag
            return;
    L1147f4:
        r[3].ud[0] = 0x10000000;
        word(call, call.sp()) = 0;
        r[3].ud[0] = r[3].ud[0] | 0xf000;
        r[2].ud[0] = 4;
        setIoWord(call, r[3].uw[0], r[2].uw[0]); // INTC_STAT (0x1000F000): the vblank-start bit cleared
    L114808:
        r[2].ud[0] = 0x10010000;
        r[2].ud[0] = sx(ioWord(call, 0x1000f000)) /* INTC_STAT */;
        r[2].ud[0] = r[2].ud[0] & 0x4;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 4;
            if (c)
                goto L114828;
        }
        r[2].ud[0] = sx(word(call, call.sp()));
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 4;
            if (c)
            {
                if (call.checkpoint(32, 0x114808))
                    return;
                goto L114808;
            }
        }
    L114828:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[1].ud[0] = 0x10010000;
        setIoWord(call, 0x1000f000, r[2].uw[0]); // INTC_STAT: the vblank-start bit cleared
        r[2].ud[0] = dword(call, call.sp() + 0x8);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1147e0, 0x1147f4, 0x114808);

    // ioctl(): a leaf (no calls).
    DC_ROUTINE(0x114968, "ioctl", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(0xffffffff);
        return;
    }

    // sbrk(): it calls EndOfHeap, __errno.
    DC_ROUTINE(0x114978, "sbrk", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1149a0: goto L1149a0;
        case 0x1149d0: goto L1149d0;
        case 0x1149e4: goto L1149e4;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = sx((call.ctx->pc = 0x11498c, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = 0x10000;
        r[17].ud[0] = r[17].ud[0] & r[2].ud[0];
        {
            const bool c = r[17].ud[0] == 0;
            r[18].ud[0] = 0x250000;
            if (c)
                goto L1149c4;
        }
    L1149a0:
        call.ctx->pc = 0x1149a0; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x1149a8, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[3].ud[0] = 0x10000;
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1149a0))
                return;
            goto L1149a0;
        }
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x9e4));
        goto L1149c8;
    L1149c4:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x9e4));
    L1149c8:
        r[16].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        if (call.callGuest(8, 0x114300, 0x1149d0)) // EndOfHeap
            return;
    L1149d0:
        r[2].ud[0] = r[2].ud[0] < r[16].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x9e4));
            goto L1149fc;
        }
        if (call.callGuest(8, 0x101760, 0x1149e4)) // __errno
            return;
    L1149e4:
        r[3].ud[0] = 0xc;
        word(call, r[2].uw[0]) = r[3].uw[0];
        call.ctx->pc = 0x1149ec; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L114a08;
    L1149fc:
        {
            const bool c = r[17].ud[0] == 0;
            word(call, r[18].uw[0] + 0x9e4) = r[16].uw[0];
            if (c)
                goto L114a08;
        }
        call.ctx->pc = 0x114a04; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
    L114a08:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x114978, 0x1149a0, 0x1149d0, 0x1149e4);

    // isatty(): a leaf (no calls).
    DC_ROUTINE(0x114a20, "isatty", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        return;
    }

    // kill(): it calls Exit.
    DC_ROUTINE(0x114a48, "kill", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114a60: goto L114a60;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 1;
        {
            const bool c = r[4].ud[0] != r[2].ud[0];
            dword(call, call.sp()) = r[31].ud[0];
            if (c)
                goto L114a60;
        }
        r[4].ud[0] = r[5].ud[0] + 0;
        if (call.callGuest(8, 0x113f40, 0x114a60)) // Exit
            return;
    L114a60:
        r[31].ud[0] = dword(call, call.sp());
        r[2].ud[0] = 0 + 0;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x114a48, 0x114a60);

    // unlink(): it calls __errno.
    DC_ROUTINE(0x114a98, "unlink", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114aa8: goto L114aa8;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x101760, 0x114aa8)) // __errno
            return;
    L114aa8:
        r[3].ud[0] = 5;
        r[31].ud[0] = dword(call, call.sp());
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(0xffffffff);
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x114a98, 0x114aa8);

    // putnum(): it calls print.
    DC_ROUTINE(0x114ac0, "putnum", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114ad0: goto L114ad0;
        case 0x114b08: goto L114b08;
        default: break;
        }
        call.open(0x20, saves);
        r[6].ud[0] = 7;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[5].ud[0] = r[29].ud[0] + 0;
    L114ad0:
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] >> (r[2].uw[0] & 31));
        r[2].ud[0] = r[2].ud[0] & 0xf;
        r[3].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x57);
            goto L114aec;
        }
        r[2].ud[0] = sx(r[2].uw[0] + 0x30);
    L114aec:
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
        {
            const bool c = sd(r[6].ud[0]) >= 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x114ad0))
                    return;
                goto L114ad0;
            }
        }
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(0);
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1146b0, 0x114b08)) // print
            return;
    L114b08:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x114ac0, 0x114ad0, 0x114b08);

    // get_mem_info(): a leaf (no calls).
    DC_ROUTINE(0x114b18, "get_mem_info", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x200000;
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0]) = r[2].uw[0];
        word(call, r[4].uw[0] + 0x4) = 0;
        return;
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
    L114c00:
        call.ctx->pc = 0x114c00; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x114c08, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x114c00))
                return;
            goto L114c00;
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
        goto out;
    out:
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
    L114d38:
        call.ctx->pc = 0x114d38; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x114d40, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x114d38))
                return;
            goto L114d38;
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
        goto out;
    out:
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

    // topThread(): it calls WaitSema, WakeupThread, RotateThreadReadyQueue, SuspendThread, kprintf.
    DC_ROUTINE(0x1150d8, "topThread", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115110: goto L115110;
        case 0x11514c: goto L11514c;
        case 0x115108: goto L115108;
        case 0x11515c: goto L11515c;
        case 0x11516c: goto L11516c;
        case 0x11517c: goto L11517c;
        default: break;
        }
        call.open(0x60, saves);
        dword(call, call.sp() + 0x40) = r[20].ud[0];
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        r[20].ud[0] = 0x2a0000;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[19].ud[0] = 0x290000;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = 1;
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = 2;
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
    L115108:
        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x53a8));
        if (call.callGuest(8, 0x114360, 0x115110)) // WaitSema
            return;
    L115110:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        {
            const bool c = r[2].ud[0] == r[18].ud[0];
            r[3].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (c)
                goto L115154;
        }
        {
            const bool c = r[3].ud[0] == 0;
            r[4].ud[0] = sx(r[19].uw[0] + 0x7e70);
            if (c)
                goto L115134;
        }
        if (r[2].ud[0] == 0)
            goto L115144;
        goto L115174;
    L115134:
        if (r[2].ud[0] == r[17].ud[0])
            goto L115164;
        goto L115174;
    L115144:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (call.callGuest(8, 0x114250, 0x11514c)) // WakeupThread
            return;
    L11514c:
        if (call.checkpoint(32, 0x115108))
            return;
        goto L115108;
    L115154:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (call.callGuest(8, 0x1141d0, 0x11515c)) // RotateThreadReadyQueue
            return;
    L11515c:
        if (call.checkpoint(32, 0x115108))
            return;
        goto L115108;
    L115164:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (call.callGuest(8, 0x114290, 0x11516c)) // SuspendThread
            return;
    L11516c:
        if (call.checkpoint(32, 0x115108))
            return;
        goto L115108;
    L115174:
        if (call.callGuest(8, 0x116450, 0x11517c)) // kprintf
            return;
    L11517c:
        if (call.checkpoint(32, 0x115108))
            return;
        goto L115108;
    }
    DC_RESUMES(0x1150d8, 0x115110, 0x11514c, 0x115108, 0x11515c, 0x11516c, 0x11517c);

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
        r[3].ud[0] = sx(word(call, 0x2509e8));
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
        r[4].ud[0] = sx(word(call, 0x2a53a8));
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
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x115328, 0x115350, 0x115390);
    DC_REPLACED(0x115328); // the engine answers it by name

    // kputs(): it calls Deci2Call.
    DC_ROUTINE(0x115560, "kputs", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115578: goto L115578;
        default: break;
        }
        call.open(0x20, saves);
        word(call, call.sp()) = r[4].uw[0];
        r[5].ud[0] = r[29].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[4].ud[0] = 0x10;
        if (call.callGuest(8, 0x114750, 0x115578)) // Deci2Call
            return;
    L115578:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x115560, 0x115578);

    // QueueInit(): a leaf (no calls).
    DC_ROUTINE(0x115588, "QueueInit", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x2a5400;
        word(call, 0x2a5400) = r[4].uw[0];
        r[4].ud[0] = 0x2a5410;
        r[2].ud[0] = r[3].ud[0] + 0;
        word(call, 0x2a5408) = r[4].uw[0];
        word(call, 0x2a5404) = 0;
        word(call, 0x2a540c) = r[4].uw[0];
        return;
    }

    // QueuePeekWriteDone(): a leaf (no calls).
    DC_ROUTINE(0x1155b0, "QueuePeekWriteDone", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x10);
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        {
            const bool c = r[4].ud[0] != r[3].ud[0];
            word(call, r[5].uw[0] + 0xc) = r[4].uw[0];
            if (c)
                goto L1155e4;
        }
        r[2].ud[0] = sx(r[5].uw[0] + 0x10);
        word(call, r[5].uw[0] + 0xc) = r[2].uw[0];
    L1155e4:
        return;
    }

    // QueuePeekReadDone(): a leaf (no calls).
    DC_ROUTINE(0x1155f0, "QueuePeekReadDone", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x10);
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        {
            const bool c = r[4].ud[0] != r[3].ud[0];
            word(call, r[5].uw[0] + 0x8) = r[4].uw[0];
            if (c)
                goto L115624;
        }
        r[2].ud[0] = sx(r[5].uw[0] + 0x10);
        word(call, r[5].uw[0] + 0x8) = r[2].uw[0];
    L115624:
        return;
    }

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

    // deci2Putchar(): it calls kputs.
    DC_ROUTINE(0x115ae0, "deci2Putchar", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115b20: goto L115b20;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = 0x250000;
        dword(call, call.sp()) = r[16].ud[0];
        r[5].ud[0] = sx(word(call, 0x2509f0));
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[2].ud[0] = sd(r[5].ud[0]) < 126 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            dword(call, call.sp() + 0x20) = r[18].ud[0];
            if (c)
                goto L115b28;
        }
        r[18].ud[0] = 0x2a0000;
        word(call, 0x2509f0) = 0;
        r[2].ud[0] = 0x2a57c0;
        r[4].ud[0] = r[2].ud[0] + 0;
        byte(call, 0x2a583f) = static_cast<uint8_t>(0);
        if (call.callGuest(8, 0x115560, 0x115b20)) // kputs
            return;
    L115b20:
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x9f0));
        goto L115b2c;
    L115b28:
        r[18].ud[0] = 0x2a0000;
    L115b2c:
        r[2].ud[0] = 0xa;
        {
            const bool c = r[16].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(r[18].uw[0] + 0x57c0);
            if (c)
                goto L115b68;
        }
        r[4].ud[0] = sx(r[18].uw[0] + 0x57c0);
        word(call, r[17].uw[0] + 0x9f0) = 0;
        r[2].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[16].uw[0]);
        r[3].ud[0] = r[2].ud[0] + 0;
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        byte(call, r[3].uw[0] + 0x1) = static_cast<uint8_t>(0);
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.tailCall(0x115560); // kputs, a tail call (it returns to the caller)
        return;
    L115b68:
        r[3].ud[0] = sx(r[5].uw[0] + 0x1);
        word(call, r[17].uw[0] + 0x9f0) = r[3].uw[0];
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        byte(call, r[2].uw[0]) = static_cast<uint8_t>(r[16].uw[0]);
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x115ae0, 0x115b20);

    // serialPutchar(): it calls kputchar.
    DC_ROUTINE(0x115b90, "serialPutchar", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115ba8: goto L115ba8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0xa;
        {
            const bool c = r[4].ud[0] != r[2].ud[0];
            dword(call, call.sp()) = r[31].ud[0];
            if (c)
                goto L115bb8;
        }
        r[4].ud[0] = 0xd;
        if (call.callGuest(8, 0x115aa8, 0x115ba8)) // kputchar
            return;
    L115ba8:
        r[31].ud[0] = dword(call, call.sp());
        r[4].ud[0] = 0xa;
        r[29].ud[0] = sx(call.sp() + 0x10);
        call.tailCall(0x115aa8); // kputchar, a tail call (it returns to the caller)
        return;
    L115bb8:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        call.tailCall(0x115aa8); // kputchar, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x115b90, 0x115ba8);

    // ftoi(): a leaf (no calls).
    DC_ROUTINE(0x115bc8, "ftoi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = r[5].ud[0] << 1;
        r[6].ud[0] = r[2].ud[0] >> 53;
        r[6].ud[0] = r[6].ud[0] + 0xfffffffffffffbcdull;
        r[2].ud[0] = sd(r[6].ud[0]) < -53 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sd(r[6].ud[0]) < 13 ? 1 : 0;
            if (c)
                goto L115bec;
        }
        r[2].ud[0] = 0 + 0;
        return;
    L115bec:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[5].ud[0] << 12;
            if (c)
                goto L115bfc;
        }
        r[2].ud[0] = 0x270f;
        return;
    L115bfc:
        r[3].ud[0] = 0x8000;
        r[3].ud[0] = r[3].ud[0] << 37;
        r[5].ud[0] = r[2].ud[0] >> 12;
        {
            const bool c = sd(r[6].ud[0]) >= 0;
            r[5].ud[0] = r[5].ud[0] | r[3].ud[0];
            if (c)
                goto L115c40;
        }
        r[6].ud[0] = 0 - r[6].ud[0];
        r[2].ud[0] = 3;
        r[3].ud[0] = r[6].ud[0] + 0xfffffffffffffffeull;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[5].ud[0] = r[5].ud[0] >> (r[3].uw[0] & 63);
        r[4].ud[0] = r[5].ud[0] & 0x3;
        if (r[4].ud[0] != r[2].ud[0])
        {
            r[5].ud[0] = r[5].ud[0] >> 2;
            goto L115c4c;
        }
        r[2].ud[0] = r[5].ud[0] >> 2;
        r[5].ud[0] = r[2].ud[0] + 0x1;
        goto L115c4c;
    L115c40:
        r[2].ud[0] = r[6].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[5].ud[0] = r[5].ud[0] << (r[2].uw[0] & 63);
    L115c4c:
        r[2].ud[0] = r[5].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        return;
    }

    // itof(): it calls __floatdidf, dpadd.
    DC_ROUTINE(0x115c58, "itof", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115c98: goto L115c98;
        case 0x115cf4: goto L115cf4;
        case 0x115d08: goto L115d08;
        case 0x115d14: goto L115d14;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = 0 + 0;
        dword(call, call.sp()) = r[31].ud[0];
        {
            const bool c = r[4].ud[0] != 0;
            r[6].ud[0] = 0 + 0;
            if (c)
                goto L115c74;
        }
        r[2].ud[0] = 0 + 0;
        goto L115d14;
    L115c74:
        {
            const bool c = sd(r[4].ud[0]) >= 0;
            r[3].ud[0] = r[4].ud[0] + 0;
            if (c)
                goto L115c88;
        }
        r[3].ud[0] = 0 - r[4].ud[0];
        r[6].ud[0] = 0x8000;
        r[6].ud[0] = r[6].ud[0] << 48;
    L115c88:
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 53 ? 1 : 0;
            goto L115cb8;
        }
    L115c98:
        r[5].ud[0] = r[5].ud[0] + 0x1;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 1);
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x115c98))
                return;
            goto L115c98;
        }
        r[2].ud[0] = sd(r[5].ud[0]) < 53 ? 1 : 0;
    L115cb8:
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = r[5].ud[0] + 0x3ff;
            if (c)
                goto L115cd8;
        }
        r[2].ud[0] = 0x40;
        r[2].ud[0] = r[2].ud[0] - r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[4].ud[0] << (r[2].uw[0] & 63);
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 12);
    L115cd8:
        r[2].ud[0] = r[3].ud[0] << 52;
        r[2].ud[0] = r[6].ud[0] | r[2].ud[0];
        r[4].ud[0] = r[2].ud[0] | r[4].ud[0];
        {
            const bool c = sd(r[4].ud[0]) < 0;
            r[2].ud[0] = r[4].ud[0] >> 1;
            if (c)
                goto L115cfc;
        }
        if (call.callGuest(8, 0x10e738, 0x115cf4)) // __floatdidf
            return;
    L115cf4:
        r[31].ud[0] = dword(call, call.sp());
        goto L115d18;
    L115cfc:
        r[4].ud[0] = r[4].ud[0] & 0x1;
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        if (call.callGuest(8, 0x10e738, 0x115d08)) // __floatdidf
            return;
    L115d08:
        r[4].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[4].ud[0] + 0;
        if (call.callGuest(8, 0x10fdb8, 0x115d14)) // dpadd
            return;
    L115d14:
        r[31].ud[0] = dword(call, call.sp());
    L115d18:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x115c58, 0x115c98, 0x115cf4, 0x115d08, 0x115d14);

    // printfloat(): it calls dpcmp, dpsub, dpmul, dpdiv, __fixunsdfdi, ftoi, kprintf.
    DC_ROUTINE(0x115d20, "printfloat", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115d48: goto L115d48;
        case 0x115d58: goto L115d58;
        case 0x115d6c: goto L115d6c;
        case 0x115d7c: goto L115d7c;
        case 0x115da0: goto L115da0;
        case 0x115db4: goto L115db4;
        case 0x115d90: goto L115d90;
        case 0x115dd4: goto L115dd4;
        case 0x115df8: goto L115df8;
        case 0x115e0c: goto L115e0c;
        case 0x115de8: goto L115de8;
        case 0x115e24: goto L115e24;
        case 0x115e2c: goto L115e2c;
        case 0x115e34: goto L115e34;
        case 0x115e40: goto L115e40;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[18].ud[0] = 0 + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[17].ud[0] = 0 + 0;
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x115d48)) // dpcmp
            return;
    L115d48:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[5].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L115d6c;
        }
        r[4].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x10fe10, 0x115d58)) // dpsub
            return;
    L115d58:
        r[3].ud[0] = 0x250000;
        r[16].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = sx(word(call, 0x2509f4));
        r[4].ud[0] = 0x2d;
        if (call.callGuest(8, r[2].uw[0], 0x115d6c))
            return;
    L115d6c:
        r[1].ud[0] = 0x290000;
        r[5].ud[0] = dword(call, 0x297f28);
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x115d7c)) // dpcmp
            return;
    L115d7c:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[18].ud[0] = 0x290000;
            if (c)
                goto L115dc4;
        }
        goto L115da4;
    L115d90:
        r[5].ud[0] = 0x8048;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[17].ud[0] = sx(r[17].uw[0] - 0x1);
        if (call.callGuest(8, 0x10fe78, 0x115da0)) // dpmul
            return;
    L115da0:
        r[16].ud[0] = r[2].ud[0] + 0;
    L115da4:
        r[1].ud[0] = 0x290000;
        r[5].ud[0] = dword(call, 0x297f30);
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x115db4)) // dpcmp
            return;
    L115db4:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x115d90))
                    return;
                goto L115d90;
            }
        }
        goto L115e14;
    L115dc4:
        r[5].ud[0] = 0xffc0;
        r[5].ud[0] = r[5].ud[0] << 46;
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x115dd4)) // dpcmp
            return;
    L115dd4:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[18].ud[0] = 0x290000;
            if (c)
                goto L115e14;
        }
        goto L115dfc;
    L115de8:
        r[5].ud[0] = 0x8048;
        r[5].ud[0] = r[5].ud[0] << 47;
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        if (call.callGuest(8, 0x110120, 0x115df8)) // dpdiv
            return;
    L115df8:
        r[16].ud[0] = r[2].ud[0] + 0;
    L115dfc:
        r[5].ud[0] = 0xffc0;
        r[5].ud[0] = r[5].ud[0] << 46;
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1103a0, 0x115e0c)) // dpcmp
            return;
    L115e0c:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x115de8))
                    return;
                goto L115de8;
            }
        }
    L115e14:
        r[1].ud[0] = 0x290000;
        r[5].ud[0] = dword(call, 0x297f38);
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x10fe78, 0x115e24)) // dpmul
            return;
    L115e24:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x10e550, 0x115e2c)) // __fixunsdfdi
            return;
    L115e2c:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x115bc8, 0x115e34)) // ftoi
            return;
    L115e34:
        r[4].ud[0] = sx(r[18].uw[0] + 0x7f10);
        r[5].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x116450, 0x115e40)) // kprintf
            return;
    L115e40:
        {
            const bool c = sd(r[17].ud[0]) < 0;
            r[5].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L115e68;
        }
        r[4].ud[0] = 0x290000;
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[4].ud[0] = 0x297f18;
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.tailCall(0x116450); // kprintf, a tail call (it returns to the caller)
        return;
    L115e68:
        r[4].ud[0] = 0x290000;
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[4].ud[0] = 0x297f20;
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.tailCall(0x116450); // kprintf, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x115d20, 0x115d48, 0x115d58, 0x115d6c, 0x115d7c, 0x115da0, 0x115db4, 0x115d90, 0x115dd4, 0x115df8,
               0x115e0c, 0x115de8, 0x115e24, 0x115e2c, 0x115e34, 0x115e40);

    // kprintf(): it calls _printf.
    DC_ROUTINE(0x116450, "kprintf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x11647c: goto L11647c;
        default: break;
        }
        call.open(0x90, saves);
        dword(call, call.sp() + 0x58) = r[5].ud[0];
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = sx(call.sp() + 0x58);
        dword(call, call.sp() + 0x60) = r[6].ud[0];
        dword(call, call.sp() + 0x68) = r[7].ud[0];
        dword(call, call.sp() + 0x70) = r[8].ud[0];
        dword(call, call.sp() + 0x78) = r[9].ud[0];
        dword(call, call.sp() + 0x80) = r[10].ud[0];
        dword(call, call.sp() + 0x88) = r[11].ud[0];
        if (call.callGuest(8, 0x115e88, 0x11647c)) // _printf
            return;
    L11647c:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x116488);
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x116450, 0x11647c);

    // _set_sreg(): a leaf (no calls).
    DC_ROUTINE(0x1164e8, "_set_sreg", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        r[6].ud[0] = sx(word(call, r[5].uw[0] + 0x1c));
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        return;
    }

    // _change_addr(): a leaf (no calls).
    DC_ROUTINE(0x116508, "_change_addr", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        word(call, r[5].uw[0] + 0x8) = r[2].uw[0];
        return;
    }

    // isceSifSendCmd(): it calls _sceSifSendCmd.
    DC_ROUTINE(0x116a38, "isceSifSendCmd", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x116a68: goto L116a68;
        default: break;
        }
        r[2].ud[0] = r[6].ud[0] + 0;
        r[3].ud[0] = r[7].ud[0] + 0;
        r[11].ud[0] = r[8].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[10].ud[0] = r[9].ud[0] + 0;
        r[6].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[31].ud[0];
        r[7].ud[0] = r[2].ud[0] + 0;
        r[8].ud[0] = r[3].ud[0] + 0;
        r[9].ud[0] = r[11].ud[0] + 0;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1168c0, 0x116a68)) // _sceSifSendCmd
            return;
    L116a68:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x116a38, 0x116a68);

    // _request_end(): it calls iSignalSema, _sceRpcFreePacket.
    DC_ROUTINE(0x116f68, "_request_end", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x116fc8: goto L116fc8;
        case 0x116ffc: goto L116ffc;
        case 0x117004: goto L117004;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0xffffffff80000000ull;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[2].ud[0] = r[2].ud[0] | 0xa;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x20));
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] < r[3].ud[0] ? 1 : 0;
            if (c)
                goto L116fb0;
        }
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
            goto L116fe8;
        }
        r[2].ud[0] = 0xffffffff80000000ull;
        r[2].ud[0] = r[2].ud[0] | 0x9;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x24));
            goto L116fd0;
        }
        r[16].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        goto L116fe8;
    L116fb0:
        r[16].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x1c));
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
            goto L116fec;
        }
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
        if (call.callGuest(8, r[2].uw[0], 0x116fc8))
            return;
    L116fc8:
        r[16].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        goto L116fe8;
    L116fd0:
        r[16].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        word(call, r[16].uw[0] + 0x24) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x28));
        word(call, r[16].uw[0] + 0x14) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x2c));
        word(call, r[16].uw[0] + 0x18) = r[2].uw[0];
    L116fe8:
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
    L116fec:
        if (sd(r[4].ud[0]) < 0)
            goto L116ffc;
        if (call.callGuest(8, 0x114350, 0x116ffc)) // iSignalSema
            return;
    L116ffc:
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, 0x116ed8, 0x117004)) // _sceRpcFreePacket
            return;
    L117004:
        word(call, r[16].uw[0]) = 0;
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x116f68, 0x116fc8, 0x116ffc, 0x117004);

    // _request_rdata(): it calls _sceRpcGetFPacket.
    DC_ROUTINE(0x117020, "_request_rdata", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x117038: goto L117038;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[4].ud[0] = r[5].ud[0] + 0;
        if (call.callGuest(8, 0x116ef8, 0x117038)) // _sceRpcGetFPacket
            return;
    L117038:
        r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
        r[3].ud[0] = 0xffffffff80000000ull;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x1c));
        r[3].ud[0] = r[3].ud[0] | 0xc;
        word(call, r[2].uw[0] + 0x14) = r[5].uw[0];
        r[6].ud[0] = 0x40;
        word(call, r[2].uw[0] + 0x1c) = r[4].uw[0];
        r[5].ud[0] = r[2].ud[0] + 0;
        word(call, r[2].uw[0] + 0x20) = r[3].uw[0];
        r[4].ud[0] = 0xffffffff80000000ull;
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        r[4].ud[0] = r[4].ud[0] | 0x8;
        r[9].ud[0] = sx(word(call, r[16].uw[0] + 0x28));
        r[7].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
        r[8].ud[0] = sx(word(call, r[16].uw[0] + 0x24));
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x20);
        call.tailCall(0x116a38); // isceSifSendCmd, a tail call (it returns to the caller)
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x117080);
    }
    DC_RESUMES(0x117020, 0x117038);

    // _search_svdata(): a leaf (no calls).
    DC_ROUTINE(0x1171d8, "_search_svdata", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1171f8: goto L1171f8;
        case 0x1171e8: goto L1171e8;
        default: break;
        }
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x28));
        if (r[5].ud[0] == 0)
            goto L11721c;
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
    L1171e8:
        if (r[3].ud[0] == 0)
        {
            r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
            goto L117214;
        }
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
    L1171f8:
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x38));
            goto L117208;
        }
        r[2].ud[0] = r[3].ud[0] + 0;
        return;
    L117208:
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[3].uw[0]));
            if (call.checkpoint(32, 0x1171f8))
                return;
            goto L1171f8;
        }
        r[5].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
    L117214:
        if (r[5].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
            if (call.checkpoint(32, 0x1171e8))
                return;
            goto L1171e8;
        }
    L11721c:
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x1171d8, 0x1171f8, 0x1171e8);

    // _request_bind(): it calls _sceRpcGetFPacket, _search_svdata.
    DC_ROUTINE(0x117228, "_request_bind", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x11724c: goto L11724c;
        case 0x117278: goto L117278;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x116ef8, 0x11724c)) // _sceRpcGetFPacket
            return;
    L11724c:
        r[18].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x1c));
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
        r[2].ud[0] = 0xffffffff80000000ull;
        r[2].ud[0] = r[2].ud[0] | 0x9;
        word(call, r[18].uw[0] + 0x1c) = r[4].uw[0];
        word(call, r[18].uw[0] + 0x14) = r[3].uw[0];
        r[5].ud[0] = r[17].ud[0] + 0;
        word(call, r[18].uw[0] + 0x20) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
        if (call.callGuest(8, 0x1171d8, 0x117278)) // _search_svdata
            return;
    L117278:
        r[3].ud[0] = r[2].ud[0] + 0;
        if (r[3].ud[0] != 0)
        {
            word(call, r[18].uw[0] + 0x24) = r[3].uw[0];
            goto L117294;
        }
        word(call, r[18].uw[0] + 0x24) = 0;
        word(call, r[18].uw[0] + 0x28) = 0;
        word(call, r[18].uw[0] + 0x2c) = 0;
        goto L1172a4;
    L117294:
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        word(call, r[18].uw[0] + 0x28) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x14));
        word(call, r[18].uw[0] + 0x2c) = r[3].uw[0];
    L1172a4:
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = 0xffffffff80000000ull;
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[4].ud[0] = r[4].ud[0] | 0x8;
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[6].ud[0] = 0x40;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[7].ud[0] = 0 + 0;
        r[16].ud[0] = dword(call, call.sp());
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0 + 0;
        r[29].ud[0] = sx(call.sp() + 0x40);
        call.tailCall(0x116a38); // isceSifSendCmd, a tail call (it returns to the caller)
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1172d8);
    }
    DC_RESUMES(0x117228, 0x11724c, 0x117278);

    // _request_call(): a leaf (no calls).
    DC_ROUTINE(0x117418, "_request_call", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x34));
        r[6].ud[0] = sx(word(call, r[5].uw[0] + 0x40));
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
            goto L117434;
        }
        word(call, r[6].uw[0] + 0xc) = r[5].uw[0];
        goto L117438;
    L117434:
        word(call, r[2].uw[0] + 0x3c) = r[5].uw[0];
    L117438:
        word(call, r[6].uw[0] + 0x10) = r[5].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1c));
        word(call, r[5].uw[0] + 0x20) = r[2].uw[0];
        word(call, r[5].uw[0] + 0x1c) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x20));
        word(call, r[5].uw[0] + 0x24) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x24));
        word(call, r[5].uw[0] + 0xc) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x28));
        word(call, r[5].uw[0] + 0x28) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x2c));
        word(call, r[5].uw[0] + 0x2c) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x30));
        word(call, r[5].uw[0] + 0x30) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        word(call, r[5].uw[0] + 0x34) = r[3].uw[0];
        r[4].ud[0] = sx(word(call, r[6].uw[0]));
        if (sd(r[4].ud[0]) < 0)
            goto L11749c;
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        if (r[2].ud[0] != 0)
            goto L11749c;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x115250); return;
    L11749c:
        return;
    }

    // new_iob(): a leaf (no calls).
    DC_ROUTINE(0x117b70, "new_iob", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x117b78: goto L117b78;
        case 0x117bb0: goto L117bb0;
        default: break;
        }
        r[4].ud[0] = 0x2b0000;
    L117b78:
        call.ctx->pc = 0x117b78; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x117b80, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[3].ud[0] = 0x10000;
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x117b78))
                return;
            goto L117b78;
        }
        r[3].ud[0] = sx(r[4].uw[0] - 0x7ff0);
        r[4].ud[0] = sx(r[3].uw[0] + 0x100);
        r[2].ud[0] = r[3].ud[0] < r[4].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = 0x10000000;
            if (c)
                goto L117bd4;
        }
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
    L117bb0:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x10);
            goto L117bc8;
        }
        word(call, r[3].uw[0] + 0x4) = r[5].uw[0];
        call.ctx->pc = 0x117bbc; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = r[3].ud[0] + 0;
        return;
    L117bc8:
        r[2].ud[0] = r[3].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            if (call.checkpoint(32, 0x117bb0))
                return;
            goto L117bb0;
        }
    L117bd4:
        call.ctx->pc = 0x117bd4; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x117b70, 0x117b78, 0x117bb0);

    // get_iob(): a leaf (no calls).
    DC_ROUTINE(0x117be0, "get_iob", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = r[4].ud[0] < 0x10 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x2b0000;
            if (c)
                goto L117bf4;
        }
        r[2].ud[0] = 0 + 0;
        return;
    L117bf4:
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - 0x7ff0);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        return;
    }

    // _fs_version(): it calls memcmp.
    DC_ROUTINE(0x117d78, "_fs_version", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x117da8: goto L117da8;
        case 0x117dc0: goto L117dc0;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0x2b0000;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[5].ud[0] = 0x250000;
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = 0x2a8138;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[5].ud[0] = 0x2509dc;
        r[16].ud[0] = 0 + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x117da8)) // memcmp
            return;
    L117da8:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L117dc4;
        }
        r[4].ud[0] = r[17].ud[0] + 0;
        r[5].ud[0] = sx(word(call, 0x250a10));
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x117dc0)) // memcmp
            return;
    L117dc0:
        r[16].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
    L117dc4:
        r[2].ud[0] = r[16].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x117d78, 0x117da8, 0x117dc0);

    // fs_read_intr(): a leaf (no calls).
    DC_ROUTINE(0x118220, "fs_read_intr", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x118250: goto L118250;
        case 0x118290: goto L118290;
        default: break;
        }
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = 0x20000000;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            goto L118274;
        }
        r[8].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L118270;
        }
        r[7].ud[0] = sx(r[6].uw[0] + 0x10);
        r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
    L118250:
        r[4].ud[0] = sx(r[8].uw[0] + r[5].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x118250))
                    return;
                goto L118250;
            }
        }
    L118270:
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
    L118274:
        if (sd(r[2].ud[0]) <= 0)
            goto L1182b0;
        r[8].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L1182b0;
        }
        r[7].ud[0] = sx(r[6].uw[0] + 0x50);
        r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
    L118290:
        r[4].ud[0] = sx(r[8].uw[0] + r[5].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x118290))
                    return;
                goto L118290;
            }
        }
    L1182b0:
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1182b8);
    }
    DC_RESUMES(0x118220, 0x118250, 0x118290);

    // _lf_bind(): it calls sceSifBindRpc, sceSifCallRpc.
    DC_ROUTINE(0x118ae8, "_lf_bind", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x118b24: goto L118b24;
        case 0x118b68: goto L118b68;
        case 0x118ba8: goto L118ba8;
        case 0x118b10: goto L118b10;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[18].ud[0] = 0x250000;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[2].ud[0] = sx(word(call, 0x250a20));
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            dword(call, call.sp() + 0x10) = r[16].ud[0];
            if (c)
                goto L118bcc;
        }
        r[17].ud[0] = 0x2b0000;
        r[16].ud[0] = 0x2a8580;
    L118b10:
        r[5].ud[0] = 0xffffffff80000000ull;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[5].ud[0] | 0x6;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1172d8, 0x118b24)) // sceSifBindRpc
            return;
    L118b24:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x24));
            goto L118b34;
        }
        r[2].ud[0] = sx(0xffffffff);
        goto L118bd0;
    L118b34:
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L118b9c;
        }
        r[17].ud[0] = 0x2b0000;
        word(call, r[18].uw[0] + 0xa20) = 0;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 0xff;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0x2a8380;
        r[10].ud[0] = 4;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x118b68)) // sceSifCallRpc
            return;
    L118b68:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[3].ud[0] = 0x2b0000;
            if (c)
                goto L118b7c;
        }
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L118bd0;
    L118b7c:
        r[7].ud[0] = sx(r[17].uw[0] - 0x7c80);
        r[6].ud[0] = sx(r[3].uw[0] - 0x7a58);
        r[4].ud[0] = bozo::lwl(call.ram, call.ctx, call.rt, (r[7].uw[0] + 0x3), r[4].ud[0]);
        r[4].ud[0] = bozo::lwr(call.ram, call.ctx, call.rt, r[7].uw[0], r[4].ud[0]);
        bozo::swl(call.ram, call.ctx, call.rt, (r[6].uw[0] + 0x3), r[4].ud[0]);
        bozo::swr(call.ram, call.ctx, call.rt, r[6].uw[0], r[4].ud[0]);
        r[2].ud[0] = 0 + 0;
        goto L118bd0;
    L118b9c:
        r[2].ud[0] = 0x100000;
        r[3].ud[0] = sx(0xffffffff);
    L118ba8:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x118ba8))
                return;
            goto L118ba8;
        }
        r[16].ud[0] = sx(r[17].uw[0] - 0x7a80);
        if (call.checkpoint(32, 0x118b10))
            return;
        goto L118b10;
    L118bcc:
        r[2].ud[0] = 0 + 0;
    L118bd0:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x118ae8, 0x118b24, 0x118b68, 0x118ba8, 0x118b10);

    // _lf_version(): it calls memcmp.
    DC_ROUTINE(0x118be8, "_lf_version", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x118c18: goto L118c18;
        case 0x118c30: goto L118c30;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0x2b0000;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[5].ud[0] = 0x250000;
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = 0x2a85a8;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[5].ud[0] = 0x2509dc;
        r[16].ud[0] = 0 + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x118c18)) // memcmp
            return;
    L118c18:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L118c34;
        }
        r[4].ud[0] = r[17].ud[0] + 0;
        r[5].ud[0] = sx(word(call, 0x250a24));
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103318, 0x118c30)) // memcmp
            return;
    L118c30:
        r[16].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
    L118c34:
        r[2].ud[0] = r[16].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x118be8, 0x118c18, 0x118c30);

    // _lmcGetClientPtr(): a leaf (no calls).
    DC_ROUTINE(0x11e0d8, "_lmcGetClientPtr", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2b0000;
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = 0x2a9c00;
        r[3].ud[0] = 0x250a38;
        word(call, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x2b0000;
        word(call, r[5].uw[0]) = r[3].uw[0];
        r[2].ud[0] = 0x2a8640;
        return;
    }

    // sceMSIn_Init(): a leaf (no calls).
    DC_ROUTINE(0x11f168, "sceMSIn_Init", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x11f1a8: goto L11f1a8;
        default: break;
        }
        if (r[4].ud[0] == 0)
            goto L11f1e0;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            if (c)
                goto L11f1e0;
        }
        if (r[4].ud[0] == 0)
            goto L11f1e0;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
            if (c)
                goto L11f1e0;
        }
        if (r[2].ud[0] == 0)
            goto L11f1e0;
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L11f1d0;
        }
        r[4].ud[0] = sx(r[2].uw[0] + 0x4);
    L11f1a8:
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[2].ud[0] == 0)
            goto L11f1d8;
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = r[2].ud[0] < 0x8 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            if (c)
                goto L11f1d8;
        }
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x8);
            if (c)
            {
                if (call.checkpoint(32, 0x11f1a8))
                    return;
                goto L11f1a8;
            }
        }
    L11f1d0:
        r[2].ud[0] = 0 + 0;
        return;
    L11f1d8:
        r[2].ud[0] = sx(0xffffffff);
        return;
    L11f1e0:
        r[2].ud[0] = sx(0xffffffff);
        return;
    }
    DC_RESUMES(0x11f168, 0x11f1a8);

    // sceMSIn_ATick(): a leaf (no calls).
    DC_ROUTINE(0x11f1e8, "sceMSIn_ATick", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0 + 0;
        return;
    }

    // sceMSIn_Load(): a leaf (no calls).
    DC_ROUTINE(0x11f1f0, "sceMSIn_Load", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0 + 0;
        return;
    }

    // put_message(): a leaf (no calls).
    DC_ROUTINE(0x11f1f8, "put_message", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x11f200: goto L11f200;
        case 0x11f268: goto L11f268;
        default: break;
        }
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            goto L11f208;
        }
    L11f200:
        r[2].ud[0] = sx(0xffffffff);
        return;
    L11f208:
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = r[5].ud[0] < r[2].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = sx(r[3].uw[0] + 0x8);
            if (c)
            {
                if (call.checkpoint(32, 0x11f200))
                    return;
                goto L11f200;
            }
        }
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = sx(r[5].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[5].uw[0]));
        r[8].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[8].uw[0] + 0x8);
        r[2].ud[0] = r[2].ud[0] < r[3].ud[0] ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(r[4].uw[0] + 0x8);
            if (c)
            {
                if (call.checkpoint(32, 0x11f200))
                    return;
                goto L11f200;
            }
        }
        r[2].ud[0] = 0xffffffffffff0000ull;
        word(call, r[5].uw[0] + 0x4) = r[8].uw[0];
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        {
            const bool c = r[7].ud[0] == r[2].ud[0];
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            if (c)
                goto L11f284;
        }
        r[4].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = r[4].ud[0] | 0xffff;
    L11f268:
        r[2].ud[0] = byte(call, r[6].uw[0]);
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        if (r[7].ud[0] != r[4].ud[0])
        {
            if (call.checkpoint(32, 0x11f268))
                return;
            goto L11f268;
        }
    L11f284:
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x11f1f8, 0x11f200, 0x11f268);

    // sceMSIn_PutMsg(): it calls put_message.
    DC_ROUTINE(0x11f290, "sceMSIn_PutMsg", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x11f334: goto L11f334;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = r[6].ud[0] & 0xf0;
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[2].ud[0] = 0xb0;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            word(call, call.sp()) = r[6].uw[0];
            if (c)
                goto L11f328;
        }
        r[2].ud[0] = r[3].ud[0] < 0xb1 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x90;
            if (c)
                goto L11f2e8;
        }
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = r[3].ud[0] < 0x91 ? 1 : 0;
            if (c)
                goto L11f328;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x80;
            if (c)
                goto L11f2d4;
        }
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L11f320;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto L11f338;
    L11f2d4:
        r[2].ud[0] = 0xa0;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L11f328;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto L11f338;
    L11f2e8:
        r[2].ud[0] = 0xd0;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = r[3].ud[0] < 0xd1 ? 1 : 0;
            if (c)
                goto L11f320;
        }
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0xc0;
            if (c)
                goto L11f30c;
        }
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L11f320;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto L11f338;
    L11f30c:
        r[2].ud[0] = 0xe0;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L11f328;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x10);
        goto L11f338;
    L11f320:
        r[7].ud[0] = 2;
        goto L11f32c;
    L11f328:
        r[7].ud[0] = 3;
    L11f32c:
        r[6].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x11f1f8, 0x11f334)) // put_message
            return;
    L11f334:
        r[31].ud[0] = dword(call, call.sp() + 0x10);
    L11f338:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x11f290, 0x11f334);

    // sceMSIn_PutExcMsg(): it calls put_message.
    DC_ROUTINE(0x11f340, "sceMSIn_PutExcMsg", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x11f370: goto L11f370;
        case 0x11f368: goto L11f368;
        case 0x11f390: goto L11f390;
        default: break;
        }
        call.open(0x10, saves);
        r[8].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp()) = r[31].ud[0];
        r[9].ud[0] = r[7].ud[0] + 0;
        r[2].ud[0] = 0xf0;
        r[3].ud[0] = byte(call, r[8].uw[0]);
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            if (c)
                goto L11f378;
        }
        r[2].ud[0] = sx(0xffffffff);
        goto L11f3ac;
    L11f368:
        if (call.callGuest(8, 0x11f1f8, 0x11f370)) // put_message
            return;
    L11f370:
        r[31].ud[0] = dword(call, call.sp());
        goto L11f3b0;
    L11f378:
        r[2].ud[0] = r[9].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[7].ud[0] = 2;
            if (c)
                goto L11f3a8;
        }
        r[3].ud[0] = 0xf7;
        r[2].ud[0] = byte(call, r[8].uw[0]);
    L11f390:
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x11f368))
                    return;
                goto L11f368;
            }
        }
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        r[2].ud[0] = r[9].ud[0] < r[7].ud[0] ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = byte(call, r[8].uw[0]);
            if (call.checkpoint(32, 0x11f390))
                return;
            goto L11f390;
        }
    L11f3a8:
        r[2].ud[0] = sx(0xffffffff);
    L11f3ac:
        r[31].ud[0] = dword(call, call.sp());
    L11f3b0:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x11f340, 0x11f370, 0x11f368, 0x11f390);

    // sceMSIn_PutHsMsg(): it calls put_message.
    DC_ROUTINE(0x11f3b8, "sceMSIn_PutHsMsg", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x11f3f4: goto L11f3f4;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = byte(call, r[6].uw[0]);
        r[2].ud[0] = 0xf9;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            dword(call, call.sp()) = r[31].ud[0];
            if (c)
                goto L11f3e0;
        }
        r[2].ud[0] = 0xfd;
        {
            const bool c = r[3].ud[0] == r[2].ud[0];
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L11f3e8;
        }
        r[31].ud[0] = dword(call, call.sp());
        goto L11f3f8;
    L11f3e0:
        r[7].ud[0] = 5;
        goto L11f3ec;
    L11f3e8:
        r[7].ud[0] = 7;
    L11f3ec:
        if (call.callGuest(8, 0x11f1f8, 0x11f3f4)) // put_message
            return;
    L11f3f4:
        r[31].ud[0] = dword(call, call.sp());
    L11f3f8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x11f3b8, 0x11f3f4);

    // _send_to_iop(): it calls sceSifDmaStat, printf, SyncDCache, sceSifSetDma.
    DC_ROUTINE(0x11f400, "_send_to_iop", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x11f458: goto L11f458;
        case 0x11f474: goto L11f474;
        case 0x11f4a8: goto L11f4a8;
        case 0x11f4c8: goto L11f4c8;
        case 0x11f4ec: goto L11f4ec;
        default: break;
        }
        call.open(0x170, saves);
        r[3].ud[0] = 0x1c;
        dword(call, call.sp() + 0x140) = r[20].ud[0];
        r[2].ud[0] = 0x70;
        dword(call, call.sp() + 0x130) = r[19].ud[0];
        r[20].ud[0] = r[4].ud[0] + 0;
        r[19].ud[0] = r[5].ud[0] + 0;
        r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[20].uw[0], r[2].uw[0]);
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
        dword(call, call.sp() + 0x150) = r[21].ud[0];
        dword(call, call.sp() + 0x120) = r[18].ud[0];
        r[21].ud[0] = 0x2b0000;
        dword(call, call.sp() + 0x100) = r[16].ud[0];
        r[18].ud[0] = 0x2a9c90;
        dword(call, call.sp() + 0x160) = r[31].ud[0];
        dword(call, call.sp() + 0x110) = r[17].ud[0];
        r[16].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
        r[2].ud[0] = r[5].ud[0] + 0;
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        if (call.callGuest(8, 0x1146c0, 0x11f458)) // sceSifDmaStat
            return;
    L11f458:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L11f47c;
        }
        r[3].ud[0] = sx(word(call, 0x250a54));
        {
            const bool c = r[3].ud[0] == 0;
            r[4].ud[0] = 0x2a0000;
            if (c)
                goto L11f50c;
        }
        r[4].ud[0] = 0x298b30;
        if (call.callGuest(8, 0x104698, 0x11f474)) // printf
            return;
    L11f474:
        r[31].ud[0] = dword(call, call.sp() + 0x160);
        goto L11f510;
    L11f47c:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        r[2].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
        r[16].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        r[4].ud[0] = r[17].ud[0] + 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[5].ud[0] = sx(r[17].uw[0] + 0x10);
        r[2].ud[0] = r[3].ud[0] & 0x1;
        word(call, r[17].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        if (call.callGuest(8, 0x114bd8, 0x11f4a8)) // SyncDCache
            return;
    L11f4a8:
        r[2].ud[0] = 0x10;
        word(call, call.sp() + 0x4) = r[16].uw[0];
        word(call, call.sp()) = r[17].uw[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x8) = r[2].uw[0];
        r[5].ud[0] = 1;
        word(call, call.sp() + 0xc) = 0;
        if (call.callGuest(8, 0x1146e0, 0x11f4c8)) // sceSifSetDma
            return;
    L11f4c8:
        r[16].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[16].ud[0] != 0;
            r[3].ud[0] = 0x1c;
            if (c)
                goto L11f4f0;
        }
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, 0x250a54));
        {
            const bool c = r[3].ud[0] == 0;
            r[4].ud[0] = 0x2a0000;
            if (c)
                goto L11f4ec;
        }
        r[4].ud[0] = 0x298b30;
        if (call.callGuest(8, 0x104698, 0x11f4ec)) // printf
            return;
    L11f4ec:
        r[3].ud[0] = 0x1c;
    L11f4f0:
        r[4].ud[0] = 0x70;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
        r[4].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[20].uw[0], r[4].uw[0]);
        r[2].ud[0] = sx(r[21].uw[0] - 0x6370);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0] + 0xc) = r[16].uw[0];
    L11f50c:
        r[31].ud[0] = dword(call, call.sp() + 0x160);
    L11f510:
        r[21].ud[0] = dword(call, call.sp() + 0x150);
        r[20].ud[0] = dword(call, call.sp() + 0x140);
        r[19].ud[0] = dword(call, call.sp() + 0x130);
        r[18].ud[0] = dword(call, call.sp() + 0x120);
        r[17].ud[0] = dword(call, call.sp() + 0x110);
        r[16].ud[0] = dword(call, call.sp() + 0x100);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x11f530);
    out:
        call.close(0x170, saves);
    }
    DC_RESUMES(0x11f400, 0x11f458, 0x11f474, 0x11f4a8, 0x11f4c8, 0x11f4ec);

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
        r[17].ud[0] = r[17].ud[0] | r[4].ud[0];
        r[3].ud[0] = 0xffffffff9fff0000ull;
        r[16].ud[0] = r[16].ud[0] | r[17].ud[0];
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        word(call, r[2].uw[0]) = r[16].uw[0];
        r[18].ud[0] = r[18].ud[0] & r[3].ud[0];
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
        goto out;
    out:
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
        r[4].ud[0] = dword(call, 0x298c98);
        r[5].ud[0] = 0 + 0;
        r[12].ud[0] = dword(call, 0x298ca0);
        dword(call, call.sp()) = r[4].ud[0];
        r[18].ud[0] = sx(word(call, call.sp() + 0xc0));
        r[4].ud[0] = r[23].ud[0] + 0;
        dword(call, call.sp() + 0x8) = r[12].ud[0];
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
        r[16].ud[0] = r[16].ud[0] << 32;
        r[17].ud[0] = r[17].ud[0] << 48;
        r[16].ud[0] = r[16].ud[0] | r[17].ud[0];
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
        r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
        r[18].ud[0] = r[18].ud[0] << 32;
        r[18].ud[0] = r[18].ud[0] >> 32;
        r[4].ud[0] = r[23].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[5].ud[0] = 0x52;
        dword(call, call.sp() + 0x10) = r[2].ud[0];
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
        r[21].ud[0] = r[21].ud[0] << 32;
        r[21].ud[0] = r[21].ud[0] | 0x8000;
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
        r[3].ud[0] = r[16].ud[0] << 32;
        r[5].ud[0] = r[16].ud[0] ^ r[30].ud[0];
        r[3].ud[0] = r[3].ud[0] >> 32;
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
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x121058, 0x1210cc, 0x1210d8, 0x1210e4, 0x121104, 0x12111c, 0x121140, 0x121150, 0x121158, 0x121160,
               0x121198, 0x1211a8, 0x1211b8, 0x1211c4, 0x121204, 0x121180);
    DC_REPLACED(0x121058);

    // sceSdRemoteInit(): it calls printf, FlushCache.
    DC_ROUTINE(0x121240, "sceSdRemoteInit", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x12128c: goto L12128c;
        case 0x121290: goto L121290;
        case 0x1212b0: goto L1212b0;
        case 0x121268: goto L121268;
        case 0x1212e0: goto L1212e0;
        default: break;
        }
        call.open(0x40, saves);
        r[4].ud[0] = 0 + 0;
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[16].ud[0] = 0x250000;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = 0x250aa0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        // the port's native site (its call of sceSifInitRpc, dc_native.patches)
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x121264))
            r[17].ud[0] = 0x2a0000;
    L121268:
        r[5].ud[0] = 0xffffffff80000000ull;
        r[4].ud[0] = sx(r[16].uw[0] + 0xaa0);
        r[5].ud[0] = r[5].ud[0] | 0x701;
        // the port's native site (its call of sceSifBindRpc, dc_native.patches)
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x121278))
            r[6].ud[0] = 0 + 0;
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = 0x2710;
            if (c)
                goto L1212ac;
        }
        r[4].ud[0] = sx(r[17].uw[0] - 0x7358);
        if (call.callGuest(8, 0x104698, 0x12128c)) // printf
            return;
    L12128c:
    L121290:
        if (call.checkpoint(32, 0x121290))
            return;
        goto L121290;
    L1212ac:
        r[3].ud[0] = sx(0xffffffff);
    L1212b0:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x1212b0))
                return;
            goto L1212b0;
        }
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x24));
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x121268))
                return;
            goto L121268;
        }
        r[4].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1145a0, 0x1212e0)) // FlushCache
            return;
    L1212e0:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[2].ud[0] = 1;
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x121240, 0x12128c, 0x121290, 0x1212b0, 0x121268, 0x1212e0);

    // sceSdTransToIOP(): a leaf (no calls).
    DC_ROUTINE(0x121300, "sceSdTransToIOP", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x121348: goto L121348;
        default: break;
        }
        call.open(0x30, saves);
        r[3].ud[0] = 0x2b0000;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[2].ud[0] = 0x2a9e80;
        dword(call, call.sp()) = r[16].ud[0];
        word(call, 0x2a9e80) = r[4].uw[0];
        r[16].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = r[2].ud[0] + 0;
        word(call, 0x2a9e84) = r[5].uw[0];
        word(call, 0x2a9e88) = r[6].uw[0];
        r[5].ud[0] = 1;
        // the port's native site (its call of sceSifSetDma, dc_native.patches)
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x121334))
            word(call, 0x2a9e8c) = 0;
        r[17].ud[0] = r[2].ud[0] + 0;
        r[2].ud[0] = 1;
        {
            const bool c = r[16].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(0xffffffff);
            if (c)
                goto L121358;
        }
    L121348:
        // the port's native site (its call of sceSifDmaStat, dc_native.patches)
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x12134c))
            r[4].ud[0] = r[17].ud[0] + 0;
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = sx(0xffffffff);
            if (c)
            {
                if (call.checkpoint(32, 0x121348))
                    return;
                goto L121348;
            }
        }
    L121358:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        if (r[17].ud[0] != 0) r[2].ud[0] = 0;
        r[16].ud[0] = dword(call, call.sp());
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x121300, 0x121348);

    // sceSdCallBack(): a leaf (no calls).
    DC_ROUTINE(0x121370, "sceSdCallBack", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x250000;
        word(call, 0x250a98) = r[4].uw[0];
        return;
    }

    // sceSdRemote(): a leaf (no calls).
    DC_ROUTINE(0x121380, "sceSdRemote", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1213d0: goto L1213d0;
        default: break;
        }
        call.open(0xd0, saves);
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[3].ud[0] = sx(call.sp() + 0xa0);
        r[16].ud[0] = 0x2b0000;
        dword(call, call.sp() + 0x98) = r[5].ud[0];
        r[2].ud[0] = 0x2a9fc0;
        dword(call, call.sp() + 0xa0) = r[6].ud[0];
        dword(call, call.sp() + 0xc0) = r[10].ud[0];
        r[6].ud[0] = 0x2a9fc4;
        dword(call, call.sp() + 0xc8) = r[11].ud[0];
        r[10].ud[0] = 0 + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[11].ud[0] = 0x250000;
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        r[5].ud[0] = 5;
        dword(call, call.sp() + 0xa8) = r[7].ud[0];
        dword(call, call.sp() + 0xb0) = r[8].ud[0];
        dword(call, call.sp() + 0xb8) = r[9].ud[0];
        word(call, 0x2a9fc0) = r[2].uw[0];
        r[8].ud[0] = sx(word(call, r[3].uw[0] - 0x8));
    L1213d0:
        r[3].ud[0] = sx(r[3].uw[0] + 0x8);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        r[2].ud[0] = sx(word(call, r[3].uw[0] - 0x8));
        word(call, r[6].uw[0]) = r[2].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x4);
        if (sd(r[5].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x1213d0))
                return;
            goto L1213d0;
        }
        {
            const bool c = r[4].ud[0] != 0;
            r[9].ud[0] = 0 + 0;
            if (c)
                goto L121400;
        }
        r[2].ud[0] = 0x250000;
        r[9].ud[0] = 1;
        r[10].ud[0] = sx(word(call, 0x250a98));
    L121400:
        r[2].ud[0] = 0x8110;
        {
            const bool c = r[8].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x8120;
            if (c)
                goto L121434;
        }
        r[3].ud[0] = sx(r[16].uw[0] - 0x6040);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
            if (c)
                goto L121428;
        }
        r[2].ud[0] = 0x250000;
        word(call, 0x250ac8) = r[3].uw[0];
        goto L1214bc;
    L121428:
        r[2].ud[0] = 0x250000;
        word(call, 0x250acc) = r[3].uw[0];
        goto L1214bc;
    L121434:
        {
            const bool c = r[8].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x8160;
            if (c)
                goto L121450;
        }
        r[2].ud[0] = sx(r[16].uw[0] - 0x6040);
        r[4].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        word(call, 0x250ad0) = r[3].uw[0];
        goto L1214bc;
    L121450:
        {
            const bool c = r[8].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x8170;
            if (c)
                goto L121498;
        }
        r[3].ud[0] = sx(r[16].uw[0] - 0x6040);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xc));
            if (c)
                goto L121480;
        }
        r[5].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = 0x250000;
        word(call, 0x250ae0) = r[4].uw[0];
        word(call, 0x250ad4) = r[3].uw[0];
        goto L1214bc;
    L121480:
        r[5].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[2].ud[0] = 0x250000;
        word(call, 0x250ae4) = r[4].uw[0];
        word(call, 0x250ad8) = r[3].uw[0];
        goto L1214bc;
    L121498:
        {
            const bool c = r[8].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x8130;
            if (c)
                goto L1214c0;
        }
        r[4].ud[0] = sx(r[16].uw[0] - 0x6040);
        r[6].ud[0] = 0x250000;
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        word(call, 0x250ae8) = r[5].uw[0];
        word(call, 0x250adc) = r[3].uw[0];
    L1214bc:
        r[2].ud[0] = 0x8130;
    L1214c0:
        {
            const bool c = r[8].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x8140;
            if (c)
                goto L1214fc;
        }
        r[2].ud[0] = sx(r[16].uw[0] - 0x6040);
        r[3].ud[0] = sx(word(call, r[16].uw[0] - 0x6040));
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[4].ud[0] = sx(r[11].uw[0] + 0xaa0);
        r[7].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        r[6].ud[0] = r[9].ud[0] + 0;
        r[11].ud[0] = r[10].ud[0] + 0;
        word(call, call.sp()) = r[3].uw[0];
        r[5].ud[0] = r[5].ud[0] | 0x8130;
        r[8].ud[0] = 0x40;
        r[9].ud[0] = 0 + 0;
        r[10].ud[0] = 0 + 0;
        goto L121560;
    L1214fc:
        {
            const bool c = r[8].ud[0] != r[2].ud[0];
            r[2].ud[0] = sx(r[16].uw[0] - 0x6040);
            if (c)
                goto L12153c;
        }
        r[7].ud[0] = sx(r[16].uw[0] - 0x6040);
        r[4].ud[0] = sx(r[11].uw[0] + 0xaa0);
        r[2].ud[0] = sx(word(call, r[7].uw[0] + 0x8));
        r[6].ud[0] = r[9].ud[0] + 0;
        r[5].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
        r[11].ud[0] = r[10].ud[0] + 0;
        r[9].ud[0] = r[2].ud[0] + 0;
        word(call, call.sp()) = r[2].uw[0];
        r[5].ud[0] = r[5].ud[0] | 0x8140;
        r[8].ud[0] = 0x40;
        // the port's native site (its call of sceSifCallRpc, dc_native.patches)
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x121530))
            r[10].ud[0] = sx(0x40);
        r[2].ud[0] = r[17].ud[0] + 0;
        goto L121570;
    L12153c:
        r[4].ud[0] = sx(r[11].uw[0] + 0xaa0);
        r[7].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = r[8].ud[0] + 0;
        r[6].ud[0] = r[9].ud[0] + 0;
        r[11].ud[0] = r[10].ud[0] + 0;
        word(call, call.sp()) = r[2].uw[0];
        r[8].ud[0] = 0x40;
        r[9].ud[0] = r[7].ud[0] + 0;
        r[10].ud[0] = 0x10;
    L121560:
        // the port's native site (its call of sceSifCallRpc, dc_native.patches)
        (void)bozo_native_instruction(call.ram, call.ctx, call.rt, 0x121564);
        r[17].ud[0] = sx(word(call, r[16].uw[0] - 0x6040));
        r[2].ud[0] = r[17].ud[0] + 0;
    L121570:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x121380, 0x1213d0);

    // RFU000_FullReset(): a leaf (no calls).
    DC_ROUTINE(0x113f00, "RFU000_FullReset", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0;
        call.ctx->pc = 0x113f04; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x113f10);
    }

    // RFU003(): a leaf (no calls).
    DC_ROUTINE(0x113f30, "RFU003", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 3;
        call.ctx->pc = 0x113f34; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // Exit(): a leaf (no calls).
    DC_ROUTINE(0x113f40, "Exit", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 4;
        call.ctx->pc = 0x113f44; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU005(): a leaf (no calls).
    DC_ROUTINE(0x113f50, "RFU005", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 5;
        call.ctx->pc = 0x113f54; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // LoadExecPS2(): a leaf (no calls).
    DC_ROUTINE(0x113f60, "LoadExecPS2", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 6;
        call.ctx->pc = 0x113f64; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // ExecPS2(): a leaf (no calls).
    DC_ROUTINE(0x113f70, "ExecPS2", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 7;
        call.ctx->pc = 0x113f74; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU008(): a leaf (no calls).
    DC_ROUTINE(0x113f80, "RFU008", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 8;
        call.ctx->pc = 0x113f84; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU009(): a leaf (no calls).
    DC_ROUTINE(0x113f90, "RFU009", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 9;
        call.ctx->pc = 0x113f94; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // AddSbusIntcHandler(): a leaf (no calls).
    DC_ROUTINE(0x113fa0, "AddSbusIntcHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xa;
        call.ctx->pc = 0x113fa4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RemoveSbusIntcHandler(): a leaf (no calls).
    DC_ROUTINE(0x113fb0, "RemoveSbusIntcHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xb;
        call.ctx->pc = 0x113fb4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // Interrupt2Iop(): a leaf (no calls).
    DC_ROUTINE(0x113fc0, "Interrupt2Iop", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xc;
        call.ctx->pc = 0x113fc4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // SetVTLBRefillHandler(): a leaf (no calls).
    DC_ROUTINE(0x113fd0, "SetVTLBRefillHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xd;
        call.ctx->pc = 0x113fd4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // SetVCommonHandler(): a leaf (no calls).
    DC_ROUTINE(0x113fe0, "SetVCommonHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xe;
        call.ctx->pc = 0x113fe4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // SetVInterruptHandler(): a leaf (no calls).
    DC_ROUTINE(0x113ff0, "SetVInterruptHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0xf;
        call.ctx->pc = 0x113ff4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114000);
    }

    // iTerminateThread(): a leaf (no calls).
    DC_ROUTINE(0x114180, "iTerminateThread", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffda);
        call.ctx->pc = 0x114184; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }
    DC_REPLACED(0x114180); // the engine answers it by name

    // DisableDispatchThread(): a leaf (no calls).
    DC_ROUTINE(0x114190, "DisableDispatchThread", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x27;
        call.ctx->pc = 0x114194; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // EnableDispatchThread(): a leaf (no calls).
    DC_ROUTINE(0x1141a0, "EnableDispatchThread", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x28;
        call.ctx->pc = 0x1141a4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1141b0);
    }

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

    // JoinThread(): a leaf (no calls).
    DC_ROUTINE(0x1142d0, "JoinThread", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x3b;
        call.ctx->pc = 0x1142d4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU060(): a leaf (no calls).
    DC_ROUTINE(0x1142e0, "RFU060", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x3c;
        call.ctx->pc = 0x1142e4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU061(): a leaf (no calls).
    DC_ROUTINE(0x1142f0, "RFU061", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x3d;
        call.ctx->pc = 0x1142f4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114300);
    }

    // RFU063(): a leaf (no calls).
    DC_ROUTINE(0x114310, "RFU063", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x3f;
        call.ctx->pc = 0x114314; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114320);
    }

    // RFU073(): a leaf (no calls).
    DC_ROUTINE(0x1143b0, "RFU073", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x49;
        call.ctx->pc = 0x1143b4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1143c0);
    }

    // GetGsHParam(): a leaf (no calls).
    DC_ROUTINE(0x1143e0, "GetGsHParam", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x4c;
        call.ctx->pc = 0x1143e4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // GetGsVParam(): a leaf (no calls).
    DC_ROUTINE(0x1143f0, "GetGsVParam", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x4d;
        call.ctx->pc = 0x1143f4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // SetGsHParam(): a leaf (no calls).
    DC_ROUTINE(0x114400, "SetGsHParam", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x4e;
        call.ctx->pc = 0x114404; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // SetGsVParam(): a leaf (no calls).
    DC_ROUTINE(0x114410, "SetGsVParam", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x4f;
        call.ctx->pc = 0x114414; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU080_CreateEventFlag(): a leaf (no calls).
    DC_ROUTINE(0x114420, "RFU080_CreateEventFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x50;
        call.ctx->pc = 0x114424; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU081_DeleteEventFlag(): a leaf (no calls).
    DC_ROUTINE(0x114430, "RFU081_DeleteEventFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x51;
        call.ctx->pc = 0x114434; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU082_SetEventFlag(): a leaf (no calls).
    DC_ROUTINE(0x114440, "RFU082_SetEventFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x52;
        call.ctx->pc = 0x114444; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU083_iSetEventFlag(): a leaf (no calls).
    DC_ROUTINE(0x114450, "RFU083_iSetEventFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffad);
        call.ctx->pc = 0x114454; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU084_ClearEventFlag(): a leaf (no calls).
    DC_ROUTINE(0x114460, "RFU084_ClearEventFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x54;
        call.ctx->pc = 0x114464; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU085_iClearEventFlag(): a leaf (no calls).
    DC_ROUTINE(0x114470, "RFU085_iClearEventFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffab);
        call.ctx->pc = 0x114474; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU086_WaitEvnetFlag(): a leaf (no calls).
    DC_ROUTINE(0x114480, "RFU086_WaitEvnetFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x56;
        call.ctx->pc = 0x114484; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU087_PollEvnetFlag(): a leaf (no calls).
    DC_ROUTINE(0x114490, "RFU087_PollEvnetFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x57;
        call.ctx->pc = 0x114494; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU088_iPollEvnetFlag(): a leaf (no calls).
    DC_ROUTINE(0x1144a0, "RFU088_iPollEvnetFlag", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffa8);
        call.ctx->pc = 0x1144a4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU089_ReferEventFlagStatus(): a leaf (no calls).
    DC_ROUTINE(0x1144b0, "RFU089_ReferEventFlagStatus", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x59;
        call.ctx->pc = 0x1144b4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU090_iReferEventFlagStatus(): a leaf (no calls).
    DC_ROUTINE(0x1144c0, "RFU090_iReferEventFlagStatus", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffa6);
        call.ctx->pc = 0x1144c4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // RFU091(): a leaf (no calls).
    DC_ROUTINE(0x1144d0, "RFU091", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x5b;
        call.ctx->pc = 0x1144d4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // EnableIntcHandler(): a leaf (no calls).
    DC_ROUTINE(0x1144e0, "EnableIntcHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x5c;
        call.ctx->pc = 0x1144e4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // iEnableIntcHandler(): a leaf (no calls).
    DC_ROUTINE(0x1144f0, "iEnableIntcHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffa4);
        call.ctx->pc = 0x1144f4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // DisableIntcHandler(): a leaf (no calls).
    DC_ROUTINE(0x114500, "DisableIntcHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x5d;
        call.ctx->pc = 0x114504; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // iDisableIntcHandler(): a leaf (no calls).
    DC_ROUTINE(0x114510, "iDisableIntcHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffa3);
        call.ctx->pc = 0x114514; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // EnableDmacHandler(): a leaf (no calls).
    DC_ROUTINE(0x114520, "EnableDmacHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x5e;
        call.ctx->pc = 0x114524; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // iEnableDmacHandler(): a leaf (no calls).
    DC_ROUTINE(0x114530, "iEnableDmacHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffa2);
        call.ctx->pc = 0x114534; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // DisableDmacHandler(): a leaf (no calls).
    DC_ROUTINE(0x114540, "DisableDmacHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x5f;
        call.ctx->pc = 0x114544; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // iDisableDmacHandler(): a leaf (no calls).
    DC_ROUTINE(0x114550, "iDisableDmacHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffa1);
        call.ctx->pc = 0x114554; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // KSeg0(): a leaf (no calls).
    DC_ROUTINE(0x114560, "KSeg0", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x60;
        call.ctx->pc = 0x114564; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114570);
    }

    // GetCop0(): a leaf (no calls).
    DC_ROUTINE(0x114590, "GetCop0", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x63;
        call.ctx->pc = 0x114594; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1145a0);
    }

    // CpuConfig(): a leaf (no calls).
    DC_ROUTINE(0x1145b0, "CpuConfig", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x66;
        call.ctx->pc = 0x1145b4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // iGetCop0(): a leaf (no calls).
    DC_ROUTINE(0x1145c0, "iGetCop0", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffff99);
        call.ctx->pc = 0x1145c4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1145d0);
    }

    // iCpuConfig(): a leaf (no calls).
    DC_ROUTINE(0x1145e0, "iCpuConfig", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffff96);
        call.ctx->pc = 0x1145e4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // SetCPUTimerHandler(): a leaf (no calls).
    DC_ROUTINE(0x114600, "SetCPUTimerHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x6c;
        call.ctx->pc = 0x114604; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // SetCPUTimer(): a leaf (no calls).
    DC_ROUTINE(0x114610, "SetCPUTimer", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x6d;
        call.ctx->pc = 0x114614; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114620);
    }

    // SetPgifHandler(): a leaf (no calls).
    DC_ROUTINE(0x114680, "SetPgifHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x72;
        call.ctx->pc = 0x114684; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114690);
    }

    // RFU116(): a leaf (no calls).
    DC_ROUTINE(0x1146a0, "RFU116", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x74;
        call.ctx->pc = 0x1146a4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // print(): a leaf (no calls).
    DC_ROUTINE(0x1146b0, "print", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x75;
        call.ctx->pc = 0x1146b4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1146c0);
    }

    // isceSifDmaStat(): a leaf (no calls).
    DC_ROUTINE(0x1146d0, "isceSifDmaStat", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffff8a);
        call.ctx->pc = 0x1146d4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1146e0);
    }

    // ExecOSD(): a leaf (no calls).
    DC_ROUTINE(0x114740, "ExecOSD", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x7b;
        call.ctx->pc = 0x114744; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114750);
    }

    // PSMode(): a leaf (no calls).
    DC_ROUTINE(0x114760, "PSMode", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x7d;
        call.ctx->pc = 0x114764; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // MachineType(): a leaf (no calls).
    DC_ROUTINE(0x114770, "MachineType", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x7e;
        call.ctx->pc = 0x114774; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114780);
    }

    // sceCdDelayThread(): it calls CreateSema, SetAlarm, WaitSema, DeleteSema.
    DC_ROUTINE(0x1095a0, "sceCdDelayThread", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1095cc: goto L1095cc;
        case 0x1095e4: goto L1095e4;
        case 0x1095ec: goto L1095ec;
        case 0x1095f4: goto L1095f4;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 1;
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] & 0xffff;
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        word(call, call.sp() + 0x4) = r[2].uw[0];
        word(call, call.sp() + 0x8) = 0;
        word(call, call.sp() + 0x14) = 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x114320, 0x1095cc)) // CreateSema
            return;
    L1095cc:
        r[16].ud[0] = r[2].ud[0] + 0;
        r[5].ud[0] = 0x110000;
        r[6].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[5].ud[0] = 0x109598;
        if (call.callGuest(8, 0x114f40, 0x1095e4)) // SetAlarm
            return;
    L1095e4:
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x114360, 0x1095ec)) // WaitSema
            return;
    L1095ec:
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x114330, 0x1095f4)) // DeleteSema
            return;
    L1095f4:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x109608);
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1095a0, 0x1095cc, 0x1095e4, 0x1095ec, 0x1095f4);

    // sceCdIntToPos(): a leaf (no calls).
    DC_ROUTINE(0x109a38, "sceCdIntToPos", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x4b;
        r[4].ud[0] = sx(r[4].uw[0] + 0x96);
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[10].ud[0] = 0x3c;
        r[7].ud[0] = 0xa;
        r[29].ud[0] = sx(call.sp() + 0xffffffc0);
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        r[3].ud[0] = 0xa;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[13].ud[0] = 0x4b;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[14].ud[0] = 0xa;
        dword(call, call.sp()) = r[16].ud[0];
        r[15].ud[0] = 0x3c;
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x109a74;
            bozo_break(call.ram, call.ctx, call.rt, 0x7);
            goto L109a78;
        }
    L109a78:
        r[16].ud[0] = 0xa;
        r[17].ud[0] = 0x3c;
        r[18].ud[0] = 0xa;
        r[19].ud[0] = 0xa;
        r[2].ud[0] = r[5].ud[0] + 0;
        r[12].ud[0] = call.ctx->hi;
        r[4].ud[0] = call.ctx->lo;
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[10].uw[0]);
        r[4].ud[0] = call.ctx->lo;
        r[6].ud[0] = call.ctx->hi;
        bozo::div(call.ctx->hi, call.ctx->lo, r[12].uw[0], r[7].uw[0]);
        r[9].ud[0] = call.ctx->hi;
        r[3].ud[0] = call.ctx->lo;
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[9].uw[0]);
        bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
        byte(call, r[5].uw[0] + 0x2) = static_cast<uint8_t>(r[3].uw[0]);
        r[11].ud[0] = call.ctx->hi;
        r[8].ud[0] = call.ctx->lo;
        r[8].ud[0] = sx(r[8].uw[0] << 4);
        r[8].ud[0] = sx(r[8].uw[0] + r[11].uw[0]);
        bozo::div(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[7].uw[0]);
        byte(call, r[5].uw[0] + 0x1) = static_cast<uint8_t>(r[8].uw[0]);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[4].ud[0] = call.ctx->lo;
        r[12].ud[0] = call.ctx->hi;
        r[4].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = sx(r[4].uw[0] + r[12].uw[0]);
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
        r[29].ud[0] = sx(call.sp() + 0x40);
        return;
    }

    // sceCdPosToInt(): a leaf (no calls).
    DC_ROUTINE(0x109b00, "sceCdPosToInt", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[7].ud[0] = byte(call, r[4].uw[0]);
        r[9].ud[0] = 0xa;
        r[8].ud[0] = byte(call, r[4].uw[0] + 0x1);
        r[10].ud[0] = 0x3c;
        r[2].ud[0] = sx(r[7].uw[0] >> 4);
        r[5].ud[0] = byte(call, r[4].uw[0] + 0x2);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[9].uw[0]);
        r[6].ud[0] = sx(r[8].uw[0] >> 4);
        r[7].ud[0] = r[7].ud[0] & 0xf;
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[9].uw[0]);
        r[8].ud[0] = r[8].ud[0] & 0xf;
        r[3].ud[0] = sx(r[5].uw[0] >> 4);
        r[11].ud[0] = 0x4b;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[9].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[5].ud[0] = r[5].ud[0] & 0xf;
        r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[2].uw[0], r[10].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] + r[8].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[11].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - 0x96);
        return;
    }

    // sceCdReadChain(): it calls sceCdNcmdDiskReady, ncmd_prechk, printf, sceSifWriteBackDCache, sceSifCallRpc,
    // SignalSema.
    DC_ROUTINE(0x10a1d0, "sceCdReadChain", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10a208: goto L10a208;
        case 0x10a21c: goto L10a21c;
        case 0x10a23c: goto L10a23c;
        case 0x10a258: goto L10a258;
        case 0x10a358: goto L10a358;
        case 0x10a3a8: goto L10a3a8;
        case 0x10a3bc: goto L10a3bc;
        case 0x10a378: goto L10a378;
        case 0x10a3dc: goto L10a3dc;
        case 0x10a3e8: goto L10a3e8;
        case 0x10a3fc: goto L10a3fc;
        case 0x10a444: goto L10a444;
        case 0x10a468: goto L10a468;
        case 0x10a480: goto L10a480;
        case 0x10a48c: goto L10a48c;
        default: break;
        }
        call.open(0xb0, saves);
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0xa0) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x90) = r[30].ud[0];
        dword(call, call.sp() + 0x80) = r[23].ud[0];
        dword(call, call.sp() + 0x70) = r[22].ud[0];
        dword(call, call.sp() + 0x60) = r[21].ud[0];
        dword(call, call.sp() + 0x50) = r[20].ud[0];
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        if (call.callGuest(8, 0x10a108, 0x10a208)) // sceCdNcmdDiskReady
            return;
    L10a208:
        r[3].ud[0] = 6;
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L10a490;
        }
        r[4].ud[0] = 3;
        if (call.callGuest(8, 0x109f98, 0x10a21c)) // ncmd_prechk
            return;
    L10a21c:
        {
            const bool c = r[2].ud[0] == 0;
            r[30].ud[0] = 0x250000;
            if (c)
                goto L10a468;
        }
        r[2].ud[0] = sx(word(call, 0x250270));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[21].ud[0] = r[30].ud[0] + 0;
            if (c)
                goto L10a23c;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x297090;
        if (call.callGuest(8, 0x104698, 0x10a23c)) // printf
            return;
    L10a23c:
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        {
            const bool c = r[4].ud[0] == r[2].ud[0];
            r[17].ud[0] = 0 + 0;
            if (c)
                goto L10a294;
        }
        r[22].ud[0] = 0x2a0000;
        r[23].ud[0] = 0x2a0000;
    L10a258:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[22].uw[0] + 0x3d80);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[2].ud[0] = sd(r[17].ud[0]) < 192 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0x4);
            if (c)
                goto L10a29c;
        }
        r[3].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        {
            const bool c = r[3].ud[0] != r[2].ud[0];
            r[4].ud[0] = r[3].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x10a258))
                    return;
                goto L10a258;
            }
        }
        r[2].ud[0] = 3;
        goto L10a2a0;
    L10a294:
        r[22].ud[0] = 0x2a0000;
        r[23].ud[0] = 0x2a0000;
    L10a29c:
        r[2].ud[0] = 3;
    L10a2a0:
        r[5].ud[0] = sx(r[22].uw[0] + 0x3d80);
        bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x10a2ac;
            bozo_break(call.ram, call.ctx, call.rt, 0x7);
            goto L10a2b0;
        }
    L10a2b0:
        r[6].ud[0] = 0xffffffffffff0000ull;
        r[7].ud[0] = sx(r[23].uw[0] + 0x40c0);
        r[6].ud[0] = r[6].ud[0] | 0xffff;
        r[8].ud[0] = 1;
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[19].uw[0] << 2);
        r[3].ud[0] = sx(r[19].uw[0] + 0x1);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[19].uw[0] + 0x2);
        word(call, r[4].uw[0]) = r[6].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        word(call, r[3].uw[0]) = r[6].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[6].uw[0];
        r[3].ud[0] = byte(call, r[18].uw[0]);
        byte(call, r[5].uw[0] + 0x30c) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = byte(call, r[18].uw[0] + 0x1);
        byte(call, r[5].uw[0] + 0x30d) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = byte(call, r[18].uw[0] + 0x2);
        word(call, r[5].uw[0] + 0x310) = r[7].uw[0];
        byte(call, r[5].uw[0] + 0x30e) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = byte(call, r[18].uw[0] + 0x2);
        {
            const bool c = r[3].ud[0] == r[8].ud[0];
            r[2].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (c)
                goto L10a33c;
        }
        {
            const bool c = r[2].ud[0] != 0;
            r[18].ud[0] = 0x800;
            if (c)
                goto L10a340;
        }
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[18].ud[0] = 0x924;
            goto L10a340;
        }
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x270));
        goto L10a344;
    L10a33c:
        r[18].ud[0] = 0x918;
    L10a340:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x270));
    L10a344:
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            word(call, r[23].uw[0] + 0x40c0) = 0;
            if (c)
                goto L10a358;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x2970a8;
        if (call.callGuest(8, 0x104698, 0x10a358)) // printf
            return;
    L10a358:
        r[17].ud[0] = 1;
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x2a0000;
            if (c)
                goto L10a3cc;
        }
        r[20].ud[0] = 0x290000;
        r[2].ud[0] = 0x2a3d80;
        r[16].ud[0] = 0x2a3d88;
    L10a378:
        r[5].ud[0] = sx(word(call, r[16].uw[0]));
        r[2].ud[0] = r[5].ud[0] & 0x1;
        if (r[2].ud[0] != 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x3);
            goto L10a3c0;
        }
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x270));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[5].ud[0] = sx(word(call, r[16].uw[0] - 0x4));
            goto L10a3ac;
        }
        r[6].ud[0] = sx(word(call, r[16].uw[0] - 0x4));
        bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[18].uw[0]);
        r[6].ud[0] = call.ctx->lo;
        r[4].ud[0] = sx(r[20].uw[0] + 0x70c0);
        if (call.callGuest(8, 0x104698, 0x10a3a8)) // printf
            return;
    L10a3a8:
        r[5].ud[0] = sx(word(call, r[16].uw[0] - 0x4));
    L10a3ac:
        bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[18].uw[0]);
        r[5].ud[0] = call.ctx->lo;
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, 0x116b98, 0x10a3bc)) // sceSifWriteBackDCache
            return;
    L10a3bc:
        r[17].ud[0] = sx(r[17].uw[0] + 0x3);
    L10a3c0:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[16].ud[0] = sx(r[16].uw[0] + 0xc);
            if (c)
            {
                if (call.checkpoint(32, 0x10a378))
                    return;
                goto L10a378;
            }
        }
    L10a3cc:
        r[16].ud[0] = sx(r[22].uw[0] + 0x3d80);
        r[5].ud[0] = 0x18;
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x116b98, 0x10a3dc)) // sceSifWriteBackDCache
            return;
    L10a3dc:
        r[4].ud[0] = sx(r[23].uw[0] + 0x40c0);
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x116b98, 0x10a3e8)) // sceSifWriteBackDCache
            return;
    L10a3e8:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x270));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[4].ud[0] = 0x290000;
            if (c)
                goto L10a3fc;
        }
        r[4].ud[0] = 0x2970f0;
        if (call.callGuest(8, 0x104698, 0x10a3fc)) // printf
            return;
    L10a3fc:
        r[2].ud[0] = 1;
        r[4].ud[0] = 0x250000;
        word(call, 0x2502c0) = r[2].uw[0];
        r[3].ud[0] = 0x2502c0;
        r[5].ud[0] = 0x2a0000;
        r[7].ud[0] = r[16].ud[0] + 0;
        r[4].ud[0] = 0x2a3c00;
        r[6].ud[0] = 1;
        r[5].ud[0] = 0x250000;
        r[8].ud[0] = 0x314;
        word(call, 0x25028c) = r[2].uw[0];
        r[9].ud[0] = 0 + 0;
        r[2].ud[0] = 0x110000;
        word(call, call.sp()) = r[3].uw[0];
        r[11].ud[0] = 0x109648;
        r[5].ud[0] = 0xf;
        r[10].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10a444)) // sceSifCallRpc
            return;
    L10a444:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[30].uw[0] + 0x270));
            goto L10a470;
        }
        r[4].ud[0] = 0x250000;
        r[5].ud[0] = 0x250000;
        word(call, 0x2502c0) = 0;
        r[2].ud[0] = 0x250000;
        word(call, 0x25028c) = 0;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10a468)) // SignalSema
            return;
    L10a468:
        r[2].ud[0] = 0 + 0;
        goto L10a490;
    L10a470:
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[4].ud[0] = 0x290000;
            if (c)
                goto L10a480;
        }
        r[4].ud[0] = 0x297108;
        if (call.callGuest(8, 0x104698, 0x10a480)) // printf
            return;
    L10a480:
        r[5].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10a48c)) // SignalSema
            return;
    L10a48c:
        r[2].ud[0] = 1;
    L10a490:
        r[31].ud[0] = dword(call, call.sp() + 0xa0);
        r[30].ud[0] = dword(call, call.sp() + 0x90);
        r[23].ud[0] = dword(call, call.sp() + 0x80);
        r[22].ud[0] = dword(call, call.sp() + 0x70);
        r[21].ud[0] = dword(call, call.sp() + 0x60);
        r[20].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x10a4c0);
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x10a1d0, 0x10a208, 0x10a21c, 0x10a23c, 0x10a258, 0x10a358, 0x10a3a8, 0x10a3bc, 0x10a378, 0x10a3dc,
               0x10a3e8, 0x10a3fc, 0x10a444, 0x10a468, 0x10a480, 0x10a48c);

    // sceCdGetToc(): it calls ncmd_prechk, sceSifWriteBackDCache, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10a7d8, "sceCdGetToc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10a804: goto L10a804;
        case 0x10a834: goto L10a834;
        case 0x10a844: goto L10a844;
        case 0x10a87c: goto L10a87c;
        case 0x10a894: goto L10a894;
        case 0x10a8c8: goto L10a8c8;
        case 0x10a928: goto L10a928;
        case 0x10a984: goto L10a984;
        case 0x10a9e4: goto L10a9e4;
        case 0x10aa40: goto L10aa40;
        default: break;
        }
        call.open(0x80, saves);
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        dword(call, call.sp() + 0x60) = r[21].ud[0];
        r[4].ud[0] = 8;
        dword(call, call.sp() + 0x50) = r[20].ud[0];
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        if (call.callGuest(8, 0x109f98, 0x10a804)) // ncmd_prechk
            return;
    L10a804:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x2a0000;
            if (c)
                goto L10a814;
        }
        r[2].ud[0] = 0 + 0;
        goto L10aa44;
    L10a814:
        r[3].ud[0] = 0x2a0000;
        r[18].ud[0] = sx(r[2].uw[0] + 0x4100);
        r[16].ud[0] = 0x2a40d0;
        word(call, 0x2a40d0) = r[18].uw[0];
        r[4].ud[0] = r[18].ud[0] + 0;
        r[5].ud[0] = 0x810;
        r[21].ud[0] = 0x2a0000;
        if (call.callGuest(8, 0x116b98, 0x10a834)) // sceSifWriteBackDCache
            return;
    L10a834:
        r[20].ud[0] = sx(r[21].uw[0] + 0x3980);
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 0xc;
        if (call.callGuest(8, 0x116b98, 0x10a844)) // sceSifWriteBackDCache
            return;
    L10a844:
        r[17].ud[0] = 0x250000;
        r[2].ud[0] = 3;
        r[4].ud[0] = 0x2a0000;
        word(call, 0x2502c0) = r[2].uw[0];
        r[4].ud[0] = 0x2a3c00;
        r[7].ud[0] = r[16].ud[0] + 0;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 4;
        r[6].ud[0] = 0 + 0;
        r[8].ud[0] = 0xc;
        r[9].ud[0] = r[20].ud[0] + 0;
        r[10].ud[0] = 8;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10a87c)) // sceSifCallRpc
            return;
    L10a87c:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
            goto L10a89c;
        }
        word(call, r[17].uw[0] + 0x2c0) = 0;
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10a894)) // SignalSema
            return;
    L10a894:
        r[2].ud[0] = 0 + 0;
        goto L10aa44;
    L10a89c:
        word(call, r[17].uw[0] + 0x2c0) = 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[16].ud[0] = sx(word(call, r[21].uw[0] + 0x3980));
            if (c)
                goto L10a964;
        }
        r[3].ud[0] = 0x20000000;
        r[5].ud[0] = r[19].ud[0] + 0;
        r[4].ud[0] = r[18].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[4].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] & 0x7;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(r[4].uw[0] + 0x400);
            if (c)
                goto L10a924;
        }
        r[3].ud[0] = 0x250000;
    L10a8c8:
        r[6].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x7), r[6].ud[0]);
        r[6].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[4].uw[0], r[6].ud[0]);
        r[7].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0xf), r[7].ud[0]);
        r[7].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x8), r[7].ud[0]);
        r[8].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x17), r[8].ud[0]);
        r[8].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x10), r[8].ud[0]);
        r[9].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x1f), r[9].ud[0]);
        r[9].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x18), r[9].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x7), r[6].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, r[5].uw[0], r[6].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0xf), r[7].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x8), r[7].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x17), r[8].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x10), r[8].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x1f), r[9].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x18), r[9].ud[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (r[4].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x10a8c8))
                return;
            goto L10a8c8;
        }
        goto L10aa38;
    L10a924:
        r[3].ud[0] = 0x250000;
    L10a928:
        r[6].ud[0] = dword(call, r[4].uw[0]);
        r[7].ud[0] = dword(call, r[4].uw[0] + 0x8);
        r[8].ud[0] = dword(call, r[4].uw[0] + 0x10);
        r[9].ud[0] = dword(call, r[4].uw[0] + 0x18);
        dword(call, r[5].uw[0]) = r[6].ud[0];
        dword(call, r[5].uw[0] + 0x8) = r[7].ud[0];
        dword(call, r[5].uw[0] + 0x10) = r[8].ud[0];
        dword(call, r[5].uw[0] + 0x18) = r[9].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (r[4].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x10a928))
                return;
            goto L10a928;
        }
        goto L10aa38;
    L10a964:
        r[3].ud[0] = 0x20000000;
        r[5].ud[0] = r[19].ud[0] + 0;
        r[4].ud[0] = r[18].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[4].ud[0] | r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] & 0x7;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(r[4].uw[0] + 0x800);
            if (c)
                goto L10a9e0;
        }
        r[3].ud[0] = 0x250000;
    L10a984:
        r[6].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x7), r[6].ud[0]);
        r[6].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[4].uw[0], r[6].ud[0]);
        r[7].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0xf), r[7].ud[0]);
        r[7].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x8), r[7].ud[0]);
        r[8].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x17), r[8].ud[0]);
        r[8].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x10), r[8].ud[0]);
        r[9].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x1f), r[9].ud[0]);
        r[9].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x18), r[9].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x7), r[6].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, r[5].uw[0], r[6].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0xf), r[7].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x8), r[7].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x17), r[8].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x10), r[8].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x1f), r[9].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x18), r[9].ud[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (r[4].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x10a984))
                return;
            goto L10a984;
        }
        goto L10aa18;
    L10a9e0:
        r[3].ud[0] = 0x250000;
    L10a9e4:
        r[6].ud[0] = dword(call, r[4].uw[0]);
        r[7].ud[0] = dword(call, r[4].uw[0] + 0x8);
        r[8].ud[0] = dword(call, r[4].uw[0] + 0x10);
        r[9].ud[0] = dword(call, r[4].uw[0] + 0x18);
        dword(call, r[5].uw[0]) = r[6].ud[0];
        dword(call, r[5].uw[0] + 0x8) = r[7].ud[0];
        dword(call, r[5].uw[0] + 0x10) = r[8].ud[0];
        dword(call, r[5].uw[0] + 0x18) = r[9].ud[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (r[4].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x10a9e4))
                return;
            goto L10a9e4;
        }
    L10aa18:
        r[2].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x7), r[2].ud[0]);
        r[2].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[4].uw[0], r[2].ud[0]);
        r[6].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0xf), r[6].ud[0]);
        r[6].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x8), r[6].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x7), r[2].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, r[5].uw[0], r[2].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0xf), r[6].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x8), r[6].ud[0]);
    L10aa38:
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x280));
        if (call.callGuest(8, 0x114340, 0x10aa40)) // SignalSema
            return;
    L10aa40:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10aa44:
        r[31].ud[0] = dword(call, call.sp() + 0x70);
        r[21].ud[0] = dword(call, call.sp() + 0x60);
        r[20].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x10aa68);
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x10a7d8, 0x10a804, 0x10a834, 0x10a844, 0x10a87c, 0x10a894, 0x10a8c8, 0x10a928, 0x10a984, 0x10a9e4,
               0x10aa40);

    // sceCdStandby(): it calls sceCdNcmdDiskReady, ncmd_prechk, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10ab50, "sceCdStandby", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10ab64: goto L10ab64;
        case 0x10ab78: goto L10ab78;
        case 0x10abc8: goto L10abc8;
        case 0x10abe4: goto L10abe4;
        case 0x10abf8: goto L10abf8;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        if (call.callGuest(8, 0x10a108, 0x10ab64)) // sceCdNcmdDiskReady
            return;
    L10ab64:
        r[3].ud[0] = 6;
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L10abfc;
        }
        r[4].ud[0] = 0xa;
        if (call.callGuest(8, 0x109f98, 0x10ab78)) // ncmd_prechk
            return;
    L10ab78:
        {
            const bool c = r[2].ud[0] == 0;
            r[16].ud[0] = 0x250000;
            if (c)
                goto L10abe4;
        }
        r[2].ud[0] = 5;
        word(call, 0x2502c0) = r[2].uw[0];
        r[3].ud[0] = 0x2502c0;
        r[17].ud[0] = 0x250000;
        r[2].ud[0] = 1;
        r[4].ud[0] = 0x2a0000;
        r[11].ud[0] = 0x110000;
        word(call, 0x25028c) = r[2].uw[0];
        r[4].ud[0] = 0x2a3c00;
        word(call, call.sp()) = r[3].uw[0];
        r[11].ud[0] = 0x109648;
        r[5].ud[0] = 6;
        r[6].ud[0] = 1;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0 + 0;
        r[10].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10abc8)) // sceSifCallRpc
            return;
    L10abc8:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = 0x250000;
            goto L10abec;
        }
        word(call, r[16].uw[0] + 0x2c0) = 0;
        r[2].ud[0] = 0x250000;
        word(call, r[17].uw[0] + 0x28c) = 0;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10abe4)) // SignalSema
            return;
    L10abe4:
        r[2].ud[0] = 0 + 0;
        goto L10abfc;
    L10abec:
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x280));
        if (call.callGuest(8, 0x114340, 0x10abf8)) // SignalSema
            return;
    L10abf8:
        r[2].ud[0] = 1;
    L10abfc:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x10ab50, 0x10ab64, 0x10ab78, 0x10abc8, 0x10abe4, 0x10abf8);

    // sceCdStop(): it calls sceCdNcmdDiskReady, ncmd_prechk, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10ac10, "sceCdStop", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10ac2c: goto L10ac2c;
        case 0x10ac3c: goto L10ac3c;
        case 0x10ac88: goto L10ac88;
        case 0x10aca4: goto L10aca4;
        case 0x10acb8: goto L10acb8;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[17].ud[0] = 6;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        if (call.callGuest(8, 0x10a108, 0x10ac2c)) // sceCdNcmdDiskReady
            return;
    L10ac2c:
        {
            const bool c = r[2].ud[0] == r[17].ud[0];
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L10acbc;
        }
        r[4].ud[0] = 0xb;
        if (call.callGuest(8, 0x109f98, 0x10ac3c)) // ncmd_prechk
            return;
    L10ac3c:
        {
            const bool c = r[2].ud[0] == 0;
            r[16].ud[0] = 0x250000;
            if (c)
                goto L10aca4;
        }
        r[18].ud[0] = 0x250000;
        word(call, 0x2502c0) = r[17].uw[0];
        r[3].ud[0] = 0x2502c0;
        r[2].ud[0] = 1;
        r[4].ud[0] = 0x2a0000;
        r[11].ud[0] = 0x110000;
        word(call, 0x25028c) = r[2].uw[0];
        word(call, call.sp()) = r[3].uw[0];
        r[4].ud[0] = 0x2a3c00;
        r[11].ud[0] = 0x109648;
        r[5].ud[0] = 7;
        r[6].ud[0] = 1;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0 + 0;
        r[10].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10ac88)) // sceSifCallRpc
            return;
    L10ac88:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = 0x250000;
            goto L10acac;
        }
        word(call, r[16].uw[0] + 0x2c0) = 0;
        r[2].ud[0] = 0x250000;
        word(call, r[18].uw[0] + 0x28c) = 0;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10aca4)) // SignalSema
            return;
    L10aca4:
        r[2].ud[0] = 0 + 0;
        goto L10acbc;
    L10acac:
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x280));
        if (call.callGuest(8, 0x114340, 0x10acb8)) // SignalSema
            return;
    L10acb8:
        r[2].ud[0] = 1;
    L10acbc:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x10ac10, 0x10ac2c, 0x10ac3c, 0x10ac88, 0x10aca4, 0x10acb8);

    // sceCdPause(): it calls sceCdNcmdDiskReady, ncmd_prechk, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10acd8, "sceCdPause", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10acec: goto L10acec;
        case 0x10ad00: goto L10ad00;
        case 0x10ad50: goto L10ad50;
        case 0x10ad6c: goto L10ad6c;
        case 0x10ad80: goto L10ad80;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        if (call.callGuest(8, 0x10a108, 0x10acec)) // sceCdNcmdDiskReady
            return;
    L10acec:
        r[3].ud[0] = 6;
        {
            const bool c = r[2].ud[0] == r[3].ud[0];
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L10ad84;
        }
        r[4].ud[0] = 0xc;
        if (call.callGuest(8, 0x109f98, 0x10ad00)) // ncmd_prechk
            return;
    L10ad00:
        {
            const bool c = r[2].ud[0] == 0;
            r[16].ud[0] = 0x250000;
            if (c)
                goto L10ad6c;
        }
        r[2].ud[0] = 7;
        word(call, 0x2502c0) = r[2].uw[0];
        r[3].ud[0] = 0x2502c0;
        r[17].ud[0] = 0x250000;
        r[2].ud[0] = 1;
        r[4].ud[0] = 0x2a0000;
        r[11].ud[0] = 0x110000;
        word(call, 0x25028c) = r[2].uw[0];
        r[4].ud[0] = 0x2a3c00;
        word(call, call.sp()) = r[3].uw[0];
        r[11].ud[0] = 0x109648;
        r[5].ud[0] = 8;
        r[6].ud[0] = 1;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = 0 + 0;
        r[10].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10ad50)) // sceSifCallRpc
            return;
    L10ad50:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = 0x250000;
            goto L10ad74;
        }
        word(call, r[16].uw[0] + 0x2c0) = 0;
        r[2].ud[0] = 0x250000;
        word(call, r[17].uw[0] + 0x28c) = 0;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10ad6c)) // SignalSema
            return;
    L10ad6c:
        r[2].ud[0] = 0 + 0;
        goto L10ad84;
    L10ad74:
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x280));
        if (call.callGuest(8, 0x114340, 0x10ad80)) // SignalSema
            return;
    L10ad80:
        r[2].ud[0] = 1;
    L10ad84:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x10ad98);
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x10acd8, 0x10acec, 0x10ad00, 0x10ad50, 0x10ad6c, 0x10ad80);

    // _sceCdRI(): it calls scmd_prechk, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10b790, "_sceCdRI", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10b7b4: goto L10b7b4;
        case 0x10b7f4: goto L10b7f4;
        case 0x10b808: goto L10b808;
        case 0x10b84c: goto L10b84c;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[4].ud[0] = 4;
        if (call.callGuest(8, 0x10aea0, 0x10b7b4)) // scmd_prechk
            return;
    L10b7b4:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x2a0000;
            if (c)
                goto L10b7c4;
        }
        r[2].ud[0] = 0 + 0;
        goto L10b850;
    L10b7c4:
        r[4].ud[0] = 0x2a0000;
        r[16].ud[0] = sx(r[2].uw[0] + 0x4940);
        r[4].ud[0] = 0x2a4d60;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 6;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = r[16].ud[0] + 0;
        r[10].ud[0] = 0x10;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10b7f4)) // sceSifCallRpc
            return;
    L10b7f4:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[5].ud[0] = 0x20000000;
            if (c)
                goto L10b810;
        }
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250284));
        if (call.callGuest(8, 0x114340, 0x10b808)) // SignalSema
            return;
    L10b808:
        r[2].ud[0] = 0 + 0;
        goto L10b850;
    L10b810:
        r[2].ud[0] = sx(r[16].uw[0] + 0x8);
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[3].ud[0] = sx(r[16].uw[0] + 0x4);
        r[4].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[2].uw[0] + 0x7), r[4].ud[0]);
        r[4].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[2].uw[0], r[4].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[17].uw[0] + 0x7), r[4].ud[0]);
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        bozo::sdr(call.ram, call.ctx, call.rt, r[17].uw[0], r[4].ud[0]);
        r[5].ud[0] = r[16].ud[0] | r[5].ud[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = 0x250000;
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, 0x250284));
        r[16].ud[0] = sx(word(call, r[5].uw[0]));
        if (call.callGuest(8, 0x114340, 0x10b84c)) // SignalSema
            return;
    L10b84c:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10b850:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x10b790, 0x10b7b4, 0x10b7f4, 0x10b808, 0x10b84c);

    // _sceCdRM(): it calls scmd_prechk, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10b868, "_sceCdRM", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10b88c: goto L10b88c;
        case 0x10b8cc: goto L10b8cc;
        case 0x10b8e0: goto L10b8e0;
        case 0x10b934: goto L10b934;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[4].ud[0] = 5;
        if (call.callGuest(8, 0x10aea0, 0x10b88c)) // scmd_prechk
            return;
    L10b88c:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x2a0000;
            if (c)
                goto L10b89c;
        }
        r[2].ud[0] = 0 + 0;
        goto L10b938;
    L10b89c:
        r[4].ud[0] = 0x2a0000;
        r[16].ud[0] = sx(r[2].uw[0] + 0x4940);
        r[4].ud[0] = 0x2a4d60;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 0x1a;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = 0 + 0;
        r[8].ud[0] = 0 + 0;
        r[9].ud[0] = r[16].ud[0] + 0;
        r[10].ud[0] = 0x18;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10b8cc)) // sceSifCallRpc
            return;
    L10b8cc:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[5].ud[0] = 0x20000000;
            if (c)
                goto L10b8e8;
        }
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250284));
        if (call.callGuest(8, 0x114340, 0x10b8e0)) // SignalSema
            return;
    L10b8e0:
        r[2].ud[0] = 0 + 0;
        goto L10b938;
    L10b8e8:
        r[2].ud[0] = sx(r[16].uw[0] + 0x8);
        r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[3].ud[0] = sx(r[16].uw[0] + 0x4);
        r[4].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[2].uw[0] + 0x7), r[4].ud[0]);
        r[4].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[2].uw[0], r[4].ud[0]);
        r[6].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[2].uw[0] + 0xf), r[6].ud[0]);
        r[6].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[2].uw[0] + 0x8), r[6].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[17].uw[0] + 0x7), r[4].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, r[17].uw[0], r[4].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[17].uw[0] + 0xf), r[6].ud[0]);
        r[3].ud[0] = r[3].ud[0] | r[5].ud[0];
        bozo::sdr(call.ram, call.ctx, call.rt, (r[17].uw[0] + 0x8), r[6].ud[0]);
        r[5].ud[0] = r[16].ud[0] | r[5].ud[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = 0x250000;
        word(call, r[18].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(word(call, 0x250284));
        r[16].ud[0] = sx(word(call, r[5].uw[0]));
        if (call.callGuest(8, 0x114340, 0x10b934)) // SignalSema
            return;
    L10b934:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10b938:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x10b950);
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x10b868, 0x10b88c, 0x10b8cc, 0x10b8e0, 0x10b934);

    // sceCdChangeThreadPriority(): it calls scmd_prechk, sceSifWriteBackDCache, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10ba10, "sceCdChangeThreadPriority", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10ba2c: goto L10ba2c;
        case 0x10ba50: goto L10ba50;
        case 0x10ba84: goto L10ba84;
        case 0x10ba98: goto L10ba98;
        case 0x10bab4: goto L10bab4;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[4].ud[0] = 0x23;
        if (call.callGuest(8, 0x10aea0, 0x10ba2c)) // scmd_prechk
            return;
    L10ba2c:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x2a0000;
            if (c)
                goto L10ba3c;
        }
        r[2].ud[0] = sx(0xffffffff);
        goto L10bab8;
    L10ba3c:
        r[5].ud[0] = 4;
        r[16].ud[0] = sx(r[2].uw[0] + 0x4e80);
        word(call, r[2].uw[0] + 0x4e80) = r[17].uw[0];
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x116b98, 0x10ba50)) // sceSifWriteBackDCache
            return;
    L10ba50:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a0000;
        r[17].ud[0] = 0x2a4940;
        r[4].ud[0] = 0x2a4d60;
        r[7].ud[0] = r[16].ud[0] + 0;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 0x23;
        r[6].ud[0] = 0 + 0;
        r[8].ud[0] = 4;
        r[9].ud[0] = r[17].ud[0] + 0;
        r[10].ud[0] = 4;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10ba84)) // sceSifCallRpc
            return;
    L10ba84:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[3].ud[0] = 0x250000;
            if (c)
                goto L10baa0;
        }
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250284));
        if (call.callGuest(8, 0x114340, 0x10ba98)) // SignalSema
            return;
    L10ba98:
        r[2].ud[0] = sx(0xffffffff);
        goto L10bab8;
    L10baa0:
        r[2].ud[0] = 0x20000000;
        r[2].ud[0] = r[17].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x284));
        r[16].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x114340, 0x10bab4)) // SignalSema
            return;
    L10bab4:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10bab8:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x10ba10, 0x10ba2c, 0x10ba50, 0x10ba84, 0x10ba98, 0x10bab4);

    // sceCdApplyNCmd(): it calls WaitSema, sceCdSync, printf, sceSifInitRpc, sceSifBindRpc, memcpy,
    // sceSifWriteBackDCache, sceSifCallRpc and others.
    DC_ROUTINE(0x10bbc8, "sceCdApplyNCmd", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10bc10: goto L10bc10;
        case 0x10bc24: goto L10bc24;
        case 0x10bc38: goto L10bc38;
        case 0x10bc44: goto L10bc44;
        case 0x10bc68: goto L10bc68;
        case 0x10bc9c: goto L10bc9c;
        case 0x10bcbc: goto L10bcbc;
        case 0x10bcc8: goto L10bcc8;
        case 0x10bc88: goto L10bc88;
        case 0x10bc60: goto L10bc60;
        case 0x10bd20: goto L10bd20;
        case 0x10bd34: goto L10bd34;
        case 0x10bd40: goto L10bd40;
        case 0x10bd6c: goto L10bd6c;
        case 0x10bd48: goto L10bd48;
        case 0x10bd88: goto L10bd88;
        case 0x10bd94: goto L10bd94;
        default: break;
        }
        call.open(0xb0, saves);
        r[2].ud[0] = 0x250000;
        dword(call, call.sp() + 0x90) = r[30].ud[0];
        r[30].ud[0] = r[4].ud[0] & 0xff;
        dword(call, call.sp() + 0x80) = r[23].ud[0];
        dword(call, call.sp() + 0x60) = r[21].ud[0];
        r[23].ud[0] = r[5].ud[0] + 0;
        r[4].ud[0] = sx(word(call, 0x250280));
        r[21].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0xa0) = r[31].ud[0];
        r[18].ud[0] = 0x250000;
        dword(call, call.sp() + 0x70) = r[22].ud[0];
        dword(call, call.sp() + 0x50) = r[20].ud[0];
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        if (call.callGuest(8, 0x114360, 0x10bc10)) // WaitSema
            return;
    L10bc10:
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = 0xe;
        word(call, 0x250278) = r[2].uw[0];
        r[4].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x10ad98, 0x10bc24)) // sceCdSync
            return;
    L10bc24:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[4].ud[0] = 0x290000;
            if (c)
                goto L10bc38;
        }
        r[4].ud[0] = 0x297258;
        if (call.callGuest(8, 0x104698, 0x10bc38)) // printf
            return;
    L10bc38:
        r[4].ud[0] = 0 + 0;
        r[17].ud[0] = 0x250000;
        if (call.callGuest(8, 0x116c48, 0x10bc44)) // sceSifInitRpc
            return;
    L10bc44:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x29c));
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[20].ud[0] = 0x2a0000;
            if (c)
                goto L10bcfc;
        }
        r[19].ud[0] = 0x2a0000;
        r[22].ud[0] = 0x2a0000;
        goto L10bc84;
    L10bc60:
        r[3].ud[0] = sx(0xffffffff);
    L10bc68:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x10bc68))
                return;
            goto L10bc68;
        }
    L10bc84:
        r[16].ud[0] = sx(r[20].uw[0] + 0x3c00);
    L10bc88:
        r[5].ud[0] = 0xffffffff80000000ull;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[5].ud[0] | 0x595;
        r[6].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1172d8, 0x10bc9c)) // sceSifBindRpc
            return;
    L10bc9c:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x24));
            goto L10bcec;
        }
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x270));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[2].ud[0] = 0x100000;
            if (c)
                goto L10bcc0;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x297268;
        if (call.callGuest(8, 0x104698, 0x10bcbc)) // printf
            return;
    L10bcbc:
        r[2].ud[0] = 0x100000;
    L10bcc0:
        r[3].ud[0] = sx(0xffffffff);
    L10bcc8:
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x10bcc8))
                return;
            goto L10bcc8;
        }
        r[16].ud[0] = sx(r[20].uw[0] + 0x3c00);
        if (call.checkpoint(32, 0x10bc88))
            return;
        goto L10bc88;
    L10bcec:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0x100000;
            if (c)
            {
                if (call.checkpoint(32, 0x10bc60))
                    return;
                goto L10bc60;
            }
        }
        word(call, r[17].uw[0] + 0x29c) = 0;
        goto L10bd04;
    L10bcfc:
        r[19].ud[0] = 0x2a0000;
        r[22].ud[0] = 0x2a0000;
    L10bd04:
        r[16].ud[0] = sx(r[19].uw[0] + 0x4e90);
        half(call, r[19].uw[0] + 0x4e90) = static_cast<uint16_t>(r[30].uw[0]);
        r[5].ud[0] = r[23].ud[0] + 0;
        r[6].ud[0] = r[21].ud[0] + 0;
        half(call, r[16].uw[0] + 0x2) = static_cast<uint16_t>(r[21].uw[0]);
        r[4].ud[0] = sx(r[16].uw[0] + 0x4);
        if (call.callGuest(8, 0x1033b0, 0x10bd20)) // memcpy
            return;
    L10bd20:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            r[4].ud[0] = 0x290000;
            if (c)
                goto L10bd34;
        }
        r[4].ud[0] = 0x297280;
        if (call.callGuest(8, 0x104698, 0x10bd34)) // printf
            return;
    L10bd34:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 0x84;
        if (call.callGuest(8, 0x116b98, 0x10bd40)) // sceSifWriteBackDCache
            return;
    L10bd40:
        word(call, call.sp()) = 0;
    L10bd48:
        r[4].ud[0] = sx(r[20].uw[0] + 0x3c00);
        r[5].ud[0] = 0xc;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = sx(r[19].uw[0] + 0x4e90);
        r[8].ud[0] = 0x84;
        r[9].ud[0] = sx(r[22].uw[0] + 0x3980);
        r[10].ud[0] = 4;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10bd6c)) // sceSifCallRpc
            return;
    L10bd6c:
        if (sd(r[2].ud[0]) < 0)
        {
            word(call, call.sp()) = 0;
            if (call.checkpoint(32, 0x10bd48))
                return;
            goto L10bd48;
        }
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x270));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[4].ud[0] = 0x290000;
            if (c)
                goto L10bd88;
        }
        r[4].ud[0] = 0x297290;
        if (call.callGuest(8, 0x104698, 0x10bd88)) // printf
            return;
    L10bd88:
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10bd94)) // SignalSema
            return;
    L10bd94:
        r[31].ud[0] = dword(call, call.sp() + 0xa0);
        r[2].ud[0] = 1;
        r[30].ud[0] = dword(call, call.sp() + 0x90);
        r[23].ud[0] = dword(call, call.sp() + 0x80);
        r[22].ud[0] = dword(call, call.sp() + 0x70);
        r[21].ud[0] = dword(call, call.sp() + 0x60);
        r[20].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x10bbc8, 0x10bc10, 0x10bc24, 0x10bc38, 0x10bc44, 0x10bc68, 0x10bc9c, 0x10bcbc, 0x10bcc8, 0x10bc88,
               0x10bc60, 0x10bd20, 0x10bd34, 0x10bd40, 0x10bd6c, 0x10bd48, 0x10bd88, 0x10bd94);

    // sceCdTrayReq(): it calls scmd_prechk, sceSifWriteBackDCache, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10bdc8, "sceCdTrayReq", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10bdec: goto L10bdec;
        case 0x10be10: goto L10be10;
        case 0x10be44: goto L10be44;
        case 0x10be58: goto L10be58;
        case 0x10be90: goto L10be90;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[4].ud[0] = 0x1a;
        if (call.callGuest(8, 0x10aea0, 0x10bdec)) // scmd_prechk
            return;
    L10bdec:
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0x2a0000;
            if (c)
                goto L10bdfc;
        }
        r[2].ud[0] = sx(0xffffffff);
        goto L10be94;
    L10bdfc:
        r[5].ud[0] = 4;
        r[16].ud[0] = sx(r[2].uw[0] + 0x4f20);
        word(call, r[2].uw[0] + 0x4f20) = r[17].uw[0];
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x116b98, 0x10be10)) // sceSifWriteBackDCache
            return;
    L10be10:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a0000;
        r[17].ud[0] = 0x2a4940;
        r[4].ud[0] = 0x2a4d60;
        r[7].ud[0] = r[16].ud[0] + 0;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 5;
        r[6].ud[0] = 0 + 0;
        r[8].ud[0] = 4;
        r[9].ud[0] = r[17].ud[0] + 0;
        r[10].ud[0] = 8;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10be44)) // sceSifCallRpc
            return;
    L10be44:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = 0x250000;
            if (c)
                goto L10be60;
        }
        r[4].ud[0] = sx(word(call, 0x250284));
        if (call.callGuest(8, 0x114340, 0x10be58)) // SignalSema
            return;
    L10be58:
        r[2].ud[0] = sx(0xffffffff);
        goto L10be94;
    L10be60:
        {
            const bool c = r[18].ud[0] == 0;
            r[2].ud[0] = sx(r[17].uw[0] + 0x4);
            if (c)
                goto L10be78;
        }
        r[3].ud[0] = 0x20000000;
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        word(call, r[18].uw[0]) = r[4].uw[0];
    L10be78:
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = 0x20000000;
        r[2].ud[0] = r[17].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(word(call, 0x250284));
        r[16].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x114340, 0x10be90)) // SignalSema
            return;
    L10be90:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10be94:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x10bdc8, 0x10bdec, 0x10be10, 0x10be44, 0x10be58, 0x10be90);

    // sceCdStSeekF(): it calls sceCdStream.
    DC_ROUTINE(0x10bf18, "sceCdStSeekF", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10bf38: goto L10bf38;
        default: break;
        }
        call.open(0x10, saves);
        r[8].ud[0] = 0x250000;
        dword(call, call.sp()) = r[31].ud[0];
        r[8].ud[0] = 0x2502c8;
        r[5].ud[0] = 0 + 0;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = 9;
        if (call.callGuest(8, 0x10c210, 0x10bf38)) // sceCdStream
            return;
    L10bf38:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x10bf18, 0x10bf38);

    // sceCdStSeek(): it calls sceCdStream.
    DC_ROUTINE(0x10bf48, "sceCdStSeek", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10bf68: goto L10bf68;
        default: break;
        }
        call.open(0x10, saves);
        r[8].ud[0] = 0x250000;
        dword(call, call.sp()) = r[31].ud[0];
        r[8].ud[0] = 0x2502c8;
        r[5].ud[0] = 0 + 0;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x10c210, 0x10bf68)) // sceCdStream
            return;
    L10bf68:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x10bf48, 0x10bf68);

    // sceCdStStat(): it calls printf, sceCdStream.
    DC_ROUTINE(0x10c1c8, "sceCdStStat", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10c1e8: goto L10c1e8;
        case 0x10c204: goto L10c204;
        default: break;
        }
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[3].ud[0] = sx(word(call, 0x250270));
        {
            const bool c = sd(r[3].ud[0]) <= 0;
            dword(call, call.sp()) = r[31].ud[0];
            if (c)
                goto L10c1e8;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x297368;
        if (call.callGuest(8, 0x104698, 0x10c1e8)) // printf
            return;
    L10c1e8:
        r[8].ud[0] = 0x250000;
        r[4].ud[0] = 0 + 0;
        r[8].ud[0] = 0x2502c8;
        r[5].ud[0] = 0 + 0;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = 6;
        if (call.callGuest(8, 0x10c210, 0x10c204)) // sceCdStream
            return;
    L10c204:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x10c1c8, 0x10c1e8, 0x10c204);

    // sceCdStream(): it calls ncmd_prechk, printf, sceSifWriteBackDCache, sceSifCallRpc, SignalSema.
    DC_ROUTINE(0x10c210, "sceCdStream", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10c250: goto L10c250;
        case 0x10c278: goto L10c278;
        case 0x10c2c0: goto L10c2c0;
        case 0x10c2cc: goto L10c2cc;
        case 0x10c300: goto L10c300;
        case 0x10c314: goto L10c314;
        case 0x10c32c: goto L10c32c;
        case 0x10c344: goto L10c344;
        default: break;
        }
        call.open(0x90, saves);
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x60) = r[21].ud[0];
        r[18].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[20].ud[0];
        r[21].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        r[20].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        r[19].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x80) = r[31].ud[0];
        r[17].ud[0] = r[8].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[22].ud[0];
        r[4].ud[0] = 0xf;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        if (call.callGuest(8, 0x109f98, 0x10c250)) // ncmd_prechk
            return;
    L10c250:
        {
            const bool c = r[2].ud[0] != 0;
            r[22].ud[0] = 0x250000;
            if (c)
                goto L10c260;
        }
        r[2].ud[0] = 0 + 0;
        goto L10c348;
    L10c260:
        r[4].ud[0] = sx(word(call, r[22].uw[0] + 0x270));
        {
            const bool c = sd(r[4].ud[0]) <= 0;
            r[2].ud[0] = 0x2a0000;
            if (c)
                goto L10c280;
        }
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = 0x297380;
        if (call.callGuest(8, 0x104698, 0x10c278)) // printf
            return;
    L10c278:
        r[4].ud[0] = sx(word(call, r[22].uw[0] + 0x270));
        r[2].ud[0] = 0x2a0000;
    L10c280:
        r[16].ud[0] = sx(r[2].uw[0] + 0x4f30);
        word(call, r[2].uw[0] + 0x4f30) = r[18].uw[0];
        word(call, r[16].uw[0] + 0x4) = r[19].uw[0];
        word(call, r[16].uw[0] + 0x8) = r[20].uw[0];
        {
            const bool c = r[17].ud[0] == 0;
            word(call, r[16].uw[0] + 0xc) = r[21].uw[0];
            if (c)
                goto L10c2b0;
        }
        r[2].ud[0] = byte(call, r[17].uw[0]);
        byte(call, r[16].uw[0] + 0x10) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = byte(call, r[17].uw[0] + 0x1);
        byte(call, r[16].uw[0] + 0x11) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = byte(call, r[17].uw[0] + 0x2);
        byte(call, r[16].uw[0] + 0x12) = static_cast<uint8_t>(r[2].uw[0]);
    L10c2b0:
        {
            const bool c = sd(r[4].ud[0]) <= 0;
            r[4].ud[0] = 0x290000;
            if (c)
                goto L10c2c0;
        }
        r[4].ud[0] = 0x297398;
        if (call.callGuest(8, 0x104698, 0x10c2c0)) // printf
            return;
    L10c2c0:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = 0x14;
        if (call.callGuest(8, 0x116b98, 0x10c2cc)) // sceSifWriteBackDCache
            return;
    L10c2cc:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x2a0000;
        r[17].ud[0] = 0x2a3980;
        r[4].ud[0] = 0x2a3c00;
        r[7].ud[0] = r[16].ud[0] + 0;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 9;
        r[6].ud[0] = 0 + 0;
        r[8].ud[0] = 0x14;
        r[9].ud[0] = r[17].ud[0] + 0;
        r[10].ud[0] = 4;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x10c300)) // sceSifCallRpc
            return;
    L10c300:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x270));
            goto L10c31c;
        }
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = sx(word(call, 0x250280));
        if (call.callGuest(8, 0x114340, 0x10c314)) // SignalSema
            return;
    L10c314:
        r[2].ud[0] = 0 + 0;
        goto L10c348;
    L10c31c:
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[4].ud[0] = 0x290000;
            if (c)
                goto L10c32c;
        }
        r[4].ud[0] = 0x297108;
        if (call.callGuest(8, 0x104698, 0x10c32c)) // printf
            return;
    L10c32c:
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = 0x20000000;
        r[2].ud[0] = r[17].ud[0] | r[2].ud[0];
        r[4].ud[0] = sx(word(call, 0x250280));
        r[16].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, 0x114340, 0x10c344)) // SignalSema
            return;
    L10c344:
        r[2].ud[0] = r[16].ud[0] + 0;
    L10c348:
        r[31].ud[0] = dword(call, call.sp() + 0x80);
        r[22].ud[0] = dword(call, call.sp() + 0x70);
        r[21].ud[0] = dword(call, call.sp() + 0x60);
        r[20].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x10c210, 0x10c250, 0x10c278, 0x10c2c0, 0x10c2cc, 0x10c300, 0x10c314, 0x10c32c, 0x10c344);

    // memclr(): a leaf (no calls).
    DC_ROUTINE(0x10c370, "memclr", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x10c380: goto L10c380;
        default: break;
        }
        {
            const bool c = r[5].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] - 0x1);
            if (c)
                goto L10c39c;
        }
        r[3].ud[0] = sx(0xffffffff);
    L10c380:
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        if (r[2].ud[0] != r[3].ud[0])
        {
            if (call.checkpoint(32, 0x10c380))
                return;
            goto L10c380;
        }
    L10c39c:
        return;
    }
    DC_RESUMES(0x10c370, 0x10c380);

    // sceDmaDebug(): a leaf (no calls).
    DC_ROUTINE(0x10c4b0, "sceDmaDebug", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x2502f8));
        word(call, 0x2502f8) = r[4].uw[0];
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x10c4c0);
    }

    // sceDmaSendM(): a leaf (no calls).
    DC_ROUTINE(0x10cc48, "sceDmaSendM", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = sx(0x2973c8); bozo_tail_call(call.ram, call.ctx, call.rt, 0x104698); return;
    }

    // sceDmaSyncN(): it calls printf.
    DC_ROUTINE(0x10cdf0, "sceDmaSyncN", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10ce04: goto L10ce04;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = 0x290000;
        dword(call, call.sp()) = r[31].ud[0];
        r[4].ud[0] = 0x2973f0;
        if (call.callGuest(8, 0x104698, 0x10ce04)) // printf
            return;
    L10ce04:
        r[31].ud[0] = dword(call, call.sp());
        r[2].ud[0] = 0 + 0;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x10cdf0, 0x10ce04);

    // sceDmaLastSyncTime(): a leaf (no calls).
    DC_ROUTINE(0x10ce18, "sceDmaLastSyncTime", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[4].ud[0] = 0x290000;
        r[4].ud[0] = sx(0x297418); bozo_tail_call(call.ram, call.ctx, call.rt, 0x104698); return;
    }

    // sceDmaCallback(): it calls printf.
    DC_ROUTINE(0x10ce68, "sceDmaCallback", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x10ce7c: goto L10ce7c;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = 0x290000;
        dword(call, call.sp()) = r[31].ud[0];
        r[4].ud[0] = 0x297448;
        if (call.callGuest(8, 0x104698, 0x10ce7c)) // printf
            return;
    L10ce7c:
        r[31].ud[0] = dword(call, call.sp());
        r[2].ud[0] = 0 + 0;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x10ce68, 0x10ce7c);

    // sceGsGetGParam(): a leaf (no calls).
    DC_ROUTINE(0x1123c0, "sceGsGetGParam", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = 0x250990;
        return;
    }

    // sceGszbufaddr(): it calls sceGsGetGParam.
    DC_ROUTINE(0x112768, "sceGszbufaddr", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x112798: goto L112798;
        default: break;
        }
        call.open(0x40, saves);
        r[6].ud[0] = sx(r[6].uw[0] << 16);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = sx(r[4].uw[0] << 16);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[16].ud[0] = sx(r[5].uw[0] << 16);
        r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 16));
        r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 16));
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[18].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 16));
        if (call.callGuest(8, 0x1123c0, 0x112798)) // sceGsGetGParam
            return;
    L112798:
        r[3].ud[0] = sx(r[16].uw[0] + 0x3f);
        r[5].ud[0] = r[2].ud[0] + 0;
        r[4].ud[0] = sx(0xffffffff);
        r[16].ud[0] = sx(r[16].uw[0] + 0x7e);
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        r[17].ud[0] = r[17].ud[0] & 0x2;
        if (r[2].ud[0] != 0) r[16].ud[0] = r[3].ud[0];
        {
            const bool c = r[17].ud[0] == 0;
            r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 6));
            if (c)
                goto L1127d4;
        }
        r[2].ud[0] = sx(r[18].uw[0] + 0x3f);
        r[3].ud[0] = sx(r[18].uw[0] + 0x7e);
        r[4].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[4].ud[0] != 0) r[3].ud[0] = r[2].ud[0];
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 6));
        goto L1127e8;
    L1127d4:
        r[2].ud[0] = sx(r[18].uw[0] + 0x1f);
        r[3].ud[0] = sx(r[18].uw[0] + 0x3e);
        r[4].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[4].ud[0] != 0) r[3].ud[0] = r[2].ud[0];
        r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 5));
    L1127e8:
        r[2].ud[0] = dword(call, r[5].uw[0]);
        r[3].ud[0] = 0xffff;
        r[3].ud[0] = r[3].ud[0] << 32;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[4].ud[0] = 1;
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        {
            const bool c = r[2].ud[0] != r[4].ud[0];
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[6].uw[0]);
            if (c)
                goto L112810;
        }
        r[2].ud[0] = sx(r[2].uw[0] << 16);
        goto L112814;
    L112810:
        r[2].ud[0] = sx(r[2].uw[0] << 17);
    L112814:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 16));
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x112830);
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x112768, 0x112798);

    // sceGsSwapDBuff(): it calls sceGsPutDispEnv, sceGsPutDrawEnv.
    DC_ROUTINE(0x112ea0, "sceGsSwapDBuff", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x112ec8: goto L112ec8;
        case 0x112ed8: goto L112ed8;
        case 0x112ee8: goto L112ee8;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[5].ud[0] & 0x1;
        r[4].ud[0] = 0x28;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[4].uw[0]);
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        if (call.callGuest(8, 0x1126a8, 0x112ec8)) // sceGsPutDispEnv
            return;
    L112ec8:
        if (r[16].ud[0] == 0)
            goto L112ee0;
        r[4].ud[0] = sx(r[17].uw[0] + 0x140);
        if (call.callGuest(8, 0x112b20, 0x112ed8)) // sceGsPutDrawEnv
            return;
    L112ed8:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        goto L112eec;
    L112ee0:
        r[4].ud[0] = sx(r[17].uw[0] + 0x50);
        if (call.callGuest(8, 0x112b20, 0x112ee8)) // sceGsPutDrawEnv
            return;
    L112ee8:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
    L112eec:
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x112ea0, 0x112ec8, 0x112ed8, 0x112ee8);

    // sceSifStopDma(): a leaf (no calls).
    DC_ROUTINE(0x1145f0, "sceSifStopDma", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x6b;
        call.ctx->pc = 0x1145f4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // isceSifSetDma(): a leaf (no calls).
    DC_ROUTINE(0x1146f0, "isceSifSetDma", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffff89);
        call.ctx->pc = 0x1146f4; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x114700);
    }

    // sceSifSetReg(): a leaf (no calls).
    DC_ROUTINE(0x114720, "sceSifSetReg", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x79;
        call.ctx->pc = 0x114724; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // sceSifGetReg(): a leaf (no calls).
    DC_ROUTINE(0x114730, "sceSifGetReg", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x7a;
        call.ctx->pc = 0x114734; bozo_syscall(call.ram, call.ctx, call.rt, 0x0);
        return;
    }

    // sceResetttyinit(): a leaf (no calls).
    DC_ROUTINE(0x114790, "sceResetttyinit", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x250000;
        word(call, 0x2509e0) = 0;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x1159e8); // sceTtyInit, a tail call (it returns to the caller)
        return;
    }

    // write(): it calls sceTtyInit, sceTtyWrite.
    DC_ROUTINE(0x114840, "write", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114880: goto L114880;
        case 0x114898: goto L114898;
        default: break;
        }
        call.open(0x40, saves);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[4].ud[0] = r[4].ud[0] < 0x2 ? 1 : 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        {
            const bool c = r[4].ud[0] == 0;
            dword(call, call.sp()) = r[16].ud[0];
            if (c)
                goto L1148a0;
        }
        r[16].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x2509e0));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L114890;
        }
        if (call.callGuest(8, 0x1159e8, 0x114880)) // sceTtyInit
            return;
    L114880:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
                goto L1148a0;
        }
        word(call, r[16].uw[0] + 0x9e0) = r[2].uw[0];
        r[4].ud[0] = r[17].ud[0] + 0;
    L114890:
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x1157c8, 0x114898)) // sceTtyWrite
            return;
    L114898:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        goto L1148a8;
    L1148a0:
        r[2].ud[0] = sx(0xffffffff);
        r[31].ud[0] = dword(call, call.sp() + 0x30);
    L1148a8:
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x114840, 0x114880, 0x114898);

    // read(): it calls sceTtyInit, sceTtyRead.
    DC_ROUTINE(0x1148c0, "read", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1148f8: goto L1148f8;
        case 0x114910: goto L114910;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        {
            const bool c = r[4].ud[0] != 0;
            dword(call, call.sp()) = r[16].ud[0];
            if (c)
                goto L114918;
        }
        r[16].ud[0] = 0x250000;
        r[2].ud[0] = sx(word(call, 0x2509e0));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[17].ud[0] + 0;
            if (c)
                goto L114908;
        }
        if (call.callGuest(8, 0x1159e8, 0x1148f8)) // sceTtyInit
            return;
    L1148f8:
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 1;
            if (c)
                goto L114918;
        }
        word(call, r[16].uw[0] + 0x9e0) = r[2].uw[0];
        r[4].ud[0] = r[17].ud[0] + 0;
    L114908:
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x115918, 0x114910)) // sceTtyRead
            return;
    L114910:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        goto L114920;
    L114918:
        r[2].ud[0] = sx(0xffffffff);
        r[31].ud[0] = dword(call, call.sp() + 0x30);
    L114920:
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1148c0, 0x1148f8, 0x114910);

    // open(): it calls __errno.
    DC_ROUTINE(0x114938, "open", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114948: goto L114948;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x101760, 0x114948)) // __errno
            return;
    L114948:
        r[3].ud[0] = 5;
        r[31].ud[0] = dword(call, call.sp());
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(0xffffffff);
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x114938, 0x114948);

    // close(): a leaf (no calls).
    DC_ROUTINE(0x114960, "close", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(0xffffffff);
        return;
    }

    // lseek(): a leaf (no calls).
    DC_ROUTINE(0x114970, "lseek", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(0xffffffff);
        return;
    }

    // fstat(): a leaf (no calls).
    DC_ROUTINE(0x114a28, "fstat", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2000;
        dword(call, r[5].uw[0] + 0x48) = 0;
        word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
        r[2].ud[0] = 0 + 0;
        return;
    }

    // getpid(): a leaf (no calls).
    DC_ROUTINE(0x114a40, "getpid", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        return;
    }

    // stat(): it calls __errno.
    DC_ROUTINE(0x114a70, "stat", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x114a80: goto L114a80;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        if (call.callGuest(8, 0x101760, 0x114a80)) // __errno
            return;
    L114a80:
        r[3].ud[0] = 5;
        r[31].ud[0] = dword(call, call.sp());
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(0xffffffff);
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x114a70, 0x114a80);

    // _sceSDC(): a leaf (no calls).
    DC_ROUTINE(0x114b30, "_sceSDC", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x114b40: goto L114b40;
        default: break;
        }
        r[7].ud[0] = 0xffffffffffff0000ull;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = r[7].ud[0] | 0xf000;
    L114b40:
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x114b4c, bozo_cop0_read(call.ctx, call.rt, 28)));
        r[2].ud[0] = r[2].ud[0] & r[7].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[3].ud[0] = r[5].ud[0] < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L114b7c;
        if (r[3].ud[0] != 0)
            goto L114b7c;
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
    L114b7c:
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x114b88, bozo_cop0_read(call.ctx, call.rt, 28)));
        r[2].ud[0] = r[2].ud[0] & r[7].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[3].ud[0] = r[5].ud[0] < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L114bb8;
        if (r[3].ud[0] != 0)
            goto L114bb8;
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
    L114bb8:
        /* no caches, no pipeline to drain */
        r[6].ud[0] = sx(r[6].uw[0] + 0x40);
        r[2].ud[0] = sd(r[6].ud[0]) < 4096 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x114b40))
                return;
            goto L114b40;
        }
        return;
    }
    DC_RESUMES(0x114b30, 0x114b40);

    // _sceIDC(): a leaf (no calls).
    DC_ROUTINE(0x114c68, "_sceIDC", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x114c78: goto L114c78;
        default: break;
        }
        r[7].ud[0] = 0xffffffffffff0000ull;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = r[7].ud[0] | 0xf000;
    L114c78:
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x114c84, bozo_cop0_read(call.ctx, call.rt, 28)));
        r[2].ud[0] = r[2].ud[0] & r[7].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[3].ud[0] = r[5].ud[0] < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L114cb4;
        if (r[3].ud[0] != 0)
            goto L114cb4;
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
    L114cb4:
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x114cc0, bozo_cop0_read(call.ctx, call.rt, 28)));
        r[2].ud[0] = r[2].ud[0] & r[7].ud[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[3].ud[0] = r[5].ud[0] < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] < r[4].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L114cf0;
        if (r[3].ud[0] != 0)
            goto L114cf0;
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
        /* no caches, no pipeline to drain */
    L114cf0:
        /* no caches, no pipeline to drain */
        r[6].ud[0] = sx(r[6].uw[0] + 0x40);
        r[2].ud[0] = sd(r[6].ud[0]) < 4096 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x114c78))
                return;
            goto L114c78;
        }
        return;
    }
    DC_RESUMES(0x114c68, 0x114c78);

    // _printf(): it calls __moddi3, __divdi3, __umoddi3, __udivdi3, fptodp, printfloat.
    DC_ROUTINE(0x115e88, "_printf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x115ed0: goto L115ed0;
        case 0x115f68: goto L115f68;
        case 0x115ed8: goto L115ed8;
        case 0x115ed4: goto L115ed4;
        case 0x115f94: goto L115f94;
        case 0x115ff8: goto L115ff8;
        case 0x11604c: goto L11604c;
        case 0x116038: goto L116038;
        case 0x1160b0: goto L1160b0;
        case 0x11610c: goto L11610c;
        case 0x1160f8: goto L1160f8;
        case 0x116180: goto L116180;
        case 0x116198: goto L116198;
        case 0x1161b4: goto L1161b4;
        case 0x116190: goto L116190;
        case 0x1161fc: goto L1161fc;
        case 0x1161e8: goto L1161e8;
        case 0x116270: goto L116270;
        case 0x11628c: goto L11628c;
        case 0x116268: goto L116268;
        case 0x1162cc: goto L1162cc;
        case 0x1162b8: goto L1162b8;
        case 0x11630c: goto L11630c;
        case 0x11631c: goto L11631c;
        case 0x116324: goto L116324;
        case 0x116354: goto L116354;
        case 0x116360: goto L116360;
        case 0x11636c: goto L11636c;
        case 0x116378: goto L116378;
        case 0x116384: goto L116384;
        case 0x116390: goto L116390;
        case 0x1163bc: goto L1163bc;
        case 0x1163a8: goto L1163a8;
        case 0x1163f0: goto L1163f0;
        case 0x116408: goto L116408;
        case 0x115eb8: goto L115eb8;
        default: break;
        }
        call.open(0x90, saves);
        dword(call, call.sp() + 0x50) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[19].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x80) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[21].ud[0];
        dword(call, call.sp() + 0x60) = r[20].ud[0];
        dword(call, call.sp() + 0x40) = r[18].ud[0];
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        goto L116420;
    L115eb8:
        r[2].ud[0] = sx(r[3].uw[0] << 24);
        r[20].ud[0] = 0 + 0;
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 24));
        r[2].ud[0] = 0x25;
        {
            const bool c = r[4].ud[0] != r[2].ud[0];
            r[7].ud[0] = 0 + 0;
            if (c)
                goto L1163f8;
        }
    L115ed0:
        r[18].ud[0] = sx(r[16].uw[0] + 0x1);
    L115ed4:
        r[16].ud[0] = r[18].ud[0] + 0;
    L115ed8:
        r[2].ud[0] = byte(call, r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - 0x30);
        r[2].ud[0] = sx(r[2].uw[0] << 24);
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 24));
        r[3].ud[0] = r[4].ud[0] < 0x49 ? 1 : 0;
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 0x290000;
            if (c)
                goto L116410;
        }
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x297f40;
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        switch (r[4].uw[0]) // a jump table
        {
        case 0x115f0c: goto L115f0c;
        case 0x116418: goto L116418;
        case 0x1163d0: goto L1163d0;
        case 0x116120: goto L116120;
        case 0x1162e0: goto L1162e0;
        case 0x115f9c: goto L115f9c;
        case 0x115f90: goto L115f90;
        case 0x115fa4: goto L115fa4;
        case 0x11632c: goto L11632c;
        case 0x116210: goto L116210;
        case 0x116060: goto L116060;
        default: break;
        }
        call.tailCall(r[4].uw[0]); // not a case of the table: dispatched (bozo_call_indirect)
        return;
    L115f0c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0x1)));
        r[5].ud[0] = sx(r[3].uw[0] - 0x30);
        r[2].ud[0] = r[5].ud[0] & 0xff;
        r[2].ud[0] = r[2].ud[0] < 0xa ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0] + 0x2)));
            if (c)
                goto L115f94;
        }
        r[2].ud[0] = sx(r[6].uw[0] - 0x30);
        r[2].ud[0] = r[2].ud[0] < 0xa ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = 0xa;
            if (c)
                goto L115f54;
        }
        r[4].ud[0] = 0x1f;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[16].ud[0] = sx(r[18].uw[0] + 0x2);
        r[3].ud[0] = sx(r[3].uw[0] - 0x30);
        r[5].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[2].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] == 0) r[5].ud[0] = r[4].ud[0];
        goto L115f58;
    L115f54:
        r[16].ud[0] = sx(r[18].uw[0] + 0x1);
    L115f58:
        r[2].ud[0] = sx(call.sp() + 0x1f);
        {
            const bool c = sd(r[5].ud[0]) <= 0;
            r[20].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x115ed0))
                    return;
                goto L115ed0;
            }
        }
        r[18].ud[0] = sx(r[16].uw[0] + 0x1);
    L115f68:
        r[2].ud[0] = 0x1f;
        r[4].ud[0] = 0x30;
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(call.sp() + r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x115f68))
                return;
            goto L115f68;
        }
        r[16].ud[0] = r[18].ud[0] + 0;
        if (call.checkpoint(32, 0x115ed8))
            return;
        goto L115ed8;
    L115f90:
        r[7].ud[0] = 0x6c;
    L115f94:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        if (call.checkpoint(32, 0x115ed4))
            return;
        goto L115ed4;
    L115f9c:
        r[7].ud[0] = 0x68;
        if (call.checkpoint(32, 0x115f94))
            return;
        goto L115f94;
    L115fa4:
        r[2].ud[0] = 0x6c;
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x68;
            if (c)
                goto L115fbc;
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x8);
        r[17].ud[0] = dword(call, r[19].uw[0] - 0x8);
        goto L115fd0;
    L115fbc:
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[19].ud[0] = sx(r[19].uw[0] + 0x8);
            if (c)
                goto L115fcc;
        }
        r[17].ud[0] = half(call, r[19].uw[0] - 0x8);
        goto L115fd0;
    L115fcc:
        r[17].ud[0] = word(call, r[19].uw[0] - 0x8);
    L115fd0:
        r[16].ud[0] = sx(call.sp() + 0x1f);
        {
            const bool c = r[17].ud[0] != 0;
            byte(call, call.sp() + 0x1f) = static_cast<uint8_t>(0);
            if (c)
                goto L115ff0;
        }
        r[2].ud[0] = 0x30;
        r[16].ud[0] = sx(call.sp() + 0x1e);
        byte(call, call.sp() + 0x1e) = static_cast<uint8_t>(r[2].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        goto L116018;
    L115ff0:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L115ff8:
        r[2].ud[0] = r[17].ud[0] & 0x7;
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        r[2].ud[0] = r[2].ud[0] + 0x30;
        r[17].ud[0] = r[17].ud[0] >> 3;
        r[2].ud[0] = r[2].ud[0] & 0xff;
        byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        if (r[17].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x115ff8))
                return;
            goto L115ff8;
        }
    L116018:
        {
            const bool c = r[20].ud[0] == 0;
            r[2].ud[0] = r[20].ud[0] < r[16].ud[0] ? 1 : 0;
            if (c)
                goto L116024;
        }
        if (r[2].ud[0] != 0) r[16].ud[0] = r[20].ud[0];
    L116024:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
                goto L11641c;
        }
        r[21].ud[0] = 0x250000;
    L116038:
        r[4].ud[0] = sx(r[4].uw[0] << 24);
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 24));
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.callGuest(8, r[2].uw[0], 0x11604c))
            return;
    L11604c:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x116038))
                    return;
                goto L116038;
            }
        }
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L116060:
        r[2].ud[0] = 0x6c;
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x68;
            if (c)
                goto L116078;
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x8);
        r[17].ud[0] = dword(call, r[19].uw[0] - 0x8);
        goto L11608c;
    L116078:
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[19].ud[0] = sx(r[19].uw[0] + 0x8);
            if (c)
                goto L116088;
        }
        r[17].ud[0] = half(call, r[19].uw[0] - 0x8);
        goto L11608c;
    L116088:
        r[17].ud[0] = word(call, r[19].uw[0] - 0x8);
    L11608c:
        r[16].ud[0] = sx(call.sp() + 0x1f);
        {
            const bool c = r[17].ud[0] != 0;
            byte(call, call.sp() + 0x1f) = static_cast<uint8_t>(0);
            if (c)
                goto L1160ac;
        }
        r[2].ud[0] = 0x30;
        r[16].ud[0] = sx(call.sp() + 0x1e);
        byte(call, call.sp() + 0x1e) = static_cast<uint8_t>(r[2].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        goto L1160d8;
    L1160ac:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1160b0:
        r[3].ud[0] = r[17].ud[0] & 0xf;
        r[2].ud[0] = r[3].ud[0] < 0xa ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = r[3].ud[0] + 0x30;
            if (c)
                goto L1160c4;
        }
        r[2].ud[0] = r[3].ud[0] + 0x57;
    L1160c4:
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[17].ud[0] = r[17].ud[0] >> 4;
        {
            const bool c = r[17].ud[0] != 0;
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x1160b0))
                    return;
                goto L1160b0;
            }
        }
    L1160d8:
        {
            const bool c = r[20].ud[0] == 0;
            r[2].ud[0] = r[20].ud[0] < r[16].ud[0] ? 1 : 0;
            if (c)
                goto L1160e4;
        }
        if (r[2].ud[0] != 0) r[16].ud[0] = r[20].ud[0];
    L1160e4:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
                goto L11641c;
        }
        r[21].ud[0] = 0x250000;
    L1160f8:
        r[4].ud[0] = sx(r[4].uw[0] << 24);
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 24));
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.callGuest(8, r[2].uw[0], 0x11610c))
            return;
    L11610c:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x1160f8))
                    return;
                goto L1160f8;
            }
        }
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L116120:
        r[2].ud[0] = 0x6c;
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x68;
            if (c)
                goto L116138;
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x8);
        r[17].ud[0] = dword(call, r[19].uw[0] - 0x8);
        goto L11614c;
    L116138:
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[19].ud[0] = sx(r[19].uw[0] + 0x8);
            if (c)
                goto L116148;
        }
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] - 0x8)));
        goto L11614c;
    L116148:
        r[17].ud[0] = sx(word(call, r[19].uw[0] - 0x8));
    L11614c:
        r[16].ud[0] = sx(call.sp() + 0x1f);
        {
            const bool c = r[17].ud[0] != 0;
            byte(call, call.sp() + 0x1f) = static_cast<uint8_t>(0);
            if (c)
                goto L116168;
        }
        r[2].ud[0] = 0x30;
        r[16].ud[0] = sx(call.sp() + 0x1e);
        byte(call, call.sp() + 0x1e) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1161c8;
    L116168:
        {
            const bool c = sd(r[17].ud[0]) >= 0;
            r[21].ud[0] = 0x250000;
            if (c)
                goto L116180;
        }
        r[17].ud[0] = 0 - r[17].ud[0];
        r[2].ud[0] = sx(word(call, 0x2509f4));
        r[4].ud[0] = 0x2d;
        if (call.callGuest(8, r[2].uw[0], 0x116180))
            return;
    L116180:
        {
            const bool c = r[17].ud[0] == 0;
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            if (c)
                goto L1161cc;
        }
        r[4].ud[0] = r[17].ud[0] + 0;
    L116190:
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x10e7d0, 0x116198)) // __moddi3
            return;
    L116198:
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        r[2].ud[0] = r[2].ud[0] + 0x30;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[5].ud[0] = 0xa;
        byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x10ce90, 0x1161b4)) // __divdi3
            return;
    L1161b4:
        r[17].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[17].ud[0] != 0;
            r[4].ud[0] = r[17].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x116190))
                    return;
                goto L116190;
            }
        }
        goto L1161cc;
    L1161c8:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1161cc:
        {
            const bool c = r[20].ud[0] == 0;
            r[2].ud[0] = r[20].ud[0] < r[16].ud[0] ? 1 : 0;
            if (c)
                goto L1161d8;
        }
        if (r[2].ud[0] != 0) r[16].ud[0] = r[20].ud[0];
    L1161d8:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
                goto L11641c;
        }
        r[21].ud[0] = 0x250000;
    L1161e8:
        r[4].ud[0] = sx(r[4].uw[0] << 24);
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 24));
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.callGuest(8, r[2].uw[0], 0x1161fc))
            return;
    L1161fc:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x1161e8))
                    return;
                goto L1161e8;
            }
        }
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L116210:
        r[2].ud[0] = 0x6c;
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[2].ud[0] = 0x68;
            if (c)
                goto L116228;
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x8);
        r[17].ud[0] = dword(call, r[19].uw[0] - 0x8);
        goto L11623c;
    L116228:
        {
            const bool c = r[7].ud[0] != r[2].ud[0];
            r[19].ud[0] = sx(r[19].uw[0] + 0x8);
            if (c)
                goto L116238;
        }
        r[17].ud[0] = half(call, r[19].uw[0] - 0x8);
        goto L11623c;
    L116238:
        r[17].ud[0] = word(call, r[19].uw[0] - 0x8);
    L11623c:
        r[16].ud[0] = sx(call.sp() + 0x1f);
        {
            const bool c = r[17].ud[0] != 0;
            byte(call, call.sp() + 0x1f) = static_cast<uint8_t>(0);
            if (c)
                goto L11625c;
        }
        r[2].ud[0] = 0x30;
        r[16].ud[0] = sx(call.sp() + 0x1e);
        byte(call, call.sp() + 0x1e) = static_cast<uint8_t>(r[2].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        goto L116298;
    L11625c:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[4].ud[0] = r[17].ud[0] + 0;
    L116268:
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x10f468, 0x116270)) // __umoddi3
            return;
    L116270:
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        r[2].ud[0] = r[2].ud[0] + 0x30;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] & 0xff;
        r[5].ud[0] = 0xa;
        byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x10ee98, 0x11628c)) // __udivdi3
            return;
    L11628c:
        r[17].ud[0] = r[2].ud[0] + 0;
        {
            const bool c = r[17].ud[0] != 0;
            r[4].ud[0] = r[17].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x116268))
                    return;
                goto L116268;
            }
        }
    L116298:
        {
            const bool c = r[20].ud[0] == 0;
            r[2].ud[0] = r[20].ud[0] < r[16].ud[0] ? 1 : 0;
            if (c)
                goto L1162a4;
        }
        if (r[2].ud[0] != 0) r[16].ud[0] = r[20].ud[0];
    L1162a4:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] == 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
                goto L11641c;
        }
        r[21].ud[0] = 0x250000;
    L1162b8:
        r[4].ud[0] = sx(r[4].uw[0] << 24);
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 24));
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.callGuest(8, r[2].uw[0], 0x1162cc))
            return;
    L1162cc:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = byte(call, r[16].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x1162b8))
                    return;
                goto L1162b8;
            }
        }
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L1162e0:
        r[19].ud[0] = sx(r[19].uw[0] + 0x8);
        f[0] = 0;
        f[12] = word(call, r[19].uw[0] - 0x8);
        {
            const bool c = bozo::ps2f::eq(f[12], f[0]);
            call.leaveCondition(c);
            r[21].ud[0] = 0x250000;
            if (!c)
                goto L116314;
        }
        r[4].ud[0] = 0x30;
        r[2].ud[0] = sx(word(call, 0x2509f4));
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        if (call.callGuest(8, r[2].uw[0], 0x11630c))
            return;
    L11630c:
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L116314:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        if (call.callGuest(8, 0x111240, 0x11631c)) // fptodp
            return;
    L11631c:
        r[4].ud[0] = r[2].ud[0] + 0;
        if (call.callGuest(8, 0x115d20, 0x116324)) // printfloat
            return;
    L116324:
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L11632c:
        r[19].ud[0] = sx(r[19].uw[0] + 0x8);
        r[3].ud[0] = sx(word(call, r[19].uw[0] - 0x8));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = byte(call, r[3].uw[0]);
            if (c)
                goto L116398;
        }
        r[21].ud[0] = 0x250000;
        r[4].ud[0] = 0x28;
        r[2].ud[0] = sx(word(call, 0x2509f4));
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        if (call.callGuest(8, r[2].uw[0], 0x116354))
            return;
    L116354:
        r[3].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = 0x6e;
        if (call.callGuest(8, r[3].uw[0], 0x116360))
            return;
    L116360:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = 0x75;
        if (call.callGuest(8, r[2].uw[0], 0x11636c))
            return;
    L11636c:
        r[3].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = 0x6c;
        if (call.callGuest(8, r[3].uw[0], 0x116378))
            return;
    L116378:
        r[2].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = 0x6c;
        if (call.callGuest(8, r[2].uw[0], 0x116384))
            return;
    L116384:
        r[3].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = 0x29;
        if (call.callGuest(8, r[3].uw[0], 0x116390))
            return;
    L116390:
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L116398:
        r[16].ud[0] = r[3].ud[0] + 0;
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[21].ud[0] = 0x250000;
    L1163a8:
        r[4].ud[0] = sx(r[4].uw[0] << 24);
        r[3].ud[0] = sx(word(call, r[21].uw[0] + 0x9f4));
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 24));
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.callGuest(8, r[3].uw[0], 0x1163bc))
            return;
    L1163bc:
        r[2].ud[0] = byte(call, r[16].uw[0]);
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[2].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x1163a8))
                    return;
                goto L1163a8;
            }
        }
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L1163d0:
        r[19].ud[0] = sx(r[19].uw[0] + 0x8);
        r[21].ud[0] = 0x250000;
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0] - 0x8)));
        r[2].ud[0] = sx(word(call, 0x2509f4));
        r[4].ud[0] = r[17].ud[0] << 32;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 32);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        if (call.callGuest(8, r[2].uw[0], 0x1163f0))
            return;
    L1163f0:
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L1163f8:
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(word(call, 0x2509f4));
        r[18].ud[0] = sx(r[16].uw[0] + 0x1);
        if (call.callGuest(8, r[3].uw[0], 0x116408))
            return;
    L116408:
        r[16].ud[0] = r[18].ud[0] + 0;
        goto L116420;
    L116410:
        r[18].ud[0] = sx(r[16].uw[0] + 0x1);
        goto L11641c;
    L116418:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L11641c:
        r[16].ud[0] = r[18].ud[0] + 0;
    L116420:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        {
            const bool c = r[2].ud[0] != 0;
            r[3].ud[0] = byte(call, r[16].uw[0]);
            if (c)
            {
                if (call.checkpoint(32, 0x115eb8))
                    return;
                goto L115eb8;
            }
        }
        r[31].ud[0] = dword(call, call.sp() + 0x80);
        r[21].ud[0] = dword(call, call.sp() + 0x70);
        r[20].ud[0] = dword(call, call.sp() + 0x60);
        r[19].ud[0] = dword(call, call.sp() + 0x50);
        r[18].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x115e88, 0x115ed0, 0x115f68, 0x115ed8, 0x115ed4, 0x115f94, 0x115ff8, 0x11604c, 0x116038, 0x1160b0,
               0x11610c, 0x1160f8, 0x116180, 0x116198, 0x1161b4, 0x116190, 0x1161fc, 0x1161e8, 0x116270, 0x11628c,
               0x116268, 0x1162cc, 0x1162b8, 0x11630c, 0x11631c, 0x116324, 0x116354, 0x116360, 0x11636c, 0x116378,
               0x116384, 0x116390, 0x1163bc, 0x1163a8, 0x1163f0, 0x116408, 0x115eb8);

    // sceSifGetDataTable(): a leaf (no calls).
    DC_ROUTINE(0x116550, "sceSifGetDataTable", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2a0000;
        r[2].ud[0] = 0x2a5918;
        return;
    }

    // sceSifSetCmdBuffer(): a leaf (no calls).
    DC_ROUTINE(0x116838, "sceSifSetCmdBuffer", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x2a5918;
        r[2].ud[0] = sx(word(call, 0x2a592c));
        word(call, 0x2a5930) = r[5].uw[0];
        word(call, 0x2a592c) = r[4].uw[0];
        return;
    }

    // sceSifSetSysCmdBuffer(): a leaf (no calls).
    DC_ROUTINE(0x116850, "sceSifSetSysCmdBuffer", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x2a5918;
        r[2].ud[0] = sx(word(call, 0x2a5924));
        word(call, 0x2a5928) = r[5].uw[0];
        word(call, 0x2a5924) = r[4].uw[0];
        return;
    }

    // sceSifAddCmdHandler(): a leaf (no calls).
    DC_ROUTINE(0x116868, "sceSifAddCmdHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        {
            const bool c = sd(r[4].ud[0]) >= 0;
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            if (c)
                goto L11687c;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(word(call, 0x2a5924));
        goto L116884;
    L11687c:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(word(call, 0x2a592c));
    L116884:
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0x4) = r[6].uw[0];
        word(call, r[3].uw[0]) = r[5].uw[0];
        return;
    }

    // sceSifRemoveCmdHandler(): a leaf (no calls).
    DC_ROUTINE(0x116898, "sceSifRemoveCmdHandler", leaf, v0)
    {
        auto &r = call.ctx->r;
        {
            const bool c = sd(r[4].ud[0]) >= 0;
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            if (c)
                goto L1168ac;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(word(call, 0x2a5924));
        goto L1168b4;
    L1168ac:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(word(call, 0x2a592c));
    L1168b4:
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        return;
    }

    // _sceSifSendCmd(): it calls sceSifWriteBackDCache, isceSifSetDma, sceSifSetDma.
    DC_ROUTINE(0x1168c0, "_sceSifSendCmd", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x116948: goto L116948;
        case 0x1169b0: goto L1169b0;
        case 0x1169c4: goto L1169c4;
        case 0x1169d4: goto L1169d4;
        default: break;
        }
        call.open(0x80, saves);
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        dword(call, call.sp() + 0x60) = r[20].ud[0];
        r[17].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[19].ud[0];
        r[20].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[2].ud[0] = sx(r[17].uw[0] - 0x10);
        r[19].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        dword(call, call.sp() + 0x40) = r[18].ud[0];
        r[16].ud[0] = r[6].ud[0] + 0;
        r[4].ud[0] = r[8].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] < 0x61 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = r[10].ud[0] + 0;
            if (c)
                goto L116908;
        }
        r[2].ud[0] = 0 + 0;
        goto L1169d4;
    L116908:
        {
            const bool c = sd(r[5].ud[0]) <= 0;
            r[18].ud[0] = 0 + 0;
            if (c)
                goto L116950;
        }
        r[2].ud[0] = byte(call, r[16].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 8);
        word(call, r[16].uw[0] + 0x4) = r[9].uw[0];
        r[18].ud[0] = 1;
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        word(call, call.sp()) = r[4].uw[0];
        word(call, r[16].uw[0]) = r[2].uw[0];
        r[3].ud[0] = r[19].ud[0] & 0x4;
        word(call, call.sp() + 0x4) = r[9].uw[0];
        word(call, call.sp() + 0x8) = r[5].uw[0];
        {
            const bool c = r[3].ud[0] == 0;
            word(call, call.sp() + 0xc) = 0;
            if (c)
                goto L11695c;
        }
        if (call.callGuest(8, 0x116b98, 0x116948)) // sceSifWriteBackDCache
            return;
    L116948:
        r[5].ud[0] = sx(r[18].uw[0] << 4);
        goto L116960;
    L116950:
        r[2].ud[0] = byte(call, r[16].uw[0]);
        word(call, r[16].uw[0] + 0x4) = 0;
        word(call, r[16].uw[0]) = r[2].uw[0];
    L11695c:
        r[5].ud[0] = sx(r[18].uw[0] << 4);
    L116960:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(word(call, 0x2a5920));
        r[3].ud[0] = sx(call.sp() + r[5].uw[0]);
        word(call, r[3].uw[0]) = r[16].uw[0];
        r[2].ud[0] = sx(call.sp() + 0x4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x8);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = r[17].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xc);
        r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        word(call, r[16].uw[0] + 0x8) = r[20].uw[0];
        byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[17].uw[0]);
        r[2].ud[0] = 0x44;
        word(call, r[4].uw[0]) = r[2].uw[0];
        r[5].ud[0] = r[17].ud[0] + 0;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        if (call.callGuest(8, 0x116b98, 0x1169b0)) // sceSifWriteBackDCache
            return;
    L1169b0:
        r[2].ud[0] = r[19].ud[0] & 0x1;
        {
            const bool c = r[2].ud[0] == 0;
            r[5].ud[0] = r[18].ud[0] + 0;
            if (c)
                goto L1169cc;
        }
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1146f0, 0x1169c4)) // isceSifSetDma
            return;
    L1169c4:
        r[31].ud[0] = dword(call, call.sp() + 0x70);
        goto L1169d8;
    L1169cc:
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1146e0, 0x1169d4)) // sceSifSetDma
            return;
    L1169d4:
        r[31].ud[0] = dword(call, call.sp() + 0x70);
    L1169d8:
        r[20].ud[0] = dword(call, call.sp() + 0x60);
        r[19].ud[0] = dword(call, call.sp() + 0x50);
        r[18].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1168c0, 0x116948, 0x1169b0, 0x1169c4, 0x1169d4);

    // sceSifSendCmd(): it calls _sceSifSendCmd.
    DC_ROUTINE(0x1169f8, "sceSifSendCmd", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x116a28: goto L116a28;
        default: break;
        }
        r[2].ud[0] = r[6].ud[0] + 0;
        r[3].ud[0] = r[7].ud[0] + 0;
        r[11].ud[0] = r[8].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[10].ud[0] = r[9].ud[0] + 0;
        r[6].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp()) = r[31].ud[0];
        r[7].ud[0] = r[2].ud[0] + 0;
        r[8].ud[0] = r[3].ud[0] + 0;
        r[9].ud[0] = r[11].ud[0] + 0;
        r[5].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1168c0, 0x116a28)) // _sceSifSendCmd
            return;
    L116a28:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x1169f8, 0x116a28);

    // _sceSifCmdIntrHdlr(): it calls isceSifSetDChain.
    DC_ROUTINE(0x116a78, "_sceSifCmdIntrHdlr", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x116ad0: goto L116ad0;
        case 0x116af4: goto L116af4;
        case 0x116b40: goto L116b40;
        case 0x116b7c: goto L116b7c;
        default: break;
        }
        call.open(0x90, saves);
        r[3].ud[0] = 0x2a0000;
        dword(call, call.sp() + 0x70) = r[16].ud[0];
        dword(call, call.sp() + 0x80) = r[31].ud[0];
        r[16].ud[0] = 0x2a5918;
        call.ctx->pc = 0x116a8c; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[7].ud[0] = sx(word(call, 0x2a5918));
        r[2].ud[0] = byte(call, r[7].uw[0]);
        r[5].ud[0] = r[2].ud[0] & 0xff;
        {
            const bool c = r[5].ud[0] == 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L116b88;
        }
        r[2].ud[0] = sx(r[5].uw[0] + 0xf);
        r[3].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[5].uw[0] + 0x1e);
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0) r[4].ud[0] = r[2].ud[0];
        r[6].ud[0] = r[7].ud[0] + 0;
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 4));
        byte(call, r[7].uw[0]) = static_cast<uint8_t>(0);
        {
            const bool c = sd(r[5].ud[0]) <= 0;
            r[4].ud[0] = r[5].ud[0] + 0;
            if (c)
                goto L116aec;
        }
        r[3].ud[0] = r[29].ud[0] + 0;
    L116ad0:
        lq(call.ram, r[6].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x10);
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x116ad0))
                return;
            goto L116ad0;
        }
    L116aec:
        if (call.callGuest(8, 0x114710, 0x116af4)) // isceSifSetDChain
            return;
    L116af4:
        r[3].ud[0] = sx(word(call, call.sp() + 0x8));
        if (sd(r[3].ud[0]) >= 0)
            goto L116b48;
        r[2].ud[0] = sx(word(call, call.sp() + 0x8));
        r[3].ud[0] = 0x7fff0000;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
        r[5].ud[0] = r[2].ud[0] & r[3].ud[0];
        r[4].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        {
            const bool c = r[4].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] << 3);
            if (c)
                goto L116b7c;
        }
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[6].ud[0] == 0)
            goto L116b7c;
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, r[6].uw[0], 0x116b40))
            return;
    L116b40:
        goto L116b7c;
    L116b48:
        r[5].ud[0] = sx(word(call, call.sp() + 0x8));
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x18));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] << 3);
            if (c)
                goto L116b7c;
        }
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[6].ud[0] == 0)
            goto L116b7c;
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, r[6].uw[0], 0x116b7c))
            return;
    L116b7c:
        /* no caches, no pipeline to drain */
        call.ctx->pc = 0x116b80; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = 0 + 0;
    L116b88:
        r[31].ud[0] = dword(call, call.sp() + 0x80);
        r[16].ud[0] = dword(call, call.sp() + 0x70);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x116b98);
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x116a78, 0x116ad0, 0x116af4, 0x116b40, 0x116b7c);

    // _sceRpcGetPacket(): a leaf (no calls).
    DC_ROUTINE(0x116e30, "_sceRpcGetPacket", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x116e40: goto L116e40;
        case 0x116e70: goto L116e70;
        default: break;
        }
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[5].ud[0] = 0x10000;
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
    L116e40:
        call.ctx->pc = 0x116e40; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x116e48, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[5].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x116e40))
                return;
            goto L116e40;
        }
        r[5].ud[0] = r[3].ud[0] + 0;
        {
            const bool c = sd(r[6].ud[0]) <= 0;
            r[3].ud[0] = 0 + 0;
            if (c)
                goto L116ec8;
        }
        r[7].ud[0] = 1;
    L116e70:
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x10));
        r[2].ud[0] = r[2].ud[0] & 0x1;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            goto L116ebc;
        }
        r[2].ud[0] = sx(r[3].uw[0] << 16);
        r[2].ud[0] = r[2].ud[0] | 0x5;
        word(call, r[5].uw[0] + 0x10) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + 0x1);
        {
            const bool c = r[3].ud[0] != r[7].ud[0];
            word(call, r[4].uw[0]) = r[3].uw[0];
            if (c)
                goto L116ea8;
        }
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        r[3].ud[0] = 1;
        word(call, r[4].uw[0]) = r[2].uw[0];
    L116ea8:
        word(call, r[5].uw[0] + 0x18) = r[3].uw[0];
        word(call, r[5].uw[0] + 0x14) = r[5].uw[0];
        call.ctx->pc = 0x116eb0; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = r[5].ud[0] + 0;
        return;
    L116ebc:
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x40);
            if (c)
            {
                if (call.checkpoint(32, 0x116e70))
                    return;
                goto L116e70;
            }
        }
    L116ec8:
        call.ctx->pc = 0x116ec8; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = 0 + 0;
        return;
    }
    DC_RESUMES(0x116e30, 0x116e40, 0x116e70);

    // _sceRpcFreePacket(): a leaf (no calls).
    DC_ROUTINE(0x116ed8, "_sceRpcFreePacket", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xfffe;
        word(call, r[4].uw[0] + 0x18) = 0;
        r[3].ud[0] = r[3].ud[0] & r[2].ud[0];
        word(call, r[4].uw[0] + 0x10) = r[3].uw[0];
        return;
    }

    // _sceRpcGetFPacket(): a leaf (no calls).
    DC_ROUTINE(0x116ef8, "_sceRpcGetFPacket", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x24));
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x18));
        bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x116f08;
            bozo_break(call.ram, call.ctx, call.rt, 0x7);
            goto L116f0c;
        }
    L116f0c:
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
        r[2].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        word(call, r[4].uw[0] + 0x24) = r[3].uw[0];
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        return;
    }

    // _sceRpcGetFPacket2(): it calls _sceRpcGetFPacket.
    DC_ROUTINE(0x116f28, "_sceRpcGetFPacket2", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x116f4c: goto L116f4c;
        default: break;
        }
        call.open(0x10, saves);
        {
            const bool c = sd(r[5].ud[0]) < 0;
            dword(call, call.sp()) = r[31].ud[0];
            if (c)
                goto L116f44;
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x20));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1c));
            goto L116f54;
        }
    L116f44:
        if (call.callGuest(8, 0x116ef8, 0x116f4c)) // _sceRpcGetFPacket
            return;
    L116f4c:
        r[31].ud[0] = dword(call, call.sp());
        goto L116f60;
    L116f54:
        r[2].ud[0] = sx(r[5].uw[0] << 6);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[31].ud[0] = dword(call, call.sp());
    L116f60:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x116f28, 0x116f4c);

    // sceSifSetRpcQueue(): a leaf (no calls).
    DC_ROUTINE(0x1176d8, "sceSifSetRpcQueue", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1176e0: goto L1176e0;
        case 0x117740: goto L117740;
        default: break;
        }
        r[3].ud[0] = 0x10000;
    L1176e0:
        call.ctx->pc = 0x1176e0; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x1176e8, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1176e0))
                return;
            goto L1176e0;
        }
        r[2].ud[0] = 0x2a0000;
        word(call, r[4].uw[0]) = r[5].uw[0];
        r[2].ud[0] = 0x2a72c0;
        word(call, r[4].uw[0] + 0x4) = 0;
        r[3].ud[0] = sx(word(call, 0x2a72e8));
        word(call, r[4].uw[0] + 0x8) = 0;
        word(call, r[4].uw[0] + 0xc) = 0;
        word(call, r[4].uw[0] + 0x10) = 0;
        {
            const bool c = r[3].ud[0] != 0;
            word(call, r[4].uw[0] + 0x14) = 0;
            if (c)
                goto L11772c;
        }
        word(call, 0x2a72e8) = r[4].uw[0];
        goto L117760;
    L11772c:
        r[5].ud[0] = r[3].ud[0] + 0;
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
        if (r[3].ud[0] == 0)
        {
            word(call, r[5].uw[0] + 0x14) = r[4].uw[0];
            goto L117760;
        }
    L117740:
        r[5].ud[0] = r[3].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
        r[3].ud[0] = r[2].ud[0] + 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x117740))
                return;
            goto L117740;
        }
        word(call, r[5].uw[0] + 0x14) = r[4].uw[0];
    L117760:
        call.ctx->pc = 0x117764; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        return;
    }
    DC_RESUMES(0x1176d8, 0x1176e0, 0x117740);

    // sceSifRegisterRpc(): a leaf (no calls).
    DC_ROUTINE(0x117768, "sceSifRegisterRpc", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x117770: goto L117770;
        case 0x1177d0: goto L1177d0;
        default: break;
        }
        r[3].ud[0] = 0x10000;
    L117770:
        call.ctx->pc = 0x117770; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x117778, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x117770))
                return;
            goto L117770;
        }
        word(call, r[4].uw[0] + 0x3c) = 0;
        word(call, r[4].uw[0] + 0x38) = 0;
        word(call, r[4].uw[0]) = r[5].uw[0];
        r[2].ud[0] = sx(word(call, r[10].uw[0] + 0x8));
        word(call, r[4].uw[0] + 0x4) = r[6].uw[0];
        word(call, r[4].uw[0] + 0x8) = r[7].uw[0];
        word(call, r[4].uw[0] + 0x10) = r[8].uw[0];
        word(call, r[4].uw[0] + 0x14) = r[9].uw[0];
        {
            const bool c = r[2].ud[0] != 0;
            word(call, r[4].uw[0] + 0x40) = r[10].uw[0];
            if (c)
                goto L1177bc;
        }
        word(call, r[10].uw[0] + 0x8) = r[4].uw[0];
        goto L1177f0;
    L1177bc:
        r[5].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x38));
        if (r[3].ud[0] == 0)
        {
            word(call, r[5].uw[0] + 0x38) = r[4].uw[0];
            goto L1177f0;
        }
    L1177d0:
        r[5].ud[0] = r[3].ud[0] + 0;
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x38));
        r[3].ud[0] = r[2].ud[0] + 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1177d0))
                return;
            goto L1177d0;
        }
        word(call, r[5].uw[0] + 0x38) = r[4].uw[0];
    L1177f0:
        call.ctx->pc = 0x1177f4; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        return;
    }
    DC_RESUMES(0x117768, 0x117770, 0x1177d0);

    // sceSifRemoveRpc(): a leaf (no calls).
    DC_ROUTINE(0x1177f8, "sceSifRemoveRpc", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x117800: goto L117800;
        case 0x117848: goto L117848;
        default: break;
        }
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        r[6].ud[0] = 0x10000;
    L117800:
        call.ctx->pc = 0x117800; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x117808, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[6].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x117800))
                return;
            goto L117800;
        }
        r[6].ud[0] = r[3].ud[0] + 0;
        if (r[6].ud[0] != r[4].ud[0])
            goto L117834;
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x38));
        word(call, r[5].uw[0] + 0x8) = r[2].uw[0];
        goto L117868;
    L117834:
        if (r[6].ud[0] == 0)
            goto L117868;
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x38));
        if (r[3].ud[0] == r[4].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x38));
            goto L117864;
        }
    L117848:
        r[6].ud[0] = r[3].ud[0] + 0;
        if (r[6].ud[0] == 0)
            goto L117868;
        r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x38));
        {
            const bool c = r[2].ud[0] != r[4].ud[0];
            r[3].ud[0] = r[2].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x117848))
                    return;
                goto L117848;
            }
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x38));
    L117864:
        word(call, r[6].uw[0] + 0x38) = r[2].uw[0];
    L117868:
        call.ctx->pc = 0x117868; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = r[6].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x1177f8, 0x117800, 0x117848);

    // sceSifRemoveRpcQueue(): a leaf (no calls).
    DC_ROUTINE(0x117878, "sceSifRemoveRpcQueue", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x117880: goto L117880;
        case 0x1178d0: goto L1178d0;
        default: break;
        }
        r[3].ud[0] = 0x10000;
    L117880:
        call.ctx->pc = 0x117880; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x117888, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x117880))
                return;
            goto L117880;
        }
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x2a72c0;
        r[5].ud[0] = sx(word(call, 0x2a72e8));
        if (r[5].ud[0] != r[4].ud[0])
            goto L1178bc;
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
        word(call, 0x2a72e8) = r[2].uw[0];
        goto L1178f0;
    L1178bc:
        if (r[5].ud[0] == 0)
            goto L1178f0;
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
        if (r[3].ud[0] == r[4].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
            goto L1178ec;
        }
    L1178d0:
        r[5].ud[0] = r[3].ud[0] + 0;
        if (r[5].ud[0] == 0)
            goto L1178f0;
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x14));
        {
            const bool c = r[2].ud[0] != r[4].ud[0];
            r[3].ud[0] = r[2].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x1178d0))
                    return;
                goto L1178d0;
            }
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x14));
    L1178ec:
        word(call, r[5].uw[0] + 0x14) = r[2].uw[0];
    L1178f0:
        call.ctx->pc = 0x1178f0; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = r[5].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x117878, 0x117880, 0x1178d0);

    // sceSifGetNextRequest(): a leaf (no calls).
    DC_ROUTINE(0x117900, "sceSifGetNextRequest", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x117908: goto L117908;
        default: break;
        }
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        r[3].ud[0] = 0x10000;
    L117908:
        call.ctx->pc = 0x117908; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x117910, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x117908))
                return;
            goto L117908;
        }
        if (r[5].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x3c));
            goto L117934;
        }
        word(call, r[4].uw[0] + 0x4) = 0;
        goto L117940;
    L117934:
        r[2].ud[0] = 1;
        word(call, r[4].uw[0] + 0x4) = r[2].uw[0];
        word(call, r[4].uw[0] + 0xc) = r[3].uw[0];
    L117940:
        call.ctx->pc = 0x117940; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = r[5].ud[0] + 0;
        return;
    }
    DC_RESUMES(0x117900, 0x117908);

    // sceSifExecRequest(): it calls sceSifWriteBackDCache, _sceRpcGetFPacket2, _sceRpcGetFPacket, sceSifSendCmd,
    // sceSifSetDma.
    DC_ROUTINE(0x117950, "sceSifExecRequest", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x117988: goto L117988;
        case 0x1179a8: goto L1179a8;
        case 0x1179b8: goto L1179b8;
        case 0x1179c8: goto L1179c8;
        case 0x1179fc: goto L1179fc;
        case 0x117a0c: goto L117a0c;
        case 0x117a58: goto L117a58;
        case 0x117a38: goto L117a38;
        case 0x117ad8: goto L117ad8;
        case 0x117ae8: goto L117ae8;
        case 0x117ad0: goto L117ad0;
        default: break;
        }
        call.open(0x80, saves);
        dword(call, call.sp() + 0x60) = r[20].ud[0];
        dword(call, call.sp() + 0x50) = r[19].ud[0];
        r[20].ud[0] = 0 + 0;
        dword(call, call.sp() + 0x30) = r[17].ud[0];
        dword(call, call.sp() + 0x70) = r[31].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[18].ud[0];
        dword(call, call.sp() + 0x20) = r[16].ud[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x24));
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[6].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        if (call.callGuest(8, r[2].uw[0], 0x117988))
            return;
    L117988:
        r[19].ud[0] = r[2].ud[0] + 0;
        if (r[19].ud[0] != 0)
        {
            r[20].ud[0] = sx(word(call, r[17].uw[0] + 0x2c));
            goto L117994;
        }
    L117994:
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        if (sd(r[5].ud[0]) <= 0)
            goto L1179a8;
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        if (call.callGuest(8, 0x116b98, 0x1179a8)) // sceSifWriteBackDCache
            return;
    L1179a8:
        {
            const bool c = sd(r[20].ud[0]) <= 0;
            r[4].ud[0] = r[19].ud[0] + 0;
            if (c)
                goto L1179b8;
        }
        r[5].ud[0] = r[20].ud[0] + 0;
        if (call.callGuest(8, 0x116b98, 0x1179b8)) // sceSifWriteBackDCache
            return;
    L1179b8:
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x34));
        r[4].ud[0] = 0x2a0000;
        r[3].ud[0] = 0x10000;
    L1179c8:
        call.ctx->pc = 0x1179c8; bozo_set_interrupts(call.ram, call.ctx, call.rt, false);
        /* no caches, no pipeline to drain */
        r[2].ud[0] = sx((call.ctx->pc = 0x1179d0, bozo_cop0_read(call.ctx, call.rt, 12)));
        r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1179c8))
                return;
            goto L1179c8;
        }
        r[2].ud[0] = r[5].ud[0] & 0x4;
        if (r[2].ud[0] == 0)
            goto L117a04;
        r[4].ud[0] = sx(r[4].uw[0] + 0x72c0);
        r[5].ud[0] = sx(r[5].uw[0] >> 16);
        if (call.callGuest(8, 0x116f28, 0x1179fc)) // _sceRpcGetFPacket2
            return;
    L1179fc:
        r[16].ud[0] = r[2].ud[0] + 0;
        goto L117a10;
    L117a04:
        r[4].ud[0] = sx(r[4].uw[0] + 0x72c0);
        if (call.callGuest(8, 0x116ef8, 0x117a0c)) // _sceRpcGetFPacket
            return;
    L117a0c:
        r[16].ud[0] = r[2].ud[0] + 0;
    L117a10:
        call.ctx->pc = 0x117a10; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[2].ud[0] = 0xffffffff80000000ull;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x1c));
        r[2].ud[0] = r[2].ud[0] | 0xa;
        word(call, r[16].uw[0] + 0x20) = r[2].uw[0];
        word(call, r[16].uw[0] + 0x1c) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x30));
        if (r[2].ud[0] == 0)
        {
            word(call, r[16].uw[0] + 0x18) = 0;
            goto L117a68;
        }
    L117a38:
        r[4].ud[0] = 0xffffffff80000000ull;
        r[8].ud[0] = sx(word(call, r[17].uw[0] + 0x28));
        r[4].ud[0] = r[4].ud[0] | 0x8;
        r[5].ud[0] = r[16].ud[0] + 0;
        r[6].ud[0] = 0x40;
        r[7].ud[0] = r[19].ud[0] + 0;
        r[9].ud[0] = r[20].ud[0] + 0;
        if (call.callGuest(8, 0x1169f8, 0x117a58)) // sceSifSendCmd
            return;
    L117a58:
        {
            const bool c = r[2].ud[0] == 0;
            r[31].ud[0] = dword(call, call.sp() + 0x70);
            if (c)
            {
                if (call.checkpoint(32, 0x117a38))
                    return;
                goto L117a38;
            }
        }
        r[20].ud[0] = dword(call, call.sp() + 0x60);
        goto L117b14;
    L117a68:
        r[18].ud[0] = 0 + 0;
        {
            const bool c = sd(r[20].ud[0]) <= 0;
            word(call, r[16].uw[0] + 0x10) = 0;
            if (c)
                goto L117a8c;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x28));
        r[18].ud[0] = 1;
        word(call, call.sp()) = r[19].uw[0];
        word(call, call.sp() + 0x4) = r[2].uw[0];
        word(call, call.sp() + 0x8) = r[20].uw[0];
        word(call, call.sp() + 0xc) = 0;
    L117a8c:
        r[5].ud[0] = sx(r[18].uw[0] << 4);
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x20));
        r[3].ud[0] = sx(call.sp() + r[5].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x4);
        word(call, r[3].uw[0]) = r[16].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(call.sp() + 0x8);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[4].ud[0] = 0x40;
        r[2].ud[0] = sx(call.sp() + 0xc);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = r[29].ud[0] + 0;
    L117ad0:
        r[5].ud[0] = r[18].ud[0] + 0;
        if (call.callGuest(8, 0x1146e0, 0x117ad8)) // sceSifSetDma
            return;
    L117ad8:
        {
            const bool c = r[2].ud[0] != 0;
            r[31].ud[0] = dword(call, call.sp() + 0x70);
            if (c)
                goto L117b10;
        }
        r[3].ud[0] = 0x100000;
        r[4].ud[0] = sx(0xffffffff);
    L117ae8:
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        if (r[3].ud[0] != r[4].ud[0])
        {
            if (call.checkpoint(32, 0x117ae8))
                return;
            goto L117ae8;
        }
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = r[29].ud[0] + 0;
            if (call.checkpoint(32, 0x117ad0))
                return;
            goto L117ad0;
        }
        r[31].ud[0] = dword(call, call.sp() + 0x70);
    L117b10:
        r[20].ud[0] = dword(call, call.sp() + 0x60);
    L117b14:
        r[19].ud[0] = dword(call, call.sp() + 0x50);
        r[18].ud[0] = dword(call, call.sp() + 0x40);
        r[17].ud[0] = dword(call, call.sp() + 0x30);
        r[16].ud[0] = dword(call, call.sp() + 0x20);
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x117950, 0x117988, 0x1179a8, 0x1179b8, 0x1179c8, 0x1179fc, 0x117a0c, 0x117a58, 0x117a38, 0x117ad8,
               0x117ae8, 0x117ad0);

    // sceSifRpcLoop(): it calls sceSifExecRequest, sceSifGetNextRequest, SleepThread.
    DC_ROUTINE(0x117b30, "sceSifRpcLoop", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x117b50: goto L117b50;
        case 0x117b58: goto L117b58;
        case 0x117b48: goto L117b48;
        case 0x117b68: goto L117b68;
        default: break;
        }
        call.open(0x20, saves);
        dword(call, call.sp()) = r[16].ud[0];
        dword(call, call.sp() + 0x10) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        goto L117b50;
    L117b48:
        if (call.callGuest(8, 0x117950, 0x117b50)) // sceSifExecRequest
            return;
    L117b50:
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x117900, 0x117b58)) // sceSifGetNextRequest
            return;
    L117b58:
        {
            const bool c = r[2].ud[0] != 0;
            r[4].ud[0] = r[2].ud[0] + 0;
            if (c)
            {
                if (call.checkpoint(32, 0x117b48))
                    return;
                goto L117b48;
            }
        }
        if (call.callGuest(8, 0x114240, 0x117b68)) // SleepThread
            return;
    L117b68:
        if (call.checkpoint(32, 0x117b50))
            return;
        goto L117b50;
    }
    DC_RESUMES(0x117b30, 0x117b50, 0x117b58, 0x117b48, 0x117b68);

    // _sceFsSemInit(): a leaf (no calls).
    DC_ROUTINE(0x117c08, "_sceFsSemInit", leaf, v0)
    {
        return;
    }

    // _sceFsSemExit(): a leaf (no calls).
    DC_ROUTINE(0x117c10, "_sceFsSemExit", leaf, v0)
    {
        return;
    }

    // _sceFsDbChk(): a leaf (no calls).
    DC_ROUTINE(0x117c18, "_sceFsDbChk", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0 + 0;
        return;
    }

    // _sceFsSigSema(): a leaf (no calls).
    DC_ROUTINE(0x117c20, "_sceFsSigSema", leaf, v0)
    {
        return;
    }

    // _sceFsIntrSigSema(): a leaf (no calls).
    DC_ROUTINE(0x117c28, "_sceFsIntrSigSema", leaf, v0)
    {
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x117c30);
    }

    // sceSifLoadIopHeap(): it calls sceSifCallRpc.
    DC_ROUTINE(0x1189f8, "sceSifLoadIopHeap", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x118a48: goto L118a48;
        case 0x118acc: goto L118acc;
        default: break;
        }
        r[2].ud[0] = 0x250000;
        r[29].ud[0] = sx(call.sp() + 0xffffffd0);
        r[3].ud[0] = sx(word(call, 0x250a18));
        r[6].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        {
            const bool c = sd(r[3].ud[0]) >= 0;
            dword(call, call.sp() + 0x10) = r[16].ud[0];
            if (c)
                goto L118a1c;
        }
        r[2].ud[0] = 0 + 0;
        goto L118ad8;
    L118a1c:
        r[2].ud[0] = byte(call, r[6].uw[0]);
        r[7].ud[0] = 0x2b0000;
        r[3].ud[0] = 0x2a8280;
        byte(call, 0x2a8284) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 24);
        {
            const bool c = r[2].ud[0] == 0;
            r[8].ud[0] = 0 + 0;
            if (c)
                goto L118a78;
        }
        r[9].ud[0] = 0x2b0000;
        r[16].ud[0] = 0x2b0000;
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L118a48:
        r[2].ud[0] = sd(r[8].ud[0]) < 252 ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = sx(r[6].uw[0] + r[8].uw[0]);
            if (c)
                goto L118a80;
        }
        r[3].ud[0] = sx(r[7].uw[0] - 0x7d80);
        r[4].ud[0] = byte(call, r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
        byte(call, r[3].uw[0] + 0x4) = static_cast<uint8_t>(r[4].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 24);
        if (r[4].ud[0] != 0)
        {
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            if (call.checkpoint(32, 0x118a48))
                return;
            goto L118a48;
        }
        r[2].ud[0] = 0xfc;
        goto L118a84;
    L118a78:
        r[9].ud[0] = 0x2b0000;
        r[16].ud[0] = 0x2b0000;
    L118a80:
        r[2].ud[0] = 0xfc;
    L118a84:
        if (r[8].ud[0] != r[2].ud[0])
        {
            word(call, r[7].uw[0] - 0x7d80) = r[5].uw[0];
            goto L118a9c;
        }
        r[2].ud[0] = sx(r[7].uw[0] - 0x7d80);
        r[8].ud[0] = 0xfb;
        byte(call, r[2].uw[0] + 0xff) = static_cast<uint8_t>(0);
        word(call, r[7].uw[0] - 0x7d80) = r[5].uw[0];
    L118a9c:
        r[2].ud[0] = sx(r[7].uw[0] - 0x7d80);
        r[4].ud[0] = sx(r[9].uw[0] - 0x7e80);
        byte(call, r[2].uw[0] + 0xff) = static_cast<uint8_t>(0);
        r[7].ud[0] = r[2].ud[0] + 0;
        r[8].ud[0] = sx(r[8].uw[0] + 0x5);
        word(call, call.sp()) = 0;
        r[5].ud[0] = 3;
        r[6].ud[0] = 0 + 0;
        r[9].ud[0] = sx(r[16].uw[0] - 0x7e40);
        r[10].ud[0] = 4;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x118acc)) // sceSifCallRpc
            return;
    L118acc:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = sx(word(call, r[16].uw[0] - 0x7e40));
            if (c)
                goto L118ad8;
        }
        r[2].ud[0] = sx(0xffffffff);
    L118ad8:
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        r[29].ud[0] = sx(call.sp() + 0x30);
        return;
    }
    DC_RESUMES(0x1189f8, 0x118a48, 0x118acc);

    // _sceSifLoadModule(): it calls _lf_bind, _lf_version, strncpy, memcpy, sceSifCallRpc.
    DC_ROUTINE(0x118e78, "_sceSifLoadModule", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x118ea4: goto L118ea4;
        case 0x118eb4: goto L118eb4;
        case 0x118edc: goto L118edc;
        case 0x118f14: goto L118f14;
        case 0x118f7c: goto L118f7c;
        case 0x11900c: goto L11900c;
        case 0x11904c: goto L11904c;
        default: break;
        }
        call.open(0x60, saves);
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[19].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[16].ud[0] = r[6].ud[0] + 0;
        if (call.callGuest(8, 0x118ae8, 0x118ea4)) // _lf_bind
            return;
    L118ea4:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[2].ud[0] = 0xffffffffffff0000ull;
            if (c)
                goto L11905c;
        }
        if (call.callGuest(8, 0x118be8, 0x118eb4)) // _lf_version
            return;
    L118eb4:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2b0000;
            goto L118ec8;
        }
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xfffc;
        goto L11905c;
    L118ec8:
        r[5].ud[0] = r[17].ud[0] + 0;
        r[17].ud[0] = sx(r[2].uw[0] - 0x7c78);
        r[6].ud[0] = 0xfc;
        r[4].ud[0] = r[17].ud[0] + 0;
        if (call.callGuest(8, 0x105970, 0x118edc)) // strncpy
            return;
    L118edc:
        r[2].ud[0] = sx(r[17].uw[0] - 0x8);
        {
            const bool c = r[16].ud[0] == 0;
            byte(call, r[2].uw[0] + 0x103) = static_cast<uint8_t>(0);
            if (c)
                goto L119014;
        }
        r[2].ud[0] = sd(r[18].ud[0]) < 253 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[5].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L118ffc;
        }
        r[4].ud[0] = sx(r[17].uw[0] + 0xfc);
        r[2].ud[0] = r[16].ud[0] | r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] & 0x7;
        {
            const bool c = r[2].ud[0] == 0;
            r[3].ud[0] = r[16].ud[0] + 0;
            if (c)
                goto L118f70;
        }
        r[2].ud[0] = sx(r[16].uw[0] + 0xe0);
        r[5].ud[0] = 0x2b0000;
        r[16].ud[0] = 0x2b0000;
    L118f14:
        r[6].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x7), r[6].ud[0]);
        r[6].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[3].uw[0], r[6].ud[0]);
        r[7].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0xf), r[7].ud[0]);
        r[7].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x8), r[7].ud[0]);
        r[8].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x17), r[8].ud[0]);
        r[8].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x10), r[8].ud[0]);
        r[9].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x1f), r[9].ud[0]);
        r[9].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x18), r[9].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x7), r[6].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, r[4].uw[0], r[6].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0xf), r[7].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x8), r[7].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x17), r[8].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x10), r[8].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x1f), r[9].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x18), r[9].ud[0]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x118f14))
                return;
            goto L118f14;
        }
        goto L118fb0;
    L118f70:
        r[2].ud[0] = sx(r[16].uw[0] + 0xe0);
        r[5].ud[0] = 0x2b0000;
        r[16].ud[0] = 0x2b0000;
    L118f7c:
        r[6].ud[0] = dword(call, r[3].uw[0]);
        r[7].ud[0] = dword(call, r[3].uw[0] + 0x8);
        r[8].ud[0] = dword(call, r[3].uw[0] + 0x10);
        r[9].ud[0] = dword(call, r[3].uw[0] + 0x18);
        dword(call, r[4].uw[0]) = r[6].ud[0];
        dword(call, r[4].uw[0] + 0x8) = r[7].ud[0];
        dword(call, r[4].uw[0] + 0x10) = r[8].ud[0];
        dword(call, r[4].uw[0] + 0x18) = r[9].ud[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] + 0x20);
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (call.checkpoint(32, 0x118f7c))
                return;
            goto L118f7c;
        }
    L118fb0:
        r[6].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x7), r[6].ud[0]);
        r[6].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, r[3].uw[0], r[6].ud[0]);
        r[7].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0xf), r[7].ud[0]);
        r[7].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x8), r[7].ud[0]);
        r[8].ud[0] = bozo::ldl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x17), r[8].ud[0]);
        r[8].ud[0] = bozo::ldr(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x10), r[8].ud[0]);
        r[9].ud[0] = bozo::lwl(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x1b), r[9].ud[0]);
        r[9].ud[0] = bozo::lwr(call.ram, call.ctx, call.rt, (r[3].uw[0] + 0x18), r[9].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x7), r[6].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, r[4].uw[0], r[6].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0xf), r[7].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x8), r[7].ud[0]);
        bozo::sdl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x17), r[8].ud[0]);
        bozo::sdr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x10), r[8].ud[0]);
        bozo::swl(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x1b), r[9].ud[0]);
        r[2].ud[0] = 0xfc;
        bozo::swr(call.ram, call.ctx, call.rt, (r[4].uw[0] + 0x18), r[9].ud[0]);
        word(call, r[16].uw[0] - 0x7c80) = r[2].uw[0];
        goto L119024;
    L118ffc:
        r[4].ud[0] = sx(r[17].uw[0] + 0xfc);
        r[6].ud[0] = r[18].ud[0] + 0;
        r[16].ud[0] = 0x2b0000;
        if (call.callGuest(8, 0x1033b0, 0x11900c)) // memcpy
            return;
    L11900c:
        word(call, r[17].uw[0] - 0x8) = r[18].uw[0];
        goto L119020;
    L119014:
        byte(call, r[2].uw[0] + 0x104) = static_cast<uint8_t>(0);
        r[16].ud[0] = 0x2b0000;
        word(call, r[17].uw[0] - 0x8) = 0;
    L119020:
        r[5].ud[0] = 0x2b0000;
    L119024:
        r[7].ud[0] = sx(r[16].uw[0] - 0x7c80);
        r[4].ud[0] = sx(r[5].uw[0] - 0x7a80);
        r[5].ud[0] = r[19].ud[0] + 0;
        word(call, call.sp()) = 0;
        r[6].ud[0] = 0 + 0;
        r[8].ud[0] = 0x200;
        r[9].ud[0] = r[7].ud[0] + 0;
        r[10].ud[0] = 4;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x11904c)) // sceSifCallRpc
            return;
    L11904c:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] - 0x7c80));
            goto L11905c;
        }
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
    L11905c:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x119078);
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x118e78, 0x118ea4, 0x118eb4, 0x118edc, 0x118f14, 0x118f7c, 0x11900c, 0x11904c);

    // _sceSifLoadElfPart(): it calls _lf_bind, _lf_version, strncpy, sceSifCallRpc.
    DC_ROUTINE(0x119098, "_sceSifLoadElfPart", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1190c8: goto L1190c8;
        case 0x1190d8: goto L1190d8;
        case 0x119104: goto L119104;
        case 0x119118: goto L119118;
        case 0x119148: goto L119148;
        default: break;
        }
        call.open(0x70, saves);
        dword(call, call.sp() + 0x50) = r[20].ud[0];
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        r[20].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[19].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x60) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        if (call.callGuest(8, 0x118ae8, 0x1190c8)) // _lf_bind
            return;
    L1190c8:
        {
            const bool c = sd(r[2].ud[0]) < 0;
            r[2].ud[0] = 0xffffffffffff0000ull;
            if (c)
                goto L11917c;
        }
        if (call.callGuest(8, 0x118be8, 0x1190d8)) // _lf_version
            return;
    L1190d8:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2b0000;
            goto L1190ec;
        }
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xfffc;
        goto L11917c;
    L1190ec:
        r[5].ud[0] = r[16].ud[0] + 0;
        r[17].ud[0] = sx(r[2].uw[0] - 0x7c78);
        r[6].ud[0] = 0xfc;
        r[4].ud[0] = r[17].ud[0] + 0;
        r[16].ud[0] = sx(r[17].uw[0] - 0x8);
        if (call.callGuest(8, 0x105970, 0x119104)) // strncpy
            return;
    L119104:
        r[5].ud[0] = r[18].ud[0] + 0;
        byte(call, r[16].uw[0] + 0x103) = static_cast<uint8_t>(0);
        r[4].ud[0] = sx(r[17].uw[0] + 0xfc);
        r[6].ud[0] = 0xfc;
        if (call.callGuest(8, 0x105970, 0x119118)) // strncpy
            return;
    L119118:
        r[4].ud[0] = 0x2b0000;
        byte(call, r[16].uw[0] + 0x1ff) = static_cast<uint8_t>(0);
        r[5].ud[0] = r[19].ud[0] + 0;
        r[4].ud[0] = 0x2a8580;
        word(call, call.sp()) = 0;
        r[6].ud[0] = 0 + 0;
        r[7].ud[0] = r[16].ud[0] + 0;
        r[8].ud[0] = 0x200;
        r[9].ud[0] = r[16].ud[0] + 0;
        r[10].ud[0] = 0x10;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x119148)) // sceSifCallRpc
            return;
    L119148:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(word(call, r[17].uw[0] - 0x8));
            goto L11915c;
        }
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L11917c;
    L11915c:
        if (r[2].ud[0] != 0)
        {
            word(call, r[20].uw[0]) = r[2].uw[0];
            goto L119170;
        }
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xfffd;
        goto L11917c;
    L119170:
        r[2].ud[0] = 0 + 0;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        word(call, r[20].uw[0] + 0x4) = r[3].uw[0];
    L11917c:
        r[31].ud[0] = dword(call, call.sp() + 0x60);
        r[20].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x119098, 0x1190c8, 0x1190d8, 0x119104, 0x119118, 0x119148);

    // sceSifLoadElfPart(): it calls _sceSifLoadElfPart.
    DC_ROUTINE(0x1191a0, "sceSifLoadElfPart", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1191b0: goto L1191b0;
        default: break;
        }
        call.open(0x10, saves);
        dword(call, call.sp()) = r[31].ud[0];
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x119098, 0x1191b0)) // _sceSifLoadElfPart
            return;
    L1191b0:
        r[31].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1191a0, 0x1191b0);

    // sceSifLoadElf(): it calls _sceSifLoadElfPart.
    DC_ROUTINE(0x1191c0, "sceSifLoadElf", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1191dc: goto L1191dc;
        default: break;
        }
        r[6].ud[0] = r[5].ud[0] + 0;
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[5].ud[0] = 0x2a0000;
        dword(call, call.sp()) = r[31].ud[0];
        r[5].ud[0] = 0x298078;
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x119098, 0x1191dc)) // _sceSifLoadElfPart
            return;
    L1191dc:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x1191c0, 0x1191dc);

    // sceSifGetIopAddr(): it calls _lf_bind, sceSifCallRpc.
    DC_ROUTINE(0x1191e8, "sceSifGetIopAddr", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x119210: goto L119210;
        case 0x119260: goto L119260;
        default: break;
        }
        call.open(0x60, saves);
        dword(call, call.sp() + 0x40) = r[19].ud[0];
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        r[19].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[18].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        r[16].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        if (call.callGuest(8, 0x118ae8, 0x119210)) // _lf_bind
            return;
    L119210:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[2].ud[0] = r[16].ud[0] < 0x3 ? 1 : 0;
            if (c)
                goto L119220;
        }
        r[2].ud[0] = 0xffffffffffff0000ull;
        goto L1192b8;
    L119220:
        {
            const bool c = r[2].ud[0] == 0;
            r[17].ud[0] = 0x2b0000;
            if (c)
                goto L1192a4;
        }
        r[4].ud[0] = 0x2b0000;
        r[2].ud[0] = 0x2a8380;
        word(call, 0x2a8380) = r[19].uw[0];
        r[7].ud[0] = r[2].ud[0] + 0;
        word(call, 0x2a8384) = r[16].uw[0];
        r[4].ud[0] = 0x2a8580;
        r[5].ud[0] = 3;
        word(call, call.sp()) = 0;
        r[6].ud[0] = 0 + 0;
        r[8].ud[0] = 0x20;
        r[9].ud[0] = r[7].ud[0] + 0;
        r[10].ud[0] = 0x20;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x119260)) // sceSifCallRpc
            return;
    L119260:
        if (sd(r[2].ud[0]) >= 0)
            goto L119274;
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        goto L1192b8;
    L119274:
        {
            const bool c = r[16].ud[0] != 0;
            r[2].ud[0] = 1;
            if (c)
                goto L119288;
        }
        r[2].ud[0] = byte(call, r[17].uw[0] - 0x7c80);
        byte(call, r[18].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        goto L1192b4;
    L119288:
        {
            const bool c = r[16].ud[0] != r[2].ud[0];
            r[2].ud[0] = 2;
            if (c)
                goto L11929c;
        }
        r[2].ud[0] = half(call, r[17].uw[0] - 0x7c80);
        half(call, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        goto L1192b4;
    L11929c:
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[17].uw[0] - 0x7c80));
            goto L1192b0;
        }
    L1192a4:
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xfffe;
        goto L1192b8;
    L1192b0:
        word(call, r[18].uw[0]) = r[2].uw[0];
    L1192b4:
        r[2].ud[0] = 0 + 0;
    L1192b8:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[19].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1191e8, 0x119210, 0x119260);

    // sceSifSetIopAddr(): it calls _lf_bind, sceSifCallRpc.
    DC_ROUTINE(0x1192d8, "sceSifSetIopAddr", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1192fc: goto L1192fc;
        case 0x119384: goto L119384;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        r[18].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[17].ud[0] = r[5].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[16].ud[0] = r[6].ud[0] + 0;
        if (call.callGuest(8, 0x118ae8, 0x1192fc)) // _lf_bind
            return;
    L1192fc:
        {
            const bool c = sd(r[2].ud[0]) >= 0;
            r[7].ud[0] = 0x2b0000;
            if (c)
                goto L11930c;
        }
        r[2].ud[0] = 0xffffffffffff0000ull;
        goto L11939c;
    L11930c:
        r[3].ud[0] = sx(r[7].uw[0] - 0x7c80);
        word(call, r[7].uw[0] - 0x7c80) = r[18].uw[0];
        {
            const bool c = r[16].ud[0] != 0;
            word(call, r[3].uw[0] + 0x4) = r[16].uw[0];
            if (c)
                goto L119328;
        }
        r[2].ud[0] = byte(call, r[17].uw[0]);
        byte(call, r[3].uw[0] + 0x8) = static_cast<uint8_t>(r[2].uw[0]);
        goto L119358;
    L119328:
        r[2].ud[0] = 1;
        {
            const bool c = r[16].ud[0] != r[2].ud[0];
            r[2].ud[0] = 2;
            if (c)
                goto L119340;
        }
        r[2].ud[0] = half(call, r[17].uw[0]);
        half(call, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
        goto L119358;
    L119340:
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[17].uw[0]));
            goto L119354;
        }
        r[2].ud[0] = 0xfffffffffffe0000ull;
        r[2].ud[0] = r[2].ud[0] | 0xfffe;
        goto L11939c;
    L119354:
        word(call, r[3].uw[0] + 0x8) = r[2].uw[0];
    L119358:
        r[7].ud[0] = sx(r[7].uw[0] - 0x7c80);
        r[4].ud[0] = 0x2b0000;
        r[4].ud[0] = 0x2a8580;
        word(call, call.sp()) = 0;
        r[5].ud[0] = 2;
        r[6].ud[0] = 0 + 0;
        r[8].ud[0] = 0x20;
        r[9].ud[0] = r[7].ud[0] + 0;
        r[10].ud[0] = 0x10;
        r[11].ud[0] = 0 + 0;
        if (call.callGuest(8, 0x1174a8, 0x119384)) // sceSifCallRpc
            return;
    L119384:
        r[4].ud[0] = 0xfffffffffffe0000ull;
        r[3].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        r[4].ud[0] = r[4].ud[0] | 0xffff;
        r[2].ud[0] = r[4].ud[0] + 0;
        if (r[3].ud[0] != 0) r[2].ud[0] = 0;
    L11939c:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1192d8, 0x1192fc, 0x119384);

    // mceIntrReadFixAlign(): a leaf (no calls).
    DC_ROUTINE(0x11e458, "mceIntrReadFixAlign", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x11e480: goto L11e480;
        case 0x11e4c0: goto L11e4c0;
        default: break;
        }
        r[2].ud[0] = 0x20000000;
        r[4].ud[0] = r[4].ud[0] | r[2].ud[0];
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            goto L11e4a4;
        }
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L11e4a0;
        }
        r[7].ud[0] = sx(r[4].uw[0] + 0x10);
    L11e480:
        r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x11e480))
                    return;
                goto L11e480;
            }
        }
    L11e4a0:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
    L11e4a4:
        if (r[2].ud[0] == 0)
            goto L11e4e0;
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        {
            const bool c = sd(r[2].ud[0]) <= 0;
            r[5].ud[0] = 0 + 0;
            if (c)
                goto L11e4e0;
        }
        r[7].ud[0] = sx(r[4].uw[0] + 0x50);
    L11e4c0:
        r[2].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
        r[3].ud[0] = byte(call, r[2].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        byte(call, r[6].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            if (c)
            {
                if (call.checkpoint(32, 0x11e4c0))
                    return;
                goto L11e4c0;
            }
        }
    L11e4e0:
        return;
        bozo_tail_call(call.ram, call.ctx, call.rt, 0x11e4e8);
    }
    DC_RESUMES(0x11e458, 0x11e480, 0x11e4c0);

    // mceGetInfoApdx(): a leaf (no calls).
    DC_ROUTINE(0x11e7e8, "mceGetInfoApdx", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 0x2b0000;
        r[3].ud[0] = 0x20000000;
        r[5].ud[0] = sx(word(call, 0x2a8668));
        {
            const bool c = r[5].ud[0] == 0;
            r[4].ud[0] = r[4].ud[0] | r[3].ud[0];
            if (c)
                goto L11e804;
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        word(call, r[5].uw[0]) = r[2].uw[0];
    L11e804:
        r[2].ud[0] = 0x2b0000;
        r[3].ud[0] = sx(word(call, 0x2a866c));
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 0x2b0000;
            if (c)
                goto L11e820;
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x2b0000;
    L11e820:
        r[3].ud[0] = sx(word(call, r[2].uw[0] - 0x7990));
        if (r[3].ud[0] == 0)
            goto L11e834;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x90));
        word(call, r[3].uw[0]) = r[2].uw[0];
    L11e834:
        return;
    }

    // mceStorePwd(): it calls strlen, memcpy.
    DC_ROUTINE(0x11ea60, "mceStorePwd", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x11ea94: goto L11ea94;
        case 0x11eaa8: goto L11eaa8;
        case 0x11eac4: goto L11eac4;
        default: break;
        }
        call.open(0x40, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp() + 0x30) = r[31].ud[0];
        r[17].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        {
            const bool c = r[17].ud[0] == 0;
            dword(call, call.sp()) = r[16].ud[0];
            if (c)
                goto L11eacc;
        }
        r[18].ud[0] = 0x2b0000;
        r[2].ud[0] = 0x20000000;
        r[3].ud[0] = 0x2a8c00;
        r[16].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x105680, 0x11ea94)) // strlen
            return;
    L11ea94:
        r[2].ud[0] = r[2].ud[0] < 0x400 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[16].ud[0] = 0x3ff;
            goto L11eaac;
        }
        r[4].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x105680, 0x11eaa8)) // strlen
            return;
    L11eaa8:
        r[16].ud[0] = r[2].ud[0] + 0;
    L11eaac:
        r[2].ud[0] = sx(r[18].uw[0] - 0x7400);
        r[5].ud[0] = 0x20000000;
        r[5].ud[0] = r[2].ud[0] | r[5].ud[0];
        r[4].ud[0] = r[17].ud[0] + 0;
        r[6].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x1033b0, 0x11eac4)) // memcpy
            return;
    L11eac4:
        r[3].ud[0] = sx(r[17].uw[0] + r[16].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
    L11eacc:
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x11ea60, 0x11ea94, 0x11eaa8, 0x11eac4);

    // scePadGetButtonMask(): it calls scePadGetDmaStr.
    DC_ROUTINE(0x120268, "scePadGetButtonMask", calls, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1202a8: goto L1202a8;
        default: break;
        }
        r[6].ud[0] = r[4].ud[0] + 0;
        r[3].ud[0] = 0x70;
        r[4].ud[0] = 0x1c;
        r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[6].uw[0], r[3].uw[0]);
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
        r[29].ud[0] = sx(call.sp() + 0xfffffff0);
        r[2].ud[0] = 0x2b0000;
        dword(call, call.sp()) = r[31].ud[0];
        r[2].ud[0] = 0x2a9c90;
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
        {
            const bool c = r[3].ud[0] == 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L120310;
        }
        r[4].ud[0] = r[6].ud[0] + 0;
        if (call.callGuest(8, 0x11fa30, 0x1202a8)) // scePadGetDmaStr
            return;
    L1202a8:
        r[6].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = 1;
        r[2].ud[0] = byte(call, r[6].uw[0] + 0x72);
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = byte(call, r[6].uw[0] + 0x64);
            goto L1202c4;
        }
        r[2].ud[0] = 0 + 0;
        goto L120310;
    L1202c4:
        r[2].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L120310;
        }
        r[2].ud[0] = byte(call, r[6].uw[0] + 0x66);
        r[2].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
        {
            const bool c = r[2].ud[0] != 0;
            r[2].ud[0] = 0 + 0;
            if (c)
                goto L120310;
        }
        r[5].ud[0] = byte(call, r[6].uw[0] + 0x7a);
        r[4].ud[0] = byte(call, r[6].uw[0] + 0x7c);
        r[3].ud[0] = byte(call, r[6].uw[0] + 0x7b);
        r[5].ud[0] = r[5].ud[0] << 8;
        r[2].ud[0] = byte(call, r[6].uw[0] + 0x79);
        r[4].ud[0] = r[4].ud[0] << 24;
        r[3].ud[0] = r[3].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] + r[4].ud[0];
        r[3].ud[0] = r[3].ud[0] + r[5].ud[0];
        r[2].ud[0] = r[2].ud[0] + r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
    L120310:
        r[31].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x10);
        return;
    }
    DC_RESUMES(0x120268, 0x1202a8);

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
    L120780:
        word(call, r[5].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x4);
        r[2].ud[0] = r[5].ud[0] & 0xc;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x120780))
                return;
            goto L120780;
        }
    L12079c:
        {
            const bool c = r[6].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] - r[6].uw[0]);
            if (c)
                goto L1207b8;
        }
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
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
        goto out;
    out:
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
        r[17].ud[0] = r[17].ud[0] | r[4].ud[0];
        r[3].ud[0] = 0xffffffff9fff0000ull;
        r[16].ud[0] = r[16].ud[0] | r[17].ud[0];
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        word(call, r[2].uw[0]) = r[16].uw[0];
        r[18].ud[0] = r[18].ud[0] & r[3].ud[0];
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
        goto out;
    out:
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
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1208d8, 0x120904);
    DC_REPLACED(0x1208d8); // the port's native renderer builds its packets

    // sceGifPkReserve(): a leaf (no calls).
    DC_ROUTINE(0x120950, "sceGifPkReserve", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(r[5].uw[0] << 2);
        r[5].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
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
        r[7].ud[0] = r[7].ud[0] << 44;
        r[8].ud[0] = sx(word(call, r[10].uw[0] + 0xc));
        r[5].ud[0] = 0x10;
        r[2].ud[0] = sx(word(call, r[10].uw[0]));
        r[6].ud[0] = dword(call, r[8].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] - r[8].uw[0]);
        r[9].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3));
        r[7].ud[0] = r[6].ud[0] & r[7].ud[0];
        r[3].ud[0] = sx(r[3].uw[0] - 0x2);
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
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[10].uw[0] + 0xc) = 0;
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[3].ud[0] = r[9].ud[0] & 0xc;
        bozo::divu(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[6].ud[0] = r[6].ud[0] + r[2].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            dword(call, r[8].uw[0]) = r[6].ud[0];
            if (c)
                goto L120a14;
        }
    L1209f8:
        word(call, r[9].uw[0]) = 0;
        r[9].ud[0] = sx(r[9].uw[0] + 0x4);
        r[2].ud[0] = r[9].ud[0] & 0xc;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1209f8))
                return;
            goto L1209f8;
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
        r[5].ud[0] = r[5].ud[0] << 32;
        r[5].ud[0] = r[5].ud[0] >> 32;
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
        r[4].ud[0] = dword(call, 0x298c88);
        r[5].ud[0] = 0 + 0;
        r[12].ud[0] = dword(call, 0x298c90);
        r[7].ud[0] = 0 + 0;
        dword(call, call.sp()) = r[4].ud[0];
        r[17].ud[0] = sx(word(call, call.sp() + 0xc0));
        r[4].ud[0] = r[30].ud[0] + 0;
        dword(call, call.sp() + 0x8) = r[12].ud[0];
        if (call.callGuest(8, 0x1207c8, 0x120ac4)) // sceGifPkCnt
            return;
    L120ac4:
        lq(call.ram, call.sp(), &r[5]);
        r[4].ud[0] = r[30].ud[0] + 0;
        if (call.callGuest(8, 0x120968, 0x120ad0)) // sceGifPkOpenGifTag
            return;
    L120ad0:
        r[16].ud[0] = r[16].ud[0] << 32;
        r[18].ud[0] = r[18].ud[0] << 48;
        r[16].ud[0] = r[16].ud[0] | r[18].ud[0];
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
        r[2].ud[0] = sx(word(call, call.sp() + 0xc8));
        r[17].ud[0] = r[17].ud[0] << 32;
        r[17].ud[0] = r[17].ud[0] >> 32;
        r[4].ud[0] = r[30].ud[0] + 0;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[5].ud[0] = 0x52;
        dword(call, call.sp() + 0x10) = r[2].ud[0];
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
        r[19].ud[0] = r[19].ud[0] << 32;
        r[19].ud[0] = r[19].ud[0] | 0x8000;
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
        r[3].ud[0] = r[16].ud[0] << 32;
        r[5].ud[0] = r[16].ud[0] ^ r[23].ud[0];
        r[3].ud[0] = r[3].ud[0] >> 32;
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
        goto out;
    out:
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
    L120c38:
        word(call, r[5].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x4);
        r[2].ud[0] = r[5].ud[0] & 0xc;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x120c38))
                return;
            goto L120c38;
        }
    L120c54:
        {
            const bool c = r[6].ud[0] == 0;
            r[2].ud[0] = sx(r[5].uw[0] - r[6].uw[0]);
            if (c)
                goto L120c70;
        }
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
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
        goto out;
    out:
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
        goto out;
    out:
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
        goto out;
    out:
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
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x120e38, 0x120e5c);
    DC_REPLACED(0x120e38); // the port's native renderer builds its packets

    // sceVif1PkCloseDirectCode(): a leaf (no calls).
    DC_ROUTINE(0x120e90, "sceVif1PkCloseDirectCode", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
        word(call, r[4].uw[0] + 0xc) = 0;
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[5].uw[0]));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[2].ud[0] = sx(r[2].uw[0] >> 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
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
        r[7].ud[0] = r[7].ud[0] << 44;
        r[8].ud[0] = sx(word(call, r[10].uw[0] + 0x14));
        r[5].ud[0] = 0x10;
        r[2].ud[0] = sx(word(call, r[10].uw[0]));
        r[6].ud[0] = dword(call, r[8].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] - r[8].uw[0]);
        r[9].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 3));
        r[7].ud[0] = r[6].ud[0] & r[7].ud[0];
        r[3].ud[0] = sx(r[3].uw[0] - 0x2);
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
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[10].uw[0] + 0x14) = 0;
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[3].ud[0] = r[9].ud[0] & 0xc;
        bozo::divu(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
        r[2].ud[0] = call.ctx->lo;
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = r[2].ud[0] >> 32;
        r[6].ud[0] = r[6].ud[0] + r[2].ud[0];
        {
            const bool c = r[3].ud[0] == 0;
            dword(call, r[8].uw[0]) = r[6].ud[0];
            if (c)
                goto L120f6c;
        }
    L120f50:
        word(call, r[9].uw[0]) = 0;
        r[9].ud[0] = sx(r[9].uw[0] + 0x4);
        r[2].ud[0] = r[9].ud[0] & 0xc;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x120f50))
                return;
            goto L120f50;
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
        r[5].ud[0] = sx(r[5].uw[0] << 2);
        r[5].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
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
        r[5].ud[0] = sx(r[5].uw[0] + 0x2);
        r[3].ud[0] = 0x20;
        r[5].ud[0] = r[5].ud[0] & 0x1f;
        r[2].ud[0] = 0xffffffffffff0000ull;
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[5].ud[0] = sx(word(call, r[4].uw[0]));
        r[7].ud[0] = sx(r[2].uw[0] >> (r[3].uw[0] & 31));
        r[2].ud[0] = ~(0 | r[7].ud[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[6].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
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
    L120fe8:
        r[5].ud[0] = r[3].ud[0] + 0;
        r[3].ud[0] = sx(r[5].uw[0] + 0x4);
        word(call, r[5].uw[0]) = 0;
    L120ff4:
        word(call, r[4].uw[0]) = r[3].uw[0];
        r[2].ud[0] = r[3].ud[0] < r[6].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x120fe8))
                return;
            goto L120fe8;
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
        r[3].ud[0] = r[6].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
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

    // sceVu0MulMatrix(): a leaf (no calls).
    DC_ROUTINE(0x1215b8, "sceVu0MulMatrix", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1215cc: goto L1215cc;
        default: break;
        }
        lq(call.ram, r[5].uw[0], &vf[4]);
        lq(call.ram, (r[5].uw[0] + 0x10), &vf[5]);
        lq(call.ram, (r[5].uw[0] + 0x20), &vf[6]);
        lq(call.ram, (r[5].uw[0] + 0x30), &vf[7]);
        r[7].ud[0] = 4;
    L1215cc:
        lq(call.ram, r[6].uw[0], &vf[8]);
        bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[8], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[8], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[8], 2), 15);
        bozo::vu0::madd(call.ctx, vf[9], acc, vf[7], bozo::vu0::bc(vf[8], 3), 15);
        sq(call.ram, r[4].uw[0], &vf[9]);
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        {
            const bool c = 0 != r[7].ud[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (c)
            {
                if (call.checkpoint(32, 0x1215cc))
                    return;
                goto L1215cc;
            }
        }
        return;
    }
    DC_RESUMES(0x1215b8, 0x1215cc);

    // sceVu0DivVector(): a leaf (no calls).
    DC_ROUTINE(0x121738, "sceVu0DivVector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        lq(call.ram, r[5].uw[0], &vf[4]);
        r[8].ud[0] = sx(f[12]);
        std::memcpy(&vf[5], &r[8], 16);
        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[5].u[0]);
        /* vwaitq: Q is ready at once */
        bozo::vu0::mul(call.ctx, vf[4], vf[4], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 15);
        sq(call.ram, r[4].uw[0], &vf[4]);
        return;
    }

    // sceVu0DivVectorXYZ(): a leaf (no calls).
    DC_ROUTINE(0x121758, "sceVu0DivVectorXYZ", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        lq(call.ram, r[5].uw[0], &vf[4]);
        r[8].ud[0] = sx(f[12]);
        std::memcpy(&vf[5], &r[8], 16);
        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[5].u[0]);
        /* vwaitq: Q is ready at once */
        bozo::vu0::mul(call.ctx, vf[4], vf[4], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
        sq(call.ram, r[4].uw[0], &vf[4]);
        return;
    }

    // sceVu0InterVector(): a leaf (no calls).
    DC_ROUTINE(0x121778, "sceVu0InterVector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        lq(call.ram, r[5].uw[0], &vf[4]);
        lq(call.ram, r[6].uw[0], &vf[5]);
        r[8].ud[0] = sx(f[12]);
        std::memcpy(&vf[6], &r[8], 16);
        bozo::vu0::add(call.ctx, vf[7], vf[0], bozo::vu0::bc(vf[0], 3), 8);
        bozo::vu0::sub(call.ctx, vf[8], vf[7], vf[6], 8);
        bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[6], 0), 15);
        bozo::vu0::madd(call.ctx, vf[9], acc, vf[5], bozo::vu0::bc(vf[8], 0), 15);
        sq(call.ram, r[4].uw[0], &vf[9]);
        return;
    }

    // sceVu0MulVector(): a leaf (no calls).
    DC_ROUTINE(0x1217d0, "sceVu0MulVector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[4]);
        lq(call.ram, r[6].uw[0], &vf[5]);
        bozo::vu0::mul(call.ctx, vf[6], vf[4], vf[5], 15);
        sq(call.ram, r[4].uw[0], &vf[6]);
        return;
    }

    // sceVu0FTOI4Vector(): a leaf (no calls).
    DC_ROUTINE(0x121868, "sceVu0FTOI4Vector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[4]);
        bozo::vu0::ftoi(vf[5], vf[4], 15, 4);
        sq(call.ram, r[4].uw[0], &vf[5]);
        return;
    }

    // sceVu0FTOI0Vector(): a leaf (no calls).
    DC_ROUTINE(0x121878, "sceVu0FTOI0Vector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[4]);
        bozo::vu0::ftoi(vf[5], vf[4], 15, 0);
        sq(call.ram, r[4].uw[0], &vf[5]);
        return;
    }

    // sceVu0ITOF4Vector(): a leaf (no calls).
    DC_ROUTINE(0x121888, "sceVu0ITOF4Vector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[4]);
        bozo::vu0::itof(vf[5], vf[4], 15, 4);
        sq(call.ram, r[4].uw[0], &vf[5]);
        return;
    }

    // sceVu0ITOF0Vector(): a leaf (no calls).
    DC_ROUTINE(0x121898, "sceVu0ITOF0Vector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[4]);
        bozo::vu0::itof(vf[5], vf[4], 15, 0);
        sq(call.ram, r[4].uw[0], &vf[5]);
        return;
    }

    // _sceVu0ecossin(): a leaf (no calls).
    DC_ROUTINE(0x1218d0, "_sceVu0ecossin", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        r[8].ud[0] = 0x250000;
        r[8].ud[0] = 0x250af0;
        lq(call.ram, r[8].uw[0], &vf[5]);
        bozo::vu0::mr32(vf[6], vf[6], 1);
        bozo::vu0::add(call.ctx, vf[4], vf[0], bozo::vu0::bc(vf[6], 0), 8);
        bozo::vu0::mul(call.ctx, vf[6], vf[6], vf[6], 8);
        bozo::vu0::mul(call.ctx, vf[4], vf[4], bozo::vu0::bc(vf[0], 0), 7);
        bozo::vu0::mul(call.ctx, vf[8], vf[5], bozo::vu0::bc(vf[6], 3), 15);
        bozo::vu0::sub(call.ctx, vf[5], vf[0], vf[0], 15);
        bozo::vu0::mul(call.ctx, vf[8], vf[8], bozo::vu0::bc(vf[6], 0), 15);
        bozo::vu0::mul(call.ctx, vf[8], vf[8], bozo::vu0::bc(vf[6], 0), 14);
        bozo::vu0::add(call.ctx, vf[4], vf[4], bozo::vu0::bc(vf[8], 3), 8);
        bozo::vu0::mul(call.ctx, vf[8], vf[8], bozo::vu0::bc(vf[6], 0), 12);
        bozo::vu0::add(call.ctx, vf[4], vf[4], bozo::vu0::bc(vf[8], 2), 8);
        bozo::vu0::mul(call.ctx, vf[8], vf[8], bozo::vu0::bc(vf[6], 0), 8);
        bozo::vu0::add(call.ctx, vf[4], vf[4], bozo::vu0::bc(vf[8], 1), 8);
        bozo::vu0::add(call.ctx, vf[4], vf[4], bozo::vu0::bc(vf[8], 0), 8);
        bozo::vu0::add(call.ctx, vf[4], vf[5], bozo::vu0::bc(vf[4], 0), 12);
        bozo::vu0::mul(call.ctx, vf[7], vf[4], vf[4], 8);
        bozo::vu0::sub(call.ctx, vf[7], vf[0], bozo::vu0::bc(vf[7], 0), 1);
        call.ctx->vu0_q_bits = bozo::vu0::sqrt(call.ctx, vf[7].u[3]);
        /* vwaitq: Q is ready at once */
        {
            const bool c = r[7].ud[0] != 0;
            bozo::vu0::add(call.ctx, vf[7], vf[0], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 8);
            if (c)
                goto L121938;
        }
        bozo::vu0::add(call.ctx, vf[4], vf[5], bozo::vu0::bc(vf[7], 0), 8);
        goto L12193c;
    L121938:
        bozo::vu0::sub(call.ctx, vf[4], vf[5], bozo::vu0::bc(vf[7], 0), 8);
    L12193c:
        return;
    }

    // sceVu0RotMatrixZ(): it calls _sceVu0ecossin.
    DC_ROUTINE(0x121948, "sceVu0RotMatrixZ", calls, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x12198c: goto L12198c;
        case 0x1219bc: goto L1219bc;
        default: break;
        }
        f[0] = 0;
        {
            // c.lt.s f12, f0: against 0, before f0 becomes pi/2 (the branch tests it below).
            const bool negative = bozo::ps2f::lt(f[12], f[0]);
            r[1].ud[0] = 0x3fc90000;
            r[1].ud[0] = r[1].ud[0] | 0xfdb;
            f[0] = r[1].uw[0];
            call.leaveCondition(negative);
            if (!negative)
                goto L121970;
        }
        f[12] = bozo::fadd(call.ctx, f[0], f[12]);
        r[7].ud[0] = 1;
        goto L121978;
    L121970:
        f[12] = bozo::fsub(call.ctx, f[0], f[12]);
        r[7].ud[0] = 0 + 0;
    L121978:
        r[8].ud[0] = sx(f[12]);
        std::memcpy(&vf[6], &r[8], 16);
        r[6].ud[0] = r[31].ud[0] + 0;
        if (call.callGuest(8, 0x1218d0, 0x12198c)) // _sceVu0ecossin
            return;
    L12198c:
        r[31].ud[0] = r[6].ud[0] + 0;
        bozo::vu0::move(vf[6], vf[5], 15);
        bozo::vu0::move(vf[7], vf[5], 15);
        bozo::vu0::move(vf[9], vf[0], 15);
        bozo::vu0::sub(call.ctx, vf[9], vf[9], vf[9], 14);
        bozo::vu0::mr32(vf[8], vf[9], 15);
        bozo::vu0::sub(call.ctx, vf[4], vf[4], vf[4], 3);
        bozo::vu0::add(call.ctx, vf[6], vf[5], bozo::vu0::bc(vf[4], 0), 4);
        bozo::vu0::add(call.ctx, vf[6], vf[5], bozo::vu0::bc(vf[4], 1), 8);
        bozo::vu0::sub(call.ctx, vf[7], vf[5], bozo::vu0::bc(vf[4], 0), 8);
        bozo::vu0::add(call.ctx, vf[7], vf[5], bozo::vu0::bc(vf[4], 1), 4);
        r[7].ud[0] = 4;
    L1219bc:
        lq(call.ram, r[5].uw[0], &vf[4]);
        bozo::vu0::mul(call.ctx, acc, vf[6], bozo::vu0::bc(vf[4], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[4], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[4], 2), 15);
        bozo::vu0::madd(call.ctx, vf[5], acc, vf[9], bozo::vu0::bc(vf[4], 3), 15);
        sq(call.ram, r[4].uw[0], &vf[5]);
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        {
            const bool c = 0 != r[7].ud[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (c)
            {
                if (call.checkpoint(32, 0x1219bc))
                    return;
                goto L1219bc;
            }
        }
        return;
    }
    DC_RESUMES(0x121948, 0x12198c, 0x1219bc);

    // sceVu0RotMatrixX(): it calls _sceVu0ecossin.
    DC_ROUTINE(0x1219f0, "sceVu0RotMatrixX", calls, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x121a34: goto L121a34;
        case 0x121a68: goto L121a68;
        default: break;
        }
        f[0] = 0;
        {
            // c.lt.s f12, f0: against 0, before f0 becomes pi/2 (the branch tests it below).
            const bool negative = bozo::ps2f::lt(f[12], f[0]);
            r[1].ud[0] = 0x3fc90000;
            r[1].ud[0] = r[1].ud[0] | 0xfdb;
            f[0] = r[1].uw[0];
            call.leaveCondition(negative);
            if (!negative)
                goto L121a18;
        }
        f[12] = bozo::fadd(call.ctx, f[0], f[12]);
        r[7].ud[0] = 1;
        goto L121a20;
    L121a18:
        f[12] = bozo::fsub(call.ctx, f[0], f[12]);
        r[7].ud[0] = 0 + 0;
    L121a20:
        r[8].ud[0] = sx(f[12]);
        std::memcpy(&vf[6], &r[8], 16);
        r[6].ud[0] = r[31].ud[0] + 0;
        if (call.callGuest(8, 0x1218d0, 0x121a34)) // _sceVu0ecossin
            return;
    L121a34:
        r[31].ud[0] = r[6].ud[0] + 0;
        bozo::vu0::move(vf[6], vf[5], 15);
        bozo::vu0::move(vf[7], vf[5], 15);
        bozo::vu0::move(vf[8], vf[5], 15);
        bozo::vu0::move(vf[9], vf[5], 15);
        bozo::vu0::add(call.ctx, vf[6], vf[5], bozo::vu0::bc(vf[0], 3), 8);
        bozo::vu0::add(call.ctx, vf[9], vf[5], bozo::vu0::bc(vf[0], 3), 1);
        bozo::vu0::sub(call.ctx, vf[4], vf[4], vf[4], 3);
        bozo::vu0::add(call.ctx, vf[7], vf[5], bozo::vu0::bc(vf[4], 0), 2);
        bozo::vu0::add(call.ctx, vf[7], vf[5], bozo::vu0::bc(vf[4], 1), 4);
        bozo::vu0::sub(call.ctx, vf[8], vf[5], bozo::vu0::bc(vf[4], 0), 4);
        bozo::vu0::add(call.ctx, vf[8], vf[5], bozo::vu0::bc(vf[4], 1), 2);
        r[7].ud[0] = 4;
    L121a68:
        lq(call.ram, r[5].uw[0], &vf[4]);
        bozo::vu0::mul(call.ctx, acc, vf[6], bozo::vu0::bc(vf[4], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[7], bozo::vu0::bc(vf[4], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[8], bozo::vu0::bc(vf[4], 2), 15);
        bozo::vu0::madd(call.ctx, vf[5], acc, vf[9], bozo::vu0::bc(vf[4], 3), 15);
        sq(call.ram, r[4].uw[0], &vf[5]);
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        {
            const bool c = 0 != r[7].ud[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (c)
            {
                if (call.checkpoint(32, 0x121a68))
                    return;
                goto L121a68;
            }
        }
        return;
    }
    DC_RESUMES(0x1219f0, 0x121a34, 0x121a68);

    // sceVu0RotMatrix(): it calls sceVu0RotMatrixZ, sceVu0RotMatrixY.
    DC_ROUTINE(0x121b40, "sceVu0RotMatrix", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x121b60: goto L121b60;
        case 0x121b70: goto L121b70;
        default: break;
        }
        call.open(0x30, saves);
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        dword(call, call.sp()) = r[16].ud[0];
        r[17].ud[0] = r[6].ud[0] + 0;
        dword(call, call.sp() + 0x20) = r[31].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        f[12] = word(call, r[17].uw[0] + 0x8);
        if (call.callGuest(8, 0x121948, 0x121b60)) // sceVu0RotMatrixZ
            return;
    L121b60:
        f[12] = word(call, r[17].uw[0] + 0x4);
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[16].ud[0] + 0;
        if (call.callGuest(8, 0x121a98, 0x121b70)) // sceVu0RotMatrixY
            return;
    L121b70:
        r[4].ud[0] = r[16].ud[0] + 0;
        f[12] = word(call, r[17].uw[0]);
        r[31].ud[0] = dword(call, call.sp() + 0x20);
        r[5].ud[0] = r[4].ud[0] + 0;
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x30);
        call.tailCall(0x1219f0); // sceVu0RotMatrixX, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x121b40, 0x121b60, 0x121b70);

    // sceVu0ClampVector(): a leaf (no calls).
    DC_ROUTINE(0x121b90, "sceVu0ClampVector", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[8].ud[0] = sx(f[12]);
        r[9].ud[0] = sx(f[13]);
        lq(call.ram, r[5].uw[0], &vf[6]);
        std::memcpy(&vf[4], &r[8], 16);
        std::memcpy(&vf[5], &r[9], 16);
        bozo::vu0::max(vf[6], vf[6], bozo::vu0::bc(vf[4], 0), 15);
        bozo::vu0::mini(vf[6], vf[6], bozo::vu0::bc(vf[5], 0), 15);
        sq(call.ram, r[4].uw[0], &vf[6]);
        return;
    }

    // sceVu0NormalLightMatrix(): it calls sceVu0ScaleVector, sceVu0Normalize, sceVu0TransposeMatrix.
    DC_ROUTINE(0x121c68, "sceVu0NormalLightMatrix", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x121ca0: goto L121ca0;
        case 0x121cac: goto L121cac;
        case 0x121cbc: goto L121cbc;
        case 0x121cc8: goto L121cc8;
        case 0x121cd8: goto L121cd8;
        case 0x121ce4: goto L121ce4;
        case 0x121d0c: goto L121d0c;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp() + 0x50) = f[20];
        r[1].ud[0] = 0xffffffffbf800000ull;
        f[20] = r[1].uw[0];
        dword(call, call.sp() + 0x10) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[18].ud[0];
        dword(call, call.sp() + 0x20) = r[17].ud[0];
        r[18].ud[0] = r[7].ud[0] + 0;
        r[17].ud[0] = r[6].ud[0] + 0;
        f[12] = f[20];
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1217e8, 0x121ca0)) // sceVu0ScaleVector
            return;
    L121ca0:
        r[4].ud[0] = r[16].ud[0] + 0;
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x121648, 0x121cac)) // sceVu0Normalize
            return;
    L121cac:
        r[5].ud[0] = r[17].ud[0] + 0;
        f[12] = f[20];
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1217e8, 0x121cbc)) // sceVu0ScaleVector
            return;
    L121cbc:
        r[4].ud[0] = sx(r[16].uw[0] + 0x10);
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x121648, 0x121cc8)) // sceVu0Normalize
            return;
    L121cc8:
        r[5].ud[0] = r[18].ud[0] + 0;
        f[12] = f[20];
        r[4].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x1217e8, 0x121cd8)) // sceVu0ScaleVector
            return;
    L121cd8:
        r[4].ud[0] = sx(r[16].uw[0] + 0x20);
        r[5].ud[0] = r[29].ud[0] + 0;
        if (call.callGuest(8, 0x121648, 0x121ce4)) // sceVu0Normalize
            return;
    L121ce4:
        f[0] = 0;
        r[4].ud[0] = r[16].ud[0] + 0;
        r[1].ud[0] = 0x3f800000;
        f[1] = r[1].uw[0];
        r[5].ud[0] = r[4].ud[0] + 0;
        word(call, r[16].uw[0] + 0x30) = f[0];
        word(call, r[16].uw[0] + 0x3c) = f[1];
        word(call, r[16].uw[0] + 0x38) = f[0];
        word(call, r[16].uw[0] + 0x34) = f[0];
        if (call.callGuest(8, 0x121680, 0x121d0c)) // sceVu0TransposeMatrix
            return;
    L121d0c:
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[18].ud[0] = dword(call, call.sp() + 0x30);
        r[17].ud[0] = dword(call, call.sp() + 0x20);
        r[16].ud[0] = dword(call, call.sp() + 0x10);
        f[20] = word(call, call.sp() + 0x50);
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x121c68, 0x121ca0, 0x121cac, 0x121cbc, 0x121cc8, 0x121cd8, 0x121ce4, 0x121d0c);

    // sceVu0LightColorMatrix(): it calls sceVu0CopyVector.
    DC_ROUTINE(0x121d28, "sceVu0LightColorMatrix", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x121d54: goto L121d54;
        case 0x121d60: goto L121d60;
        case 0x121d6c: goto L121d6c;
        default: break;
        }
        call.open(0x50, saves);
        dword(call, call.sp()) = r[16].ud[0];
        r[16].ud[0] = r[4].ud[0] + 0;
        dword(call, call.sp() + 0x30) = r[19].ud[0];
        dword(call, call.sp() + 0x20) = r[18].ud[0];
        r[19].ud[0] = r[8].ud[0] + 0;
        dword(call, call.sp() + 0x10) = r[17].ud[0];
        r[18].ud[0] = r[7].ud[0] + 0;
        dword(call, call.sp() + 0x40) = r[31].ud[0];
        r[17].ud[0] = r[6].ud[0] + 0;
        if (call.callGuest(8, 0x121830, 0x121d54)) // sceVu0CopyVector
            return;
    L121d54:
        r[5].ud[0] = r[17].ud[0] + 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x121d60)) // sceVu0CopyVector
            return;
    L121d60:
        r[5].ud[0] = r[18].ud[0] + 0;
        r[4].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x121d6c)) // sceVu0CopyVector
            return;
    L121d6c:
        r[4].ud[0] = sx(r[16].uw[0] + 0x30);
        r[5].ud[0] = r[19].ud[0] + 0;
        r[31].ud[0] = dword(call, call.sp() + 0x40);
        r[19].ud[0] = dword(call, call.sp() + 0x30);
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        r[29].ud[0] = sx(call.sp() + 0x50);
        call.tailCall(0x121830); // sceVu0CopyVector, a tail call (it returns to the caller)
        return;
    }
    DC_RESUMES(0x121d28, 0x121d54, 0x121d60, 0x121d6c);

    // sceVu0ViewScreenMatrix(): it calls sceVu0UnitMatrix, sceVu0MulMatrix.
    DC_ROUTINE(0x121d90, "sceVu0ViewScreenMatrix", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x121e18: goto L121e18;
        case 0x121e40: goto L121e40;
        case 0x121e68: goto L121e68;
        default: break;
        }
        call.open(0xa0, saves);
        f[0] = f[17] ^ 0x80000000;
        word(call, call.sp() + 0x60) = f[20];
        f[20] = f[18] ^ 0x80000000;
        f[1] = word(call, call.sp() + 0xa0);
        word(call, call.sp() + 0x68) = f[21];
        f[0] = bozo::fadd(call.ctx, f[0], f[18]);
        f[21] = bozo::fmul(call.ctx, f[1], f[19]);
        dword(call, call.sp() + 0x40) = r[16].ud[0];
        f[20] = bozo::fmul(call.ctx, f[20], f[19]);
        r[16].ud[0] = r[4].ud[0] + 0;
        f[17] = bozo::fmul(call.ctx, f[17], f[1]);
        word(call, call.sp() + 0x90) = f[26];
        f[19] = f[19] ^ 0x80000000;
        word(call, call.sp() + 0x88) = f[25];
        f[21] = bozo::fmul(call.ctx, f[21], f[0]);
        word(call, call.sp() + 0x80) = f[24];
        f[20] = bozo::fadd(call.ctx, f[20], f[17]);
        word(call, call.sp() + 0x78) = f[23];
        f[19] = bozo::fadd(call.ctx, f[19], f[1]);
        word(call, call.sp() + 0x70) = f[22];
        f[22] = f[12];
        f[24] = f[13];
        f[23] = f[14];
        f[26] = f[15];
        f[21] = bozo::fdiv(call.ctx, f[21], f[19]);
        f[20] = bozo::fdiv(call.ctx, f[20], f[19]);
        dword(call, call.sp() + 0x50) = r[31].ud[0];
        f[25] = f[16];
        if (call.callGuest(8, 0x1218a8, 0x121e18)) // sceVu0UnitMatrix
            return;
    L121e18:
        r[1].ud[0] = 0x3f800000;
        f[0] = r[1].uw[0];
        r[4].ud[0] = r[29].ud[0] + 0;
        word(call, r[16].uw[0] + 0x14) = f[22];
        word(call, r[16].uw[0]) = f[22];
        word(call, r[16].uw[0] + 0x28) = 0;
        word(call, r[16].uw[0] + 0x3c) = 0;
        word(call, r[16].uw[0] + 0x2c) = f[0];
        word(call, r[16].uw[0] + 0x38) = f[0];
        if (call.callGuest(8, 0x1218a8, 0x121e40)) // sceVu0UnitMatrix
            return;
    L121e40:
        r[4].ud[0] = r[16].ud[0] + 0;
        word(call, call.sp()) = f[24];
        word(call, call.sp() + 0x14) = f[23];
        r[5].ud[0] = r[29].ud[0] + 0;
        word(call, call.sp() + 0x28) = f[21];
        r[6].ud[0] = r[4].ud[0] + 0;
        word(call, call.sp() + 0x30) = f[26];
        word(call, call.sp() + 0x34) = f[25];
        word(call, call.sp() + 0x38) = f[20];
        if (call.callGuest(8, 0x1215b8, 0x121e68)) // sceVu0MulMatrix
            return;
    L121e68:
        r[31].ud[0] = dword(call, call.sp() + 0x50);
        r[16].ud[0] = dword(call, call.sp() + 0x40);
        f[26] = word(call, call.sp() + 0x90);
        f[25] = word(call, call.sp() + 0x88);
        f[24] = word(call, call.sp() + 0x80);
        f[23] = word(call, call.sp() + 0x78);
        f[22] = word(call, call.sp() + 0x70);
        f[21] = word(call, call.sp() + 0x68);
        f[20] = word(call, call.sp() + 0x60);
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x121d90, 0x121e18, 0x121e40, 0x121e68);

    // sceVu0DropShadowMatrix(): a leaf (no calls).
    DC_ROUTINE(0x121e98, "sceVu0DropShadowMatrix", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[16] = f[12];
        {
            const bool c = r[6].ud[0] == 0;
            f[15] = f[13];
            if (c)
                goto L121f48;
        }
        f[1] = word(call, r[5].uw[0]);
        f[2] = word(call, r[5].uw[0] + 0x4);
        f[9] = bozo::fmul(call.ctx, f[16], f[1]);
        f[3] = word(call, r[5].uw[0] + 0x8);
        f[10] = bozo::fmul(call.ctx, f[15], f[2]);
        r[1].ud[0] = 0x3f800000;
        f[5] = r[1].uw[0];
        f[6] = bozo::fmul(call.ctx, f[14], f[3]);
        word(call, r[4].uw[0] + 0xc) = f[16];
        f[7] = f[1] ^ 0x80000000;
        word(call, r[4].uw[0] + 0x1c) = f[15];
        f[0] = bozo::fadd(call.ctx, f[9], f[10]);
        word(call, r[4].uw[0] + 0x2c) = f[14];
        f[4] = f[2] ^ 0x80000000;
        word(call, r[4].uw[0] + 0x30) = f[7];
        f[8] = f[3] ^ 0x80000000;
        f[0] = bozo::fadd(call.ctx, f[0], f[6]);
        word(call, r[4].uw[0] + 0x34) = f[4];
        f[7] = bozo::fmul(call.ctx, f[15], f[1]);
        f[4] = bozo::fmul(call.ctx, f[16], f[2]);
        word(call, r[4].uw[0] + 0x38) = f[8];
        f[0] = bozo::fsub(call.ctx, f[5], f[0]);
        f[1] = bozo::fmul(call.ctx, f[14], f[1]);
        word(call, r[4].uw[0] + 0x10) = f[7];
        f[2] = bozo::fmul(call.ctx, f[14], f[2]);
        word(call, r[4].uw[0] + 0x4) = f[4];
        f[5] = bozo::fsub(call.ctx, f[0], f[5]);
        f[9] = bozo::fadd(call.ctx, f[9], f[0]);
        word(call, r[4].uw[0] + 0x20) = f[1];
        f[10] = bozo::fadd(call.ctx, f[10], f[0]);
        word(call, r[4].uw[0] + 0x24) = f[2];
        f[6] = bozo::fadd(call.ctx, f[6], f[0]);
        word(call, r[4].uw[0] + 0x3c) = f[5];
        f[0] = bozo::fmul(call.ctx, f[16], f[3]);
        word(call, r[4].uw[0]) = f[9];
        f[3] = bozo::fmul(call.ctx, f[15], f[3]);
        word(call, r[4].uw[0] + 0x14) = f[10];
        word(call, r[4].uw[0] + 0x28) = f[6];
        word(call, r[4].uw[0] + 0x8) = f[0];
        word(call, r[4].uw[0] + 0x18) = f[3];
        return;
    L121f48:
        f[2] = word(call, r[5].uw[0]);
        f[4] = word(call, r[5].uw[0] + 0x4);
        f[5] = bozo::fmul(call.ctx, f[16], f[2]);
        f[7] = word(call, r[5].uw[0] + 0x8);
        f[6] = bozo::fmul(call.ctx, f[15], f[4]);
        r[1].ud[0] = 0xffffffffbf800000ull;
        f[1] = r[1].uw[0];
        f[8] = bozo::fmul(call.ctx, f[14], f[7]);
        word(call, r[4].uw[0] + 0xc) = 0;
        f[9] = f[2] ^ 0x80000000;
        word(call, r[4].uw[0] + 0x1c) = 0;
        f[0] = bozo::fadd(call.ctx, f[5], f[6]);
        word(call, r[4].uw[0] + 0x2c) = 0;
        f[10] = bozo::fmul(call.ctx, f[14], f[4]);
        f[11] = f[4] ^ 0x80000000;
        f[0] = bozo::fadd(call.ctx, f[0], f[8]);
        f[3] = bozo::fmul(call.ctx, f[15], f[2]);
        f[12] = bozo::fmul(call.ctx, f[16], f[7]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[5] = bozo::fsub(call.ctx, f[5], f[0]);
        f[6] = bozo::fsub(call.ctx, f[6], f[0]);
        f[8] = bozo::fsub(call.ctx, f[8], f[0]);
        f[13] = bozo::fmul(call.ctx, f[15], f[7]);
        f[0] = f[0] ^ 0x80000000;
        f[2] = bozo::fmul(call.ctx, f[14], f[2]);
        f[4] = bozo::fmul(call.ctx, f[16], f[4]);
        f[7] = f[7] ^ 0x80000000;
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[5] = bozo::fmul(call.ctx, f[1], f[5]);
        f[3] = bozo::fmul(call.ctx, f[1], f[3]);
        f[2] = bozo::fmul(call.ctx, f[1], f[2]);
        word(call, r[4].uw[0] + 0x3c) = f[0];
        f[9] = bozo::fmul(call.ctx, f[1], f[9]);
        word(call, r[4].uw[0]) = f[5];
        f[4] = bozo::fmul(call.ctx, f[1], f[4]);
        word(call, r[4].uw[0] + 0x10) = f[3];
        f[6] = bozo::fmul(call.ctx, f[1], f[6]);
        word(call, r[4].uw[0] + 0x20) = f[2];
        f[10] = bozo::fmul(call.ctx, f[1], f[10]);
        word(call, r[4].uw[0] + 0x30) = f[9];
        f[11] = bozo::fmul(call.ctx, f[1], f[11]);
        word(call, r[4].uw[0] + 0x4) = f[4];
        f[12] = bozo::fmul(call.ctx, f[1], f[12]);
        word(call, r[4].uw[0] + 0x14) = f[6];
        f[13] = bozo::fmul(call.ctx, f[1], f[13]);
        word(call, r[4].uw[0] + 0x24) = f[10];
        f[8] = bozo::fmul(call.ctx, f[1], f[8]);
        word(call, r[4].uw[0] + 0x34) = f[11];
        f[1] = bozo::fmul(call.ctx, f[1], f[7]);
        word(call, r[4].uw[0] + 0x8) = f[12];
        word(call, r[4].uw[0] + 0x18) = f[13];
        word(call, r[4].uw[0] + 0x28) = f[8];
        word(call, r[4].uw[0] + 0x38) = f[1];
        return;
    }

    // sceVu0RotTransPersN(): a leaf (no calls).
    DC_ROUTINE(0x122028, "sceVu0RotTransPersN", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x122038: goto L122038;
        default: break;
        }
        lq(call.ram, r[5].uw[0], &vf[4]);
        lq(call.ram, (r[5].uw[0] + 0x10), &vf[5]);
        lq(call.ram, (r[5].uw[0] + 0x20), &vf[6]);
        lq(call.ram, (r[5].uw[0] + 0x30), &vf[7]);
    L122038:
        lq(call.ram, r[6].uw[0], &vf[8]);
        bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[8], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[8], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[8], 2), 15);
        bozo::vu0::madd(call.ctx, vf[9], acc, vf[7], bozo::vu0::bc(vf[8], 3), 15);
        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[9].u[3]);
        /* vwaitq: Q is ready at once */
        bozo::vu0::mul(call.ctx, vf[9], vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
        {
            const bool c = r[8].ud[0] == 0;
            bozo::vu0::ftoi(vf[10], vf[9], 15, 4);
            if (c)
                goto L122064;
        }
        bozo::vu0::ftoi(vf[10], vf[9], 3, 0);
    L122064:
        sq(call.ram, r[4].uw[0], &vf[10]);
        r[7].ud[0] = sx(r[7].uw[0] - 0x1);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        {
            const bool c = 0 != r[7].ud[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (c)
            {
                if (call.checkpoint(32, 0x122038))
                    return;
                goto L122038;
            }
        }
        return;
    }
    DC_RESUMES(0x122028, 0x122038);

    // sceVu0RotTransPers(): a leaf (no calls).
    DC_ROUTINE(0x122080, "sceVu0RotTransPers", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[4]);
        lq(call.ram, (r[5].uw[0] + 0x10), &vf[5]);
        lq(call.ram, (r[5].uw[0] + 0x20), &vf[6]);
        lq(call.ram, (r[5].uw[0] + 0x30), &vf[7]);
        lq(call.ram, r[6].uw[0], &vf[8]);
        bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[8], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[8], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[8], 2), 15);
        bozo::vu0::madd(call.ctx, vf[9], acc, vf[7], bozo::vu0::bc(vf[8], 3), 15);
        call.ctx->vu0_q_bits = bozo::vu0::div(call.ctx, vf[0].u[3], vf[9].u[3]);
        /* vwaitq: Q is ready at once */
        bozo::vu0::mul(call.ctx, vf[9], vf[9], bozo::vu0::broadcast(call.ctx->vu0_q_bits), 14);
        {
            const bool c = r[7].ud[0] == 0;
            bozo::vu0::ftoi(vf[10], vf[9], 15, 4);
            if (c)
                goto L1220bc;
        }
        bozo::vu0::ftoi(vf[10], vf[9], 3, 0);
    L1220bc:
        sq(call.ram, r[4].uw[0], &vf[10]);
        return;
    }

    // sceVu0ClipScreen(): a leaf (no calls).
    DC_ROUTINE(0x122130, "sceVu0ClipScreen", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        bozo::vu0::sub(call.ctx, vf[4], vf[0], vf[0], 15);
        r[2].ud[0] = 0x45800000;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x4580;
        r[2].ud[0] = r[2].ud[0] << 16;
        lq(call.ram, r[4].uw[0], &vf[7]);
        std::memcpy(&vf[6], &r[2], 16);
        bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
        bozo::vu0::sub(call.ctx, vf[5], vf[7], vf[4], 13);
        bozo::vu0::sub(call.ctx, vf[5], vf[6], vf[7], 12);
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
        r[2].ud[0] = r[2].ud[0] & 0xc0;
        return;
    }

    // sceVu0ClipScreen3(): a leaf (no calls).
    DC_ROUTINE(0x122178, "sceVu0ClipScreen3", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        bozo::vu0::sub(call.ctx, vf[4], vf[0], vf[0], 15);
        r[2].ud[0] = 0x45800000;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x4580;
        r[2].ud[0] = r[2].ud[0] << 16;
        lq(call.ram, r[4].uw[0], &vf[6]);
        lq(call.ram, r[5].uw[0], &vf[8]);
        lq(call.ram, r[6].uw[0], &vf[9]);
        std::memcpy(&vf[7], &r[2], 16);
        bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
        bozo::vu0::sub(call.ctx, vf[5], vf[6], vf[4], 13);
        bozo::vu0::sub(call.ctx, vf[5], vf[7], vf[6], 12);
        bozo::vu0::sub(call.ctx, vf[5], vf[8], vf[4], 13);
        bozo::vu0::sub(call.ctx, vf[5], vf[7], vf[8], 12);
        bozo::vu0::sub(call.ctx, vf[5], vf[9], vf[4], 13);
        bozo::vu0::sub(call.ctx, vf[5], vf[7], vf[9], 12);
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        /* vnop */
        r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
        r[2].ud[0] = r[2].ud[0] & 0xc0;
        return;
    }

    // sceVu0ClipAll(): a leaf (no calls).
    DC_ROUTINE(0x1221d8, "sceVu0ClipAll", leaf, v0)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1221fc: goto L1221fc;
        default: break;
        }
        lq(call.ram, r[7].uw[0], &vf[8]);
        lq(call.ram, r[6].uw[0], &vf[4]);
        lq(call.ram, (r[6].uw[0] + 0x10), &vf[5]);
        lq(call.ram, (r[6].uw[0] + 0x20), &vf[6]);
        lq(call.ram, (r[6].uw[0] + 0x30), &vf[7]);
        lq(call.ram, r[4].uw[0], &vf[9]);
        lq(call.ram, r[5].uw[0], &vf[10]);
        lq(call.ram, r[4].uw[0], &vf[11]);
        lq(call.ram, r[5].uw[0], &vf[12]);
    L1221fc:
        bozo::vu0::mul(call.ctx, acc, vf[4], bozo::vu0::bc(vf[8], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[5], bozo::vu0::bc(vf[8], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[6], bozo::vu0::bc(vf[8], 2), 15);
        bozo::vu0::madd(call.ctx, vf[8], acc, vf[7], bozo::vu0::bc(vf[8], 3), 15);
        bozo::vu0::mul(call.ctx, vf[11], vf[9], bozo::vu0::bc(vf[8], 3), 14);
        bozo::vu0::mul(call.ctx, vf[12], vf[10], bozo::vu0::bc(vf[8], 3), 14);
        /* vnop */
        /* vnop */
        bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
        bozo::vu0::sub(call.ctx, vf[11], vf[8], vf[11], 13);
        bozo::vu0::sub(call.ctx, vf[12], vf[12], vf[8], 13);
        bozo::vu0::move(vf[11], vf[9], 1);
        bozo::vu0::move(vf[12], vf[10], 1);
        /* vnop */
        r[7].ud[0] = sx(r[7].uw[0] + 0x10);
        lq(call.ram, r[7].uw[0], &vf[8]);
        r[8].ud[0] = sx(r[8].uw[0] - 0x1);
        r[2].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
        r[2].ud[0] = r[2].ud[0] & 0xc0;
        if (r[2].ud[0] == 0)
            goto L12225c;
        if (0 != r[8].ud[0])
        {
            if (call.checkpoint(32, 0x1221fc))
                return;
            goto L1221fc;
        }
        r[2].ud[0] = 1;
    L12225c:
        return;
    }
    DC_RESUMES(0x1221d8, 0x1221fc);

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
