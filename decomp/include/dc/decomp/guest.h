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
#include <initializer_list>

namespace dc::decomp
{
    // What the native routines run on (game.h): the game's memory and the thread's registers (for the calling convention
    // only).
    struct Machine
    {
        uint8_t *ram = nullptr;
        R5900Context *ctx = nullptr;
        Runtime *rt = nullptr;
        uint32_t site = 0; // where the running routine's calls return to (kNativeSites)
        // The running routine. One that called itself by name returns to another routine through the dispatcher, as the
        // generated code does (Call::recursedReturn), unless a stop has taken it off its caller's stack since.
        struct Level
        {
            uint32_t address;
            bool inner;            // called by itself
            Level *up;             // the native routine under it
            bool recursed = false; // has called itself
            uint32_t from = 0, told[2] = {0, 0}; // the call it makes, for the port's hooks (Function::from)
        };
        Level *level = nullptr;
    };
    extern Machine g_machine;

    // A block of guest RAM that lives natively (record.h: the save record, the town's villagers, the bones...):
    // native while `native` is set. Each holds whole host pages; g_blocksLo and g_blocksSpan bound them all (guest
    // addresses, g_blocksLo on a host page), and g_blockPage gives each host page there its block (index + 1, 0 for
    // none): one test keeps every other address fast, one lookup finds the block.
    struct NativeBlock
    {
        uint32_t lo, size;
        uint8_t *native;
    };
    // The blocks (record.cpp's kSpecs, each in its chunks): an engine service that reaches a region (a file read into
    // the data arena, a sound bank sent from it) takes one chunk out, not the whole region. 64 at most (the record's
    // masks are 64 bits).
    constexpr int kBlocks = 64;
    constexpr uint32_t kBlockPages = 8192; // up to 32 MB: the data arena reaches from 0x2AB080
    extern NativeBlock g_blocks[kBlocks];
    extern uint32_t g_blocksLo, g_blocksSpan;
    extern uint8_t g_blockPage[kBlockPages];

    // The native home of `size` bytes at a (RAM) guest address, if native blocks hold them all now: one, or a region's
    // chunks after it (an object across a chunk's end), each home, which lie one after the other in the region's pool.
    inline uint8_t *nativeAt(uint32_t a, uint32_t size)
    {
        const uint32_t o = a - g_blocksLo;
        if (o < g_blocksSpan)
            if (const uint8_t k = g_blockPage[o >> 12])
            {
                const NativeBlock &b = g_blocks[k - 1];
                const uint32_t at = a - b.lo;
                if (!b.native || at >= b.size)
                    return nullptr;
                if (size <= b.size - at)
                    return b.native + at;
                uint32_t need = size - (b.size - at), end = b.lo + b.size;
                const uint8_t *expect = b.native + b.size;
                for (int n = k; n < kBlocks; ++n)
                {
                    const NativeBlock &c = g_blocks[n];
                    if (c.lo != end || c.native != expect)
                        break;
                    if (need <= c.size)
                        return b.native + at;
                    need -= c.size, end += c.size, expect += c.size;
                }
            }
        return nullptr;
    }

    // The guest's flat memory: RAM at 0, its uncached and kernel mirrors folded onto it, the scratchpad after it.
    // Anything else (hardware registers) is never reached through a view: a routine touching it stays recompiled.
    // A native block's pages reach its native home while it is there (an access across its end reaches the guest
    // pages, whose fault brings the block back there first).
    inline uint8_t *at(uint8_t *ram, uint32_t address, uint32_t size)
    {
        uint32_t a = address;
        if (a >= 0x20000000u && a < 0x40000000u) // uncached (0x2...) and uncached-accelerated (0x3...) mirrors
            a &= 0x0FFFFFFFu;
        else if (a >= 0x80000000u && a < 0xC0000000u) // kseg0 / kseg1
            a &= 0x1FFFFFFFu;
        if (uint8_t *p = nativeAt(a, size))
            return p;
        if (a + size <= bozo::kRamSize && a + size >= a)
            return ram + a;
        if (a - bozo::kScratchpadAt <= bozo::kScratchpadSize - size)
            return ram + bozo::kScratchpadInFlat + (a - bozo::kScratchpadAt);
        std::abort(); // not RAM: a decompiled routine must not get here (the recompiled one handles devices)
    }

    // lq and sq: the 16 bytes at the address with its low 4 bits cleared, wherever they live (at(): a native block's
    // home, else guest RAM or the scratchpad).
    inline void lq(uint8_t *ram, uint32_t address, void *out) { std::memcpy(out, at(ram, address & ~15u, 16), 16); }
    inline void sq(uint8_t *ram, uint32_t address, const void *in) { std::memcpy(at(ram, address & ~15u, 16), in, 16); }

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

    // The 128-bit and float vector types the game's classes keep (CVector3<float> is padded to 16 bytes). Not alignas(16):
    // the game copies some by halves at addresses that are multiples of 8 only, and GCC would use an aligned move.
    struct Vec4
    {
        float x, y, z, w;
        float &operator[](int i) { return (&x)[i]; }
        float operator[](int i) const { return (&x)[i]; }
    };
    static_assert(sizeof(Vec4) == 16);
    // sceVu0FMATRIX: four rows of four floats (a point is a row: p' = p.x * row[0] + ... + p.w * row[3]).
    struct Mat4
    {
        Vec4 row[4];
    };
    static_assert(sizeof(Mat4) == 64);

