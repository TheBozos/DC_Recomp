// A cloth's set-up script (a model's CLOTH block): InitCloth reads it command by command (SearchCommand, GetArg)
// through its table of nine (0x2517A0: each a name and its 16 argument kinds; the handlers at 0x251A10), and the
// handlers fill the cloth being built. What they share (the cloth, its last collision bound, the frame it hangs from,
// the allocator) left guest RAM for the native world (world.h: cloth...), so InitCloth and every handler are here,
// written register by register and resumable at each of their calls. The cloth (CCloth) and its bounds (CBound) stay
// the original's.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kAlloc = 0x1278a0, kNew = 0x127b80, kSearchFrame = 0x128700, kPrintf = 0x104698;
        constexpr uint32_t kOne = 0x3f800000; // 1.0f

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }

        // void Command...(void **args) that copies float arguments to the cloth: args[i]'s word to cloth + at[i].
        template <uint32_t... At>
        void floats(const Call &call)
        {
            auto &r = call.ctx->r;
            const uint32_t args = r[4].uw[0];
            uint32_t i = 0;
            for (const uint32_t at : {At...})
            {
                r[3].ud[0] = sx(word(call, args + 4 * i++));
                call.ctx->fu[0] = word(call, r[3].uw[0]);
                r[3].ud[0] = get(world().clothCloth);
                word(call, r[3].uw[0] + at) = call.ctx->fu[0];
            }
        }
    }

    // CCloth *InitCloth(CFrameVu1 *frame, input_str &in, CDataAlloc2<1> *alloc): a 16 x 16 cloth (CCloth(16, 16,
    // 1.0)) made in the allocator, hung from the frame, then the script's commands until none is left (SearchCommand):
    // each one's arguments read (GetArg, into 16 buffers of 256 bytes at sp + 0x30, their pointers at sp + 0x1030)
    // and its handler called. An unknown command or bad arguments are printed. The cloth (0 without a frame or
    // memory). s1 frame, s0 in; the command's index at sp + 0x107C.
    DC_ROUTINE(0x13f9c0, "InitCloth__FP9CFrameVu1R9input_strP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f9ec: goto allocated;
        case 0x13f9fc: goto made;
        case 0x13fa20: goto built;
        case 0x13fa60: goto skipped;
        case 0x13fa6c: goto buffer;
        case 0x13fa9c: goto command;
        case 0x13fac4: goto next;
        case 0x13faf8: goto read;
        case 0x13fb18: goto handle;
        case 0x13fb3c: goto next;
        case 0x13fb4c: goto searched;
        default: break;
        }
        call.open(0x1080, saves);
        r[17] = r[4], r[16] = r[5];
        w.clothAlloc = as(r[6].uw[0]);
        r[4] = r[6], r[5].ud[0] = 0x856;
        if (call.callGuest(8, kAlloc, 0x13f9ec)) // CDataAlloc2<1>::Alloc
            return;
    allocated:
        r[4].ud[0] = 0x8550, r[5] = r[2];
        if (call.callGuest(8, kNew, 0x13f9fc)) // operator new(size, alloc)
            return;
    made:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = kOne;
            call.ctx->fu[12] = kOne;
            r[4] = r[2], r[5].ud[0] = 0x10, r[6] = r[5];
            if (call.callGuest(8, 0x13cb70, 0x13fa20)) // CCloth::CCloth(16, 16, 1.0)
                return;
        }
    built:
        w.clothCloth = as(r[2].uw[0]);
        w.clothFrame = as(r[17].uw[0]);
        w.clothBoundTail = 0;
        if (r[17].ud[0] == 0 || r[2].ud[0] == 0)
        {
            r[2] = r[0];
            goto done;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x140470, 0x13fa60)) // SkipSpace
            return;
    skipped:
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1u : 0u;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13fa6c))
                return;
        buffer:
            r[2].ud[0] = sx(r[4].uw[0] << 8);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[3].ud[0] = sx(r[2].uw[0] + 0x30);
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x1030) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        goto next;
    command:
        r[3].ud[0] = sx(word(call, call.sp() + 0x107c));
        r[1].ud[0] = sd(r[3].ud[0]) < 9 ? 1u : 0u;
        if (r[1].ud[0] == 0 || sd(r[3].ud[0]) < 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x2991d0); // the unknown command's message
            if (call.callGuest(8, kPrintf, 0x13fac4))
                return;
            goto next;
        }
        r[2].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(0x2517a0 + r[3].uw[0]);
        r[6].ud[0] = sx(call.sp() + 0x1030);
        r[4] = r[16];
        r[5].ud[0] = sx(r[2].uw[0] + 4);
        if (call.callGuest(8, 0x140000, 0x13faf8)) // GetArg
            return;
    read:
        if (r[2].ud[0] != 0)
        {
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = sx(0x2991e8); // the bad arguments' message
                if (call.callGuest(8, kPrintf, 0x13fb18))
                    return;
            }
        handle:
            r[4].ud[0] = sx(call.sp() + 0x1030);
            r[2].ud[0] = sx(word(call, call.sp() + 0x107c));
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(0x251a10 + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, r[2].uw[0], 0x13fb3c)) // the command's handler
                return;
        next:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x107c);
            if (call.callGuest(8, 0x140320, 0x13fb4c)) // SearchCommand
                return;
        searched:
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x13fa9c))
                    return;
                goto command;
            }
        }
        r[2].ud[0] = get(w.clothCloth);
    done:
        call.close(0x1080, saves);
    }
    DC_RESUMES(0x13f9c0, 0x13f9ec, 0x13f9fc, 0x13fa20, 0x13fa60, 0x13fa6c, 0x13fa9c, 0x13fac4, 0x13faf8, 0x13fb18,
               0x13fb3c, 0x13fb4c);

    // SIZE w h: the cloth's columns and rows (+ 0x2C, + 0x30), each held to 1..16.
    DC_ROUTINE(0x13fb80, "CommandSIZE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        const uint32_t args = r[4].uw[0];
        r[3].ud[0] = sx(word(call, args));
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(word(call, args + 4));
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        if (sd(r[5].ud[0]) <= 0)
            r[5].ud[0] = 1;
        r[1].ud[0] = sd(r[5].ud[0]) < 17 ? 1u : 0u;
        if (r[1].ud[0] == 0)
            r[5].ud[0] = 0x10;
        if (sd(r[4].ud[0]) <= 0)
            r[4].ud[0] = 1;
        r[1].ud[0] = sd(r[4].ud[0]) < 17 ? 1u : 0u;
        if (r[1].ud[0] == 0)
            r[4].ud[0] = 0x10;
        r[3].ud[0] = get(world().clothCloth);
        word(call, r[3].uw[0] + 0x2c) = r[5].uw[0];
        r[3].ud[0] = get(world().clothCloth);
        word(call, r[3].uw[0] + 0x30) = r[4].uw[0];
    }

    // FRAME name: the frame the cloth follows (the hung-from frame's SearchFrame, at cloth + 0x3C); when found, its
    // + 0xB0 set to 2 and the cloth's mesh made from the frame's visual (cloth->vtable[+0x24](visual->vtable[+0x10]
    // (), alloc)).
    DC_ROUTINE(0x13fbe0, "CommandFRAME__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x13fbf8: goto found;
        case 0x13fc1c: goto visual;
        case 0x13fc30: goto mesh;
        case 0x13fc4c: goto done;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(word(call, r[4].uw[0]));
        r[4].ud[0] = get(world().clothFrame);
        if (call.callGuest(8, kSearchFrame, 0x13fbf8)) // CFrame::SearchFrame
            return;
    found:
        r[4] = r[2];
        r[3].ud[0] = get(world().clothCloth);
        word(call, r[3].uw[0] + 0x3c) = r[4].uw[0];
        if (r[4].ud[0] == 0)
            goto done;
        r[2].ud[0] = 2;
        *Ptr<uint16_t>{call.ram, r[4].uw[0] + 0xb0} = 2;
        if (call.callGuest(8, 0x12a220, 0x13fc1c)) // CFrameVu1::GetVisual
            return;
    visual:
        r[4] = r[2];
        r[25].ud[0] = sx(word(call, r[2].uw[0] + 8));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x10));
        if (call.callGuest(8, r[25].uw[0], 0x13fc30))
            return;
    mesh:
        r[4].ud[0] = get(world().clothCloth);
        r[5] = r[2];
        r[6].ud[0] = get(world().clothAlloc);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 8));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x24));
        if (call.callGuest(8, r[25].uw[0], 0x13fc4c))
            return;
    done:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x13fbe0, 0x13fbf8, 0x13fc1c, 0x13fc30, 0x13fc4c);

    // NORMAL n, WINDEFFECT w; FOLLOW x y z, K x y z, GRAVITY x y z: the cloth's floats.
    DC_ROUTINE(0x13fc60, "CommandNORMAL__FPPv", leaf, none) { floats<0x58>(call); }
    DC_ROUTINE(0x13fc80, "CommandFOLLOW__FPPv", leaf, none) { floats<0xd0, 0xd4, 0xd8>(call); }
    DC_ROUTINE(0x13fcc0, "CommandK__FPPv", leaf, none) { floats<0xe0, 0xe4, 0xe8>(call); }
    DC_ROUTINE(0x13fd00, "CommandWINDEFFECT__FPPv", leaf, none) { floats<0x54>(call); }
    DC_ROUTINE(0x13fd20, "CommandGRAVITY__FPPv", leaf, none) { floats<0xc0, 0xc4, 0xc8>(call); }

    // POLYDIVE flags: up to 16 characters, each one other than '0' setting its column's flag (cloth + 0x7110 + 4i).
    DC_ROUTINE(0x13fd60, "CommandPOLYDIVE__FPPv", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x13fd70: goto column;
        default: break;
        }
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        r[7] = r[0];
        for (;;)
        {
            r[3].ud[0] = sd(r[7].ud[0]) < 16 ? 1u : 0u;
            if (r[3].ud[0] == 0)
                return;
            if (call.checkpoint(32, 0x13fd70))
                return;
        column:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*at(call.ram, r[6].uw[0], 1))));
            if (r[3].ud[0] == 0)
                return;
            r[3].ud[0] ^= 0x30;
            r[5].ud[0] = r[3].ud[0] != 0 ? 1u : 0u;
            r[4].ud[0] = get(world().clothCloth);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[3].uw[0] + 0x7110) = r[5].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 1);
            r[7].ud[0] = sx(r[7].uw[0] + 1);
        }
    }
    DC_RESUMES(0x13fd60, 0x13fd70);

    // BOUND frame m00 m01 m02 ... m32 radius: a collision bound (CBound(1, 1, 1), 0x130 bytes in the allocator) on the
    // named frame, its matrix from the 12 floats (rows at sp + 0x60, w 1 but the last 0; SetDir), its size the last
    // row's (+ 0x10..), the size's inverses where positive (+ 0x20..), its radius (+ 0x30); appended to the cloth's
    // bounds (the first at cloth + 0x44, each the previous's + 0). s2 args, s1 the bound, s0 the argument read.
    DC_ROUTINE(0x13fdb0, "CommandBOUND__FPPv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        auto arg = [&](uint32_t i) {
            r[2].ud[0] = sx(i << 2);
            r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            return word(call, r[2].uw[0]);
        };
        auto inverse = [&](uint32_t size, int f, uint32_t to) {
            fu[1] = word(call, r[17].uw[0] + size);
            fu[0] = 0;
            const bool atMost = bozo::ps2f::le(fu[1], fu[0]);
            call.leaveCondition(atMost);
            if (atMost)
                return;
            r[3].ud[0] = kOne;
            fu[0] = kOne;
            if (bozo::ps2f::isZero(fu[f]))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            fu[0] = ps2::bits(ps2::div(ps2::value(fu[0]), ps2::value(fu[f])));
            word(call, r[17].uw[0] + to) = fu[0];
        };
        switch (call.from)
        {
        case 0x13fde0: goto allocated;
        case 0x13fdf0: goto made;
        case 0x13fe1c: goto built;
        case 0x13fe4c: goto found;
        case 0x13fe64: goto row;
        case 0x13fef8: goto set;
        default: break;
        }
        call.open(0xa0, saves);
        r[18] = r[4];
        r[4].ud[0] = get(w.clothAlloc);
        r[5].ud[0] = 0x14;
        if (call.callGuest(8, kAlloc, 0x13fde0)) // CDataAlloc2<1>::Alloc
            return;
    allocated:
        r[4].ud[0] = 0x130, r[5] = r[2];
        if (call.callGuest(8, kNew, 0x13fdf0)) // operator new(size, alloc)
            return;
    made:
        r[17] = r[2];
        if (r[17].ud[0] != 0)
        {
            r[2].ud[0] = kOne;
            fu[14] = kOne, fu[12] = kOne, fu[13] = kOne;
            r[4] = r[17];
            if (call.callGuest(8, 0x13dd70, 0x13fe1c)) // CBound::CBound(1, 1, 1)
                return;
        built:
            r[17] = r[2];
        }
        if (r[17].ud[0] == 0)
            goto done;
        r[16] = r[0];
        r[2] = r[16];
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        r[4].ud[0] = get(w.clothFrame);
        if (call.callGuest(8, kSearchFrame, 0x13fe4c)) // CFrame::SearchFrame
            return;
    found:
        r[5] = r[2];
        if (r[5].ud[0] == 0)
            goto done;
        r[4] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1u : 0u;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x13fe64))
                return;
        row:
            fu[0] = arg(r[16].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[3].uw[0] + 0x60) = fu[0];
            fu[0] = arg(r[16].uw[0] + 1);
            word(call, r[3].uw[0] + 0x64) = fu[0];
            fu[0] = arg(r[16].uw[0] + 2);
            word(call, r[3].uw[0] + 0x68) = fu[0];
            r[16].ud[0] = sx(r[16].uw[0] + 3);
            r[2].ud[0] = kOne;
            word(call, r[3].uw[0] + 0x6c) = kOne;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        }
        word(call, call.sp() + 0x6c) = 0;
        r[20].ud[0] = sx(call.sp() + 0x90);
        r[19].ud[0] = sx(call.sp() + 0x94);
        r[4] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7].ud[0] = sx(call.sp() + 0x80);
        r[8].ud[0] = sx(call.sp() + 0x60);
        fu[12] = word(call, r[20].uw[0]);
        fu[13] = word(call, r[19].uw[0]);
        if (call.callGuest(8, 0x13d4c0, 0x13fef8)) // CBound::SetDir
            return;
    set:
        fu[4] = word(call, call.sp() + 0x98);
        fu[3] = word(call, r[19].uw[0]);
        fu[2] = word(call, r[20].uw[0]);
        DC_FIELD(CBound, sizeX, call.ram, r[17].uw[0]) = fu[2];
        DC_FIELD(CBound, sizeY, call.ram, r[17].uw[0]) = fu[3];
        DC_FIELD(CBound, sizeZ, call.ram, r[17].uw[0]) = fu[4];
        inverse(0x10, 2, 0x20);
        inverse(0x14, 3, 0x24);
        inverse(0x18, 4, 0x28);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        fu[0] = word(call, r[3].uw[0]);
        DC_FIELD(CBound, word30, call.ram, r[17].uw[0]) = fu[0];
        r[3].ud[0] = get(w.clothBoundTail);
        if (r[3].ud[0] != 0)
            word(call, r[3].uw[0]) = r[17].uw[0];
        else
        {
            r[3].ud[0] = get(w.clothCloth);
            word(call, r[3].uw[0] + 0x44) = r[17].uw[0];
        }
        w.clothBoundTail = as(r[17].uw[0]);
    done:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x13fdb0, 0x13fde0, 0x13fdf0, 0x13fe1c, 0x13fe4c, 0x13fe64, 0x13fef8);

    // GetPackFileExt(unsigned int *, char *, unsigned int **, int, int *, char **): it calls GetPackFile, strcasecmp.
    DC_ROUTINE(0x13f870, "GetPackFileExt__FPUiPcPPUiiPiPPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x13f8d4: goto L13f8d4;
        case 0x13f8ec: goto L13f8ec;
        case 0x13f928: goto L13f928;
        case 0x13f8bc: goto L13f8bc;
        default: break;
        }
        call.open(0xb0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[23] = r[6];
        r[30] = r[7];
        r[20] = r[8];
        r[19] = r[9];
        r[16] = {};
        r[17] = {};
    L13f8bc:
        r[4] = r[22];
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xac);
        r[7].ud[0] = sx(call.sp() + 0xa8);
        if (call.callGuest(8, 0x13f800, 0x13f8d4)) // GetPackFile
            return;
    L13f8d4:
        r[18] = r[2];
        if (r[18].ud[0] != 0)
        {
            r[5].ud[0] = sx(word(call, call.sp() + 0xac));
            goto L13f910;
        L13f8ec:
            r[3].ud[0] = r[2].ud[0] << 56;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
            r[2].ud[0] = 0x2e;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            }
            else
            {
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L13f910:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x13f8ec))
                        return;
                    goto L13f8ec;
                }
            }
            r[4] = r[21];
            if (call.callGuest(8, 0x105238, 0x13f928)) // strcasecmp
                return;
        L13f928:
            if (r[2].ud[0] != 0)
                goto L13f974;
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[23].uw[0] + r[4].uw[0]);
            word(call, r[2].uw[0]) = r[18].uw[0];
            if (r[19].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
            }
            if (r[20].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0xa8));
                r[2].ud[0] = sx(r[20].uw[0] + r[4].uw[0]);
                word(call, r[2].uw[0]) = r[3].uw[0];
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            L13f974:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                if (call.checkpoint(32, 0x13f8bc))
                    return;
                goto L13f8bc;
            }
        }
        r[2] = r[16];
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x13f870, 0x13f8d4, 0x13f8ec, 0x13f928, 0x13f8bc);

    // GetArg(input_str &, int *, void **): it calls SkipSpace, CheckChar, strcpy, atoi, atof, dptofp.
    DC_ROUTINE(0x140000, "GetArg__FR9input_strPiPPv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x140038: goto L140038;
        case 0x140050: goto L140050;
        case 0x140088: goto L140088;
        case 0x140100: goto L140100;
        case 0x14009c: goto L14009c;
        case 0x140174: goto L140174;
        case 0x1401cc: goto L1401cc;
        case 0x1401e0: goto L1401e0;
        case 0x14022c: goto L14022c;
        case 0x14024c: goto L14024c;
        case 0x1402b0: goto L1402b0;
        case 0x1402bc: goto L1402bc;
        case 0x140078: goto L140078;
        default: break;
        }
        call.open(0x180, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (call.callGuest(8, 0x140470, 0x140038)) // SkipSpace
            return;
    L140038:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[19] = {};
        L140050:
            r[2] = r[19];
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x140050))
                    return;
                goto L140050;
            }
            r[21] = {};
            goto L1402e0;
        L140078:
            r[22] = {};
            r[4] = r[18];
            if (call.callGuest(8, 0x140470, 0x140088)) // SkipSpace
                return;
        L140088:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1402f4;
            }
        L14009c:
            r[2].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[18].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[20].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(InputText, pos, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[18].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L1400d0;
        L1400d0:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1402f4;
            }
            r[2].ud[0] = 0x2c;
            if (r[20].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = r[20].ud[0] << 56;
                r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
                if (call.callGuest(8, 0x140510, 0x140100)) // CheckChar
                    return;
            L140100:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[22].uw[0] + call.sp());
                    byte(call, r[2].uw[0] + 0x80) = static_cast<uint8_t>(r[20].uw[0]);
                    r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                    if (call.checkpoint(32, 0x14009c))
                        return;
                    goto L14009c;
                }
            }
            r[2].ud[0] = sx(r[22].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0x80) = static_cast<uint8_t>(0);
            r[20].ud[0] = sx(r[21].uw[0] << 2);
            r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[22].ud[0] = 1;
                if (r[3].ud[0] != r[22].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L1402d0;
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0x80)));
                    r[2].ud[0] = 0x22;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        goto L1402f4;
                    }
                L140174:
                    r[2].ud[0] = sx(r[22].uw[0] + call.sp());
                    r[4].ud[0] = sx(r[2].uw[0] + 0x80);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                    r[2].ud[0] = 0x22;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        byte(call, r[4].uw[0]) = static_cast<uint8_t>(0);
                    }
                    else
                    {
                        if (r[3].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(0xffffffff);
                            goto L1402f4;
                        }
                        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                        if (call.checkpoint(32, 0x140174))
                            return;
                        goto L140174;
                    }
                    r[2].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                    r[4].ud[0] = sx(word(call, r[2].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0x81);
                    if (call.callGuest(8, 0x105568, 0x1401cc)) // strcpy
                        return;
                L1401cc:
                    goto L1402dc;
                }
                r[22] = {};
                goto L140210;
            L1401e0:
                r[3].ud[0] = r[2].ud[0] << 56;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[3].ud[0]) < 58 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto L14020c;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L1402f4;
            L14020c:
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            L140210:
                r[2].ud[0] = sx(r[22].uw[0] + call.sp());
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x80)));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1401e0))
                        return;
                    goto L1401e0;
                }
                r[4].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x100238, 0x14022c)) // atoi
                    return;
            L14022c:
                r[3].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                word(call, r[3].uw[0]) = r[2].uw[0];
            }
            else
            {
                r[22] = {};
                goto L140294;
            L14024c:
                r[3].ud[0] = r[2].ud[0] << 56;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                r[2].ud[0] = sd(r[3].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[3].ud[0]) < 58 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto L140290;
                }
                r[2].ud[0] = 0x2e;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x2d;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                        goto L1402f4;
                    }
                }
            L140290:
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            L140294:
                r[2].ud[0] = sx(r[22].uw[0] + call.sp());
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x80)));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x14024c))
                        return;
                    goto L14024c;
                }
                r[4].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x100218, 0x1402b0)) // atof
                    return;
            L1402b0:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x1402bc)) // dptofp
                    return;
            L1402bc:
                r[2].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                word(call, r[2].uw[0]) = f[0];
                goto L1402dc;
            L1402d0:
                r[2].ud[0] = sx(0xffffffff);
                goto L1402f4;
            }
        L1402dc:
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L1402e0:
            r[2].ud[0] = sx(r[19].uw[0] - 0x1);
            r[2].ud[0] = sd(r[21].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x140078))
                    return;
                goto L140078;
            }
            r[2].ud[0] = 1;
        }
    L1402f4:
        goto out;
    out:
        call.close(0x180, saves);
    }
    DC_RESUMES(0x140000, 0x140038, 0x140050, 0x140088, 0x140100, 0x14009c, 0x140174, 0x1401cc, 0x1401e0, 0x14022c,
               0x14024c, 0x1402b0, 0x1402bc, 0x140078);

    // SearchCommand(input_str &, int *): it calls SkipSpace, CheckChar, strcmp.
    DC_ROUTINE(0x140320, "SearchCommand__FR9input_strPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x140348: goto L140348;
        case 0x1403b8: goto L1403b8;
        case 0x140360: goto L140360;
        case 0x140410: goto L140410;
        case 0x1403e8: goto L1403e8;
        default: break;
        }
        call.open(0x150, saves);
        r[19] = r[4];
        r[18] = r[5];
        if (call.callGuest(8, 0x140470, 0x140348)) // SkipSpace
            return;
    L140348:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
        L140360:
            r[2].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[19].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = byte(call, r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(InputText, pos, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[19].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L140394;
        L140394:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L140444;
            }
            r[4].ud[0] = r[17].ud[0] << 56;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
            if (call.callGuest(8, 0x140510, 0x1403b8)) // CheckChar
                return;
        L1403b8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] + call.sp());
                byte(call, r[2].uw[0] + 0x50) = static_cast<uint8_t>(r[17].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                if (call.checkpoint(32, 0x140360))
                    return;
                goto L140360;
            }
            r[2].ud[0] = sx(r[16].uw[0] + call.sp());
            byte(call, r[2].uw[0] + 0x50) = static_cast<uint8_t>(0);
            r[16] = {};
            goto L14042c;
        L1403e8:
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = 0x2517a0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0]));
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x105420, 0x140410)) // strcmp
                return;
        L140410:
            if (r[2].ud[0] == 0)
            {
                word(call, r[18].uw[0]) = r[16].uw[0];
                r[2].ud[0] = 1;
                goto L140444;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L14042c:
            r[2].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1403e8))
                    return;
                goto L1403e8;
            }
            r[2].ud[0] = 0xa;
            word(call, r[18].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L140444:
        goto out;
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x140320, 0x140348, 0x1403b8, 0x140360, 0x140410, 0x1403e8);

    // SkipSpace(input_str &): it calls CheckChar.
    DC_ROUTINE(0x140470, "SkipSpace__FR9input_str", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1404a8: goto L1404a8;
        case 0x140498: goto L140498;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[16].ud[0] = sx(DC_FIELD(InputText, text, call.ram, r[4].uw[0]));
        r[17].ud[0] = sx(DC_FIELD(InputText, pos, call.ram, r[4].uw[0]));
        goto L1404b4;
    L140498:
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (call.callGuest(8, 0x140510, 0x1404a8)) // CheckChar
            return;
    L1404a8:
        if (r[2].ud[0] == 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1404b4:
            r[2].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
            r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x140498))
                    return;
                goto L140498;
            }
        }
        DC_FIELD(InputText, pos, call.ram, r[18].uw[0]) = r[17].uw[0];
        r[2].ud[0] = sx(DC_FIELD(InputText, size, call.ram, r[18].uw[0]));
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x140470, 0x1404a8, 0x140498);
}
