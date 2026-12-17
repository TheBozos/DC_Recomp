// The Sony system libraries the game links (libkernel's helpers, libgraph, libcdvd, libsif's RPC client, libsdr's
// remote client, the file I/O client): the routines the engine's own handlers do not take, as the original runs them.
// The kernel itself (its syscalls) and the IOP stay the engine's: a syscall here calls it as the original does.
// Hardware registers (INTC_STAT) are reached through the engine's memory map, as the generated code reaches them.
#include "dc/decomp/routine.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        // A hardware register (INTC_STAT, 0x1000F000), as the original's lw / sw reach it: through the engine's memory
        // map, as the generated code does (no view holds one).
        uint32_t ioWord(const Call &call, uint32_t a) { return bozo::load<uint32_t>(call.ram, call.ctx, call.rt, a); }
        void setIoWord(const Call &call, uint32_t a, uint32_t v)
        {
            bozo::store<uint32_t>(call.ram, call.ctx, call.rt, a, v);
        }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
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
        call.callGuest(8, 0x109648, r[31].uw[0]); // cd_callback, a tail call (it returns to the caller)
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
        call.callGuest(8, 0x114b30, r[31].uw[0]); // _sceSDC, a tail call (it returns to the caller)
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
        call.callGuest(8, 0x114c68, r[31].uw[0]); // _sceIDC, a tail call (it returns to the caller)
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
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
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
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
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
        call.callGuest(8, 0x115560, r[31].uw[0]); // kputs, a tail call (it returns to the caller)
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
        call.callGuest(8, 0x115aa8, r[31].uw[0]); // kputchar, a tail call (it returns to the caller)
        return;
    L115bb8:
        r[31].ud[0] = dword(call, call.sp());
        call.callGuest(8, 0x115aa8, r[31].uw[0]); // kputchar, a tail call (it returns to the caller)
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
        call.callGuest(8, 0x116450, r[31].uw[0]); // kprintf, a tail call (it returns to the caller)
        return;
    L115e68:
        r[4].ud[0] = 0x290000;
        r[31].ud[0] = dword(call, call.sp() + 0x30);
        r[4].ud[0] = 0x297f20;
        r[18].ud[0] = dword(call, call.sp() + 0x20);
        r[17].ud[0] = dword(call, call.sp() + 0x10);
        r[16].ud[0] = dword(call, call.sp());
        call.callGuest(8, 0x116450, r[31].uw[0]); // kprintf, a tail call (it returns to the caller)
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
        call.callGuest(8, 0x116a38, r[31].uw[0]); // isceSifSendCmd, a tail call (it returns to the caller)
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
        call.callGuest(8, 0x116a38, r[31].uw[0]); // isceSifSendCmd, a tail call (it returns to the caller)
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
}
