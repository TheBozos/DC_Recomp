// Dark Cloud decompilation: binding the decompiled routines, and the differential check (decomp/README.md).
#include "dc/decomp/routine.h"
#include "dc/decomp/game.h"
#include "fiber.h"
#include "dc/decomp/record.h"
#include "dc/decomp/world.h"
#include "pages.h"
#include "dc_caller.h" // runtime/

#include "bozo/decomp/shared.h"
#include "bozo/ee/dispatcher.h"
#include "bozo/host/free_host.h"
#include "bozo/libs/libraries.h"
#include "bozo/port.h"
#include "bozo/recomp.h"
#include "bozo/runtime_api.h"
#include "bozo/runtime.h"
#include "bozo/state.h"

#include <algorithm>
#include <atomic>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <format>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

// The main image's external table (the recompiler's dc_table.cpp: what FreeHost::setUp binds by name).
extern const BozoExternalEntry dc_external_table[];
extern const size_t dc_external_count;
// Every generated function's range (the recompiler's dc_table.cpp): the candidates BozoEngine's shared routines bind at.
extern const BozoResumeEntry dc_resume_table[];
extern const size_t dc_resume_count;

// The compiled IOP modules' save-state part (runtime/dc_audio.cpp) and the port's Options pages
// (runtime/dc_ingame_cheats.cpp), for the check's rollback.
namespace dc
{
    void audioState(bozo::state::Archive &);
    std::string audioUnsaveable();
    void audioOnTouch(bozo::libs::Libraries &, std::function<void()>); // called before the EE side reaches the modules
    namespace cheats
    {
        struct IngameMenuCopy; // runtime/dc_ingame_cheats.h: the port's Options pages, which wrap the options' keys
        std::shared_ptr<IngameMenuCopy> copyIngameMenu();
        void restoreIngameMenu(const IngameMenuCopy &);
        struct EditsCopy; // runtime/dc_cheats.cpp: the Cheats page's switches, and its one-shot edits
        std::shared_ptr<EditsCopy> copyEdits();
        void restoreEdits(const EditsCopy &);
    }
    namespace native
    {
        struct FactsCopy; // runtime/dc_native.cpp: what its hooks keep between calls (the haze's random walk, ...)
        std::shared_ptr<FactsCopy> copyFacts();
        void restoreFacts(const FactsCopy &);
    }
}

namespace dc::decomp
{
    namespace
    {
        Routine *g_routines = nullptr;

        // ---- BozoEngine's shared library routines (its docs/specs/shared-decomp.md) -------------------------------------
        // Bound like any routine (DC_SHARED, bindSharedRoutines below); each runs through bozo::decomp::Call, whose port
        // hooks are DC's own Call: the same checkpoints, guest calls (on the check's copies too), jumps and tail calls as
        // DC's routines make, and the native blocks through g_nativeAt.
        SharedExpect *g_sharedExpect = nullptr;
        std::vector<bozo::decomp::Binding> g_sharedBindings; // never resized once routines point into it
        std::vector<std::unique_ptr<Routine>> g_sharedRoutines;
        std::vector<std::vector<uint32_t>> g_sharedResumes;

        class DcPort final : public bozo::decomp::Port
        {
            static Call dc(const bozo::decomp::Call &c) { return Call{c.ram, c.ctx, c.rt, c.from}; }

        public:
            bool checkpoint(const bozo::decomp::Call &c, uint32_t cycles, uint32_t pc) override
            {
                return dc(c).checkpoint(cycles, pc);
            }
            bool callGuest(const bozo::decomp::Call &c, uint32_t cycles, uint32_t callee, uint32_t site) override
            {
                return dc(c).callGuest(cycles, callee, site);
            }
            // As the generated code makes the tail call there: bozo_tail_call through the dispatcher (as DC's own
            // library routines called it), else the callee entered directly with the caller's return address.
            bool tailCall(const bozo::decomp::Call &c, uint32_t callee, bozo::decomp::TailForm form) override
            {
                c.jumped = true;
                if (form == bozo::decomp::TailForm::dispatcher)
                {
                    bozo_tail_call(c.ram, c.ctx, c.rt, callee);
                    return c.ctx->leaving != 0;
                }
                return dc(c).tailCall(callee);
            }
            // A jump the generated code dispatches (a jump table's stray target, a fall-through): bozo_call_indirect,
            // returning to the caller's return address, as DC's own routines' tailCall makes it.
            bool jumpGuest(const bozo::decomp::Call &c, uint32_t callee) override
            {
                c.jumped = true;
                return dc(c).tailCall(callee);
            }
            bool jump(const bozo::decomp::Call &c, uint32_t target) override { return dc(c).jump(target); }
            bool native(const bozo::decomp::Call &c, uint32_t pc) override
            {
                return bozo_native_instruction(c.ram, c.ctx, c.rt, pc);
            }
            // wrote: nothing (the native blocks are reached through g_nativeAt, not copied); syscalls, COP0, interrupts,
            // I/O and VU0 control: the engine's defaults, as the generated code calls them.
        };
        DcPort g_port;

        // A routine's body: DC's C++, or the shared routine bound there.
        bool g_nativeRan = false; // a native routine ran since the check in progress cleared it

        // The temporaries a caller had before a native routine, put back after it but for the result: the original's
        // compiler keeps values in the ones a function it knows leaves alone, and a caller in the register form (or
        // recompiled) counts on them.
        struct Temporaries
        {
            explicit Temporaries(const R5900Context &c) : hi(c.hi), lo(c.lo), hi1(c.hi1), lo1(c.lo1)
            {
                std::memcpy(low, &c.r[1], sizeof low);
                std::memcpy(high, &c.r[24], sizeof high);
                std::memcpy(floats, c.fu, sizeof floats);
            }
            void back(R5900Context &c, Result result) const
            {
                const auto v0 = c.r[2];
                const uint32_t f0 = c.fu[0];
                std::memcpy(&c.r[1], low, sizeof low);
                std::memcpy(&c.r[24], high, sizeof high);
                std::memcpy(c.fu, floats, sizeof floats);
                c.hi = hi, c.lo = lo, c.hi1 = hi1, c.lo1 = lo1;
                if (result == Result::v0)
                    c.r[2] = v0;
                else if (result == Result::f0)
                    c.fu[0] = f0;
            }
            uint8_t low[15 * 16], high[2 * 16];
            uint32_t floats[20];
            uint64_t hi, lo, hi1, lo1;
        };

        bool g_selfCall = false; // the call being made is a native routine's to itself
        void invoke(const Routine &r, const Call &call)
        {
            if (r.native)
            {
                g_nativeRan = true;
                Machine::Level level{r.address, std::exchange(g_selfCall, false), g_machine.level};
                // Its return address stays here (its own calls write ra), its machine is the context it is called on.
                const Machine was = std::exchange(g_machine, Machine{call.ram, call.ctx, call.rt, 0, &level});
                const uint64_t ra = call.ctx->r[31].ud[0];
                const Temporaries kept(*call.ctx);
                // Not the address it returns to itself: the engine takes a routine that comes back at the return
                // address it was entered with as one that just returned.
                g_machine.site = kNativeSites[ra == kNativeSites[0]];
                r.body(call);
                call.ctx->r[31].ud[0] = ra;
                kept.back(*call.ctx, r.result);
                g_machine = was;
                if (level.recursed && !level.inner)
                    call.recursedReturn(true, {});
                return;
            }
            if (!r.shared)
                return r.body(call);
            bozo::decomp::Call c; // (not an aggregate: its write batch is private)
            c.ram = call.ram, c.ctx = call.ctx, c.rt = call.rt, c.port = &g_port, c.binding = r.shared, c.from = call.from;
            r.shared->routine->body(c);
            c.flushWrites();
        }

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
            RecompiledFunction originalResume = nullptr; // the original's resume entry (it runs on from ctx->pc)
            uint64_t calls = 0, checked = 0, skipped = 0, failed = 0, resumed = 0, vfDiffs = 0;
            bool skip = false; // DC_DECOMP_SKIP: the original runs, as with DC_DECOMP=off (to find a routine by halves)
            bool direct = false; // registered as itself (entry), no port's override wrapping it: callGuest calls it
            bool trace = false; // DC_DECOMP_TRACE: its first calls printed
            bool unchecked = false; // DC_DECOMP_CHECK names others: it runs decompiled, not compared
        };
        std::vector<Bound> g_bound; // sorted by address
        std::vector<uint32_t> g_boundAt; // their addresses, in the same order (a search without a pointer a step)
        size_t boundIndex(uint32_t address)
        {
            return std::lower_bound(g_boundAt.begin(), g_boundAt.end(), address) - g_boundAt.begin();
        }
        struct Label
        {
            uint32_t pc;
            size_t bound; // index in g_bound
        };
        std::vector<Label> g_labels; // every DC_RESUMES label, sorted
        // The port's overrides that run a routine as their original (portOriginal): address, its recompiled function.
        std::vector<std::pair<uint32_t, RecompiledFunction>> g_wrapped;
        // The routines the port only calls (portRoutine), their recompiled functions: what runs while none is bound.
        std::vector<std::pair<uint32_t, RecompiledFunction>> g_called;
        bool wrapped(uint32_t address)
        {
            return std::any_of(g_wrapped.begin(), g_wrapped.end(), [&](const auto &w) { return w.first == address; });
        }

