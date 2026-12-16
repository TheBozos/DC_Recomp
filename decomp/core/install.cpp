// Dark Cloud decompilation: binding the decompiled routines, and the differential check (decomp/README.md).
#include "dc/decomp/routine.h"

#include "bozo/port.h"
#include "bozo/runtime.h"

#include <algorithm>
#include <atomic>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace dc::decomp
{
    namespace
    {
        Routine *g_routines = nullptr;

        enum class Mode
        {
            on,    // the decompiled routines run
            off,   // bound, but each calls the recompiled original (the binding alone must change nothing)
            check, // both run on the same state at sampled calls; the original's outcome is kept
        };
        Mode g_mode = Mode::on;

        struct Bound
        {
            Routine *routine;
            RecompiledFunction original;
            uint64_t calls = 0, checked = 0, skipped = 0, failed = 0;
        };
        std::vector<Bound> g_bound; // sorted by address

        Bound *find(uint32_t address)
        {
            auto it = std::lower_bound(g_bound.begin(), g_bound.end(), address,
                                       [](const Bound &b, uint32_t a) { return b.routine->address < a; });
            return it != g_bound.end() && it->routine->address == address ? &*it : nullptr;
        }

        void finish(const Call &call)
        {
            call.ctx->pc = call.ctx->r[31].uw[0];
        }

        // ---- The differential check -------------------------------------------------------------------------------
        // At a sampled call: the state before (RAM, scratchpad, registers) is kept; the decompiled routine runs and its
        // outcome is kept; the state is put back and the recompiled original runs; the two outcomes are compared. The
        // run goes on from the original's outcome, so a check run is the reference run, only slower.
        //
        // Compared: all of RAM and the scratchpad except the stack below the caller's sp (dead once the routine has
        // returned: the original's frame and temporaries, which the decompiled routine has no reason to reproduce); the
        // registers a caller may rely on after the call (s0-s7, gp, sp, fp, ra in full 128 bits; the result, by the
        // routine's Result: v0's low 64 bits, or f0; f20-f31); the return (pc = ra); the EE time charged (cycles,
        // checkpoints). Temporaries (at, v1, a0-a3, t0-t9, f0-f19 but a float result, hi/lo, the FPU flags, VU0's
        // registers and flags: the game clears VU0's sticky flags before it reads them) are dead after a call by the
        // ABI: differences there are counted apart. v1 would be a result only for a 64-bit return (none yet). The upper
        // 64 bits of v0 are not compared: CodeWarrior's moves copy all 128 bits, but no C routine of the game returns a
        // 128-bit value.
        constexpr uint32_t kFlatSize = bozo::kScratchpadInFlat + bozo::kScratchpadSize;
        constexpr uint32_t kDeadStack = 0x10000u; // how far below the caller's sp a routine's frame may reach
        std::unique_ptr<uint8_t[]> g_before, g_decompiled;
        uint64_t g_tempDiffs = 0;
        uint32_t g_reportsLeft = 40;

        bool sampled(const Bound &b)
        {
            return b.calls <= 64 || (b.calls & 255u) == 0;
        }

        bool sameMemory(const uint8_t *a, const uint8_t *b, uint32_t sp, uint32_t &where)
        {
            const uint32_t deadLow = sp > kDeadStack ? sp - kDeadStack : 0u;
            auto differ = [&](uint32_t from, uint32_t to) {
                if (from >= to || std::memcmp(a + from, b + from, to - from) == 0)
                    return false;
                for (where = from; a[where] == b[where]; ++where) {}
                return true;
            };
            const uint32_t spLow = std::min(deadLow, bozo::kRamSize), spHigh = std::min(sp, bozo::kRamSize);
            return !differ(0, spLow) && !differ(spHigh, kFlatSize);
        }

        void report(const Bound &b, const char *what, uint64_t original, uint64_t decompiled)
        {
            if (g_reportsLeft == 0)
                return;
            --g_reportsLeft;
            std::fprintf(stderr, "[dc:decomp] MISMATCH %s @0x%06x call %" PRIu64 ": %s original 0x%" PRIx64 " decompiled 0x%" PRIx64 "\n",
                         b.routine->symbol, b.routine->address, b.calls, what, original, decompiled);
        }

        void check(Bound &b, uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (!g_before)
            {
                g_before.reset(new uint8_t[kFlatSize]);
                g_decompiled.reset(new uint8_t[kFlatSize]);
            }
            const uint32_t sp = ctx->r[29].uw[0];
            std::memcpy(g_before.get(), ram, kFlatSize);
            R5900Context *before = new R5900Context(*ctx);

            b.routine->body(Call{ram, ctx, rt});
            finish(Call{ram, ctx, rt});
            std::memcpy(g_decompiled.get(), ram, kFlatSize);
            R5900Context *decompiled = new R5900Context(*ctx);

            std::memcpy(ram, g_before.get(), kFlatSize);
            *ctx = *before;
            b.original(ram, ctx, rt);
            if (ctx->leaving || ctx->pc != before->r[31].uw[0])
            {
                ++b.skipped; // the original left on an event due: nothing comparable (the run goes on from it)
                delete before;
                delete decompiled;
                return;
            }
            ++b.checked;
            bool ok = true;
            uint32_t where = 0;
            if (!sameMemory(ram, g_decompiled.get(), sp, where))
            {
                uint32_t o = 0, d = 0;
                std::memcpy(&o, ram + (where & ~3u), 4);
                std::memcpy(&d, g_decompiled.get() + (where & ~3u), 4);
                char what[64];
                std::snprintf(what, sizeof what, "memory at 0x%08x", where & ~3u);
                report(b, what, o, d);
                ok = false;
            }
            const Result result = b.routine->result;
            std::vector<int> saved = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
            if (result == Result::v0)
                saved.insert(saved.begin(), 2);
            for (int r : saved)
                for (int half = 0; half < (r == 2 ? 1 : 2); ++half)
                    if (ctx->r[r].ud[half] != decompiled->r[r].ud[half])
                    {
                        char what[32];
                        std::snprintf(what, sizeof what, "r%d.ud[%d]", r, half);
                        report(b, what, ctx->r[r].ud[half], decompiled->r[r].ud[half]);
                        ok = false;
                    }
            for (int f = 0; f < 32; ++f)
                if (((f == 0 && result == Result::f0) || f >= 20) && ctx->fu[f] != decompiled->fu[f])
                {
                    char what[16];
                    std::snprintf(what, sizeof what, "f%d", f);
                    report(b, what, ctx->fu[f], decompiled->fu[f]);
                    ok = false;
                }
            if (ctx->pc != decompiled->pc)
                report(b, "pc", ctx->pc, decompiled->pc), ok = false;
            if (ctx->cycles != decompiled->cycles)
                report(b, "cycles", ctx->cycles, decompiled->cycles), ok = false;
            if (ctx->checkpoints != decompiled->checkpoints)
                report(b, "checkpoints", ctx->checkpoints, decompiled->checkpoints), ok = false;
            if (!ok)
                ++b.failed;
            bool temps = ctx->hi != decompiled->hi || ctx->lo != decompiled->lo || ctx->fcr31 != decompiled->fcr31;
            for (int r = 1; r < 26 && !temps; ++r)
                temps = (r < 16 || r > 23) && ctx->r[r].ud[0] != decompiled->r[r].ud[0];
            for (int f = 0; f < 20 && !temps; ++f)
                temps = ctx->fu[f] != decompiled->fu[f];
            temps = temps || std::memcmp(ctx->vu0_vf, decompiled->vu0_vf, sizeof ctx->vu0_vf) != 0 ||
                    std::memcmp(&ctx->vu0_acc, &decompiled->vu0_acc, sizeof ctx->vu0_acc) != 0 ||
                    ctx->vu0_q_bits != decompiled->vu0_q_bits || ctx->vu0_status != decompiled->vu0_status ||
                    ctx->vu0_mac != decompiled->vu0_mac || ctx->vu0_clip_flags != decompiled->vu0_clip_flags;
            g_tempDiffs += temps;
            delete before;
            delete decompiled;
        }

        // Every decompiled routine is reached here: the runtime sets ctx->pc to the address called before an override
        // runs (bozo/runtime.h, FunctionTable).
        void entry(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            Bound *b = find(ctx->pc);
            if (!b)
                std::abort();
            ++b->calls;
            if (g_mode == Mode::off || b->routine->kind == Kind::probe)
            {
                b->original(ram, ctx, rt);
                return;
            }
            if (g_mode == Mode::check && sampled(*b))
            {
                check(*b, ram, ctx, rt);
                return;
            }
            const Call call{ram, ctx, rt};
            b->routine->body(call);
            finish(call);
        }

        void summary()
        {
            if (g_mode == Mode::on)
                return;
            uint64_t failed = 0, checked = 0;
            for (const Bound &b : g_bound)
            {
                failed += b.failed;
                checked += b.checked;
                if (g_mode == Mode::check && (b.calls || std::getenv("DC_DECOMP_ALL")) && b.routine->kind != Kind::probe)
                    std::fprintf(stderr, "[dc:decomp] %-48s 0x%06x calls %8" PRIu64 " checked %6" PRIu64 " skipped %" PRIu64 " failed %" PRIu64 "\n",
                                 b.routine->symbol, b.routine->address, b.calls, b.checked, b.skipped, b.failed);
            }
            size_t called = 0;
            for (const Bound &b : g_bound)
                called += b.calls != 0;
            // The probes' counts, for choosing what to decompile next (DC_PROBE).
            if (std::FILE *f = std::getenv("DC_DECOMP_PROBES") ? std::fopen(std::getenv("DC_DECOMP_PROBES"), "w") : nullptr)
            {
                for (const Bound &b : g_bound)
                    std::fprintf(f, "0x%06x %s %" PRIu64 "%s\n", b.routine->address, b.routine->symbol, b.calls,
                                 b.routine->kind == Kind::probe ? " probe" : "");
                std::fclose(f);
            }
            std::fprintf(stderr, "[dc:decomp] %s: %zu routines bound, %zu called, %" PRIu64 " checks, %" PRIu64 " failed, %" PRIu64 " with temporaries differing\n",
                         g_mode == Mode::check ? "check" : "off", g_bound.size(), called, checked, failed, g_tempDiffs);
        }
    }

    Add::Add(Routine &routine)
    {
        routine.next = g_routines;
        g_routines = &routine;
    }

    void install(Runtime &rt, bozo::port::Registry &registry)
    {
        if (const char *env = std::getenv("DC_DECOMP"))
        {
            const std::string v = env;
            g_mode = v == "off" || v == "0" ? Mode::off : v == "check" ? Mode::check : Mode::on;
        }
        for (Routine *r = g_routines; r; r = r->next)
        {
            RecompiledFunction original = rt.functions.generated(r->address);
            if ((!original || registry.find(r->address)) && r->kind == Kind::probe)
                continue; // a probe only counts: one the port or nothing answers is left out
            if (!original || registry.find(r->address))
            {
                // No recompiled function there, or the port already overrides it: a mistake in the routine's address.
                std::fprintf(stderr, "[dc:decomp] %s @0x%06x: %s\n", r->symbol, r->address,
                             original ? "already overridden by the port" : "no recompiled function at that address");
                std::abort();
            }
            g_bound.push_back(Bound{r, original});
        }
        std::sort(g_bound.begin(), g_bound.end(),
                  [](const Bound &a, const Bound &b) { return a.routine->address < b.routine->address; });
        for (const Bound &b : g_bound)
            registry.registerFunction(b.routine->address, &entry);
        if (g_mode != Mode::on)
            std::atexit(summary);
    }
}
