// The game's C library (newlib's, linked into the ELF): what is left of it here. BozoEngine's shared library routines
// answer the rest (decomp/src/shared.cpp: the string routines, stdio, strtod and strtol, libm, libgcc's soft float and
// 64-bit division, the CodeWarrior exception runtime, the start-up code), and the engine itself the functions it takes
// by name (memcpy, malloc...). These two, the float kernels of sinf and cosf, are the engine's too (DC_REPLACED): written
// out all the same, never bound.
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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
    }

    // __kernel_cosf(): a leaf (no calls).
    DC_ROUTINE(0x11bd78, "__kernel_cosf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[2].ud[0] = sx(f[12]);
        r[4].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = 0x7fff0000;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[2].ud[0] = 0x31ff0000;
        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            f[6] = bozo::fmul(call.ctx, f[12], f[12]);
        }
        else
        {
            f[0] = bozo::ps2f::toInt(f[12]);
            r[2].ud[0] = sx(f[0]);
            if (r[2].ud[0] != 0)
            {
                f[6] = bozo::fmul(call.ctx, f[12], f[12]);
                goto L11bdc8;
            }
            r[1].ud[0] = 0x3f800000;
            f[0] = r[1].uw[0];
            return;
        }
    L11bdc8:
        r[1].ud[0] = 0xffffffffad470000ull;
        r[1].ud[0] = r[1].ud[0] | 0xd74e;
        f[0] = r[1].uw[0];
        r[1].ud[0] = 0x310f0000;
        r[1].ud[0] = r[1].ud[0] | 0x74f6;
        f[2] = r[1].uw[0];
        r[2].ud[0] = 0x3e990000;
        r[1].ud[0] = 0xffffffffb4930000ull;
        r[1].ud[0] = r[1].ud[0] | 0xf27c;
        f[3] = r[1].uw[0];
        r[2].ud[0] = r[2].ud[0] | 0x9999;
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        r[1].ud[0] = 0x37d00000;
        r[1].ud[0] = r[1].ud[0] | 0xd01;
        f[1] = r[1].uw[0];
        r[1].ud[0] = 0xffffffffbab60000ull;
        r[1].ud[0] = r[1].ud[0] | 0xb61;
        f[4] = r[1].uw[0];
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        r[1].ud[0] = 0x3d2a0000;
        r[1].ud[0] = r[1].ud[0] | 0xaaab;
        f[5] = r[1].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[2]);
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[3]);
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[4]);
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[5]);
        {
            const bool c = r[2].ud[0] != 0;
            f[1] = bozo::fmul(call.ctx, f[6], f[0]);
            if (c)
                goto L11be78;
        }
        f[1] = bozo::fmul(call.ctx, f[6], f[1]);
        r[1].ud[0] = 0x3f000000;
        f[0] = r[1].uw[0];
        f[2] = bozo::fmul(call.ctx, f[12], f[13]);
        r[1].ud[0] = 0x3f800000;
        f[3] = r[1].uw[0];
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        f[1] = bozo::fsub(call.ctx, f[1], f[2]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fsub(call.ctx, f[3], f[0]);
        return;
    L11be78:
        r[2].ud[0] = 0x3f480000;
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        {
            const bool c = r[2].ud[0] == 0;
            r[2].ud[0] = 0xffffffffff000000ull;
            if (c)
                goto L11be94;
        }
        r[2].ud[0] = 0x3e900000;
        goto L11be98;
    L11be94:
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
    L11be98:
        r[1].ud[0] = 0x3f000000;
        f[0] = r[1].uw[0];
        f[2] = bozo::fmul(call.ctx, f[6], f[1]);
        f[3] = bozo::fmul(call.ctx, f[12], f[13]);
        r[1].ud[0] = 0x3f800000;
        f[1] = r[1].uw[0];
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        f[4] = r[2].uw[0];
        f[2] = bozo::fsub(call.ctx, f[2], f[3]);
        f[0] = bozo::fsub(call.ctx, f[0], f[4]);
        f[1] = bozo::fsub(call.ctx, f[1], f[4]);
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        return;
    }
    DC_REPLACED(0x11bd78); // the engine answers it by name

    // __kernel_sinf(): a leaf (no calls).
    DC_ROUTINE(0x11c820, "__kernel_sinf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[5].ud[0] = r[4].ud[0] + 0;
        r[2].ud[0] = sx(f[12]);
        r[4].ud[0] = r[2].ud[0] + 0;
        r[3].ud[0] = 0x7fff0000;
        r[3].ud[0] = r[3].ud[0] | 0xffff;
        r[2].ud[0] = 0x31ff0000;
        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
        r[2].ud[0] = r[2].ud[0] | 0xffff;
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            f[5] = bozo::fmul(call.ctx, f[12], f[12]);
        }
        else
        {
            f[0] = bozo::ps2f::toInt(f[12]);
            r[2].ud[0] = sx(f[0]);
            if (r[2].ud[0] != 0)
            {
                f[5] = bozo::fmul(call.ctx, f[12], f[12]);
                goto L11c868;
            }
            f[0] = f[12];
            return;
        }
    L11c868:
        r[1].ud[0] = 0x2f2e0000;
        r[1].ud[0] = r[1].ud[0] | 0xc9d3;
        f[0] = r[1].uw[0];
        r[1].ud[0] = 0xffffffffb2d70000ull;
        r[1].ud[0] = r[1].ud[0] | 0x2f34;
        f[1] = r[1].uw[0];
        r[1].ud[0] = 0x36380000;
        r[1].ud[0] = r[1].ud[0] | 0xef1b;
        f[2] = r[1].uw[0];
        f[0] = bozo::fmul(call.ctx, f[5], f[0]);
        r[1].ud[0] = 0xffffffffb9500000ull;
        r[1].ud[0] = r[1].ud[0] | 0xd01;
        f[3] = r[1].uw[0];
        r[1].ud[0] = 0x3c080000;
        r[1].ud[0] = r[1].ud[0] | 0x8889;
        f[4] = r[1].uw[0];
        f[6] = bozo::fmul(call.ctx, f[5], f[12]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        f[0] = bozo::fmul(call.ctx, f[5], f[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[2]);
        f[0] = bozo::fmul(call.ctx, f[5], f[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[3]);
        f[0] = bozo::fmul(call.ctx, f[5], f[0]);
        {
            const bool c = r[5].ud[0] != 0;
            f[1] = bozo::fadd(call.ctx, f[0], f[4]);
            if (c)
                goto L11c8ec;
        }
        f[0] = bozo::fmul(call.ctx, f[5], f[1]);
        r[1].ud[0] = 0xffffffffbe2a0000ull;
        r[1].ud[0] = r[1].ud[0] | 0xaaab;
        f[1] = r[1].uw[0];
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        f[0] = bozo::fmul(call.ctx, f[6], f[0]);
        f[0] = bozo::fadd(call.ctx, f[12], f[0]);
        return;
    L11c8ec:
        r[1].ud[0] = 0x3f000000;
        f[0] = r[1].uw[0];
        f[2] = bozo::fmul(call.ctx, f[6], f[1]);
        r[1].ud[0] = 0xffffffffbe2a0000ull;
        r[1].ud[0] = r[1].ud[0] | 0xaaab;
        f[1] = r[1].uw[0];
        f[0] = bozo::fmul(call.ctx, f[13], f[0]);
        f[1] = bozo::fmul(call.ctx, f[6], f[1]);
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        f[0] = bozo::fmul(call.ctx, f[5], f[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[13]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fsub(call.ctx, f[12], f[0]);
        return;
    }
    DC_REPLACED(0x11c820); // the engine answers it by name

}
