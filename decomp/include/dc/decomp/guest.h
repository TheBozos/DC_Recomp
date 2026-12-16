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
    };
    static_assert(sizeof(Vec4) == 16);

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
    };
}