        Bound *find(uint32_t address)
        {
            const size_t i = boundIndex(address);
            return i < g_bound.size() && g_boundAt[i] == address ? &g_bound[i] : nullptr;
        }
        // The routine bound at address that is there now: the resident ELF's, or the overlay routine whose module is
        // resident (the runtime's generated function there is its original). Null when another module's function is
        // there (or none).
        Bound *resident(uint32_t address, Runtime *rt)
        {
            // The main ELF's routines found before (their address is theirs for good; an overlay's is looked up each
            // time, the module there may have changed): a direct-mapped table, asked at every call between routines.
            struct Cached
            {
                uint32_t address;
                Bound *bound;
            };
            static Cached cache[4096] = {};
            Cached &c = cache[(address >> 2) & 4095];
            if (c.address == address && c.bound)
                return c.bound;
            auto it = g_bound.begin() + boundIndex(address);
            if (it != g_bound.end() && it->routine->address == address && !it->routine->module &&
                (it + 1 == g_bound.end() || (it + 1)->routine->address != address))
                return c = Cached{address, &*it}, &*it;
            RecompiledFunction here = nullptr;
            bool asked = false;
            for (; it != g_bound.end() && it->routine->address == address; ++it)
            {
                if (!it->routine->module)
                    return &*it;
                if (!asked)
                    here = rt->functions.generated(address), asked = true;
                if (here == it->original)
                    return &*it;
            }
            return nullptr;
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

        // ---- Where the world lives (dc/decomp/world.h) ------------------------------------------------------------
        // Natively, but in its old guest home while original code runs (an original reads and writes the guest words):
        // copied there when original code starts under decompiled code (or at the top), back when it ends, the guest
        // words then put back as they were. And the other way round for a decompiled routine called by original code.
        // DC_DECOMP=off: in its guest home the whole run, as before it moved (its labels unbound, an original that
        // stopped runs on from them outside any routine's GuestHome).
        bool g_guestHome = false;
        // A state saved by a version whose routines could stop anywhere (0.9.0 and before) holds the thread inside some of
        // them. The native ones can only go on from the end of a frame, so the originals run, as with DC_DECOMP=off, until
        // main ends its frame: caughtUp.
        bool g_catchingUp = false;

        // The disc library's drive and stream, as a save state keeps them (BozoEngine libraries_state.cpp): not its
        // DiscImage, whose copy would close the disc's file as it went (sceCdRead failing from then on).
        struct CdDrive
        {
            std::map<int32_t, bozo::libs::CdState::File> files;
            int32_t nextFile;
            bool initialized, callbackConfigured, streaming, paused;
            int32_t error;
            uint64_t readEnd, produced, producedAt;
            uint32_t readBytes, callback, callbackGp, callbackStack, ringSectors, banks, iopBuffer, streamLbn, delivered,
                pendingSectors, pendingBuffer, pendingError, head;

            explicit CdDrive(const bozo::libs::CdState &c)
                : files(c.files), nextFile(c.nextFile), initialized(c.initialized),
                  callbackConfigured(c.callbackConfigured), streaming(c.streaming), paused(c.paused), error(c.error),
                  readEnd(c.readEnd), produced(c.produced), producedAt(c.producedAt), readBytes(c.readBytes),
                  callback(c.callback), callbackGp(c.callbackGp), callbackStack(c.callbackStack),
                  ringSectors(c.ringSectors), banks(c.banks), iopBuffer(c.iopBuffer), streamLbn(c.streamLbn),
                  delivered(c.delivered), pendingSectors(c.pendingSectors), pendingBuffer(c.pendingBuffer),
                  pendingError(c.pendingError), head(c.head)
            {
            }
            void restore(bozo::libs::CdState &c) const
            {
                c.files = files, c.nextFile = nextFile, c.initialized = initialized;
                c.callbackConfigured = callbackConfigured, c.streaming = streaming, c.paused = paused, c.error = error;
                c.readEnd = readEnd, c.produced = produced, c.producedAt = producedAt, c.readBytes = readBytes;
                c.callback = callback, c.callbackGp = callbackGp, c.callbackStack = callbackStack;
                c.ringSectors = ringSectors, c.banks = banks, c.iopBuffer = iopBuffer, c.streamLbn = streamLbn;
                c.delivered = delivered, c.pendingSectors = pendingSectors, c.pendingBuffer = pendingBuffer;
                c.pendingError = pendingError, c.head = head;
            }
        };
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

        // The check's reference side: the original from the routine's entry, or from `from` (one of its labels) to the
        // routine's return; false when it came back elsewhere than `ra` (a resumed one's return address is in its frame:
        // the decompiled side's is used).
        bool runOriginal(const Bound &b, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t from, uint32_t ra)
        {
            GuestHome home(ram);
            if (b.routine->kind != Kind::calls && from == 0)
            {
                b.original(ram, ctx, rt); // a leaf has no checkpoint: run in place
                return true;
            }
            R5900Context copy(*ctx);
            copy.cycleLimit = ~0ull;
            copy.leaving = 0;
            copy.pc = from ? from : b.routine->address;
            (from ? b.originalResume : b.original)(ram, &copy, rt);
            if (copy.leaving)
                fault("guest code at", from ? from : b.routine->address, copy.pc);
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
            return ctx->pc == ra;
        }
        bool g_noStops = false; // the check's decompiled side runs: its checkpoints only charge, its guest calls on copies
        int g_depth = 0;      // decompiled routines running (one inside another's GuestCall)
        // Decompiled bodies running on the thread's context, each in an out-call of its own (every entry and label of a
        // routine is an override): the context's out-call depth beyond them is a port's (or the engine's).
        uint32_t g_entered = 0;
        const bool g_outerOnly = std::getenv("DC_DECOMP_OUTER") != nullptr; // check the outermost routine only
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
        // A check keeps RAM as it was (g_before) and of the decompiled side's RAM only the 4 KB pieces it changed
        // (g_decompiled, g_dirty). Only the pieces written since the last check are copied into g_before, and only
        // those a side wrote are put back or compared (pages.h): copying and comparing the 32 MB were two thirds of a
        // check run's time, the sound driver's state (below) most of the rest.
        std::unique_ptr<uint8_t[]> g_before, g_decompiled;
        std::unique_ptr<bool[]> g_dirty;
        // DC_DECOMP_FULL=1: the short ways checked against the long ones, each check: every piece not seen written is
        // as it was, and so is the sound driver when nothing called it. The run stops where one is not.
        const bool g_full = std::getenv("DC_DECOMP_FULL") != nullptr;
        void unseen(const uint8_t *ram, const Bound &b, const char *side)
        {
            const std::vector<uint32_t> &written = pages::written();
            for (uint32_t i = 0; i < pages::count(); ++i)
                if (!std::binary_search(written.begin(), written.end(), i) &&
                    std::memcmp(ram + pages::begin(i), g_before.get() + pages::begin(i),
                                pages::end(i) - pages::begin(i)) != 0)
                {
                    std::fprintf(stderr, "[dc:decomp] the check of %s: the %s side wrote 0x%08x.. unseen\n",
                                 b.routine->symbol, side, pages::begin(i));
                    std::abort();
                }
        }
        // The compiled IOP modules' state (the sound driver's), kept when a check's decompiled side first reaches them
        // (dc_audio.cpp's entry points: most routines never do) and put back after it.
        struct SoundBefore
        {
            bool armed = false, saved = false;
            std::vector<uint8_t> data;
        } g_sound;
        void keepSound()
        {
            if (!g_sound.armed)
                return;
            g_sound.armed = false;
            if (!dc::audioUnsaveable().empty())
                return;
            bozo::state::Archive a;
            dc::audioState(a);
            g_sound.data = a.data(), g_sound.saved = true;
        }
        uint64_t g_tempDiffs = 0;
        uint32_t g_reportsLeft = std::getenv("DC_DECOMP_REPORTS") ? std::atoi(std::getenv("DC_DECOMP_REPORTS")) : 40;

        bool g_every = false; // DC_DECOMP_EVERY=1: check every call, not a sample

        // The first 64 calls, then every 256th up to 1,000 checks, then every 65,536th: each check copies all of RAM
        // three times, and the hottest routines are called millions of times a run. Inside another decompiled routine
        // (most of them, under the loops that are decompiled too): until 8 checks (calls inside another's check do not
        // count: there it cannot be checked), then every 65,536th call.
        bool sampled(const Bound &b, bool nested)
        {
            if (g_every)
                return true;
            if (nested)
                return b.checked + b.skipped < 8 || (b.calls & 65535u) == 0;
            if (b.calls <= 64)
                return true;
            return b.checked + b.skipped < 1000 ? (b.calls & 255u) == 0 : (b.calls & 65535u) == 0;
        }

        // The decompiled side's RAM at a byte: its own piece where it changed one, else the RAM before.
        const uint8_t *decompiledAt(uint32_t at)
        {
            return (g_dirty[pages::pieceAt(at)] ? g_decompiled.get() : g_before.get()) + at;
        }

        // The original's RAM (a) against the decompiled side's, but for the caller's dead stack frames.
        bool sameMemory(const uint8_t *a, uint32_t sp, uint32_t &where)
        {
            const std::vector<uint32_t> &written = pages::written(); // by either side
            const uint32_t deadLow = sp > kDeadStack ? sp - kDeadStack : 0u;
            auto differ = [&](uint32_t from, uint32_t to) {
                for (const uint32_t piece : written)
                {
                    const uint32_t at = std::max(from, pages::begin(piece)), end = std::min(to, pages::end(piece));
                    if (at < end && std::memcmp(a + at, decompiledAt(at), end - at) != 0)
                    {
                        for (where = at; a[where] == *decompiledAt(where); ++where) {}
                        return true;
                    }
                }
                return false;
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

        // A check runs both sides to their return with no stop: a routine that waits for an event (an interrupt,
        // another thread) spins there for ever. The watch names it after two minutes and ends the run (mark it
        // DC_WAITS).
        std::atomic<const Bound *> g_checking{nullptr};
        std::atomic<int64_t> g_checkSince{0};
        int64_t nowMs()
        {
            using namespace std::chrono;
            return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
        }
        void watchChecks()
        {
            static std::once_flag once;
            std::call_once(once, [] {
                std::thread([] {
                    for (;;)
                    {
                        std::this_thread::sleep_for(std::chrono::seconds(5));
                        const Bound *b = g_checking.load();
                        if (b && nowMs() - g_checkSince.load() > 120000 && b == g_checking.load())
                        {
                            std::fprintf(stderr, "[dc:decomp] the check of %s (0x%06x) has run for two minutes: "
                                                 "it waits (DC_WAITS)\n",
                                         b->routine->symbol, b->routine->address);
                            std::fflush(stderr);
                            std::_Exit(3);
                        }
                    }
                }).detach();
            });
        }
        struct Checking
        {
            explicit Checking(const Bound &b) { watchChecks(), g_checkSince = nowMs(), g_checking = &b; }
            ~Checking() { g_checking = nullptr; }
        };

        void check(Bound &b, uint8_t *ram, R5900Context *ctx, Runtime *rt, uint32_t from)
        {
            const Checking checking(b);
            if (!g_before)
            {
                g_before.reset(new uint8_t[kFlatSize]);
                g_decompiled.reset(new uint8_t[kFlatSize]);
                pages::start(ram, kFlatSize);
                g_dirty.reset(new bool[pages::count()]());
            }
            else if (g_full)
                unseen(ram, b, "game's");
            for (const uint32_t i : pages::written())
            {
                std::memcpy(g_before.get() + pages::begin(i), ram + pages::begin(i), pages::end(i) - pages::begin(i));
                g_dirty[i] = false;
            }
            pages::clear();
            R5900Context *before = new R5900Context(*ctx);
            const World worldBefore = world();
            // The native state the game's calls move outside RAM, rolled back with the rest: rand's sequence, the
            // game's heap, the disc library's, the memory card library's (the cards, the pending operation's result
            // sceMcSync hands over, open files), and the compiled IOP modules' (the sound driver's memory, heap,
            // tasks and disc requests: dc_audio.cpp's save-state part), unless it cannot be saved now, kept when the
            // decompiled side first calls them (keepSound).
            bozo::libs::Libraries &libraries = bozo::port::libraries(rt);
            const bozo::libs::Rand randBefore = libraries.rand;
            const bozo::libs::Heap heapBefore = libraries.heap;
            const bozo::libs::McState mcBefore = libraries.mc;
            const bozo::libs::IopHeap iopHeapBefore = libraries.sif.heap;
            const CdDrive cdBefore(libraries.cd);
            // The port's in-game Options pages wrap the options screen's key handler with state of their own (its page:
            // Circle goes back to the root page there, and from the root starts the screen's fade): the decompiled
            // side's call would leave the original's another page (BattleMenuCursor, EdMenuMode).
            const std::shared_ptr<dc::cheats::IngameMenuCopy> menuBefore = dc::cheats::copyIngameMenu();
            // The Cheats page's switches and one-shot edits: the decompiled side's call would take an edit and the
            // original's find none, or both toggle the same cheat.
            const std::shared_ptr<dc::cheats::EditsCopy> editsBefore = dc::cheats::copyEdits();
            // The port's native depth of field (EdDrawDOF's DepthOfField, taken over) walks the haze (0x1D18A00) with
            // a seed of its own: each side draws the same numbers (MainDraw, EdDrawDOF in the fishing scenario).
            // The fishing line's strip too: its points are counted, and the original's would follow the decompiled side's.
            const std::shared_ptr<dc::native::FactsCopy> factsBefore = dc::native::copyFacts();
            dc::audioOnTouch(libraries, keepSound);
            g_sound.saved = false;
            std::vector<uint8_t> soundBefore;
            if (g_full && dc::audioUnsaveable().empty())
            {
                bozo::state::Archive a;
                dc::audioState(a);
                soundBefore = a.data();
            }
            g_sound.armed = true;

            // A game frame that ends on the decompiled side (a routine that waits for vblanks) cannot be taken back:
            // the host's frame count and its last frame's clock would run ahead of the state put back (the clock then
            // behind its last frame's end: "no game frame ended for 600 fields"). Such a routine is DC_WAITS.
            const auto *host = dynamic_cast<const bozo::host::FreeHost *>(&bozo::port::host(rt));
            const uint64_t framesBefore = host ? host->framesEnded() : 0;
            const uint64_t limit = ctx->cycleLimit;
            ctx->cycleLimit = ~0ull;
            g_noStops = true;
            const bool ranBefore = std::exchange(g_nativeRan, false);
            invoke(*b.routine, Call{ram, ctx, rt, from});
            const bool nativeRan = g_nativeRan;
            g_nativeRan |= ranBefore;
            g_noStops = false;
            const bool soundTouched = !g_sound.armed;
            g_sound.armed = false;
            if (host && host->framesEnded() != framesBefore)
            {
                std::fprintf(stderr,
                             "[dc:decomp] a game frame ended in the check of %s@0x%06x (its decompiled side): it "
                             "waits for vblanks, mark it (or its callee that waits) DC_WAITS\n",
                             b.routine->symbol, from ? from : b.routine->address);
                std::fflush(stderr);
                std::abort();
            }
            ctx->cycleLimit = limit;
            const uint64_t randDecompiled = libraries.rand.state;
            libraries.rand = randBefore;
            libraries.heap = heapBefore;
            libraries.mc = mcBefore;
            libraries.sif.heap = iopHeapBefore;
            cdBefore.restore(libraries.cd);
            dc::cheats::restoreIngameMenu(*menuBefore);
            dc::cheats::restoreEdits(*editsBefore);
            dc::native::restoreFacts(*factsBefore);
            if (g_full && !soundTouched && !soundBefore.empty())
            {
                bozo::state::Archive a;
                dc::audioState(a);
                if (a.data() != soundBefore)
                {
                    std::fprintf(stderr, "[dc:decomp] the check of %s: the sound driver's state moved unseen\n",
                                 b.routine->symbol);
                    std::abort();
                }
            }
            if (g_sound.saved)
            {
                bozo::state::Archive back(std::move(g_sound.data));
                dc::audioState(back);
            }
            if (ctx->leaving)
                fault("the check's decompiled side of", b.routine->address, ctx->pc);
            finish(Call{ram, ctx, rt});
            // The pieces the decompiled side changed kept, and put back as they were.
            if (g_full)
                unseen(ram, b, "decompiled");
            for (const uint32_t i : pages::written())
            {
                const uint32_t at = pages::begin(i), size = pages::end(i) - at;
                g_dirty[i] = std::memcmp(ram + at, g_before.get() + at, size) != 0;
                if (g_dirty[i])
                {
                    std::memcpy(g_decompiled.get() + at, ram + at, size);
                    std::memcpy(ram + at, g_before.get() + at, size);
                }
            }
            R5900Context *decompiled = new R5900Context(*ctx);
            const World worldDecompiled = world();

            *ctx = *before;
            world() = worldBefore;
            ++g_reference;
            const bool returned = runOriginal(b, ram, ctx, rt, from, from ? decompiled->pc : before->r[31].uw[0]);
            --g_reference;
            if (from && !returned)
            {
                report(b, "resumed: pc", ctx->pc, decompiled->pc);
                ++b.failed;
                delete before;
                delete decompiled;
                return;
            }
            if (ctx->leaving || (!from && ctx->pc != before->r[31].uw[0]))
            {
                ++b.skipped; // the original left on an event due: nothing comparable (the run goes on from it)
                delete before;
                delete decompiled;
                return;
            }
            ++b.checked;
            bool ok = true;
            const uint32_t sp = decompiled->r[29].uw[0]; // the caller's: a resumed routine's frame is dead too
            uint32_t where = 0;
            if (g_full)
                unseen(ram, b, "original's");
            if (!sameMemory(ram, sp, where))
            {
                uint32_t o = 0, d = 0;
                std::memcpy(&o, ram + (where & ~3u), 4);
                std::memcpy(&d, decompiledAt(where & ~3u), 4);
                char what[64];
                std::snprintf(what, sizeof what, "memory at 0x%08x", where & ~3u);
                report(b, what, o, d);
                ok = false;
            }
            // A native routine (DC_FUNCTION) answers for its result and the registers a call preserves, no temporary; nor
            // does one that ran a native routine, whose temporaries are left in the registers.
            const bool native = nativeRan;
            const auto answersFor = [&](int r) {
                return !native || (r >= 16 && r <= 23) || r >= 28 || (r == 2 && b.routine->result == Result::v0);
            };
            for (int r = 1; r < 32; ++r)
                for (int half = 0; half < (native && r == 2 ? 1 : 2); ++half)
                    if (r != 26 && r != 27 && answersFor(r) && ctx->r[r].ud[half] != decompiled->r[r].ud[half])
                    {
                        char what[48];
                        std::snprintf(what, sizeof what, "r%d.ud[%d] (ra 0x%x)", r, half, before->r[31].uw[0]);
                        report(b, what, ctx->r[r].ud[half], decompiled->r[r].ud[half]);
                        ok = false;
                    }
            for (int f = 0; f < 32; ++f)
                if ((!native || f >= 20 || (f == 0 && b.routine->result == Result::f0)) && ctx->fu[f] != decompiled->fu[f])
                {
                    char what[48];
                    std::snprintf(what, sizeof what, "f%d (ra 0x%x)", f, before->r[31].uw[0]);
                    report(b, what, ctx->fu[f], decompiled->fu[f]);
                    ok = false;
                }
            if (!native && (ctx->hi != decompiled->hi || ctx->lo != decompiled->lo || ctx->hi1 != decompiled->hi1 ||
                ctx->lo1 != decompiled->lo1))
                report(b, "hi/lo", ctx->lo, decompiled->lo), ok = false;
            if (!native && ctx->fcr31 != decompiled->fcr31)
                report(b, "fcr31", ctx->fcr31, decompiled->fcr31), ok = false;
            if (ctx->pc != decompiled->pc)
                report(b, "pc", ctx->pc, decompiled->pc), ok = false;
            if (std::memcmp(&world(), &worldDecompiled, sizeof(World)) != 0)
                for (size_t i = 0; i < kHomeCount; ++i)
                {
                    uint64_t o = 0, d = 0; // a home is 1, 2, 4 or 8 bytes (oldVCount: 8)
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
            if (libraries.rand.state != randDecompiled)
                report(b, "rand", libraries.rand.state, randDecompiled), ok = false;
            if (ctx->cycles != decompiled->cycles)
                report(b, "cycles", ctx->cycles, decompiled->cycles), ok = false;
            if (ctx->checkpoints != decompiled->checkpoints)
                report(b, "checkpoints", ctx->checkpoints, decompiled->checkpoints), ok = false;
            if (!ok)
                ++b.failed;
            // DC_DECOMP_VF=n: the routines whose decompiled run leaves VU0's vf<n> other than the original's (the
            // check lets VU0 state differ; a caller that stores a register whole, w and all, carries it to memory).
            if (static const int vf = std::getenv("DC_DECOMP_VF") ? std::atoi(std::getenv("DC_DECOMP_VF")) : -1;
                vf > 0 && vf < 32 &&
                std::memcmp(&ctx->vu0_vf[vf], &decompiled->vu0_vf[vf], sizeof ctx->vu0_vf[vf]) != 0 && b.vfDiffs++ < 3)
                std::fprintf(stderr,
                             "[dc:decomp] vf%d %s 0x%06x: original %08x %08x %08x %08x,"
                             " decompiled %08x %08x %08x %08x\n",
                             vf, b.routine->symbol, b.routine->address, ctx->vu0_vf[vf].u[0], ctx->vu0_vf[vf].u[1],
                             ctx->vu0_vf[vf].u[2], ctx->vu0_vf[vf].u[3], decompiled->vu0_vf[vf].u[0],
                             decompiled->vu0_vf[vf].u[1], decompiled->vu0_vf[vf].u[2], decompiled->vu0_vf[vf].u[3]);
            g_tempDiffs += std::memcmp(ctx->vu0_vf, decompiled->vu0_vf, sizeof ctx->vu0_vf) != 0 ||
                           std::memcmp(&ctx->vu0_acc, &decompiled->vu0_acc, sizeof ctx->vu0_acc) != 0 ||
                           ctx->vu0_q_bits != decompiled->vu0_q_bits || ctx->vu0_status != decompiled->vu0_status ||
                           ctx->vu0_mac != decompiled->vu0_mac || ctx->vu0_clip_flags != decompiled->vu0_clip_flags;
            delete before;
            delete decompiled;
        }

        // Every decompiled routine is reached here: the runtime sets ctx->pc to the address called before an override
        // runs (bozo/runtime.h, FunctionTable).
        void run(Bound *b, uint32_t from, uint8_t *ram, R5900Context *ctx, Runtime *rt, bool outcall = true);
        // The routines run() is in, outermost first (to g_depth): a crash's report names them (crashNote).
        constexpr int kRunning = 64;
        struct Running
        {
            const Bound *bound;
            uint32_t from;
        };
        Running g_running[kRunning];

        // ---- The routines' stacks (decomp/README.md, "How a native routine stops") ------------------------------------
        // Every routine the engine enters runs on a C++ stack of its own (a Base), with the routines it calls. One in
        // the register form leaves at a stop as before: it returns, and the thread runs on at its label from the guest
        // state. A native one has no label. Its stop sets the whole stack aside (setAside), the callers' part with it;
        // the engine sees a routine that left, and runs the thread on where the stop says: the callee the thread was
        // about to enter, or the site itself. Everything comes back at the site (kNativeSites, the return address of
        // every call a native routine makes), where the stack goes on (entrySite).
        // The original's functions that were running at a stop return through the dispatcher, one by one, each at its
        // dispatch's time and with the events due taken: so do ours, those the stack held when it was set aside
        // (`through`), each on its return (Call::enter).
        // DC_TRACE_STACKS: each stack set aside and gone on, the last ones said when a thread finds none to go on; a save that
        // waits names the routines it waits for.
        const bool g_traceStacks = std::getenv("DC_TRACE_STACKS") != nullptr;
        std::array<std::array<char, 160>, 80> g_trace;
        uint32_t g_traced = 0;
        template <typename... Args> void traceStack(const char *text, Args... args)
        {
            if (g_traceStacks)
                std::snprintf(g_trace[g_traced++ % g_trace.size()].data(), g_trace[0].size(), text, args...);
        }
        struct Base
        {
            fiber::Stack *stack = nullptr;
            fiber::Stack *caller = nullptr; // where it goes when it ends or is set aside
            // Its task, then its outcome.
            Bound *bound = nullptr;
            uint32_t from = 0;
            uint8_t *ram = nullptr;
            R5900Context *ctx = nullptr;
            Runtime *rt = nullptr;
            bool ended = false;
            std::exception_ptr thrown; // the host ending the run
            int depth = 0;             // g_depth where it was entered
            int through = 0;           // the depth (from there) down to which its routines return through the dispatcher
            // Set aside: where it goes on, and its own part of g_running.
            uint32_t site = 0, sp = 0;
            uint64_t stop = 0; // g_ran at that stop
            Machine::Level *outer = nullptr; // the native routine under its own
            const Machine::Level *level = nullptr; // the native routine that was set aside, at the call it waits for
            std::vector<Running> running;
        };
        void drop(Base *b)
        {
            fiber::destroy(b->stack);
            delete b;
        }
        std::vector<Base *> g_idle;   // stacks to use again
        std::vector<Base *> g_aside;  // set aside, the innermost of a thread last
        Base *g_base = nullptr;       // the one that runs
        uint64_t g_ran = 0;           // times a stack was entered or gone on

        void baseBody()
        {
            for (;;)
            {
                Base &b = *g_base;
                try
                {
                    run(b.bound, b.from, b.ram, b.ctx, b.rt, false);
                }
                catch (...)
                {
                    b.thrown = std::current_exception();
                }
                b.ended = true;
                fiber::switchTo(b.caller);
            }
        }
        // Runs a stack until its routine ends, leaves, or is set aside.
        void go(Base *b, uint8_t *ram, bool outcall)
        {
            NativeHome home(ram); // (outside the stack: it must be undone though the stack is set aside)
            Base *was = g_base;
            const Machine machine = g_machine;
            b->caller = fiber::running();
            g_base = b;
            ++g_ran;
            g_entered += outcall;
            fiber::switchTo(b->stack);
            g_entered -= outcall;
            g_base = was;
            g_machine = machine;
            if (!b->ended)
                return;
            const std::exception_ptr thrown = std::exchange(b->thrown, nullptr);
            g_idle.push_back(b);
            if (thrown)
                std::rethrow_exception(thrown);
        }
        // `outcall`: entered as an override (an entry or a label: an out-call of its own), not by a port's override.
        void begin(Bound *bound, uint32_t from, uint8_t *ram, R5900Context *ctx, Runtime *rt, bool outcall)
        {
            if (g_mode == Mode::off || g_catchingUp)
                return run(bound, from, ram, ctx, rt, outcall); // the originals: nothing to set aside
            Base *b;
            if (g_idle.empty())
                b = new Base, b->stack = fiber::create(baseBody);
            else
                b = g_idle.back(), g_idle.pop_back();
            b->bound = bound, b->from = from, b->ram = ram, b->ctx = ctx, b->rt = rt;
            b->ended = false, b->depth = g_depth, b->through = 0, b->outer = g_machine.level;
            go(b, ram, outcall);
        }
        // A native routine's stop (ctx->leaving is set, ctx->pc where the thread goes on): back when it is at `site`, sp the native
        // routine's (its callee may have left with frames of its own on the thread's stack). since: g_ran as the routine's
        // call began.
        void setAside(uint32_t site, uint32_t sp, uint64_t since)
        {
            const Machine self = g_machine;
            Base &b = *g_base;
            b.site = site, b.sp = sp, b.ctx = self.ctx, b.stop = g_ran, b.level = self.level;
            const int levels = g_depth - b.depth;
            b.through = levels;
            b.running.assign(g_running + std::min(b.depth, kRunning), g_running + std::min(g_depth, kRunning));
            g_depth = b.depth;
            // A stack this thread set aside below this one's sp is dead, its routines left for good, unless it was
            // set aside during this very call: it is this one's callee, stopped on the way out here (what the port runs
            // round the callee may have run other routines since).
            std::erase_if(g_aside, [&](Base *a) { return a->ctx == b.ctx && a->sp < b.sp && a->stop <= since && (drop(a), true); });
            // The innermost stays last (entrySite, callerOf): a callee's stack set aside in this same stop is already
            // there, and it can wait at the same site with the same sp when neither routine has a frame of its own.
            g_aside.insert(std::find_if(g_aside.begin(), g_aside.end(),
                                        [&](const Base *a) { return a->ctx == b.ctx && a->stop > since; }), &b);
            traceStack("aside: %s at 0x%06x sp 0x%08x pc 0x%06x ctx %p, %d levels", b.bound->routine->symbol, site, b.sp, b.ctx->pc, static_cast<void *>(b.ctx), levels);
            fiber::switchTo(b.caller);
            b.depth = g_depth;
            g_depth += levels;
            for (size_t i = 0; i < b.running.size() && b.depth + static_cast<int>(i) < kRunning; ++i)
                g_running[b.depth + i] = b.running[i];
            g_machine = self;
            for (Machine::Level *l = self.level; l != b.outer; l = l->up)
                l->recursed = false;
        }
        // The thread at a native routine's site: its stack goes on.
        void entrySite(uint8_t *ram, R5900Context *ctx, Runtime *)
        {
            const uint32_t site = ctx->pc, sp = ctx->r[29].uw[0];
            traceStack("back at 0x%06x sp 0x%08x ctx %p, %zu aside", site, sp, static_cast<void *>(ctx), g_aside.size());
            for (size_t i = g_aside.size(); i-- > 0;)
            {
                Base *b = g_aside[i];
                if (b->ctx != ctx || b->site != site || b->sp != sp)
                    continue;
                g_aside.erase(g_aside.begin() + static_cast<ptrdiff_t>(i));
                const uint32_t ra = ctx->r[31].uw[0];
                go(b, ram, true);
                if (ctx->pc == 0 && !ctx->leaving) // the bottom of a thread or a handler: as in resume()
                    ctx->pc = ra;
                return;
            }
            std::fprintf(stderr, "[dc:decomp] no routine to run on at 0x%06x (sp 0x%08x)\n", site, sp);
            for (const Base *b : g_aside)
                std::fprintf(stderr, "[dc:decomp] there is %s at 0x%06x sp 0x%08x ctx %p\n", b->bound->routine->symbol, b->site, b->sp, static_cast<void *>(b->ctx));
            for (uint32_t i = g_traced < g_trace.size() ? 0 : g_traced - static_cast<uint32_t>(g_trace.size()); i < g_traced; ++i)
                std::fprintf(stderr, "[dc:decomp] %u %s\n", i, g_trace[i % g_trace.size()].data());
            std::abort();
        }
        void resume(uint8_t *ram, R5900Context *ctx, Runtime *rt);
        void resumeAt(uint8_t *ram, R5900Context *ctx, Runtime *rt);
        // main's two calls of MGEndFrame: nothing of the game is half-way there but main, which starts again after each.
        bool caughtUp(uint32_t address, uint32_t ra) { return address == 0x12d100 && (ra == 0x141b4c || ra == 0x141bcc); }
        void entry(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            Bound *b = resident(ctx->pc, rt);
            if (!b)
            {
                // An overlay routine's address while another module is resident: that module's function, as unbound;
                // or, when the address is a label inside one of its functions (a thread running on there after a stop:
                // the dispatcher asks the overrides first), that function from there: ours when we have the label
                // (the title's setTexScroll starts at 0x1db82d0, a label of the dungeon's motionDrive: the original
                // ran on there and read a field's stale guest word, the frame animations skipped for a frame).
                if (RecompiledFunction other = rt->functions.generated(ctx->pc))
                    return other(ram, ctx, rt);
                const auto label = std::lower_bound(g_labels.begin(), g_labels.end(), ctx->pc,
                                                    [](const Label &l, uint32_t a) { return l.pc < a; });
                if (label != g_labels.end() && label->pc == ctx->pc)
                    return resume(ram, ctx, rt);
                if (const BozoResumeEntry *e = rt->functions.resumeEntry(ctx->pc))
                    return e->resume(ram, ctx, rt);
                std::fprintf(stderr, "[dc:decomp] 0x%06x called with no module resident there\n", ctx->pc);
                std::abort();
            }
            if (g_catchingUp && caughtUp(b->routine->address, ctx->r[31].uw[0]))
            {
                g_catchingUp = false;
                fromGuest(ram);
                g_guestHome = false;
                return; // (not to its return address: the dispatcher runs the thread on from here, with no original under it)
            }
            begin(b, 0, ram, ctx, rt, true);
        }
        // A port override's original (portOriginal): the routine when bound, else the recompiled function.
        void original(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            if (Bound *b = find(ctx->pc))
                return begin(b, 0, ram, ctx, rt, false);
            for (const auto &w : g_wrapped)
                if (w.first == ctx->pc)
                    return w.second(ram, ctx, rt);
            for (const auto &c : g_called)
                if (c.first == ctx->pc)
                    return c.second(ram, ctx, rt);
            std::fprintf(stderr, "[dc:decomp] a port override's original entered at 0x%06x\n", ctx->pc);
            std::abort();
        }
        // A stop inside a routine (one of its DC_RESUMES labels): the dispatcher runs the thread on here.
        // The dispatcher runs a thread on at a label as at any override (FreeHost::runOverride), whose return address
        // is r31 as the label found it: what the last call there left (a callee returning to the label), not where the
        // routine returns. An override that does not come back to its return address stops there (abi.md section 3:
        // the thread runs on from there), the same as the generated code's return to the dispatcher, except at 0: the
        // bottom of a handler or a thread, which returns there to end, and stopped there faulted ("no code at 0x0":
        // the vblank handler resumed after its round trip at PlayTimeCount, the options screen open in town). There
        // the override gives runOverride its return address back and leaves r31 (0) for Dispatcher::enter, which
        // takes it as the pc: the handler ends as the original's does.
        void resume(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t ra = ctx->r[31].uw[0];
            resumeAt(ram, ctx, rt);
            if (ctx->pc == 0 && !ctx->leaving)
                ctx->pc = ra;
        }
        void resumeAt(uint8_t *ram, R5900Context *ctx, Runtime *rt)
        {
            const uint32_t pc = ctx->pc;
            auto it = std::lower_bound(g_labels.begin(), g_labels.end(), pc,
                                       [](const Label &l, uint32_t a) { return l.pc < a; });
            if (it == g_labels.end() || it->pc != pc)
                std::abort();
            const BozoResumeEntry *e = nullptr;
            bool asked = false;
            for (; it != g_labels.end() && it->pc == pc; ++it)
            {
                Bound &b = g_bound[it->bound];
                if (!b.routine->module)
                    return begin(&b, pc, ram, ctx, rt, true);
                if (!asked)
                    e = rt->functions.resumeEntry(pc), asked = true;
                if (e && e->resume == b.originalResume)
                    return begin(&b, pc, ram, ctx, rt, true);
            }
            // A label of one overlay's routine where the resident one's routine starts (12 such addresses between the
            // title and the dungeon): that routine, called.
            if (Bound *b = resident(pc, rt))
                return begin(b, 0, ram, ctx, rt, true);
            // An overlay routine's label while another module is resident: its function runs on, as unbound.
            if (!asked)
                e = rt->functions.resumeEntry(pc);
            if (e)
                return e->resume(ram, ctx, rt);
            std::fprintf(stderr, "[dc:decomp] resumed at 0x%06x with no module resident there\n", pc);
            std::abort();
        }
        void run(Bound *b, uint32_t from, uint8_t *ram, R5900Context *ctx, Runtime *rt, bool outcall)
        {
            if (from)
                ++b->resumed;
            else
                ++b->calls;
            // DC_DECOMP_TRACE=a,b: the first calls' sp and ra (which thread, which caller), a0 and a1 (the object).
            if (b->trace && b->calls <= 16)
                std::fprintf(stderr, "[dc:decomp] trace %s call %" PRIu64 ": sp 0x%08x ra 0x%08x a0 0x%08x a1 0x%08x\n",
                             b->routine->symbol, b->calls, ctx->r[29].uw[0], ctx->r[31].uw[0], ctx->r[4].uw[0],
                             ctx->r[5].uw[0]);
            if (b->routine->kind == Kind::probe)
            {
                b->original(ram, ctx, rt);
                return;
            }
            if (from)
                ctx->pc = from; // the original's resume entry runs on from ctx->pc
            if (g_mode == Mode::off || g_catchingUp || b->skip || g_reference > 0)
            {
                // In place, as if nothing were bound: it may leave like any guest code (or, inside the check's
                // reference side, run on the copy that cannot).
                GuestHome home(ram);
                (from ? b->originalResume : b->original)(ram, ctx, rt);
                return;
            }
            NativeHome home(ram);
            record::reclaim(); // the native blocks back in their homes, if guest code took one out in an earlier frame
            ++g_depth;
            if (g_depth <= kRunning)
                g_running[g_depth - 1] = {b, from};
            // Checked at any depth while no check runs (its decompiled side: g_noStops; its original: g_reference,
            // above): a check keeps one copy of the state at a time. DC_DECOMP_OUTER=1: the outermost routine only.
            const bool checkable = g_mode == Mode::check && !b->unchecked && !g_noStops && (!g_outerOnly || g_depth == 1);
            const uint32_t waitsFor = b->routine->waitsFor;
            const bool waits = b->routine->waits || (waitsFor && (from || ctx->r[4].uw[0] == waitsFor));
            if (checkable && waits)
                ++b->skipped;
            if (checkable && !waits &&
                (from ? b->resumed <= 4096 || g_every : sampled(*b, g_depth > 1)))
                check(*b, ram, ctx, rt, from);
            else
            {
                const Call call{ram, ctx, rt, from};
                g_entered += outcall;
                invoke(*b->routine, call);
                g_entered -= outcall;
                if (!ctx->leaving) // left: ctx->pc is where the thread goes on, in the original
                    finish(call);
            }
            --g_depth;
        }

        void summary()
        {
            // The world as the run leaves it (worldLeaving brought it from its guest home: guest RAM is gone by now),
            // for comparing with a reference's guest words (decomp/tools/world.py).
            std::fprintf(stderr, "[dc:decomp] world:");
            for (size_t i = 0; i < kHomeCount; ++i)
            {
                uint64_t v = 0; // a home is 1, 2, 4 or 8 bytes (oldVCount: 8)
                std::memcpy(&v, reinterpret_cast<const uint8_t *>(&world()) + kHomes[i].field, kHomes[i].size);
                std::fprintf(stderr, " 0x%06x/%u 0x%" PRIx64, kHomes[i].guest, kHomes[i].size, v);
            }
            std::fprintf(stderr, "\n");
            // DC_DECOMP_CALLS=1: the on mode's calls too (what a scenario reaches past where its check stops).
            if (g_mode == Mode::on && std::getenv("DC_DECOMP_CALLS"))
                for (const Bound &b : g_bound)
                    if ((b.calls || b.resumed) && b.routine->kind != Kind::probe)
                        std::fprintf(stderr, "[dc:decomp] %-48s 0x%06x calls %8" PRIu64 " resumed %" PRIu64 "\n",
                                     b.routine->symbol, b.routine->address, b.calls, b.resumed);
            if (g_mode == Mode::on)
                return;
            uint64_t failed = 0, checked = 0;
            for (const Bound &b : g_bound)
            {
                failed += b.failed;
                checked += b.checked;
                if (g_mode == Mode::check && (b.calls || std::getenv("DC_DECOMP_ALL")) && b.routine->kind != Kind::probe)
                    std::fprintf(stderr, "[dc:decomp] %-48s 0x%06x calls %8" PRIu64 " checked %6" PRIu64 " skipped %" PRIu64 " failed %" PRIu64 "%s\n",
                                 b.routine->symbol, b.routine->address, b.calls, b.checked, b.skipped, b.failed,
                                 b.resumed ? (" resumed " + std::to_string(b.resumed)).c_str() : "");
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

    bool Call::jump(uint32_t target) const { return !g_noStops && bozo_jump(ram, ctx, rt, target); }

    bool Call::recursedReturn(bool recursed, std::initializer_list<uint32_t> own) const
    {
        const uint32_t ra = ctx->r[31].uw[0];
        if (!recursed || std::find(own.begin(), own.end(), ra) != own.end() || g_noStops || ctx->outcall > g_entered)
            return false;
        bozo_leave(ram, ctx, rt, ra);
        return ctx->leaving != 0;
    }

    bool Call::recursionReturned(uint32_t site) const
    {
        if (g_noStops || ctx->outcall <= g_entered)
            return false;
        bozo_leave(ram, ctx, rt, site);
        return ctx->leaving != 0;
    }

    bool Call::callGuest(uint32_t cycles, uint32_t callee, uint32_t site) const
    {
        return callSite(cycles, callee, site) || enter(callee, site);
    }

    bool Call::tailCall(uint32_t callee) const
    {
        return enter(callee, ctx->r[31].uw[0]);
    }

    bool Call::enter(uint32_t callee, uint32_t site) const
    {
        if (!g_noStops)
        {
            // As the generated code calls an address it does not know statically: overrides (ours included), library
            // stubs and recompiled routines alike. On the thread's context: a stop in it leaves (kernel.md 3b), and so
            // does a recursive call's return there; the thread then runs on from there in recompiled code.
            const uint64_t native = record::native(); // the native blocks (record.h), if the callee takes one out
            const uint64_t was[3] = {ctx->r[4].ud[0], ctx->r[5].ud[0], ctx->r[6].ud[0]};
            uint32_t args[3] = {ctx->r[4].uw[0], ctx->r[5].uw[0], ctx->r[6].uw[0]};
            int32_t v0 = 0;
            const bool moved = native && record::libcCallee(callee) && record::libc(ram, callee, args, v0);
            if (moved) // the engine's memcpy, memset, strcpy, strcmp or strlen done natively: the library runs on none
                for (int i = 0; i < 3; ++i)
                    ctx->r[4 + i].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(args[i])));
            Bound *b = moved ? nullptr : resident(callee, rt);
            if (b && b->direct)
            {
                // A routine of ours, called directly: what the engine's way there (bozo_call_indirect, its library
                // entry, FreeHost::runOverride, then entry()) does that guest code can see, without its lookups and
                // counts. Already inside an override (this routine's), so the callee is never the outermost one, and
                // an out-call of its own would change nothing the engine asks (ctx->outcall stays non-zero; leave()
                // and ownContext() ask only that): it runs in this one, not counted in g_entered either (the
                // recursion rules compare ctx->outcall with it), then the out-call's end and the time limit as the
                // engine sets them after a call, and the return address.
                bozo::ee::Dispatcher &d = bozo::port::dispatcher(rt);
                ctx->pc = callee;
                run(b, 0, ram, ctx, rt, false);
                d.markOutcallEnd(ctx);
                d.updateLimit(ctx);
                if (!rt->stopDeferred)
                    ctx->pc = ctx->r[31].uw[0];
                if (g_base && !ctx->leaving && g_base->through > g_depth - g_base->depth)
                {
                    g_base->through = g_depth - g_base->depth;
                    bozo_leave(ram, ctx, rt, site); // the callee ran when the stack was set aside
                }
            }
            else
                bozo_call_indirect(ram, ctx, rt, callee);
            if (moved)
            {
                for (int i = 0; i < 3; ++i)
                    ctx->r[4 + i].ud[0] = was[i]; // (as the library leaves them)
                ctx->r[2].sd[0] = v0; // its return value
                ctx->r[2].ud[1] = 0;
            }
            if (ctx->leaving)
                return true; // (a block taken out comes home at a routine's entry in a later frame)
            if (native)
                record::returned(callee, native);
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

    Machine g_machine;

    void fillFrame(uint8_t *ram, uint32_t sp, uint32_t size)
    {
        for (uint32_t i = 0; i < size; i += 4)
            std::memcpy(at(ram, sp + i, 4), g_junk, 4);
    }
    // (read once, as the program starts)
    [[maybe_unused]] const bool g_junkRead = [] {
        static uint32_t word;
        if (const char *e = std::getenv("DC_STACK_JUNK"))
            word = static_cast<uint32_t>(std::strtoul(e, nullptr, 16)), g_junk = &word;
        return true;
    }();

    void callRoutine(uint32_t address, bool named)
    {
        const Call call{g_machine.ram, g_machine.ctx, g_machine.rt};
        const uint32_t site = g_machine.site, sp = g_machine.ctx->r[29].uw[0];
        const bool self = named && g_machine.level->address == address;
        if (self)
            g_machine.level->recursed = g_selfCall = true;
        const uint64_t since = g_ran;
        if (call.callGuest(8, address, site))
            setAside(site, sp, since);
        g_selfCall = false;
        if (self && call.recursionReturned(site))
            setAside(site, sp, since);
    }
    // The port's hooks' question (runtime/dc_caller.h).
    dc::Caller callerOf(const R5900Context *ctx, int up)
    {
        const uint32_t ra = ctx->r[31].uw[0];
        if (std::find(std::begin(kNativeSites), std::end(kNativeSites), ra) == std::end(kNativeSites))
            return {ra};
        const Machine::Level *level = g_machine.level;
        // A stop at the call itself (the timer's, as the callee is entered): the caller's stack is set aside and the
        // engine enters the callee, with none of this thread's stacks running.
        if (!g_base || g_base->ctx != ctx)
            for (size_t i = g_aside.size(); i-- > 0;)
                if (const Base *b = g_aside[i]; b->ctx == ctx && b->site == ra && b->sp == ctx->r[29].uw[0])
                {
                    level = b->level;
                    break;
                }
        for (; level && up > 0; --up)
            level = level->up;
        if (!level)
            return {ra};
        return {level->from ? level->from : level->address, {level->told[0], level->told[1]}, true};
    }

    void nativePart(const Call &call, void (*body)(void *), void *of)
    {
        g_nativeRan = true;
        Machine::Level level{0, false, g_machine.level};
        const Machine was = std::exchange(g_machine, Machine{call.ram, call.ctx, call.rt, 0, &level});
        g_machine.site = kNativeSites[call.ctx->r[31].uw[0] == kNativeSites[0]];
        body(of);
        g_machine = was;
    }
    void enableInterrupts() { bozo_set_interrupts(g_machine.ram, g_machine.ctx, g_machine.rt, true); }
    uint64_t portSite64(uint32_t site, std::initializer_list<PortRegister> taken, int answer)
    {
        R5900Context &ctx = *g_machine.ctx;
        decltype(ctx.r) were;
        std::memcpy(were, ctx.r, sizeof were);
        for (const PortRegister &t : taken)
            ctx.r[t.number].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(t.value)));
        bozo_native_instruction(g_machine.ram, &ctx, g_machine.rt, site);
        const uint64_t answered = ctx.r[answer].ud[0];
        std::memcpy(ctx.r, were, sizeof were);
        return answered;
    }
    void loopTurned()
    {
        const Call call{g_machine.ram, g_machine.ctx, g_machine.rt};
        const uint32_t site = g_machine.site, sp = g_machine.ctx->r[29].uw[0];
        if (call.checkpoint(32, site))
            setAside(site, sp, g_ran);
    }
    void jumpTable()
    {
        const Call call{g_machine.ram, g_machine.ctx, g_machine.rt};
        const uint32_t site = g_machine.site, sp = g_machine.ctx->r[29].uw[0];
        call.ctx->r[31].ud[0] = 0; // (the engine takes a jump to ra as a return)
        if (call.checkpoint(8, site) || call.jump(site))
            setAside(site, sp, g_ran);
    }
    std::string stacksUnsaveable()
    {
        std::string why = g_aside.empty() && !g_catchingUp ? std::string{} : "a routine of the game is half-way";
        if (g_traceStacks && !why.empty())
            for (const Base *b : g_aside)
                why += std::format(" {} (at 0x{:x}, sp 0x{:x}, thread {}, stop {})", b->bound->routine->symbol, b->site, b->sp, static_cast<const void *>(b->ctx), b->stop);
        return why;
    }
    void dropStacks()
    {
        for (Base *b : g_aside)
            drop(b);
        g_aside.clear();
    }

    void worldArrived(uint8_t *ram, bool restartable)
    {
        g_catchingUp = g_mode != Mode::off && !restartable;
        g_guestHome = g_mode == Mode::off || g_catchingUp;
        if (g_guestHome)
            toGuest(ram);
    }
    bool worldRestartable() { return g_mode != Mode::off && !g_catchingUp; }
    void worldLeaving(uint8_t *ram)
    {
        if (g_guestHome)
            fromGuest(ram);
    }
    bool running() { return g_mode != Mode::off; }

    void crashNote(std::FILE *out)
    {
        std::fprintf(out, "[dc:crash] in %d decompiled routine(s)%s", g_depth,
                     g_mode == Mode::check ? " (check mode)" : "");
        for (int i = 0; i < g_depth && i < kRunning; ++i)
            if (g_running[i].from)
                std::fprintf(out, " %s@0x%06x", g_running[i].bound->routine->symbol, g_running[i].from);
            else
                std::fprintf(out, " %s", g_running[i].bound->routine->symbol);
        std::fputc('\n', out);
    }

    uint8_t *home(uint8_t *ram, uint32_t address)
    {
        // The world's words first: the small data's block holds their old guest copies too. (The homes by address,
        // searched: the port's renderer asks for every model's words.)
        static const std::vector<const Home *> byAddress = [] {
            std::vector<const Home *> v;
            for (size_t i = 0; i < kHomeCount; ++i)
                v.push_back(&kHomes[i]);
            std::sort(v.begin(), v.end(), [](const Home *a, const Home *b) { return a->guest < b->guest; });
            return v;
        }();
        if (!g_guestHome)
        {
            auto it = std::upper_bound(byAddress.begin(), byAddress.end(), address,
                                       [](uint32_t a, const Home *h) { return a < h->guest; });
            if (it != byAddress.begin() && address - (*--it)->guest < (*it)->size)
                return reinterpret_cast<uint8_t *>(&world()) + (*it)->field + (address - (*it)->guest);
        }
        if (uint8_t *p = nativeAt(address, 1))
            return p;
        return ram + address;
    }

    Add::Add(Routine &routine, bool native)
    {
        routine.native = native;
        routine.next = g_routines;
        g_routines = &routine;
    }
    AddSharedExpect::AddSharedExpect(SharedExpect &expect)
    {
        expect.next = g_sharedExpect;
        g_sharedExpect = &expect;
    }

    // Whether BozoEngine answers the main image's function at that address itself, in place of the game's code there:
    // as FreeHost::setUp, at an address of the external table (the recompiler's; the toml's `native` functions, DC's
    // soft-double libm, are not there: their code runs), a kernel call by name, else one of its libraries' functions.
    static bool engineAnswers(uint32_t address, const char *symbol)
    {
        const BozoExternalEntry *const end = dc_external_table + dc_external_count;
        const BozoExternalEntry *const e = std::lower_bound(
            dc_external_table, end, address, [](const BozoExternalEntry &x, uint32_t a) { return x.address < a; });
        if (e == end || e->address != address)
            return false;
        static const std::set<std::string> libraries = [] {
            std::vector<bozo::libs::Function> f;
            bozo::libs::addLibc(f), bozo::libs::addLibm(f), bozo::libs::addGs(f), bozo::libs::addDma(f);
            bozo::libs::addPad(f), bozo::libs::addPad2(f), bozo::libs::addMc(f), bozo::libs::addCd(f);
            bozo::libs::addMpeg(f), bozo::libs::addSif(f), bozo::libs::addTimer(f);
            std::set<std::string> names;
            for (const bozo::libs::Function &x : f)
                names.insert(x.name);
            return names;
        }();
        return bozo::ee::kernelCallByName(symbol) != bozo::ee::KernelCall::None || libraries.count(symbol) != 0;
    }

    namespace
    {
        // The ELF's original image (its loaded segments and gp), as BozoEngine's tools/decomp_sig.py reads it.
        struct Elf
        {
            std::vector<uint8_t> data;
            bozo::decomp::Image image;
        };
        template <typename T>
        T elfRead(const std::vector<uint8_t> &d, size_t o)
        {
            T v{};
            if (o + sizeof(T) <= d.size())
                std::memcpy(&v, d.data() + o, sizeof(T));
            return v;
        }
        bool loadElf(const std::string &path, Elf &e)
        {
            std::ifstream f(path, std::ios::binary);
            if (!f)
                return false;
            e.data.assign(std::istreambuf_iterator<char>(f), {});
            const auto &d = e.data;
            if (d.size() < 0x34 || std::memcmp(d.data(), "\x7f" "ELF\x01\x01", 6) != 0)
                return false;
            const uint32_t entry = elfRead<uint32_t>(d, 0x18), phoff = elfRead<uint32_t>(d, 0x1C),
                           shoff = elfRead<uint32_t>(d, 0x20);
            const uint16_t phentsize = elfRead<uint16_t>(d, 0x2A), phnum = elfRead<uint16_t>(d, 0x2C),
                           shentsize = elfRead<uint16_t>(d, 0x2E), shnum = elfRead<uint16_t>(d, 0x30);
            for (uint32_t k = 0; k < phnum; ++k)
            {
                const size_t ph = phoff + k * phentsize;
                const uint32_t type = elfRead<uint32_t>(d, ph), off = elfRead<uint32_t>(d, ph + 4),
                               vaddr = elfRead<uint32_t>(d, ph + 8), filesz = elfRead<uint32_t>(d, ph + 16);
                if (type == 1 && filesz && off + filesz <= d.size())
                    e.image.segments.push_back({vaddr, d.data() + off, filesz});
            }
            for (uint32_t k = 0; k < shnum && !e.image.gp; ++k)
            {
                const size_t sh = shoff + k * shentsize;
                if (elfRead<uint32_t>(d, sh + 4) != 2) // SHT_SYMTAB
                    continue;
                const uint32_t off = elfRead<uint32_t>(d, sh + 16), size = elfRead<uint32_t>(d, sh + 20),
                               link = elfRead<uint32_t>(d, sh + 24);
                const uint32_t strOff = elfRead<uint32_t>(d, shoff + link * shentsize + 16);
                for (uint32_t m = 0; m < size / 16; ++m)
                {
                    const uint32_t name = elfRead<uint32_t>(d, off + 16 * m);
                    if (strOff + name + 4 <= d.size() &&
                        std::strcmp(reinterpret_cast<const char *>(d.data() + strOff + name), "_gp") == 0)
                        e.image.gp = elfRead<uint32_t>(d, off + 16 * m + 4);
                }
            }
            // No _gp: the entry's lui gp, hi; addiu (or ori) gp, gp, lo.
            for (uint32_t i = 0, hi = 0, w = 0, seen = 0; !e.image.gp && i < 64 && e.image.word(entry + 4 * i, w); ++i)
                if (w >> 16 == 0x3C1C)
                    hi = (w & 0xFFFF) << 16, seen = 1;
                else if (seen && (w >> 16 == 0x279C || w >> 16 == 0x379C))
                    e.image.gp = w >> 16 == 0x379C ? (hi | (w & 0xFFFF))
                                                   : hi + static_cast<uint32_t>(static_cast<int16_t>(w & 0xFFFF));
            return true;
        }

        // Binds BozoEngine's shared routines at the library functions decomp/src/shared.cpp lists (DC_SHARED: DC's own
        // copies left the tree), each a Routine of g_routines then, installed below like DC's own. bindShared must find
        // exactly that list. DC_DECOMP_SHARED=0: none bound (their generated code runs). DC_DECOMP_SHARED_LIST=1: lists
        // the DC_SHARED lines (and DC_SHARED_RESUMES) for every main-ELF routine of DC's own that a shared routine
        // matches (nothing the port overrides) and every one decomp/src/shared.cpp lists, then stops: what
        // decomp/src/shared.cpp holds and DC's tree then drops.
        void bindSharedRoutines(bozo::port::Registry &registry, const std::string &elf)
        {
            if (const char *e = std::getenv("DC_DECOMP_SHARED"); e && e[0] == '0')
            {
                std::fprintf(stderr, "[dc:decomp] shared routines: off (DC_DECOMP_SHARED=0)\n");
                return;
            }
            bool mistakes = false;
            for (const std::string &error : bozo::decomp::sharedRegistryErrors())
            {
                std::fprintf(stderr, "[dc:decomp] shared registry: %s\n", error.c_str());
                mistakes = true;
            }
            if (mistakes)
                std::abort();
            static Elf image;
            if (elf.empty() || !loadElf(elf, image))
            {
                std::fprintf(stderr, "[dc:decomp] shared routines: none bound, cannot read the ELF %s (their generated "
                                     "code runs)\n", elf.c_str());
                return;
            }
            const bool listing = std::getenv("DC_DECOMP_SHARED_LIST") != nullptr;
            std::map<uint32_t, const Routine *> own;
            for (const Routine *r = g_routines; r; r = r->next)
                if (!r->module)
                    own.emplace(r->address, r);
            std::map<uint32_t, SharedExpect *> expected;
            for (SharedExpect *e = g_sharedExpect; e; e = e->next)
                expected.emplace(e->address, e);
            // The candidates: every generated function of the main ELF. Bound only at the list's (listing: at DC's own
            // routines the port leaves alone); the port's own always wins.
            bozo::decomp::BindOptions options;
            std::vector<bozo::decomp::Candidate> candidates;
            for (size_t i = 0; i < dc_resume_count; ++i)
            {
                const uint32_t a = dc_resume_table[i].start;
                candidates.push_back({a, dc_resume_table[i].end - a});
                const auto o = own.find(a);
                const bool portOwns = registry.find(a) != nullptr;
                if (listing)
                {
                    if ((o == own.end() || o->second->replaced || o->second->kind == Kind::probe || portOwns) &&
                        !expected.count(a))
                        options.skip.push_back(a);
                }
                else if (!expected.count(a))
                    options.skip.push_back(a);
                else if (o != own.end() || portOwns)
                {
                    std::fprintf(stderr, "[dc:decomp] 0x%06x: decomp/src/shared.cpp binds %s where %s\n", a,
                                 expected[a]->routine, portOwns ? "the port overrides it" : "DC's own routine still is");
                    options.skip.push_back(a), mistakes = true;
                }
            }
            options.patched.assign(kSharedPatched, kSharedPatched + kSharedPatchedCount);
            for (size_t i = 0; i < kSharedTailCallCount; ++i)
                options.tailCallSites.push_back({kSharedTailCalls[i].at, kSharedTailCalls[i].target});
            std::vector<std::string> notes;
            options.notes = &notes;
            g_sharedBindings = bozo::decomp::bindShared(image.image, candidates, options);
            if (listing)
            {
                for (const bozo::decomp::Binding &b : g_sharedBindings)
                {
                    const auto o = own.find(b.address);
                    std::printf("DC_SHARED(0x%06x, \"%s\", \"%s\");\n", b.address,
                                o != own.end() ? o->second->symbol : expected.at(b.address)->symbol, b.routine->name);
                    if (b.routine->resumeCount)
                    {
                        std::printf("DC_SHARED_RESUMES(0x%06x", b.address);
                        for (uint32_t k = 0; k < b.routine->resumeCount; ++k)
                            std::printf(", 0x%06x", b.address + b.routine->resumes[k]);
                        std::printf(");\n");
                    }
                }
                for (const std::string &n : notes)
                    std::fprintf(stderr, "[dc:decomp] shared note: %s\n", n.c_str());
                std::fprintf(stderr, "[dc:decomp] shared routines: %zu of DC's own match\n", g_sharedBindings.size());
                std::fflush(stdout);
                std::exit(0);
            }
            std::set<uint32_t> bound;
            for (const bozo::decomp::Binding &b : g_sharedBindings)
            {
                bound.insert(b.address);
                const auto it = expected.find(b.address);
                if (it == expected.end() || std::strcmp(it->second->routine, b.routine->name) != 0)
                {
                    std::fprintf(stderr, "[dc:decomp] shared %s binds at 0x%06x, which decomp/src/shared.cpp %s\n",
                                 b.routine->name, b.address, it == expected.end() ? "does not list" : "gives another routine");
                    mistakes = true;
                    continue;
                }
                // Its labels must be the externals DC_SHARED_RESUMES made (else a stop there resumes the original).
                bool same = it->second->resumeCount == b.routine->resumeCount;
                for (uint32_t k = 0; same && k < b.routine->resumeCount; ++k)
                    same = it->second->resumes[k] == b.address + b.routine->resumes[k];
                if (!same)
                {
                    std::fprintf(stderr, "[dc:decomp] shared %s at 0x%06x: its labels are not decomp/src/shared.cpp's "
                                         "DC_SHARED_RESUMES (DC_DECOMP_SHARED_LIST=1 lists them)\n", b.routine->name, b.address);
                    mistakes = true;
                }
            }
            for (const auto &[address, e] : expected)
                if (!bound.count(address))
                {
                    std::fprintf(stderr, "[dc:decomp] %s @0x%06x: decomp/src/shared.cpp binds %s there, BozoEngine does "
                                         "not\n", e->symbol, address, e->routine);
                    char prefix[16];
                    std::snprintf(prefix, sizeof prefix, "0x%08x", address);
                    for (const std::string &n : notes)
                        if (n.rfind(prefix, 0) == 0)
                            std::fprintf(stderr, "[dc:decomp]   %s\n", n.c_str());
                    mistakes = true;
                }
            if (mistakes)
                std::abort();
            // Every binding a Routine of DC's, installed with the rest (the check and the labels as theirs).
            g_sharedRoutines.reserve(g_sharedBindings.size());
            g_sharedResumes.reserve(g_sharedBindings.size());
            size_t dispatcherTails = 0;
            for (const bozo::decomp::Binding &b : g_sharedBindings)
            {
                const SharedExpect &e = *expected.at(b.address);
                const Result result = b.routine->result == bozo::decomp::Result::f0     ? Result::f0
                                      : b.routine->result == bozo::decomp::Result::none ? Result::none
                                                                                        : Result::v0;
                auto r = std::make_unique<Routine>(Routine{b.address, e.symbol,
                                                           b.routine->kind == bozo::decomp::Kind::leaf ? Kind::leaf : Kind::calls,
                                                           result, nullptr, nullptr});
                auto &labels = g_sharedResumes.emplace_back();
                for (uint32_t k = 0; k < b.routine->resumeCount; ++k)
                    labels.push_back(b.address + b.routine->resumes[k]);
                r->resumes = labels.data();
                r->resumeCount = static_cast<uint32_t>(labels.size());
                r->waits = b.routine->waits;
                r->shared = &b;
                for (const bozo::decomp::Reference &ref : b.refs)
                    dispatcherTails += ref.kind == bozo::decomp::RefKind::tail && ref.form == bozo::decomp::TailForm::dispatcher;
                r->next = g_routines;
                g_routines = r.get();
                g_sharedRoutines.push_back(std::move(r));
            }
            std::set<const bozo::decomp::SharedRoutine *> routines;
            for (const bozo::decomp::Binding &b : g_sharedBindings)
                routines.insert(b.routine);
            std::fprintf(stderr, "[dc:decomp] shared routines: %zu bindings of %zu BozoEngine routines (%zu tail calls "
                                 "through the dispatcher)\n", g_sharedBindings.size(), routines.size(), dispatcherTails);
        }
    }

    void install(Runtime &rt, bozo::port::Registry &registry, std::initializer_list<Module> modules,
                 const std::string &elf)
    {
        bool none = false;
        if (const char *env = std::getenv("DC_DECOMP"))
        {
            const std::string v = env;
            none = v == "none";
            g_mode = v == "off" || v == "0" || none ? Mode::off : v == "check" ? Mode::check : Mode::on;
        }
        g_guestHome = g_mode == Mode::off; // the game's own words, as loaded
        // DC_DECOMP=none: nothing bound, not even the off mode's wrappers (an original entered through one runs inside
        // an override, where a recursive original's inner returns leave it: search_tree at boot stops more often than
        // in the game). The plain recompiled game, the references' baseline; the world in its guest home throughout.
        if (none)
            return;
        dc::g_callerOf = [](const R5900Context *ctx, int up) { return callerOf(ctx, up); };
        // BozoEngine's shared routines read the game's native blocks where they live, as DC's own (guest.h, record.h).
        bozo::decomp::g_nativeAt = [](uint32_t address, uint32_t size) { return nativeAt(address, size); };
        bindSharedRoutines(registry, elf);
        bool mistakes = false;
        for (Routine *r = g_routines; r; r = r->next)
        {
            // An overlay's routine: its module's own tables (no module is resident yet, and another may be later).
            const Module *module = nullptr;
            if (r->module)
            {
                for (const Module &m : modules)
                    if (std::strcmp(m.name, r->module) == 0)
                        module = &m;
                if (!module)
                {
                    std::fprintf(stderr, "[dc:decomp] %s @0x%06x: no module %s\n", r->symbol, r->address, r->module);
                    std::abort();
                }
            }
            const auto generatedIn = [&](uint32_t address) -> RecompiledFunction {
                if (!module)
                    return rt.functions.generated(address);
                const BozoFunctionEntry *end = module->functions + module->count;
                const BozoFunctionEntry *f = std::lower_bound(module->functions, end, address,
                                                              [](const BozoFunctionEntry &x, uint32_t a) { return x.address < a; });
                return f != end && f->address == address ? f->function : nullptr;
            };
            const auto resumeIn = [&](uint32_t address) -> const BozoResumeEntry * {
                if (!module)
                    return rt.functions.resumeEntry(address);
                for (size_t i = 0; i < module->resumeCount; ++i)
                    if (module->resume[i].start <= address && address < module->resume[i].end)
                        return &module->resume[i];
                return nullptr;
            };
            RecompiledFunction original = generatedIn(r->address);
            // Overridden by the port (a wrapping override runs it), or answered by BozoEngine itself in place of the
            // game's code: its kernel calls and libraries, which the host binds by symbol at the external table's
            // functions of that name (__kernel_sinf, SyncDCache...). Bound, the routine would take the engine's answer
            // away.
            const bool overridden = (registry.find(r->address) && !wrapped(r->address)) ||
                                    (!r->module && engineAnswers(r->address, r->symbol));
            if ((!original || overridden) && r->kind == Kind::probe)
                continue; // a probe only counts: one the port or nothing answers is left out
            if (!original || overridden != r->replaced)
            {
                // No recompiled function there, the port already overrides it (no DC_REPLACED), or a DC_REPLACED one it
                // does not: a mistake in the routine's address. All of them listed, then the stop.
                std::fprintf(stderr, "[dc:decomp] %s @0x%06x: %s\n", r->symbol, r->address,
                             !original    ? "no recompiled function at that address"
                             : overridden ? "already answered by the port or the engine (DC_REPLACED?)"
                                          : "DC_REPLACED, but neither the port nor the engine answers it");
                mistakes = true;
                continue;
            }
            if (r->replaced)
                continue; // the port's or the engine's (DC_REPLACED): written out, never bound
            g_bound.push_back(Bound{r, original});
            if (r->resumeCount)
            {
                const BozoResumeEntry *e = resumeIn(r->address);
                if (!e || e->start != r->address)
                {
                    std::fprintf(stderr, "[dc:decomp] %s @0x%06x: no resume entry\n", r->symbol, r->address);
                    std::abort();
                }
                g_bound.back().originalResume = e->resume;
                for (uint32_t i = 0; i < r->resumeCount; ++i)
                    if (r->resumes[i] <= e->start || r->resumes[i] >= e->end || registry.find(r->resumes[i]))
                    {
                        std::fprintf(stderr, "[dc:decomp] %s: label 0x%06x is not inside it [0x%06x, 0x%06x)%s\n", r->symbol,
                                     r->resumes[i], e->start, e->end, registry.find(r->resumes[i]) ? " or already bound" : "");
                        std::abort();
                    }
            }
        }
        if (mistakes)
            std::abort();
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
        // DC_DECOMP_CHECK=...: check mode compares these alone, the others run decompiled (with DC_DECOMP_EVERY=1, every
        // call of a few routines, deep in a run, in minutes).
        const char *checkList = std::getenv("DC_DECOMP_CHECK");
        for (Bound &b : g_bound)
        {
            b.skip = listed(skipList, *b.routine) || (onlyList && !listed(onlyList, *b.routine));
            b.trace = listed(traceList, *b.routine);
            b.unchecked = checkList && !listed(checkList, *b.routine);
        }
        g_every = std::getenv("DC_DECOMP_EVERY") != nullptr;
        std::sort(g_bound.begin(), g_bound.end(),
                  [](const Bound &a, const Bound &b) { return a.routine->address < b.routine->address; });
        for (const Bound &b : g_bound)
            g_boundAt.push_back(b.routine->address);
        for (size_t i = 0; i < g_bound.size(); ++i)
        {
            if (!wrapped(g_bound[i].routine->address)) // a wrapping override stays, and calls it (original)
                registry.registerFunction(g_bound[i].routine->address, &entry), g_bound[i].direct = true;
            // DC_DECOMP=off leaves the labels unbound: the original then runs on from them as with nothing bound. (Bound,
            // it would run on inside an override, where a recursive original's every return leaves it: SearchFrame
            // stopped more often, and the town walk ran a frame counter a tick further.)
            if (g_mode == Mode::off)
                continue;
            for (uint32_t k = 0; k < g_bound[i].routine->resumeCount; ++k)
            {
                g_labels.push_back(Label{g_bound[i].routine->resumes[k], i});
                registry.registerFunction(g_bound[i].routine->resumes[k], &resume);
            }
        }
        if (g_mode != Mode::off)
            for (const uint32_t site : kNativeSites)
                registry.registerFunction(site, &entrySite);
        std::sort(g_labels.begin(), g_labels.end(), [](const Label &a, const Label &b) { return a.pc < b.pc; });
        std::atexit(summary);
    }

    RecompiledFunction portOriginal(Runtime &rt, uint32_t address)
    {
        const RecompiledFunction generated = rt.functions.generated(address);
        if (!generated)
            return nullptr;
        if (!wrapped(address))
            g_wrapped.push_back({address, generated});
        return &original;
    }

    RecompiledFunction portRoutine(Runtime &rt, uint32_t address)
    {
        const RecompiledFunction generated = rt.functions.generated(address);
        if (!generated)
            return nullptr;
        if (std::none_of(g_called.begin(), g_called.end(), [&](const auto &c) { return c.first == address; }))
            g_called.push_back({address, generated});
        return &original;
    }
}