    // DC_STACK_JUNK=<word> (hexadecimal, a test's): each routine's frame filled with that word as it opens. What differs
    // between two runs with two words is what the original leaves uninitialised (decomp/tools/junk.py).
    inline const uint32_t *g_junk = nullptr;
    void fillFrame(uint8_t *ram, uint32_t sp, uint32_t size);

    // The calling convention (CodeWarrior's EE ABI), as a decompiled routine sees it: integer and pointer arguments in
    // a0-a3 then t0-t3, floats in f12-f19, results in v0 (and v1) or f0; s0-s7, fp, gp, sp, ra and f20-f31 survive a
    // call. A struct passed by value (CVector3<float>) comes as the address of a copy the caller made.
    struct Call
    {
        uint8_t *ram;
        R5900Context *ctx;
        Runtime *rt;
        // Where the routine starts: 0 at its entry, else one of its labels (DC_RESUMES) where the thread runs on after
        // a stop inside it, from the guest state the original has there (registers, its frame).
        uint32_t from = 0;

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

        // ---- Stopping where the original stops ----------------------------------------------------------------------
        // The thread may stop at any of the original's checkpoints (an event due), and then runs on from there in the
        // recompiled original (BozoEngine kernel.md section 3b: code under an override leaves at a checkpoint, the stop
        // taken once the override returns). So at each checkpoint a decompiled routine has the registers, sp and its
        // stack frame as the original has them at that pc, and when it leaves it returns at once (`left()`), changing
        // nothing more. Its own C++ state is then dropped: the thread goes on from the guest state alone, in the
        // original, or in the routine again (`from`) at a label it declares with DC_RESUMES.

        // A register saved in the original's frame (sq reg, offset(sp)).
        struct Save
        {
            int reg;
            uint32_t offset;
        };
        // The original's prologue (addiu sp, sp, -size; the saves) and epilogue (the loads back; addiu sp, sp, size).
        void open(uint32_t size, std::initializer_list<Save> saves) const
        {
            const uint32_t sp = this->sp() - size;
            if (g_junk) [[unlikely]]
                fillFrame(ram, sp, size);
            ctx->r[29].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sp)));
            for (const Save &s : saves)
                std::memcpy(at(ram, sp + s.offset, 16), &ctx->r[s.reg], 16);
        }
        void close(uint32_t size, std::initializer_list<Save> saves) const
        {
            const uint32_t sp = this->sp();
            for (const Save &s : saves)
                std::memcpy(&ctx->r[s.reg], at(ram, sp + s.offset, 16), 16);
            ctx->r[29].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sp + size)));
        }
        // One of the original's checkpoints: its cycles charged; true when the thread leaves here, ctx->pc = `pc`.
        bool checkpoint(uint32_t cycles, uint32_t pc) const;
        // A call of the original's (jal callee, return address site): ra set, its checkpoint before the callee (the
        // arguments already set). True: the thread leaves before the callee. Then the routine runs the callee's work.
        bool callSite(uint32_t cycles, uint32_t callee, uint32_t site) const
        {
            ctx->r[31].ud[0] = site;
            return checkpoint(cycles, callee);
        }
        // A call to guest code (a recompiled routine, or anything bound at the address) as the original makes it: the
        // call site, then the callee on the thread's context, which may leave in it. True: the thread left.
        bool callGuest(uint32_t cycles, uint32_t callee, uint32_t site) const;
        // A tail call as the generated code makes one to a known function (j callee, the frame already popped): no
        // checkpoint, no cycles; the callee returns to the caller's return address (ra). True: the thread left.
        bool tailCall(uint32_t callee) const;
        // The callee entered, on the thread's context or the check's copy (callGuest's and tailCall's common part).
        bool enter(uint32_t callee, uint32_t site) const;
        // A jump through a register (a jump table's, a tail call's), its checkpoint charged: as the generated code
        // makes it, back to the dispatcher, which runs the thread on from `target` (one of the routine's labels: a
        // dispatch charged, the events due taken there). True: the thread left. False where guest code cannot leave
        // (the check's sides, an override's own context): the routine jumps in place.
        bool jump(uint32_t target) const;
        // A function that calls itself, as the generated code runs one (its `recursed`): an invocation that made such a
        // call returns through the dispatcher (a stop at its return address) unless it returns to one of `own`, its
        // calls to itself (a nested invocation returning), or runs in a port's out-call (the jump to ra is a return
        // there). After the routine's close, ra restored; true: the thread left (ctx->pc its return address).
        bool recursedReturn(bool recursed, std::initializer_list<uint32_t> own) const;
        // After a call to itself came back at `site`: inside a port's out-call the generated code leaves there (the
        // thread runs on from the label, outside it). True: the thread left.
        bool recursionReturned(uint32_t site) const;
        bool left() const { return ctx->leaving != 0; }
    };
}
