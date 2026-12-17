// Dark Cloud decompilation: binding the decompiled routines, and the differential check (decomp/README.md).
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/port.h"
#include "bozo/recomp.h"
#include "bozo/runtime_api.h"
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
            bool skip = false;
            bool trace = false; // DC_DECOMP_SKIP: the original runs, as with DC_DECOMP=off (to find a routine by halves)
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

        [[noreturn]] void fault(const char *what, uint32_t address, uint32_t pc)
        {
            std::fprintf(stderr, "[dc:decomp] %s 0x%06x: came back at 0x%08x, not its return address\n", what, address, pc);
            std::fflush(stderr);
            std::abort();
        }

        // Guest code run to its return on a copy of the context (GuestCall, and the original of a routine that calls
        // others): BozoEngine runs guest code an override runs on a context of its own to its return, no event taken
        // and no stop made (kernel.md section 3b). Its limit is lifted from the start, so nothing in it reaches the
        // scheduler either (the scheduler's pending timer time is then added at the thread's next checkpoint, as it
        // would be after the decompiled routine). Everything it changes is then the thread's but the scheduling.
        void runToReturn(RecompiledFunction fn, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t address,
                         R5900Context &copy, uint32_t ra)
        {
            copy.cycleLimit = ~0ull;
            copy.leaving = 0;
            fn(ram, &copy, rt);
            if (copy.leaving || copy.pc != ra)
                fault("guest code at", address, copy.pc);
            const uint64_t limit = ctx->cycleLimit;
            const uint32_t outcall = ctx->outcall, noStop = ctx->noStop, inPlace = ctx->inPlace, stopDue = ctx->stopDue,
                           leaving = ctx->leaving;
            *ctx = copy;
            ctx->cycleLimit = limit;
            ctx->outcall = outcall;
            ctx->noStop = noStop;
            ctx->inPlace = inPlace;
            ctx->stopDue = stopDue;
            ctx->leaving = leaving;
        }

        // ---- Where the world lives (dc/decomp/world.h) ------------------------------------------------------------
        // Natively, but in its old guest home while original code runs (an original reads and writes the guest words):
        // copied there when original code starts under decompiled code (or at the top), back when it ends, the guest
        // words then put back as they were. And the other way round for a decompiled routine called by original code.
        bool g_guestHome = false;
        class GuestHome
        {
        public:
            explicit GuestHome(uint8_t *ram) : ram_(ram), moved_(!g_guestHome)
            {
                if (!moved_)
                    return;
                size_t at = 0;
                for (size_t i = 0; i < kHomeCount; at += kHomes[i++].size)
                    std::memcpy(parked_ + at, ram + kHomes[i].guest, kHomes[i].size);
                toGuest(ram);
                g_guestHome = true;
            }
            ~GuestHome()
            {
                if (!moved_)
                    return;
                fromGuest(ram_);
                size_t at = 0;
                for (size_t i = 0; i < kHomeCount; at += kHomes[i++].size)
                    std::memcpy(ram_ + kHomes[i].guest, parked_ + at, kHomes[i].size);
                g_guestHome = false;
            }

        private:
            uint8_t *ram_;
            bool moved_;
            uint8_t parked_[sizeof(World) * 2];
        };
        class NativeHome
        {
        public:
            explicit NativeHome(uint8_t *ram) : ram_(ram), moved_(g_guestHome)
            {
                if (moved_)
                    fromGuest(ram), g_guestHome = false;
            }
            ~NativeHome()
            {
                if (moved_)
                    toGuest(ram_), g_guestHome = true;
            }

        private:
            uint8_t *ram_;
            bool moved_;
        };

        void runOriginal(const Bound &b, uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            GuestHome home(ram);
            if (b.routine->kind != Kind::calls)
            {
                b.original(ram, ctx, rt); // a leaf has no checkpoint: run in place
                return;
            }
            R5900Context *copy = new R5900Context(*ctx);
            runToReturn(b.original, ram, ctx, rt, b.routine->address, *copy, ctx->r[31].uw[0]);
            delete copy;
        }
        bool g_noStops = false; // the check's decompiled side runs: its checkpoints only charge, its guest calls on copies
        int g_depth = 0;      // decompiled routines running (one inside another's GuestCall): only the outermost is checked
        int g_reference = 0;  // the check's original running: the routines it calls run their originals too

        // ---- The differential check -------------------------------------------------------------------------------
        // At a sampled call: the state before (RAM, scratchpad, registers) is kept; the decompiled routine runs and its
        // outcome is kept; the state is put back and the recompiled original runs; the two outcomes are compared. The
        // run goes on from the original's outcome, so a check run is the reference run, only slower.
        //
        // Compared: all of RAM and the scratchpad except the stack below the caller's sp (dead once the routine has
        // returned: the original's frame, which the decompiled routine has no reason to reproduce); every general and
        // floating-point register, all 128 bits of the GPRs, HI/LO and FCR31; the return (pc = ra); the EE time charged
        // (cycles, checkpoints). The temporaries too, dead by the ABI after a call: a later routine may still spill a
        // dead register into memory (seen: a2 after sceVu0CopyVector, stored into a stack slot of the main thread at
        // 0x1fff4c8 that nothing reads), so a routine that leaves one otherwise makes a run differ from the reference by
        // a word, and the RAM hash is no longer a proof. A routine sets the temporaries the original leaves with
        // Call::leave, apart from its reading code. VU0's registers and flags are counted apart: no spill of them has
        // been seen, and the game clears VU0's sticky flags before it reads them.
        constexpr uint32_t kFlatSize = bozo::kScratchpadInFlat + bozo::kScratchpadSize;
        constexpr uint32_t kDeadStack = 0x10000u; // how far below the caller's sp a routine's frame may reach
        std::unique_ptr<uint8_t[]> g_before, g_decompiled;
        uint64_t g_tempDiffs = 0;
        uint32_t g_reportsLeft = std::getenv("DC_DECOMP_REPORTS") ? std::atoi(std::getenv("DC_DECOMP_REPORTS")) : 40;

        bool g_every = false; // DC_DECOMP_EVERY=1: check every call, not a sample

        // The first 64 calls, then every 256th up to 1,000 checks, then every 65,536th: each check copies all of RAM
        // three times, and the hottest routines are called millions of times a run.
        bool sampled(const Bound &b)
        {
            if (g_every || b.calls <= 64)
                return true;
            return b.checked + b.skipped < 1000 ? (b.calls & 255u) == 0 : (b.calls & 65535u) == 0;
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
            const World worldBefore = world();

            const uint64_t limit = ctx->cycleLimit;
            ctx->cycleLimit = ~0ull;
            g_noStops = true;
            b.routine->body(Call{ram, ctx, rt});
            g_noStops = false;
            ctx->cycleLimit = limit;
            if (ctx->leaving)
                fault("the check's decompiled side of", b.routine->address, ctx->pc);
            finish(Call{ram, ctx, rt});
            std::memcpy(g_decompiled.get(), ram, kFlatSize);
            R5900Context *decompiled = new R5900Context(*ctx);
            const World worldDecompiled = world();

            std::memcpy(ram, g_before.get(), kFlatSize);
            *ctx = *before;
            world() = worldBefore;
            ++g_reference;
            runOriginal(b, ram, ctx, rt);
            --g_reference;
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
            for (int r = 1; r < 32; ++r)
                for (int half = 0; half < 2; ++half)
                    if (r != 26 && r != 27 && ctx->r[r].ud[half] != decompiled->r[r].ud[half])
                    {
                        char what[48];
                        std::snprintf(what, sizeof what, "r%d.ud[%d] (ra 0x%x)", r, half, before->r[31].uw[0]);
                        report(b, what, ctx->r[r].ud[half], decompiled->r[r].ud[half]);
                        ok = false;
                    }
            for (int f = 0; f < 32; ++f)
                if (ctx->fu[f] != decompiled->fu[f])
                {
                    char what[48];
                    std::snprintf(what, sizeof what, "f%d (ra 0x%x)", f, before->r[31].uw[0]);
                    report(b, what, ctx->fu[f], decompiled->fu[f]);
                    ok = false;
                }
            if (ctx->hi != decompiled->hi || ctx->lo != decompiled->lo || ctx->hi1 != decompiled->hi1 ||
                ctx->lo1 != decompiled->lo1)
                report(b, "hi/lo", ctx->lo, decompiled->lo), ok = false;
            if (ctx->fcr31 != decompiled->fcr31)
                report(b, "fcr31", ctx->fcr31, decompiled->fcr31), ok = false;
            if (ctx->pc != decompiled->pc)
                report(b, "pc", ctx->pc, decompiled->pc), ok = false;
            if (std::memcmp(&world(), &worldDecompiled, sizeof(World)) != 0)
                for (size_t i = 0; i < kHomeCount; ++i)
                {
                    uint32_t o = 0, d = 0;
                    std::memcpy(&o, reinterpret_cast<const uint8_t *>(&world()) + kHomes[i].field, kHomes[i].size);
                    std::memcpy(&d, reinterpret_cast<const uint8_t *>(&worldDecompiled) + kHomes[i].field, kHomes[i].size);
                    if (o != d)
                    {
                        char what[48];
                        std::snprintf(what, sizeof what, "world (was 0x%06x)", kHomes[i].guest);
                        report(b, what, o, d);
                        ok = false;
                    }
                }
            if (ctx->cycles != decompiled->cycles)
                report(b, "cycles", ctx->cycles, decompiled->cycles), ok = false;
            if (ctx->checkpoints != decompiled->checkpoints)
                report(b, "checkpoints", ctx->checkpoints, decompiled->checkpoints), ok = false;
            if (!ok)
                ++b.failed;
            g_tempDiffs += std::memcmp(ctx->vu0_vf, decompiled->vu0_vf, sizeof ctx->vu0_vf) != 0 ||
                           std::memcmp(&ctx->vu0_acc, &decompiled->vu0_acc, sizeof ctx->vu0_acc) != 0 ||
                           ctx->vu0_q_bits != decompiled->vu0_q_bits || ctx->vu0_status != decompiled->vu0_status ||
                           ctx->vu0_mac != decompiled->vu0_mac || ctx->vu0_clip_flags != decompiled->vu0_clip_flags;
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
            if (b->trace && b->calls <= 16) // DC_DECOMP_TRACE=a,b: the first calls' sp and ra (which thread, which caller)
                std::fprintf(stderr, "[dc:decomp] trace %s call %" PRIu64 ": sp 0x%08x ra 0x%08x\n", b->routine->symbol,
                             b->calls, ctx->r[29].uw[0], ctx->r[31].uw[0]);
            if (b->routine->kind == Kind::probe)
            {
                b->original(ram, ctx, rt);
                return;
            }
            if (g_mode == Mode::off || b->skip || g_reference > 0)
            {
                // In place, as if nothing were bound: it may leave like any guest code (or, inside the check's
                // reference side, run on the copy that cannot).
                GuestHome home(ram);
                b->original(ram, ctx, rt);
                return;
            }
            NativeHome home(ram);
            ++g_depth;
            if (g_mode == Mode::check && g_depth == 1 && sampled(*b))
                check(*b, ram, ctx, rt);
            else
            {
                const Call call{ram, ctx, rt};
                b->routine->body(call);
                if (!ctx->leaving) // left: ctx->pc is where the thread goes on, in the original
                    finish(call);
            }
            --g_depth;
        }

        void summary()
        {
            // The world as the run leaves it, for comparing with a reference's guest words (decomp/tools/world.py).
            std::fprintf(stderr, "[dc:decomp] world:");
            for (size_t i = 0; i < kHomeCount; ++i)
            {
                uint32_t v = 0;
                std::memcpy(&v, reinterpret_cast<const uint8_t *>(&world()) + kHomes[i].field, kHomes[i].size);
                std::fprintf(stderr, " 0x%06x/%u 0x%x", kHomes[i].guest, kHomes[i].size, v);
            }
            std::fprintf(stderr, "\n");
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
            std::fprintf(stderr, "[dc:decomp] %s: %zu routines bound, %zu called, %" PRIu64 " checks, %" PRIu64 " failed, %" PRIu64 " with VU0 state differing\n",
                         g_mode == Mode::check ? "check" : "off", g_bound.size(), called, checked, failed, g_tempDiffs);
        }
    }

    bool Call::checkpoint(uint32_t cycles, uint32_t pc) const
    {
        return bozo::checkpoint(ram, ctx, rt, cycles, pc);
    }

    bool Call::callGuest(uint32_t cycles, uint32_t callee, uint32_t site) const
    {
        if (callSite(cycles, callee, site))
            return true;
        if (!g_noStops)
        {
            // As the generated code calls an address it does not know statically: overrides (ours included), library
            // stubs and recompiled routines alike. On the thread's context: a stop in it leaves (kernel.md 3b), and so
            // does a recursive call's return there; the thread then runs on from there in recompiled code.
            bozo_call_indirect(ram, ctx, rt, callee);
            if (ctx->leaving)
                return true;
            if (ctx->pc != site)
                fault("a call to", callee, ctx->pc);
            return false;
        }
        // The check's decompiled side: nothing may leave half-way. The callee runs to its return on a copy of the
        // context (guest code on an override's own context never stops or leaves; its limit lifted), and what it
        // leaves is copied back: the registers (sp and ra are the caller's again once it returns), HI/LO, FCR31,
        // VU0; the clock.
        R5900Context *copy = new R5900Context(*ctx);
        copy->cycleLimit = ~0ull;
        bozo_call_indirect(ram, copy, rt, callee);
        if (copy->leaving || copy->pc != site)
            fault("a call to", callee, copy->pc);
        R5900Context &t = *ctx;
        for (int r = 1; r < 32; ++r)
            if (r != 29 && r != 31)
                t.r[r] = copy->r[r];
        std::memcpy(t.fu, copy->fu, sizeof t.fu);
        t.cycles = copy->cycles;
        t.checkpoints = copy->checkpoints;
        t.hi = copy->hi, t.lo = copy->lo, t.hi1 = copy->hi1, t.lo1 = copy->lo1, t.sa = copy->sa;
        t.fcr31 = copy->fcr31, t.facc = copy->facc;
        std::memcpy(t.vu0_vf, copy->vu0_vf, sizeof t.vu0_vf);
        t.vu0_acc = copy->vu0_acc;
        std::memcpy(t.vi, copy->vi, sizeof t.vi);
        t.vu0_q_bits = copy->vu0_q_bits, t.vu0_i_bits = copy->vu0_i_bits, t.vu0_p_bits = copy->vu0_p_bits;
        t.vu0_r = copy->vu0_r, t.vu0_status = copy->vu0_status, t.vu0_mac = copy->vu0_mac;
        t.vu0_clip_flags = copy->vu0_clip_flags, t.vu0_cmsar0 = copy->vu0_cmsar0;
        t.pc = site;
        delete copy;
        return false;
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
        // DC_DECOMP_SKIP=a,b,...: routines whose symbol contains one of them, or at one of these addresses (0x...),
        // keep their original. DC_DECOMP_ONLY=...: the same, the other way round.
        auto listed = [](const char *env, const Routine &r) {
            std::string list = env ? env : "";
            size_t at = 0;
            while (at <= list.size())
            {
                const size_t end = std::min(list.find(',', at), list.size());
                const std::string item = list.substr(at, end - at);
                if (!item.empty() && (std::strstr(r.symbol, item.c_str()) ||
                                      (item.rfind("0x", 0) == 0 && std::strtoul(item.c_str(), nullptr, 16) == r.address)))
                    return true;
                at = end + 1;
            }
            return false;
        };
        const char *skipList = std::getenv("DC_DECOMP_SKIP"), *onlyList = std::getenv("DC_DECOMP_ONLY");
        const char *traceList = std::getenv("DC_DECOMP_TRACE");
        for (Bound &b : g_bound)
        {
            b.skip = listed(skipList, *b.routine) || (onlyList && !listed(onlyList, *b.routine));
            b.trace = listed(traceList, *b.routine);
        }
        g_every = std::getenv("DC_DECOMP_EVERY") != nullptr;
        std::sort(g_bound.begin(), g_bound.end(),
                  [](const Bound &a, const Bound &b) { return a.routine->address < b.routine->address; });
        for (const Bound &b : g_bound)
            registry.registerFunction(b.routine->address, &entry);
        std::atexit(summary);
    }
}
