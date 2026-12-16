// Dark Cloud decompilation: how decompiled routines reach the game's memory and registers (decomp/README.md).
//
// A decompiled routine is ordinary C++ over typed views of the game's data. The data still lives in the guest's
// 32 MB of RAM for now (the recompiled code around it reads it there); a view is a C++ struct laid out exactly as the
// game's, placed over those bytes. The PS2 is little-endian like the PC, so a view reads and writes the bytes in place.
#pragma once

#include "bozo/context.h"
#include "bozo/ops_mem.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace dc::decomp
{
    // The guest's flat memory: RAM at 0, its uncached and kernel mirrors folded onto it, the scratchpad after it.
    // Anything else (hardware registers) is never reached through a view: a routine touching it stays recompiled.
    inline uint8_t *at(uint8_t *ram, uint32_t address, uint32_t size)
    {
        uint32_t a = address;
        if (a >= 0x20000000u && a < 0x40000000u) // uncached (0x2...) and uncached-accelerated (0x3...) mirrors
            a &= 0x0FFFFFFFu;
        else if (a >= 0x80000000u && a < 0xC0000000u) // kseg0 / kseg1
            a &= 0x1FFFFFFFu;
        if (a + size <= bozo::kRamSize && a + size >= a)
            return ram + a;
        if (a - bozo::kScratchpadAt <= bozo::kScratchpadSize - size)
            return ram + bozo::kScratchpadInFlat + (a - bozo::kScratchpadAt);
        std::abort(); // not RAM: a decompiled routine must not get here (the recompiled one handles devices)
    }

    // A guest pointer: the 32-bit address, typed. `->` and `*` reach the view over the bytes.
    template <typename T>
    struct Ptr
    {
        uint8_t *ram;
        uint32_t address;
        T *get() const { return reinterpret_cast<T *>(at(ram, address, sizeof(T))); }
        T *operator->() const { return get(); }
        T &operator*() const { return *get(); }
        explicit operator bool() const { return address != 0; }
    };

    // The 128-bit and float vector types the game's classes keep (CVector3<float> is padded to 16 bytes, aligned).
    struct alignas(16) Vec4
    {
        float x, y, z, w;
        float &operator[](int i) { return (&x)[i]; }
        float operator[](int i) const { return (&x)[i]; }
    };
    static_assert(sizeof(Vec4) == 16);
    // sceVu0FMATRIX: four rows of four floats (a point is a row: p' = p.x * row[0] + ... + p.w * row[3]).
    struct alignas(16) Mat4
    {
        Vec4 row[4];
    };
    static_assert(sizeof(Mat4) == 64);

    // The calling convention (CodeWarrior's EE ABI), as a decompiled routine sees it: integer and pointer arguments in
    // a0-a3 then t0-t3, floats in f12-f19, results in v0 (and v1) or f0; s0-s7, fp, gp, sp, ra and f20-f31 survive a
    // call. A struct passed by value (CVector3<float>) comes as the address of a copy the caller made.
    struct Call
    {
        uint8_t *ram;
        R5900Context *ctx;
        Runtime *rt;

        uint32_t arg(int i) const { return ctx->r[(i < 4 ? 4 : 8) + (i & 3)].uw[0]; }
        float farg(int i) const { return ctx->f[12 + i]; }
        uint32_t fargBits(int i) const { return ctx->fu[12 + i]; }
        template <typename T>
        Ptr<T> ptr(int i) const { return Ptr<T>{ram, arg(i)}; }
        // A 128-bit vector at an argument's address, as lq/sq reach it: the address's low 4 bits are ignored.
        Ptr<Vec4> quad(int i) const { return Ptr<Vec4>{ram, arg(i) & ~15u}; }

        // Results: written as the original's instructions write them (addiu/lw sign-extend into the 64-bit register).
        void ret(uint32_t v) const { ctx->r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        void retBits(uint32_t bits) const { ctx->fu[0] = bits; }
        void retFloat(float f) const { std::memcpy(&ctx->fu[0], &f, 4); }

        uint32_t returnAddress() const { return ctx->r[31].uw[0]; }

        // The temporaries the original leaves (see install.cpp, "The differential check": a dead register can reach
        // memory). Kept apart from the reading code, in a block of their own at the routine's end.
        void leave(int r, uint32_t v) const { ctx->r[r].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        void leave64(int r, uint64_t v) const { ctx->r[r].ud[0] = v; }
        void leaveQuad(int r, const void *q) const { std::memcpy(&ctx->r[r], q, 16); }
        void leaveCopy(int to, int from) const { ctx->r[to] = ctx->r[from]; } // a 128-bit move (paddub/por)
        void leaveF(int f, float v) const { std::memcpy(&ctx->fu[f], &v, 4); }
        void leaveFBits(int f, uint32_t bits) const { ctx->fu[f] = bits; }
        // The FPU's condition bit (FCR31.C), as a c.*.s compare leaves it.
        void leaveCondition(bool c) const { ctx->fcr31 = c ? (ctx->fcr31 | (1u << 23)) : (ctx->fcr31 & ~(1u << 23)); }
        // A VU0 register the original leaves for a later routine to read (pre_trance_normal's matrix in vf10-vf13).
        void leaveVf(int vf, const void *q) const { std::memcpy(&ctx->vu0_vf[vf], q, 16); }
        void readVf(int vf, void *q) const { std::memcpy(q, &ctx->vu0_vf[vf], 16); }
        uint32_t sp() const { return ctx->r[29].uw[0]; }
        // A global the game addresses from gp (its small-data area): gp + offset, the offset as in the instruction.
        uint32_t gpRelative(int16_t offset) const { return ctx->r[28].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(offset)); }

        // The EE time the original charges at one of its calls (its `bozo::checkpoint(..., cycles, ...)` there): a
        // decompiled routine charges the same, call by call, so the clock moves as the original's (decomp/README.md,
        // "Routines that call others"). No event is taken here: they wait for the caller's next checkpoint, as they
        // do when the original runs inside a binding.
        void charge(uint32_t cycles) const
        {
            ctx->cycles += cycles;
            ++ctx->checkpoints;
        }
    };

    // A call to guest code (a recompiled routine, or anything bound at the address) from a decompiled routine, the
    // way its original makes it: the original's charge at the call site, then the routine run to its return on a copy
    // of the context, so it never stops or leaves half-way (BozoEngine kernel.md section 3b: guest code on an
    // override's own context takes no event and makes no stop; the events due wait for the thread's next checkpoint).
    // The EE time it charged is then the thread's. Registers start as the caller's (s0-s7, gp, fp as they are);
    // set the arguments, run, read the results.
    class GuestCall
    {
    public:
        // `cycles`: the original's charge at the call; `site`: the original's return address there (ra for the call).
        GuestCall(const Call &call, uint32_t target, uint32_t site, uint32_t cycles);
        ~GuestCall();
        GuestCall &arg(int i, uint32_t v);
        GuestCall &farg(int i, float v);
        // The callee's sp: the original's frame (`addiu sp, sp, -size` at its entry), so the callee's frame is where
        // the original's callee had it.
        GuestCall &frame(uint32_t size);
        GuestCall &run();
        uint32_t v0() const;
        float f0() const;

    private:
        const Call &call_;
        R5900Context *regs_;
        uint32_t target_, site_, cycles_;
    };
}
